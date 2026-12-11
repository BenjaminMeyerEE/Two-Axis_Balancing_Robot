# Printing and assembly notes (v2)

The STL files to print are in `out/stl_v2/to_print/`; that folder holds exactly the pieces of this model and nothing else. Each one already lies the way it prints, resting on the bed, so it can go straight into the slicer. The table says how each one lies. Every file name starts with the material and colour, then the number to print, for example `PLA-CF_red_x4_post.stl`. The folder therefore sorts by filament and then by count, and the names alone say what to load and how many copies to make. Every part fits the X1 Carbon and P2S beds (both 256 mm); the longest are the shelf and deck at 234 mm. Print each material's real parts on the printer that made that material's test pieces (PLA-CF: the X1 Carbon; PETG: the P2S).

## Colours and materials

The model uses two colours, both stock filament colours:

| Colour in the model | Material | Parts |
|---|---|---|
| Red | PLA-CF (Bambu) | Posts, long rails, short rails, junctions, rail beam, shelf |
| Black | PETG | Bumper caps, diagonal braces, end brackets, axle plates, hub, carriage plate, encoder bracket, magnet cap, deck, tension block, belt clamp, steel strap, wire clip |
| Black | TPU 95A | Tyre |

PETG is used where a part is clamped, flexes or sits near a motor; PLA-CF is brittle in pinch clamps and softens near 55 °C. Markforged Onyx or Fuse Nylon 12 are stronger choices for the two end brackets and the carriage plate, but they only come in black/grey.

## Parts, quantity and orientation

| Part and file | Qty | Orientation on the bed | Supports |
|---|---|---|---|
| Post (150 mm), `PLA-CF_red_x4_post` | 4 | Lying on a side, cross holes upright | None |
| Long rail (197 mm), `PLA-CF_red_x4_long_rail` | 4 | Lying on a side, junction and axle-plate holes upright | None |
| Short rail (82 mm), `PLA-CF_red_x4_short_rail` | 4 | Lying on a side, junction holes upright | None |
| Junction with the brace seat, `PLA-CF_red_x4_junction_with_brace_seat` | 4 | Base down, post socket up | None (sockets bridge 15 mm; the nut slot in the seat bridges 2.7 mm) |
| Plain junction, `PLA-CF_red_x4_junction_plain` | 4 | Base down, post socket up | None |
| Bumper cap, `PETG_black_x4_bumper_cap_a` and `PETG_black_x4_bumper_cap_b` (mirror images) | 4 + 4 | Standing on its edge the way it sits on a bottom junction, sloped side of the ribs down. It stands on a 1.6 mm wide L, so use a brim | None (the ribs have 45° undersides) |
| Shelf, `PLA-CF_red_x1_shelf` | 1 | Flat, VESC guides, lead guards and strap loops up | None (the strap loops bridge 17 mm) |
| Deck, `PETG_black_x1_deck` | 1 | Flat, board posts and ribs up | None |
| Diagonal brace (229 mm), `PETG_black_x2_diagonal_brace` | 2 | Flat on its outer face, so the half-laps at the ends are open upward. It lies diagonally in the file and takes 190 x 143 mm of bed | None |
| Wire clip, `PETG_black_x1_wire_clip` | 1 | Standing on an end face, so the hook shape lies flat on the bed | None |
| Axle plate, motor side, `PETG_black_x1_axle_plate_motor` | 1 | Flat on its large face, counterbores up | Under the plate, between the two end bosses. The bosses are 10 mm thick and the plate 6 mm, so the plate sits 2 mm off the bed |
| Axle plate, outboard, `PETG_black_x1_axle_plate_outboard` | 1 | Flat on its large face, outer face up | Under the plate, between the two end bosses (2 mm, as the motor-side plate) |
| Hub, `PETG_black_x1_hub_50` | 1 | Axis vertical, motor side down | Under the web only (inside the cup) |
| Tyre, `TPU-95A_black_x1_tyre_50_R102` | 1 | Axis vertical | None |
| Magnet cap, `PETG_black_x1_magnet_cap` | 1 | Magnet pocket up | None |
| Encoder bracket, `PETG_black_x1_encoder_bracket` | 1 | Outer face down, legs up | None |
| Rail beam, `PLA-CF_red_x1_rail_beam` | 1 | Flat, countersinks up | None |
| End bracket, motor side, `PETG_black_x1_end_bracket_motor` | 1 | As installed | From the build plate (under the bar and motor pad) |
| End bracket, idler side, `PETG_black_x1_end_bracket_idler` | 1 | As installed | From the build plate (under the bar and tensioner floor) |
| Tension block, `PETG_black_x1_tension_block` | 1 | Flat | None |
| Carriage plate, `PETG_black_x1_carriage_plate` | 1 | On its long side lip (the side away from the belt), so the layers run along the rail | One small support under the belt tab |
| Belt clamp, `PETG_black_x1_belt_clamp` | 1 | Flat, nut pockets up | None |
| Steel strap, `PETG_black_x1_steel_strap` | 1 | Flat | None |

