# Lumina V2 lamp controller, USB-C version

One USB-C cable powers the LEDs and the ESP32, and flashes the firmware. The board is 50 x 78 mm with the same holes, USB-C position and LED terminal as the 12 V board in [`PCB-V2`](../PCB-V2/README.md).

![Board](lumina_v2_usb_board.png)

Open `lumina_v2_usb.kicad_pro` in KiCad 10. The schematic is also in `lumina_v2_usb_schematic.pdf`. The reasons are in [WHY_THIS_DESIGN.md](WHY_THIS_DESIGN.md).

## What to buy

- **LED strip:** 5 V, 4-wire, common-anode RGB, 10 mm wide. **A 12 V strip will not work.** RGBW strips, WS2812B and other strips with a data wire will not work either.
- **Number of LEDs:** the firmware expects 15 in total, which is 250 mm of 60 LED per metre strip. For any other number, change `LAMP_LED_COUNT` in `UsbPower.h`. Too low a number can overload a laptop port.
- **Charger:** USB-C, 5 V 3 A, with a C-to-C cable. With 15 LEDs a 1.5 A charger is also enough.

## Connect the LEDs

The names are printed on both sides of the board. The terminal hides the ones on top, so read them from below.

| J5 | Front strip | Back strip |
|---|---|---|
| `+5V` | + wire | not connected |
| `R`, `G`, `B` | R, G, B wires | R, G, B wires |
| `BACK` | not connected | + wire |

## Back light on and off

The back light has its own switch and shows the same colour as the front. It lights only while the lamp is on, and the lamp remembers the setting after a restart.

- **Home app:** a second switch, Back Light.
- **Lumina app:** the Back light switch under Brightness. It appears only with this board.
- **Web page of the lamp:** the back light button.
- **Lamp button:** press twice quickly. The lamp blinks once.

## Current and brightness

15 LEDs of 60 mA draw 0.9 A at full white. The ESP32 adds about 0.3 A. The board is made for 3 A.

The board reads the charger's current from the USB-C plug.

| Charger | Limit for full white, 15 LEDs |
|---|---|
| USB-C, 3 A or 1.5 A | 40% |
| Laptop port, or a USB-A to C cable | 24% |

The slider still runs from 0 to 100%. White at 100% on the slider is the limit in the table. Single colours use less power, so on a USB-C charger red, green or blue alone still reaches full brightness.

The 40% is for heat, not current. It was estimated for 60 LED per metre inside the silicone tubes, and not measured. Strips with more space between the LEDs run cooler, so the value can be higher. It is `LAMP_LIGHT_LIMIT_PERCENT` in `UsbPower.h`.

## Firmware

Set `LAMP_USB_POWER` to 1:

- Arduino IDE: change the line near the top of `esp32s3_homekit_builtin_led.ino`. Also enable "USB CDC On Boot".
- PlatformIO: add `-DLAMP_USB_POWER=1` to the `build_flags` of `esp32s3_n16r8`.

If you forget, the LEDs stay off. Leave it at 0 for the V1 and 12 V boards.

| Function | GPIO |
|---|---|
| Red, green, blue | 10, 11, 9 |
| Back light on | 12 |
| Charger current, CC1 and CC2 | 4, 5 |
| LED power on | 6 |
| Lamp button, and BOOT when held during reset | 0 |
| Status LED | 48 |
| USB D-, D+ | 19, 20 |
| Spare, on J4 | 17, 18 |

## Order it with every part fitted (SMT)

All 53 parts have a 立创商城 number, including the connectors. The LED strip, wires, charger and outside button are not on the board.

**From 嘉立创EDA**

1. Import `jialichuang_eda/lumina_v2_usb_for_jialichuang_eda.zip` with the KiCad import. Do not unzip it.
2. Click a few parts. Each should show a number such as `C2913202` under `Supplier Part`.
3. Run the design-rule check (DRC) and compare the board with the picture above.
4. Export the BOM. If the numbers are missing, use the files below.

This import has not been tested. 嘉立创's guide names KiCad 5.1 and 5.9 and does not say whether part numbers are kept.

**From the ready-made files**

Upload these on the 嘉立创 SMT order page:

| File in `fabrication/` | Use |
|---|---|
| `lumina_v2_usb_gerbers.zip` | The board |
| `lumina_v2_usb_bom.csv` | BOM, with the 立创商城 numbers |
| `lumina_v2_usb_placement.csv` | Placement (坐标文件) |

**Before you pay**

1. Choose assembly on the top side, and ask for the through-hole parts (插件) too: C1, J3, J4 and J5.
2. Check that every part is in stock.
3. Check each part below in the preview, and rotate it if it is wrong. The files use KiCad's angles, and 嘉立创's can differ.

| Part | Correct position |
|---|---|
| U1 | Antenna over the top edge of the board |
| U2, U3, U4 | Pin 1 dot beside the small triangle, top left |
| Q1 to Q4 | Two legs on the left, one on the right |
| Q5 | One leg at the top, two at the bottom |
| D1 | Stripe at the top |
| D4 | Cut corner at the bottom right |
| C1 | Stripe (minus) on the right, away from the `+` |
| J2 | Opening at the left edge |
| J5 | Wire holes at the right edge |

## Before you order

Electrical and design-rule checks pass. No board has been built.

1. J5 and D4 were compared with their datasheet drawings. J2 (USB-C) and U4 (power switch) were not, so compare those.
2. D4 is run from 3.3 V, below its listed 3.7 V minimum. Espressif's DevKitC-1 does the same.
3. Have someone qualified check the power section and the heat in the lamp.

## First power-up

1. No strip. Plug into a laptop, check 3.3 V on J4, then flash the firmware.
2. Use the 3 A charger. Check 5 V between +5V and GND at J5. The serial log should say `USB-C brightness limit: 40%`.
3. Connect the strips and test each colour alone. Then switch the back light off and on.
4. Run full white for an hour in the closed lamp. Check that F1, U4 and the tubes are not too hot to touch.
5. If the LEDs switch off and on by themselves at high brightness, the cable is losing too much voltage. Use a shorter 3 A cable.
