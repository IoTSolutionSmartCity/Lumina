# Lumina Wood

![Lamp](lamp_views.png)

A second lamp body for the same V2 board: walnut sides, one bent opal hood, and a front plate that drops into slots. 300 x 126 x 168 mm, about 1.2 kg. `lumina_wood_lamp.step` is the whole lamp.

## Where the LEDs go

![Section](lamp_section.png)

- Two 250 mm lengths of 12 V, 60 LED per metre strip on a small aluminium roof in the middle of the floor. One strip leans 30 degrees to the front, one 30 degrees to the back.
- The front, top and back all glow. The back throws a soft light on the wall.
- In a simulation the dimmest part is 40% as bright as the brightest on the front and back, and 57% on the top. The front is brighter near the bottom.
- For true warm white, use an RGBW strip on J5 and set `LAMP_HAS_WHITE` to 1 in the firmware.

## Cut

The number after `cut` in each file name is how many to make.

| File in `cut/` | Material |
|---|---|
| `cheek_outer`, `cheek_inner`, `skirt_front`, `skirt_back` | 6 mm walnut-faced plywood |
| `floor` | 6 mm birch plywood, painted matt white |
| `hood_opal3_flat` | 3 mm opal acrylic, 287 x 303.3 mm, two 90 degree bends 107.8 mm from each long edge |
| `end_liner` | 3 mm matt white acrylic |
| `front_plate` | 3 mm clear acrylic |
| `led_roof_alu2_flat` | 2 mm aluminium 5052, 260 x 56 mm, one 60 degree bend. Drill its two holes after bending. |

Ask the bending shop to confirm the hood length with a test bend. Measure your plywood first: the slots are 6.2 mm wide.

## Print

One tray and four corner brackets in PETG. Two LED saddles in ABS, because the aluminium above them gets warm. No supports needed.

## Buy

- 12 brass M3 inserts, 4.6 x 5 mm
- M3 screws: eight 8 mm, four 10 mm, four 12 mm, two low-head 8 mm
- Four nylon M3 x 8 mm screws for the board
- 12 mm push button, wood glue, vinyl lettering (no cut file yet)

## Put it together

1. Glue each inner cheek to its outer cheek, then fit the inserts.
2. Screw the saddles, LED roof and brackets to the floor, then fit one cheek.
3. Slide in the skirts, liners and hood, then fit the other cheek.
4. Screw the tray on from below.
5. Drop the front plate into its slots.

To reach the board, undo the four screws underneath, slide the tray forward 4 mm and lower it. Leave slack in the LED wires.

## Check on the first one you build

- **Heat:** run full white for an hour and measure the aluminium and hood before you leave it on alone. The estimate is only 10 to 15 degrees C above the room.
- **Tipping:** a steady push of about 4 N (400 g) at the top from behind could tip it forward.
- Wi-Fi range, real brightness and strength are untested. Have someone qualified check the design before you use it.
