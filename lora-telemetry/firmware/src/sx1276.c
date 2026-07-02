/*
 * sx1276.c — minimal SX1276 LoRa driver (WORK IN PROGRESS)
 *
 * Status: register read/write over SPI verified on V1 hardware
 * (REG_VERSION reads 0x12). TX/RX paths are being brought up.
 * SPI/GPIO primitives are stubbed against the STM32 HAL and will be
 * wired to the real peripheral handles in the build milestone.
 */
#include "sx1276.h"
#include "config.h"

/* --- board glue (to be provided by the HAL layer) ------------------------ */
extern uint8_t hal_spi_transfer(uint8_t out);
extern void    hal_nss_low(void);
extern void    hal_nss_high(void);
extern void    hal_delay_ms(uint32_t ms);

uint8_t sx1276_read_reg(uint8_t addr)
{
    hal_nss_low();
    hal_spi_transfer(addr & 0x7F);          /* MSB=0 -> read  */
    uint8_t val = hal_spi_transfer(0x00);
    hal_nss_high();
    return val;
}

void sx1276_write_reg(uint8_t addr, uint8_t val)
{
    hal_nss_low();
    hal_spi_transfer(addr | 0x80);          /* MSB=1 -> write */
    hal_spi_transfer(val);
    hal_nss_high();
}

bool sx1276_init(void)
{
    hal_delay_ms(10);
    /* Enter LoRa mode from sleep (LongRangeMode bit only settable in sleep) */
    sx1276_write_reg(REG_OP_MODE, MODE_LONG_RANGE | MODE_SLEEP);
    hal_delay_ms(10);
    sx1276_write_reg(REG_OP_MODE, MODE_LONG_RANGE | MODE_STDBY);

    return sx1276_read_reg(REG_VERSION) == 0x12;
}

void sx1276_configure(void)
{
    /* Frequency: Frf = freq / FSTEP, FSTEP = 32e6 / 2^19 */
    uint64_t frf = ((uint64_t)LORA_FREQ_HZ << 19) / 32000000UL;
    sx1276_write_reg(REG_FRF_MSB, (uint8_t)(frf >> 16));
    sx1276_write_reg(REG_FRF_MID, (uint8_t)(frf >> 8));
    sx1276_write_reg(REG_FRF_LSB, (uint8_t)(frf >> 0));

    /* PA_BOOST, +20 dBm (PaSelect=1, OutputPower per config) */
    sx1276_write_reg(REG_PA_CONFIG, 0x80 | (LORA_TX_POWER_DBM - 5));

    /* Spreading factor -> ModemConfig2 upper nibble */
    sx1276_write_reg(REG_MODEM_CONFIG_2, (LORA_SF << 4) | 0x04 /* CRC on */);

    /* TODO: bandwidth + coding-rate fields in ModemConfig1 */
}

bool sx1276_send(const uint8_t *buf, size_t len)
{
    /* TODO: load FIFO from REG_FIFO_TX_BASE, set payload length,
     *       switch to MODE_TX, wait on TxDone (DIO0). */
    (void)buf; (void)len;
    return false;   /* not implemented yet */
}

size_t sx1276_recv(uint8_t *buf, size_t maxlen)
{
    /* TODO: on RxDone IRQ, read REG_RX_NB_BYTES from FIFO. */
    (void)buf; (void)maxlen;
    return 0;       /* not implemented yet */
}
