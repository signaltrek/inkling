// For boards with no buzzer (e.g. the Radioddity Nodara). Linked instead of a
// platform tone output. With PIN_NOTIFY_LED set, every note lights that LED for
// as long as it sounds, so message chimes, alarms and timers still announce
// themselves as a flicker pattern; Mute (or no LED) makes it a pure no-op.
#if !defined(PIN_BUZZER)
#include <mishmesh/sound/ToneOutput.h>
#if defined(PIN_NOTIFY_LED)
  #include <Arduino.h>
  #ifndef NOTIFY_LED_ON
    #define NOTIFY_LED_ON HIGH
  #endif
#endif

namespace mishmesh { namespace sound {

class ToneOutputNone : public IToneOutput {
public:
  void begin() override {
#if defined(PIN_NOTIFY_LED)
    pinMode(PIN_NOTIFY_LED, OUTPUT);
    digitalWrite(PIN_NOTIFY_LED, !NOTIFY_LED_ON);
#endif
  }
  void tone(uint16_t freqHz, VolumeLevel vol) override {
#if defined(PIN_NOTIFY_LED)
    digitalWrite(PIN_NOTIFY_LED, (freqHz && vol != VolumeLevel::Mute) ? NOTIFY_LED_ON : !NOTIFY_LED_ON);
#else
    (void)freqHz; (void)vol;
#endif
  }
  void silence() override {
#if defined(PIN_NOTIFY_LED)
    digitalWrite(PIN_NOTIFY_LED, !NOTIFY_LED_ON);
#endif
  }
};

static ToneOutputNone s_out;
IToneOutput* defaultToneOutput() { return &s_out; }

}}  // namespace mishmesh::sound
#endif
