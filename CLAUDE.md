# OpenAudio

This project purpose is to create a simple, fun, multi functional stand alone, audio player for kids.  

## Current phase
Architecture, for version 1. The functional spec was approved for version 1
on 2026-12-28. Do not write firmware until the proof of concept phase.

### Where we left off (2026-12-28)
- Version 1 scope: spec section 2.5. Tests: spec section 3.12.
- No architecture work done yet, and no parts chosen. Candidates and
  prices: spec section 1.2.
- Next: propose the version 1 architecture, with modules that can each be
  proven alone before integration (DD-001).
- Owner's bench tests, riskiest first: MY1690X start/stop speed (OQ-040),
  reading a card with a token at the reader (OQ-030), amp power-on pop
  (OQ-029), battery board choice (OQ-023), reading tags through the case
  wall (OQ-027). Ask for results.
- Terms: a token is one track, a card is an album or adult card, and the
  cue is the physical stack of tokens.

## Future phases
- Proof of concept
- Detailed design
- Prototype Testing
- Verification
- Release and maintenance

## Key documents
- docs/functional-spec.md: requirements, the source of truth
- docs/decisions.md: design decisions and the reasons for them
- README.md: short overview only, no detailed requirements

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
- MCU: TBD
- Power: TBD
- Interfaces: TBD

## Firmware
- Language and framework: TBD
- Build command: TBD
- Flash command: TBD
- Test command: TBD