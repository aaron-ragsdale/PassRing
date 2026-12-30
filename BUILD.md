# OpenSportSense PassRing • Rev C

Start with Wiring.pdf for the pin map, parts, power checks and printable cable labels. This is a prototype for bench testing. Hardware performance and electrical load limits have not been validated.

## Edit and inspect

Open PassRing.kicad_pro in KiCad 10. Keep Ring.pretty and fp-lib-table beside it. Print Fit.pdf at 100% and check the 138 mm width and 100 mm height with a ruler. Test the actual ESP32 before ordering. Headers have 15 pins each, 2.54 mm pitch, 25.64 mm row separation. Test the USB cable and socket heights. Board.png is a bare-board render. The 3D viewer may show SMD models on combined footprints.

Enclosure.dxf uses mm and a lower-left origin, viewed from the component side. Six 3.2 mm bores have centers at (65,96), (112,96), (42,4), (134,4), (5,96) and (5,4). Allow clearance for plug bodies, cable bends and the antenna notch.

## Board fabrication

PassRing-C-JLCPCB.zip contains the two copper layers, two mask layers, two silkscreens, board outline and plated and nonplated drills. Use the Gerber ZIP for the fabrication quote. Suggested prototype stack is 1.6 mm FR4 and 2 oz outer copper for power margin. Confirm the fabricator accepts the 0.20 mm design clearance and drill sizes for that copper weight. Check that its preview shows the antenna notch, all holes and the 138 × 100 mm envelope.

The 5 V strip branches use 3.2 mm front copper and ground pours. They share J17 with the logic and emitters. No onboard regulator, fuses or reverse-polarity circuit are fitted. Keep the 12 V input physically incompatible with J17. For 50 pixels per side, plan around up to 6 A for LED loads alone at 60 mA per pixel. An external 5 V buck rated for at least 8 A continuous under actual cooling conditions is a starting point for that scenario. Verify the pixel data sheet, wiring, connectors, fusing, thermal rise and voltage drop. The VH family rating depends on wire size and contact selection. Re-evaluate before increasing the load. If larger strips require separate power injection, use a suitably fused external distribution harness and avoid unintended parallel feeds. Do not run strip power through USB.

## Population

For hand assembly use PassRing-C-BOM.csv as the value list. Also obtain the headers, socket, removable buffer and harness parts listed in Wiring.pdf. For automated partial assembly upload PassRing-C-BOM.csv and PassRing-C-CPL.csv. They include the 44 resistors, 13 capacitors, 8 diodes and 6 MOSFETs. All 71 are placed on top. Review current stock, pricing, rotation and paste with the assembler. Each SOT-23 single drain pad is on the left as seen in Board.png. The through-hole alternative uses D, S, G left to right. Confirm the actual transistor pinout. Keep the unused package empty.

Use one ESP32-WROOM 30-pin development board, two 1x15 sockets, one DIP-14 socket and one SN74AHCT125N. U1 is represented by its socket in the schematic. Two channels translate 3.3 V data to 5 V. Two unused channels are disabled. The LED harnesses have matching pinouts and independent signals. Mirror patterns in firmware if desired.

The optical circuit follows the Speed Gate approach with 75 ohm series resistors, 100 ohm gate resistors, 10k pulldowns, and 100 ohm / 100 nF receiver filtering. The emitter type and TSOP382xx suffix remain to be confirmed. Treat the 75 ohm value as provisional. Verify emitter current, optical safety and duty cycle with the actual parts. Add local bypass at each remote receiver. Test for crosstalk using one emitter at a time. See firmware/README.md for the prototype sketch and tests.

## References

- https://www.vishay.com/docs/82491/tsop382.pdf
- https://www.ti.com/lit/ds/symlink/sn74ahct125.pdf
- https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices
- https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels
- https://www.jst-mfg.com/product/pdf/eng/eXH.pdf
- https://order.jst-mfg.com/InternetShop/app/pdf_show.php?kbn=1&key=eVH.pdf

Dual footprints adapted from the Speed Gate Rev C project and KiCad Resistor_SMD, Capacitor_SMD and Package_TO_SOT_SMD. CC BY-SA 4.0 with KiCad exception. https://www.kicad.org/libraries/license/

## External IMU

Hand-fit J18 (JST B4B-XH-A, mating XHP-4 with four crimp terminals). It is excluded from the SMD files. With the notch at top the square pad is on the right. Wire right to left as 3.3 V, ground, SCL, SDA. Verify the exact module silkscreen and [bench procedure](firmware/README.md#rim-impact-test). Reserve space above J18 and between the cable and LED wiring for strain relief.

## Piezo harnesses and input limits

Use four JST PH through-hole B2B-PH-K headers, PHR-2 housings and eight matching contacts. Use passive two-wire piezo discs only. No supply pin is provided. With the antenna notch up, pin 1 at the top is signal and pin 2 is return. Page 4 of Wiring.pdf gives each channel's parts. Use the exact ESP32 variant with VP, VN, 34 and 35 on J1 pins 2 through 5. Confirm continuity before seating it.

Each signal passes through 100 kΩ to a node with a diode to each rail. The odd diode cathode connects to this node and the even cathode to 3V3. Check the stripe against K and the square through-hole pad. Choose SOD-123 1N4148W or 10.16 mm pitch axial 1N4148 per position. A 10 kΩ isolation resistor feeds the ADC. A matched pair of 10 kΩ resistors biases the ADC near 1.65 V. Fit 100 nF per input and C13 on the 3.3 V branch. At nominal values with a stiff 3.3 V supply the static ADC node is (clamp node + 3.3 V) / 3. A clamp node from -1 V to 4.3 V would give about 0.77 to 2.53 V. This calculation assumes ideal rails and excludes fast transients. The circuit attenuates weak signals and can clip hard strikes.

This is a prototype, with no certified surge immunity. Verify the actual disc output, cable pickup, resistor pulse limits, rail rise and ADC excursions with the module removed as described in Wiring.pdf. Keep the discs stationary while unpowered and during connection. Never wire a bare disc straight to a GPIO. The clamp path can backfeed an unpowered board. Use the complete circuit for every enabled channel. For a fully hand-built board, omit the assembly service and fit only one package per reference.

[Espressif ADC guidelines](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html) · [D1–D8](https://jlcpcb.com/partdetail/C81598) · [100 kΩ resistors](https://jlcpcb.com/partdetail/18588-1206W4F1003T5E/C17900)
