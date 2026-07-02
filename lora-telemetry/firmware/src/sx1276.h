/*
 * sx1276.h — minimal SX1276 LoRa driver interface (WIP)
 */
#ifndef SX1276_H
#define SX1276_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* SX1276 register map (subset used so far) */
#define REG_FIFO              0x00
#define REG_OP_MODE           0x01
#define REG_FRF_MSB           0x06
#define REG_FRF_MID           0x07
#define REG_FRF_LSB           0x08
#define REG_PA_CONFIG         0x09
#define REG_FIFO_ADDR_PTR     0x0D
#define REG_FIFO_TX_BASE      0x0E
#define REG_FIFO_RX_BASE      0x0F
#define REG_IRQ_FLAGS         0x12
#define REG_MODEM_CONFIG_1    0x1D
#define REG_MODEM_CONFIG_2    0x1E
#define REG_PAYLOAD_LENGTH    0x22
#define REG_VERSION           0x42   /* reads 0x12 on a healthy SX1276 */

/* Operating modes (LongRangeMode = LoRa) */
#define MODE_LONG_RANGE       0x80
#define MODE_SLEEP            0x00
#define MODE_STDBY            0x01
#define MODE_TX               0x03
#define MODE_RX_CONTINUOUS    0x05

/* Init the radio: reset, verify REG_VERSION, enter LoRa standby.
 * Returns true if the chip answered with the expected version byte. */
bool     sx1276_init(void);

/* Configure frequency / SF / BW / power from config.h defaults. */
void     sx1276_configure(void);

/* Blocking transmit of a single LoRa packet. */
bool     sx1276_send(const uint8_t *buf, size_t len);

/* Poll for a received packet; returns bytes read into buf (0 if none). */
size_t   sx1276_recv(uint8_t *buf, size_t maxlen);

/* Low-level register access (used by the above). */
uint8_t  sx1276_read_reg(uint8_t addr);
void     sx1276_write_reg(uint8_t addr, uint8_t val);

#endif /* SX1276_H */
