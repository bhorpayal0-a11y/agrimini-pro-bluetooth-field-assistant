# Components

| Qty | Component | Purpose |
|---:|---|---|
| 1 | Bluetooth Classic-capable ESP32 | Main controller and Bluetooth link |
| 4 | Geared DC motors | Four-wheel drive |
| 2 channels | H-bridge motor driver | Independent left/right drive control |
| 2 | Servo motors | Actuator / tool positioning |
| 1 | Diaphragm pump | Water pumping |
| 1 | Water tank, project-reported 5 L | Water storage |
| 1 | 7.4 V Li-ion battery, project-reported | Battery source; verify voltage compatibility |
| As needed | DC-DC converters, fuses, switch, wiring | Safe power distribution |

A BTS7960 module is one H-bridge channel. For independent left/right steering,
two channels are normally required. Confirm how many driver boards are physically
installed on your prototype. Do not claim two independent drive channels if
your hardware does not provide them.
