# Bill of materials

Everything needed to build one robot, grouped by where it is ordered. Amazon is the first choice and DigiKey the second; other sellers appear only for what neither of them has, or where they are clearly cheaper. Prices were read on 2026-12-08 and are for delivery in Wisconsin: shipping is listed per order and sales tax is taken as 5.5 %.

How far to trust each price:

- A plain price was read on the seller's own page.
- "about" means the price came from a search result or a price-comparison site, so it may be a few days old or include a coupon.
- "est." is an estimate. Amazon would not show its product pages to an automated lookup, so most Amazon prices are estimates. The listings themselves are real; check the price and the Prime badge in the cart.

## Summary

| Order | What | Items | Shipping | Import duty | Tax | Total |
|---|---|---|---|---|---|---|
| Amazon | Mechanical parts, fasteners, wiring | $291.88 | free with Prime | - | $16.05 | $307.93 |
| DigiKey | Roll motor, connectors and the board parts it is cheapest for | $70.10 | $4.99 | - | $4.13 | $79.22 |
| LCSC | The three chips DigiKey is out of, and the board parts LCSC is cheaper for | $50.07 | $15.00 | est. $12.52 | $3.58 | $81.16 |
| JLCPCB | Both bare boards, 5 of each | $9.00 | $13.00 | est. $3.15 | $1.21 | $26.36 |
| Tindie | Wheel encoder board | $17.00 | $8.00 | - | $1.38 | $26.38 |
| Makerspace | Filament for the printed parts, charged per gram | $26.90 | - | - | - | $26.90 |
| Already bought | Wheel motor controller, Flipsky Mini FSESC4.20 50 A | | | | | $80.00 |
| **Everything** | | | | | | **about $630** |

Of that, $80.00 is already spent and about $550 is still to order.

Filament is charged by the gram at the university makerspace's rates, with the weights estimated from the part volumes. Workshop supplies, the charger, the crimp tool and the debug probe are already on hand, so they are listed at the end for reference and are not in the total.

The board components are split between DigiKey and LCSC to get the lowest total. LCSC has to be used for the three chips nobody else has, so the lines it sells for less ride along on that order: that saves about $10 against buying them at DigiKey. Mouser was checked too and had none of the three chips.

## Amazon

Subtotal $291.88 before tax. Shipping is free with Prime on Prime-eligible listings; a few of these are sold by other sellers through Amazon, so confirm the badge on each.

