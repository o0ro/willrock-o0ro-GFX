# Changelog

v0.33 is the first public release. The versions before it were not published; they are listed here to show how the mod developed. The dates are build dates. Builds that were only made for diagnosis are left out.

## v0.35 – 2026-12-25

- Frame time display (Ctrl+F12): FPS, frame time, average, 1% low, 0.1% low, longest frame and a running graph; four corners, two sizes

## v0.34 – 2026-12-25

- Anisotropic texture filter 2x–16x, on by default (16x)
- Brightness (gamma) of the game picture only; the monitor is left alone
- Own crosshair with five shapes, adjustable size, color and opacity; the game's crosshair can be hidden
- Photo mode (Shift+F12): the game stands still, free camera without weapon and HUD

## v0.33 – 2026-12-25

First public release.

- Screenshots as PNG in full resolution: F9 = as on screen, Shift+F9 = game picture only

## Before the first public release

### v0.32 – 2026-12-25

- Menu and info line in English or German (key L in the open menu, or in the settings)

### v0.31 – 2026-12-25

- New menu: categories on the left, settings with value and key on the right, usable with mouse or keyboard, selectable size
- Monitor, resolution, borderless window and Hor+ can be set in the menu
- The info line switch is saved
- Fixed: FOV steps were wrong in the pause menu and while zooming with a weapon

### v0.30 – 2026-12-25

- Fixed: with an own FOV for the game menus, texts, pictures and the cursor did not match the clickable areas

### v0.29 – 2026-12-25

- Fixed: letters in the menu were cut off at the bottom or had lines above them

### v0.28 – 2026-12-25

- Log and `wrgfx.ini` in English; an existing German `wrgfx.ini` is converted once and kept as `wrgfx_old_de.ini`

### v0.27 – 2026-12-25

- Menu and info line in English

### v0.26 – 2026-11-22

- Own field of view for the main and pause menu

### v0.25 – 2026-11-22

- Bigger subtitles grow upwards and no longer slide down

### v0.24 – 2026-11-22

- Size and position of subtitles and messages, text size of the game menus

### v0.23 – 2026-11-22

- Mirrors and reflections use the correct field of view

### v0.22 – 2026-11-22

- Settings and log are in their own folder `bin\wrgfx\`; an existing `wrgfx.ini` is taken over

### v0.21 – 2026-11-22

- FPS limit up to 240 with presets and the key Num / (taken over from the [trainer](https://github.com/o0ro/willrock-o0ro-Trainer))
- Menu divided into sections

### v0.20a – 2026-11-22

- Fixed: position of the boss health bar in the "Classic" layout
- Fixed: both FOV sliders moved together although they were not linked

### v0.20 – 2026-11-22

- The boss health bar is scaled too and has its own place in every layout

### v0.19a – 2026-11-22

- Fixed: icons, numbers and timers were not scaled in v0.19

### v0.19 – 2026-11-22

- Power-ups with their timers are scaled too
- One size for the whole HUD, single sizes under "Advanced"
- Fixed: the health icon was missing

### v0.18 – 2026-11-22

- Four HUD layouts and adjustable distance to the screen edges
- FOV presets, horizontal and vertical FOV can be linked

### v0.17 – 2026-11-22

- HUD bars move closer together when they are made smaller

### v0.16 – 2026-11-22

- HUD size also applies to the numbers

### v0.15 – 2026-11-21

- HUD size also applies to the icons

### v0.14 – 2026-11-21

- HUD size works, at first only for the background of the bars
- Slider for all HUD elements together

### v0.13 – 2026-11-21

- First try of HUD scaling for health, armor, ammo and gold (without effect yet)

### v0.12 – 2026-11-21

- Menu (F6) with mouse control and sliders for the horizontal and vertical FOV
- Both FOV values can be changed together
- Overlay is drawn with Direct3D and costs less performance

### v0.11 – 2026-11-21

- Fixed: objects disappeared at the edges of the screen and effects were in the wrong place with a wide FOV

### v0.10 – 2026-11-21

- Fixed: widescreen (Hor+) really shows more at the sides; before, the picture was still stretched
- Horizontal and vertical FOV are independent of each other

### v0.9 – 2026-11-21

- Vertical FOV can be set

### v0.8 – 2026-11-21

- FOV can be set with Ins, Home and Del

### v0.7 – 2026-11-21

- Info line also shows FPS and field of view

### v0.6 – 2026-11-21

- Info line with the used video memory (F12)

### v0.5 – 2026-11-21

- Full resolution on large monitors: the 2048 pixel limit of Direct3D 7 is lifted in memory

### v0.4 – 2026-11-21

- Fixed: the picture was not scaled to the size of the window

### v0.3 – 2026-11-21

- The game starts on large monitors: it renders with up to 2048 pixels in width

### v0.2 – 2026-11-21

- The main monitor is used by default, and the game renders on the graphics adapter of the selected monitor

### v0.1 – 2026-11-21

- First version: borderless window, monitor and resolution selectable, widescreen (Hor+), log file; did not start in high resolutions yet
