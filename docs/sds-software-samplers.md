# Software samplers that speak SDS

Researched 2026-12-30. Question: is there an independent software sampler, ideally a plugin, that CyberSample's
File > Get / Send can be tested against?

**Answer: yes, but only as firmware emulators.** No conventional plugin sampler was found that documents the MIDI Sample
Dump Standard (SDS). Two run the original firmware of hardware that has it: an Akai S3000XL and an Elektron Machinedrum UW. Neither includes
the firmware. **Get and Send both work against the S3000XL (OS 2.00) in MAME**, results below. The Machinedrum is untested.

Labels: *source* = read in the code at the commit given; *manual* = the hardware's manual; *untested* = nobody here has run it.

## Candidates

| | Gearmulator MD/MM (Machinedrum UW) | S3000XL-VST (Akai S3000XL) |
|---|---|---|
| Repo, commit read | `joelanders/gearmulator-md-mm` 2d66111 | `Tuth/S3000XL-VST` d4a5042 |
| Formats | VST3, AU, standalone; CLAP is a build option | VST3, AU |
| SDS in the firmware | Yes, receive and send (manual) | Yes, receive and send (manual) |
| Handshake | Closed loop, falls back to open loop (manual) | Closed loop with error correction (manual) |
| SDS shown working in the emulator | Receive only: the repo has a test that loads samples into the real firmware over SDS, with ACKs and retries (source; not run here) | Yes, both ways, in plain MAME (tested here). The plugin itself is untested |
| SysEx from host to firmware | Yes (source) | Yes, raw bytes to the emulated UART (source) |
| SysEx from firmware to host | Yes (source) | Yes, reassembled F0..F7, up to 64 KB (source) |
| Bit depth | Accepts any, plays at 12 bit (manual); the emulator's own file sender allows 8-28 (source) | 16 bit; accepts lower, truncates when sending to a lower-bit sampler (manual) |
| Loop points | SDS header loop fields; what the firmware keeps is untested | Kept, both ways (tested) |
| Sample rate | Not stated in the manual sections read | Not stated in the manual pages read |
| Sample numbers | 48 ROM slots (MKII), 32 (MKI) | By order in memory from 0. A Send to a used number is added as a new sample (tested) |
| Device number | Reacts to all, replies as 0 | "Exclusive channel"; must match on both sides |
| You must supply | Machinedrum UW flash image | S3000XL firmware ROM and `hd61830.bin` (LCD ROM) |

**Use MAME's S3000XL as the test target**; it works today. The Machinedrum is the next independent implementation to try, and its
standalone app needs no plugin host.

For Get, it is not established that the Machinedrum answers a remote dump request (`F0 7E dd 03 ...`). If it does not, start
SEND from its Sample Manager while CyberSample is waiting for the header.

## Results: CyberSample against a real Akai S3000XL OS

Run 2026-12-30. `CYBR160.PRG` (v1.60) in Hatari 2.6.1 (EmuTOS 1.3, real speed), joined by ALSA virtual MIDI ports to MAME 0.285
`s3000xl` running Akai OS 2.00. No plugin or plugin host is involved. After each step a separate program read the sample back
out of the Akai over SDS and compared it word for word.

| Test | Result |
|---|---|
| Get sample 0 (256 words, 16 bit, 44.1 kHz, loop 24-192) | **Pass.** Closed loop, every packet ACKed, identical to a separate read |
| Send it to empty slot 4, 16 bit | **Pass.** Akai's copy: 0 of 256 words differ; length, period, loop points and mode all kept |
| Send to slot 5, 12 bit | **Pass at 12 bit.** Largest difference 15 of 65536, as expected when the low 4 bits are dropped |
| Send to slot 1, which already held a sample | **Not overwritten.** The Akai kept sample 1 and stored the new one, correctly, as sample 6 |

What the Akai does on the wire:

* Answers a remote dump request, so Get needs nothing pressed on the Akai. No reply for a sample that does not exist.
* **Replies WAIT, then ACK, to every Send header.** v1.60 took the WAIT as permission to start. It got away with it because
  the ACK arrived before the first packet went out (2 ms after the WAIT in the first Send).
* If nothing ACKs its header, it waits about 3 s and then sends open loop.
* Loop points do travel in the standard SDS header, contrary to how the manual reads.

Also seen: CyberSample's "12 bit" Send fills 14 bits instead of leaving the last 2 at zero. The Akai ignored them.

