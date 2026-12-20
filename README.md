[![License](https://img.shields.io/badge/license%20-%20GNU_GPLv3-GPLv3?color=blue)](https://github.com/PE5PVB/PAL-sign/blob/main/LICENSE)

# PAL-sign
Advanced CVBS PAL test card generator, built around an RP2350 and an ADV7391 video encoder

A standalone hardware test card generator for anyone working with analogue television: an ATV contest, aligning a transmitter or receiver, or just needing a proper PAL B/G composite signal on the bench. Twenty-six built-in test cards, generated in real time and sent out as CVBS, no PC required to run it.

<p align="center"><img src="images/pal-sign-board.png" width="420" alt="The assembled PAL-sign board"><br><i>The assembled board: three buffered composite video outputs on BNC, each with its own 75 ohm driver, USB-C and a DC jack, the ML2032 backup cell of the real-time clock, and the headers for the front panel and the PCM1808 ADC.</i></p>

## Features
- Twenty-six built-in test cards: PM5644 (4:3 and 16:9) and the monochrome PM5644 Indian Head monoscope, BBC Cards F/G/W, FuBK (full, simple and 16:9), EBU colour bars and black & white, the ADV7391's own internal colour bars, Crosshatch, Multiburst, Pulse & Bar, sin(x)/x, Mixed bars, Picdream, a BATC card and the BATC Legacy card of the BBC Micro era, four ATV Contest pages with callsign, contest number, locator and frequency, a TVE card and an analogue TV clock
- Fourteen Custom slots for your own pictures, uploaded from the PC tool
- BBC Test Card F and W can each show a photo of your own instead of the original, centred and uploaded from the PC tool
- Teletext, WSS aspect ratio signalling and Insertion Test Signal (ITS) support
- A slideshow with a fade between pictures
- A scrolling ticker band, colour, speed and size configurable per card
- An on-device menu on its own screen, driven by a rotary encoder, so every setting is reachable without a PC
- Optional PCM audio: with a PCM1808 ADC attached, two extra cards embed stereo sound in the picture itself (see "PCM audio" below)
- A real-time clock with a backup cell on the board (RV-3028-C7 or RV-3032-C7), so date and time survive a power cut; the on-screen clocks follow summer time automatically if you let them
- A Windows configurator to upload your own pictures and change every setting from a PC; it reconnects to the port it used last time

## Controls and settings
Everything below is reachable from the on-device screen and knob, or from the PC tool; the two show the same settings.

### The screen and the knob
A small screen and a rotary encoder on the front, entirely optional: unplug that panel and the firmware skips it and keeps generating video (a pin on the flatcable tells it whether the panel is there). Turning the knob steps through the list of cards without touching what is on air; pushing switches to the highlighted one.
- A short press opens a menu for the card currently shown, with everything specific to that one card.
- A press held for about two seconds opens the System menu instead, with everything that is not tied to one card.
- The menu closes itself after a minute of no input.
- Holding the knob down while powering the board on starts a five-second on-screen countdown; holding through the whole countdown runs a full factory reset (every setting back to its default) once it finishes, releasing early cancels it.

### The per-card menu (short press)
What is offered depends on the card: one with no room for a ticker will not offer one, and one with no clock box will not offer a colour for it. Between them, the cards can offer:
- Enabled: whether stepping through the cards can land on this one; a disabled card keeps its settings, it is just skipped
- Ticker: off, solid or transparent (transparent only on a built-in card, an uploaded photo has no room budget for it), its vertical position, speed and direction, one of five sizes and four fonts, and its colour
- Aspect ratio: nine WSS modes, off, 4:3 full frame, 14:9 letterbox (centred or at the top), 14:9 full frame, 16:9 letterbox (centred or at the top), 16:9 anamorphic, and a wider-than-16:9 letterbox, switching the ADV7391's own wide screen signalling to match
- The first and second identification lines: shown or hidden, and their own colour
- Moving line on/off and one-way sweep time on cards with a line box. The default is 1 second each way. Choose 0.5 to 10 seconds in 0.5-second steps. Over USB, send `K`, wait for `[cfg] type`, then send `card.1.sweepms=2000` followed by a newline for a two-second sweep on PM5644. Send `*` to save.
- The insert boxes (a running clock, or fixed text instead): off, time only, date and time, or the fixed text
- The text font used for all of the above
- A handful of card-specific extras: the PM5644 16:9's chroma test bars, Test Card G's AP2 variant, the ATV Contest pages' three lines (callsign, locator, frequency) and contest number, each of the four pages on its own, BATC Legacy's third text line, and BBC Test Card F/W's own switch for a custom photo instead of the original

### Original (PT8633)

On PM5644 4:3, enable **Moving line** and **Original (PT8633)** for a right-to-left pulse that repeats every 4.42 seconds. Turning Original off restores the adjustable back-and-forth sweep. The configurator offers this switch on cards reporting `own=9`. Over USB, use `card.1.option=1` for Original or `card.1.option=0` for adjustable motion through the same `K` command as above. Save with `*`.

The reference is the archived PT8633 V63 design. The [address counter](https://github.com/KarstenHervoeHansen/PTV/blob/aa169cac40d4fee87b41b449101e41e98e928121/PT5230/Back-up_PTV_brandskab/PT5210_5230%20generator%20sw/PT8633/Disk%203/V63/RAMADRDA.TDF#L29-L37) advances by two words per [MOVEBIT edge](https://github.com/KarstenHervoeHansen/PTV/blob/aa169cac40d4fee87b41b449101e41e98e928121/PT5230/Back-up_PTV_brandskab/PT5210_5230%20generator%20sw/PT8633/Disk%203/V63/D1V63V4.RPT#L1427-L1430). At 50 PAL fields per second, addresses 500 through 940 give 221 positions. The [PT8633 pulse data](https://github.com/KarstenHervoeHansen/PTV/blob/aa169cac40d4fee87b41b449101e41e98e928121/PT5230/PT8633/TPD/PROMS.STD/00206635.BIN) at 0xB000 supplies the five luma samples, rounded to eight bits. The G00 has a 227-sample black plateau (246 through 472). The locator and the 221-position pulse path share the upper identification line’s centre, with room for both edges of the pulse. The PC preview runs on its own clock.

### Optional PT5300 (PT8633) text

The standard build keeps the four existing fonts. To add the PT8633 lettering for identification, date, time and other card text, use a local checkout of the [PTV design archive](https://github.com/KarstenHervoeHansen/PTV/tree/aa169cac40d4fee87b41b449101e41e98e928121/PT5230/PT8633/TPD). From the root of PAL-sign run

```sh
python3 Firmware/tools/extract_pt8633_font.py /path/to/PTV
cd Firmware
pio run
```

The script verifies the V64 PROM `00206662.BIN` and reads the character addresses from `D1TABLES.C` in `00206635.130.zip`. It generates `Firmware/src/pt8633_font.inc` locally. Keep this file out of Git. To return to the standard build, remove the generated file and rebuild from clean.

Select **PT5300 (PT8633)** under **Text font** on the board or in the configurator. For PM5644 over USB, set `card.1.textfont=4` using the same procedure as above. The setting is independent of the moving line. Native-size card text uses filtered edges. Scaled text and the USB preview use a binary mask. The ticker retains its four original choices.

### The System menu (long press)
- Text: the first and second identification line, the ticker message, and the fixed text an insert box shows instead of a running clock
- Switches: teletext, ITS (Insertion Test Signal), VBI, and automatic summer time
- Two cycles: the ADV7391's luma and chroma filter presets
- The screen's own brightness
- The date and time, set field by field, kept automatically in step with summer time if that switch is on
- Enabling or disabling any of the cards, without touching what is currently on air
- Seven analogue controls on the ADV7391 itself: DAC gain, Y scale, brightness, hue, the luma peaking filter (SSAF), and the luma and chroma delay

### The slideshow
A sequence of steps, each "how long, which card", built by dragging cards into an order in the PC tool. Any card can appear more than once, each occurrence with its own duration, and there is an optional fade between pictures. The sequence is stored in its own flash page and survives a power cycle, so a slideshow left running keeps running after a restart.

### The ticker
A scrolling text band that can run on almost any card, configured per card as listed above: on or off, or transparent over the picture instead of a solid band; where it sits, how fast and in which direction it scrolls; one of five sizes, one of four fonts, and its own colour. The message itself is shared across every card that shows it.

### Your own photo on BBC Test Card F and W
Both cards have their own oval photo window built in; the PC tool's "Upload portrait..." button lets you put your own picture there instead. The two windows are not quite the same size or shape, so one upload feeds both: choose a photo, drag it and use the zoom slider until the right part sits inside both outlines shown on the preview, and both are cut out and sent in one step. Each card keeps its own on/off switch (see the per-card menu above), so you can show your photo on one, the original on the other, or either everywhere.

## Test cards
Nine of the twenty-six. The first five were captured straight off the composite output; the BATC card, BATC Legacy and the TV clock are frame dumps read back from the board, and the ATV Contest page is drawn from the firmware's own glyph tables, exactly as the board renders it.

<table>
<tr>
<td width="33%"><img src="images/pm5644.png" width="100%" alt="PM5644"><br><b>PM5644</b><br>The classic Philips PM5644, straight from the original EPROM dump: colour bars, a resolution grating in each corner, a grey scale and the two identification boxes, "PE5PVB" and "CAPELLE" here, with the on-device clock in the middle.</td>
<td width="33%"><img src="images/fubk.png" width="100%" alt="FuBK"><br><b>FuBK</b><br>FuBK, the German counterpart of the PM5544, taken from an actual composite recording. The two striped fields right of the gradient bars deliberately mis-modulate the colour signal; a properly working PAL decoder averages them down to plain grey.</td>
<td width="33%"><img src="images/pm5644-16x9.png" width="100%" alt="PM5644 16:9"><br><b>PM5644 16:9</b><br>The same PM5644 picture from a newer generation of the encoder EPROM (G924): finer detail and the identification boxes in slightly different places than the plain PM5644.</td>
</tr>
<tr>
<td width="33%"><img src="images/testcard-f.png" width="100%" alt="BBC Test Card F"><br><b>BBC Test Card F</b><br>The well known girl-and-clown card, rebuilt from the original photo scan, surrounded by colour bars, resolution wedges and a grey scale.</td>
<td width="33%"><img src="images/mixed-bars.png" width="100%" alt="Mixed bars"><br><b>Mixed bars</b><br>The same eight colour bars twice: once in colour, once with the chroma stripped out, so the bottom row shows exactly the brightness each colour bar carries.</td>
<td width="33%"><img src="images/atv-contest.png" width="100%" alt="ATV Contest"><br><b>ATV Contest</b><br>Callsign, contest number, locator and working frequency in large, legible digits, meant to be read off a weak or noisy signal during a contest. There are four of these pages, each with its own texts and number, so a station can switch between contests or bands with one click of the knob; the frequency line uses a smaller face so that a 10 GHz frequency fits in full.</td>
</tr>
<tr>
<td width="33%"><img src="images/batc.png" width="100%" alt="BATC card"><br><b>BATC card</b><br>Laid out after a BATC repeater card: a frequency staircase on top, seven rows of ever finer bars down to a 4 MHz square wave, the callsign large beside colour bars, and reversed bars with a grey staircase below.</td>
<td width="33%"><img src="images/batc-legacy.png" width="100%" alt="BATC Legacy"><br><b>BATC Legacy</b><br>The amateur television test card of the BBC Micro era, after the G7GTN version of the BATC book's "Test Card with Call sign": the callsign large, with two text lines under the colour bars, the lower one its own setting.</td>
<td width="33%"><img src="images/tv-clock.png" width="100%" alt="TV clock"><br><b>TV clock</b><br>A full-picture analogue clock after the TV Klok of depips.nl, with the second hand stepping once a second, driven by the board's real-time clock; the identification lines sit in the corner.</td>
</tr>
</table>

## How it works

### From pixels to composite video
The RP2350 does not generate the analogue PAL signal itself. Its PIO hardware (a handful of small, exactly timed state machines built into the chip for jobs like this) pushes the picture out as a digital YCbCr 4:2:2 byte stream on an 8 bit bus, together with a 27 MHz clock, following the BT.656 standard. That digital stream, plus a couple of control pins, goes straight into an Analog Devices ADV7391 video encoder over I2C for configuration. The ADV7391 does the actual PAL encoding: it generates the colour subcarrier, mixes in luma and chroma, adds the analogue sync pulses and drives the composite (CVBS) output.

### No separate sync wires
An older-style video source uses two extra wires next to the picture data, HSYNC and VSYNC, to mark the start of every line and every field. BT.656 does not need them: it puts special byte codes (SAV and EAV, values that never occur in real picture data) straight into the byte stream itself, at the start and end of every active line. The ADV7391 reads its own timing out of those codes, so on this board HSYNC and VSYNC are simply wired high and never toggle.

### Keeping the two cores in step
One RP2350 core works out the pixel data for the current picture, line by line, and writes it into a ring buffer. The other core only reads that buffer back out to the PIO/DMA hardware, at a fixed pace, so the picture can never fall behind: DMA moves the bytes from the buffer into the PIO's FIFO without either core handling them one by one. If the rendering core ever gets too far behind, for instance during a picture switch, the firmware notices and falls back to repeating the last complete picture instead of letting anything incomplete reach the screen.

### Teletext, WSS and the other things hidden in the picture
Teletext, the widescreen signalling (WSS) and the insertion test signal (ITS) are not produced by a separate chip. They are ordinary picture data: a handful of lines in the vertical blanking interval, the lines you never actually see, above and below the visible picture, get filled with luma samples that decode into the teletext bits or the WSS code, exactly like any other line of picture content decodes into a colour. The firmware works out that waveform itself, pulse by pulse, to the shape the relevant standard requires, and writes it straight into the same buffer the ADV7391 streams out.

### Test cards and your own pictures
The twenty-six built-in test cards are pixel data compiled straight into the firmware; several of them, the PM5644 and BBC cards, come from the original EPROM dumps of real broadcast test card generators. Alongside those sit fourteen Custom slots: plain picture data reserved in the last part of the 16 MB flash chip, which you fill from the PC tool over the same USB serial connection used for firmware uploads.

### The clock
The clocks in the picture, the PM5644's centre box, the TV clock and the date and time inserts, run on a real-time clock chip on the board, a Micro Crystal RV-3028-C7 or, on the newer board variant, an RV-3032-C7; the firmware looks for both at power-on and drives whichever it finds. A rechargeable ML2032 cell keeps that chip running through a power cut, trickle charged from the board's own supply, so the time only has to be set once, from the menu or the PC tool. A board without either chip still keeps time while it is powered, but starts from a fixed default date at every power-on until the time is set again.

### The screen and the knob
The screen on the front is a plain SPI display, and the knob next to it is an ordinary quadrature rotary encoder, decoded from a GPIO interrupt so a fast turn is never missed; see "Controls and settings" above for what they do.

## Connecting the screen and the knob
The screen and the rotary encoder live on their own small front panel PCB, connected with a flatcable, and the whole panel is optional: one pin on the cable tells the firmware whether it is there, and without it the board runs headless and keeps generating video.

The display is an **ST7789P3** SPI panel of **76 x 284 pixels** (a window inside the controller's 240 x 320 frame memory), driven over SPI0. The knob is an ordinary quadrature rotary encoder with a push switch; the RP2350's internal pull-ups do the rest, so the panel needs no resistors or capacitors of its own.

| Signal | GPIO | Notes |
|---|---|---|
| Display RST | GP19 | |
| Display CS | GP20 | |
| Display DC | GP21 | low = command |
| Display SCK | GP22 | SPI0 SCK |
| Display MOSI (SDA) | GP23 | SPI0 TX |
| Display backlight | GP26 | active high |
| Panel present | GP24 | tie to GND on the panel |
| Encoder phase A | GP27 | internal pull-up |
| Encoder phase B | GP28 | internal pull-up |
| Encoder push | GP29 | internal pull-up |

Plus 3.3 V and GND for the panel itself. The encoder's common and the switch's other side go to GND.

## PCM audio
An optional PCM1808 audio ADC turns the generator into a video-plus-audio source: the analogue stereo input is sampled at 48 kHz and embedded in the picture itself as data lines, in the spirit of the PCM adaptors of the early digital audio era. Two extra cards carry it:

- **Ham PCM**: an own format designed for FM ATV links, with Reed-Solomon error protection, a small text channel, and four quality modes: HQ (48 kHz, 14 bit stereo), LQ (32 kHz, 12 bit stereo), Voice (32 kHz A-law) and Narrow (16 kHz mono A-law).
- **Sony PCM**: a Sony/EIAJ STC-007-compatible signal (44.1 kHz, 14 or 16 bit, selectable pre-emphasis) that period PCM adaptors and third-party software decoders understand.

Both cards appear automatically when the ADC is detected at power-on, and stay completely hidden without it, on the board, in the menu and in the PC tool alike. The `PcmDecoder` tool in `PC Software/` plays the audio back on a PC from a composite capture card, with a live view of the decode quality.

The ADC connects over I2S, with the PCM1808 in master mode: the board supplies only the 12.288 MHz system clock, and the ADC generates its own bit and word clocks from it.

| Signal | GPIO | Direction |
|---|---|---|
| SCKI (256 fs master clock) | GP13 | board to ADC |
| BCK (bit clock) | GP9 | ADC to board |
| LRCK (word clock) | GP10 | ADC to board |
| DOUT (I2S data) | GP11 | ADC to board |

Plus supply and GND for the ADC board. The PCM1808's mode pins go high for master mode (MD1 = MD0 = high).

## Repository layout
- `Firmware/` -- the firmware for the RP2350, built with PlatformIO or the Arduino IDE
- `PC Software/` -- the Windows configurator and the PCM decoder, see [the configurator's README](PC%20Software/Configurator/README.md) for how to build it
- `Hardware/RV-3028-C7 version/` -- the KiCad project of the board, with the schematic as PDF and the fabrication output (Gerbers, BOM, positions)
- `Hardware/RV-3032-C7 version/` -- the same board with the RV-3032-C7 as its real-time clock, for when the RV-3028-C7 is hard to get
- `Hardware/Gerbers/` -- the fabrication output of the RV-3028-C7 board on its own

## Building the firmware
```
cd Firmware
pio run
pio run -t upload
```
PlatformIO picks up everything it needs from `platformio.ini`, including the board profile for the bare RP2350. Opening `Firmware.ino` in the Arduino IDE (2.x) works as well; `sketch.yaml` carries the same board settings.

## Contributing
Found a bug or have an idea? Open an [issue](https://github.com/PE5PVB/PAL-sign/issues) or a [pull request](https://github.com/PE5PVB/PAL-sign/pulls), I will review it and merge into main. Since this project is dual-licensed (see below), a pull request means you agree that your contribution is licensed the same way as the rest of the project, under both the GPLv3 and the commercial license.

## License
This project is dual-licensed.

You may use it under the terms of the GNU General Public License, either version 3 of the License, or (at your option) any later version: this program is free software, you can redistribute it and/or modify it under those terms. It is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the [LICENSE](LICENSE) file for the full text.

If the GPLv3's terms do not suit your use, for example because you want to use this project, or a part of it, in a closed-source or commercial product without releasing your own source code, a separate commercial license is available. See [pe5pvb.nl](https://www.pe5pvb.nl/) for contact details.
