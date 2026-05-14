# qmk_userspace — Miryoku for current QMK

A focused [QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace)
overlay that builds the [Miryoku](https://github.com/manna-harbour/miryoku)
layout against current QMK firmware.

## Why this exists

QMK removed in-tree user keymaps (`users/<name>/`) and Miryoku QMK hasn't yet
migrated to the new External Userspace mechanism, so the upstream build
instructions no longer work on current QMK
([discussion #287](https://github.com/manna-harbour/miryoku/discussions/287)).

This repo is a working overlay you can drop next to a current `qmk_firmware`
checkout. The Miryoku userspace files (`users/miryoku/`) and community-layout
keymaps (`layouts/split_3x5_3/miryoku/`, `layouts/split_3x6_3/miryoku/`) are
ported verbatim from [drashna's WIP port](https://github.com/drashna/qmk_userspace/tree/miryoku),
which carries the C-level compatibility fixes for current QMK.

The only original work in this repo is the mapping for keyboards whose layouts
aren't already covered by the community layouts — currently just
`crkbd/rev4_1/standard` (46-key Corne v4.1).

## Status

| Keyboard | Status |
| --- | --- |
| `crkbd/rev4_1/standard` (Corne v4.1, 46-key) | Builds. Untested on hardware. |
| Anything using `split_3x5_3` community layout | Inherited from drashna's port. |
| Anything using `split_3x6_3` community layout | Inherited from drashna's port. |

## Build

Prerequisites: a working `qmk` CLI and a `qmk_firmware` clone on disk.

```sh
qmk config user.qmk_home=/path/to/qmk_firmware
qmk config user.overlay_dir=/path/to/this/repo

# build everything in qmk.json
qmk userspace-compile

# or build one target directly
qmk compile -kb crkbd/rev4_1/standard -km miryoku
```

The resulting `.uf2` (or `.hex`/`.bin`, depending on board) lands in this
repo's root. Flash it the usual way — for the Corne v4.1, double-tap the reset
button on one half and drag the `.uf2` onto the `RPI-RP2` drive, then repeat
for the other half.

## Customising the layout

Miryoku's flavor knobs are make variables. Set them before invoking the build:

```sh
MIRYOKU_ALPHAS=COLEMAKDH MIRYOKU_NAV=INVERTEDT qmk compile -kb crkbd/rev4_1/standard -km miryoku
```

See [`users/miryoku/readme.org`](users/miryoku/readme.org) for the full set of
options (`MIRYOKU_ALPHAS`, `MIRYOKU_EXTRA`, `MIRYOKU_TAP`, `MIRYOKU_NAV`,
`MIRYOKU_CLIPBOARD`, `MIRYOKU_LAYERS`, `MIRYOKU_MAPPING`). For permanent
defaults, edit `users/miryoku/custom_rules.mk` and `users/miryoku/custom_config.h`.

## Adding another keyboard

If your keyboard advertises `split_3x5_3` or `split_3x6_3` as a community
layout (most splits do — check `info.json` / `keyboard.json` for
`community_layouts`), it should already work with no extra files. Try:

```sh
qmk userspace-add -kb <keyboard> -km miryoku
qmk compile -kb <keyboard> -km miryoku
```

If your keyboard has extra keys beyond Miryoku's 40 (e.g. the Corne v4.1's
46-key `LAYOUT_split_3x6_3_ex2`), you need a keyboard-specific mapping. See
[`keyboards/crkbd/rev4_1/standard/keymaps/miryoku/config.h`](keyboards/crkbd/rev4_1/standard/keymaps/miryoku/config.h)
for a worked example: a `LAYOUT_miryoku` macro that wraps the keyboard's own
layout macro, sending the extra positions to `XXX` (`KC_NO`).

## Attribution

- The Miryoku layout, userspace, and `miryoku_babel` generated headers are
  the work of [Manna Harbour](https://github.com/manna-harbour/miryoku),
  GPLv2.
- The current-QMK compatibility fixes (`key_override_t` signature, etc.) and
  the renaming to `users/miryoku/` were done by
  [drashna](https://github.com/drashna/qmk_userspace/tree/miryoku) as part of
  his personal userspace. This repo extracts just the Miryoku-relevant pieces.
- The `crkbd/rev4_1/standard` `LAYOUT_miryoku` mapping follows the approach
  outlined in
  [miryoku discussion #380](https://github.com/manna-harbour/miryoku/discussions/380).

## License

GPLv2, inherited from Miryoku. See [LICENSE](LICENSE).
