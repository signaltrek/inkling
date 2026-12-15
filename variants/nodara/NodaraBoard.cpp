#include <Arduino.h>
#include <Wire.h>
#include <nrf_soc.h>
#include <nrf_sdm.h>

#include "NodaraBoard.h"

// [mishmesh] runtime battery ADC trim, set by the UI from the persisted
// calibration percent. 1.0 = no correction.
float mishmeshBatteryCalFactor = 1.0f;
// [/mishmesh]

// ---------------------------------------------------------------------------
// Power MCU protocol (from the Nodara team's Meshtastic port)
//
// Frames are Modbus RTU to slave 0x01, register 0x1000:
//   06 write-single   : 01 06 10 00 CC CC crc crc            cmd = CCCC
//   10 write-multiple : 01 10 10 00 00 01 02 CC CC VV VV crc  cmd = CCCC, value = VVVV
// Commands:
//   0x0005 value 1 -> power-on confirmed (key held long enough)
//   0x0005 value 0 -> shut down now
//   0x0003         -> shut down after a short delay
// ---------------------------------------------------------------------------
namespace {
constexpr uint32_t MCU_BAUD = 1200;
constexpr uint32_t FRAME_GAP_MS = 20;            // one byte at 1200 baud is ~8 ms
constexpr uint32_t POWER_ON_DEADLINE_MS = 5500;  // from power-on, not from this wait
constexpr uint32_t SHUTDOWN_DELAY_MS = 2000;     // for the "delayed" command
constexpr uint32_t UNCLAIMED_GRACE_MS = 3000;    // board powers off itself after this
constexpr uint8_t MODBUS_ADDR = 0x01;
constexpr uint16_t POWER_REG = 0x1000;
constexpr uint16_t CMD_SHUTDOWN_DELAYED = 0x0003;
constexpr uint16_t CMD_POWER = 0x0005;

uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8) | p[1]; }

bool crcOk(const uint8_t* p, size_t n) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n - 2; i++) {
    crc ^= p[i];
    for (int b = 0; b < 8; b++) crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : crc >> 1;
  }
  return crc == (uint16_t)(p[n - 2] | (p[n - 1] << 8));
}

// Find the next power-register frame at or after pos; leaves pos just past it.
bool nextFrame(const uint8_t* buf, size_t len, size_t& pos, uint16_t& cmd, uint16_t& value) {
  for (; pos + 1 < len; pos++) {
    const uint8_t* f = buf + pos;
    if (f[0] != MODBUS_ADDR) continue;
    if (f[1] == 0x06 && pos + 8 <= len && crcOk(f, 8) && be16(f + 2) == POWER_REG) {
      cmd = be16(f + 4);
      value = 0;
      pos += 8;
      return true;
    }
    if (f[1] == 0x10 && pos + 13 <= len && crcOk(f, 13) && be16(f + 2) == POWER_REG) {
      cmd = be16(f + 7);
      value = be16(f + 9);
      pos += 13;
      return true;
    }
  }
  return false;
}

// RESETREAS before anything else can touch it. Zero means a cold power-on, which
// on this board means the power MCU has just switched us on from the power key.
uint32_t s_resetReason = 0;
void __attribute__((constructor(101))) captureResetReason() {
  s_resetReason = NRF_POWER->RESETREAS;
}
} // namespace

// ---------------------------------------------------------------------------

