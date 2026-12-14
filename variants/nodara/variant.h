// Radioddity Nodara - nRF52840 + SX1262 (Ai-Thinker RA-01S/SH), 2.13" e-ink,
// GP-02 GNSS, PCF8563 RTC, six user keys plus a power key owned by a separate
// power MCU.
//
// Pin map taken from the Meshtastic port submitted by the Nodara team
// (meshtastic/firmware variants/nrf52840/nodara). The Arduino pin table in
// variant.cpp is an identity map, so every pin below is its GPIO number:
// P0.xx = xx, P1.xx = 32 + xx.
//
// The board is electrically close to the Elecrow ThinkNode M1: the LoRa SPI and
// e-ink SPI pins are identical. What differs is the panel (GDEM0213B74, 250x122),
// the six keys, the active-low panel LDO, and the power MCU.

#ifndef _VARIANT_RADIODDITY_NODARA_
#define _VARIANT_RADIODDITY_NODARA_

#define VARIANT_MCK             (64000000ul)
#define USE_LFXO                // 32.768 kHz crystal fitted

#include "WVariant.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PINS_COUNT              (48)
#define NUM_DIGITAL_PINS        (48)
#define NUM_ANALOG_INPUTS       (1)
#define NUM_ANALOG_OUTPUTS      (0)

// ---------------------------------------------------------------------------
// LEDs (active low)
// ---------------------------------------------------------------------------
#define PIN_LED_GREEN           (14)        // P0.14
#define PIN_LED_BLUE            (32 + 1)    // P1.01
#define PIN_LED                 PIN_LED_GREEN
#define LED_BUILTIN             PIN_LED
#define LED_STATE_ON            LOW
#define LED_BLUE                (-1)        // keep Bluefruit from blinking it
#define P_LORA_TX_LED           PIN_LED_BLUE  // NodaraBoard drives it active-low
// No buzzer: mishmesh's sound cues (message chimes, alarms) flash the green LED
#define PIN_NOTIFY_LED          PIN_LED_GREEN
#define NOTIFY_LED_ON           LED_STATE_ON

// ---------------------------------------------------------------------------
// Keys (pull-up, active low). Silkscreen F1..F6 -> function.
// P0.09 / P0.10 are the NFC pads; CONFIG_NFCT_PINS_AS_GPIOS=1 frees them.
// ---------------------------------------------------------------------------
#define PIN_BTN_F1              (32 + 11)   // P1.11  Up
#define PIN_BTN_F2              (9)         // P0.09  Left   [NFC1]
#define PIN_BTN_F3              (6)         // P0.06  Right
#define PIN_BTN_F4              (8)         // P0.08  Down
#define PIN_BTN_F5              (10)        // P0.10  A      [NFC2]
#define PIN_BTN_F6              (11)        // P0.11  B

#define PIN_BUTTON1             PIN_BTN_F5  // A
#define PIN_BUTTON2             PIN_BTN_F1
#define PIN_BUTTON3             PIN_BTN_F4
#define PIN_BUTTON4             PIN_BTN_F2
#define PIN_BUTTON5             PIN_BTN_F3
#define PIN_BUTTON6             PIN_BTN_F6  // B

// mishmesh drives the UI from a 5-way pad plus a back key (UI_HAS_JOYSTICK).
// The d-pad is the pad, B is its centre press (Select / long: SelectLong) and
// A is Back (long: BackLong). That matches the Meshtastic port, where B is the
// trackball press and A the cancel key, so muscle memory carries over.
#define JOYSTICK_UP             PIN_BTN_F1
#define JOYSTICK_DOWN           PIN_BTN_F4
#define JOYSTICK_LEFT           PIN_BTN_F2
#define JOYSTICK_RIGHT          PIN_BTN_F3
#define JOYSTICK_PRESS          PIN_BTN_F6
#define PIN_BACK_BTN            PIN_BTN_F5
#define PIN_USER_BTN            PIN_BTN_F6
#define PIN_WAKE_BTN            PIN_BTN_F5  // wakes the nRF from SYSTEMOFF

// ---------------------------------------------------------------------------
// Power MCU link: receive-only Modbus RTU at 1200 baud on P1.00.
// The core wants a TX pin too; NodaraBoard disconnects it after begin().
// ---------------------------------------------------------------------------
#define PIN_POWER_MCU_RX        (32 + 0)    // P1.00
#define PIN_SERIAL2_RX          PIN_POWER_MCU_RX
#define PIN_SERIAL2_TX          PIN_POWER_MCU_RX

// ---------------------------------------------------------------------------
// Battery: P0.04 (AIN2) through a 50:50 divider gated by P0.15 (active high)
// ---------------------------------------------------------------------------
#define PIN_VBAT_READ           (4)         // P0.04 / AIN2
#define PIN_VBAT_ENABLE         (15)        // P0.15
#define ADC_MULTIPLIER          (2.0F)
#define AREF_VOLTAGE            (3.0F)      // AR_INTERNAL_3_0
#define ADC_RESOLUTION          (12)

