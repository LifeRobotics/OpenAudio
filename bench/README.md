# Bench tests

Throwaway sketches that answer open questions before the design is fixed. They
are not product firmware.

`blink`, `mp3_timing` and `nfc_two_tags` run on an Arduino UNO R3. `controller_check` runs on
the Thing Plus ESP32. The settings are in [platformio.ini](../platformio.ini).

## Running a test

In VS Code, pick the test's environment in the PlatformIO toolbar, then use
Upload and Serial Monitor. Or, in a PlatformIO terminal:

```
pio run -e mp3_timing -t upload
pio device monitor -e mp3_timing
```

Send single letters in the monitor to run the test.

## blink: set-up check

Run this first, with only the USB cable connected. The UNO's onboard LED should flash
twice a second, and the serial monitor should count the seconds.

## mp3_timing: playback board speed and track count (OQ-040, OQ-050)

**Wiring:** the owner's shield has no headers fitted, so solder five wires to it, about
100 mm long, that can be unplugged at the controller end. Unplug USB before changing
any wiring.

| Shield | UNO | Purpose |
|--------|-----|---------|
| 5V | 5V | Power |
| GND | GND | Ground |
| D8 | D8 | Data from the MP3 chip |
| D9 | D9 | Commands to the MP3 chip |
| D4 | D4 | BUSY, high while playing |

- Connect each wire to the pin with the same name. Do not cross D8 and D9.
- Leave the shield's other pins and its USB-C socket unconnected.
- Straight wires are fine at this length and speed (9600 baud). Do not twist D8 and
  D9 together. Keep GND alongside them, and keep them away from the audio wires.
- Before turning on, check that 5V and GND are not shorted or swapped.
- **Do not move these wires to the Thing Plus until R4 has been removed and D9
  checked (DD-024).** Its pins are in [architecture.md](../docs/architecture.md)
  section 4.

**SD card and sound:** put `0001.mp3` and `0002.mp3` in the top folder of the SD card,
each at least 10 s long, with sound from the very start. Connect headphones or an
amplifier to the 3.5 mm socket, at low volume. Do not wear headphones for the first
run, in case it is loud.

For the count test, also add two folders with different numbers of tracks:

- `01`, holding `001.mp3`, `002.mp3` and `003.mp3`
- `02`, holding `001.mp3` and `002.mp3`

There must be no folder `97`. Run this test before removing R4 from the shield
(DD-024), and again on the UNO afterwards, to check that nothing has changed.

**Run:** send `t`. It measures start, pause, resume, track change and stop,
20 times each. Then send `c` for the count test, which should be silent.

**Look for, with `t`:** a maximum under 500 ms, ideally under 200 ms (FR-062). The times
use the board's BUSY signal, not the sound. Also check by ear that:

- sound starts and stops with no obvious extra delay
- resume (`p`, then `r`) continues from the same place (FR-076)
- there are no loud clicks

**Look for, with `c`:** copy all of its output into the results. It answers:

- Is the count 3 for folder 1 and 2 for folder 2? The reply is in hexadecimal.
- Is the count still right after a stop?
- What happens for the missing track and the missing folder? Ideally, nothing starts.

## nfc_two_tags: card and token together (OQ-030)

**Set up:** set the switch on the NFC module to I2C, then connect it:

| NFC module | UNO |
|------------|-----|
| VCC | 5V |
| GND | GND |
| D/T (SDA) | A4 |
| C/R (SCL) | A5 |

The MP3 shield is not needed. IRQ is not used.

**Run:** send `t` for 20 trials in each of these cases:

1. A token alone.
2. A card alone.
3. The token in place, with the card added where it would sit in the player.
4. As 3, with the card at several distances and offsets.
5. As 3 and 4, with other token types.

**Look for:** in cases 3 to 5, the card's ID should be read in all 20 trials.
Note the positions where it is not.

## controller_check: Thing Plus memory (DD-017)

**Set up:** connect only the USB cable. **Do not connect the MP3 shield to this
board until R4 has been removed and D9 checked (DD-024).** Until then, the shield's
serial input is pulled up to about 5 V, and the ESP32's limit is 3.6 V.

**Run:** open the monitor and check the flash size. Send `w` to write a file, then
press the board's reset button. Then upload the sketch again.

**Look for:** 16 MB of flash fitted, and the same file text after both the reset and
the upload.

## Results

Record results here, with the date and the parts used.

| Date | Test | Set-up | Result |
|------|------|--------|--------|
| 2026-12-29 | `blink` | UNO R3, USB only | Pass |

## Sources

- Shield pins and signal levels: SparkFun shield schematic v11, dated 2025-01-17,
  in the [hardware repository](https://github.com/sparkfun/SparkFun_Serial_MP3_Player_Shield-MY1690X).
  It has a level shifter on the line from the UNO to the MY1690X. The hookup
  guide contradicts itself on D4 and D5; the schematic has BUSY on D4 and card
  detect on D5.
- NFC supply, 3.3 to 5.5 V, and pin names: [DFRobot wiki](https://wiki.dfrobot.com/dfr0231-h/).
  It shows the module connected to an UNO R3 over I2C.
- UNO I2C pins, A4 and A5: the same shield schematic.
