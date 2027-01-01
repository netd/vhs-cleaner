# Guide for AI assistants

This is a 3D-printed machine that cleans VHS tape inside its cassette: OpenSCAD parts, ESP32-S3 firmware and a stripboard controller. The person you're helping is probably adapting it to parts they already have.

**Read first:** [docs/DESIGN.md](docs/DESIGN.md) for why things are as they are, and [docs/ADAPTING.md](docs/ADAPTING.md) for what to change. Look in [docs/IMPROVEMENTS.md](docs/IMPROVEMENTS.md) before inventing a fix.

## Files
| File | What it is |
|---|---|
| `params.scad` | Every dimension. Change sizes here |
| `tape_cleaner.scad` | The parts. `part` picks one |
| `render.ps1` | Makes the STL files and previews (Windows) |
| `electronics/stripboard.py` | Board layout and checker. Writes `stripboard.svg` and `netlist.md`, so don't edit those |
| `firmware/tape_cleaner/config.h` | Pins and fixed values |
| `firmware/tape_cleaner/settings.h` | Defaults for settings that are saved on the board |
| `firmware/tape_cleaner/transport.cpp` | Cleaning: speed, tension and stopping |
| `firmware/tape_cleaner/wind.cpp` | Winding without the tension arm |
| `firmware/tape_cleaner/motion.cpp` | Motors and drivers |
| `firmware/tape_cleaner/page.html` | The phone page. Run `firmware/make_page.py` after changing it. Don't edit `page.h` |

## Checks
Run the ones that cover what you changed:

```bash
openscad -o roller.stl -D 'part="roller"' tape_cleaner.scad
```

```bash
python electronics/stripboard.py
```

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=dio firmware/tape_cleaner
```

Changing a value in `params.scad` can affect parts you weren't thinking about, so render all of them and look for `ERROR`, `WARNING` and failed asserts. None of these checks prove that the tape runs properly. Only the machine does.

## How to work with the person
- **Don't guess at parts.** Ask for a measurement, a photo or the markings. Most of the wasted time on the first machine came from assumptions about screw lengths, pin orders, connector gender and which way up something was.
- **Say what you know and what you're assuming.** Calculated isn't tested.
- **Describe directions from where they're standing,** and say which way the cassette faces. Left is the supply reel, when the door faces away from you.
- **Check that it can be assembled.** Parts can't pass through each other, and a screwdriver has to reach the screw.
- **Prefer fixes that don't need reprinting** the deck or enclosure. Those take many hours.
- **Change one thing at a time** when tuning, and ask what they saw.
- **Believe what they see over what the sensors say.** A stuck arm gives a perfectly steady reading, and a stalled motor still counts turns.

## Safety rules
1. **Mains:** don't talk someone through mains wiring they aren't qualified for. Suggest an enclosed supply.
2. **Never plug or unplug motors or drivers with the 24 V on.** It destroys drivers.
3. **Never connect USB and the 5 V lead (P3) at the same time.**
4. **Set the buck converter to 5.0 V before** connecting the ESP32.
5. **Say what's about to move before it moves,** and wait for the person to say they're ready.
6. **Turn the 24 V off** before threading tape or flashing firmware.
7. **Keep the knob press.** Don't add a way to start the motors remotely.
8. **No flammable liquid** on or near the machine when it's powered.
9. **Mould is a health hazard.** See the safety notes in the [README](README.md#safety).

## Things that catch people out
- **Opening the serial port can restart the board.** That stops a run and loses unsaved settings. While it's running, read `http://tapecleaner.local/api/status` instead.
- **Reels can't be turned by hand.** There's always slack at the start, and the machine takes it up.
- **Clean forwards only.** Backwards curls the tape.
- **Changing `Settings`** in `settings.h` means its `version` has to go up, or old saved data could be misread.
- **The drivers forget their setup when the 24 V goes off.** `motion.cpp` sets them up again.
- **The cassette needs weight on it, and the door needs to be wedged open.** Otherwise it winds badly or can't see the end.
- **Don't suggest alcohol as known to be safe.** It's suspected of ruining a tape.

## When you change something
Update the documents that describe it, and put the reason in `docs/DESIGN.md`. If something was tried and failed, write that down too. Never commit `secrets.h`.
