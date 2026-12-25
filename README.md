# Will Rock Graphics Mod

Graphics mod for **Will Rock** (2003, PC): widescreen without stretching, high resolutions, borderless window, FOV sliders, FPS limit and a scalable HUD. It is a single `dsound.dll` that sits next to the game's EXE; no game files are changed.

## Features

- **Resolution:** uses the resolution of your monitor automatically, or any resolution you set
- **Above 2048 pixels:** lifts the 2048 pixel limit of Direct3D 7 (in memory only)
- **Borderless window** on the monitor of your choice
- **Widescreen (Hor+):** you see more at the sides instead of a stretched image
- **FOV:** separate sliders for horizontal and vertical, with their own values for the main/pause menu
- **FPS limit** up to 240
- **HUD:** size (all at once or each element), four layouts, distance to the screen edges
- **Text:** size of the menu text, size and position of the subtitles
- **Info line:** FPS, video memory and current FOV

## Installation

1. Download `dsound.dll` from the [latest release](../../releases/latest).
2. Copy it into the game's `bin` folder, next to `WillRock.exe`. If there already is a `dsound.dll`, make a backup of it first.
3. Start the game and press **F6**.

**Uninstall:** delete `bin\dsound.dll` and the folder `bin\wrgfx\`.

## Keys

| Key | Function |
| --- | --- |
| F6 | Menu (mouse; right click on a slider = default) |
| F12 | Info line on/off |
| Ins / Home / Del | Horizontal FOV − / + / default |
| Shift + Ins / Home / Del | Vertical FOV − / + / auto |
| Ctrl + Ins / Home / Del | Both together − / + / default |
| Num / | Next FPS limit (off, 30, 60, 120, 144, 165, 240) |

## Settings

The mod creates `bin\wrgfx\wrgfx.ini` at the first start. FOV, FPS limit, HUD and text are easier to set in the F6 menu; the entries below are only in the file and take effect at the next start.

| Entry | Default | Meaning |
| --- | --- | --- |
| `Resolution` | `auto` | `auto` = monitor resolution, `off` = value from `willrock.ini`, or e.g. `2560x1440` |
| `RenderResolution` | `auto` | Size the game renders in; the image is scaled to the window. `auto` = same as `Resolution` |
| `LargeRenderTargets` | `1` | `1` = more than 2048 pixels possible, `0` = off |
| `Borderless` | `1` | `1` = borderless window, `0` = normal window |
| `Monitor` | `auto` | `auto` = main monitor, `game` = adapter from `willrock.ini`, or `1`, `2`, … (the list is in the log) |
| `HorPlus` | `1` | `1` = widescreen without stretching, `0` = original behaviour |

The log is `bin\wrgfx\wrgfx_log.txt`. Please attach it to bug reports.

## Compatibility

The mod uses fixed memory addresses, so it only works with the EXE it was made for:

- `WillRock.exe`, 2,584,576 bytes
- SHA-256 `7ef350b294ec0ac87cbcf04b193f1a96e6c598baeff62ec572cb1b5b13cd31b7`

It works together with the Will Rock trainer (`ddraw.dll`).

## Known issues

- The adjustment of the game menus to an own menu FOV is new in v0.30 and has not been tested much yet. If buttons are hard to hit, leave the menu FOV on "same as game".

## Building

Needs [LLVM for Windows](https://github.com/llvm/llvm-project/releases) and Git Bash. No Windows SDK, no C runtime.

```sh
sh build.sh
```

The result is `build/dsound.dll`.

## License

© 2026 [**o0ro**](https://github.com/o0ro) – [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)

- You may share and modify this work **with credit to [o0ro](https://github.com/o0ro)** and a link to this repository.
- **No commercial use.**
- Modified versions must use the same license.

"Will Rock" and all game files belong to their respective owners. This repository contains no original game files.
