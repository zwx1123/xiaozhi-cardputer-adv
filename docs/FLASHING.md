# Flashing Guide — Cardputer ADV (v0.2)

This release ships a **single merged firmware image** (`xiaozhi-cardputer-adv-v0.2.bin`)
that contains the bootloader, partition table, app, and assets. Flash it to
offset **`0x0`**. Pick whichever method suits you.

- File: `xiaozhi-cardputer-adv-v0.2.bin` (~7.2 MB)
- Chip: **ESP32-S3** (8 MB flash, no PSRAM)
- Flash offset: **`0x0`**
- Download: [Releases → v0.2](https://github.com/lichen79/xiaozhi-cardputer-adv/releases/tag/v0.2)
  ([direct .bin](https://github.com/lichen79/xiaozhi-cardputer-adv/releases/download/v0.2/xiaozhi-cardputer-adv-v0.2.bin))

---

## 1. Connect the device

1. Plug the Cardputer ADV into your computer with a USB-C cable.
2. It enumerates as a serial port:
   - **macOS:** `/dev/cu.usbmodemXXXX`
   - **Linux:** `/dev/ttyACM0` (or `/dev/ttyUSB0`)
   - **Windows:** `COMx`

The StampS3 module auto-enters download mode, so you normally **don't** need to
hold any button. If a flash fails to start, hold **G0** (the front button) while
plugging in, then release.

Find the port:

```console
# macOS
$ ls /dev/cu.usbmodem*
/dev/cu.usbmodem13101

# Linux
$ ls /dev/ttyACM* /dev/ttyUSB*
```

---

## 2. Method A — esptool (command line, recommended)

Install esptool if you don't have it (`pip install esptool`), then:

```console
$ esptool.py --chip esp32s3 -p /dev/cu.usbmodem13101 -b 460800 \
    write_flash 0x0 xiaozhi-cardputer-adv-v0.2.bin
```

Replace the port with yours (`COMx` on Windows, `/dev/ttyACM0` on Linux).

A successful run looks like this (real output captured while building this
release — your offsets/sizes will match):

```text
esptool.py --chip esp32s3 merge_bin -o merged-binary.bin -f raw --flash_mode dio --flash_freq 80m --flash_size 8MB \
  0x0 bootloader/bootloader.bin \
  0x20000 xiaozhi.bin \
  0x8000 partition_table/partition-table.bin \
  0xd000 ota_data_initial.bin \
  0x600000 generated_assets.bin
Wrote 0x6da9a0 bytes to file merged-binary.bin, ready to flash to offset 0x0
...
Writing at 0x006d7d9d... (100 %)
Wrote 895392 bytes (551362 compressed) ... in 4.6 seconds
Hash of data verified.
Leaving...
Hard resetting via RTS pin...
```

When you see **`Hash of data verified.`** and **`Hard resetting`**, the device
reboots into the new firmware.

![esptool flashing the Cardputer ADV](images/flash-terminal.svg)

<sub>*Real capture of flashing this v0.2 release onto a Cardputer ADV
(esptool v4.12, 7,186,848 bytes at `0x0` in 28.6 s, hash verified).*</sub>

> **Erase first (optional):** if upgrading from very different firmware and you
> hit boot issues, do a clean wipe first:
> `esptool.py --chip esp32s3 -p <PORT> erase_flash`

---

## 3. Method B — ESP Web Flasher (no install, browser)

Use Espressif's web tool — works in **Chrome** or **Edge** (which support Web Serial).

1. Open **https://espressif.github.io/esp-launchpad/** (or
   https://esp.huhn.me/).
2. Click **Connect** and pick the Cardputer's serial port in the browser dialog.
3. Set the firmware file to `xiaozhi-cardputer-adv-v0.2.bin` and the
   **flash address to `0x0`**.
4. Click **Program** / **Flash** and wait for the progress bar to reach 100%.
5. Press the reset button (or unplug/replug) to boot.

<!-- Screenshots: drop real captures into docs/images/ and uncomment.
![Web flasher — connect](images/webflasher-connect.png)
![Web flasher — flash at 0x0](images/webflasher-flash.png)
-->

> The single merged `.bin` is what makes the web flow simple — one file, one
> address (`0x0`).

---

## 4. Method C — M5Burner (M5Stack's GUI)

1. Open **M5Burner**, select the **StampS3 / ESP32-S3** device family.
2. Use **Custom firmware / Burn from file**, choose
   `xiaozhi-cardputer-adv-v0.2.bin`, set address **`0x0`**.
3. Select the serial port and click **Burn**.

<!-- Screenshot: drop a real capture into docs/images/ and uncomment.
![M5Burner — burn custom firmware](images/m5burner-burn.png)
-->

---

## 5. First boot & usage

![Cardputer ADV running the firmware after flashing](images/cardputer-adv-booted.jpeg)

<sub>*Cardputer ADV booted into v0.2 — Wi-Fi connected, idle face on screen. The
STAMP **S3A / ESP32-S3FN8** module (top-right) is the no-PSRAM part, which is why
wake word isn't available; the mic icon under the logo is the ES8311 input.*</sub>

After flashing:

1. On first boot the device starts a Wi-Fi config portal — join its AP and
   enter your Wi-Fi credentials (see the on-screen prompt).
2. Once connected, use the assistant:
   - **Press and hold** the front **G0** button to talk; release to send.
   - **Double-click** G0 to invoke the assistant.

> ℹ️ **No wake word.** "你好小智" voice activation isn't available on the
> Cardputer ADV — its ESP32-S3FN8 module has no PSRAM. Use push-to-talk.

---

## Troubleshooting

| Symptom | Fix |
|---|---|
| Port not found | Try another USB-C cable (must be data-capable); check drivers. |
| `Failed to connect` | Hold **G0** while plugging in, then release, and retry. |
| Flash starts then stalls | Lower baud: `-b 115200`. |
| Boots but no audio | Confirm you flashed **v0.2** (ADV/ES8311 build), not original-Cardputer firmware. |
| Stuck / weird state after upgrade | `esptool.py --chip esp32s3 -p <PORT> erase_flash`, then re-flash. |

---

*Built with ESP-IDF v5.5. Based on
[grvmind/xiaozhi-cardputer](https://github.com/grvmind/xiaozhi-cardputer) /
upstream [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) (MIT).*
