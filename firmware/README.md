# Controller firmware

An Arduino sketch for the ESP32-S3-DevKitC-1. It compiles with ESP32 Arduino core 3.3.12 and these libraries:

| Library | Version tested |
|---|---|
| FastAccelStepper (gin66) | 2.0.1 |
| TMCStepper (teemuatlut) | 0.7.3 |
| ESP32Encoder (madhephaestus) | 5.0.0 |

## Flashing
1. In Arduino IDE 2, open `tape_cleaner/tape_cleaner.ino`.
2. Set the board to **ESP32S3 Dev Module** and **USB CDC On Boot** to **Enabled**, and **Flash Mode** to **DIO 80MHz**. With the default QIO mode, the board used here runs but can't read back its saved settings.
3. Plug the USB cable into the port labelled **USB**, not the one labelled UART, and upload.
4. Open the Serial Monitor at 115200 baud, with "Both NL & CR" line endings, and type `help`.

Command line instead:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=dio tape_cleaner
```

```bash
arduino-cli upload -p COM5 --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashMode=dio tape_cleaner
```

Replace `COM5` with the board's port.

## Controls
| Control | Action |
|---|---|
| Turn knob | Cleaning speed, 0.10–0.50 m/s in 0.05 steps |
| Press while running | Stop |
| Press when stopped | Confirm what was chosen on the phone page. Otherwise it does nothing. |

The board's RGB LED shows the state:

| Colour | State |
|---|---|
| Dim green | Idle |
| Yellow | Taking up slack |
| Blue | Cleaning |
| Cyan | Rewinding or winding |
| Flashing white | Waiting for you to press the knob |
| Orange | Stopping |
| Flashing red | Fault (the console says why) |

## Phone page
**First time:**
1. On your phone, join the Wi-Fi called **Tape Cleaner**. The password is `change-this-password`, unless you set your own before flashing. Do that by making a file called `tape_cleaner/secrets.h` containing `#define MY_AP_PASSWORD "your password"` (8 characters or more). Git ignores that file.
2. Open `http://192.168.4.1`. The phone may open it for you, or warn that this Wi-Fi has no internet: stay connected.
3. On the **Wi-Fi** tab, enter your own network's name and password. It has to be 2.4 GHz. The password is stored on the board, unencrypted.
4. Put your phone back on your own Wi-Fi and open `http://tapecleaner.local`. If that doesn't work, the console command `wifi` prints the address.

If the machine can't find your Wi-Fi, its own comes back after about 15 seconds.

**Starting:** choose on the phone, then press the knob on the machine within a minute. Nothing moves until you do.

**Stopping:** the STOP button on the page or a press of the knob. Losing the Wi-Fi doesn't stop a run, so stay within reach of the knob. The 24 V switch is the emergency stop.

Anyone on your Wi-Fi can open the page, stop a run and change settings, but can't start anything or replace the firmware without pressing the knob.

**Updating the firmware:** on the **Settings** tab, choose the `tape_cleaner.ino.bin` made by *Sketch → Export Compiled Binary* (not the `merged` or `bootloader` one).

To change the page, edit `tape_cleaner/page.html`, then run `python make_page.py`.

## First-time setup (in build order)
**Before plugging in USB, unplug the 5 V lead from P3** with the 24 V off. The ESP32 must not be powered from both. Reconnect it only once USB is unplugged.

