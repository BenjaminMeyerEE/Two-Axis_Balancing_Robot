# Mechanical parts to buy (v2)

Prices, stock and weights were read on 2026-12-07 and will drift. "Model" says whether a vendor 3D model is placed in the assembly. Masses marked est are estimates; the rest are published.

| # | Part | Product | Link | Price | Mass | Model |
|---|---|---|---|---|---|---|
| 1 | Linear rail and carriage | MGN9H carriage on a 200 mm MGN9 rail. Berserker MGN9H-1R 230 mm (SKU BER1078) cut to 200 mm | https://west3d.com/products/berserker-mgn9h-1r-150-300-350-400-linear-rails-viking-skis-with-carriages | $31 | rail 76 g, carriage 26 g | Carriage yes. Rail: a 300 mm model cut to 200; its holes are drawn undersize |
| 2 | Drive pulley | ServoCity 3422-0004-0020, GT2 20T, 4 mm bore | https://www.servocity.com/2mm-pitch-gt2-pinion-timing-pulley-4mm-bore-20-tooth/ | $8 | 12 g | Yes |
| 3 | Idler | Gates 2GT toothed idler, 20T, 6 mm belt, 5 mm bore | https://www.filastruder.com/products/gates-2gt-idler | $5.50 | 6 g est | Yes |
| 4 | Belt | Gates LL-2GT-6 open belt, 1 m (about 400 mm used) | https://west3d.com/products/gates-gt2-open-belt-ll-2gt-6-6mm-wide-voron-v0-v1-v2-switchwire | $5 | 4 g est | Envelope only |
| 5 | Slider motor | Pololu 4841, 4.4:1 25D HP 12 V, 48 CPR encoder | https://www.pololu.com/product/4841 | $57 | 95 g | Yes |
| 6 | Slider motor driver | TI DRV8874 (16-pin HTSSOP), on the power board in place of the TB6612FNG | https://www.ti.com/product/DRV8874 | not priced | – | Part of the power board |
| 7 | Wheel motor controller | Flipsky Mini FSESC4.20 50 A with heat sink, 67 x 39 x 18.3 mm | https://flipsky.net/collections/v4-series/products/mini-fsesc4-20-50a-base-on-vesc%C2%AE-4-12-with-aluminum-anodized-heat-sink | $56 | 80 g | None exists; envelope block |
| 8 | Wheel encoder | SmallRobots AS5047P encoder board, 21 x 17 mm, two M2 holes 17 mm apart | https://www.tindie.com/products/smallrobots/as5047p-encoder-board-for-robots-motor-control/ | $17 | 2 g est | Yes |
| 9 | Encoder magnet | Radial Magnets 9049, 6 x 2.5 mm, diametric | https://www.digikey.com/en/products/detail/radial-magnets-inc/9049/6030786 | $1 | 0.5 g | Plain cylinder |
| 10 | Battery | Ovonic 3S 2200 mAh 35C short, XT60, 75 x 33 x 25 mm (or Zeee 3S 2200 50C shorty, 75 x 34 x 26.5 mm, 137 g) | https://ampow.com/products/ovonic-3s-35c-2200mah-lipo-battery | $23 | 139 g | None found; envelope block |
| 11 | Outboard wheel bearing | 625-2RS, 5 x 16 x 5 mm | https://west3d.com/products/625-2rs-bearings | $1 | 5 g est | Yes |
| 12 | Slider mass | 1018 steel flat bar 3/4 x 1-1/2 in, cut 60 mm long | not re-sourced (the earlier link was for the 5/8 in bar) | about $15 | 342 g | Plain block |
| 13 | Heat-set inserts | CNC Kitchen M3 x 5.7, 100 pcs (29 used) | https://www.filastruder.com/products/heat-set-insert-m3-x-5-7-100-pieces | $11 | – | – |
| 14 | Limit switch | Omron D2F hinge-lever; wired COM to ground and NC to PB5 through the 2-pin JST XH connector J6 on the carrier board (plug housing XHP-2) | https://west3d.com/products/omron-mouse-button-micro-switch-d2f-01l | $3 | 0.5 g | Yes |
| 15 | Wheel motor | SunnySky X2216 V3, short shaft version, with the prop adapter it ships with (the model assumes a bolt-on adapter with an M5 stud) | https://sunnyskyusa.com/products/sunnysky-x2216 | $25 | 67.5 g | From the Fusion export |
| – | Boards (your own) | Carrier board rev 2 (bare STM32G474, 50 x 50 mm), power board | – | – | 12 / 16 g est | From the KiCad exports |

