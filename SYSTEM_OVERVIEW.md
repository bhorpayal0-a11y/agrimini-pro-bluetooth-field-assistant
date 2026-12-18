# System overview

1. User pairs a phone or Bluetooth serial terminal with the ESP32.
2. User sends a newline-terminated command.
3. ESP32 parses the command and selects drive, servo, or pump action.
4. Motor PWM is sent to the configured H-bridge channels.
5. Servo PWM positions the two actuators.
6. Pump output controls an external MOSFET/relay driver.
7. If the Bluetooth command link is idle beyond the timeout, firmware stops
   the drive and switches the pump output off.

The current firmware is manual Bluetooth control. It does not implement
autonomous crop detection, GPS navigation, soil sensing, or automatic irrigation.
