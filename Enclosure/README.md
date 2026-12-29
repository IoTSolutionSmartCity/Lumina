# Lumina V2 lamp body

![Lamp](lamp_views.png)

The shape follows the V1 photos. V1's real sizes are not recorded, so every size here is an estimate. **Measure your V1 lamp before you cut or order anything.**

`lumina_v2_lamp.step` is the whole lamp. It opens in most CAD programs.

## Where the LEDs go

![Section](lamp_section.png)

- Two 250 mm lengths of 12 V, 60 LED per metre strip, side by side, 17 mm apart centre to centre.
- They stick to a 260 x 30 x 2 mm aluminium bar, which spreads their heat.
- The bar runs along the bottom rear edge inside the box, tilted 45 degrees, facing the front top edge. Two printed brackets hold it.
- The LEDs are about 120 mm from both glowing panels.

Why there:

1. The bar is the same distance from the front and the top, so both are equally bright.
2. The LEDs are 16.7 mm apart and 120 mm away, so single dots should not show.
3. The LEDs do not sit behind the front panel, so there is no bright line across the logo.

In a light simulation the dimmest part of each window is about 60% as bright as the brightest. More rows in other places barely improved that. Brightness on a real lamp has not been measured.

Cut the strip only at its marked cut lines. Connect both strips in parallel to J5: +12V, R, G, B.

## Box

| Part | Size in mm | Quantity |
|---|---|---|
| 2020 extrusion, 6 mm slot | 260 | 4 |
| 2020 extrusion, 6 mm slot | 120 | 8 |
| 20 mm corner cube | | 8 |
| Opal acrylic, front and top | 270 x 130 x 3 | 2 |
| White acrylic, back | 270 x 130 x 3 | 1 |
| White acrylic, floor, with wire hole | 270 x 130 x 3 | 1 |
| White acrylic, sides | 130 x 130 x 3 | 2 |
| Tinted acrylic, front plate | 310 x 175 x 3 | 1 |
| Leg rod, 16 mm diameter | 144 | 4 |
| Cross rod, 10 mm diameter | 320 and 152 | 2 of each |
| LED bar, aluminium | 260 x 30 x 2 | 1 |

Also needed: flanged feet, rod clamps, slot gasket (the 3 mm panels are loose in the 6 mm slots) and screws. Use nylon M3 x 8 screws for the board, because two of them are about 10 mm from the antenna.

Design rules to keep if you change the size:

- **Back, sides and floor: matt white and opaque.** In the simulation, grey walls gave about 40% less light.
- **Front and top: opal, not clear.** Clear acrylic shows every LED.
- **Keep the board outside the light box.** It hangs in a plastic tray underneath, where it makes no shadow and stays away from the LED heat.
- **Keep the tray plastic,** with at least 15 mm between the antenna and any metal. The model has 24 mm.
- **USB-C, 12 V jack and button face the rear.**

## Front plate and magnets

![Magnet mount](magnet_section.png)

- A ledge on each side block carries the plate's weight. The magnets only hold it flat, because sideways a magnet holds only about 15% of its rated pull.
- A 4 mm lip stops the bottom edge from sliding forward.
- The magnets go into the side blocks from behind, so pulling the plate cannot pull them out.
- Steel discs are screwed through the plate, not glued.

| Buy | Quantity |
|---|---|
| Neodymium disc magnet, 10 x 3 mm, N42 | 4 |
| Steel disc, 16 x 3 mm, threaded M3 hole in the centre, magnetic steel (not 304 stainless) | 4 |
| Black M3 x 6 button screw, for the plate | 4 |
| Black M5 x 8 button screw and M5 T-nut, for the side blocks | 4 of each |

To take the plate off, hold the frame with one hand, pull the top of the plate forward, then lift it off the ledge. Do not use stronger magnets: in a simulation, 12 x 5 mm ones tipped the lamp before they let go.

Test one magnet and disc with 0.8 mm of plastic between them before you print both blocks. Do not overtighten the plate screws, because acrylic cracks.

## Files to make it

- `laser_cut_3mm_acrylic/`: DXF files in millimetres. `cut_2` in a name means cut two.
- `3d_print/`: tray (one, PETG), LED bracket (two) and side block (two). No supports needed.
- `vinyl_cut/`: black border and lettering. Cut vinyl with a knife plotter, never a laser: laser-cutting PVC vinyl gives off toxic gas.

## Not checked

Nothing has been built. Before ordering, compare the tray's USB-C, jack and button openings with the real parts. LED temperature, Wi-Fi range and strength are untested. Have someone qualified check the design before you use it.
