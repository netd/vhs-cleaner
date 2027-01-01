# Why it's built this way

The reasons behind the design, and what went wrong on the way. Read this before changing anything: several odd-looking choices are there because the obvious one failed.

Each claim is marked with how well it's known:

- **Tested**: seen on the one machine that's been built.
- **Calculated**: from the drawings or a datasheet, not measured.
- **Suspected**: fits what was seen, but not proven.

## Contents
- [What's been shown to work](#whats-been-shown-to-work)
- [Overall approach](#overall-approach)
- [Cassette and reels](#cassette-and-reels)
- [Tape path and rollers](#tape-path-and-rollers)
- [Tension arm](#tension-arm)
- [Pads and cleaning](#pads-and-cleaning)
- [End-of-tape sensing](#end-of-tape-sensing)
- [Motors, drivers and winding](#motors-drivers-and-winding)
- [Control](#control)
- [Electronics and enclosure](#electronics-and-enclosure)
- [Phone page and safety](#phone-page-and-safety)
- [Where the documents and drawings differ from the machine](#where-the-documents-and-drawings-differ-from-the-machine)

## What's been shown to work

One machine has been built, and only a few tapes have been through it.

| Tape | What happened |
|---|---|
| First tape, dry pads, 0.5 m/s | 218 m in one pass. The arm stayed between 14.5° and 15.6° (target 15°), and it stopped by itself at the end. It played normally in a VCR afterwards. |
| Same tape, pads damp with 99% isopropyl alcohol | 0.25 m/s for about 5 minutes, then 1.0 m/s. The tape came out curled across its whole width, like a tube, **including the part run at 0.25 m/s**. A VCR refused to rewind it. |
| A later tape, dry pads | A 272 m pass that stopped by itself, then a full rewind round the two front rollers. The tape was still flat. |

**Not shown yet:**
- How well it removes mould. No badly mouldy tape has been through it.
- Whether any cleaning fluid is safe.
- Long-term wear on tapes or on the machine.

## Overall approach

**The tape stays in its shell.** Taking a cassette apart is slow and risks losing springs and damaging the tape. Here a loop is pulled out of the open door, as a VCR does. The cost is that the machine has to live with the shell's faults: sharp tape guides, a strong reel spring, and warped or damaged shells.

**Two motors, one per reel, and no capstan.** A capstan and pinch roller would set the speed exactly, but it would press mould into the tape and need cleaning itself. Driving both reels avoids that, but the firmware has to work out the reel sizes as it goes.

**Everything is parametric.** All dimensions are in `params.scad`. Values marked *measured* came from the actual parts used, so they're the ones most likely to need changing for yours.

## Cassette and reels

**Dimensions come from the VHS standard, IEC 60774-1:1994,** not from measuring one cassette. Each value in `params.scad` cites its figure.

**The cassette sits on 4 pads and is located by 2 pins,** as in a VCR. The fence is only a rough guide. Tested: cassettes drop on and sit in the right place.

**The cassette needs holding down.** Tested: the lid spring pushes the reels down hard enough to lift the shell, so it doesn't sit flat by itself. A VCR has springs for this, and this design doesn't yet. Use a stiff, flat board with a weight in the middle. One of the front corners has no pad under it, so weight there tips the shell.

**A damaged shell can look like a machine fault.** Tested: one tape wobbled, wound badly and stalled in a broken shell, and its reels wound perfectly outside it.

**Spindles have 3 keys, not 9.** A hub has 9 teeth. Three keys, one in every third gap, match the standard, and make it easier to drop a cassette on.

**The brake is released by a fixed screw** under the brake hole, with its height set once. There's nothing to actuate because the brake should always be off while a cassette is on the deck.

**The door is held open by wedges.** They also have to be in place for the end sensors to work: the closed door blocks the lamp's light. Tested, by accident.

## Tape path and rollers

`supply exit → G1 → tension roller → pad A → pad B → G3 → G2 → take-up exit`

**Pads touch opposite sides,** using an S-bend between them. That cleans both sides in one pass.

**Rollers run on ball bearings** so they turn with the tape rather than rubbing it. The tape touches a printed surface, so print seams have to be sanded flush.

**Rollers have flanges, 0.5 mm further apart than the tape is wide.** This turned out to be **the most sensitive part of the machine**. If a roller leans, the tape climbs to one flange and its edge curls.

- Tape is pushed **down** when the top of a roller leans the way the tape is travelling, and **lifted** when it leans against it. Tested.
- Each degree of lean puts the tape's two edges about 0.2 mm out of line. Calculated.

### Why the rollers need so much adjusting
This is the design's main weakness. The causes:

1. **The bolts are badly guided.** Each is an M3 bolt in a 3.4 mm hole. The printed hole only guides about 4.5 mm of it, so it can lean about 5° before it's tightened (calculated). After that, its angle depends on how flat the printed pedestal is.
2. **They're only held at the bottom.** The tape pulls on a bolt that stands up from one end.
3. **Nothing holds the two bearings in a roller apart.** A tight top nut squeezes them until they bind. A loose one lets the bolt lean.

**The fix in use:** an extra nut tightened hard against the pedestal holds the bolt rigid, and the top nut is only just snug. Washers set the height. Any leftover lean is found by pressing on each bolt as the tape runs, and then set by hand.

That works, but it's slow, and **it only suits one direction**. Tested: with the rollers tuned for forwards, running backwards curled the tape at the tension roller. That's why the machine cleans forwards only. [IMPROVEMENTS.md](IMPROVEMENTS.md#1-rollers-that-are-upright-without-adjusting) has better ideas.

**More tension doesn't fix curl.** Tested: changing it only moved the curl to another roller.

## Tension arm

**A sprung arm with a magnetic angle sensor** (AS5600). It gives the firmware a smooth reading without contact or wear. A load cell would be stiffer, but it wouldn't take up slack.

**The arm is calibrated to where it actually rests,** not to its stop. Its spring turned out slightly too long, so the arm settles 5–8° short of the stop. It settles in nearly the same place each time, and that's all the firmware needs.

**The target is 15°,** raised from 10° because the arm rests short of its stop, so zero isn't where the drawings put it. The actual pull in newtons hasn't been measured.

**Friction in the pivot matters more than anything else here.** A stiff arm gives steady, believable, wrong readings. Each of these happened:

| Cause | Fix |
|---|---|
| Tightening the pivot bolt squeezed the two bearings together | A tube between their inner rings. It prints in 4 lengths because the gap in a printed deck varies |
| A plain washer rubbed on the bearing's outer ring | A `roller_seat`, which only touches the inner ring |
| A nut clamped the spring's loop, so it couldn't turn | Leave the loop loose |
| The magnet cap didn't turn with the arm, so the reading never changed | The nut is trapped in the cap, so the bolt pulls it tight |

**A perfectly steady reading isn't proof that it works.** Always move the arm by hand and check that the reading follows it and comes back.

## Pads and cleaning

**PEC pads,** because they're made for wiping photographic film: low lint and not abrasive. They wrap round a 6 mm radius nose, so the tape touches a curve, not an edge.

**The pads are taller than the tape,** by more than the rollers' height adjustment, so they never need setting for height.

**Use them dry.** Suspected: isopropyl alcohol is what curled the first tape. It had just been through a dry pass without harm, and even the slow part of the wet pass curled. A later tape cleaned dry also stayed flat. Speed, wetness and that tape's condition haven't been separated, so this isn't proven. **Test any fluid on a strip of scrap tape, and leave it a day before judging.**

## End-of-tape sensing

**It looks for the clear leader, as a VCR does.** VHS tape has a clear section at each end. An infrared lamp sits in the shell's own lamp hole, with a light sensor at each side.

**The lamp flashes, and the firmware uses the difference** between on and off, which cancels steady room light. Bright light can still swamp a sensor, so the firmware checks the unlit reading, and refuses to run if the sensor couldn't see the end.

**The readings are smoothed.** The motors add up to about 160 mV of noise, and the leader has to be seen for 30 ms before it counts.

**The threshold is 220 mV.** It was 300 until a tape turned up whose leader read only 301–459 mV. Brown tape reads close to 0. Another lamp, sensor or tape could need another value.

**Top speed is 0.5 m/s.** Tested: at 1.0, the tape ran out before the machine could stop, and the arm was yanked to 46°.

## Motors, drivers and winding

**Steppers,** because they're cheap and hold their speed without an encoder. The catch is that **they don't know when they've stalled**. The turns counter shows the turns that were asked for, not the turns that happened.

**TMC2209 drivers** are quiet, and the firmware can set their current.

**The current rises as the reel fills.** The same pull on the tape takes more torque on a bigger reel. At one fixed current, it's either too weak for a full reel or pulls too hard on an empty one.

- It starts at 450 mA with an empty reel and rises to 1200 mA, about the limit for the 1.68 A motors used here.
- Earlier limits of 800 mA (winding) and a fixed 700 mA (cleaning) both stalled partway through a tape. Tested.
- While winding, the reel size is a guess from counting turns. **If it starts on a part-full reel, the guess is too low.** That's what the "Carry on" buttons are for.

**Long winds go round the two front rollers.** Tested: tapes left inside the shell stalled near the end of a rewind, even at full current. One wound round the front rollers went from end to end. Suspected reason: inside the shell, the tape turns sharply round fixed guides, and each one multiplies the drag. The last part is the hardest, because the full reel gives the least leverage and the nearly empty one pulls back the most.

**Winding uses the drivers' stronger, louder mode** (SpreadCycle). It didn't cure that stall by itself. It's been kept because it should hold torque better under load, but the benefit hasn't been measured.

## Control

**The pulling reel sets the speed, and the feeding reel sets the tension.** The feeding motor follows the other one's speed times the ratio of the reel sizes, corrected by the arm's angle.

**Reel sizes are learned as it runs.** The speed ratio gives the ratio of their sizes. The total amount of tape doesn't change, so that gives both. This is why every run starts slowly for 2.5 seconds.

**Slack isn't a fault for those first 2.5 seconds.** Until the sizes are known, the feeder can give out too much tape and drop the arm for a moment. That stopped good runs.

**There's always slack at the start.** The spindles can't easily be turned by hand, so the machine winds it in itself.

## Electronics and enclosure

**Stripboard,** because it needs no ordering and is easy to change. `stripboard.py` draws the layout **and checks it**: each net has to be one piece of copper, and no two may touch.

**GPIO pins were picked so signals run straight along the strips.** They look random because the board's layout decided them.

**Both drivers share one serial wire,** and two pins on each set its address.

**The flash mode is DIO, not QIO.** Tested: in QIO, this ESP32 board ran but couldn't read its saved settings back.

**Mains is kept behind a full-height barrier,** with a clamp on the flex and no openings over the mains side.

**Connectors are two sizes,** GX16-4 for motors and GX16-8 for sensors, so a motor can't be plugged into the sensor socket. The two motor plugs can still be swapped with each other, so label them.

**USB and the 5 V lead must never both be connected.** They'd feed the same 5 V rail from two supplies.

## Phone page and safety

**Nothing moves until someone presses the knob.** The phone can choose what to do, but starting takes a person at the machine, looking at the tape.

**Stopping works from anywhere.** The knob, the page and the console can all stop it.

**Losing Wi-Fi doesn't stop a run,** because stopping halfway isn't safer, and the machine doesn't need the phone to finish.

**The page has no login.** Anyone on the same network can stop it or change settings. Don't put it on the open internet.

## Where the documents and drawings differ from the machine

- **Roller stacks:** the drawings and `preview.png` show a `roller_seat` and 3 washers under each roller. The real machine uses an extra nut and 0 or 1 washer. [ASSEMBLY.md](../ASSEMBLY.md) describes the real one.
- **The lean of the rear right roller** was set by hand, so it isn't in the drawings.
- **Driver sense resistors** are assumed to be 0.11 Ω (`R_SENSE`), which is typical. They weren't checked on the boards used. If they're different, every current quoted here is out by the same ratio.
