# OpenAudio Status

**Last updated:** 2026-12-29
**Phase:** Proof of concept, version 1

Where we left off. Requirements are in [functional-spec.md](functional-spec.md),
the design is in [architecture.md](architecture.md), and the reasons for choices are
in [decisions.md](decisions.md).

## Done

- Functional spec approved for version 1 on 2026-12-28, revised 2026-12-29:
  61 Agreed requirements.
- Architecture agreed, except for the token mechanism. Decisions DD-001 to DD-024
  logged.
- Main parts chosen: Thing Plus ESP32, MY1690X shield, DFRobot NFC reader and
  SX1509 expander (to be tried).
- Four software modules written, in `lib/openaudio_core`: playback control, sleep
  timer, shuffle and tag list. All 47 tests pass on the PC. They compile for the
  Thing Plus, but have not been run on it.

## In progress

- Bench tests, in `bench/`: `blink` works, so the UNO, uploading and serial monitor
  are proven. `mp3_timing`, `nfc_two_tags` and `controller_check` build, but have not
  been run yet.
- The owner is wiring the MP3 shield to the UNO with five wires, because it has no
  headers fitted.
- KiCad project started by the owner in `hardware/electrical/`.
- Token mechanism: the owner will plan it later. Until then, tokens and cards are
  placed on the reader by hand (DD-022).

## Known problems

- **MP3 shield on the ESP32:** remove R4 first, then check that D9 is 3.3 V or less
  (DD-024). Until then, connecting them could damage the ESP32.
- **NFC reader on the ESP32:** power it from 3.3 V, not 5 V (architecture 4.1).
- **Two tags at once:** the reader may not read a card while a token is at the
  reader (OQ-030).
- **MP3 player:** its start and stop speed is unknown (OQ-040), and it may not be
  able to count a folder's tracks before playing it (OQ-050).
- **Cost:** the parts priced so far total AUD 172.72. The target is AUD 200 and the
  limit is AUD 300 (FR-066). Battery, speakers and case are still to come.

## Open questions that affect version 1

- Amplifier: does it pop at power-on (OQ-029), and does it start on its AUX input
  with its Bluetooth open to anyone (OQ-046)?
- Which battery board? (OQ-023)
- How thick can the case wall be for reliable tag reading? (OQ-027)

The full list is in spec section 5.

## Next steps

1. Owner: finish the wiring, then run the other three bench tests in
   [bench/README.md](../bench/README.md), with `mp3_timing` on the UNO before
   removing R4.
2. Owner: draw the schematic, using the net names in architecture section 4.
3. Claude: write the player and tag reader modules, using the bench results.

## Terms

A **token** is one track. A **card** is an album or an adult card. The **cue** is
the physical stack of tokens.
