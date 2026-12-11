# Printing and assembly notes (v2)

The STL files are in `out/stl_v2/`. They are saved lying the way they print, so they can go straight into the slicer. The table says how each one sits on the bed. The PLA-CF files and the bumper caps end with how many to print, like `post_x4`. Everything fits on the X1 Carbon and P2S beds (256 mm). The biggest parts are the shelf and deck at 234 mm. I print each material on the same printer I used for its test pieces, which for PLA-CF is the P2S.

## Colors and materials

The model uses two colors, both stock filament colors:

| Color in the model | Material | Parts |
|---|---|---|
| Black | PLA-CF (Bambu) | Posts, long rails, short rails, junctions, rail beam |
| Black | PLA-CF or PETG | Shelf |
| Red | PETG | Bumper caps, diagonal braces, end brackets, axle plates, hub, carriage plate, encoder bracket, magnet cap |
| Black | PETG | Deck, tension block, belt clamp, steel strap, wire clip |
| Black | TPU 95A | Tire |

I used PETG for anything that gets clamped, flexes or sits next to a motor. PLA-CF is stiff, but it cracks in pinch clamps and starts to soften around 55 °C. Markforged Onyx or Fuse Nylon 12 would be stronger for the two end brackets and the carriage plate, but they only come in black or gray.

## Parts and print orientation

| Part | Qty | Orientation on the bed | Supports |
|---|---|---|---|
| Post (150 mm), `post_x4` | 4 | Lying on a side, cross holes upright | None |
| Long rail (197 mm), `long_rail_x4` | 4 | Lying on a side, junction and axle-plate holes upright | None |
| Short rail (82 mm), `short_rail_x4` | 4 | Lying on a side, junction holes upright | None |
| Junction with the brace seat, `junction_with_brace_seat_x4` | 4 | Base down, post socket up | None (sockets bridge 15 mm; the nut slot in the seat bridges 2.7 mm) |
| Plain junction, `junction_plain_x4` | 4 | Base down, post socket up | None |
| Bumper cap, `bumper_cap_a_x4` and `bumper_cap_b_x4` (mirror images) | 4 + 4 | Standing on its edge the way it sits on a bottom junction, sloped side of the ribs down. It stands on a 1.6 mm wide L, so use a brim | None (the ribs have 45° undersides) |
| Shelf, `shelf_x1` | 1 | Flat, VESC guides, lead guards and strap loops up | None (the strap loops bridge 17 mm) |
| Deck | 1 | Flat, board posts and ribs up | None |
| Diagonal brace (229 mm) | 2 | Flat on its outer face, so the half-laps at the ends are open upward. It lies diagonally in the file and takes 190 x 143 mm of bed | None |
| Wire clip | 1 | Standing on an end face, so the hook shape lies flat on the bed | None |
| Axle plate, motor side | 1 | Flat on its large face, counterbores up | Under the plate, between the two end bosses. The bosses are 10 mm thick and the plate 6 mm, so the plate sits 2 mm off the bed |
| Axle plate, outboard | 1 | Flat on its large face, outer face up | Under the plate, between the two end bosses (2 mm, as the motor-side plate) |
| Hub | 1 | Axis vertical, motor side down | Under the web only (inside the cup) |
| Tire (TPU), `tyre_50_R102` | 1 | Axis vertical | None |
| Magnet cap | 1 | Magnet pocket up | None |
| Encoder bracket | 1 | Outer face down, legs up | None |
| Rail beam, `rail_beam_x1` | 1 | Flat, countersinks up | None |
| End bracket, motor side | 1 | As installed | From the build plate (under the bar and motor pad) |
| End bracket, idler side | 1 | As installed | From the build plate (under the bar and tensioner floor) |
| Tension block | 1 | Flat | None |
| Carriage plate | 1 | On its long side lip (the side away from the belt), so the layers run along the rail | One small support under the belt tab |
| Belt clamp | 1 | Flat, nut pockets up | None |
| Steel strap | 1 | Flat | None |

