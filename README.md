# Lily58 keymap for English and Thai

> **Branches:** [Overview (`master`)](https://github.com/KzDG/zmk-config/tree/master) · [Corne](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) · [Keychron Orca echo](https://github.com/KzDG/zmk-config/tree/ORCA-ECHO-en-th-keymap) · **Lily58** (you are here)

Three layers for the 58-key **Lily58** on **nice!nano v2**, with **Thai Kedmanee** set in your OS. The Lily58 has a full number row, so **every Kedmanee key sits on the base layer**, and you never hold a layer key to type Thai. Lower adds a numpad, arrows and F-keys; Raise holds Bluetooth and system keys.

> **Interactive version:** [`docs/lily58-en-th-keymap.html`](docs/lily58-en-th-keymap.html) lets you switch layers, flip between English and Thai output, toggle Shift, and search for any character. GitHub shows HTML as code, so **download the file and open it in a browser**. The live page is also on Claude: [Lily58 EN TH keymap](https://claude.ai/artifact/WraawP42vzhDWymoVaU8SU) (opens only for the owner's account).

**Contents:** [Layers](#layers) · [Finding Thai characters](#finding-thai-characters) · [Keymap setup](#keymap-setup) · [Firmware and devices](#firmware-and-devices) · [Computer settings](#computer-settings) · [Build and flash](#build-and-flash) · [Good to know](#good-to-know) · [Files](#files)

---

## Layers

The keyboard only sends key codes, and your computer turns them into Thai with its **Kedmanee** layout. So each key types the English character in English mode and the Thai character in Thai mode. Key positions come from ZMK's own Lily58 layout, including the two angled inner thumb keys.

### Base: every Kedmanee key

![Base layer](docs/img/lily58-layer-base.svg)

- **Number row:** <kbd>`</kbd> <kbd>1</kbd>–<kbd>0</kbd> <kbd>-</kbd>. In Thai: **_ ๅ / - ภ ถ ุ ึ ค ต จ ข**, with no layer key
- **Esc** on the home-row outer key: tap for Esc, hold for **Ctrl**. <kbd>`</kbd> takes Esc's old spot, left of 1.
- **Right outer column:** <kbd>-</kbd> (**ข**), <kbd>[</kbd> (**บ**), <kbd>'</kbd> (**ง**)
- **Inner keys:** left = **EN/TH** (<kbd>Ctrl + Space</kbd>), right = <kbd>]</kbd> (**ล**)
- **Thumbs:** Alt, ⌘/Win, Lower, Space | Enter, Raise, Backspace, <kbd>=</kbd> (**ช**)

### Lower: numpad, arrows, F-keys (hold left thumb)

![Lower layer](docs/img/lily58-layer-lower.svg)

- F1–F12 across the number row
- Arrows as an inverted T on E S D F, with Home/End beside Up, PgUp/PgDn on Q and A, and media keys on Z X C V
- Right hand: a numpad on **keypad codes** (7 8 9 on U I O, 4 5 6 on J K L, 1 2 3 on M , .), with 0 and . on the right thumbs. It types real digits even in Thai mode.

### Raise: Bluetooth and system (hold right thumb)

![Raise layer](docs/img/lily58-layer-raise.svg)

- Bluetooth profiles 1–5 on the number keys 1–5, then <kbd>BT clr</kbd> and <kbd>USB/BT</kbd> on Q and W
- <kbd>\</kbd> (**ฃ**, rare) on A, then Delete, Insert and Print Screen
- **Studio unlock** on the left outer thumb, which lets ZMK Studio edit keys over USB

---

## Finding Thai characters

| Where | Thai characters |
|---|---|
| Base, no Shift | _ ๅ / - ภ ถ ุ ึ ค ต จ ข · ๆ ไ ำ พ ะ ั ี ร น ย บ · ฟ ห ก ด เ ้ ่ า ส ว ง · ผ ป แ อ ิ ื ท ม ใ ฝ · ล (right inner) · ช (right outer thumb) |
| Base + Shift | % + ๑ ๒ ๓ ๔ ู ฿ ๕ ๖ ๗ ๘ · ๐ " ฎ ฑ ธ ํ ๊ ณ ฯ ญ ฐ · ฤ ฆ ฏ โ ฌ ็ ๋ ษ ศ ซ . · ( ) ฉ ฮ ฺ ์ ? ฒ ฬ ฦ · , · ๙ |
| Raise | ฃ, and ฅ with Shift |
| Lower numpad | 0–9 . / * - + (Arabic digits, in either language) |

Not on Kedmanee at all: ๏ ๚ ๛. Thai mode also has no `@ # $ & * = ; : { } < >`, so switch to English for email addresses, URLs and code.

---

## Keymap setup

### Layer 0: Base

1. **Number row stays a number row:** <kbd>`</kbd> <kbd>1</kbd>–<kbd>0</kbd> <kbd>-</kbd>.
2. **Esc moves to the home-row outer key:** tap for Esc, hold for Ctrl. <kbd>`</kbd> takes Esc's old spot.
3. **Right outer column, in Kedmanee order:** <kbd>-</kbd> after 0, <kbd>[</kbd> after P, <kbd>'</kbd> after ;.
4. **Inner keys:** left EN/TH (<kbd>Ctrl + Space</kbd>), right <kbd>]</kbd>.
5. **Right outer thumb** (stock: GUI) becomes <kbd>=</kbd>.

### Layer 1: Lower, hold left thumb

1. F1–F12 on the number row.
2. Arrows on E S D F, Home and End on W and R, PgUp and PgDn on Q and A, media on Z X C V.
3. Numpad on the right hand with keypad codes, plus 0 and . on the right thumbs.

### Layer 2: Raise, hold right thumb

1. BT1–BT5 on 1–5, BT clr and USB/BT on Q and W.
2. <kbd>\</kbd>, Delete, Insert, Print Screen on A S D F.
3. Studio unlock on the left outer thumb.

### Tap-hold setting

The Esc/Ctrl key uses the `balanced` flavor with `require-prior-idle-ms`, so it always taps while you're typing fast and never fires Ctrl mid-word. Hold it and press another key for Ctrl, for example Ctrl + C.

---

## Firmware and devices

| Lily58 build | How to apply this map |
|---|---|
| **Wireless, nice!nano (ZMK, this branch)** | Everything here. Pinned to ZMK v0.3.0, the same version as the Corne branch. |
| Wired, Pro Micro (Vial or VIA) | Same map. Set the Esc/Ctrl key as `LCTL_T(KC_ESC)`, EN/TH as `LCTL(KC_SPC)`, and the numpad with `KC_P0`–`KC_P9`. |

### Two laptops and 2–4 devices

- nice!nano gives you 5 Bluetooth profiles. **BT1 is the work laptop, BT2 the personal laptop, BT3 a phone or tablet.** Hold Raise and press 1, 2 or 3 to switch.
- If the work laptop doesn't allow Bluetooth, plug in the left half with USB-C and press <kbd>USB/BT</kbd> (Raise + W).
- Add **Thai Kedmanee on each laptop**.

---

## Computer settings

- **macOS:** add the Thai input source and keep "Select the previous input source" on <kbd>Ctrl + Space</kbd> (the default). That's what EN/TH sends.
- **Windows:** add Thai Kedmanee. Windows doesn't switch with <kbd>Ctrl + Space</kbd>, so press <kbd>Win + Space</kbd>: the ⌘/Win thumb and the Space thumb. Move "Between input languages" off <kbd>Grave Accent</kbd> so <kbd>`</kbd> can type _ and %, and leave Num Lock on for the numpad.

---

## Build and flash

1. Push to this branch. GitHub Actions builds the firmware.
2. Open **Actions**, open the latest run, and download **firmware**.
3. Double-tap reset on the **left** half so it mounts as `NICENANO`, then drag on `lily58_left.uf2`.
4. Do the same on the **right** half with `lily58_right.uf2`.
5. If the halves stop seeing each other, flash the `settings_reset` file to both, then the left and right files again. Re-pair your laptops afterwards.

**Screens:** if your Lily58 has nice!view headers, add `nice_view_adapter nice_view` after the shield name in `build.yaml`.

---

## Good to know

- Both Shift keys are in their usual places. Press Shift with the opposite hand: right Shift for ฤ ฆ ฏ โ ฌ, left Shift for ณ ศ ษ ซ.
- ZMK Studio changes are stored on the keyboard and override this keymap until you clear them in Studio.

---

## Files

| Path | What it does |
|---|---|
| [`config/lily58.keymap`](config/lily58.keymap) | English + Thai keymap: Base, Lower, Raise |
| [`config/lily58.conf`](config/lily58.conf) | Sleep and right-half battery reporting |
| [`config/west.yml`](config/west.yml) | Pins ZMK to v0.3.0 |
| [`build.yaml`](build.yaml) | Builds `lily58_left` and `lily58_right` on `nice_nano_v2`, plus `settings_reset` |
| [`.github/workflows/build.yml`](.github/workflows/build.yml) | Build workflow from the same ZMK release |
| [`docs/lily58-en-th-keymap.html`](docs/lily58-en-th-keymap.html) | Interactive version of this page |
| [`tools/make_layer_images.py`](tools/make_layer_images.py) | Redraws the layer images |
