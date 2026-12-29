# OpenAudio Architecture

**Status:** Proposals accepted by the owner on 2026-12-29. Version 1 only. The token
mechanism is still to be designed.

**Last updated:** 2026-12-29

How version 1 is divided into modules, and how they connect. Requirements are in
[functional-spec.md](functional-spec.md), and accepted decisions are in
[decisions.md](decisions.md).

## 1. Main decisions

| Decision | Reason | Log |
|----------|--------|-----|
| Thing Plus ESP32 as the main controller | Room for the tag list file, and Bluetooth for later | DD-017 |
| I2C input/output expander for buttons and lights | About 24 signals are needed, and the Thing Plus has 21 pins | DD-018 |
| A knob for the child's volume | Its position shows the setting without a screen | DD-019 |
| Speaker mute switch at the amplifier's input | It handles only a small signal | DD-020 |
| Folder 99 for radio songs, 98 for system sounds | The player finds files by folder and track number | DD-021 |
| Tokens and cards placed by hand in the proof of concept | The mechanism is not designed yet | DD-022 |

## 2. Overview

```mermaid
flowchart LR
  subgraph Outside[Outside the enclosure]
    TOK[Token cue]
    CARD[Card slot]
  end
  UI[Buttons, volume, mode switch, lights] <--> CTRL[Controller]
  MECH[Token mechanism] <--> CTRL
  MECH --> TOK
  TOK -.tag.-> NFC[NFC reader]
  CARD -.tag.-> NFC
  CARD --> SENSE[Card sensor] --> CTRL
  NFC <-->|I2C| CTRL
  CTRL <-->|serial| MP3[MP3 player and SD card]
  MP3 -->|line level| LINE[RCA line output]
  MP3 -->|line level| MUTE[Speaker mute switch]
  MUTE --> AMP[Amplifier with adult volume knob]
  AMP --> SPK[Speakers]
  PC[Adult's PC] <-->|USB| CTRL
```

The controller makes every decision. The MP3 player only plays the file it is told
to. The adult maximum volume is the amplifier's own knob, so it works even if the
software fails (DD-005).

## 3. Hardware modules

Each module gets its own sheet in the KiCad schematic and can be tested alone
(DD-001).

| Module | Contains | Proven alone by |
|--------|----------|-----------------|
| Power | Battery board, 5 V step-down, main switch, fuse | Voltages at no load and full load; VT-020, VT-031 |
| Controller | Thing Plus, USB connection | `bench/controller_check` |
| Audio | MP3 shield, line output, mute switch, amplifier, speakers | `bench/mp3_timing`, then listening tests |
| NFC | NFC reader, card sensor | `bench/nfc_two_tags`, then through the case wall |
| Controls and lights | Buttons, volume knob, mode switch, expander, lights | Each press is shown in the serial monitor, and each light works |
| Token mechanism | Motor or servo, position and token sensors | Moves 3 tokens past the reader, 10 times. Not in the proof of concept (section 3.4) |

### 3.1 Power

```mermaid
flowchart LR
  PSU[Plug-in supply] --> BAT[Battery board and cells]
  BAT -->|+12V| AMP[Amplifier]
  BAT -->|+12V| BUCK[5 V step-down]
  BUCK -->|+5V| MP3[MP3 shield]
  BUCK -->|+5V| CTRL[Controller]
  BUCK -->|+5V| MECH[Token mechanism]
  CTRL -->|+3V3| NFC[NFC reader]
  CTRL -->|+3V3| IO[Expander and lights]
```

This follows DD-004. If the battery board without a 12 V output is chosen
(OQ-023), `+12V` becomes the battery voltage and the step-down must accept it.

- **USB and battery together:** the Thing Plus joins its USB supply directly to its
  `V_USB` pin. Feeding that pin from `+5V` while a PC is connected ties the two
  supplies together, so add a diode or a power switch in the `+5V` feed.
- **Lithium battery socket:** leave the one on the Thing Plus unused.
- **Current:** no current budget yet. It needs the mechanism's motor, and the 3.3 V
  regulator's limit must be checked against its datasheet.
- **Motor noise:** give the mechanism its own `+5V` wiring from the step-down, so
  that it does not disturb the audio or the controller.

### 3.2 Audio

- Split the player's left and right outputs into two paths: straight to the RCA
  sockets, and through the mute switch to the amplifier (DD-011, FR-065, FR-068).
