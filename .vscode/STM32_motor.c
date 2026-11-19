/*
 * robot_drive.ino
 * 手套 → ESP-NOW → ESP32 接收端 → UART → STM32 → 电机
 * Glove → ESP-NOW → ESP32 receiver → UART → STM32 → motors
 *
 * 板子 / Board: Nucleo-F411RE, Arduino IDE + STM32duino core
 *
 * ---------------- 系统数据流 / System data flow ----------------
 *   手套 ESP32-S3 (LSM6DSO 倾斜) --ESP-NOW 10 字节包, 100 ms--> 机器人 ESP32-S3
 *   Glove ESP32-S3 (LSM6DSO tilt) --ESP-NOW 10-byte packet, 100 ms--> robot ESP32-S3
 *
 *   机器人 ESP32-S3 --UART 115200, "F\n" "B\n" "L\n" "R\n" "S\n", 100 ms--> 本板 PA10
 *   Robot ESP32-S3  --UART 115200, "F\n" "B\n" "L\n" "R\n" "S\n", 100 ms--> this board PA10
 *
 *   本板: 差速闭环控制两个 FIT0403 电机
 *   This board: closed-loop differential drive of two FIT0403 motors
 *
 * ---------------- 手势 → 动作 / Gesture → action ----------------
 *   手套向上 = F = 前进          Glove UP    = F = forward
 *   手套向下 = B = 后退          Glove DOWN  = B = backward
 *   手套向左 = L = 原地左转      Glove LEFT  = L = spin left in place
 *   手套向右 = R = 原地右转      Glove RIGHT = R = spin right in place
 *   手套放平 / 斜向 / 断线 = S = 停止
 *   Glove flat / diagonal / link lost = S = stop
 *
 * ---------------- 三级安全超时 / Three-level failsafe ----------------
 *   手套 IMU 出错          -> 手套发送 STOP
 *   Glove IMU error        -> glove sends STOP
 *   ESP-NOW >400 ms 无包   -> 接收端 ESP32 发送 S
 *   No ESP-NOW for >400 ms -> receiver ESP32 sends S
 *   UART >500 ms 无命令    -> 本板 LINK TIMEOUT 停车
 *   No UART for >500 ms    -> this board stops (LINK TIMEOUT)
 *
 * ---------------- 功能 / Features ----------------
 *   编码器读数(硬件编码器模式)       Encoder reading (hardware encoder mode)
 *   PWM + 方向引脚电机输出           PWM + direction-pin motor output
 *   100 Hz 闭环速度控制(PI + 前馈)   100 Hz closed-loop speed control (PI + feed-forward)
 *   差速运动学                       Differential-drive kinematics
 *   IDLE / MANUAL / SAFETY_STOP / TEST 状态机   state machine
 *   编码器方向失控保护               Encoder-direction runaway protection
 *
 * ---------------- 接线 / Wiring ----------------
 *  驱动板 / Driver: DFRobot DFR0601 双路 12A dual-channel (一块驱动两个电机 / one board, two motors)
 *  左电机 = 驱动板通道 1 / Left motor = driver channel 1:
 *      PWM1 <- PA0 (A0)   INA1 <- PA4 (A2)   INB1 <- PC1 (A4)
 *  右电机 = 驱动板通道 2 / Right motor = driver channel 2:
 *      PWM2 <- PA1 (A1)   INA2 <- PB0 (A3)   INB2 <- PC0 (A5)
 *  驱动板 V <- Nucleo +3V3 (必须和 STM32 逻辑电压一致，不能接 5V)
 *  Driver V <- Nucleo +3V3 (must match STM32 logic level, NOT 5 V)
 *  驱动板 G <- Nucleo GND / Driver G <- Nucleo GND
 *  左编码器 A/B / Left encoder A/B:   PA6 (D12) / PA7 (D11)    (TIM3)
 *  右编码器 A/B / Right encoder A/B:  PB6 (D10) / PB7 (CN7-21) (TIM4)
 *  编码器 3 号线 -> GND，4 号线 -> 5V / Encoder wire 3 -> GND, wire 4 -> 5 V
 *  机器人 ESP32 / Robot ESP32: GPIO39 (TX) -> PA10 (D2)，GND -> GND (必须共地 / common ground required)
 *      (PA9/D8 -> ESP32 GPIO38 可不接，单向通信 / optional, one-way link)
 *  电脑 / PC: USB 线 (ST-Link 虚拟串口) 115200 / USB cable (ST-Link virtual COM) 115200
 *
 *  ToF 测距 / ToF distance sensor: Adafruit VL53L4CD (I2C 地址 / address 0x29)
 *      VIN   -> Nucleo 3V3
 *      GND   -> Nucleo GND
 *      SCL   -> D15 (PB8)
 *      SDA   -> D14 (PB9)
 *      XSHUT -> D7  (PA8)   (用于复位传感器 / used to reset the sensor)
 *      GPIO  -> 不接 / not connected
 *  需要安装库 / Library required: "STM32duino VL53L4CD" (Arduino 库管理器 / Library Manager)
 *
 * ---------------- 避障 / Obstacle avoidance ----------------
 *  前方 < 350 mm: 禁止前进 (自动停车)，后退和原地转向仍可用。
 *  前方 > 450 mm: 自动恢复，可以继续前进 (中间 100 mm 是滞回，防止抖动)。
 *  传感器没数据 > 300 ms: 当作有障碍，禁止前进 (失效安全)。
 *  Ahead < 350 mm: forward blocked (auto stop); backward and spin turns still allowed.
 *  Ahead > 450 mm: forward allowed again (100 mm hysteresis prevents chatter).
 *  No sensor data > 300 ms: treated as obstacle, forward blocked (fail-safe).
 *
 * ---------------- 来自 ESP32 的命令 / Commands from ESP32 ----------------
 *  UART1，每行一个大写字母 / UART1, one uppercase letter per line
 *  F 前进 forward   B 后退 backward   L 原地左转 spin left   R 原地右转 spin right   S 停止 stop
 *  格式错误的行按 S 处理 / Malformed lines are treated as S
 *
 * ---------------- 电脑 USB 调试命令 / PC USB debug commands (single char) ----------------
 *  w 前进 forward        s 后退 backward
 *  a 原地左转 spin left  d 原地右转 spin right
 *  q 前进左弧 forward-left arc   e 前进右弧 forward-right arc
 *  x 或空格 停止 / x or space = stop
 *  c 清除 SAFETY_STOP / clear SAFETY_STOP
 *  p 开/关数据打印 / toggle status printing
 *  1 两轮正转 30% / both wheels forward 30%
 *  2 两轮反转 30% / both wheels backward 30%
 *  3 只转左轮 / left wheel only
 *  4 只转右轮 / right wheel only
 *  (1-4 各 2 秒，开环，轮子架空测试 / 2 s each, open loop, test with wheels lifted)
 *
 *  注意: ESP32 接着时，手套的 S 心跳会在 100 ms 内覆盖键盘的 w/a/s/d。
 *        只用键盘测试时，先拔掉 ESP32 的 TX 线或给 ESP32 断电。
 *  Note: with the ESP32 connected, the glove's S heartbeat overrides keyboard
 *        w/a/s/d within 100 ms. For keyboard-only testing, unplug the ESP32 TX
 *        wire or power the ESP32 off.
 */

