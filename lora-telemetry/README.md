<div align="center">

# 📡 Long-Range LoRa Telemetry Transceiver

### A custom SX1276 + STM32 RF datalink board for long-range UAV & ground-station telemetry and command.

[![Status](https://img.shields.io/badge/status-work%20in%20progress-yellow?style=for-the-badge)](#-project-status)
[![Hardware V1](https://img.shields.io/badge/hardware-V1%20built-brightgreen?style=for-the-badge)](#-project-status)
[![Firmware](https://img.shields.io/badge/firmware-alpha-orange?style=for-the-badge)](#-project-status)
[![License](https://img.shields.io/badge/license-MIT-blue?style=for-the-badge)](LICENSE)

![Radio](https://img.shields.io/badge/Radio-LoRa%20SX1276-f778ba?style=flat-square)
![MCU](https://img.shields.io/badge/MCU-STM32-58a6ff?style=flat-square)
![Band](https://img.shields.io/badge/Band-868%20%2F%20915%20MHz-purple?style=flat-square)
![EDA](https://img.shields.io/badge/EDA-KiCad%20%2F%20EasyEDA-brightgreen?style=flat-square)
![Interface](https://img.shields.io/badge/Host-UART-lightgrey?style=flat-square)

</div>

---

> [!WARNING]
> **🚧 This project is actively under development.**
> **V1 hardware is built and bench-validated.** Firmware, field range-testing, and the V2 board respin are **in progress**. Expect breaking changes to the firmware API and pinout until `v2.0` is tagged. Follow along — the roadmap below tracks exactly what's done and what's next.

---

## 🎯 What is this?

A compact, self-contained **RF telemetry link** that carries bidirectional data between an aircraft (or any remote platform) and a ground station over multi-kilometre distances, using **LoRa** chirp-spread-spectrum modulation for exceptional link budget at low power.

Each board is a drop-in **UART-to-RF modem**: feed it a serial stream (telemetry, MAVLink, custom command frames) and it lands on the other end. Two identical boards form a link — one airborne, one on the ground.

| | |
|---|---|
| **Radio** | Semtech **SX1276** LoRa transceiver (+20 dBm PA, −148 dBm sensitivity) |
| **Host MCU** | **STM32** Cortex-M0+ running the modem firmware & UART bridge |
| **RF front-end** | Impedance-matched π-network → edge-launch **SMA**, TCXO reference |
| **Host interface** | 3.3 V **UART** (command + telemetry), SPI to radio |
| **Bands** | 868 MHz (EU) / 915 MHz (US) — region-selectable |
| **Design tools** | **KiCad / EasyEDA** — schematic, layout, Gerbers |
| **Target range** | ~10 km line-of-sight (SF12, BW 125 kHz) — *field campaign pending* |

---

## 🗺️ System Architecture

![System architecture](docs/system-architecture.svg)

**Signal chain, end to end:**

```mermaid
flowchart LR
    A[Flight Controller<br/>/ GCS] -->|UART| B[STM32 Host]
    B -->|SPI| C[SX1276<br/>LoRa Modem]
    C --> D[π Matching<br/>Network]
    D --> E[SMA / Antenna]
    E -.->|LoRa CSS RF link<br/>SF7–SF12 · 125 kHz| F[((≈10 km<br/>LOS))]
    F -.-> E2[Antenna]
    E2 --> D2[π Match] --> C2[SX1276] -->|SPI| B2[STM32] -->|UART| A2[Ground PC]

    style C fill:#3d1f33,stroke:#f778ba,color:#fff
    style C2 fill:#3d1f33,stroke:#f778ba,color:#fff
    style B fill:#12283d,stroke:#58a6ff,color:#fff
    style B2 fill:#12283d,stroke:#58a6ff,color:#fff
```

---

## 🔩 Hardware — V1

<div align="center">

![PCB V1 render](docs/pcb-v1-render.svg)

</div>

The RF front end is the heart of the board. The SX1276's PA output passes through a **π matching network** and a DC-blocking cap into a 50 Ω edge-launch SMA — tuned and verified on the bench:

<div align="center">

![RF front-end schematic](docs/schematic-rf-frontend.svg)

</div>

📁 Full schematic, layout, Gerbers and BOM live in [`hardware/v1/`](hardware/v1/).

---

## 📊 Project Status

```mermaid
gantt
    title Development Roadmap
    dateFormat  YYYY-MM-DD
    axisFormat  %b '%y
    section V1 — Bring-up
    Schematic & PCB design      :done,    d1, 2025-01-01, 45d
    Fab & assembly              :done,    d2, after d1, 20d
    Power-on & RF bench test    :done,    d3, after d2, 25d
    section In Progress
    Modem firmware (SPI/UART)   :active,  f1, 2025-04-01, 60d
    Link-budget field campaign  :active,  f2, 2025-05-15, 40d
    section V2 — Planned
    4-layer respin + shielding  :         v1, 2025-08-01, 40d
    Adaptive data-rate + FEC    :         v2, after v1, 30d
    Enclosure & antenna kit     :         v3, after v2, 25d
```

| Area | State | Notes |
|------|:-----:|-------|
| Schematic (V1) | ✅ Done | SX1276 + STM32 + π-match + power |
| PCB layout (V1) | ✅ Done | 2-layer, 50 × 40 mm, ENIG |
| Fab & assembly | ✅ Done | Boards in hand, power-on OK |
| RF front-end match | ✅ Done | 50 Ω verified on VNA |
| Modem firmware | 🟡 In progress | SPI driver up; UART bridge WIP |
| Range / link-budget testing | 🟡 In progress | Bench link OK; field test pending |
| V2 4-layer respin | ⬜ Planned | Ground-plane + RF shield can |
| Adaptive data rate + FEC | ⬜ Planned | ADR, interleaving |
| Enclosure + antenna kit | ⬜ Planned | Field-ready package |

**Legend:** ✅ complete · 🟡 in progress · ⬜ planned

---

## 📂 Repository Layout

```
lora-telemetry/
├── hardware/            # KiCad / EasyEDA — the physical board
│   ├── v1/              # ✅ built & bench-validated (schematic, pcb, bom)
│   └── v2/              # ⬜ next revision — design notes
├── firmware/            # 🟡 STM32 modem firmware (SPI radio driver + UART bridge)
│   ├── src/
│   └── include/
├── simulation/          # RF matching & link-budget analysis
├── docs/                # schematics, diagrams, pinout, link budget
└── test/                # bring-up logs & bench measurements
```

---

## 🧪 Quick Facts (V1, measured on bench)

| Parameter | Value |
|-----------|-------|
| TX power | up to **+20 dBm** |
| Modulation | LoRa CSS, SF7–SF12 |
| Bandwidth | 125 / 250 / 500 kHz |
| Supply | 5 V in → 3.3 V LDO |
| Board size | 50 mm × 40 mm |
| Antenna port | 50 Ω edge-launch SMA |

---

## 🛣️ Roadmap → What's Next

See [`ROADMAP.md`](ROADMAP.md) for the detailed plan. Headlines:

1. **Finish the modem firmware** — robust UART bridge, packet framing, CRC, config over serial.
2. **Field range campaign** — real-world LOS distance vs. spreading factor, logged and plotted.
3. **V2 board** — 4-layer stack-up, dedicated RF ground plane, shield can, and adaptive data rate.

---

## 👤 Author

**Adan Khalid** — Electrical Engineering @ NUST CEME · RF, antennas & embedded systems
🔗 [github.com/adan-khalid](https://github.com/adan-khalid) · [linkedin.com/in/adan-khalid](https://linkedin.com/in/adan-khalid)

## 📄 License

Released under the [MIT License](LICENSE).

---

<div align="center">

*⭐ Star the repo to follow V2 development.*

</div>
