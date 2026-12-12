# Keychron Orca echo keymap for English and Thai

> **Branches:** [Overview (`master`)](https://github.com/KzDG/zmk-config/tree/master) · [Corne](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) · **Keychron Orca echo** (you are here) · [Lily58](https://github.com/KzDG/zmk-config/tree/LILY58-en-th-keymap)

Four layers for the 49-key **Keychron Orca echo** split keyboard with a built-in trackball (International Edition), with **Thai Kedmanee** set in your OS. Every Kedmanee key is reachable, and the most common Thai letters stay on the base layer.

> **Interactive version:** [`docs/orca-echo-en-th-keymap.html`](docs/orca-echo-en-th-keymap.html) lets you switch layers, flip between English and Thai output, toggle Shift, and search for any character. GitHub shows HTML as code, so **download the file and open it in a browser**. The live page is also on Claude: [Orca echo EN TH keymap](https://claude.ai/artifact/4Y6FJ2d1sQMuu5a2sf41ds) (opens only for the owner's account).

> **Status:** the key grid follows Keychron's product photo of the International Edition. Keychron's supported way to remap it is **Keychron Launcher** (web app). This branch has no firmware build: [`zmk/orca_echo.keymap`](zmk/orca_echo.keymap) is a reference copy of the layout.

**Contents:** [Why remap](#why-remap-for-thai) · [Layers](#layers) · [Finding Thai characters](#finding-thai-characters) · [Set up in Keychron Launcher](#set-up-in-keychron-launcher) · [Two laptops](#two-laptops-up-to-five-connections) · [Computer settings](#computer-settings) · [Good to know](#good-to-know) · [ZMK keymap reference](#zmk-keymap-reference) · [Files](#files)

---

## Why remap for Thai

The stock Orca echo has **49 keys, no number row and no right Shift**. Its English legends put `[ ] = \ `` ` `` and the numbers on Fn layers. Kedmanee uses all 47 character keys of a full keyboard, and many common Thai letters sit on those keys:

- **Number row:** ภ ถ ุ ึ ค ต จ ข ช (plus ๅ / -). Shifted, the Thai digits ๑–๙, ู and ฿.
- **`[` `]` `\`:** บ, ล, ฃ / ฐ, ฅ
- **Right Shift:** needed for left-hand shifted letters such as ฤ ฆ ฏ โ ฌ

This layout uses the board's spare keys (Caps, the right-side B, the right thumb key and M1–M4) to put บ ล ช ฃ, a right Shift and the language switch on the base layer. Fn1 becomes a real number row.

---

## Layers

The keyboard only sends key codes, and your computer turns them into Thai with its **Kedmanee** layout. So each key types the English character in English mode and the Thai character in Thai mode.

### Base: both languages

![Base layer](docs/img/orca-layer-base.svg)

- **Caps** (beside B): **EN/TH**, which sends <kbd>Ctrl + Space</kbd>
- **Right-side B** (left of N): <kbd>[</kbd> = **บ**
- **Right home row:** <kbd>;</kbd> (**ว**) and <kbd>'</kbd> (**ง**), with Enter moved to the **right thumb key** beside the trackball
- **M1–M4:** <kbd>]</kbd> (**ล**), <kbd>=</kbd> (**ช**), <kbd>\</kbd> (**ฃ**), **Right Shift**
- **Kept as printed:** Esc, Backspace, <kbd>-</kbd> (**ข**), Ctrl, Opt, ⌘, Fn2, Fn1, and Space on the left thumb

### Fn1: number row and arrows

![Fn1 layer](docs/img/orca-layer-fn1.svg)

- **Top row:** <kbd>`</kbd> <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd> <kbd>Del</kbd>, using plain number-row codes. In Thai: **_ ๅ / - ภ ถ ุ ึ ค ต จ**
- **Arrows** on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, and Home, PgUp, PgDn, End on the left home row
- The printed red legends show a numpad on Fn1. This map moves that numpad to Fn2, so the red legends won't match.

### Fn2: numpad, F-keys and devices

![Fn2 layer](docs/img/orca-layer-fn2.svg)

- **Right hand:** a numpad on **keypad codes**, in the same spots as the printed red numbers (7 8 9 on U I O, 4 5 6 on J K L, 1 2 3 on M , . and 0 on M1). It types real digits even in Thai mode.
- **Left hand:** F1–F12, then <kbd>BT1</kbd> <kbd>BT2</kbd> <kbd>BT3</kbd> <kbd>2.4G</kbd> under Z X C V, Mute on B and Play/Pause on Caps. Volume is on M3 and M4.

### Mouse: automatic when the trackball moves

![Mouse layer](docs/img/orca-layer-mouse.svg)

- Turn on **Auto Mouse Layer** in Launcher with Layer 3 as the target
- <kbd>J</kbd> is left click, <kbd>K</kbd> right click, <kbd>U</kbd> middle click, and <kbd>H</kbd>/<kbd>L</kbd> are back and forward. The wheel by the left thumb scrolls.

---

## Finding Thai characters

| Where | Thai characters |
|---|---|
| Base, no Shift | ๆ ไ ำ พ ะ ั ี ร น ย · ฟ ห ก ด เ ้ ่ า ส ว ง · ผ ป แ อ ิ ื ท ม ใ ฝ ข · บ (right B) · ล ช ฃ (M1–M3) |
| Base + Shift | ๐ " ฎ ฑ ธ ํ ๊ ณ ฯ ญ · ฤ ฆ ฏ โ ฌ ็ ๋ ษ ศ ซ . · ( ) ฉ ฮ ฺ ์ ? ฒ ฬ ฦ ๘ · ฐ · , ๙ ฅ |
| Fn1 | _ ๅ / - ภ ถ ุ ึ ค ต จ |
| Fn1 + Shift | % + ๑ ๒ ๓ ๔ ู ฿ ๕ ๖ ๗ |
| Fn2 numpad | 0–9 . / * - + (Arabic digits, in either language) |

Not on Kedmanee at all: ๏ ๚ ๛.

---

## Set up in Keychron Launcher

### Layer 0: Base, shared by both languages

1. **Caps** (the key beside B): a macro named **EN/TH** that sends <kbd>Ctrl + Space</kbd>, the macOS shortcut for switching input sources.
2. **Right-side B** (the extra B to the left of N): change to <kbd>[</kbd> (บ).
3. **Right home row:** after L, set <kbd>;</kbd> (ว), then change the **Enter** key to <kbd>'</kbd> (ง). Set the **right thumb key** beside the trackball to **Enter**.
4. **M1–M4:** <kbd>]</kbd> (ล), <kbd>=</kbd> (ช), <kbd>\</kbd> (ฃ) and **Right Shift**.
5. **Keep as printed:** Esc top-left, Backspace top-right, <kbd>-</kbd> (ข) at the end of the right bottom letter row, Ctrl, Opt, ⌘, Fn2, Fn1, and Space on the left thumb.

### Layer 1: Fn1, hold

1. Top row: <kbd>`</kbd> on Esc, <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd>, and Delete on Backspace. Use plain number-row codes, not numpad codes.
2. Arrows on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, and Home, PgUp, PgDn, End on the left home row.

### Layer 2: Fn2, hold

1. Right hand: a numpad on keypad codes (KP 0–9, <kbd>.</kbd> <kbd>/</kbd> <kbd>*</kbd> <kbd>-</kbd> <kbd>+</kbd> Enter), at the printed red positions.
2. Left hand: F1–F12. On the bottom letter row, <kbd>BT1</kbd> <kbd>BT2</kbd> <kbd>BT3</kbd> <kbd>2.4G</kbd> under Z X C V, Mute on B and Play/Pause on Caps. Volume on M3 and M4.
3. If Launcher can't put the device keys on this layer, keep Keychron's default device-switch combo and only move the other keys.

### Layer 3: Mouse

1. Turn on Auto Mouse Layer with Layer 3 as the target. <kbd>J</kbd> left click, <kbd>K</kbd> right click, <kbd>U</kbd> middle click, <kbd>H</kbd>/<kbd>L</kbd> back and forward.

---

## Two laptops, up to five connections

- **Suggested slots:** the **work laptop on the 2.4 GHz dongle** (no Bluetooth pairing to clear with IT, and a steady link), the **personal laptop on BT1**, and a phone or tablet on BT2 and BT3. USB-C cable as a fallback. Hold Fn2 and tap the key to switch.
- **Keymaps are stored on the keyboard**, so this layout goes with you to every device. If the work laptop blocks browser access to USB devices, do the Launcher setup from your personal laptop.
- **Add Thai Kedmanee on each laptop.** The keyboard sends key codes, and each computer turns them into Thai.

---

## Computer settings

### macOS

- Add the **Thai** input source. Its layout is Kedmanee.
- Keep "Select the previous input source" on <kbd>Ctrl + Space</kbd> (the macOS default). That's what the EN/TH key sends.

### Windows

- Add the Thai language, with **Thai Kedmanee** as the keyboard.
- Windows doesn't switch languages with <kbd>Ctrl + Space</kbd>, so on Windows press <kbd>⌘/Win + Space</kbd>: the ⌘ key and the left thumb key.
- In the input-language hot keys, move "Between input languages" off <kbd>Grave Accent</kbd>, so <kbd>`</kbd> can type _ and % in Thai.
- Leave Num Lock on, or the Fn2 numpad will act as arrow keys.

---

## Good to know

- Kedmanee has no `@ # $ & * = ; : [ ] { } < >`. Switch to English for email addresses, URLs and code. Digits and `. / * - +` still work in Thai through the Fn2 numpad.
- Thai uses Shift a lot. Press Shift with the opposite hand: the right Shift (M4) for left-hand characters such as ฤ ฆ ฏ โ ฌ, and the left Shift for right-hand ones such as ณ ศ ษ ซ.
- If a key on your unit sits differently from the photo, keep the same assignment and put it on the nearest key.
- The printed legends won't match this map. Keep the interactive page open, or label the changed keys.

---

## ZMK keymap reference

[`zmk/orca_echo.keymap`](zmk/orca_echo.keymap) is the same layout written as a ZMK keymap, with bindings in the order of the product photo. I couldn't confirm that Keychron publishes its ZMK board files, so treat it as the exact spec to enter in Launcher. You can also use it as a starting point if Keychron publishes its source.

- If you build it, reorder each line to match Keychron's matrix.
- The 2.4G slot and Auto Mouse Layer are Keychron-specific. Set them in Launcher.
- Mouse clicks (`&mkp`) need `CONFIG_ZMK_POINTING=y`.

---

## Files

| Path | What it is |
|---|---|
| [`docs/orca-echo-en-th-keymap.html`](docs/orca-echo-en-th-keymap.html) | Interactive version of this page |
| [`docs/img/`](docs/img) | Layer drawings used in this README |
| [`zmk/orca_echo.keymap`](zmk/orca_echo.keymap) | Reference ZMK keymap (not built) |
| [`tools/make_layer_images.py`](tools/make_layer_images.py) | Redraws the layer images: `python3 tools/make_layer_images.py` |

The Corne setup is on the [`CORNE-6-en-th-custom-screen`](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) branch.
