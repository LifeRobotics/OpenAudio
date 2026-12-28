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
