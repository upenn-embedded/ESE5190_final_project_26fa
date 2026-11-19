/*
 * robot_drive.ino — 手套 → ESP-NOW → ESP32 接收端 → UART → STM32 → 电机
 * 板子: Nucleo-F411RE，Arduino IDE + STM32duino core
 *
 * 系统数据流:
 *   手套 ESP32-S3 (LSM6DSO 倾斜) --ESP-NOW 10 字节包, 100 ms--> 机器人 ESP32-S3
 *   机器人 ESP32-S3 --UART 115200, "F\n" "B\n" "L\n" "R\n" "S\n", 100 ms--> 本板 PA10
 *   本板: 差速闭环控制两个 FIT0403 电机
 *
 * 手势 → 动作:
 *   手套向上 = F = 前进      手套向下 = B = 后退
 *   手套向左 = L = 原地左转  手套向右 = R = 原地右转
 *   手套放平 / 斜向 / 断线 = S = 停止
 *
 * 三级安全超时:
 *   手套 IMU 出错      -> 手套发送 STOP
 *   ESP-NOW >400 ms 无包 -> 接收端 ESP32 发送 S
 *   UART   >500 ms 无命令 -> 本板 LINK TIMEOUT 停车
 *
 * 功能: 编码器读数(硬件编码器模式)、PWM+DIR 电机输出、
 *       100 Hz 闭环速度控制(PI + 前馈)、差速运动学、
 *       IDLE / MANUAL / SAFETY_STOP / TEST 状态机。
 *
 * ---------------- 接线 ----------------
 *  驱动板: DFRobot DFR0601 双路 12A (一块驱动两个电机)
 *  左电机 = 驱动板通道 1:  PWM1 <- PA0 (A0)   INA1 <- PA4 (A2)   INB1 <- PC1 (A4)
 *  右电机 = 驱动板通道 2:  PWM2 <- PA1 (A1)   INA2 <- PB0 (A3)   INB2 <- PC0 (A5)
 *  驱动板 V <- Nucleo +3V3 (必须和 STM32 逻辑电压一致，不能接 5V)，驱动板 G <- Nucleo GND
 *  左编码器 A/B  PA6 (D12) / PA7 (D11)   (TIM3)
 *  右编码器 A/B  PB6 (D10) / PB7 (CN7-21)(TIM4)
 *  编码器 3 号线 -> GND，4 号线 -> 5V
 *  机器人 ESP32: GPIO39 (TX) -> PA10 (D2)，GND -> GND (必须共地)
 *               (PA9/D8 -> ESP32 GPIO38 可不接，单向通信)
 *  电脑:      USB 线 (ST-Link 虚拟串口) 115200
 *
 * ---------------- 来自 ESP32 的命令 (UART1, 每行一个大写字母) ----------------
 *  F 前进  B 后退  L 原地左转  R 原地右转  S 停止
 *  格式错误的行按 S 处理。
 *
 * ---------------- 电脑 USB 调试命令 (单个字符) ----------------
 *  w 前进  s 后退  a 原地左转  d 原地右转  q 前进左弧  e 前进右弧
 *  x 或空格 停止   c 清除 SAFETY_STOP     p 开/关数据打印
 *  1 两轮正转 30%   2 两轮反转 30%   3 只转左轮   4 只转右轮   (各 2 秒，开环，轮子架空测试)
 *  注意: ESP32 接着时，手套的 S 心跳会在 100 ms 内覆盖键盘的 w/a/s/d。
 *        只用键盘测试时，先拔掉 ESP32 的 TX 线或给 ESP32 断电。
 */

#include <Arduino.h>

/* ===================== 需要实测修改 ===================== */
const float WHEEL_DIAMETER_M = 0.100f;   // 驱动轮外径
const float TRACK_WIDTH_M    = 0.200f;   // 两个驱动轮接地点之间的距离

/* ===================== FIT0403 电机/编码器 ===================== */
const int   ENC_COUNTS_PER_REV = 16 * 4 * 90;      // = 5760 (每圈轮子)
const float MOTOR_NOLOAD_RPM   = 122.0f;           // 12 V 空载
const float M_PER_COUNT  = PI * WHEEL_DIAMETER_M / ENC_COUNTS_PER_REV;
const float WHEEL_VMAX   = MOTOR_NOLOAD_RPM / 60.0f * PI * WHEEL_DIAMETER_M;  // m/s

