# Assembly guide

The whole build in order, from bare prints to the first tape. Where a step is already written up in detail elsewhere, this guide links to it rather than repeating it.

Before you start:
- The test prints are done and `spindle_d` / `key_w` are set ([README, Step 1](README.md#step-1-test-prints-do-these-first-about-1-hour)).
- Every part on the [print list](README.md#step-2-full-print-list-petg) is printed in PETG, and the [hardware](README.md#hardware) is in hand.
- **Tools:**
  - Soldering iron, with a heat-set insert tip if you have one.
  - Multimeter, M3 hex keys, a 5.5 mm nut driver or small spanner, and a vice or clamp for pressing bearings.
  - Superglue, cable ties, and a 3–4 mm drill bit for strip cuts.

Screw lengths are only given where it isn't obvious. The [hardware table](README.md#hardware) lists every screw.

---

## 1. Heat-set inserts

Fit them all now, while the parts are loose. Press each one in square with the iron and let it cool before moving on.

| Part | Inserts | Where |
|---|---|---|
| leg | 1 each (4) | Top end |
| pad_block | 3 each (6) | 2 in the base, 1 in the back face |
| deck | 1 | Underside, below the brake hole |
| as5600_bracket | 6 | 2 in the pillar tops, 4 through the board plate |
| enclosure | 12 | 4 corner pillars, 4 stripboard standoffs, 2 buck standoffs, 2 in the flex-clamp cradle |

That's 29 in total.

## 2. Legs

Screw each leg on with an M3×8 down from the top of the deck into its insert. From here on the deck stands on its legs, and you reach the underside by tipping it on its back edge.

## 3. Motors and hub drivers

1. **Mount each motor under the deck.**
   - Put 4 spacers between the deck and the motor face.
   - Fit 4 × M3×20 down from the top of the deck, through the spacers and into the motor. The heads sit in recesses below the cassette.
   - Point the motor wires towards the back of the deck, where the cables leave.
2. **Prepare each hub driver.** Slide an M3 nut into the slot in its underside. Start an M3×6 through the flat on the collar, just far enough to catch the nut, so it doesn't block the bore.
3. **Push the driver down onto the shaft**, with the screw lined up with the shaft's flat. Its underside should end up 0.5 mm above the motor's boss.
   - To set this, put a slotted strip of thin card (about 0.5 mm) around the shaft on the boss.
   - Press the driver down onto the card, tighten the set screw onto the flat, then pull the card out.
   - The screw sits just below the deck's underside. Reach it with a hex key from the side, between the spacers.
4. **Check:**
   - Both drivers spin freely.
   - The reel tables sit just above the datum pads (2 mm by design).
   - A cassette dropped on still sits flat on all 4 pads.

## 4. Brake pin

Screw an M3×20 up from underneath into the insert below the brake hole, with an M3 nut on it first. Set its height with a cassette in place, then lock the nut: see [Brake pin](README.md#hardware).

## 5. Fixed guide rollers (×3)

**Smooth all four rollers first**, including the one for the tension arm: a raised print seam can mark or scrape the tape.
- Shave off any blobs with a sharp blade held nearly flat, then wet-sand the seam flush: 400 grit, then 800, then 1500 or finer. Go lightly over the whole surface and the inside faces of the flanges too.
- If the bearings are already in, cover both ends with tape to keep grit out.
- Rinse, dry and wipe with IPA. A fingernail shouldn't catch anywhere, and cotton wool shouldn't snag.

1. Press a 623ZZ bearing into each end of each roller. Press on the outer ring only, square, in a vice.
2. Build each stack from the deck up:
   1. M3×30 up from under the deck.
   2. The pedestal.
   3. **Front left roller only:** 1 washer.
   4. **An extra M3 nut, tightened hard against the pedestal.** This holds the bolt rigid by itself.
   5. Roller, sloped flange up (the flat flange goes at the bottom).
   6. Washer and nut.
3. Tighten the top nut until it's just snug: the roller spins freely with no end play. Lock it with a tiny drop of nail polish once the tape runs flat, keeping it off the bearings.

The extra nut matters. There's nothing between a roller's two bearings, so without it a tight top nut binds the bearings, and a loose one lets the bolt lean and curls the tape.

The washer count is set later, with tape running ([Setting roller height](README.md#setting-roller-height)).

## 6. Tension arm

Build it as one piece before it goes on the deck.

1. **Tension roller:** press in its 2 bearings as in step 5. Build the stack from the bottom up:
   1. M3×30, head at the bottom.
   2. Roller, sloped flange up, the same as the fixed ones.
   3. An extra M3 nut, just snug on the roller, so it still spins freely.
   4. 1 washer.
   5. Arm.
   6. Washer and nut on top of the arm, tightened hard while you hold the extra nut still.
2. **Spring hook:**
   - Fit an M3×8 up through the small hole at the arm's far end. Its head sits in the recess on the underside.
   - Fit a nut on top and tighten it. The spring loop will sit on the shank above the nut.
   - If you add a second nut to stop the loop falling off, leave a gap. The loop has to turn freely, or the arm sticks.
3. **Magnet:** superglue the disc magnet into the pocket in the bottom of the magnet_cap, flush with the face. Either way up is fine.
   - The magnet must be centred in the pocket. If the pocket is bigger than your magnet (for example, a cap printed for a 6 mm magnet), wrap a 2 mm-wide strip of masking tape round the magnet's edge until it's a snug push fit, then glue it.
   - A thinner magnet pushed to the top of a deeper pocket leaves a slightly bigger gap to the chip. Up to about 3 mm is fine. Slide an M3 nut into the slot in the side of the cap, and line it up with the bolt hole. It's trapped under the cap's top wall, which is what holds the cap on.

## 7. Arm pivot

1. Press a 623ZZ into the matching pocket on the deck's underside. Drop a `pivot_tube` into the boss from the top, then press another 623ZZ down onto it.
   - The tubes come in a set of lengths. Use the shortest one that leaves the upper bearing standing slightly proud of the boss, by 0.1 to 0.3 mm. Without a tube, tightening the bolt binds the bearings.
   - They're tiny, so print them slowly with little or no fan, or the layers split.
2. Stand the arm on the boss. Drop an M3×30 into the deep recess in the arm, down through both bearings.
3. Under the deck, add on the bolt:
   1. A `roller_seat`, nub up against the bearing. (A plain washer here rubbed on the bearing's outer part and made the arm stiff.) It's 1 mm thicker than a washer, so put 2 washers on each screw between the AS5600 bracket and the deck to keep the gap at about 1.5 mm.
   2. The magnet cap, magnet facing down, with the nut in its side slot. Keep a finger over the slot until the bolt catches the nut.
4. Turn the bolt from above while you hold the cap, until the bearings' inner rings are clamped.
5. **Check:** the arm swings freely with no wobble, the bolt head and cap both turn with it, and the bolt tip sits inside the cap, clear of the magnet.
6. Once the roller heights are set, lock the bolt in the cap's nut with a tiny drop of nail polish.

## 8. Spring

1. Hook one loop over the hook screw on the arm, resting on its nut.
2. Hook the other loop over the pin on the deck's spring post, under its lip.
3. **Check:** with no tape, the arm swings back by itself and settles in nearly the same place each time (within about 3°). It should rest on the end-stop post, or a few degrees short of it if the spring is slightly long.

## 9. AS5600 angle sensor

The board is wider than the gap between the bracket's pillars, so it can't be lowered in. It slides in sideways along the plate instead, under notches in the pillars' feet. That only works if **nothing sticks out of the board's underside**, so don't fit header pins.

1. **Wire the board** (do this before it goes on the bracket):
   - Solder the sensor cable's wires straight into the pin holes from the chip side: VCC, GND, SDA, SCL. Leave OUT and GPO empty. Signals are in the [WIRING.md deck connector table](electronics/WIRING.md#sensors-gx16-8-cat6).
   - Join DIR to GND. The easiest way is a wire from DIR to the ground junction next to the board (step 12).
   - Trim the wire ends flush on the underside.
   - Lead the wires off sideways past the board edge, not over the chip: the magnet sits 1.5 mm above it.
2. **Slide it onto the bracket:**
   - Hold the bracket the way it hangs: pillars up, plate at the bottom.
   - With the chip facing up, slide the board in from one of the open sides, flat on the plate. Its two edges go under the notches in the pillar feet.
   - The edges with the pin holes should face the open sides, over the two slots, not under the pillars.
   - Line up the corner holes with the plate's inserts and fit 4 × M3×8.
   - Which way round doesn't matter. The calibration takes care of it.
3. **Fit the bracket** under the arm pivot with 2 × M3×8 down from the top of the deck into the pillar inserts. The chip ends up facing the magnet cap.
4. **Check the gap:** the chip should be centred under the magnet, about 1.5 mm below it. The firmware `watch` command will tell you if it's too close or too far.
   - **Too far:** put an M3 washer on each screw between the board and the plate. That lifts the board 0.5 mm, and the notches have room for 1.
   - **Too close:** put a washer between the deck and each pillar top. That only leaves about 1.5 mm of thread in the insert, so use M3×10 there if you have it.

## 10. Cleaning pads (×2)

1. Wrap a PEC pad around the nose of each pad_block.
2. Clamp both ends at the back with a pad_clamp and an M3×8 into the back insert.
3. Mount each block with 2 × M3×8 up from under the deck, through the slots into the base inserts. Start in the middle of the slots; the wrap angle is set with tape running.

## 11. End-of-tape lamp and sensors

1. **IR LED:**
   - Check the LED's rim fits the lower part of the hole. If it's tight, open it from underneath with a 6 mm drill bit turned by hand, stopping 12.7 mm deep. Don't drill from the top.
   - Push the 5 mm IR LED up from under the deck into the lamp post, until its rim stops at the step, **about 12.7 mm up inside the hole**. If the rim is level with the deck's underside, it's much too low to shine through a cassette.
   - Glue it at the rim if it's loose.
   - Note which leg is the long one (anode).
2. **Phototransistors:**
   - Push one SFH 309 FA into each fence side tower from the outside, lens first. The holes are angled back towards the lamp.
   - A drop of glue on the outside holds them.
   - Mark which is which: they go to different headers. **Left** is the supply side, the tower next to the reel the tape comes off. Looking across the deck with the cassette's spine label facing you and the door away from you, it's on your left.
3. **Shade the sensors:** put copper foil round the outside of both sensor towers to keep room light out. Keep it clear of the sensor's legs, and leave the lens uncovered.
4. **Check:** with a cassette on the deck, nothing sticks out into the cassette or the tape path.

## 12. Deck cables

The deck has permanent cable tails ending in GX16 plugs. They plug into three sockets in the enclosure's left wall. From front to back: take-up motor, supply motor, sensors.

| Tail | Cable | Plug |
|---|---|---|
| Supply motor | The motor's own wires, sleeved (or extended with 4-core 22 AWG) | GX16-4 |
| Take-up motor | Same | GX16-4 |
| Sensors | Cat6 | GX16-8 |

1. **Motor tails:** red to pin 1, blue to 2, green to 3, black to 4. For a motor with other colours, find the coils with a meter (a few ohms across a coil): coil 1 to pins 1–2, coil 2 to pins 3–4. Put sleeving or heat-shrink over the four loose wires so the plug's clamp has something to grip.
2. **Sensor tail:**
   - Join the deck-end grounds in one place near the AS5600: AS5600 GND, LED cathode, both phototransistor emitters.
   - Wire the plug pin by pin, keeping each signal in the twisted pair the table gives it.
3. Slide the plug's back shell and clamp onto the cable **before** soldering.
4. Heat-shrink every joint at the deck end.
5. Run the tails along the underside of the deck to the back, and cable-tie them to a leg so a pull on a cable never reaches a solder joint.

Full pin tables: [WIRING.md, Deck connectors](electronics/WIRING.md#deck-connectors-gx16).

## 13. Controller board

Build the stripboard following [WIRING.md, Build order](electronics/WIRING.md#build-order): cuts first, checked with a meter, then headers, links, power checks and so on.
- Stop after step 6 (ESP32 powered and flashed) if the enclosure isn't printed yet.
- Steps 7–8 plug in the sensors and motors, so do them once the deck is wired.
- Flashing the firmware: [firmware/README.md](firmware/README.md#flashing).

## 14. Enclosure

Follow the [enclosure assembly](README.md#enclosure): PSU, mains flex and clamp, buck converter, stripboard, encoder, lid.
- Set the buck converter to 5.0 V before the stripboard is connected to it.
- **Mains:** every mains wire stays behind the barrier, and earth goes to the PSU's earth terminal ([WIRING.md, Power](electronics/WIRING.md#power)). If you're not confident with mains wiring, have it checked before you plug in.
- Fit the three GX16 sockets through the left wall, flange outside, and tighten the back nuts from inside. Solder their wires to the header plugs before the stripboard goes in.
- Fit the KY-040 knob.
- Plug the deck tails in only with the power off.

**Unplug it before taking the lid off.**

## 15. First power-up and calibration

Work through [First-time setup](firmware/README.md#first-time-setup-in-build-order) in order:
1. `status`.
2. Sensors with `watch`, including the AS5600 gap and the end-sensor threshold.
3. `drivers`.
4. Motor direction with `jog`.
5. Tension-arm calibration (`cal slack`, `cal push`).
6. `save`.

## 16. First tape and fine adjustment

Use a tape you don't care about first.

1. Put the cassette on, and push the 2 door wedges in so the door is **fully** open. If it's closed, it blocks the lamp and the machine can't see the end of the tape.
2. **Hold the cassette down** with a stiff, flat board and a weight in the middle. The reel spring inside is strong enough to lift the shell. Keep the weight off the front left corner, which has no pad under it.
3. Thread the loop: supply exit → G1 → tension roller → far side of pad A → near side of pad B → G3 → G2 → take-up exit.
4. Start a pass at a low speed and watch each roller:
   - **Roller height:** if the tape rides a flange, adjust that roller's washer stack ([Setting roller height](README.md#setting-roller-height)). If an edge still curls, the same section explains how to find a leaning roller by hand.
   - **Pad wrap:** loosen a pad block's screws and slide it in or out in its slots. You want the tape to wrap the nose lightly, without pulling the arm off its working angle.
5. Check the tape stops by itself when the clear leader reaches the sensor.

Then see [Cleaning a tape](firmware/README.md#cleaning-a-tape), and the [safety notes](README.md#safety) before the first mouldy one.