**MIDI waiting when the emulated ST powers on locks it up, with or without CyberSample.** The Akai sends three short SysEx
messages at power-on. If they are already in Hatari's `--midi-in` FIFO when it starts, keyboard and mouse stay dead. The bare
EmuTOS 1.3 desktop does the same, so the cause is in EmuTOS or Hatari 2.6.1. The same bytes 5 s into the boot, or later, do no
harm. Start Hatari first, or hold the sampler's MIDI back until the ST has booted.

MAME flags `s3000xl` as "not working" overall. It needs `s3000xl_v2_0.bin` and `hd61830.bin`, the LCD font. The OS draws its screen
as graphics, so a 1472-byte dummy font file was enough; MAME warns about it at startup. MAME has no TX16W.

Not tested: long samples, 1.50 and 1.06 firmware.

### A damaged packet, before and after the handshake fix

One bit of packet 3 was flipped between the ST and the Akai during a Send. The Akai answered NAK both times.

| Build | What it did next | Akai's stored copy |
|---|---|---|
| v1.60 | sent packet 4 | wrong: the damaged word was kept, with no warning on either side |
| with the fix | sent packet 3 again | exact: 0 of 256 words differ |

The first three tests above were repeated with the fixed build, with the same results.

## Do hosts pass SysEx?

The host does not rule out the plugin route. SDS messages are also small: 127 bytes at most.

* **REAPER** passes SysEx to plugins. The track must receive all MIDI channels, or SysEx is not delivered.
* **VST3 output had a real bug, in JUCE rather than the host.** JUCE removed `F0`/`F7` from outgoing SysEx, so it arrived broken in
  REAPER and Cubase. Present in JUCE 7.0.9, fixed by 8.0.0 (source, `juce_VST3Common.h`). The JUCE fork used by
  Gearmulator MD/MM has the fix. S3000XL-VST does not state its JUCE version: build it with 8.x.
* **FL Studio**: an old forum report says plugins can send SysEx but not receive it. Not checked against a current version.
* **Cubase**: affected by the same JUCE bug, and has its own SysEx MIDI filter to turn off.

A round trip through a host adds at least an audio buffer each way. CyberSample's timeouts are loop counts (#23), so use
small buffers and run Hatari at real speed (`--fast false` in `run_loopback.sh`), or a slow reply can look like none.

## Ruled out or unproven

| Software | Why |
|---|---|
| Ensoniq EPS-16 Plus Emulator (`dudumil`) | Its VST3 discards all outgoing SysEx (source, `send_midi_out`), so no handshake is possible. The standalone does send it. A 1988 review says the original EPS had no SDS; the 16 Plus was not confirmed either way |
| Sonic Charge Cyclone (Yamaha TX16W) | Runs Typhoon 2000, which does have SDS on real hardware, and needs no ROM. But the developer says Cyclone has no SDS support, and it sends no MIDI output at all, so there can be no ACK. A user who tried sending SDS to it got nothing |
| CWITEC TX16Wx | A modern sampler inspired by the TX16W, not an emulator. No SysEx, SDS or handshake text in the Windows VST2 DLL v2.0.1301, and no SDS mention found online. That is evidence, not proof; current 3.x builds were not inspected |
| Moduledrum | Machinedrum voices only: no sequencer or sample memory, and ROM machines are silent |
| VMPC2000XL | Supports only 2-byte SysEx events (its issue #360) |
| Retromulator "Akai S1000" | An SFZ engine, not Akai firmware |
| SECTOR-9 | Reads sampler disks; no SysEx transfer code found |
| E-MU Emulator X | Its MIDI chart lists Sample Dump Standard as "No" |
| Vintage Emulator Studio (Autodafe) | Includes MAME's S2000, S3000, S3000XL and MPC3000. MIDI/SysEx output not checked: a possible third candidate |
| Kontakt, HALion and similar | No documentation of SDS found. Their manuals were not all read, so this is "none found", not proof |

## Librarians: useful without any ROM

These are computer-side tools, not samplers, but they are independent SDS implementations.

* **Elektron C6** (Windows, old macOS): sends WAV/AIFF over SDS with optional handshake and records incoming SDS to WAV or AIFF.
  The quickest first test. Its manual does not say that it ACKs while recording or that it answers dump requests.
* **AKAISDS** (`neufena`, cross-platform Python): sends and receives, including a generic SDS mode. It expects to be the
  master talking to a sampler, so two masters may not connect.
* **Sound Forge**: a 2016-era report says it still supported SDS then. Current versions not checked.

## Send and the handshake

Releases up to v1.61 treated any 6-byte answer as permission to go on. Measured at real speed, with a sampler that changed its answer to packet 2 (v1.61 failed the same three cases):

| Answer to packet 2 | Correct sender | v1.60 |
|---|---|---|
| nothing (control) | times out | sent packet 3 after 4.21 s |
| NAK | sends packet 2 again | sent packet 3 after 0.07 s; packet 2 never resent |
| WAIT | pauses until ACK | sent packet 3 after 0.07 s |
| CANCEL | stops | sent packet 3 after 0.06 s |

Fixed after v1.61 (`get_handshake` in `src/GET.C`) and tested by `tests/midi/run_loopback.sh --send-fault nak|wait|cancel`; see
`midi-loopback.md`.

CyberSample's own limits: device 0-15, sample 0-127, receives 8-21 bit, sends 12 or 16 bit.

## Tests still to run

1. Hatari MIDI in/out <-> virtual MIDI ports <-> Gearmulator MD standalone, device 0, Hatari at real speed.
2. Send a 16-bit sample to a free slot. Record: slot filled, length, handshake log.
3. Get it back. Compare sample data, period, loop points and mode.
4. Repeat inside REAPER with the VST3, then with S3000XL-VST.

| Target | Get | Send | Notes |
|---|---|---|---|
| Gearmulator MD standalone | not run | not run | needs flash image |
| Gearmulator MD VST3 in REAPER | not run | not run | needs flash image |
| MAME `s3000xl`, OS 2.00 | **pass** | **pass** | see Results |
| S3000XL-VST in REAPER | not run | not run | needs firmware and LCD ROM |

## Sources

* Gearmulator MD/MM: https://github.com/joelanders/gearmulator-md-mm (`source/elektron/md/mdLibTest/sdsFirmwareTest.cpp`,
  `source/framework/juce/jucePluginLib/processor.cpp`)