/* ===================== 控制参数 ===================== */
const uint32_t CONTROL_HZ   = 100;
const float    DT           = 1.0f / CONTROL_HZ;
const float    KP           = 2.0f;
const float    KI           = 12.0f;
const float    FILTER_ALPHA = 0.4f;     // 速度低通滤波
const float    MAX_ACCEL    = 0.8f;     // m/s^2，防止货物滑落
const float    DUTY_LIMIT   = 0.95f;
const uint32_t PWM_FREQ_HZ  = 20000;

const float    CRUISE_V     = 0.30f;    // 前进速度 m/s，调通后再提高到 0.5
const float    TURN_W       = 1.50f;    // 原地转向 rad/s
const float    ARC_W        = 0.80f;    // 弧线转向 rad/s
const float    TURN_SIGN    = -1.0f;    // 左右转反了就改这里 (+1 / -1)；实测左右反了，设为 -1
const uint32_t LINK_TIMEOUT_MS = 500;   // ESP32 每 100 ms 发一次，5 次丢失才停
const uint32_t TEST_MS         = 2000;
const uint32_t PRINT_MS        = 100;

/* ===================== 引脚 ===================== */
const uint32_t PIN_PWM_L = PA0, PIN_PWM_R = PA1;
const uint32_t PIN_INA_L = PA4, PIN_INA_R = PB0;
const uint32_t PIN_INB_L = PC1, PIN_INB_R = PC0;

// STM32 core 3.0 起串口类叫 Uart（2.x 版本要改回 HardwareSerial）
Uart EspSerial(PA10, PA9);              // USART1: RX, TX

/* ===================== 轮子数据 ===================== */
struct Wheel {
  TIM_TypeDef *enc;        // 编码器定时器
  uint32_t pwmCh;          // PWM 通道 (1..4)
  uint32_t pwmPin, inaPin, inbPin;
  int8_t motorSign;        // 轮子转反了就改成 -1/+1
  int8_t encSign;          // 往前转计数变小就改成 -1/+1
  uint16_t lastCnt;
  volatile int32_t total;  // 累计计数 (里程)
  volatile float speed;    // 测得速度 m/s (滤波后)
  volatile float target;   // 目标速度
  volatile float ramped;   // 加速度限制后的目标
  volatile float integ;
  volatile float duty;     // -1..1
  volatile uint16_t bad;   // 编码器方向异常计数
};

// motorSign 和 encSign 必须成对修改：
// 只翻转 motorSign 不翻转 encSign，闭环会以为轮子在倒转，越加越快，冲到满速。
// 右轮已把 motorSign 从 -1 改成 +1，所以 encSign 也一起从 -1 改成 +1。
Wheel L = { TIM3, 0, PIN_PWM_L, PIN_INA_L, PIN_INB_L, +1, -1 };
Wheel R = { TIM4, 0, PIN_PWM_R, PIN_INA_R, PIN_INB_R, +1, +1 };
HardwareTimer *pwmTimer;
HardwareTimer *ctrlTimer;
volatile bool closedLoop = false;
volatile char encFault = 0;     // 'L' / 'R'：检测到该轮编码器方向反了

enum State { ST_IDLE, ST_MANUAL, ST_SAFETY_STOP, ST_TEST };
const char *stateName[] = { "IDLE", "MANUAL", "SAFETY_STOP", "TEST" };
State state = ST_IDLE;
uint32_t lastCmdMs = 0;
uint32_t testStartMs = 0;   // 测试计时独立于 lastCmdMs，否则 ESP 心跳会让测试永远不结束
bool printOn = true;
float cmdV = 0, cmdW = 0;

/* ESP32 行解析 */
char espPending = '\0';
char lastEspCmd = '\0';

/* 以后接 VL53L1X 时，在这里返回 true 表示前方障碍太近 */
bool obstacleTooClose() { return false; }

static float clampf(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }

/* ===================== 编码器: TIM3/TIM4 硬件正交解码 ===================== */
static void encoderPinInit(GPIO_TypeDef *port, uint16_t pins, uint8_t af)
{
  GPIO_InitTypeDef g = {0};
  g.Pin = pins;
  g.Mode = GPIO_MODE_AF_PP;
  g.Pull = GPIO_PULLUP;
  g.Speed = GPIO_SPEED_FREQ_LOW;
  g.Alternate = af;
  HAL_GPIO_Init(port, &g);
}

