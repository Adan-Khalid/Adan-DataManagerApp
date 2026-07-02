/*
 * main.c — LoRa Telemetry Transceiver firmware entry point (WIP)
 */
#include "config.h"
#include "sx1276.h"

extern void hal_board_init(void);   /* clocks, GPIO, SPI, UART */
extern void uart_bridge_task(void);

int main(void)
{
    hal_board_init();

    if (!sx1276_init()) {
        /* Radio did not answer — halt with the status LED for bring-up. */
        for (;;) { /* TODO: blink error code */ }
    }

    sx1276_configure();

    /* Transparent UART <-> RF modem super-loop. */
    for (;;) {
        uart_bridge_task();
    }
}
