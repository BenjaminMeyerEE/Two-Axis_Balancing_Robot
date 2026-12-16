# Mechanical parts (v2)

This page describes the mechanical parts. Where I buy them and what they cost is in [`BOM.md`](../BOM.md) at the top of the repo. The Model column says whether I found a 3D model from the vendor to put in the assembly. Masses marked est are my estimates and the rest are from the product pages.

| # | Part | Product | Mass | Model |
|---|---|---|---|---|
| 1 | Linear rail and carriage | MGN9H carriage (the long block) on a 200 mm MGN9 rail with holes on a 20 mm pitch | rail 76 g, carriage 26 g | Carriage yes. Rail: a 300 mm model cut to 200; its holes are drawn undersize |
| 2 | Drive pulley | GT2 20T, 4 mm bore, for 6 mm belt (the model is ServoCity 3422-0004-0020) | 12 g | Yes |
| 3 | Idler | GT2 toothed idler with bearings, 20T, 6 mm belt, 5 mm bore, 18 mm across and 8.5 mm tall | 6 g est | Yes |
| 4 | Belt | GT2 open belt, 6 mm wide (Gates LL-2GT-6 or similar), about 400 mm used | 4 g est | Envelope only |
| 5 | Slider motor | Pololu 4841, 4.4:1 25D HP 12 V, 48 CPR encoder | 95 g | Yes |
| 6 | Slider motor driver | TI DRV8874 (16-pin HTSSOP), on the power board in place of the TB6612FNG | – | Part of the power board |
| 7 | Wheel motor controller | Flipsky Mini FSESC4.20 50 A with heat sink, 67 x 39 x 18.3 mm | 80 g | No model exists, so I drew it from the product photo to the published overall size |
| 8 | Wheel encoder | Autoro AS5047P encoder module, 32 x 32 x 1.6 mm, twelve M3 holes on 33, 25, 19 and 16 mm circles; SPI, ABI, UVW and PWM on two rows of seven solder pads; 5 V as supplied, 3.3 V with a 0 Ω link at R2; no cable | 4 g est | None found, so I drew it from the seller's dimensioned pictures |
| 9 | Encoder magnet | Radial Magnets 9049, 6 x 2.5 mm, diametric | 0.5 g | Plain cylinder |
| 10 | Battery | Ovonic 3S 2200 mAh 35C short, XT60, 75 x 33 x 25 mm (or Zeee 3S 2200 50C shorty, 75 x 34 x 26.5 mm, 137 g) | 139 g | None found, so I drew it from the product photo to the overall size |
| 11 | Outboard wheel bearing | 625-2RS, 5 x 16 x 5 mm | 5 g est | Yes |
| 12 | Slider mass | Steel flat bar 3/4 x 1-1/2 in (1018 cold-finished, or A36), cut 60 mm long | 342 g | Plain block |
| 13 | Heat-set inserts | M3 x 5.7 mm, CNC Kitchen or ruthex (29 used) | – | – |
| 14 | Limit switches | Two Omron D2F-01L hinge-lever switches, one at each end of the slider's travel. Each one is wired on COM and NC and the two are in series between ground and PB5, through the 2-pin JST XH connector J6 on the carrier board (plug housing XHP-2). Pressing either switch, or a broken wire, opens the loop | 0.5 g each | Yes |
| 15 | Wheel motor | SunnySky X2216 V3, short shaft version, with the prop adapter it ships with (the model assumes a bolt-on adapter with an M5 stud) | 67.5 g | From the Fusion export |
| 16 | Stop pads | Closed-cell neoprene foam sheet, 1/8 in thick, self-adhesive. Two 16 x 15 mm pieces, one on the face of each hard stop | 0.2 g est each | Plain block |
| – | Boards (my own) | Carrier board rev 2 (bare STM32G473, 50 x 50 mm), power board | 12 / 16 g est | From the KiCad exports |

## Notes on specific parts

- **Rail.** The beam has ten inserts on a 20 mm pitch, for a 200 mm rail with its end holes 10 mm from each end. Check where the holes are on the rail that arrives before fitting it. A longer rail can be cut down to match.
- **VESC and the encoder.** VESC 4.12 based hardware, which includes this Flipsky, has RC filters on the hall sensor port. People on the forums say they have to come off before an SPI encoder (AS5047P or TLE5012B) will work. I couldn't find Flipsky's component designators, so check the actual board before ordering the encoder.
- **VESC connectors.** This is from the diagram on Flipsky's product page.
  - CAN (4-pin): ground, CANL, CANH, 5 V. Only ground, CANL and CANH go to J1 on the carrier board.
  - Sensor port (6-pin): 5 V, TEMP, H1, H2, H3, ground. For an AS5047 Flipsky lists H1 = SCK, H2 = MISO and H3 = CS, with the encoder's MOSI tied to its supply.
  - COMM (7-pin): 5 V, 3.3 V, ground, ADC, TX, RX, ADC2. I don't use it, but it is the only connector with a 3.3 V pin if the encoder board ends up needing 3.3 V.
  - The connectors are on the side opposite the heat sink, with SWD and COMM on one long edge and CAN, USB and the sensor port on the other. The battery leads come out of one end past the capacitors and the motor leads out of the other. Both are 12 AWG.
