# Changelog

All notable changes to this project are documented here.
Format loosely follows [Keep a Changelog](https://keepachangelog.com/).

## [Unreleased]
### In progress
- STM32 modem firmware: UART ↔ SPI bridge, packet framing, CRC.
- Field range / link-budget test campaign.
- V2 4-layer board design.

## [v1.0-hw] — 2025 (V1 hardware)
### Added
- Initial SX1276 + STM32 transceiver schematic (KiCad / EasyEDA).
- 2-layer PCB, 50 × 40 mm, ENIG, edge-launch SMA.
- π impedance-matching network, TCXO reference, 3.3 V LDO.
- UART + SPI host header.
### Validated
- Power rails, clocks, SX1276 SPI comms.
- 50 Ω RF match confirmed on VNA.
