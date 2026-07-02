# Hardware V1 ✅

The first fabricated revision — a 2-layer proof board that validates the core
RF chain and host interface.

## Contents

```
v1/
├── schematic/   # KiCad schematic (.kicad_sch) — being finalised for release
├── pcb/         # KiCad board (.kicad_pcb) + gerbers
└── bom/         # bill of materials (bom-v1.csv)
```

## Status

| Item | State |
|------|:-----:|
| Schematic capture | ✅ |
| PCB layout (2-layer) | ✅ |
| Fabrication (JLCPCB) | ✅ |
| Hand assembly | ✅ |
| Power-on bring-up | ✅ |
| SX1276 SPI comms | ✅ |
| 50 Ω RF match (VNA) | ✅ |

## Key design decisions

- **π matching network** instead of a fixed balun — lets the match be tuned per
  band (868 / 915 MHz) with 0402 parts.
- **TCXO** reference rather than a crystal, for frequency stability across
  temperature — important for narrow-band LoRa at long range.
- **Edge-launch SMA** to keep the RF trace short and the launch clean.

## Known limitations (driving V2)

- 2-layer stack-up limits ground-plane continuity under the RF section.
- No shield can — susceptible to nearby digital noise.
- External USB-UART adapter required for ground-station use.