void NodaraBoard::begin() {
  // Listen to the power MCU first: on a cold start, hold here until the key has
  // been held long enough to keep us on. A short tap cuts our power again a
  // moment later, and this keeps that from landing mid flash write.
  beginPowerMcuLink();
  waitForPowerOnConfirm();

  NRF52Board::begin();   // no DC/DC: see NodaraBoard.h

#ifdef NODARA_DIAG
  // Give a terminal (screen /dev/cu.usbmodem* 115200) up to 15 s to attach,
  // flashing the green LED while waiting so a live board is obvious.
  pinMode(PIN_LED_GREEN, OUTPUT);
  for (uint32_t t0 = millis(); !Serial && millis() - t0 < 15000; ) {
    digitalWrite(PIN_LED_GREEN, ((millis() / 250) & 1) ? LED_STATE_ON : !LED_STATE_ON);
    delay(10);
  }
  digitalWrite(PIN_LED_GREEN, !LED_STATE_ON);
  Serial.println();
  Serial.println("=== Inkling diag ===");
  Serial.print("RESETREAS=0x"); Serial.println(s_resetReason, HEX);
  Serial.print("power MCU confirm: ");
  Serial.println(_powerOnConfirmMs ? "yes" : (s_resetReason ? "skipped (warm boot)" : "NONE"));
  Serial.flush();
#endif

  // Keys: pull-up, active low
  pinMode(PIN_BTN_F1, INPUT_PULLUP);
  pinMode(PIN_BTN_F2, INPUT_PULLUP);
  pinMode(PIN_BTN_F3, INPUT_PULLUP);
  pinMode(PIN_BTN_F4, INPUT_PULLUP);
  pinMode(PIN_BTN_F5, INPUT_PULLUP);
  pinMode(PIN_BTN_F6, INPUT_PULLUP);

  // Battery sense idles with the divider off
  pinMode(PIN_VBAT_READ, INPUT);
  pinMode(PIN_VBAT_ENABLE, OUTPUT);
  digitalWrite(PIN_VBAT_ENABLE, LOW);

#ifdef P_LORA_TX_LED
  pinMode(P_LORA_TX_LED, OUTPUT);
  digitalWrite(P_LORA_TX_LED, !LED_STATE_ON);
#endif

  // E-ink panel LDO on before the display driver starts (GxEPDDisplay::begin)
  pinMode(PIN_DISPLAY_POWER, OUTPUT);
  digitalWrite(PIN_DISPLAY_POWER, DISPLAY_POWER_ON);

  // GNSS out of standby. Its LDO (PIN_GPS_EN) and reset belong to the
  // location provider, which switches them with the GPS setting.
  pinMode(PIN_GPS_STANDBY, OUTPUT);
  digitalWrite(PIN_GPS_STANDBY, HIGH);

  Wire.setPins(PIN_WIRE_SDA, PIN_WIRE_SCL);
  Wire.begin();

  // LoRa LDO on, then give the SX1262 time to come up
  pinMode(SX126X_POWER_EN, OUTPUT);
  digitalWrite(SX126X_POWER_EN, HIGH);
  delay(10);
}

void NodaraBoard::beginPowerMcuLink() {
  pinMode(PIN_POWER_MCU_RX, INPUT_PULLUP);
  Serial2.begin(MCU_BAUD);
  // Receive-only line: let go of the TX pin the core insisted on, or UARTE1
  // would drive our own RX pin.
  NRF_UARTE1->PSEL.TXD = UARTE_PSEL_TXD_CONNECT_Disconnected << UARTE_PSEL_TXD_CONNECT_Pos;
}

void NodaraBoard::waitForPowerOnConfirm() {
  if (s_resetReason != 0) return;   // reboot, reflash or wake: no confirm is coming

  uint8_t buf[RX_BUF];
  size_t len = 0;
  while (millis() < POWER_ON_DEADLINE_MS) {
    if (len == sizeof(buf)) len = 0;   // noise filled it: start over
    if (Serial2.available() > 0) buf[len++] = Serial2.read();
    size_t pos = 0;
    uint16_t cmd, value;
    while (nextFrame(buf, len, pos, cmd, value)) {
      if (cmd == CMD_POWER && value) {
        _powerOnConfirmMs = millis();
        return;
      }
    }
    delay(1);
  }
  // No confirm (USB-powered bench boot, or an older power MCU): carry on anyway.
}

