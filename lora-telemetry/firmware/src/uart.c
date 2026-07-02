/*
 * uart.c — host UART bridge (WORK IN PROGRESS)
 *
 * Bridges the host serial stream to/from the SX1276. Bytes in from the
 * host are framed into LoRa packets; received packets are de-framed and
 * pushed back out the UART. Framing/CRC/ARQ are the next milestone.
 */
#include "config.h"
#include "sx1276.h"
#include <stdint.h>
#include <string.h>

static uint8_t tx_buf[HOST_FRAME_MAX];
static uint8_t rx_buf[HOST_FRAME_MAX];

extern int  hal_uart_read(uint8_t *dst, int max);   /* non-blocking */
extern void hal_uart_write(const uint8_t *src, int len);

/* Called from the main super-loop. */
void uart_bridge_task(void)
{
    /* Host -> RF */
    int n = hal_uart_read(tx_buf, sizeof(tx_buf));
    if (n > 0) {
        /* TODO: add length + CRC framing before sending */
        sx1276_send(tx_buf, (size_t)n);
    }

    /* RF -> Host */
    size_t r = sx1276_recv(rx_buf, sizeof(rx_buf));
    if (r > 0) {
        /* TODO: validate CRC, strip framing */
        hal_uart_write(rx_buf, (int)r);
    }
}
