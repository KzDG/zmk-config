# Keychron Orca echo keymap for English and Thai

> **Branches:** [Overview (`master`)](https://github.com/KzDG/zmk-config/tree/master) · [Corne](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) · **Keychron Orca echo** (you are here)

Four layers for the 49-key **Keychron Orca echo** split keyboard with a built-in trackball (International Edition), with **Thai Kedmanee** set in your OS. Every Kedmanee key is reachable, and the most common Thai letters stay on the base layer.

> **Interactive version:** [`docs/orca-echo-en-th-keymap.html`](docs/orca-echo-en-th-keymap.html) lets you switch layers, flip between English and Thai output, toggle Shift, and search for any character. GitHub shows HTML as code, so **download the file and open it in a browser**. The live page is also on Claude: [Orca echo EN TH keymap](https://claude.ai/artifact/4Y6FJ2d1sQMuu5a2sf41ds) (opens only for the owner's account).

> **Status:** the Orca echo is a Kickstarter product, and Keychron's supported way to remap it is **Keychron Launcher** (web app). The physical grid here is pieced together from reviews and Keychron's description, so the bottom row and thumb keys may sit a little differently on your unit. If so, keep the same assignments and put each one on the nearest key. This branch has no firmware build: [`zmk/orca_echo.keymap`](zmk/orca_echo.keymap) is a reference copy of the layout.

**Contents:** [Why remap](#why-remap-for-thai) · [Layers](#layers) · [Finding Thai characters](#finding-thai-characters) · [Set up in Keychron Launcher](#set-up-in-keychron-launcher) · [Two laptops](#two-laptops-up-to-five-connections) · [Computer settings](#computer-settings) · [Good to know](#good-to-know) · [ZMK keymap reference](#zmk-keymap-reference) · [Files](#files)

---

## Why remap for Thai

The Orca echo has **49 keys and no number row on the base layer**. It comes in a Japan Edition and an International Edition, with English legends and no Thai version. Kedmanee uses all 47 character keys of a full keyboard, and many common Thai letters sit on keys the stock layout moves to a layer:

- **Number row:** ภ ถ ุ ึ ค ต จ ข ช (plus ๅ / -). Shifted, the Thai digits ๑–๙, ู and ฿.
- **`[` `]` `\`:** บ, ล, ฃ / ฐ, ฅ
- **`` ` ``:** the Windows Thai/English toggle, and _ / %

This layout puts บ ข ล ช ฃ _ back on the base layer, and makes Fn1 a real number row in Kedmanee order.

---

## Layers

The keyboard only sends key codes, and your computer turns them into Thai with its **Kedmanee** layout. So each key types the English character in English mode and the Thai character in Thai mode.

### Base: both languages

![Base layer](docs/img/orca-layer-base.svg)

- **Left home-row outer key:** **EN/TH**, a macro that sends <kbd>Win/⌘ + Space</kbd>. It's the same key code on Windows and Mac, so one key works on both laptops.
- **Top-right key** (printed Delete): <kbd>[</kbd>, which is **บ**. Delete moves to Fn1.
- **Right bottom row** (the <kbd>-</kbd> key and M1–M4): <kbd>-</kbd> <kbd>]</kbd> <kbd>=</kbd> <kbd>\</kbd> <kbd>`</kbd>, which are **ข ล ช ฃ _** in Thai
- **Thumbs:** Fn1 and Space on the left, Backspace and Enter on the right

### Fn1: number row and arrows (hold left thumb)

![Fn1 layer](docs/img/orca-layer-fn1.svg)

- **Top row:** <kbd>Esc</kbd> <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd> <kbd>Del</kbd>, using plain number-row codes, not numpad codes. In Thai: **ๅ / - ภ ถ ุ ึ ค ต จ**
- **Arrows** on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, and Home, PgUp, PgDn, End on the left home row

### Fn2: numpad, F-keys and devices

![Fn2 layer](docs/img/orca-layer-fn2.svg)

- **Right hand:** a numpad on **keypad codes**, so it types real digits even in Thai mode
- **Left hand:** F1–F12, then the device keys <kbd>BT1</kbd> <kbd>BT2</kbd> <kbd>BT3</kbd> <kbd>2.4G</kbd> under Z X C V, then Mute and Play/Pause. Volume is on the right bottom row.

### Mouse: automatic when the trackball moves

![Mouse layer](docs/img/orca-layer-mouse.svg)

- Turn on **Auto Mouse Layer** in Launcher with Layer 3 as the target
- <kbd>J</kbd> is left click, <kbd>K</kbd> right click, <kbd>U</kbd> middle click, and <kbd>H</kbd>/<kbd>L</kbd> are back and forward

---

## Finding Thai characters

| Where | Thai characters |
|---|---|
| Base, no Shift | ๆ ไ ำ พ ะ ั ี ร น ย บ · ฟ ห ก ด เ ้ ่ า ส ว ง · ผ ป แ อ ิ ื ท ม ใ ฝ · ข ล ช ฃ _ |
| Base + Shift | ๐ " ฎ ฑ ธ ํ ๊ ณ ฯ ญ ฐ · ฤ ฆ ฏ โ ฌ ็ ๋ ษ ศ ซ . · ( ) ฉ ฮ ฺ ์ ? ฒ ฬ ฦ · ๘ , ๙ ฅ % |
| Fn1 | ๅ / - ภ ถ ุ ึ ค ต จ |
| Fn1 + Shift | + ๑ ๒ ๓ ๔ ู ฿ ๕ ๖ ๗ |
| Fn2 numpad | 0–9 . / * - + (Arabic digits, in either language) |

Not on Kedmanee at all: ๏ ๚ ๛.

---

## Set up in Keychron Launcher

### Layer 0: Base, shared by both languages

1. Left home-row outer key: a macro named **EN/TH** that sends <kbd>Win/⌘ + Space</kbd>.
2. Top-right key (printed Delete): change to <kbd>[</kbd> (บ). Delete moves to Fn1.
3. Right bottom row (the <kbd>-</kbd> key and M1–M4): <kbd>-</kbd> <kbd>]</kbd> <kbd>=</kbd> <kbd>\</kbd> <kbd>`</kbd>. If <kbd>-</kbd> has hold-for-Ctrl, remove it, so a quick ข never fires Ctrl.
4. Keep the thumbs: Fn1 and Space on the left, Backspace and Enter on the right.

### Layer 1: Fn1, hold

1. Top row: <kbd>Esc</kbd> <kbd>1</kbd>–<kbd>5</kbd> | <kbd>6</kbd>–<kbd>0</kbd> <kbd>Del</kbd>, plain number-row codes.
2. Arrows on <kbd>H</kbd> <kbd>J</kbd> <kbd>K</kbd> <kbd>L</kbd>, and Home, PgUp, PgDn, End on the left home row.

### Layer 2: Fn2, hold

1. Right hand: a numpad that sends keypad codes (KP 0–9, <kbd>.</kbd> <kbd>/</kbd> <kbd>*</kbd> <kbd>-</kbd> <kbd>+</kbd> Enter).
2. Left hand: F1–F12. On the bottom row, the device keys <kbd>BT1</kbd> <kbd>BT2</kbd> <kbd>BT3</kbd> <kbd>2.4G</kbd> go under Z X C V, then Mute and Play/Pause. Volume goes on the right bottom row.
3. If Launcher can't put the device keys on this layer, keep Keychron's default device-switch combo and only move the other keys.

### Layer 3: Mouse

1. Turn on Auto Mouse Layer with Layer 3 as the target. <kbd>J</kbd> is left click, <kbd>K</kbd> right click, <kbd>U</kbd> middle click, and <kbd>H</kbd>/<kbd>L</kbd> are back and forward.

---

## Two laptops, up to five connections

- **Suggested slots:** the **work laptop on the 2.4 GHz dongle** (no Bluetooth pairing to clear with IT, and a steady link), the **personal laptop on BT1**, and a phone or tablet on BT2 and BT3. USB-C cable as a fallback. Hold Fn2 and tap the key to switch.
- **Keymaps are stored on the keyboard**, so this layout goes with you to every device. If the work laptop blocks browser access to USB devices, do the Launcher setup from your personal laptop.
- **Add Thai Kedmanee on each laptop.** The keyboard sends key codes, and each computer turns them into Thai.

---

## Computer settings

### Windows

- Add the Thai language, with **Thai Kedmanee** as the keyboard.
- In the input-language hot keys, move "Between input languages" off <kbd>Grave Accent</kbd> (choose <kbd>Left Alt + Shift</kbd>, or leave it unassigned). That way <kbd>`</kbd> can type _ and % in Thai. <kbd>Win + Space</kbd> already switches languages, and that's what the EN/TH key sends.
- Leave Num Lock on, or the Fn2 numpad will act as arrow keys.

### macOS

- Add the **Thai** input source. Its layout is Kedmanee.
- To use the same EN/TH key as on Windows, move Spotlight to <kbd>⌥ + Space</kbd>, then set "Select the previous input source" to <kbd>⌘ + Space</kbd>. If you'd rather keep Spotlight where it is, add a second macro sending <kbd>Ctrl + Space</kbd> on a free Fn2 key, and use that one on the Mac.

---

## Good to know

- Kedmanee has no `@ # $ & * = ; : [ ] { } < >`. Switch to English for email addresses, URLs and code. Digits and `. / * - +` still work in Thai through the Fn2 numpad.
- Thai uses Shift a lot. Press Shift with the opposite hand: the right Shift for left-hand characters such as ฤ ฆ ฏ โ ฌ, and the left Shift for right-hand ones such as ณ ศ ษ ซ.
- The printed legends won't match this map. Keep the interactive page open, or label the changed keys.

---

## ZMK keymap reference

[`zmk/orca_echo.keymap`](zmk/orca_echo.keymap) is the same layout written as a ZMK keymap. The Orca echo runs ZMK, but I couldn't confirm that Keychron publishes its ZMK board files, so treat it as the exact spec to enter in Launcher. You can also use it as a starting point if Keychron publishes its source.

- Bindings follow the drawings above, not the board's matrix. If you build it, reorder each line to match Keychron's default keymap.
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