The tire in the assembly has a 102 mm crown radius. The center of mass is about 109 mm up, so with this tire the robot still tips over sideways on its own, just slowly (a time constant of about 0.5 s). I also exported the earlier 85 mm tire (`tyre_50_R85`, about 0.3 s) and 78 mm and 92 mm ones. They all fit the same hub. Anything above about 109 mm would make roll stable on its own.

The four top junctions are the same two parts as the bottom ones, flipped over. A top-front-right junction is a plain one, top-front-left has the brace seat, and so on diagonally. The top long rails are the bottom ones upside down.

Every junction has a hex pocket on its inner faces for each of its six M3 nuts.

The bumpers are separate red caps, one on each junction. Each cap is a 1.6 mm skin around the two outer faces of the junction with a rib on each face. The two post screws go through the cap and hold it on. The ribs stick out 6 mm, further than any screw head, the end-bracket clamps or the limit-switch terminals, so they take the hit when the robot falls over, and I can swap a broken cap without reprinting a junction. The two cap files are mirror images: `a` goes on the four corners that have a brace seat and `b` goes on the other four. On the bottom junctions the sloped side of the ribs faces down, and on the top junctions the cap is flipped.

Four of the junctions have a brace seat on the outer face and the other four are plain. The ones with a seat go at bottom front-right, bottom back-left, top front-left and top back-right. That way one brace crosses the front face and one crosses the back face, leaning opposite ways. The two braces are the same part.

For slicer settings I use 4 walls and 25 to 40 % infill on the brackets, plates and hub. The tubes come out nearly solid with 3 walls.

## Hole sizes

| Hole in the model | Meaning |
|---|---|
| 3.4 mm | M3 clearance |
| 4.0 mm | M3 heat-set insert in PETG, hole printed upright: both end brackets and the two encoder-bracket holes in the outboard plate |
| 4.1 mm | M3 heat-set insert in PETG, hole printed lying on its side: the rail-side ends of both axle plates, the carriage end walls and the tension block |
| 4.2 mm | M3 heat-set insert in PLA-CF: the rail beam. The PETG sizes are the ones that fit best on my hole gauge; the PLA-CF size is still the starting value, so check it on the PLA-CF gauge before printing the beam |
| 1.7 mm | M2 self-tapping pilot (limit switch, encoder board, the eight board posts on the deck, the two wire-clip bosses on the deck) |
| 5.3 mm | M5 clearance |
| 15.2 / 15.3 mm square | Sockets for the 15 mm tubes |

There are 29 heat-set inserts: 4 in the rail-side end of each axle plate, 2 in the outboard plate for the encoder bracket, 10 in the rail beam, 2 in each end bracket under the beam, 4 in the carriage end walls and 1 in the tension block.

## Assembly order

1. **Bottom frame.** Four junctions, two long rails and two short rails. Press an M3 nut into every hex pocket on the inside of the junctions first. If one is tight, pull it in with a screw. After that the frame screws only need a hex key. Both axle plates have to go between the long rails before the frame is closed up. The motor-side plate goes on the battery side (+x), and the bearing plate and encoder go on the VESC side.
2. **Wheel.** Tire onto the hub, hub onto the prop adapter against its washer, then the M5 standoff goes on as the hub nut with threadlocker. The motor bolts to the motor-side plate with four M3 x 6.
3. **Outboard side.** Shim, then the bearing into the plate. The stainless M5 x 16 with its shim goes through the bearing into the standoff. The magnet cap and magnet go on the screw head, then the encoder bracket and board.
4. **Shelf, then posts.** The two post screws on each junction go through its bumper cap first. Same for the top junctions in step 8.
5. **Slider motor.** Mount the motor on its bracket before the bracket goes on the posts. The two countersunk screws go in from below through the access holes. The pulley goes on with its hub up, 0.5 mm below the pad.
6. **Rail and brackets.** Rail onto the beam, carriage onto the rail, beam onto the two end brackets. Then clamp the brackets on the posts so the underside of each bracket is 1 mm above the junction tops.
7. **Idler and belt.** The M5 x 30 goes down through the tension block, the slotted floor, a 1.5 mm shim, the idler, a 1 mm shim and a nyloc nut.
   - Run the belt around both pulleys and clamp the ends at the carriage tab. Butt the two ends together in the middle of the 15 mm clamp so each end has the same length clamped.
   - Press the two M3 nuts into the pockets in the back of the clamp first. The two M3 x 12 go in from the front of the robot through the carriage tab, so nothing has to be held behind the belt.
   - The limit switch lies flat on top of the idler-side hard stop with its lever toward the carriage, held by two M2 x 10 from above.
   - Set the tension with the M3 screw in the outer face of the bracket, then tighten the M5 nut.
