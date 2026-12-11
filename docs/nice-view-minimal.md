# Corne (nice!nano v2 + nice!view) – minimal screen

The left screen shows Bluetooth profiles 1–3 with the device name, both halves' battery as a percentage, the layer name, held modifiers (C S A G) and WPM.
The right screen shows its own battery, its link to the left half, and a 1-bit picture.
See `tools/screen_preview.png`.

## Files in this folder

| Path | What it does |
|---|---|
| `config/west.yml` | Pins ZMK to v0.3.0, the release this screen code is written for |
| `.github/workflows/build.yml` | Uses the build workflow from that same release |
| `zephyr/module.yml` | Lets ZMK load the screen code from this repo |
| `boards/shields/nice_view_minimal/` | The screen code (replaces the stock `nice_view` shield) |
| `build.yaml` | Builds both halves with `nice_view_minimal` on `nice_nano_v2` |
| `config/corne.conf` | Screen settings, profile names, right-battery reporting, sleep |
| `config/corne.keymap` | Your English + Thai keymap (unchanged) |
| `tools/make_art.py` | Makes a new right-screen picture |

## Steps

1. **Everything is already in this repo**, at the paths in the table above.
2. To go back to the stock screen, change `nice_view_minimal` to `nice_view` in `build.yaml`.
3. **Set the profile names** in `config/corne.conf`, up to 8 characters each (A–Z, 0–9).
4. **Push.** In GitHub, open **Actions** and wait for the build. When it finishes, download the `firmware` file from the run summary.
5. **Flash.** Double-tap reset on the left half so it mounts as `NICENANO`, then drag on `corne_left.uf2`. Do the same on the right half with `corne_right.uf2`.
6. If the halves don't connect to each other afterwards, flash `settings_reset` to both, then the left and right files again. Re-pair your laptops after that, because a settings reset clears their pairings too.

## Change the picture (optional)

```
pip install pillow
python3 tools/make_art.py --text "ก" --font /path/to/a-thai-font.ttf
python3 tools/make_art.py --image my_logo.png
```

This rewrites `boards/shields/nice_view_minimal/widgets/art.c`. The picture area is 68 × 92 pixels, and dark pixels become ink.

## If the build fails

The code is written against ZMK v0.3.0 and LVGL 8.3. It was checked against both APIs but hasn't been compiled for the nice!nano yet, so the first Actions run is the real test. If it fails, copy the red error lines from the log and fix from there.

## Credits

Based on ZMK's `nice_view` shield (MIT, The ZMK Contributors).
