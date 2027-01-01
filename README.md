# VHS tape cleaner

A 3D-printed machine that wipes both sides of a VHS tape **without taking it out of its cassette**. It's meant for tapes with mould on them.

Two motors turn the reels from below. A loop of tape is pulled out of the open door and runs over rollers and two wiping pads:

`supply exit → G1 roller → tension-arm roller → PEC pad A → PEC pad B → G3 → G2 → take-up exit`

![The finished machine: a blue deck with a cassette on it, its tape pulled out round the rollers and two white pads, joined by three cables to a green electronics box](final.png)

*The finished machine, seen from the side. The cassette's door faces left. Nearest the camera are the tension arm and its spring, then the two pads. The copper foil shades a light sensor.*

![Drawing of the deck](preview.png)

## Read this first

**This is one person's working prototype, not a finished product.** One has been built. It has run whole tapes at a steady tension, stopped by itself at the end, and left the tape flat. One dry-cleaned tape is confirmed to have played normally afterwards.

- **It can ruin tapes.** One came out curled after a pass with alcohol on the pads. Use the pads **dry**, and start with tapes you don't care about.
- **Nobody has measured how well it removes mould yet.**
- **The rollers take patience to set up.** That's the main thing to improve.
- **It contains mains wiring.** If you aren't experienced with that, use a ready-made, enclosed 24 V supply instead.
- **Mould is a health hazard.** See [Safety](#safety).

## Where to go

| To... | Read |
|---|---|
| Understand why it's built this way, and what failed | [docs/DESIGN.md](docs/DESIGN.md) |
| Use different parts, with or without an AI's help | [docs/ADAPTING.md](docs/ADAPTING.md) |
| Build it | [ASSEMBLY.md](ASSEMBLY.md) |
| Wire it | [electronics/WIRING.md](electronics/WIRING.md) |
| Flash it, set it up and clean a tape | [firmware/README.md](firmware/README.md) |
| Make it better | [docs/IMPROVEMENTS.md](docs/IMPROVEMENTS.md) |

**Using an AI assistant?** Open it in this folder. [AGENTS.md](AGENTS.md) tells it how the project works and what to be careful of.

## How it works
Pads A and B touch opposite sides of the tape, because the tape path makes an S-bend between them.
The tension arm carries a magnet over an AS5600 angle sensor, so the firmware can regulate tape tension.

- `params.scad`: every dimension. Cassette geometry comes from **IEC 60774-1:1994** (VHS cassette standard), figures 1–5, cited next to each value. As on a VCR, the cassette sits on 4 datum pads and is located by 2 pins in its reference holes; the fence is only a rough guide.
- `tape_cleaner.scad`: all parts. Choose one with the Customizer dropdown (`part`).
- [`ASSEMBLY.md`](ASSEMBLY.md): the whole build in order, from inserts to the first tape.
- `render.ps1`: exports every part to `stl\` and renders the preview images.
  - It expects OpenSCAD in `C:\Program Files\OpenSCAD`. On Mac or Linux, run `openscad -o stl/roller.stl -D 'part="roller"' tape_cleaner.scad` for each part.
  - All parts: `powershell -ExecutionPolicy Bypass -File render.ps1`
  - Named parts only: `... render.ps1 roller hub_driver`

## Step 1: test prints (do these first, about 1 hour)

| Part | What it checks |
|---|---|
| `hub_gauge` | Nine loose pegs with spindles from 12.5 to 16.5 mm, each labelled on its handle. (`stl/hub_gauge_8-12.stl` is a smaller set.) Turn a cassette upside down and try them one at a time in a hub. The hubs here took 13.7 mm (`spindle_d`), which is the standard's 14.0 mm less some clearance. If yours differ, change it. Count the hub's internal teeth, and measure the gap between teeth to set `hub_gap_w`. |
| `fit_test` | v2, with IEC dimensions: a 1.6 mm frame (195 × 114 mm) with 4 datum pads, 2 reference pins, spindles at ±46 mm, a lamp post that should enter the cassette's Ø12 lamp hole, a hole under the brake release, and tape-height notches at the two (asymmetric) tape exits. Lower a cassette straight down onto it: the pins, spindles and lamp post should all go in, and it should sit flat on the pads. |

### What to report back from the fit test
1. Does the cassette drop onto both pins and both spindles, and sit flat on all 4 pads?
2. Does the lamp post go into the lamp hole without touching?
3. Looking up through the small hole, is the cassette's brake-release hole (Ø7) directly above it?
4. With the door open, do the notches on the two front posts line up with the tape edges?

## Step 2: full print list (PETG)

| Part | Qty | Notes |
|---|---|---|
| deck | 1 | 196 × 198 mm, one piece (sized for a 220 mm bed). Print top-up, 4 perimeters. On a smaller bed, set `bed` in `params.scad` and print `deck_left`, `deck_right` and `splice_bar` instead. |
| leg | 4 | |
| spacer | 8 | 4 per motor, between the deck and the motor face (13.5 mm long). |
| hub_driver | 2 | D-bore press fit, plus an M3 set screw (nut slides in from below). |
| roller | 4 | 3 fixed guides + 1 on the tension arm, 2 bearings each. |
| door_wedge | 2 | One print gives both. Open the door and push one wedge, chamfered end first, into the gap between the cassette top and the door, near each end. The tab sticks out at the front for pulling them out. Size is set by `wedge_h` (13.8), `wedge_d` and `wedge_w`. |
| roller_seat | 1 | Sits between the lower pivot bearing and the magnet cap. One print gives 4. |
| pivot_tube | 1 | Goes between the arm pivot's two bearings. One print gives 4 lengths: use the shortest that holds the upper bearing slightly proud. |
| pad_block, pad_clamp | 2 each | Wrap the PEC pad around the nose and clamp its ends at the back. |
| tension_arm | 1 | |
| magnet_cap | 1 | Holds the AS5600 magnet on the end of the pivot bolt. |
| flex_clamp | 1 | One print gives a cradle and a saddle. The cradle is built into the enclosure floor, so the printed cradle is only for testing the grip on your flex before printing the box (PLA is fine). The saddle (ribbed face down) screws onto the cradle with 2 × M3×8. Tighten until the flex can't be pulled through; the halves don't need to meet. |
| enclosure | 1 | The electronics box, 154 × 168 × 53 mm. Print it upright as exported, no supports. See "Enclosure". |
| enclosure_lid | 1 | 3 mm plate, held on by 4 × M3×8. |
| as5600_bracket | 1 | Hangs under the deck at the arm pivot and holds the AS5600 board chip-up, 1.5 mm below the magnet. The board slides in sideways under notches in the pillar feet, so it is wired without header pins (see ASSEMBLY.md, step 9). |

## Hardware
- 10 × 623ZZ bearings: 8 in the rollers, 2 in the arm pivot.
- 29 M3 heat-set inserts: legs 4, pads 6, brake pin 1, AS5600 bracket 6, enclosure 12 (lid 4, stripboard 4, buck converter 2, flex clamp 2).
- M3 screws with hex-socket heads. Button heads were used, and the recesses also fit taller cap heads. The design is sized so these four lengths cover everything (all are in a standard M3 6–30 mm assortment):

| Item | Qty needed | Where |
|---|---|---|
| M3×8 | 29 | Legs 4 (from the deck top into leg inserts), pad mounts 4 (from under the deck), pad clamps 2, AS5600 bracket to deck 2, AS5600 board to bracket 4, spring hook 1 (up through the arm, nut on top), flex clamp 2, enclosure lid 4, stripboard 4, buck converter 2 |
| M3×20 | 9 | Motors 8 (through the deck and spacers into the motor), brake pin 1 |
| M3×30 | 5 | Fixed rollers 3 (from under the deck), tension roller 1 (head under the roller, nut on top of the arm), arm pivot 1 |
| M3×6 | 5 | Hub drivers 2 (head sits on a flat on the collar, tip presses on the shaft flat), PSU 3 (up through the enclosure floor into its tapped holes) |
| M3 hex nuts | 13 | Hub drivers 2, rollers 8 (top nut and extra nut on each), pivot 1 (in the magnet cap), brake-pin jam nut 1, spring hook 1 |
| M3 washers (DIN 125, 0.5 mm) | 30 | Roller height stacks 12 (3 per roller, up to 6 when adjusting), under each roller nut 4, under the lower pivot bearing 1, spares |

  **Brake pin:** an M3×20 screwed up from under the deck, through the heat-set insert below the brake hole. An ordinary M3 nut on the screw, tightened against the underside of the deck, locks it in place.
  1. With a cassette on the deck, screw it up until its tip lifts the cassette's brake lever and both reels turn freely by hand. That's roughly 11 mm sticking up above the deck.
  2. Hold the screw still and spin the nut up until it's tight against the deck.

  ![Brake pin cross-section](docs/brake_pin.svg)
- 4 stick-on rubber feet, at least 4 mm tall, for the enclosure: the PSU screw heads stand 3 mm proud of its underside.
- 1 two-way 5.08 mm screw terminal for the 24 V input on the stripboard.
- 1 diametrically magnetised disc magnet, 4 mm diameter × 2 mm thick (the one that came with the AS5600 board). If yours is a different size, set `magnet_d` / `magnet_h` in `params.scad` before printing the magnet_cap.
- 1 extension spring: 0.4 mm wire, about 4 mm OD, 3.2 mm hook loops, about 13 mm body. One loop goes over the M3×8 hook screw on the arm, resting on its nut. The other goes over the pin on the deck's spring post.
  - With no tape, the spring pulls the arm against the end-stop post, 10° past its working position, stretched about 1.5 mm. That is where `cal slack` is taken.
  - If your spring goes slack before the arm reaches the post, that's fine as long as the arm settles in nearly the same place each time: take `cal slack` where it settles. Don't clamp the spring's loops with a nut. They have to turn freely, or the arm sticks.
  - Tension is set in the firmware (`deflect`, or `tension` after `cal weight`). The default is 15°. The pull that gives hasn't been measured, so judge it by how the tape runs.

## Setting roller height
Each roller sits on an extra M3 nut, tightened hard so the bolt can't lean, with 0.5 mm washers under it to set the height.
- Fixed rollers, from the deck up: bolt from below → pedestal → washers → extra nut (tight) → roller → washer → nut (just snug).
- Tension roller, from the bottom up: bolt head → roller → extra nut (snug) → washers → arm → washer → nut (tight).

Start with 1 washer at the front left roller, 1 at the tension roller and none at the two right-hand ones. Run the tape slowly and watch each roller. If the tape rides on the lower flange, that roller is too high: remove a washer from under a fixed roller, or add one to the tension roller's stack (its washers are above it, so adding one lowers it). Do the opposite if the tape rides on the upper flange. Changing the tension roller's washers means taking the arm off, so set the heights before locking the magnet cap's bolt. After adding washers, check the bolt still comes right through the top nut.

**If the tape still curls at a flange when the heights look right,** a roller is leaning. Tape is pushed down when the top of a roller leans the way the tape is travelling, and lifted when it leans against it. With the tape running at 0.1 m/s, press gently on each bolt in turn and watch the edge. When a push flattens the curl, loosen that roller's extra nut, hold the bolt that way and tighten it again. On the first machine, the rear right roller needed to lean very slightly towards the pads. Only a tiny lean is needed, as the tape has just 0.4 mm of spare height.

The PEC pads don't need adjusting. They cover the deck up to 3 mm above the tape's top edge, which is more than the rollers' adjustment range.

## Electronics
- 2 × NEMA 17 steppers (~40 mm body), 2 × TMC2209 drivers, an ESP32-S3-DevKitC-1 N8R2.
- An open-frame 24 V PSU hard-wired to mains flex, held by the printed `flex_clamp`. Mains wiring notes are in `electronics/WIRING.md`.
- The controller is built on stripboard: layout, cuts and links in `electronics/stripboard.svg`.
- AS5600 board (23 × 23 mm, magnet included) on the `as5600_bracket` under the arm pivot.
- A 5 mm 940 nm IR LED shining up through the lamp hole, and 2 × SFH 309 FA phototransistors in the fence's side towers for end-of-tape detection.
- A KY-040 rotary encoder module with a threaded (M7) bushing, nut and knob: turn to set speed, press to start/stop. Power it from 3.3 V, not 5 V. Panel-mounts by its nut in the enclosure's 3 mm front wall.

## Enclosure
![enclosure](docs/enclosure.png)

A separate box for the PSU and the controller, connected to the deck by its cables.
- **Back:** the PSU, with its terminals facing the left-hand wiring area. The mains flex comes in through the back wall and is clamped just inside.
- **Left:** wiring area, split by a full-height barrier. Mains (L, N, earth) is behind it; the PSU's 24 V terminals are in front.
- **Front:** buck converter on the left, stripboard on the right. The ESP32's USB ports face an opening in the front wall, and the encoder knob is beside it.
- **Deck cables** plug into three GX16 panel sockets in the left wall, in front of the barrier. From front to back: take-up motor (GX16-4), supply motor (GX16-4), sensors (GX16-8). The deck has permanent cable tails ending in matching plugs.

Assembly:
1. Fit the heat-set inserts: 4 in the corner pillars, 4 in the stripboard standoffs, 2 in the buck converter standoffs, 2 in the flex clamp cradle.
2. Fit the PSU with 3 × M3×6 up through the floor, then stick the rubber feet on the corners. Check the screws don't reach the PSU's circuit board: they go 2 mm into it.
3. Feed the flex in through the back wall, clamp it with the saddle, and wire L, N and earth (see `electronics/WIRING.md`). Every mains wire must stay behind the barrier.
4. Fit the buck converter (OUT end towards the front) and the stripboard (USB end of the ESP32 towards the front) with M3×8.
5. Fit the encoder through the front wall with its nut, and the three GX16 sockets through the left wall with their back nuts (flange outside). Then wire up and fit the lid with 4 × M3×8.

Vents: slots beside and behind the PSU, and in the lid over the drivers. There are none over the PSU, so nothing dropped on the lid can fall into its mains side.

**Status light:** a 6 mm window in the lid sits directly over the ESP32's RGB LED, so you can see the machine's state from above ([colours](firmware/README.md#controls)).

**Barrier position:** it sits halfway between the PSU's earth and V− screws, measured at 36.0 and 45.4 mm from the PSU's L-end edge (`psu_term_v` in `params.scad`). The ESP32 board is 63.65 mm long including its antenna, which leaves about 11 mm between its antenna end and the PSU.

**Unplug it before taking the lid off.**

### Electronic parts list

| Part | Qty | Notes |
|---|---|---|
| ESP32-S3-DevKitC-1 N8R2 | 1 | Pin rows 10 holes apart. Some versions are 9 |
| TMC2209 driver board | 2 | With heatsinks |
| NEMA 17 stepper, 1.68 A, about 40 mm long | 2 | SL42STH40-1684A used here |
| 24 V power supply, 2.5 A (60 W) | 1 | Open-frame here. An enclosed one is safer |
| LM2596 buck converter | 1 | Set to 5.0 V **before** connecting it |
| AS5600 board with magnet | 1 | The magnet must be magnetised across its diameter |
| KY-040 rotary encoder with knob | 1 | |
| 5 mm infrared LED, 940 nm | 1 | |
| SFH 309 FA phototransistor | 2 | |
| Capacitor, 100 µF 35 V | 2 | |
| Resistors | 7 | 100 Ω, 1 k, 10 k, 2 × 4.7 k, 2 × 47 k |
| GX16-4 plug and socket | 2 | Motors |
| GX16-8 plug and socket | 1 | Sensors |
| Stripboard, 24 strips × 41 holes | 1 | |
| Female and male headers, screw terminal, wire, Cat6 offcut | | |
| PEC pads | | For wiping photographic film |

### Exact parts used

These are the AliExpress listings the first machine was built from. **Many listings sell several different parts as "colours" or options, so choose the one named here,** not the one that's selected when the page opens.

| Part | Choose | Watch out for |
|---|---|---|
| [ESP32-S3 board](https://www.aliexpress.com/item/1005013033169318.html) | **N8R2**, with or without the header soldered | **Not N16R8**, even though that's the one in the main picture. On those, GPIO 35–37 are used by the board's own memory, and this wiring uses them for the knob |
| [TMC2209 drivers](https://www.aliexpress.com/item/1005005260961560.html) | **TMC2209**, 2 of them | **The page opens with TMC2208 selected.** Neither that nor the ATD5833 will work here. The ones used are marked R110, with pins already soldered |
| [AS5600 angle sensor](https://www.aliexpress.com/item/1005006349632569.html) | 1 pc | The right kind of magnet came with it, so check that yours includes one. The bracket fits a 23.1 × 23.5 mm board |
| [KY-040 knob](https://www.aliexpress.com/item/1005008796691020.html) | 1 pc | It has to have a threaded collar, to fix it to the box |
| [LM2596 converter](https://www.aliexpress.com/item/1005010610821817.html) | 1 pc | Set it to 5.0 V before connecting anything |
| [GX16 connectors](https://www.aliexpress.com/item/1005005371388027.html) | **Full set, Fixed**: 2 × **4P** and 1 × **8P** | "Male" and "Female" are only half of a pair each. "Docking mobile" joins two cables and won't fit the box |
| [SFH 309 FA light sensors](https://www.aliexpress.com/item/1005007820789108.html) | Pack of 5 | 2 needed |
| [5 mm infrared LED](https://www.aliexpress.com/item/1005001469862476.html) | Pack of 20 | 1 needed. 940 nm |
| [M3 screw kit](https://www.aliexpress.com/item/1005012725156023.html) | Only one option | 710 pieces, button heads. Has enough of every M3 screw, nut and washer listed above |
| [623ZZ bearings](https://www.aliexpress.com/item/1005008470841462.html) | **623ZZ**, ABEC-7, 10 pcs | The page opens on a different size. 10 is exactly enough, so there are no spares if you damage one pressing it in |
| [Arm spring](https://www.aliexpress.com/item/1005005376946963.html) | **20 mm long, 0.4 mm wire, 4 mm outside** | The length includes the hooks. This one is slightly too long: the arm rests a little short of its stop, which works. Wire thickness changes the pull a lot, so don't swap it |

**Parts that didn't come from AliExpress:**
- **Motors:** SL42STH40-1684A, salvaged from an old 3D printer. Most NEMA 17 motors about 40 mm long with a 5 mm D-shaped shaft should suit. Measure yours, and check its current rating ([docs/ADAPTING.md](docs/ADAPTING.md)).
- **Heat-set inserts:** left over from another project. They're M3, 5 mm long and 4.2 mm across. For another size, change `insert_d` and `insert_h` in `params.scad`.
- **PEC pads:** bought locally. Try photography shops.

**24 V power supply:** its AliExpress listing has been taken down. The option used was **100–240 V in, 24 V 2.5 A (60 W) out**. It's an open-frame supply with screw terminals and a perforated metal cover, 110.6 × 77.9 × 36.3 mm. The box is built around that size and its screw holes, so for a different one, change the `psu_...` values in `params.scad`. An enclosed supply with its own plug is safer, and avoids the mains wiring.

Listings change, and sellers swap parts without saying so. **Measure what arrives** before printing anything that holds it, and see [docs/ADAPTING.md](docs/ADAPTING.md) if it's different. These are ordinary links, and nobody earns anything from them.

## What still needs work
- **Cassette hold-down:** the shell doesn't sit flat by itself, so it needs a stiff board with a weight in the middle.
- **Roller alignment** is done by hand, and only suits running forwards.
- **Cleaning fluid:** none is known to be safe.
- **Stalled motors** aren't detected.

[docs/IMPROVEMENTS.md](docs/IMPROVEMENTS.md) has ideas for each of these.

## Safety
Treat mouldy tapes as a spore hazard. Wear a P2/N95 mask and gloves, work in a ventilated area, and bag used PEC pads straight away. Wipe the deck and rollers with IPA between tapes, with the power off.

Isopropyl alcohol and its vapour catch fire easily. Never spray it at or near the machine, especially while it's powered: the mist can reach the 24 V supply. Keep a window open, keep flames and heaters away, and put the bottle away before switching on.

## Licence
Copyright © 2026 netd.

[GNU General Public License, version 3](LICENSE). You can use, change, share and sell this, but if you pass on a version of it, changed or not, you have to pass on its source files under the same licence. That covers the firmware, the printable parts, the board layout and the documents. It comes with no warranty.
