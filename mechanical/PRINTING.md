# Printing and assembly notes (v2)

The STL files are in `out/stl_v2/to_print/`. They are saved lying the way they print, so they can go straight into the slicer. The table says how each one sits on the bed. Each file name has the material, the color and how many to print, for example `PLA-CF_red_x4_post.stl`. Everything fits on the X1 Carbon and P2S beds (256 mm). The biggest parts are the shelf and deck at 234 mm. I print PLA-CF on the X1 Carbon and PETG on the P2S, since those are the printers I ran my test pieces on.

## Colors and materials

The model uses two colors, both stock filament colors:

| Color in the model | Material | Parts |
|---|---|---|
| Red | PLA-CF (Bambu) | Posts, long rails, short rails, junctions, rail beam, shelf |
| Black | PETG | Bumper caps, diagonal braces, end brackets, axle plates, hub, carriage plate, encoder bracket, magnet cap, deck, tension block, belt clamp, steel strap, wire clip |
| Black | TPU 95A | Tire |

I used PETG for anything that gets clamped, flexes or sits next to a motor. PLA-CF is stiff, but it cracks in pinch clamps and starts to soften around 55 °C. Markforged Onyx or Fuse Nylon 12 would be stronger for the two end brackets and the carriage plate, but they only come in black or gray.

## Parts and print orientation

| Part and file | Qty | Orientation on the bed | Supports |
|---|---|---|---|
| Post (150 mm), `PLA-CF_red_x4_post` | 4 | Lying on a side, cross holes upright | None |
| Long rail (197 mm), `PLA-CF_red_x4_long_rail` | 4 | Lying on a side, junction and axle-plate holes upright | None |
| Short rail (82 mm), `PLA-CF_red_x4_short_rail` | 4 | Lying on a side, junction holes upright | None |
| Junction with the brace seat, `PLA-CF_red_x4_junction_with_brace_seat` | 4 | Base down, post socket up | None (sockets bridge 15 mm; the nut slot in the seat bridges 2.7 mm) |
| Plain junction, `PLA-CF_red_x4_junction_plain` | 4 | Base down, post socket up | None |
| Bumper cap, `PETG_black_x4_bumper_cap_a` and `PETG_black_x4_bumper_cap_b` (mirror images) | 4 + 4 | Standing on its edge the way it sits on a bottom junction, sloped side of the ribs down. It stands on a 1.6 mm wide L, so use a brim | None (the ribs have 45° undersides) |
| Shelf, `PLA-CF_red_x1_shelf` | 1 | Flat, VESC guides, lead guards and strap loops up | From the build plate only: under the 1.2 mm relief for the wheel motor on the underside, which is open toward the wheel opening, and a thin strip in the encoder-board pocket. Without them the slicer warns about a floating cantilever. The strap loops bridge 17 mm and get none |
| Deck, `PETG_black_x1_deck` | 1 | Flat, board posts and ribs up | None |
| Diagonal brace (229 mm), `PETG_black_x2_diagonal_brace` | 2 | Flat on its outer face, so the half-laps at the ends are open upward. It lies diagonally in the file and takes 190 x 143 mm of bed | None |
| Wire clip, `PETG_black_x1_wire_clip` | 1 | Standing on an end face, so the hook shape lies flat on the bed | None |
| Axle plate, motor side, `PETG_black_x1_axle_plate_motor` | 1 | Flat on its large face, counterbores up | Under the plate, between the two end bosses. The bosses are 10 mm thick and the plate 6 mm, so the plate sits 2 mm off the bed |
| Axle plate, outboard, `PETG_black_x1_axle_plate_outboard` | 1 | Flat on its large face, outer face up | Under the plate, between the two end bosses (2 mm, as the motor-side plate) |
| Hub, `PETG_black_x1_hub_50` | 1 | Axis vertical, motor side down | Under the web only (inside the cup) |
| Tire, `TPU-95A_black_x1_tyre_50_R102` | 1 | Axis vertical | None |
| Magnet cap, `PETG_black_x1_magnet_cap` | 1 | Magnet pocket up | None |
| Encoder bracket, `PETG_black_x1_encoder_bracket` | 1 | Outer face down, legs up | None |
| Rail beam, `PLA-CF_red_x1_rail_beam` | 1 | Flat, countersinks up | None |
| End bracket, motor side, `PETG_black_x1_end_bracket_motor` | 1 | As installed | From the build plate (under the bar and motor pad) |
| End bracket, idler side, `PETG_black_x1_end_bracket_idler` | 1 | As installed | From the build plate (under the bar and tensioner floor) |
| Tension block, `PETG_black_x1_tension_block` | 1 | Flat | None |
| Carriage plate, `PETG_black_x1_carriage_plate` | 1 | On its long side lip (the side away from the belt), so the layers run along the rail | One small support under the belt tab |
| Belt clamp, `PETG_black_x1_belt_clamp` | 1 | Flat, nut pockets up | None |
| Steel strap, `PETG_black_x1_steel_strap` | 1 | Flat | None |

