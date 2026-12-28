# OpenAudio Functional Specification

**Status:** Approved for version 1 on 2026-12-28. The approval covers section 2.5
and all requirements marked Agreed. Draft requirements are for later versions
and are not approved.

**Last updated:** 2026-12-28

This document is the source of truth for what OpenAudio must do. The reasons
behind design choices are in [decisions.md](decisions.md).

## 1. Initial inputs

Starting ideas for the interview. Nothing in this section is a requirement.
Each item is discussed, then becomes a requirement in section 3, moves to
Out of scope (section 4), or becomes an open question (section 5).

### 1.1 Feature ideas

The initial feature list was entered directly as draft requirements FR-001 to
FR-030, numbered in the order supplied. Add later ideas here.

Priority: High, Medium, Low, or blank if unsure.

| Feature | Priority | Notes | Outcome |
|---------|----------|-------|---------|
| Use a token to choose the radio station | | Later version, from the interview | |
| Choose the radio station with a rotary encoder and screen | | Later version, from the interview | |

### 1.2 Candidate hardware

Candidates only. Parts are chosen after this spec is approved. Vendor figures
were read on 2026-12-28 from the linked pages, not from full datasheets.

| Item | Part or link | Already have it? | Notes |
|------|--------------|------------------|-------|
| Audio playback, option A | SparkFun Serial MP3 Player Shield, MY1690X, with 16 GB SD card | Not stated | MP3 and WAV; microSD up to 32 GB, FAT16 or FAT32; numbered file and folder names ([microSD page][mp3-sd]). 3.3 V serial control; 3.5 mm output drives small headphones, speakers need an amplifier ([hardware overview][mp3-hw]). See OQ-020. |
| Main controller, option A | Arduino UNO, or an alternative if required | Not stated | UNO revision not stated. See OQ-021. |
| Main controller, option B | [SparkFun Thing Plus ESP32 WROOM, Micro-B, WRL-15663][thing] | Yes | Bluetooth Classic and LE. Owner confirmed Micro-B USB and no SD card slot. See OQ-021 and OQ-031. |
| Audio playback, option B | [SparkFun Tsunami Super WAV Trigger][tsunami] | Not stated | Uncompressed 16-bit 44.1 kHz WAV, up to 4096 files; MP3 not mentioned. 3.3 V logic, damaged by 5 V signals. Listed at USD 95.95. Does not meet FR-058 as listed. |
| Tag reader | [DFRobot NFC Module V2.0, DFR0231-H][nfc] | Not stated | 13.56 MHz, PN532. Supply 3.3 to 5.5 V, 0 to 3.3 V logic. Maximum range listed as "≥10 mm", depending on tag size. Supports MIFARE Classic S50/S70, NTAG213/215/216 and MIFARE Ultralight. |
| Amplifier with Bluetooth | [Wuzhi Audio 2 x 50 W module, DFR0803][amp] | Yes | Board is marked ZK-502C. AUX and Bluetooth 5.0 inputs, volume knob. Supply 5 to 27 V per DFRobot; a Newegg ZK-502C listing, seen only in search results, gives 9 to 24 V. The owner's module is marked DC 5-27 V. The planned 12 V is within both (DD-004). At 12 V the vendor lists 2 x 12 W into 8 Ω or 2 x 20 W into 4 Ω, not 2 x 50 W. See OQ-022 and OQ-029. |
| Power, option A | [Wondom PS-BC12111 (BCPB2)][bcpb2], 3 x 18650 in series | Not stated | 12 V DC output, maximum discharge current 10 A, charging input 15 to 24 V at up to 1.5 A, solar compatible with MPPT. Retailer figures. Fallback if the 5-cell option adds too much clutter. See OQ-023 and OQ-026. |
| Power, option B | [Wondom PS-BC12112 (BCPB3)][bcpb3], 5 x 18650 in series | Not stated | Sold as an extension board. Charging input 5 to 24 V, solar supported. The listing mentions only two 5 V 2 A USB outputs, but the owner found several 14 to 21 V outputs connected in parallel. Owner may buy one to test. See OQ-023. |
| Media tokens | DFRobot [FIT0313][t313], [FIT0314][t314], [FIT0321][t321] | Yes | Supplied as credit card and key fob types. Vendor pages: FIT0313 is a 40 x 25 mm sticker, FIT0314 a round tag, FIT0321 a credit card size card. All 13.56 MHz. FIT0313 and FIT0314 use the S50 chip, which the reader supports; the FIT0321 chip is not stated. |
| Speakers | 4 Ω, model TBD | No | To suit 2 x 20 W at 12 V (DD-004). |
| Buttons | Various momentary pushbuttons | Yes | |
| Mode select | Quadrature encoder, continuous turn | Not stated | Possible. See OQ-006. |
| Display | Basic screen or e-ink, as the primary output | Not stated | Possible. See OQ-007. |
| Token mechanism | Servo or motor to play media in sequence from the cue | Not stated | Possible. See OQ-008. |

