# OpenAudio Design Decisions

A log of design choices and the reasons for them. Requirements are in
[functional-spec.md](functional-spec.md).

- IDs run in sequence (DD-001, DD-002, ...) and are never reused or renumbered.
- To change a decision, add a new entry and mark the old one
  "Superseded by DD-xxx". Do not rewrite the old entry.
- **Status:** Proposed, Accepted, Rejected or Superseded.

## Index

| ID | Decision | Status | Date |
|----|----------|--------|------|
| DD-001 | Prove each feature separately before integration | Accepted | 2026-12-28 |
| DD-002 | The cue is a physical stack of tokens | Accepted | 2026-12-28 |
| DD-003 | Five features for the first release | Accepted | 2026-12-28 |
| DD-004 | Use a common 12 V supply rail | Accepted, subject to listening tests | 2026-12-28 |
| DD-005 | Physical maximum volume with software control below it | Accepted, subject to pop test | 2026-12-28 |
| DD-006 | Function comes before part selection | Accepted | 2026-12-28 |
| DD-007 | Cards work like CDs and take priority over the cue | Accepted | 2026-12-28 |
| DD-008 | Link tags with a text file first, learn mode later | Accepted | 2026-12-28 |
| DD-009 | No screen in the first release | Accepted | 2026-12-28 |
| DD-010 | Two-position mode switch in version 1 | Accepted | 2026-12-28 |
| DD-011 | Split the line output before the amplifier | Accepted, subject to testing | 2026-12-28 |
| DD-012 | Track cost and use the cheapest part that does the job | Accepted | 2026-12-28 |
| DD-013 | Keep the version 1 tag list in the controller's memory | Accepted | 2026-12-28 |
| DD-014 | Button lights if the response is too slow | Accepted | 2026-12-28 |
| DD-015 | Change the token after the track ends | Accepted | 2026-12-29 |
| DD-016 | Use an Arduino UNO for the bench tests | Accepted | 2026-12-29 |
| DD-017 | Use the Thing Plus ESP32 as the main controller | Accepted | 2026-12-29 |
| DD-018 | Use an expander for the buttons and lights | Accepted | 2026-12-29 |
| DD-019 | Use a knob for the child's volume | Accepted | 2026-12-29 |
| DD-020 | Mute the speakers at the amplifier's input | Accepted | 2026-12-29 |
| DD-021 | Reserve folders for radio songs and system sounds | Accepted | 2026-12-29 |
| DD-022 | Place tokens and cards by hand in the proof of concept | Accepted | 2026-12-29 |
| DD-023 | Try the SX1509 breakout as the expander | Accepted, subject to testing | 2026-12-29 |
| DD-024 | Remove R4 from the MP3 shield for the prototype | Accepted, subject to testing | 2026-12-29 |

## Decisions

Copy the template below for each new entry, and add it to the index.

### DD-001: Prove each feature separately before integration

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** Section 2.5 of the spec

**Context:** The product combines many hardware modules and features.

**Options considered:** Not recorded.

**Decision:** Get a basic version of each piece of hardware and each feature
working in software, using only the hardware it needs, before combining them.
This work starts after the spec is approved.

**Reason:** With a well-planned architecture, combining proven parts should be
easy.

**Consequences:** The architecture must define clear boundaries between modules,
so that each can run alone and be combined later.

### DD-002: The cue is a physical stack of tokens

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-039, OQ-008, OQ-027

**Context:** Media can be cued as physical tokens or as a list held in memory.

**Options considered:**

- Physical stack: visible and hands-on, but needs a mechanism and an opening.
- List in memory: no moving parts, but nothing for the child to see or handle.

**Decision:** A physical stack. A simple mechanism presents tokens to the reader
one at a time. The project owner is designing the mechanism.

**Reason:** The physical stack is a definite part of the product concept, and a
hardware concept for it already exists.

**Consequences:** The software can assume one token at a time at the reader. The
mechanism must fit the token shapes and the enclosure rating (FR-038).

### DD-003: Five features for the first release

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-003 to FR-008, FR-011, OQ-018

**Context:** Most requirements are High priority, which conflicts with a simple
product.

**Options considered:** Build all High priority features at once, or start with
a small set.

**Decision:** The first release covers song playback, album playback, sleep
timer, radio simulation and NFC integration.

**Reason:** These are the five things the player must do really well first.

**Consequences:** Other features, including Bluetooth, audiobooks, profiles and
the alarm, follow later. Their priorities do not change.

### DD-004: Use a common 12 V supply rail