- The child's volume is set in the MP3 player, so it also changes the line output.
  The adult knob does not (DD-011).
- The player's manual advises joining grounds at one point near the amplifier. This
  also reduces the risk of hum.
- **To test:** whether the amplifier selects its AUX input at power-on, and whether
  its Bluetooth stays open to any phone nearby (OQ-046).

### 3.3 NFC and card sensor

- One reader sees both the card and the token (FR-045). The card sensor, not the
  reader, detects a card arriving or leaving (FR-047).
- Finding the token's tag does not mean the card is absent. When a card is in
  place, the software reads up to two tags and uses the one linked as a card.

If the two-tag bench test fails (OQ-030), the fallbacks are, in order:

1. Change the positions, so that the card sits closer to the reader than the token.
2. Have the mechanism draw the token back while a card is in place, then return it.
   This keeps FR-053, but makes the mechanism harder.
3. Add a second reader for cards, at about AUD 50.70. Both would have the same I2C
   address, so one would have to use its serial connection.

### 3.4 Proof of concept without the mechanism

The tester places tokens and cards by hand (DD-022). Only the Cue and Card slot
software modules differ, each with a manual version:

- **Load next token:** wait until the old token is taken away and a token is placed
  on the reader. Pressing stop ends the wait.
- **Eject token:** ask for it to be taken away, in the serial monitor.
- **Card in or out:** decided by whether the reader can see a card's tag, because
  there is no card slot or sensor yet.

This proves everything except the mechanism and the card sensor. FR-039, FR-064 and
FR-070 (VT-003 and VT-012) have to wait for the mechanism, and FR-047 needs the real
sensor. The two-tag test still matters now, because its result affects the
mechanism's design (section 3.3).

## 4. Signals

Use these names as net labels in KiCad. Directions are from the controller's side.
Pin numbers are for the Thing Plus, and are unproven until tested on the bench.

| Net | Direction | Pin | Purpose |
|-----|-----------|-----|---------|
| `MP3_RX` | Out | GPIO17 | Commands to the player, shield D9. **Remove R4 from the shield first, see below** |
| `MP3_TX` | In | GPIO16 | Replies from the player, shield D8 |
| `MP3_BUSY` | In | GPIO27 | High while playing, shield D4 |
| `I2C_SDA` | Both | GPIO23 | NFC reader and expander |
| `I2C_SCL` | Out | GPIO22 | NFC reader and expander |
| `IO_INT` | In | GPIO36 | Expander `INT`: an input changed, low = active |
| `CARD_PRESENT` | In | GPIO39 | Card sensor |
| `VOL_CHILD` | In, analogue | GPIO34 | Volume knob, 0 to 3.3 V |
| `MECH_1` to `MECH_4` | TBD | GPIO25, 26, 32, 33 | Reserved for the mechanism. Leave unconnected for now |
| `BTN_PLAY`, `BTN_STOP`, `BTN_NEXT`, `BTN_PREV`, `BTN_LOOP1`, `BTN_LOOP`, `BTN_SLEEP` | In | Expander | Buttons, pressed = low |
| `MODE_RADIO` | In | Expander | Mode switch, Radio = low |
| `LED_CARD_OK`, `LED_CARD_ERR` | Out | Expander | Green and red card lights |
| `LED_LOOP1`, `LED_LOOP`, `LED_SLEEP` | Out | Expander | Show that loop or the timer is on (DD-009) |

Other nets:

| Net | Purpose |
|-----|---------|
| `+12V`, `+5V`, `+3V3`, `GND` | Supplies |
| `AUDIO_L`, `AUDIO_R`, `AUDIO_GND` | Player output, before the split |
| `AMP_IN_L`, `AMP_IN_R` | After the mute switch |
| `SPK_L+`, `SPK_L-`, `SPK_R+`, `SPK_R-` | Speakers. Do not join any of these to `GND` |

Expander channels (SX1509, DD-023):

| Channel | Net | Channel | Net |
|---------|-----|---------|-----|
| 0 | `BTN_PLAY` | 8 | `LED_CARD_OK` |
| 1 | `BTN_STOP` | 9 | `LED_CARD_ERR` |
| 2 | `BTN_NEXT` | 10 | `LED_LOOP1` |
| 3 | `BTN_PREV` | 11 | `LED_LOOP` |
| 4 | `BTN_LOOP1` | 12 | `LED_SLEEP` |
| 5 | `BTN_LOOP` | 13 | Spare |
| 6 | `BTN_SLEEP` | 14 | Spare |
| 7 | `MODE_RADIO` | 15 | Spare |