#include <Arduino.h>
#include <Wire.h>
#include <vl53l4cd_class.h>     // STM32duino VL53L4CD 库 / library

/* ===================== 需要实测修改 / Measure and adjust ===================== */
const float WHEEL_DIAMETER_M = 0.100f;   // 驱动轮外径 / drive wheel outer diameter (m)
const float TRACK_WIDTH_M    = 0.200f;   // 两驱动轮接地点间距 / distance between wheel contact points (m)

/* ===================== FIT0403 电机/编码器 / Motor & encoder ===================== */
const int   ENC_COUNTS_PER_REV = 16 * 4 * 90;      // = 5760 每圈轮子计数 / counts per wheel revolution
const float MOTOR_NOLOAD_RPM   = 122.0f;           // 12 V 空载转速 / no-load speed at 12 V
const float M_PER_COUNT  = PI * WHEEL_DIAMETER_M / ENC_COUNTS_PER_REV;                // 每个计数的距离 / metres per count
const float WHEEL_VMAX   = MOTOR_NOLOAD_RPM / 60.0f * PI * WHEEL_DIAMETER_M;          // 最大轮速 / max wheel speed (m/s)

/* ===================== 控制参数 / Control parameters ===================== */
const uint32_t CONTROL_HZ   = 100;              // 控制频率 / control loop rate
const float    DT           = 1.0f / CONTROL_HZ;
const float    KP           = 2.0f;             // 比例增益 / proportional gain
const float    KI           = 12.0f;            // 积分增益 / integral gain
const float    FILTER_ALPHA = 0.4f;             // 速度低通滤波 / speed low-pass filter
const float    MAX_ACCEL    = 0.8f;             // m/s^2，防止货物滑落 / acceleration limit, keeps cargo from sliding
const float    DUTY_LIMIT   = 0.95f;            // 最大占空比 / max PWM duty
const uint32_t PWM_FREQ_HZ  = 20000;            // PWM 频率 (超出人耳范围) / PWM frequency (inaudible)

