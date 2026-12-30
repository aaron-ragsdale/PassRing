# OpenSportSense PassRing

PassRing is a modular basketball passing target. The Rev C controller connects six infrared beams, four passive piezo discs, an external GY-521 IMU and two NeoPixel strips to a 30-pin ESP32-WROOM development board. Keyed cables let you take the ring apart for transport.

**Rev C is a bench prototype.** KiCad reports zero ERC and DRC violations and zero unconnected pads. Physical fit, optical performance and sustained LED current still need testing. Firmware and pass detection are pending hardware validation.

![PassRing Rev C controller with piezos and transmitters on the left, receivers on the right and LED cables along the bottom](Board.png)

## Ball speed

Place the first three beams on the front face and the other three on the rear face. Enter **Beam spacing** in millimeters on the dashboard. Measure between the optical planes. The field starts blank and edits recalculate the last pass without reflashing. See [speed setup and timing limits](firmware/README.md#ball-speed) before fixing the spacers. This firmware update uses the existing Rev C PCB.

## Rim impacts
 
Rev C is **138 × 100 mm**. The piezo section adds 38 mm on the left. The original sockets, IR channels, IMU, LEDs and four mounting holes keep their relative positions. Two new holes support the extension. Use the new DXF for the enclosure.

Use passive contact pickups on J19 top, J20 bottom, J21 right and J22 left. The four JST PH 2 mm plugs are distinct from the IR plugs. [Wiring.pdf](Wiring.pdf) page 4 includes the channel map, diode orientations, bench checks and cable tags. **Disable any unbuilt input in [Piezo.h](firmware/PassRing/Piezo.h)**. Set PIEZO_MASK to 0 for a Rev B board.

The dashboard compares IMU-only and piezo-only miss estimates for the same throws. The score merges simultaneous detections. [Run the comparison](firmware/README.md#piezo-comparison) before treating a threshold as reliable.

Mount a GY-521 on a rigid part of the ring and plug it into J18. [Wiring and tuning](firmware/README.md#rim-impact-test) includes a Rev A retrofit. A valid beam crossing wins over a nearby impact. The display estimates frame-contact misses only. Complete airballs are undetectable and a bump can count as a miss.

## Run the ring

[Open the dashboard](https://aaron-ragsdale.github.io/PassRing/) · [Firmware and setup](firmware/README.md) · [Arduino sketch](firmware/PassRing/PassRing.ino)

Choose **Try demo** to simulate passes and rim hits without hardware. The ESP32 hosts the same page over its own Wi-Fi network at http://192.168.4.1. For Bluetooth, open the HTTPS page in a Web Bluetooth browser and choose **Connect BLE**.

On a running board, hold BOOT for two seconds and release to switch modes and restart. Tap BOOT briefly to arm or disarm the six beams. Read the [bench procedure](firmware/README.md#first-passes) before powering the assembled ring.

## Start here

Download or clone the repository and open [PassRing.kicad_pro](PassRing.kicad_pro) in KiCad 10. Keep [Ring.pretty](Ring.pretty/) and [fp-lib-table](fp-lib-table) beside it.

| Task | Files |
| --- | --- |
| Assemble and label the harnesses | [Wiring guide and printable tags](Wiring.pdf) · [Connector pin map](Connectors.csv) |
| Review the design | [Schematic PDF](Schematic.pdf) · [Editable schematic](PassRing.kicad_sch) · [PCB layout](PassRing.kicad_pcb) |
| Check fit and design the enclosure | [Print at actual size](Fit.pdf) · [Outline and mounting holes](Enclosure.dxf) |
| Build and test | [Build notes](BUILD.md) · [Electrical checks](ERC.txt) · [Layout checks](DRC.txt) |
| Quote bare boards | [JLCPCB Gerber and drill ZIP](PassRing-C-JLCPCB.zip) |
| Quote optional top-side assembly | [BOM](PassRing-C-BOM.csv) · [Placement file](PassRing-C-CPL.csv) |

## Before powering the board

J17 accepts **regulated 5 V only**. Use an external buck converter and fusing with a 12 V battery. Check polarity and voltage before connecting. The PCB has no onboard regulator, fuse or USB isolation.

The assembly files cover 71 surface-mount components. Fit one package per reference. Solder the connectors and sockets by hand. Insert the SN74AHCT125N buffer in the DIP-14 socket at U1. The LED strips use separate data lines on GPIO13 and GPIO16.

## Revisions

The root always holds the current project. [Version history](versions/README.md) explains how to preserve a complete build before the next revision.