Total for items 1–15 is about $258, plus the driver IC.

## Notes on specific parts

- **Rail.** The beam has ten inserts on a 20 mm pitch for a 200 mm rail whose end holes are 10 mm from each end. Check the hole positions on the rail you receive before cutting 15 mm off each end.
- **VESC and the encoder.** Hardware based on VESC 4.12, which includes this Flipsky, has RC filters on the hall/sensor port. Forum reports say they must be removed for an SPI encoder (AS5047P or TLE5012B) to work. Flipsky's own component designators were not found; check the board before ordering the encoder.
- **VESC connectors.** From the diagram on Flipsky's product page. CAN (4-pin): ground, CANL, CANH, 5 V; only ground, CANL and CANH go to the carrier board's J1. Sensor port (6-pin): 5 V, TEMP, H1, H2, H3, ground; for an AS5047 Flipsky gives H1 = SCK, H2 = MISO, H3 = CS, with the encoder's MOSI tied to its supply. COMM (7-pin): 5 V, 3.3 V, ground, ADC, TX, RX, ADC2 (unused here, but it is the only connector with a 3.3 V pin if the encoder board needs 3.3 V). The connectors are on the face opposite the heat sink: SWD and COMM on one long edge, CAN, USB and the sensor port on the other. Battery leads leave one end past the capacitors, motor leads the other; both are 12 AWG and leave straight out.
- **VESC sensor-port filter.** In the original VESC 4.12 design (Benjamin Vedder's published KiCad files) each hall line has a 2.2 kΩ pull-up (R11, R12, R13), a 10 kΩ series resistor (R8, R9, R10) and a 4.7 nF capacitor to ground (C7, C6, C5). The usual change for an SPI encoder is: remove C5–C7 and R11–R13, and bridge R8–R10. On that board they sit in one row on the underside, directly behind the sensor connector. Flipsky's layout is different and no labelled picture of the Mini FSESC4.20 was found, so find the parts on the real board by tracing from the H1, H2 and H3 pins. Test before changing anything: Flipsky's diagram lists the AS5047 on this port.
- **Encoder choice.** VESC firmware supports both AS5047P and TLE5012B over the hall port. The bracket in the model fits the SmallRobots AS5047P board (one was in stock). A TLE5012 board needs the bracket's two pilot holes moved to its pattern. The Makerbase TLE5012B module is ABZ-only and will not work as an SPI encoder.
- **Motor driver.** The DRV8874 goes on the power board where the TB6612FNG is; the separate Pololu carrier is no longer in the model. It is smaller than the TB6612FNG (5.0 x 4.4 mm body) but needs a 22 nF capacitor between CPH and CPL, 100 nF from VCP to VM, a resistor on IPROPI, a pull-up on nFAULT, a reference voltage on VREF and ground copper with vias under its thermal pad. The current limit is VREF / (R_IPROPI x 455 µA/A); the part is rated 6 A peak.
- **Carrier board.** The model uses rev 2 only (bare STM32G474). It has four M2 mounting holes, at KiCad (108.375, 78.425), (108.375, 121.65), (151.625, 121.65) and (151.625, 78.425). The power board is mounted by its own four M2 holes.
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
| 1 | XT60 Y-lead (one female to two male), with about 200 mm on one branch | Battery to the VESC and, up through the deck, to the power board. The power board's input is fused at 3 A, so the VESC cannot be fed through it. |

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

No model was found for the Flipsky VESC, a 3S 2200 mAh pack, or a 200 mm MGN9 rail with true-size holes.
