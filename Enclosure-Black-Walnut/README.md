# Lumina Black and Walnut

![Lamp](lamp_views.png)

A black metal frame with walnut sides, a walnut strip under the window and glowing silicone tubes in the box and at the back. It uses the [USB-C board](../PCB-V2-USB-C/README.md), so one USB-C cable powers it. The 12 V board does not fit this tray, because there is no hole for its jack. 300 x 196 x 246 mm including the tube, about 3.5 kg. `lumina_black_walnut_lamp.step` is the whole lamp.

## LEDs and tube

![Section](lamp_section.png)

- **Box:** two 256 mm pieces of the silicone tube, side by side, each with a 250 mm strip inside (5 V, 60 LED per metre). They sit on an aluminium bar along the bottom rear edge, tilted 45 degrees. The bar takes some heat away.
- **Back:** one 260 mm piece with a 250 mm strip inside, on the lower rear rail, 90 mm above the table. Three clips hold it, and it pulls out by hand.
- Tube needed: 772 mm, so about 800 mm with trimming. No piece can be shorter than 256 mm.
- All three strips share R, G and B on J5, so they show the same colour. The + wire of the back strip goes to `BACK`, so the back light can be switched off by itself. The other + wires go to `+5V`.
- These strips have 45 LEDs and draw up to 2.7 A at full white, about 1.1 A at the 40% limit. **Set `LAMP_LED_COUNT` to 45 and `LAMP_LEDS_PER_METRE` to 60 in `UsbPower.h`**, because the firmware expects 15 LEDs at 30 per metre.
- With a 30 LED per metre strip, each 250 mm piece has 7 LEDs. One piece in the box and one at the back make 14, and white may go up to 80%. The LEDs are then 33 mm apart, so separate dots may show. This was not simulated.
- Put a 4-pin plug in the back tube's wire so the tube can come right off. The plug is not in the model.

**Full white is limited to 40%.** The firmware does this when `LAMP_USB_POWER` is 1. Estimates in a 25 degree room, not measured:

| Brightness | Tubes in the box | Tube at the back |
|---|---|---|
| 100% | 75 to 91 C | 83 to 96 C |
| 50% | 50 to 58 C | 54 to 60 C |
| 40% | 45 to 51 C | 48 to 53 C |
| 30% | 40 to 45 C | 42 to 46 C |

One LED strip datasheet allows only 60 C.

In the simulation the dimmest part of each window is about 50% as bright as the brightest. The tubes in the box cost at least 18% of the light compared with bare strips.

## Measure before you make anything

1. **The tube:** height, width, flat bottom, wall and length. The clips, mounts, posts and end caps were drawn from a small shop photo.
2. **The strip:** it must be 10 mm wide to fit the tube. RGBW strips are often 12 mm.
3. **The sheets:** walnut plus white acrylic must go into a 6.2 mm slot. Sand the walnut's hidden rim 0.4 mm thinner and fill any gap with thin foam tape.

## Cut and make

| Part | Size in mm | Quantity |
|---|---|---|
| Opal acrylic, front and top | 270 x 130 x 3 | 2 |
| White acrylic, back | 270 x 130 x 3 | 1 |
| White acrylic, floor | 270 x 130 x 3 | 1 |
| White acrylic, side liner | 130 x 130 x 3 | 2 |
| Walnut side | 130 x 130 x 3 | 2 |
| Clear acrylic, front board | 296 x 153 x 3 | 1 |
| Solid walnut strip (no DXF, see the STEP file) | 300 x 48 x 12 | 1 |
| Aluminium LED bar (no DXF) | 244 x 40 x 2 | 1 |
| Steel leg (no DXF) | 18 diameter x 77 | 4 |

Print the parts in `3d_print/` in PETG. The number at the end of each name is how many. No supports needed if the LED mounts lie on their side.

Cut the vinyl with a knife plotter, never a laser: laser-cutting PVC vinyl gives off toxic gas.

## Buy

- Black 2020 extrusion with M5 tapped ends: four 260 mm, eight 120 mm
- Eight corner cubes, four 16 mm rubber feet, four M5 x 58 studs
- T-nuts: six M5, seven M4
- Screws: seven M4 x 8 countersunk black, four M5 x 12, two M5 x 10, six M3 x 10 for the LED mounts, three M3 x 20, four nylon M3 x 8, four 3 x 12 wood screws
- 5 V 4-wire common-anode RGB strip, 60 LED per metre, 10 mm wide: 750 mm
- 4-core cable, 12 mm push button, USB-C 5 V 3 A charger, C-to-C cable with a plug body up to 12.5 x 7 mm
- SHT3X-DIS temperature and humidity sensor, 12 x 12 mm, 3-5 V. Photo and wiring: [`components/溫濕度傳感器`](components/溫濕度傳感器/README.md)
- Black aluminium standoffs, M3 x 12, outer diameter 5 mm: 10. Photo: [`components/鋁柱`](components/鋁柱/README.md)
- M3 half-thread hex screws, 12.9 grade: 100 of M3 x 35 and 50 of M3 x 50. Photos: [`components/螺絲`](components/螺絲/README.md)
- 360 degree damping hinge, holeless stainless steel, 2.0 N·m, between the bracket and the lamp body. Drawing: [`components/轉軸`](components/轉軸/README.md)
- 5506 photoresistor, 10 pieces. Specs: [`components/光敏電阻`](components/光敏電阻/README.md)
- E54-24LD12C 24 GHz presence radar, 3.0 to 3.6 V, UART. Specs and pins: [`components/毫米波雷達`](components/毫米波雷達/README.md)
- Black 2020 corner brackets with covers for the feet: each set has one bracket, one cover, two black M5 x 8 screws and two M5 T-nuts. Photo: [`components/直角角碼`](components/直角角碼/README.md)
- Dark acrylic 2020 2-hole L connecting plate, for the middle joint. Photo: [`components/亞克力連接片`](components/亞克力連接片/README.md)
- Black small folding hook for 20 profile, with T-nuts and M4 screws. Photo: [`components/掛鉤`](components/掛鉤/README.md)

## Use and open

- **Front board:** lift it straight up by its top edge. It drops into two side guides and a groove in the walnut, with no magnets.
- **PCB:** undo the four tray screws from below.
- **Panels:** undo the top corners, lift the top frame and slide the panels up.

## Not checked

Nothing has been built. A steady forward pull of about 10 N (1 kg) at the top could tip the lamp. Temperatures, brightness, clip grip, strength and Wi-Fi range are estimates or untested. Have someone qualified check the design before you use it.
