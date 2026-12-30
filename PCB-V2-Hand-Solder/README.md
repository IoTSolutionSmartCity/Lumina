# Lumina V2 lamp controller, hand-solder version

You solder 31 parts with a normal iron, then plug in a ready-made ESP32-S3 board. The resistors, the capacitors and the fuse have legs (插件). Eight small parts lie flat on the board: J2, D1, D2 and Q1 to Q5. It does the same job as the [SMT version](../PCB-V2-USB-C/README.md): one USB-C cable for the lamp, a 5 V LED strip and a back light with its own switch. The size, screw holes, USB-C position and LED terminal are the same too.

![Board](lumina_v2_hand_board.png)

No board has been built yet. The electrical and design-rule checks pass.

## Check your ESP32 board first

Do this before you order anything.

| Check | It must be |
|---|---|
| Pins | Two rows of 22 |
| Distance between the rows, centre to centre | 25.4 mm (V1 used the same) |
| Width of the board | 29 mm or less |
| Pin names | Same order as printed on this PCB: `3V3` top left, `5V` and `GND` bottom left, with the antenna at the top |

## Order

- **PCB:** upload `fabrication/lumina_v2_hand_gerbers.zip`. 2 layers, 1.6 mm, no SMT.
- **Parts:** the table below. Buy a few spare transistors.
- **LED strip and charger:** the same as for the [SMT version](../PCB-V2-USB-C/README.md#what-to-buy). Use a 3 A cable of 1 m or shorter. With a weak charger and a long thin cable, the ESP32 may restart.

### Resistors and capacitors, with legs

| Part | Value | Quantity | What fits |
|---|---|---|---|
| R3, R4 | 5.1k | 2 | 1/4 W, body up to 6.5 x 2.5 mm. Use 5.1k only, or the charger may not turn on. |
| R7, R8, R9, R10 | 100 ohm | 4 | the same size |
| R11, R12, R13, R14, R17, R18, R19 | 10k | 7 | the same size |
| C2, C14, C15 | 100 nF, marked `104` | 3 | Ceramic, legs 5 mm apart. Closer legs can be bent. |
| C3 | 10 uF, 10 V or more | 1 | Round, up to 5 mm wide |
| C1 | 100 uF, 10 V or more | 1 | Round, up to 8 mm wide |

### Other parts

| Part | Value | Quantity | 立创商城 number |
|---|---|---|---|
| J2 | USB-C socket, 6 pins, power only | 1 | C283540 |
| F1 | JK30-185 resettable fuse (自恢复保险丝), legs 5.1 mm apart | 1 | C369103 |
| D1 | SMAJ6.0A | 1 | C223993 |
| D2 | SS34 | 1 | C8678 |
| Q1, Q2, Q3, Q4 | AO3400A | 4 | C20917 |
| Q5 | AO3401A | 1 | C15127 |
| J6, J7 | 22-pin socket, 2.54 mm | 2 | C2886702 |
| J3 | 2-pin header | 1 | C492401 |
| J5 | 5-way screw terminal, 5.08 mm | 1 | C2927513 |

## Solder it

You need a temperature-controlled iron, thin solder, flux, tweezers and a multimeter.

1. **J2 first**, while there is space around it. Solder the four metal tabs, then the six pins with flux. Remove bridges with solder wick.
2. **D1 and D2. The stripe on D1 points right and the stripe on D2 points left**, as printed on the board.
3. **Q1 to Q5:** they fit only one way. **Q5 is the AO3401A.** It looks the same as the others, so keep it apart.
4. **Resistors:** no direction. Lay them flat, because the ESP32 board sits above them. Check each value with the multimeter first. Cut the legs short underneath.
5. **C2, C14, C15 and F1:** no direction. Do not push the body of F1 down onto the board or cover it. It gets hot when it trips.
6. **C3 and C1:** the long leg goes in the hole marked `+`. The stripe on the can is the minus side. **The wrong way round, they can burst.**
7. **J6 and J7:** push both sockets onto the ESP32 board's pins, put them in the PCB, and solder them. This keeps them straight. Then unplug the ESP32 board.
8. **J3 and J5:** the wire holes of J5 face the right edge.

## Test it before you plug in the ESP32 board

1. **No power.** On J5, measure from `+5V` to the lower pin of J3, which is GND. It must not beep. Check `R`, `G`, `B` and `BACK` to GND the same way.
2. **USB-C power, no ESP32, no strip.** J5 `+5V` to GND should read about 5 V. The socket pin `5V` should read about 4.7 to 5 V. `BACK` should read about 0 V.
3. **Unplug the power**, then plug in the ESP32 board with its antenna at the `ANTENNA END`. Check that `5V` meets `5V`. **The wrong way round can destroy it.**

## Flash the firmware

1. Take the ESP32 board out, or unplug the lamp's USB-C cable. **Never use both USB cables at the same time.**
2. Set `LAMP_USB_POWER` to 1, as described in the [SMT version](../PCB-V2-USB-C/README.md#firmware). Without it, the LEDs still work but the brightness limit and the back light do not.
3. Flash through the ESP32 board's own USB port, with the same settings as V1.

The lamp's USB-C socket only gives power. It cannot flash the ESP32.

## Connect the LEDs

| J5 | Front strip | Back strip |
|---|---|---|
| `+5V` | + wire | not connected |
| `R`, `G`, `B` | R, G, B wires | R, G, B wires |
| `BACK` | not connected | + wire |

Test each colour alone, then switch the back light off and on. Then run full white for an hour in the closed lamp and check that nothing is too hot to touch.

## Limits

- **20 LEDs at most**, because of the fuse. The firmware expects 15.
- **Use JK30-185 for F1.** JK30-160 also works with 15 LEDs. JK30-125 fits the holes, but it can only hold about 0.96 A at 50 °C, and the lamp uses 0.83 to 0.98 A at full white. It may switch the lamp off by itself. JK30-200 and larger are too wide.
- **If the fuse trips**, the lamp goes dark. Unplug it, find the fault, wait a few minutes and plug it in again.
- JK30-185 trips at 3.7 A or more, so with a 3 A charger the charger itself usually stops a short circuit first. The SMT version also has an electronic limit.
- F1 is up to 20.2 mm tall. The Black & Walnut lamp has 24.5 mm there.
- The ESP32 board stands about 16 mm above this PCB. The Black & Walnut lamp has 24.5 mm there. The fit was checked by numbers only, and not for the other lamps.

## Simulated, not built

The circuit was simulated from the connections in the PCB file, with typical and worst-case parts: power-on, dimming, back light and charger reading. The LED strip and ESP32 were estimates. The only weak point was the ESP32's 5 V pin, which can fall to about 3.9 V with a 4.75 V charger and a poor cable. The copper loses at most 19 mV on any path at 20 LEDs.

## Why it is designed this way

- **Plug-in ESP32 board:** it already has the 3.3 V supply, the buttons, the status LED and a USB port for flashing. That removes about 20 parts, including the hardest ones.
- **USB-C socket with 6 pins:** the lamp needs only power here, and these pins are larger and further apart.
- **R3 and R4** tell the charger to turn on. **R17, R18, C14 and C15** let the ESP32 read how much current the charger can give.
- **D1** absorbs voltage spikes. **D2** stops the ESP32's own USB port from feeding the lamp's USB-C socket and the strip.
- **Q1 to Q3** dim red, green and blue. R11 to R13 keep them off while the ESP32 starts.
- **Q4 and Q5** switch the back light on its + wire, because both strips share R, G and B.
- **No electronic power switch (U4):** its main pad is hidden under the chip, so a normal iron cannot reach it. C1 is smaller than before, so it no longer needs a slow start.
- **Tall capacitors at the left edge:** the ESP32 board would not fit above them. Only flat parts are under it.

## Pins

| Function | GPIO |
|---|---|
| Red, green, blue | 10, 11, 9 |
| Back light on | 12 |
| Charger current, CC1 and CC2 | 4, 5 |
| Lamp button | 0 |

`jialichuang_eda/` has a file to import into 嘉立创EDA if you want to edit the board. You do not need it to order.
