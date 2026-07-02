# V1 Bring-up Log

| # | Check | Result | Notes |
|:-:|-------|:------:|-------|
| 1 | 5 V input, no smoke | ✅ | ~ low idle current |
| 2 | 3.3 V rail | ✅ | LDO output in spec |
| 3 | STM32 SWD detect | ✅ | programmer connects |
| 4 | TCXO output | ✅ | stable reference |
| 5 | SX1276 SPI `REG_VERSION` | ✅ | reads **0x12** (healthy chip) |
| 6 | Enter LoRa standby | ✅ | OpMode reads back correctly |
| 7 | RF match (VNA) | ✅ | 50 Ω at operating band |
| 8 | Short-range TX→RX | 🟡 | bench link seen; firmware WIP |
| 9 | Long-range field test | ⬜ | pending campaign |

**Takeaway:** the board is electrically sound and the radio is alive and
addressable. Remaining work is firmware (TX/RX + UART bridge) and real-world
range validation.