void NodaraBoard::loop() {
  pollPowerMcu();

  // A request nobody claimed: the UI normally calls powerOff() itself after
  // saving, but a build without the mishmesh UI still has to go down.
  if (_shutdownAt && (int32_t)(millis() - (_shutdownAt + UNCLAIMED_GRACE_MS)) >= 0) {
    powerOff();
  }
}

void NodaraBoard::pollPowerMcu() {
  bool got = false;
  while (Serial2.available() > 0 && _rxLen < RX_BUF) {
    _rx[_rxLen++] = Serial2.read();
    got = true;
  }
  if (got) {
    _rxLastByte = millis();
    if (_rxLen < RX_BUF) return;   // keep collecting until the line goes quiet
  } else if (_rxLen == 0 || millis() - _rxLastByte < FRAME_GAP_MS) {
    return;
  }
  handleFrames(_rx, _rxLen);
  _rxLen = 0;
}

void NodaraBoard::handleFrames(const uint8_t* buf, size_t len) {
  size_t pos = 0;
  uint16_t cmd, value;
  while (nextFrame(buf, len, pos, cmd, value)) {
    if (cmd == CMD_POWER && value) {
      if (!_powerOnConfirmMs) _powerOnConfirmMs = millis();   // late confirm
    } else if (cmd == CMD_POWER || cmd == CMD_SHUTDOWN_DELAYED) {
      if (!_shutdownAt) {
        uint32_t at = millis() + (cmd == CMD_SHUTDOWN_DELAYED ? SHUTDOWN_DELAY_MS : 0);
        _shutdownAt = at ? at : 1;   // 0 means "no request"
      }
    }
  }
}

bool NodaraBoard::powerOffRequested() const {
  return _shutdownAt && (int32_t)(millis() - _shutdownAt) >= 0;
}

uint16_t NodaraBoard::getBattMilliVolts() {
  digitalWrite(PIN_VBAT_ENABLE, HIGH);   // divider on
  analogReadResolution(ADC_RESOLUTION);
  analogReference(AR_INTERNAL_3_0);
  delay(2);                              // let the divider settle

  uint32_t raw = 0;
  const int samples = 8;
  for (int i = 0; i < samples; i++) raw += analogRead(PIN_VBAT_READ);
  raw /= samples;

  digitalWrite(PIN_VBAT_ENABLE, LOW);    // divider off between readings
  analogReference(AR_DEFAULT);

  float mv = raw * (AREF_VOLTAGE * 1000.0f) / 4096.0f * ADC_MULTIPLIER;
  return (uint16_t)(mv * mishmeshBatteryCalFactor);   // [mishmesh] trim
}

void NodaraBoard::powerOff() {
  // Screen off and radio asleep while their rails are still up
  shutdownPeripherals();

  // Then cut the rails
  digitalWrite(SX126X_POWER_EN, LOW);
  digitalWrite(PIN_DISPLAY_POWER, !DISPLAY_POWER_ON);
  pinMode(PIN_GPS_EN, OUTPUT);
  digitalWrite(PIN_GPS_EN, !PIN_GPS_EN_ACTIVE);
  digitalWrite(PIN_VBAT_ENABLE, LOW);
  digitalWrite(PIN_LED_GREEN, !LED_STATE_ON);
  digitalWrite(PIN_LED_BLUE, !LED_STATE_ON);

  // If the power MCU asked for this it will cut our supply in a moment. If it
  // didn't (a "poweroff" CLI command, say), the A key wakes us from SYSTEMOFF.
  nrf_gpio_cfg_input(PIN_WAKE_BTN, NRF_GPIO_PIN_PULLUP);
  nrf_gpio_cfg_sense_set(PIN_WAKE_BTN, NRF_GPIO_PIN_SENSE_LOW);

  uint8_t sd_enabled = 0;
  sd_softdevice_is_enabled(&sd_enabled);
  if (sd_enabled) {
    sd_power_system_off();
  } else {
    NRF_POWER->SYSTEMOFF = POWER_SYSTEMOFF_SYSTEMOFF_Enter;
  }
  while (true) { }
}
