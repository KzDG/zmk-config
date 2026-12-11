# KGZ keyboard configs

English + Thai keymaps for split keyboards. **Each keyboard lives on its own branch.** Pick one below, or use the branch menu at the top-left of the file list on GitHub.

**Go to:** [**Corne**](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) · [**Keychron Orca echo**](https://github.com/KzDG/zmk-config/tree/ORCA-ECHO-en-th-keymap) · [Original stock config](#master-original-stock-config)

---

## Corne: English + Thai, custom nice!view screen

**Branch:** [`CORNE-6-en-th-custom-screen`](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen)

[![Corne base layer](https://github.com/KzDG/zmk-config/raw/CORNE-6-en-th-custom-screen/docs/img/layer-base.svg)](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen)

- 42-key Corne, **nice!nano v2**, **nice!view** on both halves
- 3 layers for English and Thai Kedmanee: Base, Fn1 number row and arrows, Fn2 numpad, F-keys and Bluetooth
- Custom screen: Bluetooth profiles with names, left and right battery %, layer, modifiers, WPM
- ZMK v0.3.0, **firmware built by GitHub Actions**

| | |
|---|---|
| Read the guide | [README](https://github.com/KzDG/zmk-config/blob/CORNE-6-en-th-custom-screen/README.md) |
| Get the firmware | [Actions runs for this branch](https://github.com/KzDG/zmk-config/actions?query=branch%3ACORNE-6-en-th-custom-screen) → latest run → **firmware** |
| Interactive keymap | [`docs/corne-en-th-keymap.html`](https://github.com/KzDG/zmk-config/blob/CORNE-6-en-th-custom-screen/docs/corne-en-th-keymap.html) (download and open in a browser) |
| Download the branch | [ZIP](https://github.com/KzDG/zmk-config/archive/refs/heads/CORNE-6-en-th-custom-screen.zip) |

---

## Keychron Orca echo: English + Thai

**Branch:** [`ORCA-ECHO-en-th-keymap`](https://github.com/KzDG/zmk-config/tree/ORCA-ECHO-en-th-keymap)

[![Orca echo base layer](https://github.com/KzDG/zmk-config/raw/ORCA-ECHO-en-th-keymap/docs/img/orca-layer-base.svg)](https://github.com/KzDG/zmk-config/tree/ORCA-ECHO-en-th-keymap)

- 49-key split with built-in trackball, International Edition
- 4 layers: Base, Fn1 number row and arrows, Fn2 numpad, F-keys and devices, Mouse
- Two-laptop plan: work laptop on the 2.4 GHz dongle, personal laptop on BT1
- Set up in **Keychron Launcher**. No firmware build, and the ZMK keymap is for reference only.

| | |
|---|---|
| Read the guide | [README](https://github.com/KzDG/zmk-config/blob/ORCA-ECHO-en-th-keymap/README.md) |
| Interactive keymap | [`docs/orca-echo-en-th-keymap.html`](https://github.com/KzDG/zmk-config/blob/ORCA-ECHO-en-th-keymap/docs/orca-echo-en-th-keymap.html) (download and open in a browser) |
| Download the branch | [ZIP](https://github.com/KzDG/zmk-config/archive/refs/heads/ORCA-ECHO-en-th-keymap.zip) |

---

## `master`: original stock config

This branch still holds the original Corne config it was forked with: the stock 3-layer keymap (Base, Lower, Raise), the stock nice!view screen, and ZMK `main`. The English + Thai setup is on the Corne branch above.

---

## Switching branches

**On GitHub:** click the branch menu (it shows `master`) above the file list, then pick a branch. Or use the links on this page.

**In Terminal**, from your clone:

```bash
git fetch origin
git switch CORNE-6-en-th-custom-screen   # Corne
git switch ORCA-ECHO-en-th-keymap        # Orca echo
git switch master                        # this overview
```

| Branch | Keyboard | Firmware |
|---|---|---|
| [`CORNE-6-en-th-custom-screen`](https://github.com/KzDG/zmk-config/tree/CORNE-6-en-th-custom-screen) | Corne 42-key, nice!nano v2, nice!view | GitHub Actions, ZMK v0.3.0 |
| [`ORCA-ECHO-en-th-keymap`](https://github.com/KzDG/zmk-config/tree/ORCA-ECHO-en-th-keymap) | Keychron Orca echo 49-key + trackball | Keychron Launcher |
| `master` | This overview, plus the original stock Corne config | GitHub Actions, ZMK `main` |
