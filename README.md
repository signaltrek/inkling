<p align="center">
  <img src="variants/nodara/img/nodara-device.jpg" alt="A blue Radioddity Nodara showing the MeshCore and Inkling logos on its e-ink screen" width="420">
</p>

<h1 align="center">Inkling</h1>

<p align="center">
  <b>Phone-free MeshCore messaging for the Radioddity Nodara.</b><br>
  Read and send messages, browse contacts and change settings with the Nodara's own screen and buttons.
</p>

<p align="center">
  <a href="https://github.com/signaltrek/inkling/releases/latest"><img src="https://img.shields.io/github/v/release/signaltrek/inkling?label=download&style=for-the-badge&color=2f6fd6" alt="Download the latest release"></a>
  &nbsp;
  <a href="#install-in-five-minutes"><img src="https://img.shields.io/badge/install%20guide-5%20minutes-444?style=for-the-badge" alt="Install guide"></a>
</p>

---

## What is this?

The Nodara ships with **Meshtastic**. Inkling replaces it with **[MeshCore](https://github.com/meshcore-dev/MeshCore)** and
**[mishmesh](https://github.com/burakcan/MeshCore-mishmesh)**, a menu system you drive with the
Nodara's d-pad and A/B buttons. You don't need a phone to use it. If you do pair a phone, the
official MeshCore app works too.

<table>
  <tr>
    <td align="center" width="50%"><img src="variants/nodara/img/screen-home.jpg" alt="Home screen with the time and date"><br><sub><b>Home:</b> time, date and shortcuts</sub></td>
    <td align="center" width="50%"><img src="variants/nodara/img/screen-chats.jpg" alt="Chats list showing Public and #bot channels"><br><sub><b>Chats:</b> channels and direct messages</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="variants/nodara/img/screen-menu.jpg" alt="Menu with Messages, Contacts and Advert"><br><sub><b>Apps:</b> everything one button away</sub></td>
    <td align="center"><img src="variants/nodara/img/screen-toggles.jpg" alt="Quick toggles with Bluetooth connected"><br><sub><b>Toggles:</b> Bluetooth, sound, GPS and more</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="variants/nodara/img/screen-contacts.jpg" alt="Contacts list"><br><sub><b>Contacts:</b> people and repeaters you've heard</sub></td>
    <td align="center"><img src="variants/nodara/img/screen-splash.jpg" alt="Inkling startup screen with an octopus"><br><sub><b>Startup:</b> say hi to the octopus</sub></td>
  </tr>
</table>

---

## Install in five minutes

### What you need

- Your Nodara, **charged**
- A **USB-C cable that carries data**. Some cables only charge; if nothing shows up, try another cable.
- A computer: Mac, Windows or Linux. No special software is needed.

### Step 1 · Download the firmware

Go to the **[latest release](https://github.com/signaltrek/inkling/releases/latest)**. Under **Assets**,
download the file whose name starts with:

```
Nodara_companion_radio_ble_mishmesh
```

and ends in **`.uf2`**. That's the right file for almost everyone.

> **Want to be able to go back to Meshtastic?** Before you start, download the Nodara firmware from
> [Meshtastic's web flasher](https://flasher.meshtastic.org). Keep it somewhere safe.

### Step 2 · Put the Nodara in update mode

1. **Turn the Nodara off.** Hold the power button for about 5 seconds.
2. **Hold down the A button.**
3. **While still holding A, hold the power button** for about 5 seconds, then let go of both.
4. **Plug it into your computer.**

A new drive called **`Nodara`** appears, just like a USB stick. The screen may look frozen
while it's in update mode. That's normal.

### Step 3 · Copy the file onto the drive

<table>
  <tr>
    <th>Windows</th>
    <th>Linux</th>
    <th>Mac</th>
  </tr>
  <tr valign="top">
    <td>Open File Explorer and drag the <code>.uf2</code> file onto the <b>Nodara</b> drive.</td>
    <td>Drag the file onto the <b>Nodara</b> drive in your file manager, or run<br><code>cp ~/Downloads/Nodara_*.uf2 /media/$USER/Nodara/</code></td>
    <td>Drag the file onto the <b>Nodara</b> drive in Finder, as usual. Finder will probably show <i>"Error code -36"</i> or <i>"Disk not ejected properly"</i>. <b>Ignore it</b>: see the note below.<br><br>Prefer Terminal? <code>cp ~/Downloads/Nodara_*.uf2 /Volumes/Nodara/</code> does the same thing.</td>
  </tr>
</table>

The drive **disappears by itself** a moment later. That's the Nodara restarting with the new firmware.

> **Mac users: the error is normal, the update worked.** The Nodara restarts the instant the
> last byte of firmware arrives. Finder isn't quite done at that moment (it still wants to save a
> little hidden file information), so it reports *"Error code -36"*, *"Disk not ejected properly"*
> or, in Terminal, *"Input/output error"* / *"Device not configured"*. Many other mesh boards
> pause briefly before restarting, which is why you may never have seen this before. If the
> drive disappeared and the octopus shows up, you're done.

### Step 4 · Set it up

The octopus appears, then a short **setup wizard** asks for a device name, your radio region, GPS and the time zone.
Use the d-pad to move, **B** to choose and **A** to go back.

**That's it, you're on the mesh.** 🐙

---

## Using the buttons

| Button | Press | Hold |
|---|---|---|
| **▲ ▼ ◀ ▶** | Move around | Scroll faster |
| **B** | Select / OK | Extra options (type a number, message options) |
| **A** | Back | Delete a character, close a panel |
| **Power** | | **About 5 seconds:** turn on, or save and turn off |

From the home screen: **◀** opens Contacts, **▶** opens Messages, **▼** opens the quick toggles
and **B** opens Apps.

### Pairing the MeshCore phone app (optional)

Turn on **Bluetooth** from the toggles screen. In the **MeshCore** app, add a new device and pick
your Nodara. When the app asks for a PIN, enter **`123456`**.

### Good to know

- **The screen keeps its picture when idle.** E-ink holds an image with no power, so the sleep
  screen costs no battery. Change it under *Settings → Display → Sleep screen*.
- **No speaker?** The Nodara has no buzzer, so new messages and alarms **flash the green light** instead.
- **Leaving a channel:** in Chats, highlight it, hold **B**, and pick *Delete chat*. That removes the
  chat and frees the channel's slot. *Clear chat* only empties the messages.
- **Boxes instead of emoji** are expected. mishmesh's emoji artwork is licensed to its author,
  so builds like this one leave it out.

---

## Going back to Meshtastic

Do Step 2 again, then copy the **Meshtastic** `.uf2` you saved onto the drive instead. Nothing is
permanent, and the update mode can't be overwritten, so you can always switch back and forth.

## Something not right?

| What you see | Try this |
|---|---|
| No `Nodara` drive appears | Use a different USB cable (it must carry data), and plug straight into the computer, not a hub. |
| Screen stays blank after updating | Hold power for 5 s to turn it off, then hold it again for 5 s to turn it on. |
| It acts strangely after coming from Meshtastic | *Settings → System Info → Factory Reset*. Old Meshtastic settings can confuse the first boot. |
| The MeshCore phone app doesn't list a channel you added | The radio has it. The official app can keep showing an old channel list, and stock mishmesh on other radios does the same. Remove and re-pair the Nodara in the app, or use **MeshCore One**, which lists every channel. |
| A button does nothing | [Open an issue](https://github.com/signaltrek/inkling/issues) and say which one. |

---

## Credits

Inkling stands on the shoulders of **[MeshCore](https://github.com/meshcore-dev/MeshCore)** and
**[mishmesh](https://github.com/burakcan/MeshCore-mishmesh)** by Burak Can, who did all the
on-screen interface work. If you enjoy Inkling, please
**[support mishmesh](https://ko-fi.com/burak_can)**.

Inkling adds the Nodara support (button map, power button handling, screen timing and the octopus) and is
maintained by **W5KV** of **[Signal Trek](https://github.com/signaltrek)**. It is free and open source under the MIT license.
Technical notes for developers are in [`variants/nodara`](variants/nodara/README.md).

<details>
<summary><b>The original mishmesh README</b> (features, other supported radios, building from source)</summary>

<p align="center">
  <img src="mishmesh/docs/img/logo.png" alt="mishmesh" width="420">
</p>

<p align="center"><b>Standalone companion firmware for MeshCore radios.</b></p>

<p align="center">
  <a href='https://ko-fi.com/W3V222VPDT' target='_blank'><img height='36' style='border:0px;height:36px;' src='https://storage.ko-fi.com/cdn/kofi6.png?v=6' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>
</p>

This is a fork of [MeshCore](https://github.com/meshcore-dev/MeshCore) that adds
**mishmesh**, a standalone user interface. MeshCore's companion
firmware normally leans on a paired phone for most things; mishmesh
puts messaging, contacts, and configuration on the device, so the radio is
useful on its own and the phone is optional. It can currently do almost everything
without a phone.

It targets the Seeed Wio Tracker L1 / L1 Pro (128x64 OLED), the Wio Tracker
L1 E-Ink (2.13", 250x122), which also gets portrait orientation, a larger
interface size, and a face left on the glass while the panel sleeps, and the
GAT562 30S Mesh Kit (128x64 OLED, with the joystick and buzzer populated).
In theory we can support more devices with enough buttons.

The underlying MeshCore firmware is mostly unchanged; see [About MeshCore](#about-meshcore)
below.

### Screens

<table>
  <tr>
    <td align="center"><img src="mishmesh/docs/img/home.png" width="240"><br><sub>Home</sub></td>
    <td align="center"><img src="mishmesh/docs/img/appmenu.png" width="240"><br><sub>App menu</sub></td>
    <td align="center"><img src="mishmesh/docs/img/contacts.png" width="240"><br><sub>Contacts</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="mishmesh/docs/img/contact_detail.png" width="240"><br><sub>Contact detail</sub></td>
    <td align="center"><img src="mishmesh/docs/img/chat.png" width="240"><br><sub>Conversation</sub></td>
    <td align="center"><img src="mishmesh/docs/img/quickreplies.png" width="240"><br><sub>Quick replies</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="mishmesh/docs/img/keypad.png" width="240"><br><sub>Keypad</sub></td>
    <td align="center"><img src="mishmesh/docs/img/repeater.png" width="240"><br><sub>Repeater status</sub></td>
    <td align="center"><img src="mishmesh/docs/img/settings.png" width="240"><br><sub>Settings</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="mishmesh/docs/img/clock_stopwatch.png" width="240"><br><sub>Stopwatch</sub></td>
    <td align="center"><img src="mishmesh/docs/img/clock_timer.png" width="240"><br><sub>Timer</sub></td>
    <td align="center"><img src="mishmesh/docs/img/clock_alarm.png" width="240"><br><sub>Alarm</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="mishmesh/docs/img/clock_world.png" width="240"><br><sub>World clock</sub></td>
    <td></td>
    <td></td>
  </tr>
</table>

### mishmesh features

- **Messaging** - direct messages, channels, and room servers, with delivery
  status, auto-retry, and path reset when a route goes stale.
- **Text entry** - Nokia-style multi-tap keypad with symbols and emoji, in 18
  keyboard layouts. Latin (English, German, French, Spanish, Italian,
  Portuguese, Swedish, Norwegian, Turkish, Polish, Czech, Hungarian) and
  Cyrillic (Russian, Ukrainian, Belarusian, Bulgarian, Serbian, Macedonian).
  Channel keys get a hex-only pad.
- **Contacts** - favourites and per-kind tabs (people, repeaters, rooms),
  rename, ping, telemetry requests, and path management.
- **Repeater management** - log in to a repeater and configure it from the
  device: settings, access list, neighbours, region.
- **Clock** - stopwatch, timer, alarm, and a world clock with DST-aware
  timezones.
- **Airtime** - live duty-cycle and airtime usage against the TX budget.
- **Adverts and sharing** - send adverts and share contacts/channels as QR.
- **Settings on-device** - radio config (frequency, bandwidth, spreading
  factor, TX power), screen sleep, sound, and timezone.
- **First-boot onboarding** - a short wizard for name, region, and time.

### Install

Grab the latest `.uf2` for your board from [Releases](../../releases) -
`WioTrackerL1_companion_radio_*_mishmesh_mm-*.uf2` for the OLED board,
`WioTrackerL1Eink_companion_radio_*_mishmesh_mm-*.uf2` for the e-ink one,
`GAT562_30S_Mesh_Kit_companion_radio_*_mishmesh_mm-*.uf2` for the GAT562 - then:

1. Plug the board into USB.
2. Double-tap reset. It mounts as a USB drive.
3. Drop the `.uf2` onto it. It reboots into mishmesh.

The `ble` build pairs with the phone/web app over Bluetooth; the `usb` build
talks over USB serial. Either way the device is fully usable on its own.

Or [build it yourself](#building-from-source).

### Building from source

A PlatformIO project. With the repo cloned:

```sh
export FIRMWARE_VERSION=mishmesh-dev
pio run -e WioTrackerL1_companion_radio_usb_mishmesh -t upload   # or _ble_mishmesh
```

On the e-ink board swap `WioTrackerL1_` for `WioTrackerL1Eink_` in the env name,
on the GAT562 for `GAT562_30S_Mesh_Kit_`.

Package the `.uf2` / `.zip` like a release does (lands in `out/`):

```sh
export FIRMWARE_VERSION=mishmesh-dev
sh build.sh build-firmware WioTrackerL1_companion_radio_usb_mishmesh
```

### Emoji

Emoji use the [EmojiMania](https://idanro.itch.io/emojimania) glyph set - a
purchased license that doesn't allow redistributing the art, so the glyphs live
outside this repository. Official release builds compile them in. Building from
source, or any fork, is fully supported and looks identical, except emoji render
as a placeholder block instead of the glyph.

If you own EmojiMania, you can build with emoji yourself: drop your sheet in and
run the generator per
[`mishmesh/text/emoji-tools/README.md`](./mishmesh/text/emoji-tools/README.md).

### How mishmesh fits

The framework lives under [`mishmesh/`](./mishmesh); a thin adapter in
[`examples/companion_radio/ui-mishmesh/`](./examples/companion_radio/ui-mishmesh)
bridges it to the companion app without touching `main.cpp`. Screens are `Applet`
subclasses on a fixed stack managed by `AppletHost`; all drawing goes through
`Canvas`. Text and icons are bitmap fonts rendered with mcufont (Nokia Cellphone
FC, Tom Thumb, hand-edited Cyrillic, Pixelarticons); the logo wordmark is set in the
LastPriestess pixel
font by Christina Antoinette Neofotistou.

Font sources and reproducible generators live in
[`mishmesh/text/fonts`](./mishmesh/text/fonts). Run `build_cyrillic.py` to rebuild
the Cyrillic ranges and `preview_fonts.py` to render review sheets. Open
`font_editor.html` directly from disk to edit `Body.c`, `Subtitle.c`, or
`Caption.c`; the single-file editor does not require a web server.

### AI disclosure

It's mixed. I use AI a lot at work. Side projects are a way for me to keep my
programming skills alive. This project contains a mix of manually written and AI
generated (but manually reviewed) code. I used it more heavily in brainstorming
ideas and discovering the original codebase. Don't use this if you're a purist.

---

## About MeshCore

mishmesh is a fork of **MeshCore**, a lightweight, portable C++ library for
multi-hop packet routing over LoRa and other packet radios. The mesh core, the
companion firmware, supported hardware and the flasher, the phone/web apps, and the
protocol documentation all come from that project. For anything about MeshCore
itself, see the upstream repository:

**https://github.com/meshcore-dev/MeshCore**

## License

MIT, the same as MeshCore.

</details>