- Wire each button between its channel and `GND`. The expander's own pull-ups and
  debounce are used, so no other parts are needed.
- Wire each light from `+3V3`, through a resistor, to its channel. Each channel can
  sink up to 15 mA.

The two mode lights (FR-060) can be wired to a second pole of the mode switch, so
they need no controller pins.

### 4.1 Qwiic (I2C) connections

Provisional, as the owner expects to use Qwiic where possible:

- **NFC reader and expander: yes.** Both share the Thing Plus Qwiic socket, which is
  3.3 V, GPIO23 (SDA) and GPIO22 (SCL). The NFC module has a different 4-pin
  connector (PH2.0), so it needs an adapter cable, and its switch must be set to I2C.
  The SX1509 breakout has pin headers, so it needs one too.
- **Power the NFC module from `+3V3`, not `+5V`.** It pulls SDA and SCL up to its own
  supply, so at 5 V it would put 5 V on the ESP32's pins.
- **Addresses:** NFC reader 0x24, expander 0x3E by default. They do not clash.
- **MP3 shield: no.** Its Qwiic socket only connects to the shield's A4 and A5 header
  pins. The MY1690X chip is not on that bus, and accepts serial commands only. It
  needs `MP3_RX`, `MP3_TX`, `MP3_BUSY`, `+5V` and `GND` wired separately.
- **Pull-up resistors:** no extra ones are needed. The Thing Plus has none, but the NFC
  module and the SX1509 breakout each have a 10 kΩ pair.

### 4.2 Pin limits

- **`MP3_RX` can damage an ESP32.** The shield pulls this line up to its own
  supply, close to 5 V. An ESP32 input is rated to its supply plus 0.3 V, which is
  3.6 V. `MP3_TX` and `MP3_BUSY` are 3.3 V signals.
  - The shield's own level shifter (Q1) does not prevent this. It protects the MP3
    chip from a 5 V controller. Its 3.3 V side faces the chip, and its 5 V side faces
    pin D9, pulled up by R4.
  - For the prototype, remove R4 from the shield and leave Q1 in place (DD-024).
    Never bridge Q1 while R4 is fitted. Makers can fit a small level shifter between
    the ESP32 and D9 instead.
  - Before connecting the ESP32, power the shield and measure D9 to `GND`. It must be
    3.3 V or less.
- Leave the shield's card detect pin (D5) unconnected, because it is pulled up to
  the same supply.
- GPIO34, 36 and 39 are inputs only, with no internal pull-up. `CARD_PRESENT`
  needs its own pull-up resistor to `+3V3`. The SX1509 breakout already has one for
  `IO_INT`.
- Keep GPIO5, 12 and 15 free. The ESP32 reads them at start-up to set its boot
  options.
- Spare: GPIO4, 13 (also the on-board LED), 14, 18, 19 and 21.

## 5. Software

Proposed: C++ on the Arduino framework, built with PlatformIO, as for the bench
tests.

### 5.1 Modules

| Module | Job | Proven alone by |
|--------|-----|-----------------|
| Playback control | Decides what happens next (section 5.2). Touches no hardware directly | Tests on a PC with simulated events |
| Player | Play a folder and track, pause, resume, stop, set volume, report track ended | Bench sketch |
| Tag reader | Report the tags present | Bench sketch |
| Card slot | Report card in or out, ignoring sensor bounce | Serial monitor |
| Cue | Load next token, eject token, report cue empty | Mechanism on the bench |
| Controls | Report button presses, volume and mode | Serial monitor |
| Lights | Show a named state | Serial monitor |
| Sleep timer | Count down, extend, fade out | PC tests |
| Shuffle | Order the radio songs without repeats | PC tests |
| Tag list | Find the folder and track for a tag. Load and save the text file | PC tests, then on the controller |
| USB console | Show tag IDs, and show or replace the tag list | Serial monitor |

Playback control receives events from the other modules and sends them commands.
None of the others talk to each other. This lets each be tested alone, and lets
the player, reader or controller be replaced later.

