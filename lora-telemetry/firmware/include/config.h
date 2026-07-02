/*
 * config.h — LoRa Telemetry Transceiver link defaults
 *
 * WORK IN PROGRESS. These defaults will become runtime-configurable
 * over the host UART in a later firmware milestone.
 */
#ifndef LORA_TELEMETRY_CONFIG_H
#define LORA_TELEMETRY_CONFIG_H

/* --- Region / band ------------------------------------------------------- */
#define BAND_EU_868     0
#define BAND_US_915     1
#define LORA_REGION     BAND_EU_868

#if (LORA_REGION == BAND_EU_868)
  #define LORA_FREQ_HZ  868100000UL
#else
  #define LORA_FREQ_HZ  915000000UL
#endif

/* --- LoRa modem parameters ---------------------------------------------- */
#define LORA_SF             12      /* spreading factor 7..12               */
#define LORA_BW_HZ          125000  /* 125 / 250 / 500 kHz                   */
#define LORA_CODING_RATE    5       /* 4/5 .. 4/8                            */
#define LORA_TX_POWER_DBM   20      /* PA_BOOST, up to +20 dBm               */
#define LORA_PREAMBLE_LEN   8
#define LORA_SYNC_WORD      0x12    /* private network                       */

/* --- Host UART ----------------------------------------------------------- */
#define HOST_UART_BAUD      57600
#define HOST_FRAME_MAX      255     /* max payload bytes per RF packet       */

#endif /* LORA_TELEMETRY_CONFIG_H */