static void encoderTimerInit(TIM_TypeDef *t)
{
  t->CR1   = 0;
  t->PSC   = 0;
  t->ARR   = 0xFFFF;
  t->CCMR1 = (1 << 0) | (6 << 4)      // CC1 = TI1 输入，滤波 6
           | (1 << 8) | (6 << 12);    // CC2 = TI2 输入，滤波 6
  t->CCER  = TIM_CCER_CC1E | TIM_CCER_CC2E;
  t->SMCR  = 3;                       // 编码器模式 3：A、B 两相上下沿都计数 (x4)
  t->CNT   = 0;
  t->CR1   = TIM_CR1_CEN;
}

static void encodersInit()
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_TIM3_CLK_ENABLE();
  __HAL_RCC_TIM4_CLK_ENABLE();
  encoderPinInit(GPIOA, GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF2_TIM3);
  encoderPinInit(GPIOB, GPIO_PIN_6 | GPIO_PIN_7, GPIO_AF2_TIM4);
  encoderTimerInit(TIM3);
  encoderTimerInit(TIM4);
  L.lastCnt = TIM3->CNT;
  R.lastCnt = TIM4->CNT;
}

static void encoderRead(Wheel &w)
{
  uint16_t cnt = w.enc->CNT;
  int16_t d = (int16_t)(cnt - w.lastCnt);   // 自动处理 16 位溢出
  w.lastCnt = cnt;
  int32_t delta = (int32_t)d * w.encSign;
  w.total += delta;
  float v = delta * M_PER_COUNT / DT;
  w.speed += FILTER_ALPHA * (v - w.speed);
}

/* ===================== 电机输出 ===================== */
static void motorApply(Wheel &w, float duty)
{
  duty = clampf(duty, -DUTY_LIMIT, DUTY_LIMIT);
  w.duty = duty;
  float d = duty * w.motorSign;
  // DFR0601: INA=1 INB=0 正转，INA=0 INB=1 反转，PWM 决定速度
  digitalWrite(w.inaPin, d >= 0 ? HIGH : LOW);
  digitalWrite(w.inbPin, d >= 0 ? LOW : HIGH);
  pwmTimer->setCaptureCompare(w.pwmCh, (uint32_t)(fabsf(d) * 4095.0f), RESOLUTION_12B_COMPARE_FORMAT);
}

static void pwmInit()
{
  PinName pL = digitalPinToPinName(PIN_PWM_L);
  PinName pR = digitalPinToPinName(PIN_PWM_R);
  TIM_TypeDef *inst = (TIM_TypeDef *)pinmap_peripheral(pL, PinMap_PWM);   // PA0/PA1 -> TIM2
  L.pwmCh = STM_PIN_CHANNEL(pinmap_function(pL, PinMap_PWM));
  R.pwmCh = STM_PIN_CHANNEL(pinmap_function(pR, PinMap_PWM));

  pwmTimer = new HardwareTimer(inst);
  pwmTimer->setMode(L.pwmCh, TIMER_OUTPUT_COMPARE_PWM1, PIN_PWM_L);
  pwmTimer->setMode(R.pwmCh, TIMER_OUTPUT_COMPARE_PWM1, PIN_PWM_R);
  pwmTimer->setOverflow(PWM_FREQ_HZ, HERTZ_FORMAT);
  pwmTimer->setCaptureCompare(L.pwmCh, 0, RESOLUTION_12B_COMPARE_FORMAT);
  pwmTimer->setCaptureCompare(R.pwmCh, 0, RESOLUTION_12B_COMPARE_FORMAT);
  pwmTimer->resume();

  const uint32_t dirPins[] = { PIN_INA_L, PIN_INB_L, PIN_INA_R, PIN_INB_R };
  for (uint32_t p : dirPins) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
}

