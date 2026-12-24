#ifndef _VARIANT_MESCHY_
#define _VARIANT_MESCHY_

/** Master clock frequency */
#define VARIANT_MCK (64000000ul)

#define USE_LFRC // Board uses RC for LF

#include "WVariant.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/*
MESCHY PIN ASSIGNMENT (net names from the board's schematic)

| Pin   | Net      | Function              |     | Pin   | Net   | Function         |
| ----- | -------- | --------------------- | --- | ----- | ----- | ---------------- |
| P0.06 | LED      | External LED (330R)   |     | P0.31 | ADC   | Battery, 1M / 1M |
| P0.08 | BUZ      | Buzzer (N-FET)        |     | P0.29 | BUSY  | LoRa BUSY        |
| P0.17 | MCU_RXEN | LoRa RXEN             |     | P0.02 | MISO  | LoRa MISO        |
| P0.20 | GPSRX    | Data to the GPS       |     | P1.15 | MOSI  | LoRa MOSI        |
| P0.22 | GPSTX    | Data from the GPS     |     | P1.13 | CS    | LoRa NSS         |
| P0.24 | GPS_EN   | GPS switch (N-FET)    |     | P1.11 | SCK   | LoRa SCK         |
| P1.00 | KEY      | User button (SW5)     |     | P0.10 | IRQ   | LoRa DIO1        |
| P0.11 | SDL      | I2C SCL               |     | P0.09 | NRST  | LoRa RESET       |
| P1.04 | SDA      | I2C SDA               |     | P1.01 | 101   | SW9, down        |
| P1.06 | VM_EN    | Vibration motor (FET) |     | P1.02 | 102   | SW10, select     |
|       |          |                       |     | P1.07 | 107   | SW11, up         |

On the Pro Micro module itself: P0.15 is the LED and P0.13 enables the 3.3 V rail.
*/

// Number of pins defined in PinDescription array
#define PINS_COUNT (48)
#define NUM_DIGITAL_PINS (48)
#define NUM_ANALOG_INPUTS (1)
#define NUM_ANALOG_OUTPUTS (0)

// Enables the 3.3 V rail that powers the LoRa module, so it stays on at all times.
#define PIN_3V3_EN (0 + 13) // P0.13

// Battery
#define BATTERY_PIN (0 + 31) // P0.31
#define ADC_RESOLUTION 14
#define BATTERY_SENSE_RESOLUTION_BITS 12
#define BATTERY_SENSE_RESOLUTION 4096.0
#undef AREF_VOLTAGE
#define AREF_VOLTAGE 3.0
#define VBAT_AR_INTERNAL AR_INTERNAL_3_0
#define ADC_MULTIPLIER 2.0 // R2 = R3 = 1M

// I2C (OLED and expansion header)
#define WIRE_INTERFACES_COUNT 1
#define PIN_WIRE_SDA (32 + 4) // P1.04
#define PIN_WIRE_SCL (0 + 11) // P0.11

// LEDs
#define PIN_LED1 (0 + 15)        // P0.15, on the Pro Micro module
#define LED_BLUE PIN_LED1        // Actually red
#define LED_NOTIFICATION (0 + 6) // P0.06, external LED on the LED+ pad
#define LED_STATE_ON 1

// Buzzer and vibration motor
#define PIN_BUZZER (0 + 8)     // P0.08
#define PIN_VIBRATION (32 + 6) // P1.06

// Buttons, all to GND without external pull-ups
#define BUTTON_PIN (32 + 0) // P1.00, SW5

// SW9 - SW11 take the place of the MiniX navigation switch: up / select / down
#define INPUTDRIVER_ENCODER_TYPE 2
#define INPUTDRIVER_TWO_WAY_ROCKER
#define INPUTDRIVER_TWO_WAY_ROCKER_LEFT (32 + 7)  // P1.07, SW11: up / previous
#define INPUTDRIVER_TWO_WAY_ROCKER_RIGHT (32 + 1) // P1.01, SW9: down / next
#define INPUTDRIVER_TWO_WAY_ROCKER_BTN (32 + 2)   // P1.02, SW10: select

// GPS (optional, on pads)
#define GPS_TX_PIN (0 + 20) // P0.20 - This is data from the MCU
#define GPS_RX_PIN (0 + 22) // P0.22 - This is data from the GNSS
#define PIN_GPS_EN (0 + 24) // P0.24
#define GPS_UBLOX

#define PIN_SERIAL1_TX GPS_TX_PIN
#define PIN_SERIAL1_RX GPS_RX_PIN

// Not routed: the Pro Micro's usual Serial2 pins drive the LED and the buzzer on this board.
// The serial module can still use other pins set in its configuration.
#define PIN_SERIAL2_RX (-1)
#define PIN_SERIAL2_TX (-1)

// SPI
#define SPI_INTERFACES_COUNT 1
#define PIN_SPI_MISO (0 + 2)   // P0.02
#define PIN_SPI_MOSI (32 + 15) // P1.15
#define PIN_SPI_SCK (32 + 11)  // P1.11

// LoRa: Ai-Thinker Ra-01SH (SX1262)
#define USE_SX1262
#define LORA_MISO PIN_SPI_MISO
#define LORA_MOSI PIN_SPI_MOSI
#define LORA_SCK PIN_SPI_SCK
#define LORA_CS (32 + 13) // P1.13

#define SX126X_CS LORA_CS
#define SX126X_DIO1 (0 + 10)    // P0.10
#define SX126X_BUSY (0 + 29)    // P0.29
#define SX126X_RESET (0 + 9)    // P0.09
#define SX126X_RXEN (0 + 17)    // P0.17
#define SX126X_TXEN RADIOLIB_NC // Wired to DIO2 on the board
#define SX126X_DIO2_AS_RF_SWITCH

// The Ra-01SH has a crystal. Pin-compatible modules such as the HT-RA62 have a TCXO, so try both.
#define SX126X_DIO3_TCXO_VOLTAGE 1.8
#define TCXO_OPTIONAL

#ifdef __cplusplus
}
#endif

#endif // _VARIANT_MESCHY_
