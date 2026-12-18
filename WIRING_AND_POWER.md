# Wiring and power architecture

## Power
- Battery -> fuse -> main switch / emergency stop -> motor-driver power input.
- Use a regulator appropriate for the ESP32 board's required input.
- Servos often need a separate regulated 5–6V supply sized for their stall
  current. Do not power servos from the ESP32 3.3V pin.
- The diaphragm pump needs a correctly rated MOSFET or relay driver and supply.
  Never connect pump motor current directly to an ESP32 GPIO.
- Use a flyback diode for a brushed DC pump/motor where required by the driver
  design; follow the MOSFET/relay module documentation.
- Join signal grounds appropriately, but route motor and pump current through
  appropriately sized power wiring, not through ESP32 ground traces.

## Motor drivers
A BTS7960 is a single H-bridge. For differential drive:
- Left motor pair -> left driver channel.
- Right motor pair -> right driver channel.
- Confirm that each driver can handle the combined motor operating and stall
  current for the two motors on that side.
- Wire motor pairs with polarity so both wheels on a side turn in the intended
  direction. Confirm mechanically with wheels lifted.
- Do not parallel motors until driver and supply ratings have been checked.

## Battery compatibility
The described 7.4V battery is not automatically suitable for 12V motors or a
12V pump. Check each motor/pump rated voltage. Use a suitable battery system or
regulated converter; do not over-voltage components.

## Servos
Connect servo signal to configured GPIO, servo supply to regulated supply, and
servo ground to common signal ground. Keep servo current off the ESP32 board's
regulator unless the regulator is explicitly rated for it.
