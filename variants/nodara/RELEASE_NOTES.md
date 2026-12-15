Inkling is [mishmesh](https://github.com/burakcan/MeshCore-mishmesh), the standalone on-device MeshCore interface, ported to the **Radioddity Nodara**: an e-ink screen, a d-pad plus A and B, and no phone required.

## Which file?

| File | Use it for |
|---|---|
| `Nodara_companion_radio_ble_mishmesh_…uf2` | **Most people.** Standalone UI, plus the MeshCore phone app over Bluetooth (PIN `123456`). |
| `Nodara_companion_radio_usb_mishmesh_…uf2` | Standalone UI, plus the MeshCore app or web client over a USB cable. |
| `Nodara_repeater_…uf2` | A plain MeshCore repeater with no screen UI. |
| `….zip` | The same firmware packaged for over-the-air (Bluetooth) DFU flashing tools. |

## Flashing

1. **Keep a way back.** Save the stock Meshtastic `.uf2` for the Nodara. The bootloader isn't touched, so you can always copy that file back on.
2. **Enter bootloader mode.** With the Nodara off, hold **A**, then hold **Power** for about 5 seconds. Connect USB and a drive named `Nodara` appears.
3. **Copy the `.uf2` onto that drive.** The device reboots as soon as the copy finishes.
   - **macOS:** drag and drop in Finder works. Finder will likely report "Error code -36" or "Disk not ejected properly". That is normal: the Nodara restarts the instant the copy finishes, before Finder is done. Terminal (`cp <file>.uf2 /Volumes/Nodara/`) shows the same thing as "Input/output error".
4. **Coming from Meshtastic?** If the first boot misbehaves, run *Settings → System Info → Factory Reset*.

## Notes

- **Buttons:** the d-pad navigates, **B** selects and **A** goes back. Long presses add extra actions.
- **Power button:** hold it about 5 seconds to turn on or off. Inkling saves your messages before it shuts down.
- **No buzzer:** sound alerts flash the green LED instead.
- **Emoji:** they show as placeholder blocks. mishmesh's emoji artwork is licensed to its author, so fork builds leave it out.

Inkling is built on [MeshCore](https://github.com/meshcore-dev/MeshCore) and [mishmesh](https://github.com/burakcan/MeshCore-mishmesh) by Burak Can. If you enjoy it, consider supporting mishmesh at ko-fi.com/burak_can. Released under the MIT license.
