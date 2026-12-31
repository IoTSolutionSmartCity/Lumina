# SHT3X-DIS temperature and humidity sensor

![SHT3X-DIS](SHT3X-DIS-12x12mm-3-5V.png)

I2C module, 12 x 12 mm. Working voltage **3-5 V**.

| Pin | Connect on the USB-C board, J4 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | IO17 |
| SCL | IO18 |

Power it from 3.3 V on J4. That is inside 3-5 V, and it keeps SDA and SCL at 3.3 V for the ESP32. Do not power this module from 5 V on this lamp: many of these boards pull SDA and SCL up to VCC.

Keep the sensor opening in free air, away from the LED tubes. The firmware does not read it yet.