The tyre in the assembly has a 102 mm crown radius. That is just under the height of the centre of mass (about 109 mm), so the robot still falls over sideways on its own, but slowly: a time constant of about 0.5 s. The earlier 85 mm tyre (about 0.3 s) is exported as well, along with 78 mm and 92 mm ones, in `out/stl_v2/other_tyre_crowns/`, outside the `to_print` folder. Those three are alternatives to try, so their names carry no count; they all fit the same hub. A crown radius above about 109 mm would make roll stable on its own.

The four top junctions are the same two shapes as the bottom ones, turned over: a top-front-right junction is a plain one, top-front-left has the brace seat, and so on diagonally. The top long rails are the bottom ones turned upside down.

Every junction has a hex pocket on its inner faces for each of its six M3 nuts.

The bumpers are separate black PETG caps, one on each red junction. A cap is a 1.6 mm skin round the two outer faces of the junction's upright with a rib on each face, and it is held by the two post screws, which pass through it. The ribs stand 6 mm off the junction, further than any screw head, the end-bracket clamps or the limit-switch terminals, so they are what the robot lands on when it falls over, and a broken one can be swapped without reprinting a junction. The two cap files are mirror images. `a` goes on the same four corners as the junctions with the brace seat (bottom front-right, bottom back-left, top front-left, top back-right) and `b` on the other four. On a bottom junction the sloped side of the ribs faces down; on a top junction the cap is the other way up.

Four junctions carry a brace seat on their outer face; the other four are plain. The ones with a seat go bottom front-right, bottom back-left, top front-left and top back-right, so one brace crosses the front face and one crosses the back face, leaning opposite ways. The two braces are identical, so there is one file for both.

Use 4 walls and 25–40 % infill for brackets, plates and the hub; tubes come out nearly solid with 3 walls.

## Holes

| Hole in the model | Meaning |
|---|---|
| 3.4 mm | M3 clearance |
| 4.0 mm | M3 heat-set insert in PETG, hole printed upright: both end brackets and the two encoder-bracket holes in the outboard plate |
| 4.1 mm | M3 heat-set insert in PETG, hole printed lying on its side: the rail-side ends of both axle plates, the carriage end walls and the tension block |
| 4.2 mm | M3 heat-set insert in PLA-CF: the rail beam. This and the two PETG sizes are the ones that fitted best on my hole gauges |
| 1.73 mm | M2 self-tapping pilot (limit switch, encoder board, the eight board posts on the deck, the two wire-clip bosses on the deck). Scaled from my test with a #8-18 self-tapping screw, which fitted a 3.6 mm pilot best |
| 6.6 mm cone, 90° | Countersunk M3 (rail beam, carriage plate, slider-motor pad). Scaled from my test with a countersunk M4, which fitted an 8.8 mm cone best |
| 5.3 mm | M5 clearance |
| 15.2 / 15.3 mm square | Sockets for the 15 mm tubes |

Heat-set inserts (29) go in: both axle plates (rail-side ends, 4 each), the outboard plate (2, for the encoder bracket), the rail beam (10), both end brackets (2 each, under the beam), the carriage end walls (4) and the tension block (1).

## Assembly order

