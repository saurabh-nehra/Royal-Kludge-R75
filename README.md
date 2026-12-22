
# ⌨️ Royal Kludge R75 - Custom QMK Firmware

A high-performance, feature-rich custom QMK firmware for the **Royal Kludge R75 (Wired ANSI/ISO)**. This project aims to unlock the full potential of the R75, providing advanced features like SOCD cleaning, OpenRGB/SignalRGB integration, and highly customizable layers.

---

## 🚀 Key Features

* **QMK & VIA Support**: Full customization through the powerful QMK and easy-to-use VIA interface.
* **⚡ SOCD Cleaner**: Simultaneous Opposing Cardinal Directions cleaning (Last Win) - essential for competitive gaming (e.g., CS2, Valorant).
* **🕹️ NKRO (N-Key Rollover)**: Full N-key rollover support.
* **🌈 Advanced RGB Integration**:

  * **OpenRGB**: Direct control via OpenRGB for synchronized lighting across your devices.
  * **SignalRGB**: Native support for SignalRGB with a dedicated plugin.
  * Smooth transitions and reactive effects.
* **🛡️ Safety First**: Triple-tap protection for critical functions such as bootloader reset and EEPROM clearing.
* **📁 Multi-Layer Support**: Optimized layers for Windows, macOS, and dedicated Numpad functionality.

---

## 📦 Firmware Variants

| Firmware Image                      | Features                    | USB IDs (VID:PID) | Status        |
| :---------------------------------- | :-------------------------- | :---------------- | :------------ |
| **Original Firmware**               | Stock firmware backup       | `342d:e484`       | Backup        |
| **VIA + OpenRGB + SignalRGB**       | All features                | `342d:e484`       | ✔️ Maintained |
| **VIA + OpenRGB + SignalRGB (ISO)** | All features for ISO layout | `342d:e483`       | ✔️ Maintained |

The original firmware images are retained in the `firmware/` directory as backups before flashing custom QMK firmware.

---

## 🛠️ Usage Guide

### 📂 Layer System Overview

The firmware uses a 6-layer system for maximum flexibility:

1. **Layer 0 (Base)**: Default Windows layout.
2. **Layer 1 (Fn)**: Multimedia, lighting controls, and navigation.
3. **Layer 2 (Options)**: System configurations such as reset, NKRO, SOCD, and RGB mode toggles.
4. **Layer 3 (Mac)**: Optimized layout for macOS users.
5. **Layer 4 (Numpad)**: Integrated Numpad layout on the alpha keys.
6. **Layer 5 (Fn)**: Additional function-layer functionality.

### ⌨️ Key Combinations

#### ⚙️ System Controls (Layer 2)

Access Layer 2 by holding `Fn` + `Right Shift`.

| Action                         | Shortcut       |
| :----------------------------- | :------------- |
| **Enter Bootloader**           | `Triple Tap Q` |
| **Clear EEPROM**               | `Triple Tap Z` |
| **Toggle NKRO**                | `N`            |
| **Toggle SOCD**                | `T`            |
| **Toggle OpenRGB**             | `O`            |
| **Toggle SignalRGB**           | `S`            |
| **Switch to Layer 0**          | `1`            |
| **Switch to Layer 3 (Mac)**    | `3`            |
| **Switch to Layer 4 (Numpad)** | `4`            |

#### 💡 RGB Modes (Layer 2)

If using the All-in-One firmware:

* Toggle **OpenRGB**: `Fn` + `Right Shift` + `O`
* Toggle **SignalRGB**: `Fn` + `Right Shift` + `S`
* If both are disabled, the keyboard falls back to standard QMK RGB effects.

---

## 📥 Installation

### 1. Back Up the Stock Firmware

Before flashing custom firmware, save the original firmware from the keyboard.

Keep the stock firmware backups in the `firmware/` directory. In particular, the repository may contain:

```text
firmware/
├── original-firmware.bin
├── r75-stock-backup.bin
└── r75-stock-wb32-dfu-256k.bin
```

These files should **not** be treated as build artifacts. They are recovery backups and should be preserved separately from newly compiled firmware images.

### 2. Put the R75 into Bootloader / DFU Mode

The R75 uses a WB32 microcontroller and exposes a DFU bootloader for firmware flashing.

From the keyboard's normal firmware, use the configured **triple-tap bootloader shortcut**:

```text
Fn + Right Shift → Triple Tap Q
```

The keyboard should disconnect from its normal USB HID interface and appear as a WB32 DFU device.

You can verify that the device is visible to the operating system before flashing.

### 3. Compile the Firmware

This project is built from the custom QMK source tree.

For the ANSI VIA firmware, from the QMK firmware directory (`~/qmk_firmware`):

```shell
cd ~/qmk_firmware
qmk compile -j 0 -kb rk/r75/ansi -km via
```

The important arguments are:

| Argument          | Meaning                                |
| :---------------- | :------------------------------------- |
| `-j 0`            | Use all available CPU threads          |
| `-kb rk/r75/ansi` | Build the R75 ANSI keyboard definition |
| `-km via`         | Build the `via` keymap (VIA support)   |

The compiled firmware is written to:

```text
~/qmk_firmware/.build/rk_r75_ansi_via.bin
```

