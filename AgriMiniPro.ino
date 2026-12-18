/*
 * AgriMini Pro – Bluetooth-controlled agricultural field assistant
 * Target: Bluetooth Classic-capable original ESP32 (e.g. ESP32-WROOM-32)
 *
 * Commands (newline terminated):
 * F forward, B reverse, L left, R right, S stop
 * P1 pump on, P0 pump off, A0..180 servo 1, B0..180 servo 2, X emergency stop
 *
 * SAFETY:
 * - GPIO numbers are EXAMPLES. Verify your exact ESP32 board and wiring.
 * - This sketch uses two BTS7960 H-bridge channels for differential drive:
 *   one channel for the left motor pair and one for the right motor pair.
 * - Pump requires a suitable MOSFET/relay driver; never connect it to GPIO directly.
 * - Use separate regulated actuator power supplies as required.
 */
#include "BluetoothSerial.h"
#include <ESP32Servo.h>

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Bluetooth Classic is not enabled for this ESP32 target. Use a supported ESP32 board."
#endif

BluetoothSerial SerialBT;
Servo servo1;
Servo servo2;

// EXAMPLE GPIO ASSIGNMENTS ONLY. Reconcile with your actual hardware.
const int LEFT_RPWM = 25;
const int LEFT_LPWM = 26;
const int RIGHT_RPWM = 27;
const int RIGHT_LPWM = 14;

const int SERVO1_PIN = 18;
const int SERVO2_PIN = 19;
const int PUMP_PIN = 23; // Drives external MOSFET/relay input, not pump current.

const int PWM_FREQ = 15000;
const int PWM_RESOLUTION = 8;
const int LEFT_R_CH = 0;
const int LEFT_L_CH = 1;
const int RIGHT_R_CH = 2;
const int RIGHT_L_CH = 3;

const int DRIVE_SPEED = 150; // 0..255; start low and tune safely.
const unsigned long COMMAND_TIMEOUT_MS = 1500;

unsigned long lastDriveCommandMs = 0;
String inputLine;

void setupPwmPin(int pin, int channel) {
  ledcSetup(channel, PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(pin, channel);
  ledcWrite(channel, 0);
}

void setBridge(int forwardChannel, int reverseChannel, int speedValue) {
  speedValue = constrain(speedValue, -255, 255);
  if (speedValue > 0) {
    ledcWrite(reverseChannel, 0);
    ledcWrite(forwardChannel, speedValue);
  } else if (speedValue < 0) {
    ledcWrite(forwardChannel, 0);
    ledcWrite(reverseChannel, -speedValue);
  } else {
    ledcWrite(forwardChannel, 0);
    ledcWrite(reverseChannel, 0);
  }
}

void stopDrive() {
  setBridge(LEFT_R_CH, LEFT_L_CH, 0);
  setBridge(RIGHT_R_CH, RIGHT_L_CH, 0);
}

void stopAll() {
  stopDrive();
  digitalWrite(PUMP_PIN, LOW);
}

void drive(int left, int right) {
  setBridge(LEFT_R_CH, LEFT_L_CH, left);
  setBridge(RIGHT_R_CH, RIGHT_L_CH, right);
  lastDriveCommandMs = millis();
}

void processCommand(String command) {
  command.trim();
  command.toUpperCase();
  if (command.length() == 0) return;

  if (command == "F") {
    drive(DRIVE_SPEED, DRIVE_SPEED);
  } else if (command == "B") {
    drive(-DRIVE_SPEED, -DRIVE_SPEED);
  } else if (command == "L") {
    drive(-DRIVE_SPEED, DRIVE_SPEED);
  } else if (command == "R") {
    drive(DRIVE_SPEED, -DRIVE_SPEED);
  } else if (command == "S") {
    stopDrive();
  } else if (command == "P1") {
    digitalWrite(PUMP_PIN, HIGH);
  } else if (command == "P0") {
    digitalWrite(PUMP_PIN, LOW);
  } else if (command == "X") {
    stopAll();
    SerialBT.println("OK:EMERGENCY_STOP");
    Serial.println("Emergency stop command received");
    return;
  } else if (command.startsWith("A") && command.length() > 1) {
    int angle = command.substring(1).toInt();
    if (angle < 0 || angle > 180) {
      SerialBT.println("ERR:SERVO1_RANGE");
      return;
    }
    servo1.write(angle);
  } else if (command.startsWith("B") && command.length() > 1) {
    int angle = command.substring(1).toInt();
    if (angle < 0 || angle > 180) {
      SerialBT.println("ERR:SERVO2_RANGE");
      return;
    }
    servo2.write(angle);
  } else {
    SerialBT.println("ERR:UNKNOWN_COMMAND");
    return;
  }

  SerialBT.print("OK:");
  SerialBT.println(command);
  Serial.print("Command: ");
  Serial.println(command);
}

void setup() {
  Serial.begin(115200);

  setupPwmPin(LEFT_RPWM, LEFT_R_CH);
  setupPwmPin(LEFT_LPWM, LEFT_L_CH);
  setupPwmPin(RIGHT_RPWM, RIGHT_R_CH);
  setupPwmPin(RIGHT_LPWM, RIGHT_L_CH);

  pinMode(PUMP_PIN, OUTPUT);
  digitalWrite(PUMP_PIN, LOW);

  servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);
  servo1.attach(SERVO1_PIN, 500, 2400);
  servo2.attach(SERVO2_PIN, 500, 2400);
  servo1.write(90);
  servo2.write(90);

  stopAll();
  SerialBT.begin("AgriMini-Pro");
  lastDriveCommandMs = millis();

  Serial.println("AgriMini Pro ready. Pair Bluetooth device: AgriMini-Pro");
}

void loop() {
  while (SerialBT.available()) {
    char c = (char)SerialBT.read();
    if (c == '\n' || c == '\r') {
      if (inputLine.length() > 0) {
        processCommand(inputLine);
        inputLine = "";
      }
    } else if (inputLine.length() < 32) {
      inputLine += c;
    } else {
      inputLine = "";
      SerialBT.println("ERR:COMMAND_TOO_LONG");
    }
  }

  // Fail-safe: stop drive and pump if the Bluetooth control link goes quiet.
  if (millis() - lastDriveCommandMs > COMMAND_TIMEOUT_MS) {
    stopAll();
  }
}