const float    CRUISE_V     = 0.50f;    // 前进/后退速度 m/s (12 V 下最高约 0.57) / cruise speed (max ~0.57 at 12 V)
const float    TURN_W       = 1.50f;    // 原地转向角速度 / in-place turn rate (rad/s)
const float    ARC_W        = 0.80f;    // 弧线转向角速度 / arc turn rate (rad/s)
const float    TURN_SIGN    = -1.0f;    // 左右转反了就改这里 (+1/-1)；实测左右反了，设为 -1
                                        // Flip if left/right are swapped (+1/-1); measured swapped, so -1
const uint32_t LINK_TIMEOUT_MS = 500;   // ESP32 每 100 ms 发一次，5 次丢失才停
                                        // ESP32 sends every 100 ms; stop after ~5 missed
const uint32_t TEST_MS         = 2000;  // 开环测试时长 / open-loop test duration
const uint32_t PRINT_MS        = 100;   // 状态打印周期 / status print period

/* ===================== ToF 避障参数 / ToF obstacle parameters ===================== */
// 0.5 m/s 时: 传感器延迟 ~20 mm + 停车滑行，留足余量 / at 0.5 m/s: sensor latency ~20 mm + stopping, with margin
const uint16_t STOP_MM       = 350;     // 小于此距离禁止前进 / block forward below this distance
const uint16_t CLEAR_MM      = 450;     // 大于此距离恢复前进 / allow forward again above this distance
const uint16_t TOF_FAR_MM    = 9999;    // 无有效目标时的距离 / distance used when no valid target
const uint32_t TOF_STALE_MS  = 300;     // 超过此时间无数据 = 故障 / no data this long = fault
const uint32_t TOF_RETRY_MS  = 2000;    // 初始化失败后重试间隔 / re-init interval after failure
const uint32_t TOF_BUDGET_MS = 33;      // 每次测量时间 (10..200) / timing budget per measurement
const bool     TOF_REQUIRED  = true;    // true: 没传感器就禁止前进 (安全)；false: 没传感器也能前进 (只用于调试)
                                        // true: no sensor => forward blocked (safe); false: allow anyway (debug only)
const uint32_t PIN_TOF_XSHUT = PA8;     // D7

/* ===================== 引脚 / Pins ===================== */
const uint32_t PIN_PWM_L = PA0, PIN_PWM_R = PA1;   // PWM 速度 / PWM speed
const uint32_t PIN_INA_L = PA4, PIN_INA_R = PB0;   // 方向 A / direction A
const uint32_t PIN_INB_L = PC1, PIN_INB_R = PC0;   // 方向 B / direction B

// STM32 core 3.0 起串口类叫 Uart（2.x 版本要改回 HardwareSerial）
// From STM32 core 3.0 the serial class is Uart (use HardwareSerial on 2.x)
Uart EspSerial(PA10, PA9);              // USART1: RX, TX

