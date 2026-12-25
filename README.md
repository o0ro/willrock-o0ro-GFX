![Will Rock Graphics Mod](screenshots/banner.jpg)

# Will Rock Graphics Mod

Graphics mod for **Will Rock** (2003, PC): widescreen without stretching, high resolutions, borderless window, FOV sliders, texture filter, FPS limit with frame time graph, scalable HUD, own crosshair, photo mode and PNG screenshots, all in a menu you open with **F6**. It is a single `dsound.dll` next to the game's EXE; no game files are changed.

## Contents

- [Screenshots](#screenshots) · [Installation](#installation) · [Usage](#usage) · [Functions](#functions) · [Keys](#keys)
- [Settings file](#settings-file) · [Compatibility](#compatibility) · [Build](#build) · [Changelog](#changelog) · [License](#license)

## Screenshots

**Widescreen, horizontal FOV 120, HUD at 60 % in the lower corners**

![Widescreen scene with FOV 120 and a small HUD](screenshots/willrock_gfx_widescreen.jpg)

**Photo mode (Shift+F12): free camera, without weapon and HUD**

![Photo mode: view over a canyon](screenshots/willrock_gfx_photomode.jpg)

**Frame time display (Ctrl+F12)**

![FPS, average, 1% low, 0.1% low, longest frame and graph](screenshots/willrock_gfx_framegraph.png)

**Menu (F6)**

<p>
<img src="screenshots/willrock_gfx_menu_fov.png" width="49%" alt="Menu: Field of view">
<img src="screenshots/willrock_gfx_menu_display.png" width="49%" alt="Menu: Display">
<img src="screenshots/willrock_gfx_menu_hud.png" width="49%" alt="Menu: HUD">
<img src="screenshots/willrock_gfx_menu_subtitles.png" width="49%" alt="Menu: Subtitles">
<img src="screenshots/willrock_gfx_menu_gamemenus.png" width="49%" alt="Menu: Game menus">
<img src="screenshots/willrock_gfx_menu_settings.png" width="49%" alt="Menu: Settings">
</p>

Except for Display, these pictures show v0.33, before the categories Crosshair and Photo mode were added.

**Pause menu with its own FOV (120)**

<img src="screenshots/willrock_gfx_pausemenu.jpg" width="500" alt="Pause menu of the game with FOV 120">

## Installation

1. Download the ZIP from the [latest release](../../releases/latest).
2. Extract `dsound.dll` into the game's `bin` folder, next to `WillRock.exe`. If there already is a `dsound.dll`, make a backup of it first.
3. Start the game and press **F6**.

The game starts in the resolution of your main monitor, as a borderless window. The menu is in English or German: press **L** in the open menu, or use **Settings** > **Sprache / Language**.

**Uninstall:** delete `bin\dsound.dll` and the folder `bin\wrgfx\`.

## Usage

- **F6** opens and closes the menu. The categories are on the left, their settings on the right with value and key.
- **Mouse:** click a name = one step up or switch, right click = one step down; click or drag a slider, right click on the slider = default.
- **Keyboard:** arrows = row and value, Enter = run, Page Up / Page Down = category, Del = default, Esc = close.
- Changes are saved at once. The window settings (monitor, resolution, borderless, Hor+) are used from the next start of the game.

## Functions

| Category | Functions |
| --- | --- |
| Field of view | Separate sliders for horizontal and vertical, presets (90, 100, 110, 120), link both, zoom in steps |
| Display | FPS limit up to 240, frame time display, anisotropic filter 2x–16x, brightness (gamma) of the game picture; monitor, resolution, borderless window, widescreen (Hor+: you see more at the sides instead of a stretched image) |
| HUD | Size of all elements or of each one, four layouts, distance to the screen edges |
| Crosshair | Own crosshair instead of the game's: dot, cross, cross with gap, circle, circle + dot; size, thickness, gap, color, opacity, outline |
| Subtitles | Size and position of subtitles and messages |
| Game menus | Own field of view for the main and pause menu, text size |
| Photo mode | Hide weapon and HUD, speed of camera and mouse, key help |
| Settings | Language, menu size (automatic or 80–200 %), info line, screenshots |

- **Above 2048 pixels:** the mod lifts the 2048 pixel limit of Direct3D 7 (in memory only), so the game renders in the full resolution of large monitors.
- **Anisotropic filter:** floors and walls stay sharp at a flat angle. It is on by default (16x, or what the graphics card can do); the game itself never uses it.
- **Frame time display:** FPS, frame time, average, 1% low, 0.1% low, longest frame and a running graph. The lows are the average of the slowest 1 % and 0.1 % of all frames. The numbers cover the last 60 seconds of play; menus, loading screens and photo mode do not count. Four corners, two sizes; off by default.
- **Photo mode:** the game stands still and you fly the camera freely. Single player only, in a running level.
- **Info line:** FPS, video memory and current field of view at the top left.<br>![Info line](screenshots/willrock_gfx_infoline.png)
- **Screenshots:** PNG in full resolution, saved in the folder `screenshots` of the game.

## Keys

| Key | Function |
| --- | --- |
| F6 | Menu |
| F9 | Screenshot as on screen, with menus and overlays |
| Shift + F9 | Screenshot of the game picture only |
| F12 | Info line on/off |
| Ctrl + F12 | Frame time display: off, graph and numbers, numbers only |
| Shift + F12 | Photo mode on/off |
| Ins / Home / Del | Horizontal FOV − / + / default |
| Shift + Ins / Home / Del | Vertical FOV − / + / auto |
| Ctrl + Ins / Home / Del | Both together − / + / default |
| Num / | Next FPS limit (off, 30, 60, 120, 144, 165, 240) |

**In photo mode:** WASD = move, Space / C = up / down, Shift / Ctrl = fast / slow, mouse = look, Q / E = tilt, mouse wheel = zoom, R = back to the start view, H = key help, F9 = picture, Esc = end.

## Settings file

The mod creates `bin\wrgfx\wrgfx.ini` at the first start. Everything in the F6 menu is easier to set there. These entries are only in the file and take effect at the next start:

| Entry | Default | Meaning |
| --- | --- | --- |
| `RenderResolution` | `auto` | Size the game renders in; the image is scaled to the window. `auto` = same as `Resolution`, or e.g. `2560x1072` |
| `LargeRenderTargets` | `1` | `1` = more than 2048 pixels possible, `0` = off |

`Resolution` also takes sizes that are not in the menu, e.g. `Resolution=2560x1440`.

The log is `bin\wrgfx\wrgfx_log.txt`. Please attach it to bug reports.

## Compatibility

The mod uses fixed memory addresses, so it only works with the EXE it was made for:

- `WillRock.exe`, 2,584,576 bytes
- SHA-256 `7ef350b294ec0ac87cbcf04b193f1a96e6c598baeff62ec572cb1b5b13cd31b7`

It works together with the [Will Rock trainer](https://github.com/o0ro/willrock-o0ro-Trainer) (`ddraw.dll`).

## Build

Needs [LLVM for Windows](https://github.com/llvm/llvm-project/releases) and Git Bash. No Windows SDK, no C runtime.

```sh
sh build.sh
```

Output: `build/dsound.dll`.

## Changelog

See [CHANGELOG.md](CHANGELOG.md).

## License

© 2026 [**o0ro**](https://github.com/o0ro) – [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/)

- You may share and modify this work **with credit to [o0ro](https://github.com/o0ro)** and a link to this repository.
- **No commercial use.**
- Modified versions must use the same license.

"Will Rock" and all game files belong to their respective owners. This repository contains no original game files.
