# Lumina V2 lamp controller

One 50 x 78 mm, two-layer board that replaces the dev board, buck module and V1 PCB. The ESP32 antenna sticks out about 6 mm past the top edge on purpose.

![Board](lumina_v2_board.png)

Open `lumina_v2.kicad_pro` in KiCad 10. The schematic is also in `lumina_v2_schematic.pdf`. The reason for each part is in [WHY_THIS_DESIGN.md](WHY_THIS_DESIGN.md).

## Open it in 嘉立创EDA

1. Open 嘉立创EDA专业版 and go to the start page (开始页).
2. Choose the KiCad import and select `jialichuang_eda/lumina_v2_for_jialichuang_eda.zip`. Do not unzip it.
3. Copper areas are rebuilt on import. Run the design-rule check (DRC) and compare the board with `lumina_v2_board.png`.

The files in the zip are saved in the KiCad 6 format, because 嘉立创EDA's guide does not accept KiCad 10 files. Read back in KiCad, the copy gives the same connections, parts, Gerbers and drill files as the original. The import into 嘉立创EDA itself has not been tested.

If the import fails, open `fabrication/lumina_v2_gerbers.zip` in its Gerber viewer. That shows the board but cannot be edited as a schematic. To order from JLCPCB, use the files in `fabrication/`, not an imported copy.

## Limits

- Input: 12 V DC, 5.5 x 2.1 mm plug, centre positive.
- LED strip: 12 V common-anode RGB or RGBW, 3 A in total and 2 A on any one colour. These are design figures, not measurements.
- USB-C powers the ESP32 for flashing. It never powers the strip.

## What V1 got wrong and what V2 does

| V1 | V2 |
|---|---|
| The MOSFET ground is not connected to the power jack. LED current returns through the dev board's ground pins and the buck module. | One ground plane from the MOSFETs to the jack. |
| Every power track is 0.254 mm wide, good for roughly 1 A. | Copper areas for 12 V and each colour. |
| No fuse, reverse-polarity protection, surge clamp or bulk capacitor. | 4 A fuse, P-MOSFET, TVS diode, 470 uF. |
| R5 and R6 swap jobs compared with R1 to R4. Fitting all three channels alike breaks blue. | All four channels are identical. |
| The PCB drives GPIO 1, 2, 42. The firmware drives 10, 11, 9. | The PCB matches the firmware. |
| Three colours, no button, no mounting holes. | RGBW, lamp button, reset button, four M3 holes. |

## Pins

| Function | GPIO |
|---|---|
| Red, green, blue, white | 10, 11, 9, 12 |
| Lamp button, and BOOT when held during reset | 0 |
| Status LED | 48 |
| USB D-, D+ | 19, 20 |
| Spare, on J4 | 17, 18 |

A short press of the lamp button turns the lamp off, then back on with the same colour or effect. It is ignored while the lamp is in setup. J3 takes an external button in parallel.

Set `LAMP_HAS_WHITE` to 1 only with an RGBW strip. With an RGB strip it must stay 0, or white turns dark. In the Arduino IDE, enable "USB CDC On Boot".

## Before you order

The files for JLCPCB are in `fabrication/`: Gerbers, parts list and placement.

Electrical and design-rule checks pass, but no board has been built. Check these by hand:

1. Compare the datasheet drawing of J1 (jack) with its footprint. J5 and D4 have been compared, and J5 has side wire entry.
2. Check part rotation and stock in the JLCPCB preview. The placement was checked against their drawings for all parts except U2, U3, C1, D2, D3 and F1.
3. D4 is run from 3.3 V, below its listed 3.7 V minimum. Espressif's DevKitC-1 does the same.
4. Keep metal at least 15 mm away from the antenna. The V1 frame is metal, so test Wi-Fi in the frame.

## First power-up

1. USB only: check 3.3 V on J4, then flash the firmware.
2. 12 V from a bench supply limited to 200 mA, no strip: check +12V on J5.
3. Connect the strip and test each colour alone.
4. Run full white for 10 minutes and check that Q1 to Q5 are not too hot to touch.

## Sources

- [AP63203 regulator datasheet](https://cdn.sparkfun.com/assets/e/3/d/9/d/AP63200-AP63201-AP63203-AP63205.pdf)
- [ESP32-S3 schematic checklist](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/schematic-checklist.html) and [PCB layout guide](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32s3/pcb-layout-design.html)
- [ESP32-S3-DevKitC-1 pin tables](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.0.html)
- [AO3400A MOSFET](https://www.lcsc.com/product-detail/C20917.html)