It is also copied to `~/qmk_firmware/rk_r75_ansi_via.bin`.

For ISO, use the corresponding ISO keyboard target when building the ISO firmware.

### 4. Flash the Firmware

Once the keyboard is in WB32 DFU mode, flash the compiled firmware using either **QMK Toolbox** or the WB32 DFU command-line utility.

#### QMK Toolbox

1. Put the keyboard into DFU mode.
2. Open QMK Toolbox.
3. Select the compiled firmware image.
4. Confirm that the WB32 DFU device is detected.
5. Flash the firmware.
6. Wait for the flashing process to finish completely.
7. Disconnect/reconnect the keyboard if it does not automatically reboot.

#### WB32 DFU CLI

The repository also uses the WB32 DFU updater for command-line flashing.

The general workflow is:

```shell
# Confirm the keyboard is visible in DFU mode
wb32-dfu-updater_cli -l

# Flash the compiled firmware to the keyboard
wb32-dfu-updater_cli -D ~/qmk_firmware/.build/rk_r75_ansi_via.bin
```

Alternatively, to wait for the DFU device to appear before flashing:

```shell
wb32-dfu-updater_cli -w -D ~/qmk_firmware/.build/rk_r75_ansi_via.bin
```

Use `-D` (`--download`) to write the firmware to the device. Do not use `-U` (`--upload`), which reads firmware from the device instead. Use the firmware image produced by the QMK build rather than one of the stock backup files.

**Do not flash `original-firmware.bin`, `r75-stock-backup.bin`, or `r75-stock-wb32-dfu-256k.bin` unless you are intentionally performing a stock-firmware recovery.**

### 5. Verify the Firmware

After flashing:

1. Reconnect the keyboard if necessary.
2. Verify that the keyboard is detected as the expected USB device.
3. Test normal key input.
4. Test VIA connectivity.
5. Test the configured layer switching.
6. Test RGB control.
7. Test SOCD behavior if enabled.
8. Test NKRO if enabled.
9. Test the bootloader and EEPROM safety shortcuts.

For debugging low-level keyboard events on Linux, `evtest` can be used to inspect the actual Linux input events generated by the keyboard.

---

## 🔧 VIA Configuration

To use VIA, you may need to manually load the JSON layout file:

1. Open [VIA](https://usevia.app/).
2. Enable the **"Design"** tab in Settings.
3. Upload `VIA Layout.json` (or `VIA Layout ISO.json`) from the `layouts/` folder.

The VIA layout corresponds to the custom keymap included in this repository.

---

## 🌈 SignalRGB Setup

1. Copy [`SignalRGB Plugin for RK R75.js`](plugins/SignalRGB%20Plugin%20for%20RK%20R75.js) to:

```text
%userprofile%/Documents/WhirlwindFX/Plugins
```

2. Restart SignalRGB.
3. Verify that the R75 is detected.
4. Configure the keyboard through the SignalRGB interface.

---

## 🌈 OpenRGB Setup

1. Open **OpenRGB**.
2. Ensure the R75 is detected.
3. Configure OpenRGB according to the settings shown below.

![OpenRGB Settings](assets/OpenRGB%20Setting.png)

The firmware exposes the required RGB functionality for external RGB control while retaining standard QMK RGB effects when external RGB control is disabled.

---

## 🏗️ Compiling from Source

### OpenRGB / SignalRGB Firmware

The custom OpenRGB and SignalRGB functionality requires the corresponding custom QMK source tree:

* **OpenRGB & SignalRGB Support**: [OpenSignalRGB-2026 branch](https://github.com/snakkarike/qmk_firmware/tree/OpenSignalRGB-2026)

### Standard QMK

For traditional QMK functionality:

* **Official QMK Firmware**: [QMK Firmware](https://github.com/qmk/qmk_firmware)

### Build Command

From the QMK firmware directory:

```shell
cd ~/qmk_firmware
qmk compile -j 0 -kb rk/r75/ansi -km via
```

The `-j 0` option allows QMK to use all available CPU threads, reducing compilation time. The resulting ANSI VIA firmware is written to `~/qmk_firmware/.build/rk_r75_ansi_via.bin` and can be flashed with:

```shell
wb32-dfu-updater_cli -D ~/qmk_firmware/.build/rk_r75_ansi_via.bin
```

---

## 🔄 Firmware Development Workflow

The recommended workflow for modifying the firmware is:

```text
Modify source
     ↓
Compile
     ↓
Enter WB32 DFU mode
     ↓
Flash firmware
     ↓
Reconnect keyboard
     ↓
Test key input / VIA / RGB / custom features
     ↓
Commit working changes
```

Keep known-good firmware binaries and the original stock firmware separate from source changes so that firmware development can be rolled back independently of the Git history.

---

## ⚠️ Disclaimer

> [!CAUTION]
> This is custom firmware. While extensively tested, there is always a risk of bricking your device. Keep a verified copy of the original firmware before flashing custom firmware.

---

## 🤝 Credits & Thanks

Huge thanks to the original contributors whose work paved the way for this project:

* [@irfanjmdn](https://github.com/irfanjmdn/)
* [@sdk66](https://github.com/sdk66/)
* [@iamdanielv](https://github.com/iamdanielv/)

---

*Maintained for the mechanical keyboard community.*