* MAME S3000 driver: https://github.com/mamedev/mame/blob/master/src/mame/akai/s3000.cpp
* S3000XL-VST: https://github.com/Tuth/S3000XL-VST (`Source/PluginProcessor.cpp`)
* Machinedrum manual, OS 1.63: https://www.elektron.se/media/2024/09/machinedrum_manual_OS1.63.pdf
* Machinedrum SPS-1UW manual, Sample Manager: https://www.manualslib.com/manual/879414/Electron-Machinedrum-Sps-1.html?page=75
* S3000XL manual, MIDI sample dumps: https://www.manualslib.com/manual/797868/Akai-S3000xl.html?page=241 (and 242)
* REAPER SysEx to plugins: https://forum.cockos.com/showthread.php?p=2525126
* JUCE VST3 SysEx bug: https://forum.juce.com/t/juce-vst3-sysex-midi-bug/58893 and
  https://forum.juce.com/t/some-info-re-sending-out-midi-system-exclusive-messages-from-a-vst3/38662
* FL Studio report: https://forum.cockos.com/showthread.php?t=172759
* EPS-16 Plus emulator: https://github.com/dudumil/Ensoniq-EPS-16-Plus-Emulator (`plugin/source/eps16_plugin.cpp`)
* Cyclone, no SDS: https://soniccharge.com/forum/topic/432 ; no MIDI output: https://soniccharge.com/forum/topic/431?page=all
* Typhoon's SDS support: http://www.pierregander.com/typhoon/typhoon1.html
* TX16Wx manual: https://www.slideshare.net/slideshow/tx16-wx-user-manual/52002631
* EPS review, 1988: https://www.muzines.co.uk/articles/ensoniq-eps/371
* Moduledrum: https://github.com/chriskrofchak/moduledrum
* VMPC2000XL SysEx: https://github.com/izzyreal/mpc/issues/360
* Retromulator: https://github.com/reales/retromulator
* SECTOR-9: https://github.com/NutsoSix/sector9
* Emulator X manual: https://cf3.zzounds.com/media/EmulatorX-53d416398a996197bf77db39d81acb5d.pdf
* Vintage Emulator Studio: https://synthanatomy.com/2026/09/autodafe-ves-a-free-vintage-emulator-studio-plugin.html
* C6 manual: https://www.manuallib.com/download/2023-10-14/C6%20SysEx%20Tool%20User's%20Manual.pdf
* AKAISDS: https://github.com/neufena/AKAISDS
* Sound Forge: https://gearspace.com/board/electronic-music-instruments-and-electronic-music-production/1108128-sample-transfer-akai-samplers-what-software.html
