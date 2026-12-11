# Bill of materials

This is everything needed to build one robot, grouped by where I order it. I use Amazon first and DigiKey second. Other sellers are only used for parts those two do not have or where they are clearly cheaper. Prices were checked on 2026-12-08 for delivery in Wisconsin. Shipping is listed per order and sales tax is 5.5 %.

How to read the prices:

- A plain price was read on the seller's own page.
- A price marked about came from a search result or a price comparison site. It may be a few days old or include a coupon.
- A price marked est. is my estimate. I could not read Amazon's product pages directly, so most Amazon prices are estimates. The listings are real, but check the price and the Prime badge in the cart.

## Summary

| Order | What | Items | Shipping | Import duty | Tax | Total |
|---|---|---|---|---|---|---|
| Amazon | Mechanical parts, fasteners, wiring | $260.99 | free with Prime | - | $14.35 | $275.34 |
| Loose hardware | Socket-head and button-head screws and plain nuts, bought by the piece | $17.60 | - | - | - | $17.60 |
| DigiKey | Roll motor, connectors and the board parts that are cheapest there | $68.92 | $4.99 | - | $4.07 | $77.98 |
| LCSC | The three chips DigiKey is out of and the board parts that are cheaper there | $53.98 | $15.00 | est. $13.49 | $3.79 | $86.27 |
| JLCPCB | Both bare boards, 5 of each, and a stencil for each | $27.00 | $15.00 | est. $12.75 | $2.31 | $57.06 |
| Tindie | Wheel encoder board | $17.00 | $8.00 | - | $1.38 | $26.38 |
| Makerspace | Filament for the printed parts, charged per gram | $27.40 | - | - | - | $27.40 |
| Already bought | Wheel motor controller, Flipsky Mini FSESC4.20 50 A | | | | | $80.00 |
| **Total** | | | | | | **about $650** |

Of that, $80.00 is already spent and about $570 is left to order.

Filament is charged by the gram at the university makerspace. The weights are estimated from the part volumes. I already have the workshop supplies, the charger, the crimp tool, the debug probe and some of the board parts. Those are listed at the end for reference and are not in the total.

The board components are split between DigiKey and LCSC to get the lowest total. The three out of stock chips have to come from LCSC anyway, so I added the parts that are cheaper there to the same order. That saves about $8 compared to buying them at DigiKey. I also checked Mouser and it had none of the three chips.

## Amazon

Subtotal $260.99 before tax. Shipping is free with Prime on eligible listings. A few of these are sold by third party sellers, so confirm the Prime badge on each one.