/* ===================== 轮子数据 / Wheel data ===================== */
struct Wheel {
  TIM_TypeDef *enc;        // 编码器定时器 / encoder timer
  uint32_t pwmCh;          // PWM 通道 (1..4) / PWM channel
  uint32_t pwmPin, inaPin, inbPin;
  int8_t motorSign;        // 轮子转反了就改成 -1/+1 / flip if wheel spins the wrong way
  int8_t encSign;          // 往前转计数变小就改成 -1/+1 / flip if count decreases when moving forward
  uint16_t lastCnt;        // 上次计数 / previous counter value
  volatile int32_t total;  // 累计计数 (里程) / accumulated counts (odometry)
  volatile float speed;    // 测得速度 m/s (滤波后) / measured speed (filtered)
  volatile float target;   // 目标速度 / target speed
  volatile float ramped;   // 加速度限制后的目标 / acceleration-limited target
  volatile float integ;    // 积分项 / integral term
  volatile float duty;     // 占空比 -1..1 / duty cycle
  volatile uint16_t bad;   // 编码器方向异常计数 / encoder-direction fault counter
};

// motorSign 和 encSign 必须成对修改：
// 只翻转 motorSign 不翻转 encSign，闭环会以为轮子在倒转，越加越快，冲到满速。
// 右轮已把 motorSign 从 -1 改成 +1，所以 encSign 也一起从 -1 改成 +1。
// motorSign and encSign must be changed together:
// flipping only motorSign makes the loop think the wheel runs backwards, so it
// keeps adding power until full speed. The right wheel's motorSign was changed
// from -1 to +1, so its encSign was also changed from -1 to +1.
//                                                  motorSign  encSign
Wheel L = { TIM3, 0, PIN_PWM_L, PIN_INA_L, PIN_INB_L, +1,       -1 };
Wheel R = { TIM4, 0, PIN_PWM_R, PIN_INA_R, PIN_INB_R, +1,       +1 };
HardwareTimer *pwmTimer;
HardwareTimer *ctrlTimer;
volatile bool closedLoop = false;   // 是否在闭环控制 / closed-loop control active
volatile char encFault = 0;         // 'L' / 'R'：检测到该轮编码器方向反了 / that wheel's encoder direction is wrong

/* 状态机 / State machine */
enum State { ST_IDLE, ST_MANUAL, ST_SAFETY_STOP, ST_TEST };
const char *stateName[] = { "IDLE", "MANUAL", "SAFETY_STOP", "TEST" };
State state = ST_IDLE;
uint32_t lastCmdMs = 0;     // 最后收到命令的时间 / time of last command
uint32_t testStartMs = 0;   // 测试计时独立于 lastCmdMs，否则 ESP 心跳会让测试永远不结束
                            // Separate test timer; otherwise the ESP heartbeat would keep the test running forever
bool printOn = true;        // 是否打印状态 / status printing on/off
float cmdV = 0, cmdW = 0;   // 当前命令的线速度 / 角速度 / commanded linear / angular speed

/* ESP32 行解析 / ESP32 line parser */
char espPending = '\0';     // 当前行已收到的字母 / letter received on the current line
char lastEspCmd = '\0';     // 上一个命令 (用于只在变化时打印) / previous command (print on change only)

/* ===================== ToF 测距 / ToF ranging ===================== */
VL53L4CD tof(&Wire, PIN_TOF_XSHUT);     // Wire = D14 (SDA) / D15 (SCL)
bool     tofOk       = false;           // 传感器已初始化 / sensor initialised
uint16_t tofMm       = TOF_FAR_MM;      // 最新距离 / latest distance (mm)
uint8_t  tofStatus   = 255;             // 最新测量状态 (0 = 有效) / latest range status (0 = valid)
uint32_t tofLastMs   = 0;               // 最后一次拿到数据的时间 / time of last sample
uint32_t tofTryMs    = 0;               // 最后一次尝试初始化的时间 / time of last init attempt
bool     tofBlocked  = true;            // 前方是否被挡住 (上电默认挡住，直到拿到第一份数据)
                                        // forward blocked? (blocked at power-up until first sample)

// 初始化传感器，开始连续测距 / initialise sensor and start continuous ranging
bool tofInit()
{
  tofTryMs = millis();
  tof.begin();                          // 配置 XSHUT 引脚 / configure XSHUT pin
  tof.VL53L4CD_Off();                   // XSHUT 拉低复位 / pull XSHUT low to reset
  delay(5);
  if (tof.InitSensor() != 0) {          // 上电并加载默认配置 / power on + load default config
    Serial.println("TOF: VL53L4CD not found (check SDA=D14, SCL=D15, 3V3, GND)");
    return false;
  }
  tof.VL53L4CD_SetRangeTiming(TOF_BUDGET_MS, 0);   // 0 = 连续模式 / continuous mode
  tof.VL53L4CD_StartRanging();
  tofLastMs = millis();
  Serial.println("TOF: VL53L4CD ready");
  return true;
}