/* ===================== 速度闭环 (在 TIM5 中断里 100 Hz 运行) ===================== */
static void wheelControl(Wheel &w)
{
  float step = MAX_ACCEL * DT;
  w.ramped += clampf(w.target - w.ramped, -step, step);

  if (w.target == 0 && fabsf(w.ramped) < 1e-3f && fabsf(w.speed) < 0.02f) {
    w.integ = 0;
    motorApply(w, 0);           // 停住时松开电机
    return;
  }
  float err = w.ramped - w.speed;
  float ff  = w.ramped / WHEEL_VMAX;
  float p   = KP * err;
  float u   = ff + p + w.integ;
  if (!((u >= DUTY_LIMIT && err > 0) || (u <= -DUTY_LIMIT && err < 0)))   // 抗积分饱和
    w.integ = clampf(w.integ + KI * err * DT, -0.5f, 0.5f);
  motorApply(w, ff + p + w.integ);

  // 失控保护：目标往前，编码器却说往后，而且占空比已经很大，持续 0.3 s
  // => 编码器方向 (encSign) 和电机方向 (motorSign) 不匹配，立即停车
  if (fabsf(w.ramped) > 0.05f && w.speed * w.ramped < 0 && fabsf(w.duty) > 0.6f) {
    if (++w.bad > 30 && !encFault) encFault = (&w == &L) ? 'L' : 'R';
  } else {
    w.bad = 0;
  }
}

void controlISR()
{
  encoderRead(L);
  encoderRead(R);
  if (closedLoop) { wheelControl(L); wheelControl(R); }
}

/* ===================== 运动接口 ===================== */
static void resetWheel(Wheel &w) { w.integ = 0; w.target = 0; w.ramped = 0; w.bad = 0; }

void driveStop()
{
  noInterrupts();
  closedLoop = false;
  resetWheel(L); resetWheel(R);
  motorApply(L, 0); motorApply(R, 0);
  interrupts();
}

void driveOpenLoop(float dl, float dr)
{
  noInterrupts();
  closedLoop = false;
  motorApply(L, dl); motorApply(R, dr);
  interrupts();
}

// v: 前进速度 m/s，w: 转向角速度 rad/s (正 = 左转)
void driveTwist(float v, float w)
{
  w *= TURN_SIGN;
  float lim = 0.9f * WHEEL_VMAX;
  float vl = clampf(v - w * TRACK_WIDTH_M / 2, -lim, lim);
  float vr = clampf(v + w * TRACK_WIDTH_M / 2, -lim, lim);
  noInterrupts();
  if (!closedLoop) {
    resetWheel(L); resetWheel(R);
    L.ramped = L.speed; R.ramped = R.speed;   // 无冲击切换
    closedLoop = true;
  }
  L.target = vl; R.target = vr;
  interrupts();
}

/* ===================== 状态机 ===================== */
void enterState(State s)
{
  if (s == state) return;
  state = s;
  if (s != ST_MANUAL) { cmdV = cmdW = 0; driveStop(); }
  Serial.print("STATE -> "); Serial.println(stateName[s]);
}

bool decodeMotion(char c)
{
  switch (c) {
    case 'w': cmdV =  CRUISE_V; cmdW = 0;       return true;
    case 's': cmdV = -CRUISE_V; cmdW = 0;       return true;
    case 'a': cmdV = 0;         cmdW =  TURN_W; return true;
    case 'd': cmdV = 0;         cmdW = -TURN_W; return true;
    case 'q': cmdV =  CRUISE_V; cmdW =  ARC_W;  return true;
    case 'e': cmdV =  CRUISE_V; cmdW = -ARC_W;  return true;
  }
  return false;
}

// 键盘和手套共用: 执行一个运动字符 (w/s/a/d/q/e)
void applyMotion(char m)
{
  if (state == ST_SAFETY_STOP) return;
  if (!decodeMotion(m)) return;
  if (state != ST_MANUAL) enterState(ST_MANUAL);
  if (obstacleTooClose() && cmdV > 0) { enterState(ST_SAFETY_STOP); return; }
  driveTwist(cmdV, cmdW);
}

/* ---------- 来自手套 (ESP32 UART) ---------- */
static bool espValid(char c)
{
  return c == 'F' || c == 'B' || c == 'L' || c == 'R' || c == 'S';
}

void handleEspCommand(char c)
{
  lastCmdMs = millis();
  if (c != lastEspCmd) {                    // 只在变化时打印，避免 10 Hz 刷屏
    Serial.print("GLOVE: "); Serial.println(c);
    lastEspCmd = c;
  }
  switch (c) {
    case 'F': applyMotion('w'); break;
    case 'B': applyMotion('s'); break;
    case 'L': applyMotion('a'); break;
    case 'R': applyMotion('d'); break;
    default:                                // 'S'
      if (state == ST_MANUAL) enterState(ST_IDLE);   // 不清除 SAFETY_STOP，不打断键盘开环测试
      break;
  }
}

