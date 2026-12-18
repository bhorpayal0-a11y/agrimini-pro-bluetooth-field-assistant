# Bluetooth command protocol

Pair with Bluetooth Classic device name `AgriMini-Pro`. Use a terminal app that
sends newline-terminated text.

| Command | Function |
|---|---|
| F | Forward |
| B | Reverse |
| L | Pivot/turn left |
| R | Pivot/turn right |
| S | Stop drive |
| P1 | Pump ON |
| P0 | Pump OFF |
| A90 | Servo 1 to 90 degrees |
| B45 | Servo 2 to 45 degrees |
| X | Emergency stop (drive and pump off) |

The device replies with `OK:<command>` or an `ERR:` response.

The Bluetooth Classic SPP implementation is for supported original ESP32
variants. If your board is ESP32-C3 or another variant without Bluetooth Classic,
use BLE and replace the `BluetoothSerial` transport.
