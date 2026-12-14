# Inkling: mishmesh for the Radioddity Nodara

**Inkling** is a port of [mishmesh](https://github.com/burakcan/MeshCore-mishmesh),
the standalone on-device MeshCore UI, to the Radioddity Nodara. The name comes
from the e-ink panel and from the first faint hint that a message has come in.
The Nodara has a 2.13" e-ink panel, a d-pad, A and B keys and a power key, which
is more than enough to run mishmesh with no phone at all.

## Status

**Untested on hardware.** The pin map is taken from the Nodara team's own
Meshtastic port (`meshtastic/firmware` → `variants/nrf52840/nodara`). The
power-MCU protocol is ported from that same port. The display geometry is the
same one the Wio Tracker L1 E-Ink mishmesh build already uses for the identical
GDEM0213B74 panel.

## Hardware summary

| Part | Detail |
|---|---|
| MCU | nRF52840, Adafruit UF2 bootloader, SoftDevice S140 **6.1.1** |
| Radio | Ai-Thinker RA-01S/SH (SX1262), DIO2 RF switch, LDO on P0.13 |
| Display | GDEM0213B74 (SSD1680) 2.13" 250×122 on SPI1, panel LDO on P1.10 (active low) |
| GNSS | Ai-Thinker GP-02 (L76K-compatible), Serial1 9600, LDO P0.12, reset P1.05 (active high) |
| RTC | PCF8563 @ 0x51 on P0.26/P0.27 (picked up by `AutoDiscoverRTCClock`) |
| Battery | 2500 mAh; P0.04 (AIN2) through a 50:50 divider gated by P0.15 |
| LEDs | green P0.14, blue P1.01 (both active low) |
| Keys | F1–F6 on P1.11, P0.09, P0.06, P0.08, P0.10, P0.11 (pull-up, active low) |
| Power key | owned by a separate power MCU that reports to the nRF over a 1200 baud Modbus RTU line on P1.00 |

Electrically it is very close to the Elecrow ThinkNode M1. The LoRa and e-ink
SPI pins match exactly.

## Key map

| Key | Tap | Hold |
|---|---|---|
| **▲ ▼ ◀ ▶** | navigate (auto-repeat in lists) | fast scroll |
| **B** | Select | SelectLong: type a digit on the keypad, reset the stopwatch or timer, chat options |
| **A** | Back | BackLong: backspace on the keypad, close drawers |
| **Power** | (power MCU) | ~5 s: power on, or save state and power off |

B is the trackball "press" and A the cancel key in the Meshtastic build, so
the same muscle memory carries over.

Other Nodara-specific behaviour:

- **Power key shutdown is clean.** When the power MCU asks to shut down,
  Inkling writes out the message index and any pending contact changes first.
  mishmesh normally defers these by up to 8 s. Then it powers down the radio,
  panel and GPS rails.
- **No buzzer, so sound cues go to light.** Every mishmesh sound (message
  chime, alarm, timer) flashes the green LED in the same rhythm. Setting the
  sound level to Mute turns it off.
- **The blue LED flashes on transmit.**
- **A wakes the device** after a software `poweroff` (for example from the
  CLI). If the power key turned it off, use the power key again.
- **Cold boots wait for the power MCU** to confirm the long press (up to 5.5 s),
  so a brief tap of the power key can't cut power during a flash write.
  Reboots and reflashes skip this wait.

## Building

```
pio run -e Nodara_companion_radio_ble_mishmesh     # phone app over Bluetooth
pio run -e Nodara_companion_radio_usb_mishmesh     # phone/web app over USB serial
pio run -e Nodara_repeater                         # plain MeshCore repeater, radio smoke test
```

You can also push to GitHub. `.github/workflows/build-inkling.yml` builds all
three and attaches the `.uf2` and `.zip` files to the run (Actions → *Build
Inkling* → Artifacts).

## Flashing (from stock Meshtastic)

1. **Keep a way back.** Download the Meshtastic `firmware-nodara-*.uf2` for
   your current version. The bootloader isn't touched, so you can always
   drag that file back on.
2. **Enter the bootloader.** Connect over USB and use the Meshtastic app's
   *Enter DFU mode*, or do a 1200-baud touch on the serial port (Linux:
   `stty -F /dev/ttyACM0 1200`). A USB drive should appear.
3. **Clear Meshtastic's filesystem.** Meshtastic and MeshCore both keep their
   LittleFS in the same internal flash. Use an nRF52 flash-erase UF2, or the
   erase step in the MeshCore web flasher. Otherwise the first boot may stumble
   over leftover files. If it does, run *Settings → System Info → Factory Reset*.
4. **Copy the Inkling `.uf2`** onto the drive. The device reboots into the
   onboarding wizard.

## First-flash checklist

- [ ] **Screen right way up?** If it is upside down, use *Settings → Display →
      Orientation*, or rebuild with `-D DISPLAY_ROTATION=1`. The d-pad rotates
      with the UI.
- [ ] **All six keys respond?** If Left or A is dead, the NFC pins were not
      released as GPIOs. `CONFIG_NFCT_PINS_AS_GPIOS=1` writes that UICR bit on
      first boot.
- [ ] **Radio comes up?** An `SX1262 init failed … retrying with TCXO at 0.0V`
      line on the serial log is normal. It means the module uses a crystal.
- [ ] **Power key:** a 5 s hold powers off, and a short tap at power-on does
      not boot.
- [ ] **GPS gets a fix outdoors.** Turn it on in the GPS settings.
- [ ] **Battery reading** matches a meter. Trim it in *Settings → Battery →
      Calibration*.

## Not done yet / ideas

- **QSPI flash (P25Q32, 4 MB).** Storage currently uses the internal
  ExtraFS region. `CustomLFS_QSPIFlash` only knows the P25Q16H, so it needs
  a 32 Mbit device entry before `-D QSPIFLASH=1` can be used here.
- **RTC interrupt (P0.16).** This could wake the device for alarms while it
  is powered off.
- **GPS region pin (P1.02)** is left as the hardware sets it.

## Files

```
boards/nodara.json                          PlatformIO board (S140 6.1.1)
variants/nodara/variant.h / variant.cpp     pin map
variants/nodara/NodaraBoard.h / .cpp        board class + power-MCU link
variants/nodara/target.h / target.cpp       radio, RTC, GPS, display wiring
variants/nodara/platformio.ini              build envs
mishmesh/sound/ToneOutput_none.cpp          no-buzzer output (LED cues)
examples/companion_radio/MyMesh.*           uiFlushPending() for pre-shutdown saves
examples/companion_radio/ui-mishmesh/UITask.cpp   power-key shutdown hook
.github/workflows/build-inkling.yml         CI build
```
