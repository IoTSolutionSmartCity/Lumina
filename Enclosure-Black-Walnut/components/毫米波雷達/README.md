# E54-24LD12C millimetre-wave radar

![Specs](E54-24LD12C-參數.jpg)

![Pins](E54-24LD12C-腳位.jpg)

Bought: **E54-24LD12C**, low-power human presence sensing. 24 GHz, UART.

| Spec | Value |
|---|---|
| Size | 19 x 16 mm |
| Range | 6 m |
| Angle | ±60° |
| Serial | 115200 baud |
| Current | 65 µA |
| Frequency | 24 GHz |
| Voltage | 3.0 to 3.6 V, typical 3.3 V |
| Antenna | PCB antenna |
| Interface | UART |
| Temperature | -40 to +85 °C |

J2 is the working header:

| J2 | Name | Use |
|---|---|---|
| 1 | 3V3 | Power, 3.0 to 3.6 V |
| 2 | GND | Ground |
| 3 | OT1 | UART TX, 0 to 3.3 V |
| 4 | RX | UART RX, 0 to 3.3 V |
| 5 | OT2 | High when a person is present, low when nobody is there |

J1 is the SWD debug header. Power this module from 3.3 V only. 5 V is outside its range.

On the USB-C board, J4 can give 3V3 and GND. J4 TX and RX are the ESP32 serial pins, and IO17 and IO18 are planned for the temperature and humidity sensor. The firmware does not read this radar yet.

Keep the antenna face clear. Plastic is fine. Metal in front of it blocks the 24 GHz beam.