- **Status:** Accepted, subject to listening tests
- **Date:** 2026-12-28
- **Related:** OQ-022, OQ-023, OQ-029

**Context:** The amplifier module (ZK-502C) is sold as 2 x 50 W, but may need
more than 12 V to reach that.

**Options considered:**

- 12 V rail: one common supply, with less amplifier power.
- Higher voltage rail: more power, but an extra supply to build.

**Decision:** Stay with a common 12 V rail.

**Reason:** The top of the amplifier's range is expected to lose sound quality
and be too loud for this product, so it would not be used.

**Consequences:** At 12 V the vendor lists 2 x 12 W into 8 Ω or 2 x 20 W into
4 Ω ([DFRobot DFR0803](https://www.dfrobot.com/product-2208.html)). Speaker
choice must suit this. Testing must confirm that it is loud enough outdoors.

### DD-005: Physical maximum volume with software control below it

- **Status:** Accepted, subject to the power-on pop test (OQ-029)
- **Date:** 2026-12-28
- **Related:** FR-022, FR-042, OQ-013, OQ-022, OQ-029

**Context:** Children control the volume, but only an adult may set the maximum.

**Options considered:**

- Amplifier knob, concealed, sets the maximum. Software adjusts below it.
- Amplifier knob concealed at full. Software sets both the maximum and the level.

**Decision:** The adult sets the maximum with the amplifier knob, inside the
adult-only panel. The child's control adjusts the volume in software below that.

**Reason:** The maximum does not depend on software, and may also cover
Bluetooth.

**Consequences:** The amplifier may power on with its knob set high, which could
cause a loud pop. The project owner will test this.

### DD-006: Function comes before part selection

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-020 (withdrawn), FR-019

**Context:** FR-020 said that part selection is secondary to functionality. It
guides the design but cannot be tested.

**Options considered:** Keep it as a requirement, or record it as a principle.

**Decision:** Withdraw FR-020 and keep it as a design principle: choose parts to
suit the required functions, not the reverse.

**Reason:** Requirements in the spec must be testable.

**Consequences:** Hardware in section 1.2 of the spec can be replaced if it does
not support a requirement.

### DD-007: Cards work like CDs and take priority over the cue

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-045 to FR-048, OQ-028, OQ-030

**Context:** Cards and fobs share one reader but have different uses.

**Options considered:** When a card arrives during cue playback, either the card
takes over or the cue finishes first.

**Decision:** A card works only while it is in place. It stops any current
playback and takes priority. Removing it stops its functions, whether playback
or adult access.

**Reason:** It should function like a CD.

**Consequences:** The device must detect both card arrival and removal, even
when a fob is at the reader.

### DD-008: Link tags with a text file first, learn mode later

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-040, FR-051, OQ-031

**Context:** Tags must be linked to media before the companion app exists.

**Options considered:**

- Text file: simple to build, but fiddly to use.
- Learn mode on the device: easier to use, but needs a larger screen and
  navigation.

**Decision:** Use an edited text file for the first version, and add learn mode
later.

**Reason:** Learn mode needs more hardware than the first version should have.

**Consequences:** The device must output tag IDs so they can be copied into the
file.

### DD-009: No screen in the first release

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-051, OQ-007

**Context:** A screen was being considered as the primary output, but the
youngest users may not read.

**Options considered:** Include a screen from the start, or use lights and
sounds first and add a screen with learn mode.

**Decision:** The first release has no screen and uses lights and sounds for
feedback.

**Reason:** The first-release features can work without one.

**Consequences:** Every state a child needs to know about must have a clear
light or sound.

### DD-010: Two-position mode switch in version 1

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-010, FR-060, FR-061, OQ-006

**Context:** The first release has two modes: Tokens and Radio.

**Options considered:**

- Two-position switch: simple and always shows its position, but cannot grow.
- Rotary encoder: allows many modes, but has no fixed positions, so it needs
  a display or lights to show the mode.

**Decision:** Use a two-position switch, with indicators for the active mode.

**Reason:** Two modes do not need anything more complex.

**Consequences:** Adding modes later means replacing the switch, for example
with an encoder and screen.

### DD-011: Split the line output before the amplifier

- **Status:** Accepted, subject to testing
- **Date:** 2026-12-28
- **Related:** FR-065, OQ-039

**Context:** Version 1 needs a line output for a larger audio system.

**Options considered:** Not recorded.

**Decision:** Split the playback board's audio signal before it reaches the
amplifier module, and take it to two RCA connectors.

**Reason:** It is a useful feature, and RCA connectors avoid confusion with
headphones.

**Consequences:** The amplifier knob does not limit the line output, so the
larger system sets its own volume. Bluetooth audio, which is received in the
amplifier module, would not reach the line output.

### DD-012: Track cost and use the cheapest part that does the job

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-066, OQ-038, DD-006

**Context:** Four off-the-shelf modules already cost AUD 159.37 (section 1.2 of
the spec), before the battery, speakers and enclosure.

**Options considered:**

- Custom PCB: cheaper parts, but harder for makers to build.
- Off-the-shelf modules: cost more, but keep the project achievable.

**Decision:** Stay with off-the-shelf modules, track the cost of each part, and
choose the cheapest one that does the job. Aim for AUD 200 per player, with a
provisional limit of AUD 300.

**Reason:** Being achievable for makers, with strong features, matters more than
the lowest cost.

**Consequences:** Every part choice must record its price. If the total passes
the limit, the design is paused and reconsidered.

### DD-013: Keep the version 1 tag list in the controller's memory

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-040, DD-008, OQ-031

**Context:** The tag list links tag IDs to media. The owner's Thing Plus has no
SD card slot, and the audio SD card belongs to the playback board.

**Options considered:**

- Controller's own memory: no extra parts.
- Second SD card in an added socket: easy to swap, but more parts and wiring.

**Decision:** Store the tag list as a text file in the controller's memory, and
edit it over USB.

**Reason:** It needs no extra hardware for version 1.

**Consequences:** The list and the audio card are separate, so they must be kept
in step when media changes.

### DD-014: Button lights if the response is too slow

- **Status:** Accepted
- **Date:** 2026-12-28
- **Related:** FR-062, VT-007, OQ-040

**Context:** A slow response makes users press again, and harder. The speed of
the playback board has not been measured.

**Options considered:** Not recorded.

**Decision:** Aim for 0.2 s with a limit of 0.5 s. If the limit cannot be met,
add lights on the buttons, or similar, to show that the player is working.

**Reason:** Immediate feedback shows that the press was registered.

**Consequences:** Measure the response early, because button lights affect the
choice of buttons, wiring and cost.

### DD-015: Change the token after the track ends

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-054, FR-062, FR-064, FR-070, OQ-037, OQ-044, DD-002

**Context:** The spec had the next token at the reader before the current track
ended, to keep the gap to 1 s or less. An unlinked token would then be found in
the middle of a song.

**Options considered:**

- Load early: short gaps, but the mechanism and the software must handle two
  tokens at once.
- Change after the track ends: simpler, but with a longer gap.

**Decision:** Eject the token and load the next one when its track ends.

**Reason:** It is simpler, and a slightly longer gap is acceptable.

**Consequences:** The token at the reader is always the one playing. The "oops"
sound for an unlinked token cannot interrupt a song. The gap now depends on the
mechanism, with a limit of 5 s (FR-070).

### DD-016: Use an Arduino UNO for the bench tests

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** OQ-021, OQ-030, OQ-040

**Context:** The bench tests need a controller before the main one is chosen.
Small throwaway sketches are allowed for them, ahead of the proof of concept.

**Options considered:**

- Arduino UNO: the MY1690X shield plugs straight in, with no loose wires.
- Thing Plus ESP32: a candidate for the final design, but the shield would need
  loose wires. The shield also pulls some signals up to about 5 V, which must be
  checked against the ESP32's limits first.

**Decision:** Use the UNO, with PlatformIO. The sketches are in `bench/`.

**Reason:** It is the quickest and safest way to test the shield.

**Consequences:** This does not choose the main controller (OQ-021). Timings of
the MY1690X itself should carry over, but the final wiring will differ.

### DD-017: Use the Thing Plus ESP32 as the main controller

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-040, FR-017, OQ-021, DD-013, DD-016

**Context:** The controller must hold the tag list as a text file, and has to
suit later versions too.

**Options considered:**

- Arduino UNO: the MP3 shield plugs straight in, but the chip has only 1 KB of
  permanent data memory and 2 KB of RAM.
- Thing Plus ESP32: listed with 16 MB of flash, and has Bluetooth, but the shield
  must be wired to it.

**Decision:** Use the Thing Plus ESP32.

**Reason:** It has room for the tag list and for later features, and the owner
already has one.

**Consequences:** The line to the shield's serial input needs a level shifter,
because it is pulled up to about 5 V and the ESP32's limit is 3.6 V. The UNO stays
in use for the bench tests that need the shield.

### DD-018: Use an expander for the buttons and lights

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** OQ-048, DD-017

**Context:** Version 1 needs about 24 signals, and the Thing Plus has 21 pins.

**Options considered:** An I2C input/output expander, or fewer controls and lights.

**Decision:** Connect the buttons, mode switch and lights through an expander.

**Reason:** It keeps every control, and leaves pins spare for the token mechanism.

**Consequences:** One more part to buy. The part is not chosen yet (OQ-048).

### DD-019: Use a knob for the child's volume

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-022, DD-005, DD-009

**Context:** The child's volume is set in software, and there is no screen.

**Options considered:** A knob (potentiometer), or up and down buttons.

**Decision:** Use a knob.

**Reason:** Its position shows the setting, and it needs only one pin.

**Consequences:** The software must set the volume from the knob at power-on,
before anything plays.

### DD-020: Mute the speakers at the amplifier's input

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-068, FR-017, DD-011

**Context:** A switch must silence the speakers without affecting the line output.

**Options considered:**

- In the amplifier's input wires: a small signal, so a small switch will do.
- In the speaker wires: also mutes Bluetooth, but carries the full speaker current.

**Decision:** Put the switch in the amplifier's input wires, after the split to
the line output.

**Reason:** It is simple and cheap.

**Consequences:** It will not mute Bluetooth audio, so it must be reconsidered
when Bluetooth is added.

### DD-021: Reserve folders for radio songs and system sounds

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-008, FR-054, FR-056

**Context:** The MP3 player finds files by a 2-digit folder and a track number.

**Options considered:** Fixed folders, or a setting in the tag list file.

**Decision:** Folder 99 holds radio songs, folder 98 holds system sounds, and 01 to
97 hold everything else.

**Reason:** It is simple, and needs no setting.

**Consequences:** The radio is limited to 255 songs, and there can be up to 97
albums.

### DD-022: Place tokens and cards by hand in the proof of concept

- **Status:** Accepted
- **Date:** 2026-12-29
- **Related:** FR-039, FR-064, FR-070, DD-001, DD-002

**Context:** The token mechanism is not designed yet. The owner will plan it later.

**Options considered:** Wait for the mechanism, or test the rest without it.

**Decision:** In the proof of concept, the tester places tokens and cards on the
reader, and removes them, by hand.

**Reason:** Everything else can be proven without the mechanism.

**Consequences:** The cue's own requirements (FR-039, FR-064, FR-070) cannot be
fully verified until the mechanism exists. The software keeps the cue in its own
module, so that a manual version can be swapped for the real one.

### DD-023: Try the SX1509 breakout as the expander

- **Status:** Accepted, subject to testing
- **Date:** 2026-12-29
- **Related:** OQ-048, DD-018, FR-066

**Context:** DD-018 needs an I2C expander with at least 13 signals at 3.3 V.

**Options considered:** Only the SparkFun SX1509 breakout was looked at in detail.

**Decision:** Try the SparkFun 16 Output I/O Expander Breakout, SX1509.

**Reason:** It has 16 channels, runs from 3.3 V, can drive lights, and has built-in
pull-ups and debounce for buttons. Its address does not clash with the NFC reader.

**Consequences:** It adds AUD 13.35. It has pin headers, not a Qwiic socket, so it
needs an adapter cable.

### DD-024: Remove R4 from the MP3 shield for the prototype

- **Status:** Accepted, subject to testing
- **Date:** 2026-12-29
- **Related:** DD-016, DD-017, FR-019

**Context:** Resistor R4 on the MY1690X shield pulls its serial input, pin D9, up to
about 5 V. The ESP32's limit is 3.6 V.

**Options considered:**

- Remove R4: no extra part, but needs fine soldering.
- Remove R4 and bridge Q1: also works, but the shield would no longer be safe on a
  5 V UNO.
- Separate level shifter: no soldering on the shield, but one more part and more
  wiring.

**Decision:** Remove R4 and leave Q1 in place, for the prototype. Makers can use a
separate level shifter instead.

**Reason:** Q1 still passes the signal, R1 still pulls the MP3 chip's input up to
3.3 V, and the shield still works on the UNO.

**Consequences:** Before connecting the ESP32, D9 must be measured with the shield
powered and must be 3.3 V or less. Which method the published design uses is
decided later.

## Template

### DD-xxx: Short title

- **Status:** Proposed
- **Date:** YYYY-MM-DD
- **Related:** FR-xxx, OQ-xxx

**Context:** The problem or question, and what constrains it.

**Options considered:** Each option, with its main advantage and drawback.

**Decision:** What we chose.

**Reason:** Why it beat the other options.

**Consequences:** What this makes easier, harder, or rules out.
