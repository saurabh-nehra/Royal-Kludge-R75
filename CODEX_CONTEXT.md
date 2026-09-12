# Codex Context — Royal Kludge R75 QMK / WB32FQ95

## Objective

Work on the Royal Kludge R75 firmware repository in this directory. The goal is to compile a custom QMK firmware for the user's ANSI R75 board using the community reverse-engineered QMK source already present in the repository.

Do NOT modify, erase, overwrite, or flash the stock firmware dump. The stock dump is the recovery artifact.

## Important conclusions already verified

### Physical board / MCU

The keyboard identifies normally as:

- USB VID:PID: `342D:E484`
- Manufacturer: `Hangsheng`
- Product: `R75 QMK`

When reset into DFU mode:

- USB VID:PID: `342D:DFA0`
- Product: `WB Device in DFU Mode`
- Manufacturer: `Westberry Tech.`

The official Westberry DFU updater was modified locally to expose the existing `CMD_GET_INFO` command. Running it against the board returned:

- Bootloader version: `0.4`
- Chip ID: `0x3A50E980`
- Flash size: `256 KBytes`
- SRAM size: `36 KBytes`

This establishes that the board uses a 256 KiB WB32 MCU flash space and that the DFU bootloader reports the chip as `0x3A50E980`.

The community source identifies the processor as `WB32FQ95` and bootloader as `wb32-dfu` in the keyboard JSON files.

### Stock firmware backup

A complete DFU upload was obtained:

`r75-stock-wb32-dfu-256k.bin`

Size:

`262144 bytes` exactly.

SHA-256:

`dcef82dc21479730aaf39304030e4e286f4ac531ac27fe3ce0b6595a983198ea`

This file has been backed up to multiple cloud locations. Treat it as immutable.

Additional upload tests established:

- `-Z 262143` succeeds
- `-Z 262144` succeeds
- `-Z 262145` fails with `DFU_CMD_READ command failed! (error code: 0x01)`

Therefore 256 KiB is the complete readable main flash exposed by DFU.

### Stock firmware versions

The repository's `firmware/Original Firmware.hex` is an older stock firmware:

- build date: `2024-05-21-11:35:53`
- `0bts lib version: v2.7.5`

The actual board dump contains a newer stock firmware:

- build date: `2025-01-02-14:34:46`
- `0bts lib version: v2.8.2`

It also contains:
- `R75 5.0`
- `R75 5.1`
- `R75 5.2`

The lazercore repository's `Compiled/RK_R75_Stock_Firmware.hex` was converted to binary and matches the older 2024 stock firmware metadata. Therefore the newer 2025 firmware dump from this physical keyboard is the preferred recovery copy.

### Firmware location in the flash dump

The 256 KiB dump is a raw flash image beginning at MCU address:

`0x08000000`

The older repository stock HEX converts to a 67,436-byte binary:

`67436 bytes = 0x1076C`

The corresponding application firmware in the 256 KiB dump begins at flash offset 0, i.e. address `0x08000000`, and the meaningful firmware/data extends beyond the old HEX's 67,436-byte length.

The dump's last non-zero byte is currently known at:

`0x10B61`

so the last non-zero byte is at offset 68,449 and the next byte is `0x10B62`.

There are internal zero-filled regions, so do NOT assume the first zero run marks the end of the firmware.

The region around `0x0F600` through `0x10B61` contains valid-looking application data/tables, not simply unused flash.

### Bootloader

The DFU bootloader is entered by the keyboard reset mechanism. Pressing the board's reset button caused the device to enumerate as:

`342D:DFA0 — WB Device in DFU Mode`

then after leaving DFU it returned as:

`342D:E484 — R75 QMK`

The DFU updater's normal upload/download commands operate on the 256 KiB application/main flash exposed by the device. We have NOT used toolbox mode (`-t`), and have not disabled read protection or intentionally touched system/bootloader memory.

Do not make claims that the bootloader is physically impossible to overwrite without evidence from the MCU reference manual / DFU implementation. For this project, simply avoid modifying bootloader/system memory and use normal DFU firmware flashing.

## Repository structure

There are two relevant source trees:

1. `source/keyboards/rk/r75/...`
2. `source/qmk_firmware/keyboards/rk/r75/...`

