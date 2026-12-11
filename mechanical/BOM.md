# Mechanical parts (v2)

Where to buy each part, with current prices and shipping, is in [`BOM.md`](../BOM.md) at the top of the repository. This page describes the parts themselves. "Model" says whether a vendor 3D model is placed in the assembly. Masses marked est are estimates; the rest are published.

| # | Part | Product | Mass | Model |
|---|---|---|---|---|
| 1 | Linear rail and carriage | MGN9H carriage (the long block) on a 200 mm MGN9 rail with holes on a 20 mm pitch | rail 76 g, carriage 26 g | Carriage yes. Rail: a 300 mm model cut to 200; its holes are drawn undersize |
| 2 | Drive pulley | GT2 20T, 4 mm bore, for 6 mm belt (the model is ServoCity 3422-0004-0020) | 12 g | Yes |
| 3 | Idler | GT2 toothed idler with bearings, 20T, 6 mm belt, 5 mm bore | 6 g est | Yes |
| 4 | Belt | GT2 open belt, 6 mm wide (Gates LL-2GT-6 or similar), about 400 mm used | 4 g est | Envelope only |
| 5 | Slider motor | Pololu 4841, 4.4:1 25D HP 12 V, 48 CPR encoder | 95 g | Yes |
| 6 | Slider motor driver | TI DRV8874 (16-pin HTSSOP), on the power board in place of the TB6612FNG | – | Part of the power board |
| 7 | Wheel motor controller | Flipsky Mini FSESC4.20 50 A with heat sink, 67 x 39 x 18.3 mm | 80 g | None exists. Drawn from the product photo inside the published overall size, so the proportions are estimates |
| 8 | Wheel encoder | SmallRobots AS5047P encoder board, 21 x 17 mm, two M2 holes 17 mm apart; SPI on a 6-pin JST SH socket, 3.3 V or 5 V by solder bridge; comes with a cable and one magnet | 2 g est | Yes |
| 9 | Encoder magnet | Radial Magnets 9049, 6 x 2.5 mm, diametric | 0.5 g | Plain cylinder |
| 10 | Battery | Ovonic 3S 2200 mAh 35C short, XT60, 75 x 33 x 25 mm (or Zeee 3S 2200 50C shorty, 75 x 34 x 26.5 mm, 137 g) | 139 g | None found. Drawn from the product photo inside the overall size, so the proportions are estimates |
| 11 | Outboard wheel bearing | 625-2RS, 5 x 16 x 5 mm | 5 g est | Yes |
| 12 | Slider mass | Steel flat bar 3/4 x 1-1/2 in (1018 cold-finished, or A36), cut 60 mm long | 342 g | Plain block |
| 13 | Heat-set inserts | M3 x 5.7 mm, CNC Kitchen or ruthex (29 used) | – | – |
| 14 | Limit switch | Omron D2F hinge-lever; wired COM to ground and NC to PB5 through the 2-pin JST XH connector J6 on the carrier board (plug housing XHP-2) | 0.5 g | Yes |
| 15 | Wheel motor | SunnySky X2216 V3, short shaft version, with the prop adapter it ships with (the model assumes a bolt-on adapter with an M5 stud) | 67.5 g | From the Fusion export |
| – | Boards (your own) | Carrier board rev 2 (bare STM32G473, 50 x 50 mm), power board | 12 / 16 g est | From the KiCad exports |

## Notes on specific parts