1. Bottom frame: four junctions, two long rails, two short rails. Press an M3 nut into each hex pocket on the inner faces of the junctions first (pull it in with a screw if it is tight); the frame screws then need only the hex key. Fit both axle plates between the long rails before closing the frame. The wheel motor plate is on the battery side (+x); the bearing plate and encoder are on the VESC side.
2. Wheel: tyre on hub, hub on the prop adapter against its washer, then the M5 standoff as the hub nut (threadlocker). Motor to the motor-side plate with four M3 x 6.
3. Outboard side: shim, bearing into the plate, stainless M5 x 16 through the bearing into the standoff with its shim, magnet cap and magnet on the screw head, encoder bracket and board.
4. Shelf, then posts. On every junction the two post screws go through its bumper cap first; the same goes for the top junctions in step 8.
5. Slider motor onto its bracket before the bracket goes on the posts (the two countersunk screws go in from below, through the access holes). Fit the pulley with its hub upward, 0.5 mm under the pad.
6. Rail onto the beam, carriage on the rail, beam onto the two end brackets, brackets onto the posts at the height where the bracket underside sits 1 mm above the junction tops.
7. Idler: M5 x 30 down through the tension block, the slotted floor, a 1.5 mm shim, the idler, a 1 mm shim and a nyloc nut. Belt round both pulleys, ends clamped at the carriage tab: butt the two ends at the middle of the 15 mm clamp so each has the same length in it. Press the two M3 nuts into the pockets in the back of the clamp first; the two M3 x 12 go in from the front of the robot, through the carriage tab, so nothing has to be held behind the belt. The limit switch lies flat on top of the idler-side hard stop, lever towards the carriage, with two M2 x 10 from above. Tension with the M3 screw in the bracket's outer face, then tighten the M5 nut.
8. Screw the wire clip to the underside of the deck with two M2 x 8 from below, its channel in line with the slider rail, before the deck goes on. Top frame and deck (screwed up into the top rails). Then the two diagonal braces: slide an M3 nut into the slot in each of the four brace seats (from the inboard end of the seat, flats up and down), lay each brace into its bottom and top seat from outside the frame with its half-laps facing in, and fit one M3 x 12 from outside at each end. Square the frame before tightening them; the braces then hold it square. If a brace hole is slightly off its nut, loosen the junction screws on that face, rack the frame until the screw starts, and tighten everything again. On top of the deck: the bare-MCU carrier board on its four posts (M2 x 8), and the power board on its four posts (M2 x 8). Both boards are turned so their ribbon headers face each other; the power board's XT60 faces the battery side. Leads come up through the four openings in the deck: the slot behind the carrier board is for the CAN, roll-encoder and limit-switch leads, which plug in along that edge; the one at the battery end is for the battery lead and the slider-motor power pair, which both go to the power board; the two at the slider-motor end are spare. Under the deck, the slider-motor power pair crosses from the motor end to the battery end through the wire clip.
9. VESC: heat sink down on foam tape between the shelf guides, long side fore-aft, capacitors and battery leads to the back, motor leads to the front. This puts the CAN, USB and sensor connectors on the outer edge, where they can be reached from the side of the robot, and keeps both sets of heavy leads pointing away from the tyre. Two cable ties through the shelf slots: one over the capacitors, one over the motor-lead solder pads (neither crosses the components). Bring the three wheel-motor leads up through the 9 x 36 mm slot in the shelf above the motor's fixed end and run them round the front of the wheel to the VESC; run the battery feed round the back of the wheel. The low walls along the front and back of the wheel opening keep these leads out of it: lay them on the outer side of the walls. The wheel-encoder cable comes up through the 7 x 16 mm slot beside the VESC's sensor connector. Battery on the other side on adhesive hook-and-loop, with a strap through each pair of loops. Slide the battery sideways (its centre 63–71 mm from the robot's centre; about 70 mm balances the model) and fore-aft to trim the balance before tightening the straps. The battery feeds two things, so it needs an XT60 Y-lead: one branch to the VESC, the other (about 200 mm) up to the power board on the deck.

## Screw access

Every screw and nut in the model was checked for tool access (a hex key pushed along each screw, a socket or spanner onto each nut). Result for this model: 204 fasteners, none blocked.

- 129 are clear for a straight driver or the long arm of an L-key.
- 54 nuts are captive in printed pockets (48 in the junctions, 4 in the brace seats, 2 in the belt clamp) and need no tool.
- 14 screws need an L-key rather than a long straight driver: the four shelf screws under the end brackets (19 mm above the head, short arm of the key), the motor-plate and encoder-bracket screws next to the short rails (50 mm), and the four shelf and deck screws that sit under a diagonal brace (52 mm above the head).
- 7 can only be reached before a later part goes on, which is how the assembly order above already has them: the four carriage-plate screws under the steel block, the two slider-motor screws under the pulley, and the axle screw under the magnet cap.

Run it again after changing the frame or the slider.

## Things to check on the real parts

- The IMU is on the carrier board, which is turned 180° about the vertical axis relative to its KiCad view. Set the axis signs in firmware to match.
- The MGN9 rail must be 200 mm with its end holes 10 mm from each end.
- The encoder air gap is modelled at 1.0 mm between the magnet and the sensor package. Shim the bracket legs if the VESC reports a weak or strong field.
- The crown of the tyre is still the last thing to set, after weighing the finished robot.
