# Bill of materials

This is everything needed to build one robot, grouped by where I order it. I buy from Amazon first and DigiKey second, and only use other sellers for parts those two don't have or where they are clearly cheaper. I looked up the prices on 2026-12-08 for delivery to Wisconsin. Shipping is listed per order and sales tax is 5.5 %, except on the DigiKey order, where I used the tax from its order preview.

A note on the prices:

- A price with nothing next to it is from the seller's own page.
- "about" means I got it from a search result or a price comparison site, so it could be a few days old or include a coupon.
- "est." is my estimate.

## Summary

| Order | What | Items | Shipping | Import duty | Tax | Total |
|---|---|---|---|---|---|---|
| Amazon | Mechanical parts, fasteners, wiring | $201.34 | $33.29 | - | $12.90 | $247.53 |
| Individually sourced | Screws, nuts and single connectors bought by the piece | $23.85 | - | - | - | $23.85 |
| DigiKey | Roll motor, connectors and the board parts | $112.19 | $18.44 | est. $5.85 | $8.05 | $144.53 |
| Makerspace | Filament for the printed parts, charged per gram | $27.40 | - | - | - | $27.40 |
| Already bought | Wheel motor controller, Flipsky Mini FSESC4.20 50 A | | | | | $80.00 |
| Already bought | Wheel motor, SunnySky X2216 V3, 880 KV, short shaft | | | | | est. $27.00 |
| Already bought | Outboard wheel bearing, 625-2RS, 5 x 16 x 5 mm, pack | | | | | $8.43 |
| Already bought | Microcontroller and IMU, from LCSC | | | | | $54.28 |
| Already bought | Both bare boards from JLCPCB, 5 of each, red solder mask | | | | | $69.30 |
| Already bought | Debug probe, STLINK-V3MINIE | | | | | $26.38 |
| **Total** | | | | | | **about $710** |

So far I've spent $265.39 and have about $440 left to order.

Filament is charged by the gram at the university makerspace, and the weights are estimated from the part volumes. I already have the workshop supplies, the charger, the crimp tool and some of the board parts, so those are listed at the end and are not in the total.

The microcontroller and the IMU came from LCSC because none of the authorized distributors had them. Every other board part is in the DigiKey order.

## Amazon

Subtotal is $201.34 before tax plus $33.29 shipping. Most of it ships free, but three items come from other sellers who charge delivery: the belt ($20.00), the steel bar ($8.00) and the battery straps ($5.29). These are the prices in my cart on 2026-12-14. Items without a link are listed by the name of the Amazon listing.