8. **Deck, top frame and braces.**
   - Screw the wire clip to the underside of the deck with two M2 x 8 from below before the deck goes on. Its channel lines up with the slider rail.
   - Fit the top frame and the deck. The deck screws go up into the top rails.
   - Braces: slide an M3 nut into the slot in each of the four brace seats, from the inboard end with the flats up and down. Lay each brace into its bottom and top seat from outside the frame with the half-laps facing in, and put one M3 x 12 in from outside at each end. Square the frame before tightening them, because after that the braces are what hold it square. If a brace hole doesn't line up with its nut, loosen the junction screws on that face, rack the frame until the screw starts, then tighten everything again.
   - Boards: the carrier board and the power board each sit on four posts on the deck with M2 x 8 screws. They are turned so the ribbon headers face each other, and the XT60 on the power board faces the battery side.
   - Wiring: there are four openings in the deck. The slot behind the carrier board is for the CAN, roll-encoder and limit-switch leads, which plug in along that edge. The opening at the battery end is for the battery lead and the slider-motor power pair, which both go to the power board. The two at the slider-motor end are spare. Under the deck the slider-motor power pair runs from the motor end to the battery end through the wire clip.
9. **VESC and battery.**
   - The VESC sits heat sink down on foam tape between the shelf guides, long side fore-aft, with the capacitors and battery leads toward the back and the motor leads toward the front. That puts the CAN, USB and sensor connectors on the outer edge where I can reach them from the side, and keeps the heavy leads pointed away from the tire.
   - Two cable ties go through the shelf slots, one over the capacitors and one over the motor-lead solder pads. Neither one crosses a component.
   - The three wheel-motor leads come up through the 9 x 36 mm slot in the shelf above the fixed end of the motor and run around the front of the wheel to the VESC. The battery feed runs around the back of the wheel. Keep the leads on the outer side of the low walls along the wheel opening so they stay out of the wheel.
   - The wheel-encoder cable comes up through the 7 x 16 mm slot next to the VESC's sensor connector.
   - The battery goes on the other side on adhesive hook-and-loop, with a strap through each pair of loops. Before tightening the straps, slide it sideways and fore-aft to trim the balance. Its center can sit 63 to 71 mm from the middle of the robot, and about 70 mm balances the model.
   - The battery feeds two things, so it needs an XT60 Y-lead: one branch to the VESC and the other (about 200 mm) up to the power board on the deck.

## Screw access

I checked in the CAD model that a hex key or wrench can get to every screw and nut. Nothing is blocked, but some need a specific tool or have to go in at the right time:

- The 54 nuts in printed pockets (junctions, brace seats and belt clamp) don't need a wrench.
- These need an L-key instead of a straight driver: the four shelf screws under the end brackets (only 19 mm of room above the head, so use the short arm), the motor-plate and encoder-bracket screws next to the short rails, and the four shelf and deck screws that sit under a diagonal brace.
- These have to go in before a later part covers them, which the assembly order above already takes care of: the four carriage-plate screws under the steel block, the two slider-motor screws under the pulley, and the axle screw under the magnet cap.

This needs to be checked again if the frame or the slider changes.

## Things to check on the real parts

- The carrier board is mounted turned 180° about the vertical axis compared to its KiCad view, so the IMU axis signs in the firmware have to match that.
- The MGN9 rail has to be 200 mm long with its end holes 10 mm from each end.
- The model has a 1.0 mm air gap between the encoder magnet and the sensor. If the VESC reports the field as too weak or too strong, shim the bracket legs.
- The tire crown is the last thing to settle. I'll pick it after weighing the finished robot.