Playback control, the sleep timer, shuffle and the tag list are written, in
`lib/openaudio_core`. Their tests are in `test/`.

### 5.2 Playback states

There are three sources: **Cue**, **Card** and **Radio**. The mode switch chooses
Cue or Radio, and a card overrides both while it is in place.

| State | Meaning |
|-------|---------|
| Waiting | Nothing playing. Waits for play |
| Loading | A token is being moved or read (Cue only) |
| Playing | Sound is playing |
| Paused | Sound is held at its position |

| Event | From | Action | Next state |
|-------|------|--------|-----------|
| Play | Waiting, Cue, token at reader | Play it from the beginning (FR-053, FR-077) | Playing |
| Play | Waiting, Cue, no token at reader | Load the next token | Loading |
| Play | Waiting, Card or Radio | Play the current track from its beginning (FR-077) | Playing |
| Play | Playing | Pause (FR-076) | Paused |
| Play | Paused | Resume (FR-076) | Playing |
| Stop | Any | Stop sound, cancel sleep timer (FR-072) | Waiting |
| Next | Any, Cue | Stop sound, eject, load next (FR-049) | Loading |
| Next or previous | Any, Card or Radio | Play that track, with the limits in section 5.3 | Playing |
| Token read, linked | Loading | Play its track | Playing |
| Token read, not linked | Loading | "Oops" sound, eject, load next (FR-054) | Loading |
| Cue empty | Loading | None | Waiting |
| Track ended, loop 1 on | Playing | Play the same track again (FR-050) | Playing |
| Track ended | Playing, Cue | Eject, load next (FR-064) | Loading |
| Track ended | Playing, Card or Radio | Play the next track. After the last, start again if loop is on (FR-052) | Playing or Waiting |
| Card in | Any | Stop sound, read card, show green or red light (FR-047, FR-059) | Waiting |
| Card out | Any | Stop sound, return to the mode's source (FR-046, FR-053) | Waiting |
| Mode switch moved, no card | Any | Stop sound (FR-079) | Waiting |
| Sleep timer ends | Any | Finish the fade, then stop (FR-041) | Waiting |

If a card arrives while a token is moving, the mechanism finishes its move first,
so that the token is left in a known place.

### 5.3 Behaviour in special cases

The owner agreed these on 2026-12-29. They are now requirements FR-079 to FR-084.

| # | Case | Behaviour |
|---|------|---------|
| A1 | Mode switch is moved during playback | Stop, and wait for play |
| A2 | Mode switch is moved while a card is in place | The card carries on. The new mode applies once it is removed |
| A3 | Next is pressed while waiting or paused | Same as while playing: move on, and play |
| A4 | Next on the last track of an album | Go to the first track if loop is on. Otherwise stop |
| A5 | Previous on the first track | Play the first track again |
| A6 | Previous is pressed for the cue | Nothing happens (FR-049) |
| A7 | Loop 1 or loop is pressed again | It turns off. Stop also turns both off, and next turns loop 1 off |
| A8 | Loop is pressed for the cue | Nothing happens, because a played token has been ejected |
| A9 | A linked file is missing from the SD card | Treat it as an unlinked tag |
| A10 | Radio finishes all its songs with loop off | Stop |

### 5.4 Timing

- No module may hold up the others. Reading tags and moving tokens run in small
  steps, so that buttons always respond.
- Of the 0.5 s limit (FR-062), about 30 ms is for detecting a press and 8 ms for
  sending the command. The rest is available to the MP3 player, whose speed is not
  measured yet (OQ-040).
- The player needs 1.5 s after power-on before its first command, and more than
  50 ms between commands.
- `MP3_BUSY` also goes low when paused, so it only means "track ended" while in the
  Playing state.
- The player can only report the number of tracks in the folder it is playing, so
  counting an album's tracks beforehand needs a bench test (OQ-050).
- The player remembers its volume when turned off. The controller must set it from
  the knob before playing anything.

## 6. Media and tag list

### 6.1 SD card

| Folder | Holds |
|--------|-------|
| `01` to `97` | Albums and token songs, as `001 Name.mp3` to `255 Name.mp3` |
| `98` | System sounds: `001` is "oops" |
| `99` | Radio songs, up to 255 |