Prices at Core Electronics on 2026-12-28, in AUD including GST:

| Item | Price |
|------|-------|
| [Thing Plus, WRL-15663](https://core-electronics.com.au/sparkfun-thing-plus-esp32-wroom-47658.html) | 51.85 |
| [MY1690X shield](https://core-electronics.com.au/sparkfun-serial-mp3-player-shield-my1690x-qwiic.html) | 29.05 |
| [NFC module, DFR0231-H](https://core-electronics.com.au/gravity-uart-i2c-nfc-module.html) | 50.70 |
| [Amplifier, DFR0803](https://core-electronics.com.au/hifi-digital-bluetooth-amplifier-50w-2.html) | 27.77 |
| **Subtotal** | **159.37** |

The subtotal leaves out the battery module, cells, speakers, SD card, cue
mechanism, buttons, lights, tokens and enclosure. See FR-066 and OQ-038.

Not listed yet: lighting (FR-015, FR-030), clock (FR-030) and
microphone (FR-024).

[mp3-sd]: https://docs.sparkfun.com/SparkFun_Serial_MP3_Player_Shield-MY1690X/microsd/
[mp3-hw]: https://docs.sparkfun.com/SparkFun_Serial_MP3_Player_Shield-MY1690X/hardware_overview/
[thing]: https://www.sparkfun.com/products/15663
[tsunami]: https://www.sparkfun.com/products/18159
[bcpb2]: https://www.audiophonics.fr/en/power-supply-kits/wondom-ps-bc12111-bcpb2-battery-bms-power-supply-charger-module-lithium-18650-with-protections-p-13079.html
[bcpb3]: https://www.soundimports.eu/en/sure-electronics-ps-bc12112.html
[nfc]: https://wiki.dfrobot.com/dfr0231-h/
[amp]: https://www.dfrobot.com/product-2208.html
[t313]: https://www.dfrobot.com/product-890.html
[t314]: https://www.dfrobot.com/product-893.html
[t321]: https://www.dfrobot.com/product-932.html

### 1.3 Other context

Reference products, sketches, past builds, budget, deadlines, likes and dislikes.

- **Reference product:** the Yoto player for kids is the closest comparison.
  OpenAudio aims to go well beyond its features.
- **Budget:** may expand while the right components and features are found, then
  be pared back later (FR-066). Use the cheapest part that does the job (DD-012).
- **Approach:** off-the-shelf modules cost more than a custom PCB, but keep the
  project achievable for makers.

## 2. Purpose and users

### 2.1 Purpose

A simple, fun, multi-functional, stand-alone audio player for kids, intended
to be assembled by other makers for portable audio events.

### 2.2 Stated constraints

From the project brief.

- No internet connection: see FR-016.
- No subscription: not yet a numbered requirement.
- Off-the-shelf hardware wherever possible: see FR-019.
- Good design practice for audio and software, and above all for interface
  design: not yet testable.

### 2.3 Users

Primarily children aged 4 and above, right up to adults (FR-001). The child has
full access to the device itself: changing modes, cueing, playing and pausing
songs, setting the sleep timer, and adjusting volume (FR-032) up to a maximum set
by an adult (FR-022). Only adults load new media and link it to tags (FR-034).
Who manages the alarm, profiles and rewards is TBD (OQ-001).

Builders are makers who download the open source design and build it for
themselves, or older children with adult supervision.

### 2.4 Use scenarios

The primary purpose is a kids' audio player. It may live in the bedroom, and may
also be taken to the lounge, the backyard or a park, for example for a kids' party
(FR-031). Beach use is out of scope (section 4). Group size,
listening distance and session length are TBD (OQ-002).

### 2.5 First release

Priority says how much a feature matters to the finished product. The first
release (DD-003) is the smaller set that is built first:

1. Playback of a song (FR-006).
2. Playback of an album (FR-007).
3. Sleep timer (FR-011).
4. Radio simulation (FR-008).
5. NFC integration (FR-003, FR-004, FR-005).

Supporting requirements included with these five:

- Maximum volume limit (FR-022).
- Basic play controls (FR-002).
- SD card storage (FR-025), loaded by an adult copying files from a PC.
- Linking tags to media by editing a text file (FR-040). Learn mode (FR-051)
  comes later.
- Physical cue (FR-039), its next button (FR-049), early loading and gap
  between tracks (FR-064, FR-070), and unknown tokens (FR-054).
- Album cards, card priority and card light (FR-045, FR-046, FR-047, FR-053,
  FR-059). Adult cards (FR-048) come later.
- Radio mode with tokens ignored, and with no audio (FR-061, FR-056).
- MP3 playback (FR-058).
- Loop 1 and loop buttons (FR-050, FR-052).
- Sleep timer extension, fade-out and cancel (FR-035, FR-041, FR-072).
- Adult-only panel and media loading (FR-034, FR-042).
- Battery playback time, plug-in charging and battery safety (FR-036, FR-073,
  FR-074, FR-075).
- Portability and enclosure (FR-031, FR-038, FR-043).
- USB firmware updates (FR-063).
- General requirements: child use, button size, response time, sound level,
  offline use, cost and open source files (FR-001, FR-016, FR-019, FR-029,
  FR-032, FR-062, FR-066, FR-067, FR-069).
- Stereo line output and speaker mute switch (FR-065, FR-068).
- Two-position mode switch, Tokens and Radio, with mode indicators (FR-010,
  FR-060).

The first release has no screen. Feedback is by lights and sounds (DD-009).

## 3. Requirements

IDs run in one sequence across all sections (FR-001, FR-002, ...), in the order
requirements are added. IDs are never reused or renumbered. A dropped
requirement stays in its table with the status Withdrawn.

- **Requirement:** one testable "shall" statement, with units and tolerances.
- **Priority:** High, Medium or Low.
- **Verification:** Test, Measurement, Inspection or Demonstration, plus the pass
  condition if the requirement does not already state it.
- **Status:** Draft, Agreed or Withdrawn. A Draft requirement may not be testable
  yet. It becomes Agreed once its wording and verification are settled.

### 3.1 Functions and features

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-004 | The system shall associate a particular RFID tag with media stored internally, for direct playback. | High | Test: VT-009 | Agreed |
| FR-040 | The system shall let an adult link a detected tag ID to media files on the SD card by editing a text file, held in the controller's memory and edited over USB. It shall output the ID of each detected tag so that it can be copied into that file. | High | Test: VT-009 | Agreed |
| FR-051 | The system shall have a learn mode, behind the adult-only panel, that shows folder and track names on a screen so that an adult can choose one and then present the tag to link. | Medium | TBD | Draft |
| FR-006 | The system shall play back single-song media (single). | High | Test: VT-003 | Agreed |
| FR-007 | The system shall play back multitrack media (album). | High | Test: VT-002 | Agreed |
| FR-058 | The system shall play MP3 files directly, without conversion. | High | Test: VT-017 | Agreed |
| FR-046 | An album card shall play only while it is in place, with play, stop, next track and previous track available. Removing the card shall stop its playback. | High | Test: VT-010 | Agreed |
| FR-047 | A sensor shall detect that a card is in place. Inserting a card shall stop any current playback and take priority over the cue, and the system shall then wait for a play command. | High | Test: VT-004 | Agreed |
| FR-053 | After a card is removed, the system shall wait for the next instruction: play the token already at the reader, from its beginning, or load the next token from the cue. | High | Test: VT-004, VT-011 | Agreed |
| FR-054 | If a cue token is not linked to media, the system shall play an "oops" sound, eject the token and move to the next one. | High | Test: VT-013 | Agreed |
| FR-056 | If radio mode has no audio configured, pressing play shall play the "oops" sound. | High | Test: VT-014 | Agreed |
| FR-061 | In radio mode, the system shall ignore fob tokens in the cue. A card shall still interrupt playback (FR-047). | High | Test: VT-005, VT-014 | Agreed |
| FR-008 | The system shall have a mode that simulates a radio by playing songs from an internal folder in shuffled order, with no repeats until all have played. Pressing play in radio mode shall start it, and next, previous, loop 1 (FR-050) and loop (FR-052) shall work. | High | Test: VT-005, VT-014, VT-019, VT-027 | Agreed |
| FR-009 | The radio mode shall be switchable between looping in order and random selection with no repeats. Not in version 1, which always shuffles (FR-008). | Medium | TBD | Draft |
| FR-011 | The system shall have a sleep timer that a child can set on the device. The first press shall set it to 45 minutes. | High | Test: VT-006 | Agreed |
| FR-012 | The system shall have an audiobook mode. | High | TBD | Draft |
| FR-013 | The system shall have a podcast mode. | High | TBD | Draft |
| FR-015 | The system shall have a night light function. | Medium | TBD | Draft |
| FR-023 | The system shall have a white noise or ambient nature sounds mode. | High | TBD | Draft |
| FR-024 | The system shall have recording and playback ability. | Low | TBD | Draft |
| FR-026 | The system shall have a reward system, i.e. screen time integration and timer access via special RFID tags. | Medium | TBD | Draft |
| FR-027 | The system shall manage multiple user profiles. | High | TBD | Draft |
| FR-028 | The system shall have an educational mode for learning languages or maths. | Medium | TBD | Draft |
| FR-030 | The system shall have an alarm or wake-up mode featuring fade-in of selected music and lighting levels. | High | TBD | Draft |
| FR-033 | The system shall resume an audiobook or podcast from where it stopped. | Low | TBD | Draft |
| FR-035 | Each further press shall extend a running sleep timer by 15 minutes, up to a total of 2 hours. The control may be a button, lever or similar. | Medium | Test: VT-006 | Agreed |
| FR-041 | The system shall fade out the audio over the last 30 s of the sleep timer. | Medium | Test: VT-006 | Agreed |
| FR-072 | Pressing stop shall cancel a running sleep timer. | Medium | Test: VT-006 | Agreed |

### 3.2 Inputs and outputs

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-003 | The system shall use RFID technology to identify the media to be played. | High | Test: VT-001 | Agreed |
| FR-005 | The system shall read multiple physical RFID form factors, including card and key tag styles. | High | Test: VT-001 | Agreed |
| FR-045 | One reader shall read both cards and tokens, each with its own way of being presented. A token shall link to a single track. A card shall link to an album of several tracks, or act as an adult card (FR-048). | High | Test: VT-001, VT-009, VT-010 | Agreed |
| FR-025 | The system shall use offline-first storage, SD card or similar. | High | Test: VT-023 | Agreed |
| FR-065 | The system shall have a stereo line output on two RCA connectors, for use as a source for a larger audio system. It does not carry Bluetooth audio. | High | Test: VT-016 | Agreed |
| FR-068 | A slide switch at the back shall mute the speakers. The line output shall not be affected. | High | Test: VT-016 | Agreed |

### 3.3 User interface

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-001 | The system shall be usable primarily by children aged 4 and above, right up to adults. | High | Test: VT-021 | Agreed |
| FR-002 | The system shall have a physical interface that allows the user to select, play and cue media. | High | Test: VT-021 | Agreed |
| FR-010 | The system mode shall be selected via a selector switch. In version 1 this is a two-position switch: Tokens and Radio. | High | Test: VT-015 | Agreed |
| FR-059 | Two separate lights shall show the card result: green when a card is read successfully, and red when a card is unreadable or not linked. For a red result, the system shall also play the "oops" sound and wait. | High | Test: VT-013 | Agreed |
| FR-060 | Indicators at the mode switch shall show which mode is active. | High | Test: VT-015 | Agreed |
| FR-071 | A row of progress lights shall show the current position among the tracks of an album, including when skipping forward or back. Not in version 1. | Medium | TBD | Draft |
| FR-018 | The system shall present a number of buttons as hot links to media, e.g. favourite songs or sound effects (yes, no, etc.). | Medium | TBD | Draft |
| FR-029 | The system shall have large interface buttons for interaction, with main buttons at least 10 mm across. | High | Measurement: VT-022 | Agreed |
| FR-032 | The system shall allow a child to use all on-device controls without adult help, including changing modes, cueing, playing and pausing songs, and adjusting volume, except for anything an adult has locked (FR-048). | High | Test: VT-021 | Agreed |
| FR-039 | The system shall have a physical cue that holds at least 3 fob tokens. The controller shall play the tokens in turn, without a further press of play, until the cue is empty. | High | Test: VT-003 | Agreed |
| FR-064 | The controller shall move the next token to the reader before the current track ends, so that it is ready to play. | High | Test: VT-012 | Agreed |
| FR-049 | While the cue is playing, the next button shall eject the current token and load the next one. There is no previous function for the cue: a played token is ejected, and must be put back in the cue to play again. | High | Test: VT-011 | Agreed |
| FR-050 | The system shall have a loop 1 button that repeats the current track until the user stops it. | Medium | Test: VT-019 | Agreed |
| FR-052 | The system shall have a loop button that repeats the current album or the radio set of songs until the user stops it. | Medium | Test: VT-019 | Agreed |
| FR-044 | The cue shall accept a 3D printed extension that makers can add to hold more tokens. | Medium | TBD | Draft |

### 3.4 Connectivity

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-016 | The system shall not require connection to the internet. | High | Test: VT-023 | Agreed |
| FR-017 | The system shall have a Bluetooth mode for playback of media from other devices. | High | TBD | Draft |

### 3.5 Power

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-036 | Version 1 shall play for at least 2 hours on a full battery at 60 dB(A), measured at 1 m. Louder playback may be shorter. | High | Test: VT-020 | Agreed |
| FR-037 | The system shall have a port for a recommended solar panel, to extend battery life. | Medium | TBD | Draft |
| FR-073 | Version 1 shall be charged by a separate plug-in power supply. | High | Test: VT-031 | Agreed |

### 3.6 Environment and enclosure

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-031 | The system shall be portable, for use in a bedroom, lounge, and backyard or park. Version 1 shall weigh no more than 3 kg and have a carry handle. | High | Measurement: VT-028 | Agreed |
| FR-038 | The enclosure shall meet IP40 for the prototype. Later versions shall not need more than IP51. | High | Test: VT-024 | Agreed |
| FR-042 | The system shall have an adult-only panel. The SD card, USB ports, maximum volume control and other adult-only items shall be accessible only through it. The fastening method is not specified here. | High | Inspection: VT-018 | Agreed |
| FR-048 | An adult card shall authorise adult-only adjustments, such as mode lockout. Authorisation shall end when the card is removed. | Medium | TBD | Draft |
| FR-055 | Adult cards shall be created only from behind the adult-only panel. Creating a new one shall cancel the old ones. | Medium | TBD | Draft |
| FR-043 | The electronics shall be inside the enclosure, and cards and tokens shall stay outside it, read without contact through the enclosure wall. | High | Test: VT-024 | Agreed |

### 3.7 Performance and timing

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-062 | The system shall respond to a button press, including starting and stopping sound, within 0.5 s, with a target of 0.2 s. | High | Test: VT-007 | Agreed |
| FR-070 | The gap between the end of one fob track and the start of the next in the cue shall be no more than 1 s. | High | Test: VT-003 | Agreed |

### 3.8 Safety and compliance

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-022 | The system shall limit volume to a maximum that an adult sets with a physical control inside the adult-only panel (FR-042). The child's volume control shall work in software, below that maximum. | High | Test: VT-008 | Agreed |
| FR-069 | With the adult maximum volume control at its highest setting, the sound level 1 m from the speakers shall be between 80 and 90 dB(A). | High | Test: VT-008 | Agreed |
| FR-074 | The battery module shall protect against overcharge, over-discharge, short circuit and overheating. | High | Inspection: VT-029 | Agreed |
| FR-075 | The build instructions shall say that an adult must fit the battery cells. The cells shall be enclosed so that a child cannot reach them. | High | Inspection: VT-030 | Agreed |

### 3.9 Firmware updates

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-063 | Firmware shall be updated from a PC over a USB cable. | High | Test: VT-025 | Agreed |

### 3.10 Assembly, cost and volume

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-019 | The system shall be composed of commercial off-the-shelf components, 3D printed parts, or components that can be ordered precut, for accessibility and simplicity. | High | Inspection: VT-026 | Agreed |
| FR-020 | Part selection shall be secondary to functionality. | - | - | Withdrawn: not testable, kept as a design principle (DD-006) |
| FR-066 | All purchased items for one player, including cells, tokens and SD card but not 3D printing, shall cost no more than AUD 300, with a target of AUD 200. | High | Inspection: VT-026 | Agreed |
| FR-067 | The design shall be published as open source files that makers can download and build for themselves. | High | Inspection: VT-026 | Agreed |

### 3.11 Companion app

| ID | Requirement | Priority | Verification | Status |
|----|-------------|----------|--------------|--------|
| FR-014 | The system shall have a companion Windows app for management of the media library on the device, association of RFID codes, and other settings. | High | TBD | Draft |
| FR-057 | The system shall send detected tag IDs over USB to the companion app, so that they can be matched to media. | Medium | TBD | Draft |
| FR-021 | The companion app for media management shall have access control. | Low | TBD | Draft |
| FR-034 | Only an adult shall be able to load new media onto the device and associate it with an NFC tag. | High | Inspection: VT-018 | Agreed |

### 3.12 Version 1 verification tests

IDs follow the same rules as requirement IDs.

| ID | Requirements | Test | Pass condition |
|----|--------------|------|----------------|
| VT-001 | FR-003, FR-005, FR-045 | Present 5 cards and 5 fobs, 20 times each. | At least 198 of 200 are read correctly and none is misread. |
| VT-002 | FR-007 | Play an album of test tracks 5 times. Linked cards are not needed. | Every track plays, in order, each time. |
| VT-003 | FR-006, FR-039, FR-070 | Load 3 linked fobs and press play once. Repeat 10 times. | The correct songs play in order, with gaps of 1 s or less. |
| VT-004 | FR-047, FR-053 | Insert, then remove, a card while a fob is playing. Repeat 20 times. | Sound stops, and nothing plays until play is pressed. |
| VT-005 | FR-008, FR-061 | Start radio mode with fobs in the cue. | Radio songs play and no fob is moved. |
| VT-006 | FR-011, FR-035, FR-041, FR-072 | Press the sleep timer once, then once more. Separately, start the timer, press stop, then play. | Sound fades over the last 30 s and stops 60 minutes after the first press, within 10 s. After stop, the timer no longer ends playback. |
| VT-007 | FR-062 | Time 20 button presses that start or stop sound, using slow-motion video with sound or an onboard debug timer. | Every response is within 0.5 s. Record how many meet the 0.2 s target. |
| VT-008 | FR-022, FR-069 | Set the child's volume to full. Measure the sound level at 1 m with a phone app, at several adult settings including the highest. | The level never exceeds the one the adult set. At the highest setting it is 80 to 90 dB(A). |
| VT-009 | FR-004, FR-040, FR-045 | Link 5 new tags over USB, then restart the player. | Each tag ID is shown correctly, and each tag plays the right media after the restart. |
| VT-010 | FR-045, FR-046 | With an album card in place, use play, stop, next and previous, then remove the card. | Each control works, and removing the card stops the sound. |
| VT-011 | FR-049, FR-053 | Press next while a token plays. Separately, interrupt a token with a card, remove the card and press play. | The next token loads. After the card is removed, the loaded token plays from its beginning. |
| VT-012 | FR-064 | Play 3 tokens in a row. | Each next token is at the reader before the current track ends. |
| VT-013 | FR-054, FR-059 | Present an unlinked token, an unlinked card and a good card. | Token: "oops" sound, ejected, next one plays. Unlinked card: red light and "oops" sound. Good card: green light. |
| VT-014 | FR-008, FR-056, FR-061 | In radio mode, use next and previous, then insert a card. Repeat with an empty radio folder. | The buttons work, the card interrupts, and the empty folder gives the "oops" sound. |
| VT-015 | FR-010, FR-060 | Switch modes 10 times. | The mode and its indicator match the switch every time. |
| VT-016 | FR-065, FR-068 | Connect an external audio system to the line output and mute the speakers. | Both channels play on the external system, and the speakers are silent. |
| VT-017 | FR-058 | Play MP3 files at 128, 192 and 320 kbps. | All play without conversion or audible faults. |
| VT-018 | FR-034, FR-042 | Inspect the player with the adult-only panel closed. | The SD card, USB ports and maximum volume control cannot be reached. |
| VT-019 | FR-008, FR-050, FR-052 | Use loop 1 on a token, a card and the radio, and loop on a card and the radio. | The right track or set repeats at least 3 times, and stops repeating when loop is turned off. |
| VT-020 | FR-036 | Play continuously from a full battery at 60 dB(A), measured at 1 m. | It plays for at least 2 hours. |
| VT-021 | FR-001, FR-002, FR-032 | Show 3 children aged 4 to 6 once, then ask each to play a token, play a card, pause and change the volume. | Each child manages all four without help. |
| VT-022 | FR-029 | Measure the main buttons. | Each is at least 10 mm across. |
| VT-023 | FR-016, FR-025 | Run the other tests with no network available. | Everything works. |
| VT-024 | FR-038, FR-043 | Try to push a 1 mm wire into every gap around the electronics. | The wire does not enter, and cards and tokens stay outside. |
| VT-025 | FR-063 | Update the firmware from a PC over USB. | The new version runs and the tag list is kept. |
| VT-026 | FR-019, FR-066, FR-067 | Review the parts list and the published files. | Purchased items cost AUD 300 or less. All parts are off the shelf, printed or precut. All build files are included. |
| VT-027 | FR-008 | Play a radio folder of 10 songs through, twice. | Each song plays once per run, and the order differs between runs. |
| VT-028 | FR-031 | Weigh the complete player with its battery, and lift it by the handle. | It weighs 3 kg or less, and the handle holds it. |
| VT-029 | FR-074 | Check the datasheet of the chosen battery module. Do not test by abusing the cells. | All four protections are listed. |
| VT-030 | FR-075 | Read the build instructions, and inspect the closed player. | The adult-only instruction is present, and the cells cannot be reached. |
| VT-031 | FR-073 | Charge a flat battery with the plug-in power supply. | It reaches a full charge. |

## 4. Out of scope

| Item | Reason |
|------|--------|
| Beach use | Outdoor use is scaled back to the backyard or park (FR-031). |
| Sealing above IP51 | Not needed for backyard or park use (FR-038). |
| Headphone output in version 1 | Version 1 uses speakers. The line output has RCA connectors so it is not mistaken for headphones (FR-065). |
| Bluetooth audio on the line output | A phone can connect to the larger system directly (FR-065). |
| Selling kits or finished units | The design is for makers to build for themselves (FR-067). |

## 5. Open questions

Every TBD in this document has an entry here. Answered questions stay listed,
with the answer or a link to the requirement or decision.

| ID | Question | Affects | Status |
|----|----------|---------|--------|
| OQ-001 | Who manages the alarm, user profiles and rewards: adult, child or both? (Answered: age range, FR-001; child controls, FR-032; adults only for new media and tag links, FR-034, and the volume limit, FR-022.) | 2.3, FR-026, FR-027, FR-030 | Part answered |
| OQ-002 | How many listeners, at what distance, and for how long? (Answered: a kids' player used indoors and in a backyard or park, including parties, FR-031.) | 2.4, FR-031, FR-036 | Part answered |
| OQ-003 | Is Wi-Fi allowed for local use, such as file transfer from the companion app? (Bluetooth answered: allowed, FR-017.) | 3.4, FR-014 | Part answered |
| OQ-004 | What is the verification method and pass condition for each remaining draft requirement? (Answered: version 1 tests, section 3.12.) | All Draft requirements | Part answered |
| OQ-005 | What priority does each requirement have? | All | Answered: all rated; FR-020 is a design principle, DD-006 |
| OQ-006 | How are modes selected in later versions, when there are more than two? A continuous-turn encoder is a candidate, but it has no fixed positions. Which functions are modes, and which start from a tag? (Answered: two-position switch with indicators in version 1, FR-010, FR-060, DD-010.) | FR-010 and all modes | Part answered |
| OQ-007 | In later versions, what must the screen show, and to whom, given that the youngest users may not read? (Answered: no screen in the first release, DD-009; learn mode needs a larger screen with navigation, FR-051.) | FR-002, FR-051, 3.3 | Part answered |
| OQ-008 | How does the cue work, and what happens with tokens that cannot be used? | FR-039, FR-046 | Answered: FR-039, FR-044, FR-049, FR-054, FR-059, DD-002 |
| OQ-009 | What is stored per user profile, and how does a child who cannot read switch profile? | FR-027 | Open |
| OQ-010 | How do audiobook and podcast modes differ from album playback, and from each other (e.g. resume position, episode order)? How do podcasts get onto an offline device? | FR-012, FR-013 | Open |
| OQ-011 | How does the reward system work? What does "screen time integration" connect to, and what does a reward tag unlock? | FR-026 | Open |
| OQ-012 | How is the clock set, and must it keep time with the battery flat or removed? How is the alarm set? | FR-030 | Open |
| OQ-013 | Where in the 80 to 90 dB(A) range should the design aim? Does the knob also limit Bluetooth? Search results for [ISO 8124-1](https://pmc.ncbi.nlm.nih.gov/articles/PMC3924436/) give 85 dB for general toys; the current edition and its measuring distance are not yet checked. (Answered: range and method, FR-069; no headphone output in version 1; adult sets a physical maximum, FR-022, DD-005.) | FR-017, FR-022, FR-069 | Part answered |
| OQ-014 | Does the companion app load media over USB, a removed SD card, or wirelessly? (Answered: at first, an adult copies files to the SD card, FR-040; the app receives tag IDs over USB, FR-057.) | FR-014, FR-025 | Part answered |
| OQ-015 | What is recorded (voice messages, stories), for how long, and can a recording be linked to a tag? | FR-024 | Open |
| OQ-016 | What does a session in educational mode look like, and who creates the content? | FR-028 | Open |
| OQ-017 | How many hot link buttons are there, and are they reassignable? (Answered: main buttons are at least 10 mm across, FR-029.) | FR-018 | Part answered |
| OQ-018 | Which requirements are in the first release? | 2.5 | Answered: section 2.5 |
| OQ-019 | Is Bluetooth only for receiving audio, or also for sending to headphones and speakers? Do volume limits, sleep timer and rewards apply to it? | FR-017 | Open |
| OQ-020 | Can the MP3 shield support resume or recording, if they are added later? The pages read so far mention neither. Check the MY1690X datasheet. (Both are Low priority.) | FR-024, FR-033 | Open |
| OQ-021 | Which controller suits the full feature set: Arduino UNO or the Thing Plus ESP32 WROOM (WRL-15663)? | FR-014, FR-027, all | Open |
| OQ-022 | Can the controller set the volume, input source and mute of the ZK-502C (DFR0803)? The vendor page mentions only a knob. If it cannot, the child's software volume, sleep timer and alarm fade-in may not act on Bluetooth audio. | FR-011, FR-017, FR-022, FR-030, FR-041 | Open |
| OQ-023 | Which battery module: BCPB3 (5 cells, 14 to 21 V outputs) or BCPB2 (3 cells, 12 V)? Owner to test. With BCPB3, does the amplifier run directly from the battery, replacing the 12 V rail in DD-004? For either: can it charge while playing? The NFC module takes 3.3 to 5.5 V, so a step-down supply is needed with both. | 3.5, DD-004 | Open |
| OQ-024 | What drop height, temperature range and direct sun must it survive? (Answered: no beach use; IP40 for the prototype, IP51 at most, FR-038.) | FR-031, FR-038 | Part answered |
| OQ-025 | What battery size is needed? To be set later by the owner. (Answered: 2 hours at 60 dB(A), FR-036; plug-in power supply for version 1, FR-073.) | FR-036, FR-073 | Part answered |
| OQ-026 | Which solar panel is recommended, and does it suit the battery module? For the BCPB2, one [retailer](https://www.soundimports.eu/en/ps-bc12111.html) gives the charging input as both 5 to 24 V and 15 to 24 V; [another](https://www.audiophonics.fr/en/power-supply-kits/wondom-ps-bc12111-bcpb2-battery-bms-power-supply-charger-module-lithium-18650-with-protections-p-13079.html) gives 15 to 24 V. | FR-037, OQ-023 | Open |
| OQ-027 | What wall thickness still gives reliable reads for every token type? The reader's maximum range is listed as "&ge;10 mm", depending on tag size. (Answered: electronics inside, tokens outside, FR-043.) | FR-038, FR-043 | Part answered |
| OQ-028 | Does the companion app need its own access control (FR-021, Low)? (Answered: SD card behind the adult-only panel, FR-042; adult cards, FR-048, FR-055.) | FR-021, FR-034 | Part answered |
| OQ-029 | Does the ZK-502C make a loud pop when powered on with its knob set high? Owner to test. If so, how is it prevented? | FR-022 | Open |
| OQ-030 | Can the reader read a card while a fob is still at the reader? Owner to test. One user on an [NXP forum](https://community.nxp.com/thread/481864) reports unreliable reads with two tags on a PN532. (Answered: a sensor detects the card, FR-047; the system waits after card removal, FR-053.) | FR-045, FR-047 | Part answered |
| OQ-031 | What keeps the tag list in step with the files on the audio card? (Answered: text file in the controller's memory, edited over USB, FR-040, DD-013; learn mode later, DD-008; IDs sent over USB, FR-057.) | FR-040, FR-051, FR-057 | Part answered |
| OQ-032 | How does the sleep timer work? | FR-011 | Answered: FR-011, FR-035, FR-041; stop cancels it, FR-072 |
| OQ-033 | Does loop 1 repeat the track, and what repeats an album? | FR-050, FR-052 | Answered: loop 1 repeats a single track, FR-050; loop repeats an album or the radio set, FR-052 |
| OQ-034 | Must the device play MP3 files directly? | FR-058 | Answered: yes, FR-058. The Tsunami does not meet this as listed; the MY1690X does. |
| OQ-035 | In radio mode, are fobs in the cue ignored? How is radio mode selected? | FR-008, FR-010 | Answered: yes, FR-061; by the mode switch, FR-010 |
| OQ-036 | When a token is replayed after a card is removed, does it start from the beginning or continue? | FR-053 | Answered: from the beginning, FR-053 |
| OQ-037 | How early should the next token be moved to the reader? (Answered: after a card interrupts, play starts the token now at the reader, not the interrupted track, FR-053.) | FR-053, FR-064 | Part answered |
| OQ-038 | Which cheaper equivalents suit the published design? (Answered: AUD 300 limit covers all purchased items but not printing, FR-066, DD-012.) | FR-066, 1.2 | Part answered |
| OQ-039 | Is the line output in version 1, does it carry Bluetooth, and do the speakers mute? | FR-065, FR-068 | Answered: yes, split before the amplifier, DD-011; no Bluetooth, FR-065; speakers mute with a slide switch, FR-068 |
| OQ-040 | How fast can the playback board start and stop? To be measured. (Answered: target 0.2 s, limit 0.5 s, FR-062, with button lights as the fallback, DD-014.) | FR-062 | Part answered |
| OQ-041 | Are the USB ports behind the adult-only panel? | FR-034, FR-042, FR-063 | Answered: yes, FR-042 |
| OQ-042 | What makes version 1 portable? | FR-031 | Answered: 3 kg at most, with a carry handle, FR-031 |
| OQ-043 | What battery safety is required? | 3.5, 3.8, FR-067 | Answered: FR-074, FR-075 |

## 6. Glossary

| Term | Meaning |
|------|---------|
| Adult-only panel | A closed part of the enclosure that gives access to items a child should not change. |
| Adult card | A card that authorises adult-only adjustments while it is in place. |
| Card | A credit card size item with a tag. It works like a CD, linked to an album of several tracks, or as an adult card. |
| Cue | A physical stack of tokens, played one after another. |
| Fob | Another name for a token. |
| Tag | The RFID/NFC chip and antenna inside a card or token. |
| Token | A small disc-shaped key fob with a tag, linked to a single track. |
