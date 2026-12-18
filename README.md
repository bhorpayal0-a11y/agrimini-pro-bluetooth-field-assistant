# AgriMini Pro – Bluetooth-Controlled Wireless Multipurpose Field Assistant

AgriMini Pro is an ESP32-based agricultural field-assistant rover concept with Bluetooth control, four geared drive motors, two servo actuators, and a diaphragm water pump.

> **Hardware verification note:** This repository is a configurable starter implementation based on the components described for the project. Confirm your exact ESP32 board, motor-driver quantity, motor voltage/current, servo models, pump rating, and GPIO wiring before powering the system. The example firmware uses Bluetooth Classic SPP (`BluetoothSerial`), which is supported by the original ESP32 family but not by every ESP32 variant (for example, ESP32-C3). Select a compatible board or adapt the communication layer.

## Features

- Bluetooth Classic serial command interface from a paired phone or Bluetooth terminal.
- Differential drive commands: forward, reverse, left, right, stop.
- Two servo channels with configurable angle commands.
- Diaphragm pump ON/OFF command.
- Emergency stop command.
- Command timeout: drive and pump outputs return to safe state if commands stop arriving.
- Modular Arduino firmware and documented wiring assumptions.

## Hardware concept

| Component | Role |
|---|---|
| ESP32 (Bluetooth Classic-capable variant) | Main controller |
| 4 × geared DC motors | Four-wheel drive |
| BTS7960 motor driver(s) | High-current DC motor control |
| 2 × servo motors | Tool/attachment movement |
| Diaphragm water pump | Water spraying / pumping |
| 5 L tank | Water storage |
| 7.4 V Li-ion battery (project-reported example) | Power source; verify voltage suitability |
| Regulated DC-DC converters | Stable logic and actuator supplies |

### Important motor-driver design note

A BTS7960 module is one H-bridge channel. For independent differential steering, the left motor pair and right motor pair need two independently controlled H-bridge channels (commonly two BTS7960 modules), unless your actual drive electronics provide equivalent independent channels. Do not assume one BTS7960 can independently control all four motors.

The 7.4 V battery may not suit motors or pump rated for 12 V. Check each component's nameplate/datasheet and select the battery/boost or buck converters accordingly. Never over-voltage a motor, servo, or pump.

## Repository layout

```text
agrimini-pro-bluetooth-field-assistant/
├── README.md
├── LICENSE
├── .gitignore
├── platformio.ini
├── firmware/
│   └── AgriMiniPro/
│       └── AgriMiniPro.ino
├── hardware/
│   ├── COMPONENTS.md
│   ├── GPIO_PINMAP.md
│   └── WIRING_AND_POWER.md
├── docs/
│   ├── SYSTEM_OVERVIEW.md
│   ├── BLUETOOTH_COMMANDS.md
│   ├── TESTING_AND_CALIBRATION.md
│   └── diagrams/
│       └── system_architecture.mmd
├── tests/
│   └── command_protocol_test.py
└── scripts/
    └── bluetooth_terminal_test.py
```

## 1. Bluetooth command protocol

Connect to the ESP32 Bluetooth device named `AgriMini-Pro` using a Bluetooth Classic serial terminal app. Send one command per line:

| Command | Action |
|---|---|
| `F` | Forward |
| `B` | Reverse |
| `L` | Turn left |
| `R` | Turn right |
| `S` | Stop drive |
| `P1` | Pump ON |
| `P0` | Pump OFF |
| `A90` | Servo 1 to 90 degrees |
| `B45` | Servo 2 to 45 degrees |
| `X` | Emergency stop: stop drive and pump |

Commands are newline-terminated. The firmware replies with `OK:<command>` or `ERR:<reason>`.

## 2. Build and upload

### Arduino IDE

1. Install Arduino IDE.
2. Install the ESP32 board package by Espressif.
3. Select the correct ESP32 board and serial port.
4. Open `firmware/AgriMiniPro/AgriMiniPro.ino`.
5. Install the ESP32Servo library.
6. Verify all pins in the sketch against your wiring.
7. Upload and open Serial Monitor at 115200 baud.
8. Pair your phone with `AgriMini-Pro` and use a Bluetooth serial terminal.

### PlatformIO

A starter `platformio.ini` is included. Open the repository in VS Code with PlatformIO, verify the board identifier, then build and upload.

## 3. Safety before motor testing

- Keep wheels lifted or the rover restrained during first tests.
- Test logic and Bluetooth commands before connecting motor power.
- Use motor-driver modules rated for the measured motor stall current.
- Use a separate correctly rated supply for servos and pump as required.
- Do not power motors, pump, or servos directly from ESP32 GPIO.
- Use a logic-level-compatible MOSFET driver or relay module for the pump, with flyback protection where applicable.
- Connect grounds appropriately; avoid routing motor current through ESP32 ground wiring.
- Add a fuse, main switch, and physical emergency stop in the motor/pump power path.
- Stop the system if a motor, driver, wire, battery, or connector overheats.

## 4. Calibration

Set drive PWM speed and servo endpoints only after confirming motor direction and servo mechanical limits. Do not force servos against mechanical stops. The command timeout is configurable in the firmware.

## 5. Resume-ready project description

**AgriMini Pro – Bluetooth-Controlled Multipurpose Agricultural Field Assistant | ESP32, Embedded C++, Robotics**

- Developed an ESP32-based agricultural rover with Bluetooth serial control for mobile operation.
- Integrated four geared DC drive motors with motor-driver control for directional movement.
- Implemented two servo-actuated mechanisms and diaphragm-pump switching for field-assistance functions.
- Structured firmware with command parsing, emergency-stop handling, and communication timeout protection.

Use only the features and hardware configurations that you have actually assembled and demonstrated. If your prototype uses a single BTS7960, do not claim independent left/right drive until the actual motor-driver arrangement supports it.

## Suggested GitHub repository description

`ESP32 Bluetooth-controlled agricultural field assistant rover with geared motors, servo actuators and diaphragm pump control.`

Suggested topics: `esp32`, `bluetooth`, `arduino`, `agriculture-robot`, `embedded-systems`, `robotics`, `bts7960`, `servo-motor`, `motor-control`, `iot`.

## License

MIT License. See `LICENSE`.