### Mechanical parts

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| Linear rail, MGN9, 200 mm, with one MGN9H carriage | [ReliaBot MGN9 rail](https://www.amazon.com/dp/B07ZJMK891) | 1 rail + 1 carriage | $18.99 | Pick the 200 mm and MGN9H options. The listing also has the shorter MGN9C carriage, which does not fit the carriage plate |
| Drive pulley, GT2 20 tooth, 4 mm bore, 6 mm belt | [WINSINN GT2 20T 4 mm bore](https://www.amazon.com/dp/B07CXSSGF8) | 5 | $5.99 | One needed. Pick the 20 Tooth 4mm Bore option |
| Idler, GT2 20 tooth, toothed, 5 mm bore, with bearings | FBHDZVV GT2 20T idler, 18 mm across and 8.5 mm tall | 5 | $7.99 | One needed. Pick the option with the 5 mm bore |
| Belt, GT2 open, 6 mm wide | [Gates LL-2GT 6 mm belt](https://www.amazon.com/dp/B0894Q7FVG) | 2 m | $13.76 | About 400 mm needed |
| Battery, 3S 2200 mAh LiPo, short pack, XT60 | [Ovonic 3S 2200 mAh 35C, 2-pack](https://www.amazon.com/dp/B08R72ZF6N) | 2 | $34.99 | 75 x 33 x 25 mm, 139 g. One needed, one spare. $33.24 with the coupon |
| Slider mass, steel flat bar 3/4 x 1-1/2 in | 1018 cold rolled steel bar, 0.75 x 1.5 in, 6 in long | 6 in | $6.07 | Cut off 60 mm |
| Heat-set inserts, M3 x 5.7 mm | [ruthex RX-M3x5.7](https://www.amazon.com/dp/B08BCRZZS3) | 100 | $9.99 | 29 needed |
| Wheel encoder board, AS5047P | [Autoro AS5047P encoder module](https://www.amazon.com/dp/B0H15G7NPX) | 1 | $11.99 | 32 x 32 mm with M3 holes. It has no cable. The magnet is in the DigiKey order and the VESC's own sensor lead is soldered to its pads |
| Stop pads, closed-cell neoprene foam, 1/8 in thick, self-adhesive | YUNFOOK neoprene foam sheets, 4 x 4 x 1/8 in, adhesive back | 8 sheets | $7.19 | Two 16 x 15 mm pieces are cut from one sheet, one for the face of each hard stop. Pick the 1/8 in thickness. The foam is soft, so a hard hit squashes it most of the way down |

### Fasteners

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| M3 countersunk, 6, 8 and 10 mm | [iexcell M3 flat-head kit, 250 pcs](https://www.amazon.com/dp/B073J4CRZV) | 50 of each length | $8.96 | M3 x 10 (4), x 8 (2), x 6 (4) |
| M3 nyloc nuts | Mriuuod M3 locknuts, black zinc, 120 pcs | 120 | $5.99 | 16 needed |
| M2 self-tapping screws, 8 and 10 mm | [HanTof M2/M3/M4 self-tapping kit, 625 pcs](https://www.amazon.com/dp/B09CPHWX7P) | 60 of each M2 length | $8.99 | M2 x 8 (10), x 10 (4) |
| M5 x 30 hex standoff, female-female, brass | MECCANIXITY brass hex coupling nuts, M5 x 30 mm | 4 | $6.19 | One needed. It is 7 mm across the flats |
| M5 shims, 5 x 8 mm, stainless, 0.1 to 0.5 mm thick | GKZKNG M5 x 8 mm precision shim washers | 12 of each thickness | $11.99 | Nine of the 0.5 mm shims are needed. They are stacked to make the thicker spacers |

### Wiring

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| XT60 Y-lead, one battery into two loads | XT60 splitter cable, 1 male to 2 female, 12 AWG | 1 | $10.99 | The single end must plug into the battery and the two ends must look like the battery's own plug. Sellers label these both ways, so go by the photo |
| JST XH leads, pre-crimped, with housings | XH 2.54 mm connector kit with pre-crimped leads | 1 kit | $16.99 | Plugs for the encoder, limit switches, roll motor and CAN connectors on the boards |
| Ribbon cable, 2 x 5 IDC, 2.54 mm, 10 cm | [MECCANIXITY 10-pin IDC cable](https://www.amazon.com/dp/B0DTK88WHT) | 5 | $7.89 | One needed, between the boards |
| Battery straps, hook-and-loop, 16 mm wide | [Secure Cable Ties cinch straps, 8 x 5/8 in](https://www.amazon.com/dp/B07MTNGVYP) | 5 | $6.39 | Two needed |

- The steel bar is cold rolled 1018, so it is close to size and has no mill scale. I'll still measure it against the strap before cutting.
- VESC 4.12 hardware uses JST PH 2.0 mm sockets, and Flipsky's manuals for its other 4.x boards show a 4-pin CAN port and a 6-pin sensor port. I couldn't confirm that for the Mini FSESC4.20, so measure the pin pitch on the board before buying the PH lead.
- The CAN lead is made from one PH lead and one XH lead. The VESC pins are ground, CANL, CANH, 5 V and J1 on the carrier is CANH, CANL, ground, unused. Connect CANH to CANH, CANL to CANL and ground to ground, and leave the 5 V wire off.
- The Pololu motor comes with a 6-pin 0.1 in socket that has to be swapped for XH plugs. Red and black are the motor wires and go to a 2-pin plug for J3 on the power board. Blue (encoder supply), green (ground), yellow (A) and white (B) go to a 4-pin plug for J3 on the carrier, in that order.

## Individually sourced hardware

These are bought one or a few at a time, so they are not in the Amazon order. The common screws and plain nuts are $0.10 each at the makerspace. Prices marked est. are my estimates for the single parts. The Buy column includes a few spares. Subtotal is $23.85.

| Item | Need | Buy | Cost | Where it goes |
|---|---|---|---|---|
| M3 x 25 socket-head | 56 | 59 | $5.90 | Junctions to posts and rails (48), end-bracket pinch bolts (4), steel strap (4) |
| M3 x 20 socket-head | 9 | 10 | $1.00 | Axle plates through the long rails (8), belt tension screw (1) |
| M3 x 12 socket-head | 8 | 9 | $0.90 | Belt clamp (2), diagonal braces (4), encoder bracket (2) |
| M3 x 8 socket-head | 10 | 12 | $1.20 | Rail to beam |
| M3 x 6 socket-head | 8 | 9 | $0.90 | Wheel motor to its plate (4), encoder board (4) |
| M3 x 25 button-head | 16 | 18 | $1.80 | Shelf and deck to the rails |
| M3 nut, plain | 62 | 66 | $6.60 | 48 in the junctions, four in the brace seats, two in the belt clamp, four under the carriage end walls for the strap screws, four on the end-bracket pinch bolts |
| M5 x 16 socket-head, A2 stainless | 1 | 1 | est. $0.75 | Axle screw through the bearing. It has to be stainless because it sits next to the encoder magnet |
| M5 x 30 socket-head | 1 | 1 | est. $0.50 | Idler axle |
| M5 nyloc nut | 1 | 1 | est. $0.30 | Idler |
| XT60 plug, pin side, solder-cup type | 1 | 2 | est. $3.00 | J1 on the power board. The second goes on the VESC's battery leads if they arrive bare |
| JST PH 2.0 mm lead, 4-pin, pre-crimped | 1 | 1 | est. $1.00 | CAN lead to the VESC. Measure the VESC's socket first. See the notes under Amazon |

- 58 of the 62 M3 nuts sit in printed pockets and slots sized for standard nuts (5.5 mm across the flats, 2.4 mm thick). Try one nut in a junction pocket before buying the rest. If it doesn't fit, [this DIN 934 pack](https://www.amazon.com/dp/B00DGB3EYY) lists those dimensions.
- The M3 nyloc nuts, the countersunk screws, the self-tapping screws and the thin M5 shims are in the Amazon list.

## DigiKey

Subtotal is $112.19 before tax. Shipping is $18.44: $8.49 for UPS Ground from DigiKey and $9.95 that Pololu charges to send the motor and the driver board. DigiKey also adds an estimated $5.85 in tariffs and $8.05 in sales tax, so the order comes to $144.53. These are the numbers from DigiKey's order preview on 2026-12-16. The same list is in [`BOM-digikey.csv`](BOM-digikey.csv), which can be uploaded to a DigiKey cart. Everything in the table was in stock. I buy one extra of every cheap part.

| Where used | Part | Manufacturer part | DigiKey part | Need | Buy | Each | Line |
|---|---|---|---|---|---|---|---|
| Carrier C4 C6 | Capacitor 2.2 uF 25 V X5R 0805 | CL21A225KAFNNNE | [1276-1763-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1763-1-ND) | 2 | 10 | $0.08 | $0.80 |
| Carrier C7 | Capacitor 470 pF 50 V X7R 0603 | CL10B471KB8NNNC | [1276-1094-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1094-1-ND) | 1 | 10 | $0.032 | $0.32 |
| Carrier C8 | Capacitor 4.7 uF 25 V X5R 0805 | CL21A475KAQNNNE | [1276-CL21A475KAQNNNECT-ND](https://www.digikey.com/en/products/result?keywords=1276-CL21A475KAQNNNECT-ND) | 1 | 5 | $0.13 | $0.65 |
| Carrier C18 C19 | Capacitor 12 pF 50 V C0G 0603 | CL10C120JB8NNNC | [1276-1254-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1254-1-ND) | 2 | 10 | $0.029 | $0.29 |
| Carrier C21 C22 | Capacitor 100 pF 50 V C0G 0603 | CL10C101JB8NNNC | [1276-1008-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1008-1-ND) | 2 | 10 | $0.033 | $0.33 |
| Power C9 | Capacitor 22 nF 50 V X7R 0603 | CL10B223KB8NNNC | [1276-1104-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1104-1-ND) | 1 | 10 | $0.037 | $0.37 |
| Power C4 | Capacitor 22 uF 16 V X5R 0805 | GRM219R61C226ME15L | [490-9952-1-ND](https://www.digikey.com/en/products/result?keywords=490-9952-1-ND) | 1 | 2 | $0.34 | $0.68 |
| Power C3 | Capacitor 22 uF 25 V X7R 1812 | C4532X7R1E226M250KC | [445-1607-1-ND](https://www.digikey.com/en/products/result?keywords=445-1607-1-ND) | 1 | 2 | $1.09 | $2.18 |
| Power C1 | Capacitor 470 uF 25 V electrolytic, 10 x 10 mm | UWT1E471MNL1GS | [493-2194-1-ND](https://www.digikey.com/en/products/result?keywords=493-2194-1-ND) | 1 | 2 | $0.76 | $1.52 |
| Carrier R1 | Resistor 120 ohm 1 % 0603 | RMCF0603FT120R | [RMCF0603FT120RCT-ND](https://www.digikey.com/en/products/result?keywords=RMCF0603FT120RCT-ND) | 1 | 10 | $0.021 | $0.21 |
| Carrier R2 | Resistor 47 ohm 1 % 0603 | RC0603FR-0747RL | [311-47.0HRCT-ND](https://www.digikey.com/en/products/result?keywords=311-47.0HRCT-ND) | 1 | 10 | $0.028 | $0.28 |
| Power R14 | Resistor 2.7 k 1 % 0603 | RC0603FR-072K7L | [311-2.70KHRCT-ND](https://www.digikey.com/en/products/result?keywords=311-2.70KHRCT-ND) | 1 | 10 | $0.028 | $0.28 |
| Power R4 | Resistor 5.9 k 1 % 0603 | ERJ-3EKF5901V | [P5.90KHCT-ND](https://www.digikey.com/en/products/result?keywords=P5.90KHCT-ND) | 1 | 10 | $0.039 | $0.39 |
| Power R12 R16 | Resistor 15 k 1 % 0603 | RMCF0603FT15K0 | [RMCF0603FT15K0CT-ND](https://www.digikey.com/en/products/result?keywords=RMCF0603FT15K0CT-ND) | 2 | 10 | $0.021 | $0.21 |
| Power R2 R9 | Resistor 220 k 1 % 0603 | RC0603FR-07220KL | [311-220KHRCT-ND](https://www.digikey.com/en/products/result?keywords=311-220KHRCT-ND) | 2 | 10 | $0.028 | $0.28 |
| Power R6 | Resistor 1.62 M 1 % 0603 | RC0603FR-071M62L | [13-RC0603FR-071M62LCT-ND](https://www.digikey.com/en/products/result?keywords=13-RC0603FR-071M62LCT-ND) | 1 | 10 | $0.028 | $0.28 |
| Carrier FB1 FB2 | Ferrite bead 600 ohm 0603 | BLM18AG601SN1D | [490-1014-1-ND](https://www.digikey.com/en/products/result?keywords=490-1014-1-ND) | 2 | 5 | $0.13 | $0.65 |
| Carrier Y1 | Crystal 8 MHz, 3.2 x 2.5 mm, 8 pF load | ECS-80-8-33Q-JES-TR | [50-ECS-80-8-33Q-JES-TRCT-ND](https://www.digikey.com/en/products/result?keywords=50-ECS-80-8-33Q-JES-TRCT-ND) | 1 | 2 | $0.87 | $1.74 |
| Carrier U1 | CAN transceiver, SOIC-8 | SN65HVD230DR | [296-11654-1-ND](https://www.digikey.com/en/products/result?keywords=296-11654-1-ND) | 1 | 2 | $3.00 | $6.00 |
| Power U1 | 5 V buck module, 1 A | RPL-1.0-R | [945-RPL-1.0-RCT-ND](https://www.digikey.com/en/products/result?keywords=945-RPL-1.0-RCT-ND) | 1 | 2 | $3.32 | $6.64 |
| Power U2 | Dual comparator, SOIC-8 | LM393DR | [296-1015-1-ND](https://www.digikey.com/en/products/result?keywords=296-1015-1-ND) | 1 | 2 | $0.23 | $0.46 |
| Power U4 | H-bridge driver DRV8874, HTSSOP-16, taken off a Pololu carrier board | 4035 | [2183-4035-ND](https://www.digikey.com/en/products/result?keywords=2183-4035-ND) | 1 | 1 | $11.94 | $11.94 |
| Power Q1 | P-channel MOSFET, SOT-23 | AO3401A | [785-1001-1-ND](https://www.digikey.com/en/products/result?keywords=785-1001-1-ND) | 1 | 2 | $0.52 | $1.04 |
| Power D1 | Zener 10 V, SOD-123 | MMSZ5240B-TP | [353-MMSZ5240B-TPCT-ND](https://www.digikey.com/en/products/result?keywords=353-MMSZ5240B-TPCT-ND) | 1 | 2 | $0.14 | $0.28 |
| Power F1 | Resettable fuse, 3 A hold, 24 V, 1812 | 1812L300/24SLER | [18-1812L300/24SLERCT-ND](https://www.digikey.com/en/products/result?keywords=18-1812L300%2F24SLERCT-ND) | 1 | 2 | $2.63 | $5.26 |
| Carrier J1 J3 | JST XH header, 4-pin, vertical | B4B-XH-A | [455-B4B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B4B-XH-A-ND) | 2 | 3 | $0.17 | $0.51 |
| Carrier J6 | JST XH header, 2-pin, vertical | B2B-XH-A | [455-B2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B2B-XH-A-ND) | 1 | 2 | $0.10 | $0.20 |
| Power J3 | JST XH header, 2-pin, right-angle | S2B-XH-A | [455-S2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-S2B-XH-A-ND) | 1 | 2 | $0.14 | $0.28 |
| Carrier J2 and power J2 | IDC box header, 2 x 5, 2.54 mm | 302-S101 | [ED1543-ND](https://www.digikey.com/en/products/result?keywords=ED1543-ND) | 2 | 3 | $0.27 | $0.81 |
| Carrier J4 | Pin header, 2 x 7, 1.27 mm, through-hole (STDC14) | M50-3500742 | [952-1933-ND](https://www.digikey.com/en/products/result?keywords=952-1933-ND) | 1 | 2 | $1.94 | $3.88 |
| Carrier TP3 TP8 | Test point loop, Keystone 5015 | 5015 | [36-5015CT-ND](https://www.digikey.com/en/products/result?keywords=36-5015CT-ND) | 2 | 3 | $0.20 | $0.60 |
| Slider limit switches | Micro switch with hinge lever | D2F-01L | [SW154-ND](https://www.digikey.com/en/products/result?keywords=SW154-ND) | 2 | 3 | $1.44 | $4.32 |
| Wheel encoder magnet | Magnet 6 x 2.5 mm, diametric | 9049 | [469-1075-ND](https://www.digikey.com/en/products/result?keywords=469-1075-ND) | 1 | 2 | $0.78 | $1.56 |
| Roll motor | Pololu 4841, 4.4:1 25D HP 12 V gearmotor with 48 CPR encoder | 4841 | [2183-4841-ND](https://www.digikey.com/en/products/result?keywords=2183-4841-ND) | 1 | 1 | $56.95 | $56.95 |

- J4 is a plain 2 x 7 through-hole header with 1.27 mm pitch. C21 is only 0.35 mm from the footprint, so a shrouded header doesn't fit. Mark pin 1 on the board so the probe goes in the right way.
- The schematic calls for a 3 A fuse rated at 16 V. The 3 A parts in this size come in 6 V or 24 V, so I picked the 24 V one.
- Capacitors and resistors are bought in tens. The price break at ten makes ten cost about the same as three. The 4.7 uF capacitor is the exception: DigiKey had five in stock, so I bought five.
- The 5.9 k resistor is a Panasonic part because the Yageo one I picked first (RC0603FR-075K9L) was on backorder.
- DigiKey sells the Pololu motor as a marketplace item that ships from Pololu, and Pololu charges its own shipping on top of DigiKey's. It is the same price at pololu.com.
- The DRV8874 was out of stock everywhere as a loose chip. Pololu's DRV8874 carrier board (item 4035) has the same chip in the same HTSSOP-16 package, so I'm buying that and moving the chip to the power board with hot air. It ships from Pololu with the roll motor.
- DigiKey marks some parts as "tariff may apply" and only shows the amount in the cart. The tariff figure above is the estimate from the order preview.

## LCSC

On 2026-12-08 the microcontroller, the IMU and the motor driver were out of stock at DigiKey and at every other authorized distributor I checked (Mouser, Newark, TME, Avnet, Future, and the ST and TI stores). LCSC was the only non-broker seller that had the microcontroller and the IMU, so I ordered those two there. The order came to $54.28 with shipping. LCSC ran out of the motor driver too, so that chip comes off a Pololu board in the DigiKey order.

| Where used | Part | Manufacturer part | LCSC code | Notes |
|---|---|---|---|---|
| Carrier U4 | Microcontroller, LQFP-64 | STM32G473RET6 | [C730120](https://www.lcsc.com/search?q=C730120) |  |
| Carrier U2 | IMU, LGA-14 | ICM-42688-P | [C1850418](https://www.lcsc.com/search?q=C1850418) | About five times its usual price, which is $4.86 at DigiKey |

- The microcontroller is the STM32G473RET6. It is the STM32G474RET6 without the high resolution timer, which I don't use, and the package and pinout are the same, so either one fits. LCSC showed the STM32G474RET6 (C521608) at about $12.65 with only 7 in stock, and DigiKey quotes a 52 week lead time for both. A NUCLEO-G474RE board has the STM32G474RET6 on it for about $20 to $24 at ST and Newark, so it could be used as a donor.
- DigiKey expects the IMU back in stock on 2027-08-03. LCSC also lists parts called ICM-42688-P from other manufacturers (Tokmas, HXY) for under $3, but those are not the TDK part.

## JLCPCB boards

I ordered 5 of each board with red solder mask. The order came to $69.30 with shipping.

- The carrier board is ENIG so it is flat under the IMU and the fine pitch microcontroller. The power board is HASL, which is the cheap option.

## Already bought

| Item | Paid | Notes |
|---|---|---|
| Wheel motor controller, Flipsky Mini FSESC4.20 50 A | $80.00 | Paid in full with tax and shipping included. Comes with a USB lead and a sensor lead but no CAN lead |
| Wheel motor, SunnySky X2216 V3, 880 KV, short shaft | est. $27.00 | Ordered separately |
| Outboard wheel bearing, 625-2RS, 5 x 16 x 5 mm, pack | $8.43 | Ordered separately. $7.99 plus tax. One needed |
| Microcontroller and IMU, from LCSC | $54.28 | Shipping included. See the LCSC section |
| Both bare boards from JLCPCB, 5 of each, red solder mask | $69.30 | Shipping included |
| Debug probe, STLINK-V3MINIE | $26.38 | For the carrier's STDC14 connector. Comes with the STDC14 cable but needs a USB-C cable |

## Makerspace filament

The parts are printed at the university makerspace, which charges for material by the gram. The weights are estimated from the part volumes, so the charge could be anywhere from about $23 to $32. The slicer will give the real number including supports. I assumed no sales tax.

| Material | Estimated weight | Likely range | Rate | Cost | Used for |
|---|---|---|---|---|---|
| PLA-CF, red | 550 g | 450 to 650 g | $0.03 per g | $16.50 | Frame posts, rails, junctions, rail beam and shelf |
| PETG, black | 375 g | 310 to 440 g | $0.02 per g | $7.50 | Brackets, braces, plates, wheel hub, bumper caps, deck and four small parts |
| TPU 95A, black | 85 g | 75 to 90 g | $0.04 per g | $3.40 | One tire |
| **Total** | 1010 g | | | **$27.40** | |

## Parts I already have

These are not in the total. I listed them in case something needs replacing.

### Board parts

These come from an earlier DigiKey order, so I left them off the orders above.

| Where used | Part | Need | Part on hand | Have | Notes |
|---|---|---|---|---|---|
| Carrier C1 C3 C9-C14 C17 C20 C23 and power C2 C7 C8 | Capacitor 100 nF 50 V X7R 0603 | 14 | Murata GCJ188R71H104KA12D | 100 |  |
| Carrier C2 | Capacitor 10 nF 50 V X7R 0603 | 1 | Samsung CL10B103KB8NNNC | 50 |  |
| Carrier C5 | Capacitor 1 uF 25 V X5R 0603 | 1 | Samsung CL10B105KB9VPJC | 50 | 1 uF 50 V X7R, which is a higher rating than the 25 V X5R in the schematic |
| Carrier C15 C16 | Capacitor 1 uF 50 V X7R 0805 | 2 | Murata GCM21BR71H105KA03L | 50 |  |
| Carrier R3 R4 | Resistor 1 k 1 % 0603 | 2 | Yageo RC0603FR-071KL | 100 |  |
| Carrier R5 R6 R7 and power R1 R3 R8 R11 R15 | Resistor 10 k 1 % 0603 | 8 | Yageo RC0603FR-0710KL | 100 |  |
| Power R10 | Resistor 470 ohm 1 % 0603 | 1 | Yageo RC0603FR-07470RP | 25 |  |
| Power R7 | Resistor 47 k 1 % 0603 | 1 | Yageo RC0603FR-0747KL | 25 |  |
| Power R5 R13 | Resistor 100 k 1 % 0603 | 2 | Yageo RC0603FR-07100KL | 100 |  |
| Carrier D1 | LED green 0603 (heartbeat) | 1 | Lite-On LTST-C190KGKT | 25 | Same 0603 size but yellow green instead of pure green |
| Carrier D2 and power D2 | LED red 0603 (fault, battery low) | 2 | Lite-On LTST-C190KRKT | 25 |  |
| Carrier U3 | 3.3 V regulator, SOT-23-5 | 1 | Microchip MIC5219-3.3YM5-TR | 5 |  |
| Carrier J5 | Pin header, 2 x 8, 2.54 mm | 1 | Sullins PEC36SAAN, 1 x 36 strip | 4 | Cut two 8-pin lengths and fit them side by side |

### Workshop supplies

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| Silicone hook-up wire, 24 AWG | [BNTECHGO silicone wire kit, 7 colors](https://www.amazon.com/dp/B09X46RMYR) | 7 x 10 ft | est. $11.00 |  |
| Adhesive hook-and-loop | [VELCRO Brand sticky back, 5 ft x 3/4 in](https://www.amazon.com/dp/B00006IC2L) | 1 roll | est. $10.00 | Under the battery |
| Cable ties, 100 x 2.5 mm | [GTSE 4 in zip ties](https://www.amazon.com/dp/B0862FSL2K) | 100 | about $5.99 | Two needed, on the VESC |
| Foam mounting tape | [3M VHB 5952, 1/2 in x 15 ft](https://www.amazon.com/dp/B01BT0A6MG) | 1 roll | est. $12.00 | Under the VESC |
| Threadlocker, medium | [Loctite 243, 6 ml](https://www.amazon.com/dp/B004L439FE) | 1 | about $9.07 | Hub nut |
| Solder paste, Sn63/Pb37 no-clean | [Chip Quik SMD291AXT4, 15 g](https://www.amazon.com/dp/B07B3WXYM6) | 1 | est. $17.00 | For the two boards |

### Tools

| Item | Where | Price | Notes |
|---|---|---|---|
| LiPo balance charger with mains supply | [ISDT 608AC](https://www.amazon.com/dp/B0B4DBZ9DK) at Amazon | est. $60.00 | |
| Crimp tool for JST and Dupont terminals | [iCrimp SN-2549](https://www.amazon.com/dp/B01N4L8QMW) at Amazon | est. $19.00 | |
