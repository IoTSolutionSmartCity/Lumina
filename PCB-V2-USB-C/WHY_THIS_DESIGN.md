# Why the USB-C board is designed this way

Everything not listed here is the same as the 12 V board. See [its reasons](../PCB-V2/WHY_THIS_DESIGN.md).

## Power path

USB-C J2, then fuse F1, then two branches: U2 makes 3.3 V for the ESP32, and U4 feeds the LEDs.

| Part | Why it is there |
|---|---|
| F1, 4 A slow fuse | Last protection if something shorts. |
| D1, SMAJ6.0A | Clamps voltage spikes from the cable. It replaces the 12 V board's 15 V type. |
| U4, TPS259251 | An electronic switch for the LED power, explained below. |
| C1, 470 uF | Smooths the LED current pulses, so the charger sees a steadier load. |

The 12 V jack, the reverse-polarity MOSFET and the two supply diodes are gone. A USB-C plug cannot be reversed, and there is only one supply.

## Why U4 is needed

- **Gentle start.** USB devices may put only a small capacitance on the cable at plug-in. C1 is far larger, so U4 charges it over about half a second (set by C12).
- **LEDs off until the charger is known.** R16 holds U4 off until the firmware has read the charger.
- **Short circuits.** U4 limits the LED current to about 3.75 A (set by R15). This protects against a shorted strip. It does not keep the lamp under 3 A; the firmware limit does that.

## Reading the charger: R17, R18, C14, C15

A USB-C charger puts a voltage on the CC pin that shows how much current it can give. GPIO 4 and 5 measure it. The resistor and capacitor filter out the messages some chargers send on the same pin.

## Back light switch: Q4, Q5, R19

- Both strips share the R, G and B wires, so the back strip can only be switched on its own +5 V wire. Q5 does that.
- Q4 drives Q5, because a 3.3 V pin cannot switch 5 V fully off by itself. R19 keeps the back light off while the ESP32 starts.
- Q5 (AO3401A) is rated 4 A and has at most 60 mOhm. A back strip of 15 LEDs loses about 0.05 W in it.
- This uses the output that was W for white, so this board does not support RGBW strips. The 12 V board still does.

## Why 5 V only

The board never asks the charger for a higher voltage, because many chargers do not offer 12 V. This also means no charger should send more than 5 V.

## Board layout

- Power from the USB-C pads runs on both layers to F1, then through a wide copper area to U4 and J5.
- Extra ground vias sit under the USB-C socket, because the full LED current returns there.

## Estimates, not measurements

- 60 mA per LED at full white (check the datasheet of the strip you buy): 0.9 A for 15 LEDs, 2.7 A for 45.
- ESP32 and losses: about 0.3 A.
- U4 switches off if its input falls to about 4.1 V, so a long thin cable can make the LEDs flicker.

## Sources

- [TPS259251 datasheet](https://www.ti.com/lit/gpn/TPS25925): ramp time, current limit and voltage limits
- [USB-C current detection thresholds, TI TPS26750](https://ti.com/document-viewer/TPS26750/datasheet/GUID-2AD2F4E3-8F29-43D5-A443-ECF5E4BD5FB5)
