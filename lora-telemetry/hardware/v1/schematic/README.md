# V1 Schematic

KiCad schematic source (`.kicad_sch`) is being cleaned up for public release.

Sheets:
1. **Power** — 5 V input, 3.3 V LDO, decoupling.
2. **MCU** — STM32, SWD debug header, boot strapping.
3. **Radio** — SX1276, TCXO, SPI to MCU, DIO lines.
4. **RF front-end** — π matching network → DC block → SMA
   *(see [`../../../docs/schematic-rf-frontend.svg`](../../../docs/schematic-rf-frontend.svg))*.

> Placeholder: source `.kicad_sch` file lands here on the next commit.