// 非阻塞读取: 有新数据才读 / non-blocking: read only when new data is ready
void pollTof()
{
  uint32_t now = millis();
  if (!tofOk) {
    if (now - tofTryMs >= TOF_RETRY_MS) tofOk = tofInit();
  } else {
    uint8_t ready = 0;
    if (tof.VL53L4CD_CheckForDataReady(&ready) == 0 && ready) {
      VL53L4CD_Result_t r;
      tof.VL53L4CD_ClearInterrupt();    // 允许下一次测量 / allow next measurement
      tof.VL53L4CD_GetResult(&r);
      tofStatus = r.range_status;
      // 状态 0 = 有效；其他 (太远/信号弱) 当作前方没东西
      // status 0 = valid; anything else (too far / weak signal) = nothing ahead
      tofMm = (r.range_status == 0) ? r.distance_mm : TOF_FAR_MM;
      tofLastMs = now;
    }
  }

  // 判断是否挡住 (带滞回) / decide if blocked (with hysteresis)
  bool stale = !tofOk || (now - tofLastMs > TOF_STALE_MS);
  bool was = tofBlocked;
  if (stale)                tofBlocked = TOF_REQUIRED;   // 失效安全 / fail-safe
  else if (tofMm < STOP_MM) tofBlocked = true;
  else if (tofMm > CLEAR_MM) tofBlocked = false;
  // 在 STOP_MM 和 CLEAR_MM 之间保持原状态 / between thresholds keep previous state

  if (tofBlocked != was) {              // 只在变化时打印 / print on change only
    if (tofBlocked) {
      Serial.print("OBSTACLE: forward blocked, ");
      if (stale) Serial.println("ToF no data");
      else { Serial.print(tofMm); Serial.println(" mm"); }
    } else {
      Serial.print("PATH CLEAR: "); Serial.print(tofMm); Serial.println(" mm");
    }
  }
}

// 前方障碍太近? / obstacle too close ahead?
bool obstacleTooClose() { return tofBlocked; }

static float clampf(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }

/* ===================== 编码器: TIM3/TIM4 硬件正交解码 =====================
 * ===================== Encoders: TIM3/TIM4 hardware quadrature decoding ===================== */
static void encoderPinInit(GPIO_TypeDef *port, uint16_t pins, uint8_t af)
{
  GPIO_InitTypeDef g = {0};
  g.Pin = pins;
  g.Mode = GPIO_MODE_AF_PP;      // 复用功能 / alternate function
  g.Pull = GPIO_PULLUP;          // 上拉 / pull-up
  g.Speed = GPIO_SPEED_FREQ_LOW;
  g.Alternate = af;
  HAL_GPIO_Init(port, &g);
}