1. **ESP32 only:** type `status`. The AS5600 shows "no sensor" until it's connected.
2. **Sensors:** type `watch` for a live readout. Type `watch` again to stop it.
   - **Tension arm:** the status should read `ok`. If it says the magnet is too close or too far, see [ASSEMBLY.md, step 9](../ASSEMBLY.md#9-as5600-angle-sensor) for which way to shim it.
   - **End sensors:** with no cassette, `end L/R` should read several hundred mV and show `CLEAR`. Hold brown tape in front of each sensor, and the value should drop close to 0. Then check clear leader too, as it can read much lower than no tape at all (301–459 mV on one tape). Set the threshold about halfway between brown tape and clear leader: `set endmv <value>`. The default is 220.
3. **Drivers:** with the 24 V supply on, type `drivers`. Both should report `ok, version 0x21`.
4. **Motor direction:** with no cassette, type `jog s 60` and then `jog t 60`. With "+ = tape forward":
   - The supply reel should turn so it would pay tape out.
   - The take-up reel should turn so it would wind tape in.

   If one is backwards, type `set invs 1` or `set invt 1`.
5. **Tension arm calibration**, with no tape threaded:
   1. Let the arm rest where the spring pulls it, and type `cal slack`.
   2. Push the tension roller inwards by hand (the way tape would push it), hold it, and type `cal push`.
6. Type `save`.

The arm now controls to `deflect` degrees (default 15°). To set tension in newtons instead, do the optional weight calibration:
- Tie a thread to the tension roller's axle.
- Run the thread off the edge of the bench in the direction the tape would push the roller.
- Hang a known weight from it (start with about 50 g).
- Type `cal weight 50`, then `set tension 0.5`, then `save`.

## Cleaning a tape
1. **Start with a fully rewound tape.** On the phone page choose **Wind on 20 turns** and press the knob (or type `wind t 60 0 20`). That gets past the clear leader, so there's brown tape to thread.
2. **Turn the 24 V off and thread the tape:** supply exit → G1 → tension roller → far side of pad A → near side of pad B → G3 → G2 → take-up exit. Leave it slack: the machine takes that up itself.
3. **Use the pads dry.** Don't put alcohol on them for now. The first tape cleaned with 99% isopropyl alcohol came out curled across its whole width, like a tube, even where it ran at only 0.25 m/s, and a VCR refused to rewind it. The same tape had been through a full dry pass at 0.5 m/s beforehand and still played normally, and a later tape cleaned dry stayed flat too. The cause isn't proven, so test any fluid on a cut strip of the same kind of tape first and leave it a day.
4. **Turn the 24 V on**, choose **Clean** and press the knob (or type `run`). It takes up the slack, runs slowly for about 2.5 s while it measures the reels, then ramps up to the set speed.
5. **Watch the tape and pads as it runs.** The tape should stay flat across its width and at every roller. Press the knob to pause, for example to move the pads round to a clean patch, and start again from the same place.
6. **It stops by itself at the clear leader.** The top speed is 0.5 m/s. At 1.0 a tape ran out before the machine could stop.
7. **Rewind it round the two front rollers only** (next section). A cleaned tape can also be rewound in a VCR. Never put a mouldy one in a VCR before cleaning it.

**Clean forwards only.** On the first machine, rewinding through the rollers curled the tape at the tension roller, because the small roller tilts that keep it flat going forwards work the other way round in reverse. Leave `autorewind` at 0. When the pass ends, move the tape to the two front rollers and rewind it with `wind s` or **Wind back to the start**. That also keeps clean tape off the dirty pads.

## Winding a tape
**For a long wind, run the tape round the two front rollers:** supply exit → G1 → straight across → G2 → take-up exit, on the outer side of both. Skip the tension roller, the pads and G3. Left inside the shell, the tape turns sharply at the front corners, and two different tapes stalled near the end of a rewind that way. The same kind of rewind round the front rollers went from end to end and stopped by itself. Wedge the door open and leave the sensors uncovered, or it can't see the end.

`run` and `rewind` need the tape round the tension arm. To wind a tape that isn't on the arm, use `wind s` (rewind onto the supply reel) or `wind t` (onto the take-up reel), with an optional speed: `wind s 150`. One reel pulls gently and the other turns freely. It pulls harder and slows down as the reel fills. If you start partway through a tape, add roughly how many turns are already on the pulling reel (a full two-hour reel is about 1,500), or it may stall: `wind s 60 1300`. On the phone page, use **Carry on winding back** or **Carry on winding on** for that. A fourth number stops it after that many turns: `wind t 60 0 20` winds a rewound tape past its clear leader. It stops at the clear leader, or when you type `stop` or press the knob.

## Faults
| Message | Likely cause |
|---|---|
| tension too high | Tape snagged, tape stuck to itself, or the end of the tape pulled tight against the hub. |
| tape went slack | Tape broke or slipped off a roller. |
| could not take up slack | Tape not threaded, the supply reel's brake isn't released, or a motor isn't turning. |
| too much light on the left/right end sensor | Room light is swamping the sensor, so it couldn't see the end of the tape. Shade the back, outer side and top of that tower, or move the machine away from daylight and halogen lamps. With no cassette on the deck, this is normal in a lit room. |
| a motor driver isn't answering | The 24 V is off, or a driver has come loose. |
| a motor driver lost power | The 24 V dropped out during a run. |
| a motor driver overheated or has a short circuit | Switch off the 24 V, let it cool, then check the motor plugs and the airflow. |
| tension sensor lost | AS5600 wiring or magnet. |

## Tuning
- `kp` / `ki`: the tension loop. Increase `kp` if tension wanders; reduce it if the arm oscillates.
- `hub` / `full`: the empty-hub and full-reel radii in mm, used only to estimate tape speed and length. Tension doesn't depend on them.
  - The defaults (13 / 45) suit long tapes (E-180, E-240) to within a few percent.
  - On short tapes the shown speed reads high, so the tape actually runs slower than set.
  - For accurate speed on one particular tape, set `full` to its full-pack radius.
