#include "variant.h"
#include "nrf.h"
#include "wiring_constants.h"
#include "wiring_digital.h"

const int MISO = PIN_SPI1_MISO;
const int MOSI = PIN_SPI1_MOSI;
const int SCK = PIN_SPI1_SCK;

// Identity map: Arduino pin N is GPIO N (P1.xx = 32 + xx). P0.00 / P0.01 carry
// the 32 kHz crystal, so their entries are 0xFF. That also makes "pin 0" a safe
// stand-in for SPI1's unused MISO: nrfx reads 0xFF as "not connected".
const uint32_t g_ADigitalPinMap[] = {
  // P0
  0xff, 0xff, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
  16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
  // P1
  32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
};

void initVariant() {
  // LEDs off (active low)
  pinMode(PIN_LED_GREEN, OUTPUT);
  digitalWrite(PIN_LED_GREEN, !LED_STATE_ON);
  pinMode(PIN_LED_BLUE, OUTPUT);
  digitalWrite(PIN_LED_BLUE, !LED_STATE_ON);

  // Park the QSPI flash deselected so it idles at its lowest current
  pinMode(PIN_QSPI_CS, OUTPUT);
  digitalWrite(PIN_QSPI_CS, HIGH);
  pinMode(PIN_QSPI_IO2, OUTPUT);   // WP
  digitalWrite(PIN_QSPI_IO2, HIGH);
  pinMode(PIN_QSPI_IO3, OUTPUT);   // HOLD
  digitalWrite(PIN_QSPI_IO3, HIGH);

  // Battery divider off until a reading is taken
  pinMode(PIN_VBAT_ENABLE, OUTPUT);
  digitalWrite(PIN_VBAT_ENABLE, LOW);
}
