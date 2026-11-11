
#include <Arduino.h>

// STM32 USART1: RX = PA10, TX = PA9
Uart RobotUART(PA10, PA9);

char currentCommand = 'S';
char pendingCommand = '\0';

unsigned long lastReceived = 0;
const unsigned long TIMEOUT_MS = 250;

bool validCommand(char c) {
  return c == 'F' || c == 'B' ||
         c == 'L' || c == 'R' || c == 'S';
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);       // Computer debug
  RobotUART.begin(115200);    // ESP32 UART

  Serial.println("STM32 UART Receiver Ready!");
}

void loop() {
  while (RobotUART.available()) {
    char c = RobotUART.read();

    if (c == '\r') continue;

    if (c == '\n') {
      if (validCommand(pendingCommand)) {
        currentCommand = pendingCommand;
        lastReceived = millis();

        Serial.print("Received: ");
        Serial.println(currentCommand);
      } else {
        currentCommand = 'S';
      }

      pendingCommand = '\0';
    } else if (pendingCommand == '\0' && validCommand(c)) {
      pendingCommand = c;
    } else {
      pendingCommand = '?';
    }
  }

  if (millis() - lastReceived > TIMEOUT_MS) {
    currentCommand = 'S';
  }

  // LED ON for movement, OFF for STOP
  digitalWrite(
    LED_BUILTIN,
    currentCommand == 'S' ? LOW : HIGH
  );
}