static const uint8_t A0 = PIN_VBAT_READ;

// ---------------------------------------------------------------------------
// I2C: PCF8563 RTC at 0x51 (AutoDiscoverRTCClock finds it), external pull-ups
// ---------------------------------------------------------------------------
#define WIRE_INTERFACES_COUNT   (1)
#define PIN_WIRE_SDA            (26)        // P0.26
#define PIN_WIRE_SCL            (27)        // P0.27
#define PIN_RTC_INT             (16)        // P0.16
#define I2C_NO_RESCAN

// ---------------------------------------------------------------------------
// QSPI flash (PUYA P25Q32 / PY25Q32, 4 MB). Unused for now: storage goes to
// the internal ExtraFS region instead. CustomLFS_QSPIFlash only knows the
// P25Q16H, so enabling QSPIFLASH needs a 32 Mbit entry added there first.
// ---------------------------------------------------------------------------
#define PIN_QSPI_SCK            (32 + 14)   // P1.14
#define PIN_QSPI_CS             (32 + 15)   // P1.15
#define PIN_QSPI_IO0            (32 + 12)   // P1.12
#define PIN_QSPI_IO1            (32 + 13)   // P1.13
#define PIN_QSPI_IO2            (7)         // P0.07 (WP)
#define PIN_QSPI_IO3            (5)         // P0.05 (HOLD)

// ---------------------------------------------------------------------------
// SPI0: LoRa
// ---------------------------------------------------------------------------
#define SPI_INTERFACES_COUNT    (2)

#define PIN_SPI_SCK             (19)        // P0.19
#define PIN_SPI_MOSI            (22)        // P0.22
#define PIN_SPI_MISO            (23)        // P0.23

#define P_LORA_SCLK             PIN_SPI_SCK
#define P_LORA_MOSI             PIN_SPI_MOSI
#define P_LORA_MISO             PIN_SPI_MISO
#define P_LORA_NSS              (24)        // P0.24
#define P_LORA_RESET            (25)        // P0.25
#define P_LORA_BUSY             (17)        // P0.17
#define P_LORA_DIO_1            (20)        // P0.20
#define P_LORA_DIO_3            (21)        // P0.21 (TCXO supply, driven by the SX1262)
#define SX126X_POWER_EN         (13)        // P0.13 LDO enable, active high

// ---------------------------------------------------------------------------
// SPI1: e-ink GDEM0213B74 (SSD1680), write-only.
// MISO is pin 0, whose table entry is 0xFF ("not connected") - see variant.cpp.
// ---------------------------------------------------------------------------
#define PIN_SPI1_MISO           (0)
#define PIN_SPI1_MOSI           (29)        // P0.29
#define PIN_SPI1_SCK            (31)        // P0.31

#define PIN_DISPLAY_CS          (30)        // P0.30
#define PIN_DISPLAY_DC          (28)        // P0.28
#define PIN_DISPLAY_RST         (2)         // P0.02
#define PIN_DISPLAY_BUSY        (3)         // P0.03
#define PIN_DISPLAY_POWER       (32 + 10)   // P1.10 panel LDO
#define DISPLAY_POWER_ON        LOW         // active low

// GxEPD2 references these even for panels that never read back
extern const int MISO;
extern const int MOSI;
extern const int SCK;

// ---------------------------------------------------------------------------
// GNSS: Ai-Thinker GP-02 (L76K-compatible NMEA, 9600 baud) on Serial1.
// MeshCore names GPS pins from the module's side: PIN_GPS_TX is the module's
// TX, i.e. the nRF's RX.
// ---------------------------------------------------------------------------
#define PIN_SERIAL1_RX          (32 + 9)    // P1.09  <- GP-02 TX
#define PIN_SERIAL1_TX          (32 + 8)    // P1.08  -> GP-02 RX
#define PIN_GPS_TX              PIN_SERIAL1_RX
#define PIN_GPS_RX              PIN_SERIAL1_TX
#define PIN_GPS_EN              (12)        // P0.12 LDO, active high
#define PIN_GPS_EN_ACTIVE       HIGH
#define PIN_GPS_RESET           (32 + 5)    // P1.05 via NPN, active high
#define PIN_GPS_RESET_ACTIVE    HIGH
#define PIN_GPS_STANDBY         (32 + 7)    // P1.07 active low; held high (run)
#define PIN_GPS_PPS             (32 + 4)    // P1.04
#define PIN_GPS_REGION          (32 + 2)    // P1.02 constellation select, left alone
#define GPS_BAUDRATE            9600

#ifdef __cplusplus
}
#endif

#endif // _VARIANT_RADIODDITY_NODARA_
