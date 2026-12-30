# OpenSportSense PassRing

PassRing is a modular basketball passing target. The Rev A controller connects six infrared beams and two NeoPixel strips to a 30-pin ESP32-WROOM development board. Keyed cables let you take the ring apart for transport.

**Rev A is the first bench prototype.** KiCad reports zero ERC and DRC violations and zero unconnected pads. Physical fit, optical performance and sustained LED current still need testing. This revision contains the hardware design only.

![PassRing Rev A controller with transmitters on the left, receivers on the right and LED cables along the bottom](Board.png)

## Start here

Download or clone the repository and open [PassRing.kicad_pro](PassRing.kicad_pro) in KiCad 10. Keep [Ring.pretty](Ring.pretty/) and [fp-lib-table](fp-lib-table) beside it.

| Task | Files |
| --- | --- |
| Assemble and label the harnesses | [Wiring guide and printable tags](Wiring.pdf) · [Connector pin map](Connectors.csv) |
| Review the design | [Schematic PDF](Schematic.pdf) · [Editable schematic](PassRing.kicad_sch) · [PCB layout](PassRing.kicad_pcb) |
| Check fit and design the enclosure | [Print at actual size](Fit.pdf) · [Outline and mounting holes](Enclosure.dxf) |
| Build and test | [Build notes](BUILD.md) · [Electrical checks](ERC.txt) · [Layout checks](DRC.txt) |
| Quote bare boards | [JLCPCB Gerber and drill ZIP](PassRing-A-JLCPCB.zip) |
| Quote optional top-side assembly | [BOM](PassRing-A-BOM.csv) · [Placement file](PassRing-A-CPL.csv) |

## Before powering the board

J17 accepts **regulated 5 V only**. Use an external buck converter and fusing with a 12 V battery. Check polarity and voltage before connecting. The PCB has no onboard regulator, fuse or USB isolation.

The assembly files cover 42 surface-mount components. Fit one package per reference. Solder the connectors and sockets by hand. Insert the SN74AHCT125N buffer in the DIP-14 socket at U1. The LED strips use separate data lines on GPIO13 and GPIO16.

## Revisions

The root always holds the current project. [Version history](versions/README.md) explains how to preserve a complete build before the next revision.