static void encoderTimerInit(TIM_TypeDef *t)
{
  t->CR1   = 0;
  t->PSC   = 0;
  t->ARR   = 0xFFFF;
  t->CCMR1 = (1 << 0) | (6 << 4)      // CC1 = TI1 输入，滤波 6 / TI1 input, filter 6
           | (1 << 8) | (6 << 12);    // CC2 = TI2 输入，滤波 6 / TI2 input, filter 6
  t->CCER  = TIM_CCER_CC1E | TIM_CCER_CC2E;
  t->SMCR  = 3;                       // 编码器模式 3：A、B 两相上下沿都计数 (x4)
                                      // Encoder mode 3: count both edges of A and B (x4)
  t->CNT   = 0;
  t->CR1   = TIM_CR1_CEN;             // 启动定时器 / start timer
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

// 读取编码器增量并计算速度 / read encoder delta and compute speed
static void encoderRead(Wheel &w)
{
  uint16_t cnt = w.enc->CNT;
  int16_t d = (int16_t)(cnt - w.lastCnt);   // 自动处理 16 位溢出 / handles 16-bit wrap-around
  w.lastCnt = cnt;
  int32_t delta = (int32_t)d * w.encSign;
  w.total += delta;
  float v = delta * M_PER_COUNT / DT;
  w.speed += FILTER_ALPHA * (v - w.speed);  // 低通滤波 / low-pass filter
}

/* ===================== 电机输出 / Motor output ===================== */
static void motorApply(Wheel &w, float duty)
{
  duty = clampf(duty, -DUTY_LIMIT, DUTY_LIMIT);
  w.duty = duty;
  float d = duty * w.motorSign;
  // DFR0601: INA=1 INB=0 正转，INA=0 INB=1 反转，PWM 决定速度
  // DFR0601: INA=1 INB=0 forward, INA=0 INB=1 reverse, PWM sets speed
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

  // 方向引脚初始为低 (电机停) / direction pins start LOW (motors off)
  const uint32_t dirPins[] = { PIN_INA_L, PIN_INB_L, PIN_INA_R, PIN_INB_R };
  for (uint32_t p : dirPins) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
}

/* ===================== 速度闭环 (在 TIM5 中断里 100 Hz 运行) =====================
 * ===================== Speed loop (runs at 100 Hz in the TIM5 interrupt) ===================== */
static void wheelControl(Wheel &w)
{
  // 加速度限制 / acceleration limiting
  float step = MAX_ACCEL * DT;
  w.ramped += clampf(w.target - w.ramped, -step, step);

  if (w.target == 0 && fabsf(w.ramped) < 1e-3f && fabsf(w.speed) < 0.02f) {
    w.integ = 0;
    motorApply(w, 0);           // 停住时松开电机 / release motor when stopped
    return;
  }
  float err = w.ramped - w.speed;
  float ff  = w.ramped / WHEEL_VMAX;    // 前馈 / feed-forward
  float p   = KP * err;                 // 比例 / proportional
  float u   = ff + p + w.integ;
  // 抗积分饱和: 输出已饱和时不再累积 / anti-windup: stop integrating when saturated
  if (!((u >= DUTY_LIMIT && err > 0) || (u <= -DUTY_LIMIT && err < 0)))
    w.integ = clampf(w.integ + KI * err * DT, -0.5f, 0.5f);
  motorApply(w, ff + p + w.integ);

  // 失控保护：目标往前，编码器却说往后，而且占空比已经很大，持续 0.3 s
  // => 编码器方向 (encSign) 和电机方向 (motorSign) 不匹配，立即停车
  // Runaway protection: target is one way, encoder says the other, duty is high,
  // for 0.3 s => encSign and motorSign don't match; stop immediately.
  if (fabsf(w.ramped) > 0.05f && w.speed * w.ramped < 0 && fabsf(w.duty) > 0.6f) {
    if (++w.bad > 30 && !encFault) encFault = (&w == &L) ? 'L' : 'R';
  } else {
    w.bad = 0;
  }
}

// 定时器中断: 读编码器 + 闭环 / timer ISR: read encoders + run loop
void controlISR()
{
  encoderRead(L);
  encoderRead(R);
  if (closedLoop) { wheelControl(L); wheelControl(R); }
}

/* ===================== 运动接口 / Motion API ===================== */
static void resetWheel(Wheel &w) { w.integ = 0; w.target = 0; w.ramped = 0; w.bad = 0; }

// 立即停车 / stop immediately
void driveStop()
{
  noInterrupts();
  closedLoop = false;
  resetWheel(L); resetWheel(R);
  motorApply(L, 0); motorApply(R, 0);
  interrupts();
}

// 开环直接给占空比 (测试用) / open-loop direct duty (for testing)
void driveOpenLoop(float dl, float dr)
{
  noInterrupts();
  closedLoop = false;
  motorApply(L, dl); motorApply(R, dr);
  interrupts();
}

// v: 前进速度 m/s，w: 转向角速度 rad/s (正 = 左转)
// v: forward speed (m/s), w: turn rate (rad/s, positive = left)
void driveTwist(float v, float w)
{
  w *= TURN_SIGN;                       // 修正左右方向 / correct left/right direction
  float lim = 0.9f * WHEEL_VMAX;
  // 差速运动学 / differential-drive kinematics
  float vl = clampf(v - w * TRACK_WIDTH_M / 2, -lim, lim);
  float vr = clampf(v + w * TRACK_WIDTH_M / 2, -lim, lim);
  noInterrupts();
  if (!closedLoop) {
    resetWheel(L); resetWheel(R);
    L.ramped = L.speed; R.ramped = R.speed;   // 无冲击切换 / bumpless transfer
    closedLoop = true;
  }
  L.target = vl; R.target = vr;
  interrupts();
}

/* ===================== 状态机 / State machine ===================== */
void enterState(State s)
{
  if (s == state) return;
  state = s;
  if (s != ST_MANUAL) { cmdV = cmdW = 0; driveStop(); }   // 离开 MANUAL 就停车 / stop when leaving MANUAL
  Serial.print("STATE -> "); Serial.println(stateName[s]);
}

// 运动字符 -> 线速度/角速度 / motion char -> linear/angular speed
bool decodeMotion(char c)
{
  switch (c) {
    case 'w': cmdV =  CRUISE_V; cmdW = 0;       return true;   // 前进 / forward
    case 's': cmdV = -CRUISE_V; cmdW = 0;       return true;   // 后退 / backward
    case 'a': cmdV = 0;         cmdW =  TURN_W; return true;   // 原地左转 / spin left
    case 'd': cmdV = 0;         cmdW = -TURN_W; return true;   // 原地右转 / spin right
    case 'q': cmdV =  CRUISE_V; cmdW =  ARC_W;  return true;   // 前进左弧 / forward-left arc
    case 'e': cmdV =  CRUISE_V; cmdW = -ARC_W;  return true;   // 前进右弧 / forward-right arc
  }
  return false;
}

// 键盘和手套共用: 执行一个运动字符 (w/s/a/d/q/e)
// Shared by keyboard and glove: execute one motion char (w/s/a/d/q/e)
void applyMotion(char m)
{
  if (state == ST_SAFETY_STOP) return;
  if (!decodeMotion(m)) return;
  // 前方有障碍时不执行前进 (后退、原地转向照常)
  // Ignore forward motion when blocked (backward and spin turns still work)
  if (obstacleTooClose() && cmdV > 0) {
    if (state == ST_MANUAL) enterState(ST_IDLE);
    return;
  }
  if (state != ST_MANUAL) enterState(ST_MANUAL);
  driveTwist(cmdV, cmdW);
}

/* ---------- 来自手套 (ESP32 UART) / From the glove (ESP32 UART) ---------- */
static bool espValid(char c)
{
  return c == 'F' || c == 'B' || c == 'L' || c == 'R' || c == 'S';
}

void handleEspCommand(char c)
{
  lastCmdMs = millis();
  if (c != lastEspCmd) {                    // 只在变化时打印，避免 10 Hz 刷屏 / print on change only
    Serial.print("GLOVE: "); Serial.println(c);
    lastEspCmd = c;
  }
  switch (c) {
    case 'F': applyMotion('w'); break;      // 前进 / forward
    case 'B': applyMotion('s'); break;      // 后退 / backward
    case 'L': applyMotion('a'); break;      // 左转 / left
    case 'R': applyMotion('d'); break;      // 右转 / right
    default:                                // 'S' 停止 / stop
      // 不清除 SAFETY_STOP，不打断键盘开环测试
      // Does not clear SAFETY_STOP and does not interrupt keyboard open-loop tests
      if (state == ST_MANUAL) enterState(ST_IDLE);
      break;
  }
}

// 按行解析: 一个有效字母 + '\n' 才执行；乱码行一律当 S
// Line parser: execute only one valid letter + '\n'; garbage lines count as S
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
      espPending = '?';                     // 标记为无效行 / mark line invalid
    }
  }
}