The tire in the assembly has a 102 mm crown radius. The center of mass is about 109 mm up, so with this tire the robot still tips over sideways on its own, just slowly (a time constant of about 0.5 s). I also exported 78, 85 and 92 mm tires to `out/stl_v2/other_tyre_crowns/` in case I want to try them. The 85 mm one is what I had before and it falls in about 0.3 s. They all fit the same hub. Anything above about 109 mm would make roll stable on its own.

The four top junctions are the same two parts as the bottom ones, flipped over. A top-front-right junction is a plain one, top-front-left has the brace seat, and so on diagonally. The top long rails are the bottom ones upside down.

Every junction has a hex pocket on its inner faces for each of its six M3 nuts.

The bumpers are separate black PETG caps, one on each red junction. Each cap is a 1.6 mm skin around the two outer faces of the junction with a rib on each face. The two post screws go through the cap and hold it on. The ribs stick out 6 mm, further than any screw head or the end-bracket clamps, so they take the hit when the robot falls over, and I can swap a broken cap without reprinting a junction. The two cap files are mirror images: `a` goes on the four corners that have a brace seat and `b` goes on the other four. On the bottom junctions the sloped side of the ribs faces down, and on the top junctions the cap is flipped.

Four of the junctions have a brace seat on the outer face and the other four are plain. The ones with a seat go at bottom front-right, bottom back-left, top front-left and top back-right. That way one brace crosses the front face and one crosses the back face, leaning opposite ways. The two braces are the same part, so there is only one file for them.

For slicer settings I use 4 walls and 25 to 40 % infill on the brackets, plates and hub. The tubes come out nearly solid with 3 walls.

## Hole sizes

| Hole in the model | Meaning |
|---|---|
| 3.4 mm | M3 clearance |
| 3.6 mm | The four strap-screw holes down through the carriage end walls. They are a little oversize and sit 0.3 mm further out than the strap's own holes, which keeps 0.95 mm of plastic between each hole and the steel |
| 4.0 mm | M3 heat-set insert in PETG, hole printed upright: both end brackets, the two encoder-bracket holes in the outboard plate and the four board holes in the encoder bracket |
| 4.1 mm | M3 heat-set insert in PETG, hole printed lying on its side: the rail-side ends of both axle plates and the tension block |
| 4.2 mm | M3 heat-set insert in PLA-CF: the rail beam. This and the two PETG sizes are the ones that fit best on my hole gauges |
| 1.73 mm | M2 self-tapping pilot (limit switches, the eight board posts on the deck, the two wire-clip bosses on the deck). Scaled from my test with a #8-18 self-tapping screw, which fit a 3.6 mm pilot best |
| 6.6 mm cone, 90° | Countersunk M3 (rail beam, carriage plate, slider-motor pad). Scaled from my test with a countersunk M4, which fit an 8.8 mm cone best |
| 5.3 mm | M5 clearance |
| 15.2 / 15.3 mm square | Sockets for the 15 mm tubes |

