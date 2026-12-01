# Byte Guard

A 16-bit 8086 real-mode assembly arcade game built with NASM for Computer Organization and Assembly Language (COAL). Dodge incoming viruses across lanes, survive against the clock, and rack up your score—rendered directly to VGA Mode 13h (`320x200`, 256 colors) and playable straight in your browser via `js-dos`.

### Highlights & Architecture
- **VGA Mode 13h & Custom Palette:** Uses BIOS interrupt `10h` (`AH=00h`, `AL=13h`) and DAC palette registers (`1010h` / `1015h`) for custom sky and sprite coloring.
- **Flicker-Free Double Buffering:** Renders frames to an off-screen 64 KB buffer before blitting to video memory (`0xA000:0000`) synchronized with VGA vertical retrace.
- **BIOS ROM Font Text Engine:** Reads glyph bitmaps directly from ROM (`1130h`) to draw crisp HUD overlays (live score and countdown timer) over graphics mode.
- **Deterministic PRNG & Timing:** Uses BIOS timer ticks (`0040h:006Ch`) and a linear congruential generator (`0A53Dh`) for random lane spawns and collision detection.

### Running Locally
Assemble with NASM and run in DOSBox:
```bash
nasm -f bin main.asm -o byteguard.com
dosbox byteguard.com
