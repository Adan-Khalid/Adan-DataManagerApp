# 🔩 Hardware

The physical transceiver board, designed in **KiCad / EasyEDA**.

| Revision | Status | Folder | Summary |
|----------|:------:|--------|---------|
| **V1** | ✅ Built & bench-validated | [`v1/`](v1/) | 2-layer proof board; SX1276 + STM32; RF match verified |
| **V2** | ⬜ In design | [`v2/`](v2/) | 4-layer respin, RF shield can, onboard USB-UART |

## Board at a glance (V1)

- **Radio:** Semtech SX1276 (LoRa, +20 dBm, −148 dBm sensitivity)
- **MCU:** STM32 Cortex-M0+
- **RF:** π matching network → 50 Ω edge-launch SMA, TCXO reference
- **Power:** 5 V input → 3.3 V LDO
- **Size:** 50 mm × 40 mm, 2-layer, ENIG

> KiCad source files (`.kicad_sch`, `.kicad_pcb`) and released Gerbers are being
> cleaned up for publication — see each revision folder.
