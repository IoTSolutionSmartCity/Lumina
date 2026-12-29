# Why the V2 board is designed this way

Four problems in V1 decided most of the design: LED current ran through the dev board, there was no protection on the 12 V input, the power tracks were thin, and the board used different GPIO pins from the firmware.

## 12 V input: J1, F1, Q5, D1, C1

Current flows through F1, then Q5. D1 and C1 sit between the protected 12 V and ground.

| Part | Why it is there |
|---|---|
| F1, 4 A slow fuse | A shorted LED strip can heat a wire until it burns. The fuse is rated just above the 3 A limit. Slow type, because charging C1 causes a short current peak at plug-in. |
| Q5, AO4407A P-MOSFET | Blocks a plug with reversed polarity. A diode would do the same job but lose about 0.5 V, which is 1.5 W of heat at 3 A. |
| D1, SMAJ15A | Clamps voltage spikes at about 24 V. The LED MOSFETs are rated for 30 V. |
| C1, 470 uF | Supplies the fast current pulses of the PWM, so the 12 V line and the adapter cable stay quiet. |

## 3.3 V supply: U2, L1, D2, D3

- **A switching regulator, not a linear one.** At 0.5 A, a linear regulator from 12 V to 3.3 V turns about 4.4 W into heat. That is too much inside a closed box.
- **One step, 12 V to 3.3 V.** V1 went from 12 V to 5 V in a buck module, then to 3.3 V on the dev board. One step has fewer parts and less heat.
- **AP63203** accepts up to 32 V and gives up to 2 A. Espressif asks for at least 0.5 A for the ESP32-S3.
- **D2 and D3** let either 12 V or USB power the ESP32. You can flash it from a laptop with no adapter. They also stop 12 V from reaching the laptop, and stop USB from trying to power the LED strip.

## ESP32-S3 module: U1

- **A module, not a bare chip.** The antenna, crystal and flash are already inside and tuned.
- **The N16R8 version** is the same as your V1 dev board, so the firmware keeps its memory settings.
- **The antenna sticks out past the board edge.** Copper or board material near an antenna weakens Wi-Fi and Bluetooth.
- **R1 and C9 on EN** hold the chip in reset for a moment until 3.3 V is steady.

## LED outputs: Q1 to Q4

- **Switches on the ground side.** Your strip is common anode: +12 V is shared and each colour is pulled to ground. An N-MOSFET on that side can be driven straight from a 3.3 V pin.
- **AO3400A** has its resistance specified at 2.5 V on the gate, so 3.3 V turns it on properly. Many common MOSFETs need 10 V.
- **100 ohm at each gate** softens the switching edge and reduces radio noise.
- **100 k from each gate to ground** keeps the LEDs off while the ESP32 starts and its pins are not yet driven.
- **Four channels.** An RGB strip makes a poor white. The fourth channel lets you use an RGBW strip later. Leave it empty with an RGB strip.
- **GPIO 10, 11, 9, 12** match the firmware and sit next to each other on the module, which keeps those four tracks together.

## USB-C: J2, U3, R3 to R6

- **R3 and R4, 5.1 k:** a USB-C charger or laptop gives no power to a device without them.
- **U3** protects the ESP32 from static when someone touches the plug.
- **No USB serial chip.** The ESP32-S3 has USB built in.

## Board layout

- **Two layers** are enough and the cheapest to make.
- **Ground fills most of the bottom layer.** LED current returns straight from the MOSFETs to the jack and stays out of the ESP32 area. This is the main fix over V1.
- **Wide copper areas carry 12 V and the four colours.** V1 used 0.254 mm tracks, good for roughly 1 A.
- **Power sits at the bottom, radio at the top.** The noisy parts are far from the antenna.
- **The regulator parts are packed close together.** The loop of C3, U2 and L1 switches fast and makes radio noise if it is large.
- **Jack and USB on the left edge, LED terminal on the right edge.** Cables enter from one side and leave from the other.
- **50 x 78 mm** is as wide as V1 and 22 mm shorter. Four M3 holes sit 4 mm in from the edges.

## Limits

3 A total and 2 A per colour are design figures. No board has been built or measured yet.