A token song can be any track in any album folder. The player's manual sets the
limits: 2-digit folders and up to 255 tracks in each. The SparkFun library has no
function for playing by folder, so the firmware sends that command itself.

### 6.2 Tag list

A plain text file in the controller, one tag per line. The IDs here are examples:

```
# type, tag ID, folder, track, note
token, 04A1B2C3, 01, 003, Wheels on the bus
card,  1F2E3D4C, 02, ,    Bedtime album
```

The Thing Plus connects to a PC as a serial port, not as a USB drive. The adult
edits the file on the PC, then pastes it into the serial monitor. The firmware
checks every line and reports mistakes before replacing the old list. The list is
stored apart from the firmware, so that an update keeps it (VT-025).

## 7. Enclosure

Behind the adult-only panel (FR-042): the MP3 shield's SD card and USB-C socket,
the Thing Plus USB socket, and the amplifier's knob. These boards must therefore
sit close to the panel. The battery cells must be enclosed separately (FR-075).

The reader must sit against the wall between the card slot and the token position.
The wall thickness is still open (OQ-027).

## 8. Requirements covered

| Module | Requirements |
|--------|--------------|
| Power | FR-036, FR-073, FR-074, FR-075 |
| Controller and USB console | FR-016, FR-040, FR-063 |
| Audio | FR-006, FR-007, FR-022, FR-025, FR-058, FR-065, FR-068, FR-069 |
| NFC, card sensor and tag list | FR-003, FR-004, FR-005, FR-045, FR-047, FR-059 |
| Controls and lights | FR-002, FR-010, FR-029, FR-060, FR-062 |
| Token mechanism and cue | FR-039, FR-049, FR-054, FR-064, FR-070 |
| Playback control, sleep timer and shuffle | FR-008, FR-011, FR-035, FR-041, FR-046, FR-050, FR-052, FR-053, FR-056, FR-061, FR-072, FR-076, FR-077, FR-078, FR-079, FR-080, FR-081, FR-082, FR-083, FR-084 |
| Enclosure | FR-031, FR-034, FR-038, FR-042, FR-043 |
| Whole product | FR-001, FR-019, FR-032, FR-066, FR-067 |

## 9. Risks

| Risk | How it is settled |
|------|-------------------|
| Card not read while a token is at the reader | Bench test, then the fallbacks in section 3.3 |
| MP3 player too slow | Bench test, then button lights (DD-014) |
| Cost: AUD 172.72 is already listed, leaving AUD 127.28 for the battery, cells, step-down, speakers, SD card, mechanism, controls, level shifter, tokens and case hardware | Price each part as it is chosen (DD-012) |
| Amplifier: power-on pop, or starting on Bluetooth | Owner's test (OQ-029, OQ-046) |
| Hum or motor noise in the audio | Listening test with everything running |

## 10. Sources

The owner keeps copies of the shield and NFC module files in `reference/`, which is
not in the repository. Use the links below instead.

| Fact | Source |
|------|--------|
| Shield pins, level shifter and pull-ups | [SparkFun shield schematic](https://github.com/sparkfun/SparkFun_Serial_MP3_Player_Shield-MY1690X), v11 |
| Player commands, limits, timing, 3.3 V signals and grounding | MY1690X-16S User Manual V1.1, in the same repository |
| Thing Plus pins and `V_USB` | [SparkFun ESP32 Thing Plus schematic](https://github.com/sparkfun/ESP32_Thing_Plus) |
| Thing Plus flash size | [Product page](https://www.sparkfun.com/products/15663) |
| ESP32 input limit, input-only and boot pins | [ESP32 Series Datasheet](https://documentation.espressif.com/esp32_datasheet_en.pdf) v5.3: table 5-3, section 3 and the IO_MUX notes |
| UNO memory | ATmega328P device header in the PlatformIO AVR toolchain |
| NFC reader address and supply | [DFRobot wiki](https://wiki.dfrobot.com/dfr0231-h/) |
| NFC module pull-ups | DFR0231-H schematic V1.0, R14 and R15 |
| SX1509 limits, addresses, pull-ups and debounce | [Semtech SX1507/8/9 datasheet](https://github.com/sparkfun/SparkFun_SX1509_Arduino_Library/tree/main/extras) |
| SX1509 breakout pull-ups and headers | [SparkFun breakout schematic](https://github.com/sparkfun/SX1509_IO-Expander) |
