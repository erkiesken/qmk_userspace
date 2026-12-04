# My QMK keymaps

Personal QMK userspace with my keymaps. For generic userspace usage, see the
[original qmk_userspace README](https://github.com/qmk/qmk_userspace/blob/main/README.md).

## Layout

| Path | What |
|---|---|
| `keyboards/keyboardio/atreus/keymaps/erkiesken/` | Keyboardio Atreus keymap |
| `keyboards/atreus62/keymaps/erkiesken/` | Atreus62 keymap (Liatris controller) |
| `keyboards/s_ol/0xc_pad/keymaps/minecraft/` | s-ol 0xC.pad macropad, Minecraft keys + custom RGB effect |
| `users/erkiesken/` | Shared `rules.mk` / `config.h` (combos, caps word, mouse keys, tapping) |
| `qmk.json` | Build targets for `qmk userspace-compile` |

`users/erkiesken/` is picked up automatically because the keymap name matches.

## Setup (one time)

```sh
qmk config user.qmk_home=~/code/qmk_firmware
qmk config user.overlay_dir="$(realpath .)"   # run from this folder
```

Firmware files end up in this folder (`*.hex`, `*.uf2`).

## Build everything

```sh
qmk userspace-compile
```

Shortcuts for the commands below are in `dotree.dt`. Run `dotree -l` in this folder
(`c` = compile, `f` = flash; e.g. `dotree -l ca` compiles the Atreus, `dotree -l C` builds everything).

## Keyboardio Atreus

```sh
qmk compile -kb keyboardio/atreus -km erkiesken
qmk flash   -kb keyboardio/atreus -km erkiesken   # hold top-left key while plugging in (bootmagic), or press reset on the underside
```

Output: `keyboardio_atreus_erkiesken.hex`. Firmware is close to the flash limit
(~93% of 28 KB), so watch the size when adding features.

## Atreus62 (Liatris / RP2040)

The board is defined for a Pro Micro but runs on a splitkb Liatris, so it
**must** be built with the converter (already set in `qmk.json`):

```sh
qmk compile -kb atreus62 -km erkiesken -e CONVERT_TO=liatris
qmk flash   -kb atreus62 -km erkiesken -e CONVERT_TO=liatris
```

Or copy `atreus62_erkiesken_liatris.uf2` onto the `RPI-RP2` drive that shows up
when you hold BOOT on the Liatris while pressing reset or plugging it in. Double-tap reset
isn't enabled in this build.

Note: with a converter active, pins use Pro Micro names (`D3`, `B4`, …) or raw
RP2040 numbers (`24` for the Liatris power LED). `GPxx` names are not defined.

## s-ol 0xC.pad (minecraft)

```sh
qmk compile -kb s_ol/0xc_pad -km minecraft
qmk flash   -kb s_ol/0xc_pad -km minecraft
```

Output: `s_ol_0xc_pad_minecraft.hex`. The default RGB mode is the custom
`RGB_TESTING` effect from `rgb_matrix_user.inc`. Its keymap name isn't
`erkiesken`, so `users/erkiesken/` is not applied to it.

## Notes from migrating off the old qmk_firmware fork

These came up when moving from the old fork (`~/my/repos/qmk_firmware_my`) to current QMK:

- RGB matrix keycodes were renamed: `RGB_RMOD` → `RM_PREV` (`RGB_*` now means underglow only).
- Mouse keycodes were renamed: `KC_MS_L` → `MS_LEFT`, `KC_WH_U` → `MS_WHLU`, `KC_BTN1` → `MS_BTN1`, and so on.
- Combos: QMK now counts `key_combos[]` itself, so drop `COMBO_LEN` / `COMBO_COUNT`.
- `TAPPING_FORCE_HOLD` was replaced by `#define QUICK_TAP_TERM 0`.
- `QMK_KEYS_PER_SCAN` was removed.
- GPIO: `setPinOutput` → `gpio_set_pin_output`, `writePinHigh` → `gpio_write_pin_high`.