The repository includes ANSI and ISO variants. The user's board is ANSI.

The bundled QMK tree contains:

`source/qmk_firmware/keyboards/rk/r75/ansi/`

and

`source/qmk_firmware/keyboards/rk/r75/iso/`

The standalone source tree also contains:

`source/keyboards/rk/r75/ansi/`
`source/keyboards/rk/r75/iso/`
`source/keyboards/rk/r75/custom/`
`source/keyboards/rk/r75/customiso/`

The user already established that the `custom` directory is NOT a keyboard currently known to the installed upstream QMK CLI. Therefore:

`qmk info -kb rk/r75/custom`

fails with:

`invalid keyboard_folder value: 'rk/r75/custom'`

Do not tell the user that upstream QMK already knows this keyboard. The repository contains the source; the user's installed QMK does not.

## Community repositories

Two relevant community projects were examined:

### Royal-Kludge-R75

GitHub:
https://github.com/snakkarike/Royal-Kludge-R75

This repository contains the reverse-engineered QMK source, stock firmware HEX files, layouts, and SignalRGB/OpenRGB-related code.

### lazercore

GitHub:
https://github.com/pk-vishnu/lazercore

It contains compiled firmware including:

`Compiled/Lazercore_v1.0.1_RK_R75_ANSI.hex`

and:

`Compiled/RK_R75_Stock_Firmware.hex`

The latter is the same older 2024 stock firmware described above.

## Firmware philosophy

The community code is the code we can actually compile and modify.

We do NOT have Hangsheng's proprietary source code for the factory firmware.

The stock dump exists primarily as a recovery artifact and as a reverse-engineering/reference artifact.

The intended workflow is:

community QMK source
→ inspect configuration
→ compile custom firmware
→ inspect generated HEX/BIN
→ verify target/address/size
→ only then consider flashing

Do not attempt to reconstruct Hangsheng's proprietary firmware from the dump just to make custom firmware. Custom firmware should be based on the community source.

## Safety rules for Codex

1. NEVER delete or overwrite:
   - `r75-stock-wb32-dfu-256k.bin`
   - `~/r75-stock-wb32-dfu-256k.bin`
   - any cloud backup
2. NEVER run a firmware download/flash command.
3. NEVER invoke `wb32-dfu-updater_cli -D`.
4. NEVER invoke toolbox mode (`-t`) unless the user explicitly asks for it.
5. Do not modify bootloader-related code.
6. Do not assume an address without inspecting the actual generated HEX and the source configuration.
7. Do not change the MCU/processor declaration unless evidence requires it.
8. Do not silently replace the bundled QMK source with upstream QMK.
9. Preserve the existing repository structure.
10. Before making source changes, inspect the relevant ANSI `keyboard.json`, `config.h`, `mcuconf.h`, `rules.mk`, keymap, and README.
11. Prefer small, reversible changes.
12. After changes, show a diff and build result.
13. Do not flash anything automatically.

## User's development environment

- OS: EndeavourOS / Arch Linux
- Shell: zsh
- Editor preference: `nvim`
- File viewing preference: `bat`
- User expects commands appropriate for Linux/Arch.
- The user is technically experienced; avoid beginner explanations unless requested.

## Current task

Prepare the bundled community QMK source for compiling a custom ANSI R75 firmware.

First inspect the existing source/configuration and determine:

1. How the bundled QMK tree is intended to be built.
2. Which exact keyboard target corresponds to the ANSI board.
3. Whether the bundled QMK tree is complete enough to build standalone.
4. Whether any parent QMK files/configuration are missing.
5. What the current default and VIA keymaps do.
6. Whether there are any obvious configuration inconsistencies between `source/keyboards/rk/r75/ansi` and `source/qmk_firmware/keyboards/rk/r75/ansi`.
7. Do not make changes until the relevant source files have been inspected.

The immediate goal is NOT to design the final keymap. First get a clean, reproducible build of the existing community ANSI firmware.

After a successful build, report:

- exact build command
- generated firmware filename(s)
- generated format(s)
- generated size
- whether the result is HEX/BIN
- any relevant flash/load address information encoded in the HEX
- any warnings
- SHA-256 of the generated firmware
- whether the output appears suitable for the WB32 DFU tool

Do not flash it.