- **Rail.** The beam has ten inserts on a 20 mm pitch for a 200 mm rail whose end holes are 10 mm from each end. Check the hole positions on the rail you receive before fitting it; a longer rail can be cut down to match.
- **VESC and the encoder.** Hardware based on VESC 4.12, which includes this Flipsky, has RC filters on the hall/sensor port. Forum reports say they must be removed for an SPI encoder (AS5047P or TLE5012B) to work. Flipsky's own component designators were not found; check the board before ordering the encoder.
- **VESC connectors.** From the diagram on Flipsky's product page. CAN (4-pin): ground, CANL, CANH, 5 V; only ground, CANL and CANH go to the carrier board's J1. Sensor port (6-pin): 5 V, TEMP, H1, H2, H3, ground; for an AS5047 Flipsky gives H1 = SCK, H2 = MISO, H3 = CS, with the encoder's MOSI tied to its supply. COMM (7-pin): 5 V, 3.3 V, ground, ADC, TX, RX, ADC2 (unused here, but it is the only connector with a 3.3 V pin if the encoder board needs 3.3 V). The connectors are on the face opposite the heat sink: SWD and COMM on one long edge, CAN, USB and the sensor port on the other. Battery leads leave one end past the capacitors, motor leads the other; both are 12 AWG and leave straight out.
- **VESC sensor-port filter.** In the original VESC 4.12 design (Benjamin Vedder's published KiCad files) each hall line has a 2.2 kΩ pull-up (R11, R12, R13), a 10 kΩ series resistor (R8, R9, R10) and a 4.7 nF capacitor to ground (C7, C6, C5). The usual change for an SPI encoder is: remove C5–C7 and R11–R13, and bridge R8–R10. On that board they sit in one row on the underside, directly behind the sensor connector. Flipsky's layout is different and no labelled picture of the Mini FSESC4.20 was found, so find the parts on the real board by tracing from the H1, H2 and H3 pins. Test before changing anything: Flipsky's diagram lists the AS5047 on this port.
- **Encoder choice.** VESC firmware supports both AS5047P and TLE5012B over the hall port. The bracket in the model fits the SmallRobots AS5047P board (one was in stock). A TLE5012 board needs the bracket's two pilot holes moved to its pattern. The Makerbase TLE5012B module is ABZ-only and will not work as an SPI encoder.
- **Motor driver.** The DRV8874 goes on the power board where the TB6612FNG is; the separate Pololu carrier is no longer in the model. It is smaller than the TB6612FNG (5.0 x 4.4 mm body) but needs a 22 nF capacitor between CPH and CPL, 100 nF from VCP to VM, a resistor on IPROPI, a pull-up on nFAULT, a reference voltage on VREF and ground copper with vias under its thermal pad. The current limit is VREF / (R_IPROPI x 455 µA/A); the part is rated 6 A peak.
- **Carrier board.** The model uses rev 2 only (bare STM32G473). It has four M2 mounting holes, at KiCad (108.375, 78.425), (108.375, 121.65), (151.625, 121.65) and (151.625, 78.425). The power board is mounted by its own four M2 holes.
- **Battery.** The shelf takes any pack up to 34 mm wide and 26.5 mm tall. A standard-length pack (about 105 x 33 x 24 mm, 180 g) also fits under the same two straps.
- **Wheel motor.** The X2216 base has four M3 threads only 2.8 mm deep; use M3 x 6 screws, not longer. Buy the short shaft version: the model has no shaft on the wheel side, only the adapter bolted to the bell. Pick the lowest KV offered (880) for the most torque per amp unless your motor sizing assumed another. Check the adapter in the box against the model: M5 stud, about 18 mm long, on a 17 mm flange.

## Fasteners in the model

| Qty | Item | Used for |
|---|---|---|
| 52 | M3 x 25 socket-head | Junctions to posts and rails (48), end-bracket pinch bolts (4) |
| 16 | M3 x 25 button-head | Shelf and deck to the rails |
| 9 | M3 x 20 socket-head | Axle plates through the long rails (8), belt tension screw (1) |
| 2 | M3 x 16 socket-head | Encoder bracket |
| 6 | M3 x 12 socket-head | Belt clamp (2), diagonal braces (4) |
| 14 | M3 x 8 socket-head | Rail to beam (10), steel strap (4) |
| 4 | M3 x 6 socket-head | Wheel motor to its plate |
| 4 | M3 x 10 countersunk | Beam ends into the brackets |
| 2 | M3 x 8 countersunk | Slider motor, from below |
| 4 | M3 x 6 countersunk | Carriage plate to the MGN9H block (not longer: the block threads are 3 mm deep) |
| 58 | M3 nut | 54 of them sit in printed pockets: 48 in the junctions, four in the brace seats, two in the belt clamp. The other four are on the end-bracket pinch bolts |
| 16 | M3 nyloc nut | |
| 2 | M2 x 10 self-tapping | Limit switch |
| 2 | M2 x 6 self-tapping | Encoder board |
| 10 | M2 x 8 self-tapping | Carrier board (4) and power board (4) to the deck posts; wire clip under the deck (2) |
| 1 | M5 x 30 hex standoff, female-female, 8 mm across flats | Hub nut and axle extension |
| 1 | M5 x 16 socket-head, A2 stainless | Axle screw through the bearing (stainless so it does not disturb the magnet) |
| 1 | M5 x 30 socket-head | Idler axle |
| 1 | M5 nyloc nut | Idler |
| 4 | M5 shims: 7.5 OD x 1, 7.5 OD x 0.5, 8 OD x 1.5, 8 OD x 1 | Either side of the bearing; either side of the idler |
| 2 | Hook-and-loop straps, 16 mm wide | Battery |
| 2 | Cable ties, up to 4.8 mm wide | VESC |
| 1 | XT60 Y-lead: one plug that fits the battery, splitting to two sockets of the same kind as the battery's own (sold as "1 male to 2 female"), with about 200 mm on one branch | Battery to the VESC and, up through the deck, to the power board. The power board's input is fused at 3 A, so the VESC cannot be fed through it. |

Fasteners are drawn as plain stand-in solids so clearances can be checked; none is a sourced part.

## Vendor models and their licences

| Model in the assembly | Source | Licence |
|---|---|---|
| MGN9H carriage | github.com/PrintersForAnts/Voron-Construct | MIT |
| MGN9 rail | kernelcad.com | MIT |
| Pololu 25D gearmotor | pololu.com | none stated |
| GT2 20T drive pulley | servocity.com | none stated |
| GT2 20T idler, 625 bearing | Voron-Construct | MIT |
| D2F limit switch | github.com/VoronDesign/Voron-Hardware | GPL-3.0 |
| AS5047P encoder board | github.com/runger1101001/Magnetic_Encoders | not stated for this board |

No model was found for the Flipsky VESC, a 3S 2200 mAh pack, or a 200 mm MGN9 rail with true-size holes. The VESC and the battery in the assembly are my own drawings from product photos; only their overall sizes are real.
