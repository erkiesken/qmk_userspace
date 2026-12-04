# My QMK keymaps

Personal QMK userspace with my keymaps. For generic userspace usage, see the
[original qmk_userspace README](https://github.com/qmk/qmk_userspace/blob/main/README.md).

## Layout

| Path | What |
|---|---|
| `keyboards/keyboardio/atreus/keymaps/erkiesken/` | Keyboardio Atreus keymap |
| `keyboards/atreus62/keymaps/erkiesken/` | Atreus62 keymap (Liatris controller) |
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

## Notes from migrating off the old qmk_firmware fork

These came up when moving from the old fork (`~/my/repos/qmk_firmware_my`) to current QMK:

- Mouse keycodes were renamed: `KC_MS_L` → `MS_LEFT`, `KC_WH_U` → `MS_WHLU`, `KC_BTN1` → `MS_BTN1`, and so on.
- Combos: QMK now counts `key_combos[]` itself, so drop `COMBO_LEN` / `COMBO_COUNT`.
- `TAPPING_FORCE_HOLD` was replaced by `#define QUICK_TAP_TERM 0`.
- `QMK_KEYS_PER_SCAN` was removed.
- GPIO: `setPinOutput` → `gpio_set_pin_output`, `writePinHigh` → `gpio_write_pin_high`.
