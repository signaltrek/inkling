#pragma once

#include <MeshCore.h>
#include <Arduino.h>
#include <helpers/NRF52Board.h>

// [mishmesh]
extern float mishmeshBatteryCalFactor;
// [/mishmesh]

// The Nodara has no power switch. A small always-on power MCU owns the power
// key: it powers the nRF when the key goes down, confirms after a ~5 s hold,
// and asks for a shutdown when the key is held again. It talks to us one way,
// as Modbus RTU frames on a 1200 baud line into Serial2 (P1.00).
//
// The board class listens on that line from loop(). A shutdown request raises
// powerOffRequested(); the UI gets a moment to persist state and then calls
// powerOff(). If nothing picks the request up (a non-UI build), the board
// powers off on its own after a grace period.
//
// Plain NRF52Board, not NRF52BoardDCDC: like its near-twin the ThinkNode M1,
// the Nodara has no DC/DC inductor on the nRF's DCC pin (the Nodara team's
// Meshtastic build never enables it). Turning the DC/DC on without one
// browns the chip out the moment it switches over - no USB, no screen.
class NodaraBoard : public NRF52Board {
public:
  NodaraBoard() : NRF52Board("Nodara_OTA") {}

  void begin();
  void loop() override;

  uint16_t getBattMilliVolts() override;

  const char* getManufacturerName() const override {
    return "Radioddity Nodara";
  }

#if defined(P_LORA_TX_LED)
  void onBeforeTransmit() override { digitalWrite(P_LORA_TX_LED, LED_STATE_ON); }
  void onAfterTransmit() override { digitalWrite(P_LORA_TX_LED, !LED_STATE_ON); }
#endif

  void powerOff() override;

  // Power key: true once the power MCU has asked us to shut down and the
  // (optional) delay it asked for has run out.
  bool powerOffRequested() const;
  // True from the moment a shutdown request arrives, delay or not. Lets the UI
  // put up a "powering off" face straight away.
  bool powerOffPending() const { return _shutdownAt != 0; }
  // Whether the power MCU confirmed power-on during this boot.
  bool powerOnConfirmed() const { return _powerOnConfirmMs != 0; }

private:
  static const size_t RX_BUF = 32;
  uint8_t _rx[RX_BUF];
  size_t _rxLen = 0;
  uint32_t _rxLastByte = 0;
  uint32_t _shutdownAt = 0;         // millis() deadline, 0 = no request
  uint32_t _powerOnConfirmMs = 0;

  void beginPowerMcuLink();
  void waitForPowerOnConfirm();
  void pollPowerMcu();
  void handleFrames(const uint8_t* buf, size_t len);
};
