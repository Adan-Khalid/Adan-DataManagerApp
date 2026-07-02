# 🟡 Firmware (alpha — in progress)

STM32 firmware that turns the board into a transparent **UART ↔ RF modem**.

## Architecture

```mermaid
flowchart TD
    UART[UART host stream] --> FR[Frame / de-frame + CRC]
    FR --> Q[TX / RX ring buffers]
    Q --> DRV[SX1276 SPI driver]
    DRV --> RADIO[(SX1276)]
    RADIO -->|DIO0 IRQ| DRV
    CFG[Config-over-serial<br/>SF · BW · freq · power] --> DRV
```

## Status

| Module | State |
|--------|:-----:|
| SX1276 SPI register driver | 🟡 basic R/W working |
| TX / RX in LoRa mode | 🟡 bring-up |
| UART bridge + framing | 🟡 in progress |
| CRC + ack/retry (ARQ) | ⬜ planned |
| Config over serial | ⬜ planned |

## Layout

```
firmware/
├── src/
│   ├── main.c        # init + super-loop
│   ├── sx1276.c      # radio driver (SPI)
│   ├── sx1276.h
│   └── uart.c        # host UART bridge
└── include/
    └── config.h      # band, SF, BW, power defaults
```

## Build

> Toolchain: `arm-none-eabi-gcc` + STM32 HAL/CMSIS. A proper `Makefile` /
> CMake build lands with the first firmware milestone. For now the sources
> document the intended driver structure.