There are 29 heat-set inserts: 4 in the rail-side end of each axle plate, 2 in the outboard plate for the encoder bracket, 4 in the encoder bracket for the board (pressed in from its flat outer face), 10 in the rail beam, 2 in each end bracket under the beam and 1 in the tension block. The carriage plate has none. Its first version had four in the tops of the end walls for the steel strap, but those holes were only about 0.3 mm from the outer face and the walls around them didn't print.

## Assembly order

1. **Bottom frame.** Four junctions, two long rails and two short rails. Press an M3 nut into every hex pocket on the inside of the junctions first. If one is tight, pull it in with a screw. After that the frame screws only need a hex key. Both axle plates have to go between the long rails before the frame is closed up. The motor-side plate goes on the battery side (+x), and the bearing plate and encoder go on the VESC side.
2. **Wheel.** Tire onto the hub, hub onto the prop adapter against its washer, then the M5 standoff goes on as the hub nut with threadlocker. The motor bolts to the motor-side plate with four M3 x 6.
3. **Outboard side.** Two 0.5 mm shims go on the end of the standoff, then the bearing goes into the plate. The stainless M5 x 16 gets one 0.5 mm shim under its head and goes through the bearing into the standoff. The magnet cap and magnet sit on the screw head.
   - The encoder bracket goes on the plate with two M3 x 12. Their heads sit in counterbores and end up under the board.
   - Solder the VESC's sensor lead to the encoder board before mounting it: 5V, G, CLK, MISO and CS, plus a jumper from MOSI to 5V. The wires leave from the outer face and get trimmed flush on the sensor side.
   - The board goes on the bracket with four M3 x 6, sensor facing the magnet and the pad edge down. Its top edge fits into the pocket under the shelf.
4. **Shelf, then posts.** The two post screws on each junction go through its bumper cap first. Same for the top junctions in step 9.
5. **Slider motor.** Mount the motor on its bracket before the bracket goes on the posts. The two countersunk screws go in from below through the access holes. The pulley goes on with its hub up, 0.5 mm below the pad.
6. **Rail and brackets.** Rail onto the beam, carriage onto the rail, beam onto the two end brackets. Then clamp the brackets on the posts so the underside of each bracket is 1 mm above the junction tops.
   - The steel block sits on the carriage plate between the end walls, with the strap across the top. Slide an M3 nut, corner first, into the slot under each end of each end wall. The slots open on the end faces of the plate. Then put the four M3 x 25 down through the strap and the walls into the nuts.
7. **Idler and belt.** The M5 x 30 goes down through the tension block, the slotted floor, four 0.5 mm shims, the idler, two 0.5 mm shims and a nyloc nut.
   - Run the belt around both pulleys and clamp the ends at the carriage tab. Butt the two ends together in the middle of the 15 mm clamp so each end has the same length clamped.
   - Press the two M3 nuts into the pockets in the back of the clamp first. The two M3 x 12 go in from the front of the robot through the carriage tab, so nothing has to be held behind the belt.
   - Set the tension with the M3 screw in the outer face of the bracket, then tighten the M5 nut.
8. **Limit switches and stop pads.** Each end bracket has a seat for a switch next to the carriage, on the side away from the belt. The switch lies flat on the seat, held by two M2 x 10 from above, with the lever toward the carriage and the hinge end of the lever toward the middle of the robot. That makes the two switches mirror images, so one of them is upside down.
   - The side of the carriage plate slides along the lever, clicks the switch about 66 mm from center and keeps going past it.
   - Cut two 16 x 15 mm pieces of the 1/8 in neoprene foam and stick one on the face of each hard stop. The carriage hits the pad 69.8 mm from center.
   - Wire the two switches in series on COM and NC, with one lead going back to J6.
