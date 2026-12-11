# Corne keymap for English and Thai

Three layers for a 42-key wireless Corne on **nice!nano v2** controllers (3×6 plus 3 thumb keys a side), with **nice!view** screens on both halves and **Thai Kedmanee** set in your OS. Common Thai letters stay on the base layer, Fn1 is a real number row, and a custom screen shows Bluetooth profiles, both batteries, the layer and held modifiers.

> **Interactive version:** [`docs/corne-en-th-keymap.html`](docs/corne-en-th-keymap.html) lets you switch layers, flip between English and Thai output, toggle Shift, and search for any character. GitHub shows HTML as code, so **download the file and open it in a browser**. The live page is also on Claude: [Corne EN TH keymap](https://claude.ai/artifact/Gk5u4c84dz9M1Bg77Rr5nW) (opens only for the owner's account).

**Contents:** [Layers](#layers) · [Finding Thai characters](#finding-thai-characters) · [Keymap setup](#keymap-setup) · [Tap-hold settings](#tap-hold-settings) · [Firmware and devices](#firmware-and-devices) · [Computer settings](#computer-settings) · [nice!view screens](#niceview-screens) · [Build and flash](#build-and-flash) · [Files](#files) · [Older setups](#older-setups)

---

## Layers

The keyboard only sends key codes, and your computer turns them into Thai with its **Kedmanee** layout. So each key below types the English character in English mode and the Thai character in Thai mode.

### Base: both languages

![Base layer](docs/img/layer-base.svg)

- Alphas and outer columns: <kbd>Tab</kbd>, <kbd>Shift</kbd>, <kbd>[</kbd> (บ), <kbd>'</kbd> (ง), <kbd>;</kbd> (ว)
- **Left home outer key:** tap for **EN/TH** (sends <kbd>Win/⌘ + Space</kbd>), hold for **Ctrl**
- **Right bottom outer key:** tap for <kbd>]</kbd> (**ล**), hold for **Right Shift**
- **Thumbs:** left <kbd>Win/⌘</kbd> <kbd>Fn1</kbd> <kbd>Space</kbd>, right <kbd>⌫</kbd> <kbd>Fn2</kbd> <kbd>Enter</kbd> (hold for **Alt/⌥**)

### Fn1: number row and arrows (hold left thumb)

![Fn1 layer](docs/img/layer-fn1.svg)

- **Top row:** <kbd>`</kbd> <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd> <kbd>-</kbd>, a full keyboard's number row in its usual order. In Thai: **_ ๅ / - ภ ถ | ุ ึ ค ต จ ข**
- **Arrows** on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, then <kbd>\</kbd> (**ฃ**) and <kbd>=</kbd> (**ช**)
- Esc, Home, PgUp, PgDn, End on the left home row, and Delete at bottom right

### Fn2: numpad, F-keys and devices (hold right thumb)

![Fn2 layer](docs/img/layer-fn2.svg)

- **Right hand:** a numpad on **keypad codes**, so it types real digits even in Thai mode
- **Left hand:** F1–F12, then <kbd>BT1</kbd>–<kbd>BT3</kbd>, volume and Play/Pause
- **Right outer column:** <kbd>BT clr</kbd> clears the current Bluetooth profile, and <kbd>USB/BT</kbd> switches between cable and wireless output
- **Left outer thumb:** unlocks ZMK Studio

---

## Finding Thai characters

| Where | Thai characters |
|---|---|
| Base, no Shift | ๆ ไ ำ พ ะ ั ี ร น ย บ · ฟ ห ก ด เ ้ ่ า ส ว ง · ผ ป แ อ ิ ื ท ม ใ ฝ ล |
| Base + Shift | ๐ " ฎ ฑ ธ ํ ๊ ณ ฯ ญ ฐ · ฤ ฆ ฏ โ ฌ ็ ๋ ษ ศ ซ . · ( ) ฉ ฮ ฺ ์ ? ฒ ฬ ฦ , |
| Fn1 | _ ๅ / - ภ ถ ุ ึ ค ต จ ข · ฃ ช |
| Fn1 + Shift | % + ๑ ๒ ๓ ๔ ู ฿ ๕ ๖ ๗ ๘ · ฅ ๙ |
| Fn2 numpad | 0–9 . / * - + (Arabic digits, in either language) |

Not on Kedmanee at all: ๏ ๚ ๛. Thai mode also has no `@ # $ & * = ; : { } < >`, so switch to English for email addresses, URLs and code.

---

## Keymap setup

### Layer 0: Base, shared by both languages

1. The alphas and outer columns are the same as a standard QWERTY board: <kbd>Tab</kbd>, <kbd>Shift</kbd>, <kbd>[</kbd> (บ), <kbd>'</kbd> (ง), <kbd>;</kbd> (ว).
2. Left home-row outer key: **tap** sends the EN/TH macro (<kbd>Win/⌘ + Space</kbd>), **hold** gives Ctrl.
3. Right bottom outer key: **tap** <kbd>]</kbd> (ล), **hold** Right Shift.
4. Thumbs, left: <kbd>Win/⌘</kbd> <kbd>Fn1</kbd> <kbd>Space</kbd>. Right: <kbd>⌫</kbd> <kbd>Fn2</kbd> and <kbd>Enter</kbd> (hold for Alt/⌥).

### Layer 1: Fn1, hold

1. Top row: <kbd>`</kbd> <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd> <kbd>-</kbd>.
2. Arrows on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, then <kbd>\</kbd> and <kbd>=</kbd>. Esc, Home, PgUp, PgDn, End on the left home row, Delete at bottom right.

### Layer 2: Fn2, hold

1. Right hand: a numpad on keypad codes.
2. Left hand: F1–F12, then <kbd>BT1</kbd>–<kbd>BT3</kbd>, volume and Play/Pause.
3. Right outer column: <kbd>BT clr</kbd> and <kbd>USB/BT</kbd>.

---

## Tap-hold settings

- Thai uses Shift mid-word (เธอ, โดย, ณ), so the <kbd>]</kbd>/Shift key must turn into Shift the moment you press another key. It uses the **balanced** flavor with a tapping term of about **200 ms**.
- `require-prior-idle-ms` is **not** used on that key, because it would stop Shift from working mid-word. It is used on the Ctrl and Alt keys, so fast typing never fires them by accident.
- If <kbd>]</kbd> turns into Shift when you meant ล, raise `tapping-term-ms` in `mt_sft`. If Shift is slow to kick in, lower it.

---

## Firmware and devices

This board runs **ZMK**, since nice!nano is a wireless controller. The table is for anyone moving the map to a different Corne.

| Firmware | What works |
|---|---|
| **ZMK (nice!nano, this repo)** | Everything here. EN/TH is a hold-tap that taps `LG(SPACE)` and holds Ctrl, with no macro needed. |
| Vial (wired) | Everything. Build EN/TH plus Ctrl as a Tap Dance: tap sends the macro, hold sends Ctrl. |
| VIA (wired) | Mod-tap only works with plain keys, not macros. Use <kbd>]</kbd>/Shift and Enter/Alt as mod-taps. Make the left home outer key plain Ctrl, and put EN/TH on a Fn2 key. |

### Two laptops and 2–4 devices

- nice!nano gives you 5 Bluetooth profiles. **BT1 is the work laptop, BT2 the personal laptop, BT3 a phone or tablet.** Hold Fn2 and tap Z, X or C to switch.
- If the work laptop doesn't allow Bluetooth, plug the left half in with USB-C and press <kbd>USB/BT</kbd> (Fn2) to type over the cable.
- Add **Thai Kedmanee on each laptop**. The keyboard sends key codes, and each computer turns them into Thai.

---

## Computer settings

- **Windows:** add Thai Kedmanee. In the input-language hot keys, move "Between input languages" off <kbd>Grave Accent</kbd>, so <kbd>`</kbd> can type _ and %. Leave Num Lock on for the Fn2 numpad.
- **macOS:** add the Thai input source. To use the same EN/TH key as on Windows, move Spotlight to <kbd>⌥ + Space</kbd> and set "Select the previous input source" to <kbd>⌘ + Space</kbd>.

---

## nice!view screens

<img src="docs/img/screen-mockup.svg" alt="Left and right nice!view screens" width="350" align="right">

The **left half** connects to your computers, so it's the only half that knows the Bluetooth profile, the layer and the modifier keys. It shows all the live status. The **right half** only knows its own battery and its link to the left, so its screen stays quiet.

**Left screen**

- **Profiles 1 2 3:** filled is active, outline is paired, dashed is free. The name under the boxes (WORK, HOME, TAB) is set in `corne.conf`.
- **Battery L and R:** both halves as a number with a thin bar.
- **Layer:** a filled block (BASE, FN1, FN2), from `display-name` in the keymap.
- **Modifiers C S A G:** light up while held, so you can confirm a tap-hold key did what you meant.
- **WPM:** small, at the bottom. It can be turned off.

**Right screen:** its own battery, its link to the left half, and a 1-bit picture (ก by default).

> **The screen never shows the current key or key position.** That would show every keystroke, passwords included, to anyone near your desk.
>
> **No EN/TH indicator either.** The keyboard can't tell which language your computer is in. Counting EN/TH key presses goes wrong as soon as you switch with the mouse or move to another laptop.

<br clear="right">

**Pixel preview** (actual 68 × 160 coordinates, approximate fonts):

<img src="docs/img/screen-preview.png" alt="Pixel preview of both screens" width="296">

**Name status**

- `WORK ?` means that laptop is paired but not connected right now.
- `PAIRING` means the profile is free and waiting for a new device.
- `USB` means output is going over the cable.
- The right battery shows `--` until the right half reports its level, shortly after it connects.

**Screen settings** in `config/corne.conf`:

```conf
CONFIG_NICE_VIEW_MINIMAL_PROFILE_1_NAME="WORK"   # up to 8 characters
CONFIG_NICE_VIEW_MINIMAL_PROFILE_2_NAME="HOME"
CONFIG_NICE_VIEW_MINIMAL_PROFILE_3_NAME="TAB"
CONFIG_NICE_VIEW_MINIMAL_SHOW_WPM=y               # n to hide
# CONFIG_NICE_VIEW_MINIMAL_INVERTED=y             # light text on a dark screen
```

**Change the picture:** `python3 tools/make_art.py --text "ก" --font /path/to/thai-font.ttf`, or `--image my_logo.png`. This rewrites `widgets/art.c` at 68 × 92 px.

---

## Build and flash

The firmware is **pinned to ZMK v0.3.0** in `config/west.yml` and `.github/workflows/build.yml`. Both halves build on GitHub Actions, using 43% of flash on the left and 33% on the right.

1. Push to this branch. GitHub Actions builds the firmware.
2. Open **Actions**, open the latest run, and download **firmware**.
3. Double-tap reset on the **left** half so it mounts as `NICENANO`, then drag on `corne_left.uf2`.
4. Do the same on the **right** half with `corne_right.uf2`.
5. If the halves stop seeing each other, flash the `settings_reset` file to both, then the left and right files again. Re-pair your laptops afterwards, because the reset clears their pairings too.

**ZMK Studio** lets you change keys in a browser without rebuilding. Plug in the left half, hold Fn2 and press the left outer thumb key to unlock.

**Troubleshooting**

- **Right battery stays `--`:** check that `CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING=y` is in `corne.conf`.
- **Screen still looks stock:** `build.yaml` still says `nice_view`, or `zephyr/module.yml` is missing.
- **Back to the stock screen:** change `nice_view_minimal` to `nice_view` in `build.yaml`.

---

## Files

| Path | What it does |
|---|---|
| [`config/corne.keymap`](config/corne.keymap) | English + Thai keymap: Base, Fn1, Fn2 |
| [`config/corne.conf`](config/corne.conf) | Screen settings, profile names, right-battery reporting, sleep, Bluetooth power, debounce |
| [`config/west.yml`](config/west.yml) | Pins ZMK to v0.3.0 |
| [`build.yaml`](build.yaml) | Builds `corne_left` and `corne_right` with `nice_view_minimal` on `nice_nano_v2`, plus `settings_reset` |
| [`.github/workflows/build.yml`](.github/workflows/build.yml) | Build workflow from the same ZMK release |
| [`zephyr/module.yml`](zephyr/module.yml) | Lets ZMK load the screen code from this repo |
| [`boards/shields/nice_view_minimal/`](boards/shields/nice_view_minimal) | The custom screen, based on ZMK's `nice_view` shield |
| [`tools/make_art.py`](tools/make_art.py) | Makes a new right-screen picture |
| [`docs/corne-en-th-keymap.html`](docs/corne-en-th-keymap.html) | Interactive version of this page |
| [`docs/nice-view-minimal.md`](docs/nice-view-minimal.md) | Screen setup notes |

---

## Older setups

`CORNE-wireless-5-COLUMN+nice!view` and `CORNE-wireless-6-COLUMN` are the earlier setups. To archive them as tags and remove the branches, run this from a clone (keep the single quotes, because `!` breaks inside double quotes):

```bash
git fetch origin
git tag -a 'archive/CORNE-wireless-5-COLUMN+nice!view' 'origin/CORNE-wireless-5-COLUMN+nice!view' -m 'Archived'
git tag -a 'archive/CORNE-wireless-6-COLUMN' 'origin/CORNE-wireless-6-COLUMN' -m 'Archived'
git push origin 'archive/CORNE-wireless-5-COLUMN+nice!view' 'archive/CORNE-wireless-6-COLUMN'
git push origin --delete 'CORNE-wireless-5-COLUMN+nice!view' 'CORNE-wireless-6-COLUMN'
```

To bring one back as a branch: `git push origin 'archive/<name>:refs/heads/<name>'`

---

Screen code based on ZMK's `nice_view` shield (MIT, The ZMK Contributors).