/* ---------- 来自电脑 USB (调试) / From PC USB (debug) ---------- */
void handleUsbCommand(char c)
{
  if (c == '\r' || c == '\n') return;     // 串口监视器的换行符，忽略 / ignore Serial Monitor line endings
  c = tolower(c);
  lastCmdMs = millis();
  if (state != ST_MANUAL) { Serial.print("RX: "); Serial.println(c); }

  if (c == 'p') { printOn = !printOn; return; }
  if (c == 'x' || c == ' ') { if (state != ST_SAFETY_STOP) enterState(ST_IDLE); return; }
  // SAFETY_STOP 现在只用于编码器故障 / SAFETY_STOP is now only for encoder faults
  if (c == 'c') { if (state == ST_SAFETY_STOP) enterState(ST_IDLE); return; }
  if (state == ST_SAFETY_STOP) return;

  // 开环测试 / open-loop tests
  if (c >= '1' && c <= '4') {
    enterState(ST_TEST);
    testStartMs = millis();
    if      (c == '1') driveOpenLoop( 0.30f,  0.30f);   // 两轮正转 / both forward
    else if (c == '2') driveOpenLoop(-0.30f, -0.30f);   // 两轮反转 / both backward
    else if (c == '3') driveOpenLoop( 0.30f,  0.00f);   // 只转左轮 / left only
    else               driveOpenLoop( 0.00f,  0.30f);   // 只转右轮 / right only
    return;
  }
  applyMotion(c);
}