9. **Deck, top frame and braces.**
   - Screw the wire clip to the underside of the deck with two M2 x 8 from below before the deck goes on. Its channel lines up with the slider rail.
   - Fit the top frame and the deck. The deck screws go up into the top rails.
   - Braces: slide an M3 nut into the slot in each of the four brace seats, from the inboard end with the flats up and down. Lay each brace into its bottom and top seat from outside the frame with the half-laps facing in, and put one M3 x 12 in from outside at each end. Square the frame before tightening them, because after that the braces are what hold it square. If a brace hole doesn't line up with its nut, loosen the junction screws on that face, rack the frame until the screw starts, then tighten everything again.
   - Boards: the carrier board and the power board each sit on four posts on the deck with M2 x 8 screws. They are turned so the ribbon headers face each other, and the XT60 on the power board faces the battery side.
   - Wiring: there are four openings in the deck. The slot behind the carrier board is for the CAN, roll-encoder and limit-switch leads, which plug in along that edge. The opening at the battery end is for the battery lead and the slider-motor power pair, which both go to the power board. The two at the slider-motor end are spare. Under the deck the slider-motor power pair runs from the motor end to the battery end through the wire clip.
10. **VESC and battery.**
   - The VESC sits heat sink down on foam tape between the shelf guides, long side fore-aft, with the capacitors and battery leads toward the back and the motor leads toward the front. That puts the CAN, USB and sensor connectors on the outer edge where I can reach them from the side, and keeps the heavy leads pointed away from the tire.
   - Two cable ties go through the shelf slots, one over the capacitors and one over the motor-lead solder pads. Neither one crosses a component.
   - The three wheel-motor leads come up through the 9 x 36 mm slot in the shelf above the fixed end of the motor and run around the front of the wheel to the VESC. The battery feed runs around the back of the wheel. Keep the leads on the outer side of the low walls along the wheel opening so they stay out of the wheel.
   - The wheel-encoder cable comes up through the 7 x 16 mm slot next to the VESC's sensor connector.
   - The battery goes on the other side on adhesive hook-and-loop, with a strap through each pair of loops. Before tightening the straps, slide it sideways and fore-aft to trim the balance. Its center can sit 63 to 71 mm from the middle of the robot, and about 70 mm balances the model.
   - The battery feeds two things, so it needs an XT60 Y-lead: one branch to the VESC and the other (about 200 mm) up to the power board on the deck.

## Screw access

I checked in the CAD model that a hex key or wrench can get to every screw and nut. Nothing is blocked, but some need a specific tool or have to go in at the right time:

- The 58 nuts in printed pockets and slots (junctions, brace seats, belt clamp and the carriage end walls) don't need a wrench.
- These need an L-key instead of a straight driver: the four shelf screws under the end brackets (only 19 mm of room above the head, so use the short arm), three motor-plate screws and two encoder-board screws next to the short rails, and the four shelf and deck screws that sit under a diagonal brace.
- These have to go in before a later part covers them, which the assembly order above already takes care of: the four carriage-plate screws under the steel block, the two slider-motor screws under the pulley, the axle screw under the magnet cap, and the two encoder-bracket screws under the encoder board.

This needs to be checked again if the frame or the slider changes.

## Things to check on the real parts

- The carrier board is mounted turned 180° about the vertical axis compared to its KiCad view, so the IMU axis signs in the firmware have to match that.
- The MGN9 rail has to be 200 mm long with its end holes 10 mm from each end.
- The model has a 1.0 mm air gap between the encoder magnet and the sensor. If the VESC reports the field as too weak or too strong, shim the bracket legs.
- The tire crown is the last thing to settle. I'll pick it after weighing the finished robot.
- The carriage plate needs a reprint. The four insert holes for the steel strap, in the tops of the end walls, sit only about 0.3 mm from the outer face, and they blew out on the first print. Thickening the end walls outward would cost slider travel, so the strap needs another way of fastening. The new plate file does that with four M3 x 25 screws that go down through the end walls into nuts under them, so it has no inserts.