- **VESC sensor port filter.** In the original VESC 4.12 design (Benjamin Vedder's KiCad files) each hall line has a 2.2 kΩ pull-up (R11 to R13), a 10 kΩ series resistor (R8 to R10) and a 4.7 nF capacitor to ground (C5 to C7). The usual mod for an SPI encoder is to remove C5 to C7 and R11 to R13 and bridge R8 to R10. On that board they are in one row on the underside, right behind the sensor connector. Flipsky's layout is different and I couldn't find a labeled picture of the Mini FSESC4.20, so the parts have to be found by tracing from the H1, H2 and H3 pins. Flipsky's own diagram lists the AS5047 on this port, so test it before changing anything.
- **Encoder choice.** VESC firmware supports both the AS5047P and the TLE5012B on the hall port. The bracket in the model fits the Autoro AS5047P module. It has no connector, so the VESC's sensor lead gets soldered straight to its pads (5V, G, CLK from H1, MISO from H2, CS from H3) with the MOSI pad jumpered to 5V. The board is 1.8 mm taller than the space under the shelf, so I added a pocket in the shelf for its top edge. A TLE5012 board would need the four insert bosses on the bracket moved. The Makerbase TLE5012B module only outputs ABZ, so it won't work as an SPI encoder.
- **Motor driver.** The DRV8874 sits on the power board where the TB6612FNG used to be, so the separate Pololu carrier is gone from the model. It is smaller than the TB6612FNG (5.0 x 4.4 mm body) but needs more parts around it: 22 nF between CPH and CPL, 100 nF from VCP to VM, a resistor on IPROPI, a pull-up on nFAULT, a reference voltage on VREF, and ground copper with vias under the thermal pad. The current limit is VREF / (R_IPROPI x 455 µA/A) and the part is rated for 6 A peak.
- **Carrier board.** The model only has rev 2 (bare STM32G473). It has four M2 mounting holes at KiCad (108.375, 78.425), (108.375, 121.65), (151.625, 121.65) and (151.625, 78.425). The power board mounts on its own four M2 holes.
- **Battery.** The shelf fits any pack up to 34 mm wide and 26.5 mm tall. A standard-length pack (about 105 x 33 x 24 mm, 180 g) also fits under the same two straps.
- **Wheel motor.** The X2216 base has four M3 threads that are only 2.8 mm deep, so use M3 x 6 and nothing longer. It has to be the short shaft version, because the model has no shaft on the wheel side, only the adapter bolted to the bell. The lowest KV (880) gives the most torque per amp, so that is the one to get. Check the adapter in the box against the model: M5 stud, about 18 mm long, on a 17 mm flange.

## Fasteners in the model

| Qty | Item | Used for |
|---|---|---|
| 56 | M3 x 25 socket-head | Junctions to posts and rails (48), end-bracket pinch bolts (4), steel strap down through the carriage end walls (4) |
| 16 | M3 x 25 button-head | Shelf and deck to the rails |
| 9 | M3 x 20 socket-head | Axle plates through the long rails (8), belt tension screw (1) |
| 8 | M3 x 12 socket-head | Belt clamp (2), diagonal braces (4), encoder bracket (2) |
| 10 | M3 x 8 socket-head | Rail to beam |
| 8 | M3 x 6 socket-head | Wheel motor to its plate (4), encoder board (4) |
| 4 | M3 x 10 countersunk | Beam ends into the brackets |
| 2 | M3 x 8 countersunk | Slider motor, from below |
| 4 | M3 x 6 countersunk | Carriage plate to the MGN9H block (not longer: the block threads are 3 mm deep) |
| 62 | M3 nut | 58 of them sit in printed pockets or slots: 48 in the junctions, four in the brace seats, two in the belt clamp and four under the carriage end walls for the strap screws. The other four are on the end-bracket pinch bolts |
| 16 | M3 nyloc nut | |
| 4 | M2 x 10 self-tapping | Limit switches (2 each) |
| 10 | M2 x 8 self-tapping | Carrier board (4) and power board (4) to the deck posts; wire clip under the deck (2) |
| 1 | M5 x 30 hex standoff, female-female, brass, 7 mm across flats | Hub nut and axle extension |
| 1 | M5 x 16 socket-head, A2 stainless | Axle screw through the bearing (stainless so it does not disturb the magnet) |
| 1 | M5 x 30 socket-head | Idler axle |
| 1 | M5 nyloc nut | Idler |
| 9 | M5 shims, 8 OD x 0.5, stainless | Stacked. Two between the standoff and the bearing, one under the axle screw head, four above the idler and two below it |
| 2 | Hook-and-loop straps, 16 mm wide | Battery |
| 2 | Cable ties, up to 4.8 mm wide | VESC |
| 1 | XT60 Y-lead: one plug that fits the battery, splitting to two sockets of the same kind as the battery's own (sold as "1 male to 2 female"), with about 200 mm on one branch | Battery to the VESC and, up through the deck, to the power board. The power board's input is fused at 3 A, so the VESC cannot be fed through it. |

The fasteners in the model are simple stand-in shapes so I can check clearances. They are not vendor models.

## Vendor models and licenses

| Model in the assembly | Source | License |
|---|---|---|
| MGN9H carriage | github.com/PrintersForAnts/Voron-Construct | MIT |
| MGN9 rail | kernelcad.com | MIT |
| Pololu 25D gearmotor | pololu.com | none stated |
| GT2 20T drive pulley | servocity.com | none stated |
| GT2 20T idler, 625 bearing | Voron-Construct | MIT |
| D2F limit switch | github.com/VoronDesign/Voron-Hardware | GPL-3.0 |

I couldn't find a model for the Flipsky VESC, a 3S 2200 mAh pack, the Autoro encoder module, or a 200 mm MGN9 rail with correctly sized holes. The VESC, battery and encoder module in the assembly are my own drawings from product photos. For the VESC and battery only the overall sizes are accurate. For the encoder module the outline and hole pattern come from the seller's dimensions.
