ZMK Config for KGZ for Experimental.

## English + Thai layout and minimal nice!view screen

- `config/corne.keymap`: 3 layers for English and Thai Kedmanee (Base, Fn1 number row and arrows, Fn2 numpad, F-keys and Bluetooth).
- `boards/shields/nice_view_minimal/`: custom nice!view screen. Left: Bluetooth profiles with names, L/R battery %, layer, modifiers, WPM. Right: battery, link, picture.
- Pinned to ZMK v0.3.0 (`config/west.yml` and `.github/workflows/build.yml`).
- Setup, flashing and the picture tool: see `docs/nice-view-minimal.md`.

### Keymap reference page

`docs/corne-en-th-keymap.html` is an interactive copy of the keymap. You can switch layers, flip between English and Thai output, search for a character, and read the screen layout, setup steps and every config file. Download it and open it in a browser. GitHub shows HTML files as code.

The live version is on Claude: [Corne EN TH keymap](https://claude.ai/artifact/Gk5u4c84dz9M1Bg77Rr5nW). That link opens only for the owner's account.

### Older setups

`CORNE-wireless-5-COLUMN+nice!view` and `CORNE-wireless-6-COLUMN` are the earlier setups. To archive them as tags and remove the branches, run this from a clone:

```bash
git fetch origin
git tag -a 'archive/CORNE-wireless-5-COLUMN+nice!view' 'origin/CORNE-wireless-5-COLUMN+nice!view' -m 'Archived'
git tag -a 'archive/CORNE-wireless-6-COLUMN' 'origin/CORNE-wireless-6-COLUMN' -m 'Archived'
git push origin 'archive/CORNE-wireless-5-COLUMN+nice!view' 'archive/CORNE-wireless-6-COLUMN'
git push origin --delete 'CORNE-wireless-5-COLUMN+nice!view' 'CORNE-wireless-6-COLUMN'
```

To bring one back as a branch: `git push origin 'archive/<name>:refs/heads/<name>'`
