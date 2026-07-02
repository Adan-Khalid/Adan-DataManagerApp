# 🛣️ Roadmap

This project is built in versioned hardware revisions. Each revision is fully
designed, fabricated, and bench-tested before the next begins.

## ✅ V1 — Proof of hardware *(complete)*

- [x] SX1276 + STM32 schematic (KiCad / EasyEDA)
- [x] 2-layer PCB layout (50 × 40 mm, ENIG finish)
- [x] π impedance-matching network to 50 Ω SMA
- [x] Fabrication + hand assembly
- [x] Power-on bring-up (rails, clocks, TCXO)
- [x] SX1276 SPI register read/write verified
- [x] RF match validated on VNA

## 🟡 In progress

- [ ] Modem firmware: UART ↔ SPI bridge with packet framing
- [ ] Configuration-over-serial (SF, BW, power, frequency)
- [ ] CRC + basic ARQ (ack/retry)
- [ ] Field link-budget campaign — range vs. spreading factor, logged & plotted
- [ ] Populate `hardware/v1/` with released Gerbers + BOM export

## ⬜ V2 — Field-ready *(planned)*

- [ ] 4-layer stack-up with dedicated RF ground plane
- [ ] RF shield can over the front end
- [ ] Adaptive Data Rate (ADR)
- [ ] Forward Error Correction / interleaving tuning
- [ ] Onboard USB-UART (drop the external adapter)
- [ ] Enclosure + antenna kit for real deployments

## 💡 Ideas parked for later

- Mesh relay mode between multiple ground nodes
- AES-128 payload encryption
- Companion desktop telemetry viewer
- Battery + solar option for the ground node