### Mechanical parts

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| Linear rail, MGN9, 200 mm, with one MGN9H carriage | [ReliaBot MGN9 rail](https://www.amazon.com/dp/B07ZJMK891) | 1 rail + 1 carriage | about $18.04 | Pick the 200 mm and MGN9H options. The listing also has the shorter MGN9C carriage |
| Drive pulley, GT2 20 tooth, 4 mm bore, 6 mm belt | [BQMT GT2 20T 4 mm bore](https://www.amazon.com/dp/B0H79JVW8L) | 5 | est. $8.00 | One used |
| Idler, GT2 20 tooth, toothed, 5 mm bore, with bearings | [BEMONOC GT2 20T idler](https://www.amazon.com/dp/B075Q5VGN9) | 5 | est. $9.00 | One used. Make sure the photo shows teeth because smooth idlers are sold under the same title |
| Belt, GT2 open, 6 mm wide | [Gates LL-2GT 6 mm belt](https://www.amazon.com/dp/B0894Q7FVG) | 2 m | est. $12.00 | About 400 mm used |
| Wheel motor, SunnySky X2216 V3, 880 KV, short shaft | [SunnySky X2216 V3 short shaft 880KV](https://www.amazon.com/dp/B0BNPZ14SZ) | 1 | est. $27.00 | $24.99 at sunnyskyusa.com plus their shipping |
| Battery, 3S 2200 mAh LiPo, short pack, XT60 | [Ovonic 3S 2200 mAh 35C, 2-pack](https://www.amazon.com/dp/B08R72ZF6N) | 2 | about $35.00 | 75 x 33 x 25 mm, 139 g. One used, one spare. $33.24 was shown with a coupon |
| Outboard wheel bearing, 625-2RS, 5 x 16 x 5 mm | [Donepart 625-2RS](https://www.amazon.com/dp/B09C5X7W8J) | 10 | est. $8.00 | One used |
| Slider mass, steel flat bar 3/4 x 1-1/2 in | [Online Metal Supply A36 flat, 12 in](https://www.amazon.com/dp/B0FMH1Z2JQ) | 12 in | est. $18.00 | Cut off 60 mm. It is hot rolled, so measure it against the strap before cutting. See the notes below |
| Heat-set inserts, M3 x 5.7 mm | [ruthex RX-M3x5.7](https://www.amazon.com/dp/B08BCRZZS3) | 100 | est. $10.00 | 29 used |

### Fasteners

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| M3 countersunk, 6, 8 and 10 mm | [iexcell M3 flat-head kit, 250 pcs](https://www.amazon.com/dp/B073J4CRZV) | 50 of each length | $8.96 | M3 x 10 (4), x 8 (2), x 6 (4) |
| M3 nyloc nuts | [MonsterBolts M3 nyloc, DIN 985](https://www.amazon.com/dp/B083YVFSD9) | 50 | est. $7.00 | 16 used |
| M2 self-tapping screws, 6, 8 and 10 mm | [HanTof M2/M3/M4 self-tapping kit, 625 pcs](https://www.amazon.com/dp/B09CPHWX7P) | 60 of each M2 length | about $8.99 | M2 x 6 (2), x 8 (10), x 10 (2) |
| M5 x 30 hex standoff, female-female | [SINEKY M5 hex spacer](https://www.amazon.com/dp/B0D62YRKKD) | 5 | est. $8.00 | Pick the 30 mm length. It should be 8 mm across the flats but the listing does not say |
| M5 x 16 and M5 x 30 socket-head, stainless | [M5 stainless socket-head kit](https://www.amazon.com/dp/B08H28S19K) | 8 of each length | est. $10.00 | One of each used. The M5 x 16 has to be stainless because it sits next to the encoder magnet |
| M5 nyloc nuts | [MonsterBolts M5 nyloc, stainless](https://www.amazon.com/dp/B07MTM2HSS) | 10 | est. $6.00 | One used |
| M5 shims, 5 x 8 x 0.5 mm | [uxcell M5 thin washers](https://www.amazon.com/dp/B0CFVDXC88) | 100 | est. $7.00 | Pick the 5 x 8 x 0.5 mm option |
| M5 shims, 5 x 8 x 1 mm | [Stainless shim washers 5 x 8 x 1](https://www.amazon.com/dp/B0G5LFGM6J) | 50 | est. $7.00 | Four shims are used in all, 0.5 to 1.5 mm thick |

### Wiring

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| XT60 Y-lead, one battery into two loads | [Nuofany XT60 splitter, 12 AWG, 0.3 m](https://www.amazon.com/dp/B0FRF8RHR2) | 1 | est. $9.00 | The single end must plug into the battery and the two ends must look like the battery's own plug. Sellers label these both ways, so go by the photo |
| XT60 plugs, plain solder-cup type, in pairs | Amass XT60 male and female pairs, search for a 5 pair pack | 5 pairs | est. $8.00 | One of the pin side halves is J1 on the power board. Another goes on the VESC's battery leads if they arrive bare |
| JST XH leads, pre-crimped, with housings | [XH 2.54 mm kit with 22 AWG leads](https://www.amazon.com/dp/B0CM315RFP) | 2 to 6 pin housings, 90 leads | est. $11.00 | Plugs for the encoder, limit switch, roll motor and CAN connectors on the boards |
| JST PH 2.0 mm leads, pre-crimped, with housings | [Kidisoii JST PH kit](https://www.amazon.com/dp/B0CKZCKT6M) | 2 to 10 pin housings, 100 leads | est. $11.00 | For the VESC's 4-pin CAN and 6-pin sensor sockets. Measure the VESC's sockets before ordering. See the notes below |
| Ribbon cable, 2 x 5 IDC, 2.54 mm, 10 cm | [MECCANIXITY 10-pin IDC cable](https://www.amazon.com/dp/B0DTK88WHT) | 5 | est. $7.00 | One used, between the boards |
| Battery straps, hook-and-loop, 16 mm wide | [Secure Cable Ties cinch straps, 8 x 5/8 in](https://www.amazon.com/dp/B07MTNGVYP) | 5 | est. $7.00 | Two used |

- The steel bar on Amazon is hot rolled A36. It has mill scale and can be up to 0.8 mm over or under size. The mass comes out the same. For a cleaner fit, Speedy Metals sells cold finished 1018 in this size at $14.04 for 12 in plus shipping.
- VESC 4.12 hardware uses JST PH 2.0 mm sockets, and Flipsky's manuals for its other 4.x boards show a 4-pin CAN port and a 6-pin sensor port. I could not confirm this for the Mini FSESC4.20, so measure the pin pitch on the board before opening the PH kit.
- The CAN lead is made from one PH lead and one XH lead. The VESC's pins are ground, CANL, CANH, 5 V. J1 on the carrier is CANH, CANL, ground, unused. Connect CANH to CANH, CANL to CANL and ground to ground, and leave the 5 V wire off.
- The Pololu motor ends in a 6-pin 0.1 in socket that needs to be replaced with XH plugs. Red and black are the motor wires and go to a 2-pin plug for J3 on the power board. Blue (encoder supply), green (ground), yellow (A) and white (B) go to a 4-pin plug for J3 on the carrier in that order.

## Loose hardware

I can get socket-head and button-head screws and plain nuts by the piece for $0.10 each, so these are not in the Amazon order. The quantities to buy include a few spares. Subtotal $17.60.

| Item | Used | Buy | Cost | Where it goes |
|---|---|---|---|---|
| M3 x 25 socket-head | 52 | 55 | $5.50 | Junctions to posts and rails (48), end-bracket pinch bolts (4) |
| M3 x 20 socket-head | 9 | 10 | $1.00 | Axle plates through the long rails (8), belt tension screw (1) |
| M3 x 16 socket-head | 2 | 3 | $0.30 | Encoder bracket |
| M3 x 12 socket-head | 6 | 7 | $0.70 | Belt clamp (2), diagonal braces (4) |
| M3 x 8 socket-head | 14 | 16 | $1.60 | Rail to beam (10), steel strap (4) |
| M3 x 6 socket-head | 4 | 5 | $0.50 | Wheel motor to its plate |
| M3 x 25 button-head | 16 | 18 | $1.80 | Shelf and deck to the rails |
| M3 nut, plain | 58 | 62 | $6.20 | 48 in the junctions, four in the brace seats, two in the belt clamp, four on the end-bracket pinch bolts |

- 54 of the 58 M3 nuts sit in printed pockets sized for standard nuts, 5.5 mm across the flats and 2.4 mm thick. Try one nut in a junction pocket before buying the rest. If they do not fit, [this DIN 934 pack](https://www.amazon.com/dp/B00DGB3EYY) lists those dimensions.
- The nyloc nuts, the stainless M5 x 16 screw, the countersunk screws, the self-tapping screws and the thin M5 shims are still in the Amazon list.

## DigiKey

Subtotal $68.92 before tax plus $4.99 shipping. That is USPS Ground Advantage, the cheapest rate DigiKey lists. FedEx or UPS Ground is $8.49. The same list is in [`BOM-digikey.csv`](BOM-digikey.csv), which can be uploaded to a DigiKey cart. All prices in this table were read on DigiKey's pages and everything was in stock.

| Where used | Part | Manufacturer part | DigiKey part | Need | Buy | Each | Line |
|---|---|---|---|---|---|---|---|
| Carrier C4 C6 | Capacitor 2.2 uF 25 V X5R 0805 | CL21A225KAFNNNE | [1276-1763-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1763-1-ND) | 2 | 10 | $0.08 | $0.80 |
| Carrier C7 | Capacitor 470 pF 50 V X7R 0603 | CL10B471KB8NNNC | [1276-1094-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1094-1-ND) | 1 | 10 | $0.032 | $0.32 |
| Carrier C18 C19 | Capacitor 12 pF 50 V C0G 0603 | CL10C120JB8NNNC | [1276-1254-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1254-1-ND) | 2 | 10 | $0.029 | $0.29 |
| Power C9 | Capacitor 22 nF 50 V X7R 0603 | CL10B223KB8NNNC | [1276-1104-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1104-1-ND) | 1 | 10 | $0.037 | $0.37 |
| Power C4 | Capacitor 22 uF 16 V X5R 0805 | CL21A226MOCLRNC | [1276-6780-1-ND](https://www.digikey.com/en/products/result?keywords=1276-6780-1-ND) | 1 | 2 | $0.39 | $0.78 |
| Power C1 | Capacitor 470 uF 25 V electrolytic, 10 x 10 mm | UWT1E471MNL1GS | [493-2194-1-ND](https://www.digikey.com/en/products/result?keywords=493-2194-1-ND) | 1 | 1 | $0.76 | $0.76 |
| Power R12 R16 | Resistor 15 k 1 % 0603 | RMCF0603FT15K0 | [RMCF0603FT15K0CT-ND](https://www.digikey.com/en/products/result?keywords=RMCF0603FT15K0CT-ND) | 2 | 10 | $0.021 | $0.21 |
| Carrier Y1 | Crystal 8 MHz, 3.2 x 2.5 mm, 8 pF load | ECS-80-8-33Q-JES-TR | [50-ECS-80-8-33Q-JES-TRCT-ND](https://www.digikey.com/en/products/result?keywords=50-ECS-80-8-33Q-JES-TRCT-ND) | 1 | 1 | $0.87 | $0.87 |
| Power U1 | 5 V buck module, 1 A | RPL-1.0-R | [945-RPL-1.0-RCT-ND](https://www.digikey.com/en/products/result?keywords=945-RPL-1.0-RCT-ND) | 1 | 1 | $3.32 | $3.32 |
| Power U2 | Dual comparator, SOIC-8 | LM393DR | [296-1015-1-ND](https://www.digikey.com/en/products/result?keywords=296-1015-1-ND) | 1 | 1 | $0.23 | $0.23 |
| Power D1 | Zener 10 V, SOD-123 | MMSZ5240B-TP | [353-MMSZ5240B-TPCT-ND](https://www.digikey.com/en/products/result?keywords=353-MMSZ5240B-TPCT-ND) | 1 | 2 | $0.14 | $0.28 |
| Carrier J1 J3 | JST XH header, 4-pin, vertical | B4B-XH-A | [455-B4B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B4B-XH-A-ND) | 2 | 2 | $0.17 | $0.34 |
| Carrier J6 | JST XH header, 2-pin, vertical | B2B-XH-A | [455-B2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B2B-XH-A-ND) | 1 | 1 | $0.10 | $0.10 |
| Power J3 | JST XH header, 2-pin, right-angle | S2B-XH-A | [455-S2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-S2B-XH-A-ND) | 1 | 1 | $0.14 | $0.14 |
| Carrier J2 and power J2 | IDC box header, 2 x 5, 2.54 mm | 302-S101 | [ED1543-ND](https://www.digikey.com/en/products/result?keywords=ED1543-ND) | 2 | 2 | $0.27 | $0.54 |
| Carrier TP3 TP8 | Test point loop, Keystone 5015 | 5015 | [36-5015CT-ND](https://www.digikey.com/en/products/result?keywords=36-5015CT-ND) | 2 | 2 | $0.20 | $0.40 |
| Slider limit switch | Micro switch with hinge lever | D2F-01L | [SW154-ND](https://www.digikey.com/en/products/result?keywords=SW154-ND) | 1 | 1 | $1.44 | $1.44 |
| Wheel encoder magnet (spare) | Magnet 6 x 2.5 mm, diametric | 9049 | [469-1075-ND](https://www.digikey.com/en/products/result?keywords=469-1075-ND) | 1 | 1 | $0.78 | $0.78 |
| Roll motor | Pololu 4841, 4.4:1 25D HP 12 V gearmotor with 48 CPR encoder | 4841 | [2183-4841-ND](https://www.digikey.com/en/products/result?keywords=2183-4841-ND) | 1 | 1 | $56.95 | $56.95 |

- Capacitors and resistors are bought in tens. At that quantity the price per part drops enough that ten cost about the same as three.
- DigiKey sells the Pololu motor as a marketplace item that ships from Pololu, so it may add a separate shipping charge in the cart. It is the same price at pololu.com.
- DigiKey marks some parts as tariff may apply and only shows the amount in the cart, so the total can come out slightly higher.

## LCSC

On 2026-12-08 the microcontroller, the IMU and the motor driver were out of stock at DigiKey and at every other authorized distributor I checked. That was Mouser, Newark, TME, Avnet, Future, and the ST and TI stores. LCSC was the only seller with stock that is not a broker. The LCSC prices and stock here came from a price comparison site and not from LCSC's own pages, so check each line in the cart. If a part turns out to cost more than the DigiKey price next to it, buy it at DigiKey instead.

Subtotal $53.98 before tax. Shipping is est. $15.00 and import duty is est. $13.49. The part codes are in [`BOM-lcsc.csv`](BOM-lcsc.csv).

### Chips that are out of stock everywhere else

| Where used | Part | Manufacturer part | LCSC code | Price | Notes |
|---|---|---|---|---|---|
| Carrier U4 | Microcontroller, LQFP-64 | STM32G473RET6 | [C730120](https://www.lcsc.com/search?q=C730120) | about $20.10 | 318 in stock on 2026-12-11 |
| Carrier U2 | IMU, LGA-14 | ICM-42688-P | [C1850418](https://www.lcsc.com/search?q=C1850418) | about $25.04 | About five times its usual price, which is $4.86 at DigiKey |
| Power U4 | H-bridge driver, HTSSOP-16 | DRV8874PWPR | [C1855818](https://www.lcsc.com/search?q=C1855818) | about $3.51 |  |

### Board parts that are cheaper at LCSC

LCSC sells in minimum packs, so the Buy column is often 100. The At DigiKey column is what the same line would cost there.

| Where used | Part | Part at LCSC | LCSC code | Need | Buy | Each | Line | At DigiKey |
|---|---|---|---|---|---|---|---|---|
| Carrier C8 | Capacitor 4.7 uF 25 V X5R 0805 | Samsung CL21A475KAQNNNE | [C1779](https://www.lcsc.com/search?q=C1779) | 1 | 20 | $0.0206 | $0.41 | $0.72 |
| Carrier C21 C22 | Capacitor 100 pF 50 V C0G 0603 | Fenghua 0603CG101J500NT | [C1635](https://www.lcsc.com/search?q=C1635) | 2 | 20 | $0.0046 | $0.09 | $0.33 |
| Power C3 | Capacitor 22 uF 25 V X7R 1812 | TDK C4532X7R1E226MT000N | [C76690](https://www.lcsc.com/search?q=C76690) | 1 | 1 | $0.68 | $0.68 | $1.09 |
| Carrier R1 | Resistor 120 ohm 1 % 0603 | UniOhm 0603WAF1200T5E | [C22787](https://www.lcsc.com/search?q=C22787) | 1 | 100 | $0.0018 | $0.18 | $0.21 |
| Carrier R2 | Resistor 47 ohm 1 % 0603 | Yageo RC0603FR-0747RL | [C114623](https://www.lcsc.com/search?q=C114623) | 1 | 100 | $0.0024 | $0.24 | $0.28 |
| Power R14 | Resistor 2.7 k 1 % 0603 | UniOhm 0603WAF2701T5E | [C13167](https://www.lcsc.com/search?q=C13167) | 1 | 100 | $0.0017 | $0.17 | $0.28 |
| Power R4 | Resistor 5.9 k 1 % 0603 | UniOhm 0603WAF5901T5E | [C23071](https://www.lcsc.com/search?q=C23071) | 1 | 100 | $0.0018 | $0.18 | $0.30 |
| Power R2 R9 | Resistor 220 k 1 % 0603 | UniOhm 0603WAF2203T5E | [C22961](https://www.lcsc.com/search?q=C22961) | 2 | 100 | $0.0015 | $0.15 | $0.28 |
| Power R6 | Resistor 1.62 M 1 % 0603 | UniOhm 0603WAF1624T5E | [C407540](https://www.lcsc.com/search?q=C407540) | 1 | 100 | $0.0009 | $0.09 | $0.28 |
| Carrier FB1 FB2 | Ferrite bead 600 ohm 0603 | Murata BLM18AG601SN1D | [C19330](https://www.lcsc.com/search?q=C19330) | 2 | 50 | $0.0087 | $0.43 | $0.65 |
| Carrier U1 | CAN transceiver, SOIC-8 | TI SN65HVD230DR | [C12084](https://www.lcsc.com/search?q=C12084) | 1 | 1 | $0.58 | $0.58 | $3.00 |
| Power Q1 | P-channel MOSFET, SOT-23 | Alpha & Omega AO3401A | [C15127](https://www.lcsc.com/search?q=C15127) | 1 | 5 | $0.08 | $0.40 | $1.04 |
| Power F1 | Resettable fuse, 3 A hold, 24 V, 1812 | Littelfuse 1812L300/24SLER | [C1512049](https://www.lcsc.com/search?q=C1512049) | 1 | 1 | $1.40 | $1.40 | $2.63 |
| Carrier J4 | Pin header, 2 x 7, 1.27 mm, through-hole (STDC14) | XYECONN XY-PZ127V-12-14P | [C53200660](https://www.lcsc.com/search?q=C53200660) | 1 | 5 | $0.065 | $0.33 | $1.94 |

- LCSC ships from China and does not publish US shipping rates. Buyers have reported about $7 to $22 for a small package. Duty is not collected at checkout. The carrier may bill it at delivery, and I estimated it at 25 %. Some packages sent by postal services arrived with no duty charged.
- LCSC can ship its package together with a JLCPCB order. The JLCPCB order is addressed to LCSC's Hong Kong warehouse and then selected at LCSC checkout. That replaces two shipping charges with one. I could not find how duty is handled on a combined US package.
- The microcontroller is the STM32G473RET6. It is the STM32G474RET6 without the high resolution timer, which this board does not use, and the package and pinout are the same, so either chip fits. LCSC showed the STM32G474RET6 (C521608) at about $12.65 with only 7 in stock. DigiKey quotes a 52 week lead time for both. A NUCLEO-G474RE board has the STM32G474RET6 on it and was listed at about $20 to $24 at ST and Newark, so it can be used as a donor.
- DigiKey expects the IMU back in stock on 2027-08-03. LCSC also lists parts called ICM-42688-P from other manufacturers (Tokmas, HXY) for under $3. Those are not the TDK part.
- JLCPCB's parts database showed the motor driver at about $1.01, so the real price may be lower than listed. DigiKey expects stock on 2027-03-01. The DRV8876PWPR is in stock there at $1.95. It is the 3.5 A part in the same family, which still covers the 2.4 A limit used here. Its current sense scaling is different, so R14 and the limit would need to be recalculated from its datasheet.
- The capacitors and resistors on this order are from Fenghua, UniOhm, Samsung and Yageo. They have the same value, tolerance, voltage and package as the DigiKey parts they replace.
- J4 is a plain 2 x 7 through hole header with 1.27 mm pitch. C21 sits 0.35 mm from the footprint, which leaves no room for a shrouded header, so mark pin 1 on the board when plugging in the probe.
- The schematic calls for a 3 A fuse rated at 16 V. The 3 A parts in this size are rated for either 6 V or 24 V, so I picked the 24 V one.

## JLCPCB boards

These prices are estimates. The real quote shows up when the Gerbers are uploaded.

| Line | Price | Notes |
|---|---|---|
| Carrier board, 4-layer, 50 x 50 mm, ENIG finish, 5 pcs | est. $19.00 | ENIG does not qualify for JLCPCB's $2 small board offer. This is the offer price plus about $17 for the finish |
| Power board, 4-layer, 50.0 x 42.9 mm, HASL finish, 5 pcs | est. $2.00 | JLCPCB's $2 offer for 4-layer boards up to 50 x 50 mm. It applies to one design per order, so this board is about $7 if the offer is refused |
| Stencil for the carrier board, frameless | about $3.00 | JLCPCB's price for a frameless stencil up to 100 x 100 mm |
| Stencil for the power board, frameless | about $3.00 |  |
| US import duty on the boards, 35 % | est. $7.35 | JLCPCB collects it at checkout |
| US import duty on the stencils, 90 % | est. $5.40 | JLCPCB collects it at checkout |
| Shipping, economy with duty prepaid | est. $15.00 | Buyers reported $12 to $13 for boards alone in 2026, so I added a little for the stencils. DHL Express is $16 to $45 |

- The carrier board is ENIG because it is flat under the IMU and the fine pitch microcontroller. The power board is HASL, which is the cheap option.
- There is one solder paste stencil per board. They ship with the boards.
- JLCPCB charges Wisconsin sales tax on the boards, the stencils and the shipping.

## Tindie wheel encoder

| Item | Price | Shipping | Notes |
|---|---|---|---|
| [SmallRobots AS5047P encoder board with cable and magnet](https://www.tindie.com/products/smallrobots/as5047p-encoder-board-for-robots-motor-control/) | $17.00 | est. $8.00 | One left in stock when I checked. The seller is in Vienna, and shipping and any duty are shown at checkout. The board has a 6-pin JST SH socket for SPI and comes with a matching cable and one 6 x 2.5 mm magnet |

## Already bought

| Item | Paid | Notes |
|---|---|---|
| Wheel motor controller, Flipsky Mini FSESC4.20 50 A | $80.00 | Paid in full with tax and shipping included. Comes with a USB lead and a sensor lead but no CAN lead |

## Makerspace filament

The parts are printed at the university makerspace, which charges for material by the gram. The weights are estimates from the part volumes, so the charge could be anywhere from about $23 to $32. The slicer gives the real number including supports. I assumed no sales tax.

| Material | Estimated weight | Likely range | Rate | Cost | Used for |
|---|---|---|---|---|---|
| PLA-CF, red | 550 g | 450 to 650 g | $0.03 per g | $16.50 | Frame posts, rails, junctions, rail beam and shelf |
| PETG, black | 375 g | 310 to 440 g | $0.02 per g | $7.50 | Brackets, braces, plates, wheel hub, bumper caps, deck and four small parts |
| TPU 95A, black | 85 g | 75 to 90 g | $0.04 per g | $3.40 | One tire |
| **Total** | 1010 g | | | **$27.40** | |

## Parts I already have

These are not in the total. They are listed in case something needs replacing.

### Board parts

These are covered by parts from an earlier DigiKey order, so they are left off the orders above.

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
| Cable ties, 100 x 2.5 mm | [GTSE 4 in zip ties](https://www.amazon.com/dp/B0862FSL2K) | 100 | about $5.99 | Two used, on the VESC |
| Foam mounting tape | [3M VHB 5952, 1/2 in x 15 ft](https://www.amazon.com/dp/B01BT0A6MG) | 1 roll | est. $12.00 | Under the VESC |
| Threadlocker, medium | [Loctite 243, 6 ml](https://www.amazon.com/dp/B004L439FE) | 1 | about $9.07 | Hub nut |
| Solder paste, Sn63/Pb37 no-clean | [Chip Quik SMD291AXT4, 15 g](https://www.amazon.com/dp/B07B3WXYM6) | 1 | est. $17.00 | For the two boards |

### Tools

| Item | Where | Price | Notes |
|---|---|---|---|
| LiPo balance charger with mains supply | [ISDT 608AC](https://www.amazon.com/dp/B0B4DBZ9DK) at Amazon | est. $60.00 | |
| Crimp tool for JST and Dupont terminals | [iCrimp SN-2549](https://www.amazon.com/dp/B01N4L8QMW) at Amazon | est. $19.00 | |
| Debug probe for the carrier's STDC14 connector | [STLINK-V3MINIE at the ST store](https://estore.st.com/en/stlink-v3minie-cpn.html) | $25.51 | DigiKey is out. Comes with the STDC14 cable but needs a USB-C cable |
