# Testing and calibration

1. Identify the exact ESP32 module and confirm Bluetooth Classic support.
2. Verify GPIO assignments and driver input labels before connecting power.
3. Test Bluetooth connection and command parsing with motor power disconnected.
4. Test each servo with no mechanical load; verify safe travel range.
5. Test pump output using a meter or driver indicator before connecting pump.
6. Lift the wheels and test each drive direction at low PWM.
7. Confirm left/right motor pair polarity and steering response.
8. Test Bluetooth timeout by disconnecting the phone; confirm drive and pump stop.
9. Test physical emergency stop independently from firmware.
10. Measure driver and motor temperature/current under representative load.

Do not operate the rover near people, animals, water edges, or crops until
electrical and mechanical safety checks are complete.