// 按行解析: 一个有效字母 + '\n' 才执行；乱码行一律当 S
void pollEsp()
{
  while (EspSerial.available()) {
    char c = (char)EspSerial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (espValid(espPending))      handleEspCommand(espPending);
      else if (espPending != '\0')   handleEspCommand('S');
      espPending = '\0';
    } else if (espPending == '\0' && espValid(c)) {
      espPending = c;
    } else {
      espPending = '?';
    }
  }
}

/* ---------- 来自电脑 USB (调试) ---------- */
void handleUsbCommand(char c)
{
  if (c == '\r' || c == '\n') return;     // 串口监视器的换行符，忽略
  c = tolower(c);
  lastCmdMs = millis();
  if (state != ST_MANUAL) { Serial.print("RX: "); Serial.println(c); }

  if (c == 'p') { printOn = !printOn; return; }
  if (c == 'x' || c == ' ') { if (state != ST_SAFETY_STOP) enterState(ST_IDLE); return; }
  if (c == 'c') { if (state == ST_SAFETY_STOP && !obstacleTooClose()) enterState(ST_IDLE); return; }
  if (state == ST_SAFETY_STOP) return;

  if (c >= '1' && c <= '4') {
    enterState(ST_TEST);
    testStartMs = millis();
    if      (c == '1') driveOpenLoop( 0.30f,  0.30f);   // 两轮正转
    else if (c == '2') driveOpenLoop(-0.30f, -0.30f);   // 两轮反转
    else if (c == '3') driveOpenLoop( 0.30f,  0.00f);   // 只转左轮
    else               driveOpenLoop( 0.00f,  0.30f);   // 只转右轮
    return;
  }
  applyMotion(c);
}

void printStatus()
{
  noInterrupts();
  float lt = L.ramped, ls = L.speed, ld = L.duty; int32_t lc = L.total;
  float rt = R.ramped, rs = R.speed, rd = R.duty; int32_t rc = R.total;
  interrupts();
  char buf[160];
  snprintf(buf, sizeof buf,
    "%-11s L: tgt %5d spd %5d mm/s duty %4d%% cnt %7ld | R: tgt %5d spd %5d mm/s duty %4d%% cnt %7ld",
    stateName[state],
    (int)(lt * 1000), (int)(ls * 1000), (int)(ld * 100), (long)lc,
    (int)(rt * 1000), (int)(rs * 1000), (int)(rd * 100), (long)rc);
  Serial.println(buf);
}

/* ===================== setup / loop ===================== */
void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);      // 电脑 (USB)
  EspSerial.begin(115200);   // 机器人 ESP32

  pwmInit();
  encodersInit();
  driveStop();

  ctrlTimer = new HardwareTimer(TIM5);
  ctrlTimer->setOverflow(CONTROL_HZ, HERTZ_FORMAT);
  ctrlTimer->attachInterrupt(controlISR);
  ctrlTimer->resume();

  Serial.println();
  Serial.println("Glove diff-drive ready. Glove F/B/L/R/S on PA10.");
  Serial.println("USB debug: w/a/s/d/q/e move, x stop, 1-4 open-loop test, p print");
}

void loop()
{
  while (Serial.available()) handleUsbCommand((char)Serial.read());
  pollEsp();

  uint32_t now = millis();
  if (encFault) {
    char wch = encFault;
    enterState(ST_SAFETY_STOP);
    encFault = 0;
    Serial.print("ENCODER FAULT: ");
    Serial.print(wch == 'L' ? "LEFT" : "RIGHT");
    Serial.println(" wheel encSign is wrong. Flip its encSign (6th value), re-flash. Send 'c' to clear.");
  }
  if (state == ST_MANUAL) {
    if (now - lastCmdMs > LINK_TIMEOUT_MS) { Serial.println("LINK TIMEOUT"); enterState(ST_IDLE); }
    else if (obstacleTooClose() && cmdV > 0) enterState(ST_SAFETY_STOP);
  }
  if (state == ST_TEST && now - testStartMs > TEST_MS) enterState(ST_IDLE);

  // LED: 运动中亮，停止灭 (沿用 STM32_UART.c 的指示)
  digitalWrite(LED_BUILTIN, (state == ST_MANUAL || state == ST_TEST) ? HIGH : LOW);

  static uint32_t tPrint = 0;
  if (printOn && now - tPrint >= PRINT_MS) { tPrint = now; printStatus(); }
}