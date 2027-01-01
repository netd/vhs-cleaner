# Ideas for improving it

Roughly in order of how much they'd help. **None of these have been built or tested.** They follow from the problems in [DESIGN.md](DESIGN.md), which is worth reading first.

| # | Idea | Fixes | Effort |
|---|---|---|---|
| 1 | [Upright rollers](#1-rollers-that-are-upright-without-adjusting) | Curling, slow setup, forwards-only | Small to large |
| 2 | [Cassette hold-down](#2-a-proper-cassette-hold-down) | The weight and board | Medium |
| 3 | [Stall detection](#3-knowing-when-a-motor-has-stalled) | Silent stalls, wrong turn counts | Medium |
| 4 | [Better winding](#4-easier-winding) | Re-threading to rewind | Medium |
| 5 | [Fresh pad surface](#5-cleaner-pads) | Dirt carried along the tape | Medium |
| 6 | [Fluid tests](#6-finding-a-safe-fluid) | Dry-only cleaning | Small, but slow |
| 7 | [Smarter end sensing](#7-smarter-end-of-tape-sensing) | One fixed threshold, low top speed | Small |
| 8 | [Tension arm](#8-a-simpler-tension-arm) | Fiddly pivot | Small |
| 9 | [Electronics](#9-electronics) | Long build | Medium |

## 1. Rollers that are upright without adjusting

**The problem:** each roller stands on an M3 bolt that's held only at the bottom, by a loose printed hole about 4.5 mm deep. It can lean about 5°, and even 1° is enough to put the tape's edges 0.2 mm out of line.

**The aim:** get the straightness from a metal part or a long, tight hole, not from tightening a nut on a small printed face.

### Small changes to the current design
Try these first, as they only need small parts.

- **Put a spacer tube between each roller's two bearings.** It should touch only their inner rings, be **about 9.5 mm long**, and fit inside the roller's 5 mm bore. The top nut can then be tightened properly without binding the bearings, which makes the extra nut unnecessary.
  - Use metal if you can, cut square. Brass tube with a 3.2 mm bore would suit.
  - Make it very slightly too long rather than too short, or it does nothing.
- **Replace the printed pedestal with a turned metal spacer** with a wide, flat end. The bolt then squares itself against metal. The deck under it still has to be flat.
- **Ream or drill the bolt holes to a close 3.0 mm fit,** instead of 3.4 mm.

### A better roller mount
- **Use a smooth steel pin instead of a bolt.** Press a 3 mm dowel pin into a hole at least 10 mm deep. By the same sum as above, 0.05 mm of play over 10 mm is about 0.3° of lean, compared with about 5° now. The deck is only 6 mm thick, so this needs a boss underneath.
- **Go up to 5 mm pins,** with bearings to match. **MR105 bearings are 10 × 4 mm outside, the same as the 623ZZ,** so they'd fit the same pockets, but the roller's bore needs opening up. A 5 mm pin is nearly 8 times stiffer than a 3 mm one.
- **Print the boss standing upright and drill it out in a drill press** after printing. The drill press makes it square, not the printer.
- **Mount all the rollers on one flat metal plate** with holes drilled in a single setup, and print only the rest. This is probably the most reliable answer for anyone with a drill press or a cheap laser-cutting or CNC service. They'd all be parallel, which matters more than being exactly upright.

### Support them at both ends
Holding the top as well stops the lean at its source. The difficulty is **threading**: the loop of tape is laid over the rollers from above, so a fixed top plate would be in the way.
- Make a **lift-off bridge** that drops over the tops of the pins after threading, and sits on two dowels so it goes back in the same place.
- The tension roller moves, so it can't be part of the bridge. Give it a fork-shaped arm that holds both ends.

### Make the adjustment quick, if it has to stay
- **Stand each roller on a small plate with three screws,** or two screws and a pivot. Each screw then tilts it a known way, and it stays where it's put.
- **Print a setting gauge:** a block with a true vertical face that touches the roller's whole length. Check it against an engineer's square first.
- **Compare the rollers with each other** by laying a straight steel rule across two at a time.

### Use parts that are already accurate
- **Take the guide posts and rollers out of a dead VCR.** They're precision-made for this exact tape, and usually have a screw for height. This could be the cheapest good answer, but the spacing and heights would need redesigning round them.

### Make the path less fussy
- **Use flanges only where they're needed.** Every flanged roller is another chance to pinch the tape. Two that guide and the rest plain and wider might be more tolerant.
- **Guide one edge only:** a fixed lower edge and a light spring pressing from above, as some tape machines do.
- **Slightly barrel-shaped rollers** keep flat belts centred. Whether that's safe for thin tape is unknown, as it stretches the middle more than the edges. Test it on scrap.

**How to tell it's worked:** the tape stays flat at every roller, **in both directions**, at 0.1 and 0.5 m/s, without touching anything after assembly. Running backwards is the hard test, because hand adjustment hides faults in one direction only.

## 2. A proper cassette hold-down
The shell's reel spring is strong enough to lift it, so it's currently held by a board and a weight.
- **Press on the shell directly above the 4 support pads** and nowhere else, so it can't tip.
- Use springs or foam, not a rigid clamp, as shells vary.
- It mustn't touch the door, the wedges, the lamp's path to the sensors, or the reel windows.
- A hinged lid with sprung feet would also keep dust in and light out. Add a switch so it can't start with the lid open.

## 3. Knowing when a motor has stalled
The firmware counts the turns it asks for, so a stalled motor looks normal.
- **Watch the other reel.** In a wind, the free reel has to turn if tape is moving. A reflective mark and a sensor on each reel table would show a stall, a snapped tape or a slipping spindle, and would give true reel sizes.
- **Magnet and angle sensor under each motor,** like the one on the arm. More accurate, but AS5600s all share one address, so they'd need separate buses or a multiplexer.
- **The driver's own stall detection** (StallGuard) needs no new parts. It's unreliable at low speed and only works in the quiet mode, so winding would have to change back to that.
- **Keep a log** of faults and runs on the board. Only the last message is kept now.

## 4. Easier winding
- **Two small rollers just outside the shell's exits** could make the tape leave gently without re-threading.
- **Work out the reel size at the start of a wind,** instead of guessing it from a button. Reel sensors (idea 3) would give this.
- **Slow down near the end,** where the load is highest and stepper motors are strongest at low speed.
- **Upright rollers** (idea 1) might allow rewinding through the normal path with the pads moved away.

## 5. Cleaner pads
One patch of each pad wipes the whole tape, so dirt builds up and can be dragged along.
- **Feed fresh pad slowly from a roll,** with a small geared motor.
- **Two or three pads per side:** a first one for loose mould, and later ones to finish.
- **A pad holder that lifts away,** so pads can be changed without unthreading.
- **A gentle vacuum with a HEPA filter** near the first pad would catch spores. Keep the airflow off the tape.
- **Measure the cleaning,** with photos through a microscope or dropout counts from a capture before and after. At the moment there's no evidence of how well it cleans.

## 6. Finding a safe fluid
Alcohol is suspected of curling the first tape. To find out on scrap tape:

1. Cut 4 strips of the same tape. Leave one dry, wet the recording side of one, the back of the next, and both sides of the last.
2. Lay them flat and look after 10 minutes and after a day.
3. Repeat with each fluid, and with a pad that's barely damp instead of wet.
4. Only then try part of a tape that doesn't matter, and play it afterwards.

Tape brands differ, so a pass on one doesn't clear the rest. Keep flammable fluids away from the machine when it's powered.

## 7. Smarter end-of-tape sensing
- **Set the threshold for each tape.** Wind past the clear leader at the start, note how bright it reads, and use about half.
- **Estimate the tape left** from the reel sizes, which are already known, and slow down before the end. That could allow more than 0.5 m/s in the middle of a tape.
- **Shade the sensors with printed hoods** instead of foil.

## 8. A simpler tension arm
- **A metal tube between the pivot bearings,** or one wider bearing. Printed tubes are tiny and weak.
- **Support the tension roller at both ends,** as in idea 1.
- **A slightly shorter spring, or a post with several positions,** so the arm really rests on its stop.
- **Calibrate it with a weight** (`cal weight`), so tension can be given in newtons and compared between machines.

## 9. Electronics
- **A circuit board** instead of stripboard would save hours and several ways to go wrong.
- **Read each driver's sense resistor value** and set `R_SENSE` to match.
- **Different connectors for the two motors,** so they can't be swapped.
- **A real emergency stop** that cuts the 24 V, within easy reach.
- **A bought, enclosed 24 V supply** would avoid mains wiring altogether. This is the best change for anyone not experienced with mains.

## If you build one of these
Please share what happened, **including what didn't work**. Say what you changed, which tape you used, and whether the tape was flat and played properly afterwards.
