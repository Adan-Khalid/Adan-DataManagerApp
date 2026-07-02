# 🔌 Host Header Pinout (V1)

2×8 header, 2.54 mm pitch. All logic is **3.3 V** (5 V-tolerant only where noted).

| Pin | Name | Dir | Description |
|:---:|------|:---:|-------------|
| 1 | 5V | IN | Board supply, 5 V |
| 2 | GND | — | Ground |
| 3 | 3V3 | OUT | Regulated 3.3 V (limited current) |
| 4 | GND | — | Ground |
| 5 | UART_TX | OUT | Modem → host serial |
| 6 | UART_RX | IN | Host → modem serial |
| 7 | SPI_SCK | — | Radio SPI (debug/bring-up) |
| 8 | SPI_MISO | — | Radio SPI |
| 9 | SPI_MOSI | — | Radio SPI |
| 10 | NSS | — | Radio chip select |
| 11 | DIO0 | OUT | RF IRQ (TxDone / RxDone) |
| 12 | RESET | IN | Active-low radio/board reset |
| 13 | BOOT0 | IN | STM32 boot select |
| 14 | SWDIO | — | Debug |
| 15 | SWCLK | — | Debug |
| 16 | GND | — | Ground |

> Pinout is **V1** and may change in V2 (see [`../hardware/v2/README.md`](../hardware/v2/README.md)).
