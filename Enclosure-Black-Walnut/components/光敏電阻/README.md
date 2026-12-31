# 5506 photoresistor

![5506 photoresistor](5506-光敏電阻-10個-參數.jpg)

Bought: **5506**, 10 pieces. Light dependent resistor, 5 mm package.

| Spec | Value |
|---|---|
| Max voltage | 150 VDC |
| Max power | 100 mW |
| Ambient temperature | -30 to +70 C |
| Spectral peak | 540 nm |
| Light resistance | 4 to 7 kΩ |
| Dark resistance | 0.5 MΩ |
| Response time | rise 30 ms, fall 30 ms |

It has two leads and no polarity. Read it with a resistor divider into an analog pin on the ESP32. Keep the face toward room light, not toward the LED tubes.

J4 spare pins IO17 and IO18 are already planned for the temperature and humidity sensor. The firmware does not read this photoresistor yet.
