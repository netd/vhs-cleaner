# Adapting it to your parts

You probably won't have exactly the same parts. This says what to measure, what to change, and what to check afterwards. It's written for you and for an AI assistant helping you.

**If you're using an AI,** open it in this folder so that it can read the files. [`AGENTS.md`](../AGENTS.md) tells it how to work on this project. A good first message:

> Read AGENTS.md, docs/DESIGN.md and docs/ADAPTING.md. I want to build this with the parts I have. Ask me for the measurements you need, one group at a time, and tell me what has to change before I print or buy anything.

**Measure your actual parts** with calipers. Product listings are often wrong, and things sold under the same name vary.

## Order to do it in
1. List what you have and compare it with the tables below.
2. Measure everything that differs, and change `params.scad` or `config.h`.
3. Print `hub_gauge` and `fit_test` and try them with a real cassette.
4. Render every part and fix any `assert` messages. They catch parts that don't meet.
5. Print one roller and check that the bearings press in.
6. Only then print the big parts.

## Mechanical parts
All of these are in `params.scad`.

| If this differs | Change | Then check |
|---|---|---|
| Printer bed under 220 mm | `bed` | The deck splits in two. The join must be flat, as it's under the tape path |
| Bearings (623ZZ: 3 × 10 × 4) | `brg_id`, `brg_od`, `brg_w`, `brg_inner_ring_d` | Roller size follows, and so does the tape path. Check the wrap on the pads. Axle holes, seats and bolts are M3 throughout, so a different bore needs changes in `tape_cleaner.scad` too |
| How tightly things press in | `press`, `insert_d`, `clr` | Print one roller or leg first |
| Motors | `nema_len`, `nema_boss_h`, `nema_shaft_len`, `nema_flat`, `nema_flat_len` | `leg_h` has to clear the motor. The set screw has to land on the flat |
| Motor screws | `motor_drop` | About 3.7 mm of thread should go into the motor. Too long can damage it |
| Magnet (4 × 2 mm) | `magnet_d`, `magnet_h` | It must be magnetised **across its diameter**, not through its thickness. Most ordinary disc magnets are the wrong kind and won't work |
| AS5600 board | `as_board`, `as_hole_sp`, `as_board_t` | Chip centred under the pivot, 0.5–3 mm from the magnet |
| Spring | `spring_body`, `spring_loop_id`, `spring_wire` | The arm should return by itself to the same place each time. A stiffer spring pulls harder on the tape for the same angle |
| IR lamp or light sensors | `sensor_d`, and the bore sizes in `lamp_led_bore()` | They must use the same wavelength (940 nm here) |
| Hub fit | `spindle_d`, `hub_gap_w` | From the `hub_gauge` print |
| Cassette size | The `cas_...` values | They're from the VHS standard, so don't change them for VHS. Betamax, Video8 and VHS-C need a new deck layout |

**Don't swap bearings for plain bushes** without testing. Drag adds up across the rollers.

## Electronics
In `firmware/tape_cleaner/config.h`, unless it says otherwise.

| If this differs | Change | Watch out for |
|---|---|---|
| ESP32 board | Pin numbers, and the layout in `electronics/stripboard.py` | Pin rows are 10 holes apart on the board used here, and 9 on some others. **On boards with R8 memory (such as N16R8), GPIO 35, 36 and 37 aren't free,** so the knob has to move to other pins. Avoid pins used for start-up, USB or memory. Light sensors need pins on ADC1, as ADC2 doesn't work with Wi-Fi |
| A different flash or memory type | Board settings when compiling | If settings don't save, try Flash Mode DIO |
| TMC2209 board | `R_SENSE` | Read the two small resistors near the chip: **R110 is 0.11 Ω**, R150 is 0.15, R220 is 0.22. If it's wrong, so is every current. Also check which pin is the serial one (PDN_UART): on some boards it's pin 4, as here, and on others it's pin 6 |
| A different driver chip (A4988, DRV8825, TMC2208) | `motion.cpp` | This firmware sets the current and turns off one reel over the serial wire. **Without that it can't do either.** A TMC2208 can't share the wire, as it has no address |
| Motor current rating | `WIND_CURRENT_MAX` | The firmware uses RMS and most motors are sold by peak. Divide peak by 1.41: 1.68 A peak is about 1.19 A. Don't go above it, and check the motors' temperature |
| Steps per turn (0.9° motors) | `STEPS_PER_REV` | 400 steps, not 200. Check that `MAX_STEP_HZ` still allows enough speed |
| Lamp or sensor | `endmv` setting | Measure brown tape and clear leader, then set about halfway |
| Supply voltage | The driver, capacitors and buck converter must all be rated for it | The capacitors here are 35 V, which suits 24 V |
| PSU, buck converter or knob size | `psu_...`, `buck_...`, `ky_...` in `params.scad` | Check where the earth and V− terminals are, as the mains barrier sits between them |

After changing `stripboard.py`, run it: it stops if anything is joined wrongly. Then check the real board with a meter.

## Mains
The enclosure has an open-frame supply wired straight to mains. **If you aren't experienced with that, use a ready-made, enclosed 24 V supply** with a plug of its own, and leave the mains side of the box out. Nothing else in the design depends on it. An AI can't check your wiring for you, so have someone qualified look at it.

## Settings you'll need to find for yourself
These depend on how your machine turned out. The defaults are only starting points.

| Setting | How to find it |
|---|---|
| `cal slack`, `cal push` | [Firmware guide, first-time setup](../firmware/README.md#first-time-setup-in-build-order) |
| `invs`, `invt` | `jog` each motor and see which way it turns |
| `endmv` | Read brown tape and clear leader with `watch` |
| `deflect` | Start at 15 |
| Roller height and lean | [README, Setting roller height](../README.md#setting-roller-height) |

## Before you trust it with a tape you care about
Use a tape that doesn't matter, and check all of these:

- [ ] The arm moves freely, and its angle returns to about 0 when you let go.
- [ ] Both sensors read near 0 with brown tape and well above `endmv` with clear leader.
- [ ] STOP works from the knob and from the phone.
- [ ] Tape stays flat at every roller at 0.1 m/s, and then at your chosen speed.
- [ ] A whole pass stops by itself at the end.
- [ ] The tape is still flat across its width afterwards.
- [ ] It plays normally in a VCR.
