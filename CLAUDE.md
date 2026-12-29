# OpenAudio

This project purpose is to create a simple, fun, multi functional stand alone, audio player for kids.  

## Current phase
Proof of concept, for version 1, since 2026-12-29. Prove each module alone before
combining them (DD-001). Tokens and cards are placed by hand (DD-022).

### Where we are (2026-12-29)
- Done: spec and architecture agreed, except for the token mechanism. Playback
  control, sleep timer, shuffle and tag list are written in lib/, and all 47 of
  their tests pass on the PC.
- Bench tests: the UNO set-up works (blink). mp3_timing, nfc_two_tags and
  controller_check have not been run yet.
- Now: the owner is wiring the hardware and drawing the KiCad schematic.
- Next: get the bench test results, then write the player and tag reader modules.
- Details, known problems and open questions are in docs/status.md.

## Future phases
- Detailed design
- Prototype Testing
- Verification
- Release and maintenance

## Key documents
- docs/status.md: where we left off. Read it at the start of a session and
  update it at the end when requested. Keep it under a page.
- docs/functional-spec.md: requirements, the source of truth
- docs/decisions.md: design decisions and the reasons for them
- docs/architecture.md: modules, signals, pins and playback behaviour
- README.md: short overview only, no detailed requirements
- lib/, test/ and bench/: product code, its tests, and throwaway bench sketches
- hardware/: design files and notes for any hardware design elements of the project
- reference/: storage for any reference material for the various components used in the project.

Read the spec before proposing any design or code.

## Working rules
- Ask when a requirement is unclear. Do not guess or fill gaps silently.
- Tell me if a request conflicts with the spec, before acting on it.
- When we agree on a change, update the spec in the same session.
- Give each requirement an ID (FR-001...). Never reuse or renumber IDs.
- Make requirements testable, with units and tolerances.
- Mark unknowns as TBD and list them under Open Questions.
- Check electrical values and pinouts against the datasheet, and name
  the source. Never state them from memory.
- Do not commit or push. I manage git myself using Fork.

## Hardware
- MCU: SparkFun Thing Plus ESP32 WROOM, WRL-15663 (DD-017). Arduino UNO R3 for
  some bench tests (DD-016)
- Power: 12 V rail (DD-004). Battery board TBD (OQ-023)
- Interfaces: serial to the MP3 shield. I2C to the NFC reader and the SX1509
  expander. Pins are in docs/architecture.md section 4

## Firmware
- Language and framework: C++, Arduino framework, PlatformIO
- Build command: `pio run -e <environment>`, for the bench sketches
- Flash command: `pio run -e <environment> -t upload`
- Test command: `pio test -e pc_tests` on the PC, or `pio test -e board_tests` on
  the Thing Plus