# Example ESP32 GPIO pin map

All pins below are illustrative placeholders and must be verified against the
specific ESP32 board, pin restrictions, and actual wiring.

| Function | Example GPIO |
|---|---:|
| Left BTS7960 RPWM | 25 |
| Left BTS7960 LPWM | 26 |
| Right BTS7960 RPWM | 27 |
| Right BTS7960 LPWM | 14 |
| Servo 1 signal | 18 |
| Servo 2 signal | 19 |
| Pump driver control | 23 |

BTS7960 enable pins (R_EN/L_EN) are not represented in this minimal sketch.
If your board requires those pins to be driven, wire them to a safe enable
arrangement and add explicit enable control to the firmware. Confirm the module
logic input voltage requirements.

Avoid ESP32 boot-strapping pins unless you understand their startup behavior.
Check the board pinout before connecting external circuitry.