### Mechanical parts

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| Linear rail, MGN9, 200 mm, with one MGN9H carriage | [ReliaBot MGN9 rail](https://www.amazon.com/dp/B07ZJMK891) | 1 rail + 1 carriage | about $18.04 | Pick the 200 mm and MGN9H options; the listing also holds the short MGN9C carriage |
| Drive pulley, GT2 20 tooth, 4 mm bore, 6 mm belt | [BQMT GT2 20T 4 mm bore](https://www.amazon.com/dp/B0H79JVW8L) | 5 | est. $8.00 | One used |
| Idler, GT2 20 tooth, toothed, 5 mm bore, with bearings | [BEMONOC GT2 20T idler](https://www.amazon.com/dp/B075Q5VGN9) | 5 | est. $9.00 | One used. Check the photo shows teeth: smooth idlers are sold under the same title |
| Belt, GT2 open, 6 mm wide | [Gates LL-2GT 6 mm belt](https://www.amazon.com/dp/B0894Q7FVG) | 2 m | est. $12.00 | About 400 mm used |
| Wheel motor, SunnySky X2216 V3, 880 KV, short shaft | [SunnySky X2216 V3 short shaft 880KV](https://www.amazon.com/dp/B0BNPZ14SZ) | 1 | est. $27.00 | $24.99 at sunnyskyusa.com, plus their shipping |
| Battery, 3S 2200 mAh LiPo, short pack, XT60 | [Ovonic 3S 2200 mAh 35C, 2-pack](https://www.amazon.com/dp/B08R72ZF6N) | 2 | about $35.00 | 75 x 33 x 25 mm, 139 g. One used, one spare. $33.24 was shown with a coupon |
| Outboard wheel bearing, 625-2RS, 5 x 16 x 5 mm | [Donepart 625-2RS](https://www.amazon.com/dp/B09C5X7W8J) | 10 | est. $8.00 | One used |
| Slider mass: steel flat bar 3/4 x 1-1/2 in | [Online Metal Supply A36 flat, 12 in](https://www.amazon.com/dp/B0FMH1Z2JQ) | 12 in | est. $18.00 | Cut 60 mm off. Hot-rolled, so measure it against the strap before cutting; see the notes |
| Heat-set inserts, M3 x 5.7 mm | [ruthex RX-M3x5.7](https://www.amazon.com/dp/B08BCRZZS3) | 100 | est. $10.00 | 29 used |

### Fasteners

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| M3 socket-head screws, 6 to 20 mm, and M3 nuts | [Kadrick M3 socket-head kit, 400 pcs](https://www.amazon.com/dp/B0B51BFSWZ) | 30 to 40 of each length, 200 nuts | est. $10.00 | M3 x 20 (9), x 16 (2), x 12 (6), x 8 (14), x 6 (4), and the 58 plain nuts |
| M3 x 25 socket-head | [uxcell M3 x 25, black, 12.9](https://www.amazon.com/dp/B00W97N7R0) | 100 | est. $11.00 | 52 used |
| M3 x 25 button-head | [uxcell M3 x 25 button head](https://www.amazon.com/dp/B09Q5VR7R3) | 50 | about $9.89 | 16 used |
| M3 countersunk, 6, 8 and 10 mm | [iexcell M3 flat-head kit, 250 pcs](https://www.amazon.com/dp/B073J4CRZV) | 50 of each length | $8.96 | M3 x 10 (4), x 8 (2), x 6 (4) |
| M3 nyloc nuts | [MonsterBolts M3 nyloc, DIN 985](https://www.amazon.com/dp/B083YVFSD9) | 50 | est. $7.00 | 16 used |
| M2 self-tapping screws, 6, 8 and 10 mm | [HanTof M2/M3/M4 self-tapping kit, 625 pcs](https://www.amazon.com/dp/B09CPHWX7P) | 60 of each M2 length | about $8.99 | M2 x 6 (2), x 8 (10), x 10 (2) |
| M5 x 30 hex standoff, female-female | [SINEKY M5 hex spacer](https://www.amazon.com/dp/B0D62YRKKD) | 5 | est. $8.00 | Pick the 30 mm length. Should be 8 mm across flats; the listing does not say |
| M5 x 16 and M5 x 30 socket-head, stainless | [M5 stainless socket-head kit](https://www.amazon.com/dp/B08H28S19K) | 8 of each length | est. $10.00 | One of each used. The M5 x 16 has to be stainless (it sits next to the encoder magnet) |
| M5 nyloc nuts | [MonsterBolts M5 nyloc, stainless](https://www.amazon.com/dp/B07MTM2HSS) | 10 | est. $6.00 | One used |
| M5 shims, 5 x 8 x 0.5 mm | [uxcell M5 thin washers](https://www.amazon.com/dp/B0CFVDXC88) | 100 | est. $7.00 | Pick the 5 x 8 x 0.5 mm option |
| M5 shims, 5 x 8 x 1 mm | [Stainless shim washers 5 x 8 x 1](https://www.amazon.com/dp/B0G5LFGM6J) | 50 | est. $7.00 | Four shims are used in all, 0.5 to 1.5 mm thick |

### Wiring

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| XT60 Y-lead, one battery into two loads | [Nuofany XT60 splitter, 12 AWG, 0.3 m](https://www.amazon.com/dp/B0FRF8RHR2) | 1 | est. $9.00 | The single end must plug into the battery and the two ends must look like the battery's own plug. Sellers label these both ways round, so go by the photo |
| XT60 plugs, plain solder-cup type, in pairs | Amass XT60 male + female pairs (search for a 5-pair pack) | 5 pairs | est. $8.00 | One of the pin-side halves is J1 on the power board; another goes on the VESC's battery leads if they arrive bare |
| JST XH leads, pre-crimped, with housings | [XH 2.54 mm kit with 22 AWG leads](https://www.amazon.com/dp/B0CM315RFP) | 2 to 6 pin housings, 90 leads | est. $11.00 | Plugs for the encoder, limit switch, roll motor and CAN connectors on the boards |
| JST PH 2.0 mm leads, pre-crimped, with housings | [Kidisoii JST PH kit](https://www.amazon.com/dp/B0CKZCKT6M) | 2 to 10 pin housings, 100 leads | est. $11.00 | For the VESC's 4-pin CAN and 6-pin sensor sockets. Measure the VESC's sockets before ordering; see the notes |
| Ribbon cable, 2 x 5 IDC, 2.54 mm, 10 cm | [MECCANIXITY 10-pin IDC cable](https://www.amazon.com/dp/B0DTK88WHT) | 5 | est. $7.00 | One used, between the boards |
| Battery straps, hook-and-loop, 16 mm wide | [Secure Cable Ties cinch straps, 8 x 5/8 in](https://www.amazon.com/dp/B07MTNGVYP) | 5 | est. $7.00 | Two used |

- **Steel bar.** The Amazon bar is hot-rolled A36, which has mill scale and can be up to 0.8 mm over or under size. The mass comes out the same. For a cleaner fit, Speedy Metals sells cold-finished 1018 in this size at $14.04 for 12 in, plus shipping.
- **M3 nuts.** 54 of the 58 sit in printed pockets sized for standard nuts, 5.5 mm across flats and 2.4 mm thick. The kit's nuts should be that size; if they are not, [this DIN 934 pack](https://www.amazon.com/dp/B00DGB3EYY) states those dimensions.
- **VESC plugs.** VESC 4.12 hardware uses JST PH 2.0 mm sockets, and Flipsky's manuals for its other 4.x boards show a 4-pin CAN port and a 6-pin sensor port. Nothing confirms the series for the Mini FSESC4.20 itself, so measure the pin pitch on the board before opening the PH kit.
- **CAN lead.** Made from one PH lead and one XH lead. The VESC's pins run ground, CANL, CANH, 5 V; the carrier's J1 runs CANH, CANL, ground, unused. Join CANH to CANH, CANL to CANL and ground to ground, and leave the 5 V wire off.
- **Roll motor leads.** The Pololu motor ends in a 6-pin 0.1 in socket. Re-terminate it with XH leads: red and black (motor) to a 2-pin plug for J3 on the power board; blue (encoder supply), green (ground), yellow (A) and white (B) to a 4-pin plug for J3 on the carrier, in that pin order (5 V, ground, A, B).

## DigiKey

Subtotal $70.10 before tax, plus $4.99 shipping (USPS Ground Advantage, the cheapest of DigiKey's published rates; FedEx or UPS Ground is $8.49). The same list is in [`BOM-digikey.csv`](BOM-digikey.csv), which can be uploaded to a DigiKey cart or list. All prices in this table were read on DigiKey's pages, and everything in it was in stock.

| Where used | Part | Manufacturer part | DigiKey part | Need | Buy | Each | Line |
|---|---|---|---|---|---|---|---|
| Carrier C2 | Capacitor 10 nF 50 V X7R 0603 | KGM15AR71H103KT | [478-KGM15AR71H103KTCT-ND](https://www.digikey.com/en/products/result?keywords=478-KGM15AR71H103KTCT-ND) | 1 | 10 | $0.036 | $0.36 |
| Carrier C4 C6 | Capacitor 2.2 uF 25 V X5R 0805 | CL21A225KAFNNNE | [1276-1763-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1763-1-ND) | 2 | 10 | $0.08 | $0.80 |
| Carrier C7 | Capacitor 470 pF 50 V X7R 0603 | CL10B471KB8NNNC | [1276-1094-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1094-1-ND) | 1 | 10 | $0.032 | $0.32 |
| Carrier C18 C19 | Capacitor 12 pF 50 V C0G 0603 | CL10C120JB8NNNC | [1276-1254-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1254-1-ND) | 2 | 10 | $0.029 | $0.29 |
| Power C9 | Capacitor 22 nF 50 V X7R 0603 | CL10B223KB8NNNC | [1276-1104-1-ND](https://www.digikey.com/en/products/result?keywords=1276-1104-1-ND) | 1 | 10 | $0.037 | $0.37 |
| Power C4 | Capacitor 22 uF 16 V X5R 0805 | CL21A226MOCLRNC | [1276-6780-1-ND](https://www.digikey.com/en/products/result?keywords=1276-6780-1-ND) | 1 | 2 | $0.39 | $0.78 |
| Power C1 | Capacitor 470 uF 25 V electrolytic, 10 x 10 mm | UWT1E471MNL1GS | [493-2194-1-ND](https://www.digikey.com/en/products/result?keywords=493-2194-1-ND) | 1 | 1 | $0.76 | $0.76 |
| Carrier D1 | LED green 0603 (heartbeat) | 150060GS75000 | [732-4971-1-ND](https://www.digikey.com/en/products/result?keywords=732-4971-1-ND) | 1 | 2 | $0.15 | $0.30 |
| Carrier D2; power D2 | LED red 0603 (fault, battery low) | 150060RS75000 | [732-4978-1-ND](https://www.digikey.com/en/products/result?keywords=732-4978-1-ND) | 2 | 3 | $0.15 | $0.45 |
| Carrier Y1 | Crystal 8 MHz, 3.2 x 2.5 mm, 8 pF load | ECS-80-8-33Q-JES-TR | [50-ECS-80-8-33Q-JES-TRCT-ND](https://www.digikey.com/en/products/result?keywords=50-ECS-80-8-33Q-JES-TRCT-ND) | 1 | 1 | $0.87 | $0.87 |
| Power U1 | 5 V buck module, 1 A | RPL-1.0-R | [945-RPL-1.0-RCT-ND](https://www.digikey.com/en/products/result?keywords=945-RPL-1.0-RCT-ND) | 1 | 1 | $3.32 | $3.32 |
| Power U2 | Dual comparator, SOIC-8 | LM393DR | [296-1015-1-ND](https://www.digikey.com/en/products/result?keywords=296-1015-1-ND) | 1 | 1 | $0.23 | $0.23 |
| Power D1 | Zener 10 V, SOD-123 | MMSZ5240B-TP | [353-MMSZ5240B-TPCT-ND](https://www.digikey.com/en/products/result?keywords=353-MMSZ5240B-TPCT-ND) | 1 | 2 | $0.14 | $0.28 |
| Carrier J1 J3 | JST XH header, 4-pin, vertical | B4B-XH-A | [455-B4B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B4B-XH-A-ND) | 2 | 2 | $0.17 | $0.34 |
| Carrier J6 | JST XH header, 2-pin, vertical | B2B-XH-A | [455-B2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-B2B-XH-A-ND) | 1 | 1 | $0.10 | $0.10 |
| Power J3 | JST XH header, 2-pin, right-angle | S2B-XH-A | [455-S2B-XH-A-ND](https://www.digikey.com/en/products/result?keywords=455-S2B-XH-A-ND) | 1 | 1 | $0.14 | $0.14 |
| Carrier J2; power J2 | IDC box header, 2 x 5, 2.54 mm | 302-S101 | [ED1543-ND](https://www.digikey.com/en/products/result?keywords=ED1543-ND) | 2 | 2 | $0.27 | $0.54 |
| Carrier J5 | Pin header, 2 x 8, 2.54 mm | PRPC008DAAN-RC | [35-PRPC008DAAN-RC-ND](https://www.digikey.com/en/products/result?keywords=35-PRPC008DAAN-RC-ND) | 1 | 1 | $0.28 | $0.28 |
| Carrier TP5 TP14 | Test point loop, Keystone 5015 | 5015 | [36-5015CT-ND](https://www.digikey.com/en/products/result?keywords=36-5015CT-ND) | 2 | 2 | $0.20 | $0.40 |
| Slider limit switch | Micro switch with hinge lever | D2F-01L | [SW154-ND](https://www.digikey.com/en/products/result?keywords=SW154-ND) | 1 | 1 | $1.44 | $1.44 |
| Wheel encoder magnet (spare) | Magnet 6 x 2.5 mm, diametric | 9049 | [469-1075-ND](https://www.digikey.com/en/products/result?keywords=469-1075-ND) | 1 | 1 | $0.78 | $0.78 |
| Roll motor | Pololu 4841: 4.4:1 25D HP 12 V gearmotor, 48 CPR encoder | 4841 | [2183-4841-ND](https://www.digikey.com/en/products/result?keywords=2183-4841-ND) | 1 | 1 | $56.95 | $56.95 |

- **Quantities.** Capacitors and resistors are bought in tens: at ten the price per part drops so far that ten cost about the same as three.
- **Substitutes.** DigiKey was out of the usual Samsung part for the 10 nF capacitor, so the table lists the equivalent that was in stock.
- **Roll motor.** DigiKey sells the Pololu motor as a marketplace item that ships from Pololu, and may add a separate shipping charge in the cart. It is the same price at pololu.com.
- **Test point loops.** TP5 and TP14 are in the carrier schematic but not on the board yet; leave the two loops off the order until they are.
- **Tariffs.** DigiKey marks some lines "tariff may apply" and shows the amount only in the cart, so the total can come out slightly higher.

## LCSC

On 2026-12-08 the microcontroller, the IMU and the motor driver were out of stock at DigiKey and at every other authorised seller checked (Mouser, Newark, TME, Avnet, Future, and ST's and TI's own stores). LCSC was the only seller with stock that is not a broker. LCSC's prices and stock here came from a price-comparison site, not from LCSC's own pages, so confirm each line in the cart: if a line turns out dearer than the DigiKey price beside it, buy it at DigiKey instead.

Subtotal $50.07 before tax. Shipping est. $15.00; import duty est. $12.52. The part codes are in [`BOM-lcsc.csv`](BOM-lcsc.csv).

### The three chips nobody else has

| Where used | Part | Manufacturer part | LCSC part | Price | Notes |
|---|---|---|---|---|---|
| Carrier U4 | Microcontroller, LQFP-64 | STM32G474RET6 | [C521608](https://www.lcsc.com/search?q=C521608) | about $12.65 | Only 7 shown in stock |
| Carrier U2 | IMU, LGA-14 | ICM-42688-P | [C1850418](https://www.lcsc.com/search?q=C1850418) | about $25.04 | About five times its usual price ($4.86 at DigiKey) |
| Power U4 | H-bridge driver, HTSSOP-16 | DRV8874PWPR | [C1855818](https://www.lcsc.com/search?q=C1855818) | about $3.51 |  |

### Board parts that are cheaper here

LCSC sells in minimum packs, so "Buy" is often 100. "At DigiKey" is what the same line would cost there.

| Where used | Part | LCSC's part | LCSC part | Need | Buy | Each | Line | At DigiKey |
|---|---|---|---|---|---|---|---|---|
| Carrier C1 C3 C9-C14 C17 C20 C23; power C2 C7 C8 | Capacitor 100 nF 50 V X7R 0603 | Fenghua 0603B104K500NT | [C30926](https://www.lcsc.com/search?q=C30926) | 14 | 100 | $0.0037 | $0.37 | $1.60 |
| Carrier C5 | Capacitor 1 uF 25 V X5R 0603 | Samsung CL10A105KA8NNNC | [C5673](https://www.lcsc.com/search?q=C5673) | 1 | 10 | $0.018 | $0.18 | $0.58 |
| Carrier C8 | Capacitor 4.7 uF 25 V X5R 0805 | Samsung CL21A475KAQNNNE | [C1779](https://www.lcsc.com/search?q=C1779) | 1 | 20 | $0.0206 | $0.41 | $0.72 |
| Carrier C15 C16 | Capacitor 1 uF 50 V X7R 0805 | Fenghua 0805B105K500NT | [C215803](https://www.lcsc.com/search?q=C215803) | 2 | 20 | $0.0392 | $0.78 | $0.93 |
| Carrier C21 C22 | Capacitor 100 pF 50 V C0G 0603 | Fenghua 0603CG101J500NT | [C1635](https://www.lcsc.com/search?q=C1635) | 2 | 20 | $0.0046 | $0.09 | $0.33 |
| Power C3 | Capacitor 22 uF 25 V X7R 1812 | TDK C4532X7R1E226MT000N | [C76690](https://www.lcsc.com/search?q=C76690) | 1 | 1 | $0.68 | $0.68 | $1.09 |
| Carrier R1 | Resistor 120 ohm 1 % 0603 | UniOhm 0603WAF1200T5E | [C22787](https://www.lcsc.com/search?q=C22787) | 1 | 100 | $0.0018 | $0.18 | $0.21 |
| Carrier R2 | Resistor 47 ohm 1 % 0603 | Yageo RC0603FR-0747RL | [C114623](https://www.lcsc.com/search?q=C114623) | 1 | 100 | $0.0024 | $0.24 | $0.28 |
| Carrier R3 R4 | Resistor 1 k 1 % 0603 | UniOhm 0603WAF1001T5E | [C21190](https://www.lcsc.com/search?q=C21190) | 2 | 100 | $0.0015 | $0.15 | $0.28 |
| Carrier R5 R6 R7; power R1 R3 R8 R11 R15 | Resistor 10 k 1 % 0603 | UniOhm 0603WAF1002T5E | [C25804](https://www.lcsc.com/search?q=C25804) | 8 | 100 | $0.0017 | $0.17 | $0.28 |
| Power R10 | Resistor 470 ohm 1 % 0603 | UniOhm 0603WAF4700T5E | [C23179](https://www.lcsc.com/search?q=C23179) | 1 | 100 | $0.0021 | $0.21 | $0.28 |
| Power R14 | Resistor 2.7 k 1 % 0603 | UniOhm 0603WAF2701T5E | [C13167](https://www.lcsc.com/search?q=C13167) | 1 | 100 | $0.0017 | $0.17 | $0.28 |
| Power R4 | Resistor 5.9 k 1 % 0603 | UniOhm 0603WAF5901T5E | [C23071](https://www.lcsc.com/search?q=C23071) | 1 | 100 | $0.0018 | $0.18 | $0.30 |
| Power R12 R16 | Resistor 15 k 1 % 0603 | UniOhm 0603WAF1502T5E | [C22809](https://www.lcsc.com/search?q=C22809) | 2 | 100 | $0.0033 | $0.33 | $0.21 |
| Power R7 | Resistor 47 k 1 % 0603 | UniOhm 0603WAF4702T5E | [C25819](https://www.lcsc.com/search?q=C25819) | 1 | 100 | $0.0034 | $0.34 | $0.21 |
| Power R5 R13 | Resistor 100 k 1 % 0603 | UniOhm 0603WAF1003T5E | [C25803](https://www.lcsc.com/search?q=C25803) | 2 | 100 | $0.002 | $0.20 | $0.22 |
| Power R2 R9 | Resistor 220 k 1 % 0603 | UniOhm 0603WAF2203T5E | [C22961](https://www.lcsc.com/search?q=C22961) | 2 | 100 | $0.0015 | $0.15 | $0.28 |
| Power R6 | Resistor 1.62 M 1 % 0603 | UniOhm 0603WAF1624T5E | [C407540](https://www.lcsc.com/search?q=C407540) | 1 | 100 | $0.0009 | $0.09 | $0.28 |
| Carrier FB1 FB2 | Ferrite bead 600 ohm 0603 | Murata BLM18AG601SN1D | [C19330](https://www.lcsc.com/search?q=C19330) | 2 | 50 | $0.0087 | $0.43 | $0.65 |
| Carrier U1 | CAN transceiver, SOIC-8 | TI SN65HVD230DR | [C12084](https://www.lcsc.com/search?q=C12084) | 1 | 1 | $0.58 | $0.58 | $3.00 |
| Carrier U3 | 3.3 V regulator, SOT-23-5 | Microchip MIC5219-3.3YM5-TR | [C29613](https://www.lcsc.com/search?q=C29613) | 1 | 1 | $0.80 | $0.80 | $1.19 |
| Power Q1 | P-channel MOSFET, SOT-23 | Alpha & Omega AO3401A | [C15127](https://www.lcsc.com/search?q=C15127) | 1 | 5 | $0.08 | $0.40 | $1.04 |
| Power F1 | Resettable fuse, 3 A hold, 24 V, 1812 | Littelfuse 1812L300/24SLER | [C1512049](https://www.lcsc.com/search?q=C1512049) | 1 | 1 | $1.40 | $1.40 | $2.63 |
| Carrier J4 | Pin header, 2 x 7, 1.27 mm, through-hole (STDC14) | XYECONN XY-PZ127V-12-14P | [C53200660](https://www.lcsc.com/search?q=C53200660) | 1 | 5 | $0.065 | $0.33 | $1.94 |

- **Shipping and duty.** LCSC ships from China and publishes no US rate table; buyers have reported about $7 to $22 for a small parcel. Duty is not collected at checkout. The carrier may bill it at delivery; the estimate above is 25 %, and parcels sent by the postal-type services have also arrived with nothing charged.
- **Shipping with the boards.** LCSC can send its parcel together with a JLCPCB order: the JLCPCB order is addressed to LCSC's Hong Kong warehouse and then selected at LCSC checkout. That replaces two shipping charges with one. How duty is handled on a combined US parcel is not documented.
- **Microcontroller.** Only 7 were shown in stock, and DigiKey quotes a 52-week lead time. A NUCLEO-G474RE board carries the same chip in the same package and was listed at about $20 to $24 (ST's store, Newark), so it can serve as a donor.
- **IMU.** DigiKey expects stock on 2027-08-03. LCSC also lists parts named ICM-42688-P from other makers (Tokmas, HXY) for under $3; those are not the TDK part.
- **Motor driver.** JLCPCB's parts database showed this chip at about $1.01, so the live price may be lower than listed. DigiKey expects stock on 2027-03-01. The DRV8876PWPR is in stock there at $1.95; it is the 3.5 A member of the same family, which still covers the 2.4 A limit used here, but its current-sense scaling is different, so R14 and the limit would have to be recalculated from its datasheet first.
- **Passives.** The capacitors and resistors here are from Fenghua, UniOhm, Samsung and Yageo, with the same value, tolerance, voltage and package as the DigiKey parts they replace.
- **Debug header (J4).** A plain 2 x 7, 1.27 mm through-hole header. C21 sits 0.35 mm from the footprint, which leaves no room for a shrouded one, so mark pin 1 on the board side when plugging in the probe.
- **Fuse.** The schematic calls for 3 A at 16 V. The 3 A parts in this size are rated either 6 V or 24 V, so this is the 24 V one.

## JLCPCB: the two boards

These figures are estimates; the real quote appears when the Gerbers are uploaded.

| Line | Price | Notes |
|---|---|---|
| Carrier board, 4-layer, 50 x 50 mm, 5 pcs | est. $2.00 | JLCPCB's $2 offer for 4-layer boards up to 50 x 50 mm; it applies to one design per order |
| Power board, 4-layer, 50.0 x 42.9 mm, 5 pcs | est. $7.00 | Standard price without the offer; not confirmed |
| US import duty on the boards, 35 % | est. $3.15 | JLCPCB collects it at checkout |
| Shipping, economy with duty prepaid | est. $13.00 | Buyers reported $12 to $13 in 2026; DHL Express is $16 to $45 |

- **Finish.** Leaded or lead-free HASL is the cheap option and is what the estimate assumes. ENIG is flatter under the IMU and the buck module and adds roughly $17 per design.
- **Stencils.** A frameless stencil is $3 per design, with 90 % duty on top. They ship with the boards.
- **Sales tax.** JLCPCB charges Wisconsin sales tax on the boards and the shipping.

## Tindie: the wheel encoder

| Item | Price | Shipping | Notes |
|---|---|---|---|
| [Wheel encoder: SmallRobots AS5047P board, with cable and magnet](https://www.tindie.com/products/smallrobots/as5047p-encoder-board-for-robots-motor-control/) | $17.00 | est. $8.00 | One left in stock when checked. The seller is in Vienna; shipping and any duty are shown at checkout. The board has a 6-pin JST SH socket for SPI and comes with a matching cable and one 6 x 2.5 mm magnet |

## Already bought

| Item | Paid | Notes |
|---|---|---|
| Wheel motor controller, Flipsky Mini FSESC4.20 50 A | $80.00 | Paid in full, tax and shipping included. Comes with a USB lead and a sensor lead, no CAN lead |

## Makerspace: filament

The parts are printed at the university makerspace, which charges for material by the gram. The weights are estimates from the part volumes, so the charge could land between about $22 and $31; the slicer gives the real figure, including supports. No sales tax is assumed.

| Material | Estimated weight | Likely range | Rate | Cost | Used for |
|---|---|---|---|---|---|
| PLA-CF, black | 550 g | 450 to 650 g | $0.03 per g | $16.50 | Frame: posts, rails, junctions, rail beam, shelf |
| PETG, red | 340 g | 280 to 400 g | $0.02 per g | $6.80 | Deck, brackets, plates, wheel hub |
| PETG, black | 10 g | about 10 g | $0.02 per g | $0.20 | Four small parts |
| TPU 95A, black | 85 g | 75 to 90 g | $0.04 per g | $3.40 | One tyre |
| **Total** | 985 g | | | **$26.90** | |

## Already on hand, not in the total

Listed for reference in case something needs replacing.

### Workshop supplies

| Item | Listing | You get | Price | Notes |
|---|---|---|---|---|
| Silicone hook-up wire, 24 AWG | [BNTECHGO silicone wire kit, 7 colours](https://www.amazon.com/dp/B09X46RMYR) | 7 x 10 ft | est. $11.00 |  |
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
| Debug probe for the carrier's STDC14 connector | [STLINK-V3MINIE at ST's own store](https://estore.st.com/en/stlink-v3minie-cpn.html) | $25.51 | DigiKey is out. Comes with the STDC14 cable; needs a USB-C cable |