// 打印两轮目标、速度、占空比、计数 / print target, speed, duty, counts for both wheels
void printStatus()
{
  noInterrupts();
  float lt = L.ramped, ls = L.speed, ld = L.duty; int32_t lc = L.total;
  float rt = R.ramped, rs = R.speed, rd = R.duty; int32_t rc = R.total;
  interrupts();
  char buf[200];
  snprintf(buf, sizeof buf,
    "%-11s L: tgt %5d spd %5d mm/s duty %4d%% cnt %7ld | R: tgt %5d spd %5d mm/s duty %4d%% cnt %7ld | ToF %4u mm st %u%s",
    stateName[state],
    (int)(lt * 1000), (int)(ls * 1000), (int)(ld * 100), (long)lc,
    (int)(rt * 1000), (int)(rs * 1000), (int)(rd * 100), (long)rc,
    (unsigned)tofMm, (unsigned)tofStatus, tofBlocked ? " BLOCKED" : "");
  Serial.println(buf);
}

/* ===================== setup / loop ===================== */
void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);      // 电脑 (USB) / PC (USB)
  EspSerial.begin(115200);   // 机器人 ESP32 / robot ESP32
  delay(500);                // 给串口监视器时间连上 / give Serial Monitor time to attach
  Serial.println();
  Serial.println("BOOT: serial OK");

  pwmInit();
  encodersInit();
  driveStop();

  Serial.println("BOOT: motors + encoders OK");   // 启动诊断 / boot diagnostics
  Serial.println("BOOT: starting I2C + ToF...");
  Serial.flush();
  Wire.begin();                         // I2C: D14 SDA / D15 SCL
  Wire.setClock(400000);
  tofOk = tofInit();
  Serial.println("BOOT: ToF init returned");

  // TIM5 定时中断驱动 100 Hz 控制环 / TIM5 interrupt drives the 100 Hz control loop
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
  pollTof();                            // 先更新距离 / update distance first
  while (Serial.available()) handleUsbCommand((char)Serial.read());
  pollEsp();

  uint32_t now = millis();

  // 编码器方向故障 -> 安全停车 / encoder-direction fault -> safety stop
  if (encFault) {
    char wch = encFault;
    enterState(ST_SAFETY_STOP);
    encFault = 0;
    Serial.print("ENCODER FAULT: ");
    Serial.print(wch == 'L' ? "LEFT" : "RIGHT");
    Serial.println(" wheel encSign is wrong. Flip its encSign (6th value), re-flash. Send 'c' to clear.");
  }

  // 通信超时 / 障碍检测 / link timeout / obstacle check
  if (state == ST_MANUAL) {
    if (now - lastCmdMs > LINK_TIMEOUT_MS) { Serial.println("LINK TIMEOUT"); enterState(ST_IDLE); }
    // 前进途中遇到障碍 -> 停车；障碍移开后手套继续发 F 会自动恢复
    // Obstacle while driving forward -> stop; resumes automatically once clear and glove still sends F
    else if (obstacleTooClose() && cmdV > 0) enterState(ST_IDLE);
  }
  // 开环测试到时 / open-loop test finished
  if (state == ST_TEST && now - testStartMs > TEST_MS) enterState(ST_IDLE);

  // LED: 运动中亮，停止灭 / LED on while moving, off when stopped
  digitalWrite(LED_BUILTIN, (state == ST_MANUAL || state == ST_TEST) ? HIGH : LOW);

  // 定时打印状态 / periodic status print
  static uint32_t tPrint = 0;
  if (printOn && now - tPrint >= PRINT_MS) { tPrint = now; printStatus(); }
}