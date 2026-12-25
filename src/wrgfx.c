/*
 * Will Rock Graphics Mod (wrgfx) - dsound.dll proxy
 * v0.35: frame time display (Ctrl+F12, page "Display", FrameGraph*): FPS, average, 1% and 0.1% low, longest frame and a running
 *        graph of the frame times; four corners, two sizes
 * v0.34: anisotropic texture filter 2x-16x (Anisotropy; the game never sets the level, so its own filter stays at 1x),
 *        brightness of the game picture only (Gamma, the monitor is left alone), own crosshair (Crosshair*, new menu page).
 *        Brightness and own crosshair are part of the game picture, so Shift+F9 has them too. The game's own crosshair is
 *        hidden while another one (or none) is chosen: own bit in its lock mask 0x98EAB0.
 *        Photo mode (Shift+F12, new menu page, Photo*): the game stands still, free camera with WASD and mouse, without
 *        weapon, HUD and crosshair, F9 = picture, Esc = end. World render 0x51BA50 and UI draw 0x51A620 are wrapped, the
 *        game gets no input meanwhile. Export wrgfx_photo: 1 while it runs (asked by the trainer)
 * v0.33: screenshots as PNG in <game>\screenshots: F9 = as on screen (menu, info line and trainer display included),
 *        Shift+F9 = game picture only; also on the settings page. Saved in an own thread with Windows GDI+
 * v0.32: F6 menu and info line in English or German: line "Language" on the settings page or key L in the open menu,
 *        saved as Language=en|de (default en). German texts without umlauts (the overlay font is ASCII), like the trainer
 * v0.31: F6 menu rebuilt like the trainer's F5 menu: fixed-size panel in the middle, categories on the left (field of
 *        view, display, HUD, subtitles, game menus, settings), columns name / value / key, help line for every entry.
 *        Keyboard: arrows, Enter, Page Up/Down = category, Del = default, Esc = close (hidden from the game while the
 *        menu is open). Menu size selectable (MenuSize), menu font smoothed. New in the menu: monitor, resolution,
 *        borderless window, Hor+ (used from the next start). The info line switch is saved now. FOV steps and shown
 *        "auto" values no longer depend on the current camera (pause menu, weapon zoom)
 * v0.30: game menus: texts, 2D images and cursor are scaled with the menu FOV like the 3D panels, so buttons and
 *        click areas sit on their panels again (loading/splash/comics screens unchanged)
 * v0.29: overlay font: atlas cells 20 px high instead of 16 (dashes above letters, g/p/y cut off at the bottom)
 * v0.28: log, wrgfx.ini (section, keys, values, comments) and source comments in English; a German wrgfx.ini
 *        is converted once at start (iniMigrate), the old file is kept as wrgfx_old_de.ini
 * v0.27: F6 menu and info line in English (INI keys and log stay German, settings unchanged)
 * v0.26: own FOV for the main/pause menu (3D menu scene): game state InMenu = [0x98E824] & 0x1000 (status text
 *        0x4ABF67); while it is set, menu H/V-FOV replace the game's sliders; SetFov is re-run on every switch
 * v0.25: subtitles grow upwards from the bottom edge of the subtitle block (was: from the top of hud_messages,
 *        so bigger text slid down); diagnostics of v0.24a removed
 * v0.24: texts: subtitles/messages (hud_messages, con_msgNN) size + position, menu font size. The item draw
 *        hook classifies text items by the owning UI node (return address -> node, name +0x18, parent +0x8)
 *        and changes scaleText/quad only for that draw call (original values restored afterwards).
 * v0.23: mirrors/reflections: cameras copied from the main camera (mirror subsystem) also get the real
 *        horizontal FOV in projection and frustum (projStub falls back to a match by the 4:3 value)
 * v0.22: own folder bin\\wrgfx\\ for wrgfx.ini and wrgfx_log.txt (created at start; an old bin\\wrgfx.ini
 *        is copied there once)
 * v0.21: FPS limit taken over from the trainer (slider 0-240, presets, Num/), menu tidied into sections
 *        (field of view / frame rate / HUD / misc), duplicate "Reset all" row removed
 * v0.20a: classic: boss bar chained left of money (top row); FOV sliders independent when "Link" is off
 * v0.20: boss health bar (boss_bar): scaled, own place per layout (classic: original, others: top centre)
 * v0.19a: item count is at +0x11C (not +0x148) - icons/text/timers were not found in v0.19
 * v0.19: HUD parts taken only from the bar itself (+0x58 rect, +0xB8 quad) and its item array (+0x118, count
 *        +0x11C, 0xAC each) -> no part shared by two bars (health icon); power-up slots 1-3 (icon + timer);
 *        one size for all by default, single sizes in "Advanced"
 * v0.18: HUD layouts (classic/bottom left/bottom center/bottom left+right) + edge distance X/Y, own value for
 *        "HUD all", FOV presets, "Link" (H and V sliders move together, both limits respected)
 * v0.17: HUD bars of one row stay together: smaller/bigger bars move towards each other (gap scales too)
 * v0.16: HUD text scales too: text items (+0x9C/+0xA0 = scaleText) scaled; item draw 0x5295C0 hooked so
 *        icon/text geometry is applied right before drawing; other UI nodes no longer scanned; no dumps
 * v0.15: HUD scaling finds icon/text quads by scanning the bar object and the objects it points to; dumps
 * v0.14: HUD scaling via node geometry (+0x58 rect, +0xB8 quad) of bar + children; 'HUD all' slider
 * v0.13: HUD scaling (experimental): health/armor/ammo/money bars via FindChild hook + node matrix
 * v0.12: overlay drawn with Direct3D (font atlas, like the trainer); F6 menu with mouse, H-FOV/V-FOV sliders,
 *        'both' buttons (stepwise, ratio kept), Ctrl+Ins/Home = both
 * v0.11: culling frustum / screen scale (0x56A250, 0x569EF0) also use the real horizontal FOV
 * v0.10: projection (0x4BFA27) uses the real horizontal FOV -> Hor+ really widens, H and V sliders independent
 * v0.9: second slider for the vertical FOV (Shift+Ins/Home/Del), FOVV= in wrgfx.ini
 * v0.8: FOV slider (Ins/Home/Del) in the overlay, saved as FOV= in wrgfx.ini
 * v0.7: overlay shows FPS, VRAM (usage + budget) and current FOV (horizontal / vertical)
 * v0.6: VRAM display (DXGI QueryVideoMemoryInfo, top left, F12)
 * v0.5: d3dim700.dll 2048x2048 render-target limit raised to 16384 in memory -> native resolution
 * v0.4: the game presents with BltFast (0x4BBC55): turned into a stretching Blt over the window
 * v0.3: render resolution (default: max 2048 wide, same aspect) stretched over the borderless window;
 *       diagnostics only with Diagnostics=1
 * v0.2: monitor auto = main monitor, game renders on that monitor's adapter (VIDEO_Drv override);
 *       D3D execute buffers that do not fit into video memory are created in system memory;
 *       video memory logged
 * v0.1: borderless window on the chosen monitor, resolution override (auto = monitor size),
 *       missing display modes injected into the game's mode list, Hor+ widescreen FOV,
 *       event + exception log (wrgfx_log.txt)
 *
 * Separate from the trainer (ddraw.dll): this file hooks the game's import table, so it chains
 * with whatever ddraw.dll the game loads (trainer or system).
 * Built freestanding (no CRT, no Windows SDK) with clang + lld-link.
 * Place as InstallDir\bin\dsound.dll, settings in bin\wrgfx.ini. Delete dsound.dll to uninstall.
 */
typedef unsigned int   u32;
typedef unsigned char  u8;
typedef unsigned short u16;
typedef int            BOOL;
typedef long           HRESULT;
typedef void*          HANDLE;
#define WINAPI __stdcall
#define IMP __declspec(dllimport)
#define NULL ((void*)0)

/* ---- kernel32 ---- */
IMP void*  WINAPI LoadLibraryA(const char*);
IMP void*  WINAPI GetProcAddress(void*, const char*);
IMP u32    WINAPI GetSystemDirectoryA(char*, u32);
IMP BOOL   WINAPI VirtualProtect(void*, u32, u32, u32*);
IMP BOOL   WINAPI IsBadReadPtr(const void*, u32);
IMP HANDLE WINAPI CreateFileA(const char*, u32, u32, void*, u32, u32, HANDLE);
IMP BOOL   WINAPI WriteFile(HANDLE, const void*, u32, u32*, void*);
IMP BOOL   WINAPI CloseHandle(HANDLE);
IMP BOOL   WINAPI DisableThreadLibraryCalls(void*);
IMP u32    WINAPI GetTickCount(void);
IMP u32    WINAPI GetPrivateProfileStringA(const char*, const char*, const char*, char*, u32, const char*);
IMP BOOL   WINAPI WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
IMP u32    WINAPI GetFileAttributesA(const char*);
IMP BOOL   WINAPI CreateDirectoryA(const char*, void*);
IMP BOOL   WINAPI CopyFileA(const char*, const char*, BOOL);
IMP void*  WINAPI AddVectoredExceptionHandler(u32, void*);
IMP BOOL   WINAPI GetModuleHandleExA(u32, const void*, void**);
IMP u32    WINAPI GetModuleFileNameA(void*, char*, u32);
IMP u32    WINAPI GetCurrentDirectoryA(u32, char*);
IMP void*  WINAPI GetModuleHandleA(const char*);
IMP BOOL   WINAPI QueryPerformanceCounter(void*);
IMP BOOL   WINAPI QueryPerformanceFrequency(void*);
IMP void   WINAPI Sleep(u32);
IMP void*  WINAPI VirtualAlloc(void*, u32, u32, u32);
IMP BOOL   WINAPI VirtualFree(void*, u32, u32);
IMP HANDLE WINAPI CreateThread(void*, u32, void*, void*, u32, u32*);
IMP void   WINAPI GetLocalTime(void*);
IMP int    WINAPI MultiByteToWideChar(u32, u32, const char*, int, u16*, int);
/* ---- user32 ---- */
IMP BOOL   WINAPI EnumDisplayMonitors(void*, void*, void*, u32);
IMP BOOL   WINAPI GetMonitorInfoA(void*, void*);
IMP BOOL   WINAPI GetClientRect(void*, int*);
IMP BOOL   WINAPI ClientToScreen(void*, int*);
IMP short  WINAPI GetAsyncKeyState(int);
IMP void*  WINAPI GetForegroundWindow(void);
/* ---- gdi32 ---- */
IMP int    WINAPI SetBkMode(void*, int);
IMP u32    WINAPI SetTextColor(void*, u32);
IMP BOOL   WINAPI TextOutA(void*, int, int, const char*, int);
IMP void*  WINAPI CreateFontA(int,int,int,int,int,u32,u32,u32,u32,u32,u32,u32,u32,const char*);
IMP void*  WINAPI SelectObject(void*, void*);
IMP BOOL   WINAPI GetTextExtentPoint32A(void*, const char*, int, int*);
IMP BOOL   WINAPI DeleteObject(void*);

void* memset(void* d, int c, u32 n) { u8* p = d; while (n--) *p++ = (u8)c; return d; }
void* memcpy(void* d, const void* s, u32 n) { u8* p = d; const u8* q = s; while (n--) *p++ = *q++; return d; }
int _fltused = 0;

#define VERSION "0.35"

/* ================================================================ */
/* Game addresses (WillRock.exe, build 2003-07-30, ImageBase 0x400000) */
#define IAT_GETPROFSTR    0x009B153Cu   /* KERNEL32!GetPrivateProfileStringA (ini reader 0x4AF7E0/0x4AF940) */
#define IAT_DDCREATEEX    0x009B14A8u   /* DDRAW!DirectDrawCreateEx */
#define IAT_CREATEWINDOW  0x009B1718u   /* USER32!CreateWindowExA (0x4A48E2) */
#define IAT_SETWINDOWLONG 0x009B1724u   /* USER32!SetWindowLongA (0x4A4A52 / 0x4A4AD9) */
#define IAT_MOVEWINDOW    0x009B16ECu   /* USER32!MoveWindow (0x4A4ABF windowed sizing) */
#define IAT_SETWINDOWPOS  0x009B16F4u   /* USER32!SetWindowPos (0x4A4AFD fullscreen sizing) */
#define IAT_PEEKMESSAGE   0x009B1734u   /* USER32!PeekMessageA (main loop 0x4A4C7C) */
#define ADDR_HWND         0x00652018u   /* game window */
#define ADDR_CAM_ASPECT   0x00636BDCu   /* float 0.75: camera aspect (height/width) applied on level init */
#define ADDR_CAM_FOV      0x00636BD8u   /* float 75.0: horizontal FOV applied on level init */
#define CODE_FOV75_A      0x00544856u   /* push 0x42960000 (75.0) before SetFov */
#define CODE_FOV75_B      0x00544D28u
#define ADDR_CAMERA_P     0x0098E828u   /* -> main camera, +0x14C hfov, +0x154 aspect */
#define FN_CAM_SETASPECT  0x00569EF0u   /* thiscall(cam, float aspect), ret 4 */
#define FN_CAM_SETFOV     0x00569FF0u   /* thiscall(cam, float hfov), ret 4 */
#define ADDR_PLAYER_P     0x00641BF8u   /* -> player, 0 = none */
#define ADDR_CROSS        0x0098EA94u   /* crosshair object: +0x08/+0x0C middle in pixels (float), +0x1C lock mask (drawn only at 0) */
#define ADDR_SCREEN       0x009A57D0u   /* int width, height of the picture that middle belongs to (0x535580) */

/* ---------------- tiny string helpers ---------------- */
static int s_len(const char* s) { int n = 0; while (s[n]) n++; return n; }
static char* s_cat(char* d, const char* s) { while (*d) d++; while ((*d++ = *s++)) {} return d - 1; }
static void s_cpy(char* d, const char* s) { while ((*d++ = *s++)) {} }
static int lc(int c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }
static int s_ieq(const char* a, const char* b) { while (*a && lc(*a) == lc(*b)) { a++; b++; } return lc(*a) == lc(*b); }
static const char* s_ifind(const char* s, const char* sub) {
    int i, j;
    for (i = 0; s[i]; i++) { for (j = 0; sub[j] && lc(s[i + j]) == lc(sub[j]); j++) {} if (!sub[j]) return s + i; }
    return NULL;
}
static void s_dec(char* d, int v) {
    char t[12]; int n = 0; u32 u = v < 0 ? (u32)-v : (u32)v;
    if (v < 0) *d++ = '-';
    do { t[n++] = (char)('0' + u % 10); u /= 10; } while (u);
    while (n) *d++ = t[--n];
    *d = 0;
}
static void s_hex(char* d, u32 v) {
    int i;
    d[0] = '0'; d[1] = 'x';
    for (i = 0; i < 8; i++) { u32 x = (v >> (28 - 4 * i)) & 0xF; d[2 + i] = (char)(x < 10 ? '0' + x : 'A' + x - 10); }
    d[10] = 0;
}
static void s_flt(char* d, float f) {      /* three decimals */
    int neg = f < 0; u32 i, fr;
    if (neg) { f = -f; *d++ = '-'; }
    i = (u32)f; fr = (u32)((f - (float)i) * 1000.0f + 0.5f);
    if (fr >= 1000) { i++; fr = 0; }
    s_dec(d, (int)i); while (*d) d++;
    *d++ = '.'; *d++ = (char)('0' + fr / 100); *d++ = (char)('0' + fr / 10 % 10); *d++ = (char)('0' + fr % 10); *d = 0;
}
static void s_flt1(char* d, float f) {     /* one decimal */
    u32 i, fr;
    if (f < 0) f = 0;
    i = (u32)f; fr = (u32)((f - (float)i) * 10.0f + 0.5f);
    if (fr >= 10) { i++; fr = 0; }
    s_dec(d, (int)i); while (*d) d++;
    *d++ = '.'; *d++ = (char)('0' + fr); *d = 0;
}
static void s_flt2(char* d, float f) {     /* two decimals, not negative */
    int v = (int)(f * 100.0f + 0.5f);
    s_dec(d, v / 100); while (*d) d++;
    *d++ = '.'; *d++ = (char)('0' + v / 10 % 10); *d++ = (char)('0' + v % 10); *d = 0;
}
static int parseInt(const char* s, const char** end) {
    int v = 0;
    while (*s == ' ') s++;
    while (*s >= '0' && *s <= '9') v = v * 10 + (*s++ - '0');
    if (end) *end = s;
    return v;
}

/* ---------------- log (bin\\wrgfx\\wrgfx_log.txt; folder created in DllMain) ---------------- */
#define GFX_DIR "wrgfx"
static char g_log[8192];
static void logWrite(void) {
    u32 w;
    HANDLE f = CreateFileA(GFX_DIR "\\wrgfx_log.txt", 0x40000000, 1, NULL, 2, 0x80, NULL);
    if (f != (HANDLE)-1) { WriteFile(f, g_log, (u32)s_len(g_log), &w, NULL); CloseHandle(f); }
}
static void logS(const char* s) {
    char t[16];
    int n = s_len(g_log);
    if (n > (int)sizeof(g_log) - 300) {               /* keep the newest half */
        int k = n / 2, j = 0;
        while (g_log[k] && g_log[k] != '\n') k++;
        if (g_log[k]) k++;
        while ((g_log[j] = g_log[k + j])) j++;
    }
    s_dec(t, (int)GetTickCount()); s_cat(g_log, t); s_cat(g_log, "  "); s_cat(g_log, s); s_cat(g_log, "\r\n");
    logWrite();
}

/* ---------------- settings ---------------- */
static int  g_borderless = 1, g_horplus = 1, g_diag, g_d3dimFix = 1, g_vram = 1;
static float g_fovH;                      /* FOV slider: real horizontal FOV in degrees, 0 = standard */
static float g_fovV;                      /* second slider: real vertical FOV in degrees, 0 = follows H (no distortion) */
static float g_fovMH, g_fovMV;            /* v0.26: FOV in the menu (main/pause), 0/0 = like the game */
static int   g_lastMenu = -1;             /* menu state used for the main camera's last SetFov */
#define ADDR_APPSTATE 0x0098E824u         /* gsAppState flags: 0x1000 = InMenu (status text at 0x4ABF67) */
static int inMenu(void) { return (*(volatile u32*)ADDR_APPSTATE & 0x1000u) != 0; }
static int menuFovOn(void) { return g_fovMH > 1.0f || g_fovMV > 1.0f; }
#define NHUD 8
/* health, armor, ammo, money (constant name strings), power-up slots powerup01..03 (name built with "powerup%02i") */
static const u32  g_hudNameAddr[NHUD] = { 0x00631334u, 0x00631328u, 0x00631310u, 0x0063131Cu, 0, 0, 0, 0x00631340u };
static const char* g_hudName[NHUD]    = { "health_bar", "armor_bar", "ammo_bar", "money_bar", "powerup01", "powerup02", "powerup03", "boss_bar" };
static const char* g_hudKey[NHUD]     = { "HUDHealth", "HUDArmor", "HUDAmmo", "HUDGold", "HUDPowerUp1", "HUDPowerUp2", "HUDPowerUp3", "HUDBoss" };
static float g_hudScale[NHUD] = { 1, 1, 1, 1, 1, 1, 1, 1 };
static float g_fpsLim;                    /* FPS limit, 0 = off (taken over from the trainer, v2.9 has none) */
static const int g_fpsPre[7] = { 0, 30, 60, 120, 144, 165, 240 };
static void fpsSave(void);
/* v0.24 text settings */
static float g_txtSub = 1.0f, g_txtSubX = 0.0f, g_txtSubY = 0.0f, g_txtMenu = 1.0f;
static void txtSave(void);
static int   g_hudAdv;                    /* 0: one size for all (g_hudAll), 1: single sizes ("Advanced") */
static float g_hudAll = 1.0f;
             /* value of the "HUD all" slider (own value, sets all four when moved) */
static int   g_hudLayout;                 /* 0 classic, 1 bottom left, 2 bottom centre, 3 bottom left + right */
static float g_hudMarginX, g_hudMarginY;      /* extra distance from the screen edges (virtual 1024x768 units) */
static int   g_fovLink;                   /* 1: H and V sliders move together (ratio kept) */
static const char* const g_layoutName[2][4] = { { "Classic", "Bottom left", "Bottom center", "Bottom L+R" }, { "Klassisch", "Unten links", "Unten Mitte", "Unten L+R" } };
static int  g_fovHooked, g_ovRefresh;
static int  g_resW, g_resH;               /* override (0 = keep willrock.ini) */
static int  g_gameW, g_gameH;             /* resolution the game renders in */
static int  g_renW, g_renH;               /* RenderResolution override (0 = auto, -1 = same as Resolution) */
static int  g_winW, g_winH;               /* borderless window size (monitor) */
static int  g_rtMax = 2048;                /* widest D3D7 render target: 2048 (d3dim700 limit) or 16384 after the patch */
static int  g_monSel;                      /* 0 = auto */
/* v0.31: window settings as they are in wrgfx.ini now (menu page "Display"); the values above/below stay those of the start */
static int  g_nextMon, g_nextRes, g_nextBorder, g_nextHorPlus, g_resMode;     /* resolution: 0 auto, 1 willrock.ini, 2 g_resIni */
static char g_resIni[24];                  /* own resolution from wrgfx.ini, e.g. 2560x1440 */
static const int g_menuSizes[] = { 0, 80, 100, 125, 150, 175, 200 };      /* percent, 0 = auto */
#define NMENUSIZE 7
static int  g_menuSize, g_menuPct = 100;   /* index into g_menuSizes / size really used */
static int  g_lang;                        /* menu + info line: 0 English, 1 German */
#define TR(de, en) (g_lang ? (de) : (en))
/* v0.34: texture filter, brightness, own crosshair */
static const int g_anisoSteps[] = { 0, 2, 4, 8, 16 };      /* 0 = off: the filters stay as the game sets them */
#define NANISO 5
static int   g_aniso = NANISO - 1;         /* index into g_anisoSteps */
static int   g_anisoMax;                   /* highest level of the graphics card, 0 = not asked yet, 1 = cannot do it */
static float g_gamma = 1.0f;               /* above 1 = brighter, below 1 = darker, 1 = off */
static int   g_gamFail;
enum { CR_GAME, CR_OFF, CR_DOT, CR_CROSS, CR_GAP, CR_CIRCLE, CR_CIRCLEDOT, NCROSS };
#define NCRCOL 6
static int   g_cross, g_crCol, g_crOutline = 1;
static float g_crSize = 12, g_crThick = 2, g_crGap = 5, g_crOpac = 100;      /* pixels at 1080 lines, percent */
static const char* const g_crossKey[NCROSS] = { "game", "off", "dot", "cross", "crossgap", "circle", "circledot" };
static const char* const g_crossName[2][NCROSS] = {
    { "game (original)", "off", "dot", "cross", "cross with gap", "circle", "circle + dot" },
    { "Spiel (Original)", "aus", "Punkt", "Kreuz", "Kreuz mit Luecke", "Kreis", "Kreis + Punkt" }
};
static const char* const g_crColKey[NCRCOL] = { "white", "green", "red", "yellow", "cyan", "magenta" };
static const char* const g_crColDe[NCRCOL]  = { "weiss", "gruen", "rot", "gelb", "cyan", "magenta" };
static const u32 g_crColRgb[NCRCOL] = { 0xFFFFFF, 0x00FF00, 0xFF0000, 0xFFFF00, 0x00FFFF, 0xFF00FF };
/* v0.34: photo mode */
static int   g_phWeapon = 1, g_phHud = 1, g_phHelp = 1;    /* hide weapon + legs, hide HUD, key help on the screen */
static float g_phSpeed = 6, g_phMouse = 1;                 /* metres per second, factor */
static int   g_photo;                      /* photo mode is running */
static void* g_phPlayer; static u8* g_phCam;               /* player and camera it was started with */
/* photo mode possible / can go on: level loaded (0x40000), but no cutscene (0x200), demo (0x800), menu (0x1000), loading screen
   (0x20000), finished level (0x80000), level change (0x400000), video (0x800000) or program end (8); still the same player */
static int photoOk(void) {
    return (*(volatile u32*)ADDR_APPSTATE & 0x00CE1A08u) == 0x40000u && g_phPlayer && *(void**)ADDR_PLAYER_P == g_phPlayer
        && g_phCam && *(u8**)ADDR_CAMERA_P == g_phCam;
}
static int photoOn(void) { return g_photo && photoOk(); }
static double g_phMsgT;                    /* photo mode has just ended: until then the messages stay hidden ("paused" stands for 1 s) */
static double qpcNowD(void);
/* v0.35: frame time display */
enum { PF_OFF, PF_GRAPH, PF_NUM, NPERF };
static int   g_perf, g_perfPos = 1, g_perfBig;             /* position: bit 0 = right, bit 1 = bottom; big: font of the menu */
static const char* const g_perfKey[NPERF] = { "off", "graph", "numbers" };
static const char* const g_perfName[2][NPERF] = { { "off", "graph and numbers", "numbers only" }, { "aus", "Graph und Zahlen", "nur Zahlen" } };
static const char* const g_perfPosKey[4] = { "topleft", "topright", "bottomleft", "bottomright" };
static const char* const g_perfPosName[2][4] = { { "top left", "top right", "bottom left", "bottom right" }, { "oben links", "oben rechts", "unten links", "unten rechts" } };
static char g_monDev[40];                 /* e.g. \\.\DISPLAY2 from VIDEO_Drv */
static char g_drvIni[200], g_drvOverride[200];   /* VIDEO_Drv as in willrock.ini / adapter of the chosen monitor */
typedef struct { int l, t, r, b, primary; char dev[32]; } Mon;
static Mon  g_mons[8];
static int  g_nMon, g_mon = -1;           /* chosen monitor */
static void* g_hwnd;

static const char g_defIni[] =
    "; Will Rock Graphics Mod (wrgfx) - settings\r\n"
    "; Changes take effect the next time the game starts.\r\n"
    "[Graphics]\r\n"
    "; Resolution: auto = resolution of the monitor, off = value from willrock.ini, or e.g. 3440x1440\r\n"
    "Resolution=auto\r\n"
    "; RenderResolution: size the game renders in; the image is stretched over the borderless window.\r\n"
    "; auto = same as Resolution (with LargeRenderTargets=1), otherwise at most 2048 wide. Or e.g. 2560x1072\r\n"
    "RenderResolution=auto\r\n"
    "; LargeRenderTargets: 1 = lifts the 2048 pixel limit of Direct3D 7 (d3dim700.dll, in memory only), 0 = off\r\n"
    "LargeRenderTargets=1\r\n"
    "; Borderless window: 1 = on, 0 = off (normal window)\r\n"
    "Borderless=1\r\n"
    "; Monitor: auto = main monitor, game = graphics adapter from willrock.ini (VIDEO_Drv), or 1, 2, ... (list: see wrgfx\\wrgfx_log.txt)\r\n"
    "; The game automatically renders on the adapter of this monitor.\r\n"
    "Monitor=auto\r\n"
    "; Widescreen field of view (Hor+): 1 = on (image not stretched), 0 = off (original 4:3 behaviour)\r\n"
    "HorPlus=1\r\n"
    "; InfoLine: info line top left (FPS, video memory, H-/V-FOV), 1 = on, 0 = off (in game: F12). In-game menu: F6\r\n"
    "InfoLine=1\r\n"
    "; FOV: H-FOV (horizontal) in degrees (60-150), auto = default (Hor+ from 75). In game: Ins -, Home +, Del = default, with Ctrl: H and V together\r\n"
    "FOV=auto\r\n"
    "; FOVV: vertical field of view in degrees (30-130), auto = matches FOV (undistorted); an own value squeezes/stretches the image.\r\n"
    "; In game: Shift+Ins -, Shift+Home +, Shift+Del = auto\r\n"
    "FOVV=auto\r\n"
    "; MenuFOV / MenuFOVV: separate field of view in the main/pause menu, game = same as in game\r\n"
    "MenuFOV=game\r\n"
    "MenuFOVV=auto\r\n"
    "; MenuSize: size of the F6 menu in percent (80, 100, 125, 150, 175, 200), auto = by screen size\r\n"
    "MenuSize=auto\r\n"
    "; Language: language of the F6 menu and the info line, en or de (in the menu: key L)\r\n"
    "Language=en\r\n"
    "; Anisotropy: sharper textures on floors and walls seen at a flat angle: off, 2, 4, 8 or 16 (limited by the graphics card)\r\n"
    "Anisotropy=16\r\n"
    "; Gamma: brightness of the game picture only (not of the monitor), 0.50-2.40, 1.00 = off\r\n"
    "Gamma=1.00\r\n"
    "; Crosshair: game = the game's own, off = none, or one drawn by the mod: dot, cross, crossgap, circle, circledot\r\n"
    "Crosshair=game\r\n"
    "; CrosshairSize (2-60), CrosshairThickness (1-10), CrosshairGap (0-30): pixels at 1080 lines, they grow with the screen height\r\n"
    "CrosshairSize=12\r\n"
    "CrosshairThickness=2\r\n"
    "CrosshairGap=5\r\n"
    "; CrosshairColor: white, green, red, yellow, cyan or magenta. CrosshairOpacity: 10-100 percent\r\n"
    "CrosshairColor=white\r\n"
    "CrosshairOpacity=100\r\n"
    "; CrosshairOutline: 1 = thin dark edge, 0 = none\r\n"
    "CrosshairOutline=1\r\n"
    "; Photo mode (in game: Shift+F12): PhotoHideWeapon and PhotoHideHUD: 1 = not drawn, 0 = visible\r\n"
    "PhotoHideWeapon=1\r\n"
    "PhotoHideHUD=1\r\n"
    "; PhotoSpeed: camera speed in metres per second (1-30), PhotoMouse: speed of looking around (0.2-3.0)\r\n"
    "PhotoSpeed=6\r\n"
    "PhotoMouse=1.00\r\n"
    "; PhotoHelp: 1 = keys shown at the bottom of the screen (never in the F9 picture), 0 = off\r\n"
    "PhotoHelp=1\r\n"
    "; FrameGraph: frame time display: off, graph (with numbers) or numbers (in game: Ctrl+F12)\r\n"
    "FrameGraph=off\r\n"
    "; FrameGraphPos: topleft, topright, bottomleft or bottomright. FrameGraphSize: small or large (font of the F6 menu)\r\n"
    "FrameGraphPos=topright\r\n"
    "FrameGraphSize=small\r\n";

static char g_iniPath[300], g_gameIni[300];

static float iniF(const char* key, float def, float lo, float hi) {   /* v0.24: signed decimal from [Graphics] */
    char v[32]; const char* q; float f, sg = 1.0f;
    GetPrivateProfileStringA("Graphics", key, "", v, sizeof(v), g_iniPath);
    q = v; while (*q == ' ') q++;
    if (*q == '-') { sg = -1.0f; q++; }
    if (*q < '0' || *q > '9') return def;
    f = (float)parseInt(q, &q);
    if (*q == '.' || *q == ',') { float sc = 0.1f; q++; while (*q >= '0' && *q <= '9') { f += (float)(*q++ - '0') * sc; sc *= 0.1f; } }
    f *= sg;
    return (f >= lo && f <= hi) ? f : def;
}
/* v0.28: wrgfx.ini up to v0.27 was German ([Grafik]). Taken over once: the old file is kept as wrgfx_old_de.ini,
 * a new English file is written and every value that was set is stored under its new key. */
static const char* const g_iniOld[][2] = {
    { "Aufloesung", "Resolution" }, { "Renderaufloesung", "RenderResolution" }, { "GrosseBilder", "LargeRenderTargets" },
    { "Randlos", "Borderless" }, { "Monitor", "Monitor" }, { "HorPlus", "HorPlus" }, { "VRAMAnzeige", "InfoLine" },
    { "FOV", "FOV" }, { "FOVV", "FOVV" }, { "FOVKoppeln", "FOVLink" }, { "MenueFOV", "MenuFOV" }, { "MenueFOVV", "MenuFOVV" },
    { "FPSLimit", "FPSLimit" }, { "HUDLayout", "HUDLayout" }, { "HUDRandX", "HUDMarginX" }, { "HUDRandY", "HUDMarginY" },
    { "HUDAlle", "HUDAll" }, { "HUDEinzeln", "HUDSeparate" }, { "HUDLeben", "HUDHealth" }, { "HUDRuestung", "HUDArmor" },
    { "HUDMunition", "HUDAmmo" }, { "HUDGold", "HUDGold" }, { "HUDPowerUp1", "HUDPowerUp1" }, { "HUDPowerUp2", "HUDPowerUp2" },
    { "HUDPowerUp3", "HUDPowerUp3" }, { "HUDBoss", "HUDBoss" }, { "TextMenue", "TextMenu" }, { "TextUntertitel", "TextSubtitles" },
    { "TextUntertitelX", "TextSubtitlesX" }, { "TextUntertitelY", "TextSubtitlesY" }, { "Diagnose", "Diagnostics" }
};
#define NINIOLD ((int)(sizeof(g_iniOld) / sizeof(g_iniOld[0])))
static void iniMigrate(void) {
    static char val[NINIOLD][32];
    char bak[320], t[16];
    int i, n = 0, bad = 0;
    GetPrivateProfileStringA("Graphics", NULL, "", t, sizeof(t), g_iniPath);   /* key list of the section */
    if (t[0]) return;                                                          /* already English */
    for (i = 0; i < NINIOLD; i++) {
        GetPrivateProfileStringA("Grafik", g_iniOld[i][0], "", val[i], sizeof(val[i]), g_iniPath);
        if (val[i][0]) n++;
        if (s_ieq(val[i], "aus")) s_cpy(val[i], "off");
        else if (s_ieq(val[i], "spiel")) s_cpy(val[i], "game");
    }
    if (!n) return;
    s_cpy(bak, g_iniPath);
    s_cpy(bak + s_len(bak) - 4, "_old_de.ini");                                /* wrgfx.ini -> wrgfx_old_de.ini */
    if (CopyFileA(g_iniPath, bak, 0)) {                                        /* no backup: keep the file, only add [Graphics] */
        u32 w;
        HANDLE f = CreateFileA(g_iniPath, 0x40000000, 0, NULL, 2 /*CREATE_ALWAYS*/, 0x80, NULL);
        if (f != (HANDLE)-1) { WriteFile(f, g_defIni, (u32)s_len(g_defIni), &w, NULL); CloseHandle(f); }
    }
    for (i = 0; i < NINIOLD; i++) if (val[i][0] && !WritePrivateProfileStringA("Graphics", g_iniOld[i][1], val[i], g_iniPath)) bad++;
    logS(bad ? "wrgfx.ini: not all German settings could be converted (old file: wrgfx_old_de.ini)"
             : "wrgfx.ini: German settings converted to English (old file: wrgfx_old_de.ini)");
}
static void readSettings(void) {
    char v[64];
    const char* e;
    u32 n = GetCurrentDirectoryA(260, g_iniPath);
    g_iniPath[n] = 0;
    s_cpy(g_gameIni, g_iniPath); s_cat(g_gameIni, "\\willrock.ini");
    {   /* settings live in bin\wrgfx\ (project rule: own folder per mod); take over an old bin\wrgfx.ini once */
        char old[300];
        s_cpy(old, g_iniPath); s_cat(old, "\\wrgfx.ini");
        s_cat(g_iniPath, "\\" GFX_DIR);
        CreateDirectoryA(g_iniPath, NULL);
        s_cat(g_iniPath, "\\wrgfx.ini");
        if (GetFileAttributesA(g_iniPath) == 0xFFFFFFFFu && GetFileAttributesA(old) != 0xFFFFFFFFu) {
            if (CopyFileA(old, g_iniPath, 1)) logS("wrgfx.ini copied from bin\\ to bin\\wrgfx\\");
        }
    }
    iniMigrate();
    if (GetFileAttributesA(g_iniPath) == 0xFFFFFFFFu) {
        u32 w;
        HANDLE f = CreateFileA(g_iniPath, 0x40000000, 0, NULL, 1 /*CREATE_NEW*/, 0x80, NULL);
        if (f != (HANDLE)-1) { WriteFile(f, g_defIni, (u32)s_len(g_defIni), &w, NULL); CloseHandle(f); logS("wrgfx.ini created with default values"); }
    }
    GetPrivateProfileStringA("Graphics", "Resolution", "auto", v, sizeof(v), g_iniPath);
    if (s_ieq(v, "off") || s_ieq(v, "0")) g_resW = g_resH = 0;
    else if (s_ieq(v, "auto")) g_resW = g_resH = -1;
    else { g_resW = parseInt(v, &e); g_resH = (*e == 'x' || *e == 'X') ? parseInt(e + 1, NULL) : 0; if (g_resW < 320 || g_resH < 200) g_resW = g_resH = 0; }
    g_resMode = g_resW < 0 ? 0 : g_resW == 0 ? 1 : 2;
    if (g_resMode == 2) { char n[16]; s_dec(g_resIni, g_resW); s_cat(g_resIni, "x"); s_dec(n, g_resH); s_cat(g_resIni, n); }
    GetPrivateProfileStringA("Graphics", "RenderResolution", "auto", v, sizeof(v), g_iniPath);
    if (s_ieq(v, "auto") || !v[0]) g_renW = g_renH = 0;
    else { g_renW = parseInt(v, &e); g_renH = (*e == 'x' || *e == 'X') ? parseInt(e + 1, NULL) : 0; if (g_renW < 320 || g_renH < 200) g_renW = g_renH = 0; }
    GetPrivateProfileStringA("Graphics", "Borderless", "1", v, sizeof(v), g_iniPath);  g_borderless = v[0] != '0';
    GetPrivateProfileStringA("Graphics", "HorPlus", "1", v, sizeof(v), g_iniPath);  g_horplus = v[0] != '0';
    GetPrivateProfileStringA("Graphics", "Diagnostics", "0", v, sizeof(v), g_iniPath); g_diag = v[0] == '1';
    GetPrivateProfileStringA("Graphics", "LargeRenderTargets", "1", v, sizeof(v), g_iniPath); g_d3dimFix = v[0] != '0';
    GetPrivateProfileStringA("Graphics", "InfoLine", "1", v, sizeof(v), g_iniPath); g_vram = v[0] != '0';
    GetPrivateProfileStringA("Graphics", "FOV", "auto", v, sizeof(v), g_iniPath);
    g_fovH = (v[0] >= '1' && v[0] <= '9') ? (float)parseInt(v, NULL) : 0.0f;
    if (g_fovH != 0.0f && (g_fovH < 60.0f || g_fovH > 150.0f)) g_fovH = 0.0f;
    {
        int k;
        for (k = 0; k < NHUD; k++) {
            float f;
            GetPrivateProfileStringA("Graphics", g_hudKey[k], "1", v, sizeof(v), g_iniPath);
            f = 0; { const char* q = v; int ip = parseInt(q, &q); f = (float)ip; if (*q == '.') { float sc = 0.1f; q++; while (*q >= '0' && *q <= '9') { f += (float)(*q++ - '0') * sc; sc *= 0.1f; } } }
            g_hudScale[k] = (f >= 0.5f && f <= 3.0f) ? f : 1.0f;
        }
    }
    GetPrivateProfileStringA("Graphics", "HUDSeparate", "0", v, sizeof(v), g_iniPath); g_hudAdv = v[0] == '1';
    GetPrivateProfileStringA("Graphics", "FPSLimit", "0", v, sizeof(v), g_iniPath); g_fpsLim = (float)parseInt(v, NULL); if (g_fpsLim > 240) g_fpsLim = 240;
    GetPrivateProfileStringA("Graphics", "HUDLayout", "0", v, sizeof(v), g_iniPath); g_hudLayout = parseInt(v, NULL); if (g_hudLayout > 3) g_hudLayout = 0;
    GetPrivateProfileStringA("Graphics", "FOVLink", "0", v, sizeof(v), g_iniPath); g_fovLink = v[0] == '1';
    GetPrivateProfileStringA("Graphics", "HUDMarginX", "0", v, sizeof(v), g_iniPath); g_hudMarginX = (float)(v[0] == '-' ? -parseInt(v + 1, NULL) : parseInt(v, NULL));
    GetPrivateProfileStringA("Graphics", "HUDMarginY", "0", v, sizeof(v), g_iniPath); g_hudMarginY = (float)(v[0] == '-' ? -parseInt(v + 1, NULL) : parseInt(v, NULL));
    if (g_hudMarginX < -20 || g_hudMarginX > 300) g_hudMarginX = 0;
    if (g_hudMarginY < -20 || g_hudMarginY > 300) g_hudMarginY = 0;
    g_txtSub = iniF("TextSubtitles", 1.0f, 0.5f, 3.0f);
    g_txtMenu = iniF("TextMenu", 1.0f, 0.5f, 3.0f);
    g_txtSubX = iniF("TextSubtitlesX", 0.0f, -300.0f, 300.0f);
    g_txtSubY = iniF("TextSubtitlesY", 0.0f, -300.0f, 300.0f);
    GetPrivateProfileStringA("Graphics", "HUDAll", "1", v, sizeof(v), g_iniPath);
    { const char* q = v; float f = (float)parseInt(q, &q); if (*q == '.') { float sc = 0.1f; q++; while (*q >= '0' && *q <= '9') { f += (float)(*q++ - '0') * sc; sc *= 0.1f; } } g_hudAll = (f >= 0.5f && f <= 3.0f) ? f : 1.0f; }
    GetPrivateProfileStringA("Graphics", "MenuFOV", "game", v, sizeof(v), g_iniPath);
    g_fovMH = (v[0] >= '1' && v[0] <= '9') ? (float)parseInt(v, NULL) : 0.0f;
    if (g_fovMH != 0.0f && (g_fovMH < 60.0f || g_fovMH > 150.0f)) g_fovMH = 0.0f;
    GetPrivateProfileStringA("Graphics", "MenuFOVV", "auto", v, sizeof(v), g_iniPath);
    g_fovMV = (v[0] >= '1' && v[0] <= '9') ? (float)parseInt(v, NULL) : 0.0f;
    if (g_fovMV != 0.0f && (g_fovMV < 30.0f || g_fovMV > 130.0f)) g_fovMV = 0.0f;
    GetPrivateProfileStringA("Graphics", "FOVV", "auto", v, sizeof(v), g_iniPath);
    g_fovV = (v[0] >= '1' && v[0] <= '9') ? (float)parseInt(v, NULL) : 0.0f;
    if (g_fovV != 0.0f && (g_fovV < 30.0f || g_fovV > 130.0f)) g_fovV = 0.0f;
    GetPrivateProfileStringA("Graphics", "Monitor", "auto", v, sizeof(v), g_iniPath); g_monSel = (v[0] >= '1' && v[0] <= '9') ? parseInt(v, NULL) : s_ieq(v, "game") ? -1 : 0;
    g_nextMon = g_monSel; g_nextRes = g_resMode; g_nextBorder = g_borderless; g_nextHorPlus = g_horplus;
    GetPrivateProfileStringA("Graphics", "MenuSize", "auto", v, sizeof(v), g_iniPath);
    { int k, z = parseInt(v, NULL); for (k = 1; k < NMENUSIZE; k++) if (g_menuSizes[k] == z) g_menuSize = k; }
    GetPrivateProfileStringA("Graphics", "Language", "en", v, sizeof(v), g_iniPath); g_lang = lc(v[0]) == 'd';
    {   /* v0.34 */
        int k, z = 16;
        GetPrivateProfileStringA("Graphics", "Anisotropy", "16", v, sizeof(v), g_iniPath);
        if (s_ieq(v, "off")) z = 0; else if (v[0] >= '0' && v[0] <= '9') z = parseInt(v, NULL);
        if (z == 1) z = 0;
        for (g_aniso = NANISO - 1, k = 0; k < NANISO; k++) if (g_anisoSteps[k] == z) g_aniso = k;
        g_gamma = iniF("Gamma", 1.0f, 0.499f, 2.401f);
        GetPrivateProfileStringA("Graphics", "Crosshair", "game", v, sizeof(v), g_iniPath);
        for (g_cross = CR_GAME, k = 0; k < NCROSS; k++) if (s_ieq(v, g_crossKey[k])) g_cross = k;
        GetPrivateProfileStringA("Graphics", "CrosshairColor", "white", v, sizeof(v), g_iniPath);
        for (g_crCol = 0, k = 0; k < NCRCOL; k++) if (s_ieq(v, g_crColKey[k])) g_crCol = k;
        g_crSize = iniF("CrosshairSize", 12, 2, 60);
        g_crThick = iniF("CrosshairThickness", 2, 1, 10);
        g_crGap = iniF("CrosshairGap", 5, 0, 30);
        g_crOpac = iniF("CrosshairOpacity", 100, 10, 100);
        GetPrivateProfileStringA("Graphics", "CrosshairOutline", "1", v, sizeof(v), g_iniPath); g_crOutline = v[0] != '0';
        GetPrivateProfileStringA("Graphics", "PhotoHideWeapon", "1", v, sizeof(v), g_iniPath); g_phWeapon = v[0] != '0';
        GetPrivateProfileStringA("Graphics", "PhotoHideHUD", "1", v, sizeof(v), g_iniPath); g_phHud = v[0] != '0';
        GetPrivateProfileStringA("Graphics", "PhotoHelp", "1", v, sizeof(v), g_iniPath); g_phHelp = v[0] != '0';
        g_phSpeed = iniF("PhotoSpeed", 6, 1, 30);
        g_phMouse = iniF("PhotoMouse", 1.0f, 0.199f, 3.001f);
        GetPrivateProfileStringA("Graphics", "FrameGraph", "off", v, sizeof(v), g_iniPath);
        for (g_perf = PF_OFF, k = 0; k < NPERF; k++) if (s_ieq(v, g_perfKey[k])) g_perf = k;
        GetPrivateProfileStringA("Graphics", "FrameGraphPos", "topright", v, sizeof(v), g_iniPath);
        for (g_perfPos = 1, k = 0; k < 4; k++) if (s_ieq(v, g_perfPosKey[k])) g_perfPos = k;
        GetPrivateProfileStringA("Graphics", "FrameGraphSize", "small", v, sizeof(v), g_iniPath); g_perfBig = s_ieq(v, "large");
    }
    /* graphics adapter chosen in the game's settings: "... (\\.\DISPLAY2); Direct3D T&L HAL" */
    GetPrivateProfileStringA("Video", "VIDEO_Drv", "", g_drvIni, sizeof(g_drvIni), g_gameIni);
    g_monDev[0] = 0;
    {
        const char* p = s_ifind(g_drvIni, "\\\\.\\DISPLAY");
        int i = 0;
        if (p) { while (p[i] && p[i] != ')' && i < 39) { g_monDev[i] = p[i]; i++; } g_monDev[i] = 0; }
    }
}

static BOOL WINAPI monEnum(void* hmon, void* hdc, int* rc, u32 lp) {
    u32 mi[18];                           /* MONITORINFOEXA: 40 + 32 bytes */
    Mon* m;
    int i;
    (void)hdc; (void)rc; (void)lp;
    if (g_nMon >= 8) return 0;
    memset(mi, 0, sizeof(mi));
    mi[0] = 72;
    if (!GetMonitorInfoA(hmon, mi)) return 1;
    m = &g_mons[g_nMon++];
    m->l = (int)mi[1]; m->t = (int)mi[2]; m->r = (int)mi[3]; m->b = (int)mi[4];
    m->primary = (mi[9] & 1) != 0;
    for (i = 0; i < 31 && ((char*)&mi[10])[i]; i++) m->dev[i] = ((char*)&mi[10])[i];
    m->dev[i] = 0;
    return 1;
}

static void pickMonitor(void) {
    char t[160], n[16];
    int i;
    g_nMon = 0;
    EnumDisplayMonitors(NULL, NULL, (void*)monEnum, 0);
    for (i = 0; i < g_nMon; i++) {
        Mon* m = &g_mons[i];
        s_cpy(t, "Monitor "); s_dec(n, i + 1); s_cat(t, n); s_cat(t, ": "); s_cat(t, m->dev); s_cat(t, "  ");
        s_dec(n, m->r - m->l); s_cat(t, n); s_cat(t, "x"); s_dec(n, m->b - m->t); s_cat(t, n);
        s_cat(t, " at "); s_dec(n, m->l); s_cat(t, n); s_cat(t, ","); s_dec(n, m->t); s_cat(t, n);
        if (m->primary) s_cat(t, "  (main monitor)");
        logS(t);
    }
    g_mon = -1;
    if (g_monSel >= 1 && g_monSel <= g_nMon) g_mon = g_monSel - 1;
    if (g_mon < 0 && g_monSel == -1 && g_monDev[0]) for (i = 0; i < g_nMon; i++) if (s_ieq(g_mons[i].dev, g_monDev)) g_mon = i;
    if (g_mon < 0) for (i = 0; i < g_nMon; i++) if (g_mons[i].primary) g_mon = i;
    if (g_mon < 0 && g_nMon) g_mon = 0;
    /* make the game render on the adapter of that monitor: same VIDEO_Drv text, other \\.\DISPLAYn */
    g_drvOverride[0] = 0;
    if (g_mon >= 0 && g_monDev[0] && !s_ieq(g_monDev, g_mons[g_mon].dev)) {
        const char* p = s_ifind(g_drvIni, g_monDev);
        if (p) {
            int k = (int)(p - g_drvIni);
            memcpy(g_drvOverride, g_drvIni, (u32)k); g_drvOverride[k] = 0;
            s_cat(g_drvOverride, g_mons[g_mon].dev); s_cat(g_drvOverride, p + s_len(g_monDev));
        }
    }
    s_cpy(t, "Adapter in willrock.ini: "); s_cat(t, g_monDev[0] ? g_monDev : "(none)");
    s_cat(t, "  -> chosen monitor "); s_dec(n, g_mon + 1); s_cat(t, n);
    logS(t);
    if (g_resW < 0) {
        if (g_mon >= 0) { g_resW = g_mons[g_mon].r - g_mons[g_mon].l; g_resH = g_mons[g_mon].b - g_mons[g_mon].t; }
        else g_resW = g_resH = 0;
    }
}

/* ================================================================ */
/* IAT hooking                                                       */
static void* iatSwap(u32 slotAddr, void* fn) {
    void** slot = (void**)slotAddr;
    void* old;
    u32 prot;
    if (IsBadReadPtr(slot, 4)) return NULL;
    old = *slot;
    if (old == fn) return NULL;
    VirtualProtect(slot, 4, 0x04, &prot);
    *slot = fn;
    VirtualProtect(slot, 4, prot, &prot);
    return old;
}

static void patchSlot(void** vt, int idx, void* fn, void** orig) {
    u32 old;
    if (vt[idx] == fn) return;               /* already ours (shared vtable) */
    VirtualProtect(&vt[idx], 4, 0x40, &old);
    *orig = vt[idx];
    vt[idx] = fn;
    VirtualProtect(&vt[idx], 4, old, &old);
}


/* ---- d3dim700.dll: Direct3D 7 refuses render targets wider/higher than 2048 ----
   CreateDevice (d3dim700+0x5367) and SetRenderTarget (+0xA25D):
       mov eax, 0x800 ; cmp [desc.width], eax ; ja error ; cmp [desc.height], eax ; ja error
   The hardware (HAL max texture 16384) has no such limit: raise the constant in memory only. */
static void* g_d3dimPatched;
static int   g_d3dimOk;
static int patchD3DIM(void* h) {
    static const u8 sigA[] = { 0xB8, 0x00, 0x08, 0x00, 0x00, 0x39, 0x45, 0x90, 0x0F, 0x87 };
    static const u8 sigB[] = { 0xB8, 0x00, 0x08, 0x00, 0x00, 0x39, 0x85, 0x44, 0xFF, 0xFF, 0xFF, 0x0F, 0x87 };
    u8* b = (u8*)h;
    u32 size, i, old;
    int n = 0;
    char t[128], x[16];
    if (!h || h == g_d3dimPatched) return g_d3dimOk;
    g_d3dimPatched = h;
    if (IsBadReadPtr(b, 0x400) || b[0] != 'M' || b[1] != 'Z') return 0;
    size = *(u32*)(b + *(u32*)(b + 0x3C) + 0x50);          /* SizeOfImage */
    for (i = 0x1000; i + 16 < size; i++) {
        const u8* sig = NULL; u32 len = 0, k;
        if (b[i] != 0xB8 || b[i + 1] != 0x00 || b[i + 2] != 0x08) continue;
        if (IsBadReadPtr(b + i, 16)) break;
        for (k = 0; k < sizeof(sigA) && b[i + k] == sigA[k]; k++) {}
        if (k == sizeof(sigA)) { sig = sigA; len = k; }
        for (k = 0; !sig && k < sizeof(sigB) && b[i + k] == sigB[k]; k++) {}
        if (!sig && k == sizeof(sigB)) { sig = sigB; len = k; }
        if (!sig) continue;
        VirtualProtect(b + i + 1, 4, 0x40, &old);
        *(u32*)(b + i + 1) = 0x4000;
        VirtualProtect(b + i + 1, 4, old, &old);
        n++;
        (void)len;
    }
    g_d3dimOk = n >= 1;
    s_cpy(t, "d3dim700.dll at "); s_hex(x, (u32)h); s_cat(t, x); s_cat(t, ": 2048 limit raised to 16384 in "); s_dec(x, n); s_cat(t, x);
    s_cat(t, n == 2 ? " places" : " places (expected 2)");
    logS(t);
    return g_d3dimOk;
}
static void preloadD3DIM(void) {
    char path[300];
    u32 n = GetSystemDirectoryA(path, 260);
    void* h;
    path[n] = 0;
    s_cat(path, "\\d3dim700.dll");
    h = LoadLibraryA(path);                  /* stays loaded: the patch survives Direct3D rebuilds */
    if (!h) { logS("d3dim700.dll could not be loaded"); return; }
    if (patchD3DIM(h)) g_rtMax = 16384;
}

/* ---- ini reads: resolution / windowed override ---- */
typedef u32 (WINAPI *PFN_GetProfStr)(const char*, const char*, const char*, char*, u32, const char*);
static PFN_GetProfStr o_GetProfStr;
static u32 WINAPI h_GetProfStr(const char* sec, const char* key, const char* def, char* out, u32 size, const char* file) {
    u32 r = o_GetProfStr(sec, key, def, out, size, file);
    if (sec && key && out && size > 8 && !IsBadReadPtr(sec, 6) && s_ieq(sec, "Video")) {
        static int logged[4];
        if (g_resW > 0 && s_ieq(key, "VIDEO_SizeX")) { s_dec(out, g_resW); r = (u32)s_len(out); if (!logged[0]++) { char t[64]; s_cpy(t, "Game reads VIDEO_SizeX -> "); s_cat(t, out); logS(t); } }
        else if (g_resH > 0 && s_ieq(key, "VIDEO_SizeY")) { s_dec(out, g_resH); r = (u32)s_len(out); if (!logged[1]++) { char t[64]; s_cpy(t, "Game reads VIDEO_SizeY -> "); s_cat(t, out); logS(t); } }
        else if (g_drvOverride[0] && s_ieq(key, "VIDEO_Drv") && (u32)s_len(g_drvOverride) < size) {
            s_cpy(out, g_drvOverride); r = (u32)s_len(out);
            if (!logged[3]++) { char t[200]; s_cpy(t, "Game reads VIDEO_Drv -> "); s_cat(t, out); logS(t); }
        }
        else if (g_borderless && s_ieq(key, "VIDEO_FullScr")) { s_cpy(out, "No"); r = 2; if (!logged[2]++) logS("Game reads VIDEO_FullScr -> No (windowed mode for borderless)"); }
    }
    return r;
}

/* ---- window ---- */
typedef void* (WINAPI *PFN_CreateWindowExA)(u32, const char*, const char*, u32, int, int, int, int, void*, void*, void*, void*);
typedef int   (WINAPI *PFN_SetWindowLongA)(void*, int, int);
typedef BOOL  (WINAPI *PFN_MoveWindow)(void*, int, int, int, int, BOOL);
typedef BOOL  (WINAPI *PFN_SetWindowPos)(void*, void*, int, int, int, int, u32);
static PFN_CreateWindowExA o_CreateWindowExA;
static PFN_SetWindowLongA  o_SetWindowLongA;
static PFN_MoveWindow      o_MoveWindow;
static PFN_SetWindowPos    o_SetWindowPos;
#define WS_POPUP   0x80000000u
#define WS_VISIBLE 0x10000000u

static void placeOnMonitor(int w, int h, int* x, int* y) {
    Mon* m;
    if (g_mon < 0) { *x = 0; *y = 0; return; }
    m = &g_mons[g_mon];
    *x = m->l + ((m->r - m->l) - w) / 2;
    *y = m->t + ((m->b - m->t) - h) / 2;
    if (w >= m->r - m->l) *x = m->l;
    if (h >= m->b - m->t) *y = m->t;
}

static void* WINAPI h_CreateWindowExA(u32 ex, const char* cls, const char* title, u32 style, int x, int y, int w, int h,
                                      void* parent, void* menu, void* inst, void* param) {
    void* r;
    char t[160], n[16];
    if (g_borderless && !parent) {
        style = (style & WS_VISIBLE) | WS_POPUP;
        ex &= ~0x00000300u;                                   /* no WS_EX_CLIENTEDGE / WINDOWEDGE */
        placeOnMonitor(g_winW ? g_winW : w, g_winH ? g_winH : h, &x, &y);
    }
    r = o_CreateWindowExA(ex, cls, title, style, x, y, w, h, parent, menu, inst, param);
    if (!parent && !g_hwnd) g_hwnd = r;
    s_cpy(t, "CreateWindowExA style "); s_hex(n, style); s_cat(t, n); s_cat(t, " pos "); s_dec(n, x); s_cat(t, n); s_cat(t, ","); s_dec(n, y); s_cat(t, n);
    s_cat(t, " -> "); s_hex(n, (u32)r); s_cat(t, n);
    logS(t);
    return r;
}

static int WINAPI h_SetWindowLongA(void* hwnd, int idx, int val) {
    if (g_borderless && idx == -16 /*GWL_STYLE*/ && (hwnd == g_hwnd || hwnd == *(void**)ADDR_HWND))
        val = (int)(WS_POPUP | WS_VISIBLE);
    return o_SetWindowLongA(hwnd, idx, val);
}

static BOOL WINAPI h_MoveWindow(void* hwnd, int x, int y, int w, int h, BOOL rp) {
    char t[128], n[16];
    if (g_borderless && (hwnd == g_hwnd || hwnd == *(void**)ADDR_HWND)) {
        if (g_winW) { w = g_winW; h = g_winH; }
        placeOnMonitor(w, h, &x, &y);
        s_cpy(t, "Borderless window: "); s_dec(n, w); s_cat(t, n); s_cat(t, "x"); s_dec(n, h); s_cat(t, n);
        s_cat(t, " at "); s_dec(n, x); s_cat(t, n); s_cat(t, ","); s_dec(n, y); s_cat(t, n);
        logS(t);
    }
    return o_MoveWindow(hwnd, x, y, w, h, rp);
}

static BOOL WINAPI h_SetWindowPos(void* hwnd, void* after, int x, int y, int w, int h, u32 fl) {
    if (g_borderless && (hwnd == g_hwnd || hwnd == *(void**)ADDR_HWND) && after == (void*)-1 && g_mon >= 0) {
        /* game's fullscreen sizing (should not happen while we force windowed): keep it on our monitor */
        x = g_mons[g_mon].l; y = g_mons[g_mon].t;
        logS("SetWindowPos (fullscreen path) redirected to the chosen monitor");
    }
    return o_SetWindowPos(hwnd, after, x, y, w, h, fl);
}

/* ---- DirectDraw: mode list + surface logging ---- */
typedef HRESULT (WINAPI *PFN_DDCreateEx)(void*, void**, void*, void*);
typedef HRESULT (WINAPI *PFN_EnumModes)(void*, u32, void*, void*, void*);
typedef HRESULT (WINAPI *PFN_EnumCb)(void*, void*);
typedef HRESULT (WINAPI *PFN_CreateSurface)(void*, void*, void**, void*);
static PFN_DDCreateEx    o_DDCreateEx;
static PFN_EnumModes     o_EnumModes;
static PFN_CreateSurface o_CreateSurface;
static PFN_EnumCb        g_gameCb;
static u32  g_tmpl[31];
static int  g_haveTmpl, g_seen, g_nModes, g_maxW, g_maxH, g_cancel;

static HRESULT WINAPI modeCb(void* desc, void* ctx) {
    u32* d = (u32*)desc;
    HRESULT r;
    if (d) {
        int w = (int)d[3], h = (int)d[2], bpp = (int)d[21];
        g_nModes++;
        if (w * h > g_maxW * g_maxH) { g_maxW = w; g_maxH = h; }
        if (bpp == 32 && !g_haveTmpl) { memcpy(g_tmpl, d, 124); g_haveTmpl = 1; }
        if (bpp == 32 && w == g_gameW && h == g_gameH) g_seen = 1;
    }
    r = g_gameCb(desc, ctx);
    if (!r) g_cancel = 1;
    return r;
}

static HRESULT WINAPI h_EnumModes(void* dd, u32 flags, void* filter, void* ctx, void* cb) {
    HRESULT hr;
    char t[160], n[16];
    if (!cb || filter) return o_EnumModes(dd, flags, filter, ctx, cb);
    g_gameCb = (PFN_EnumCb)cb;
    g_haveTmpl = g_seen = g_nModes = g_maxW = g_maxH = g_cancel = 0;
    hr = o_EnumModes(dd, flags, filter, ctx, (void*)modeCb);
    s_cpy(t, "Mode list: "); s_dec(n, g_nModes); s_cat(t, n); s_cat(t, " modes, largest ");
    s_dec(n, g_maxW); s_cat(t, n); s_cat(t, "x"); s_dec(n, g_maxH); s_cat(t, n);
    if (g_gameW > 0) {
        s_cat(t, g_seen ? "; target mode present" : "; target mode missing");
        if (!g_seen && g_haveTmpl && !g_cancel) {
            g_tmpl[2] = (u32)g_gameH; g_tmpl[3] = (u32)g_gameW; g_tmpl[4] = (u32)g_gameW * 4;
            ((PFN_EnumCb)cb)(g_tmpl, ctx);
            s_cat(t, " -> added ");
            s_dec(n, g_gameW); s_cat(t, n); s_cat(t, "x"); s_dec(n, g_gameH); s_cat(t, n); s_cat(t, "x32");
        }
    }
    logS(t);
    return hr;
}

typedef HRESULT (WINAPI *PFN_GetVidMem)(void*, u32*, u32*, u32*);
static void logVidMem(void* dd, const char* what) {
    u32 caps[4] = { 0x4000 /*VIDEOMEMORY*/, 0, 0, 0 }, tot = 0, fr = 0;
    char t[128], n[16];
    HRESULT hr = ((PFN_GetVidMem)(*(void***)dd)[23])(dd, caps, &tot, &fr);
    s_cpy(t, what); s_cat(t, ": video memory reported by DirectDraw: total "); s_dec(n, (int)(tot >> 20)); s_cat(t, n);
    s_cat(t, " MB, free "); s_dec(n, (int)(fr >> 20)); s_cat(t, n); s_cat(t, " MB, hr "); s_hex(n, (u32)hr); s_cat(t, n);
    logS(t);
}

/* present: the game blits the back buffer 1:1 to its client position; stretch it over the whole window */
typedef HRESULT (WINAPI *PFN_Blt)(void*, int*, void*, int*, u32, void*);
static PFN_Blt o_Blt;
typedef HRESULT (WINAPI *PFN_BltFast)(void*, u32, u32, void*, int*, u32);
static PFN_BltFast o_BltFast;
static void* g_primary;
static int clientScreenRect(int* r) {
    int pt[2];
    if (!g_hwnd || !GetClientRect(g_hwnd, r) || r[2] <= 0 || r[3] <= 0) return 0;
    pt[0] = 0; pt[1] = 0; ClientToScreen(g_hwnd, pt);
    r[0] = pt[0]; r[1] = pt[1]; r[2] += pt[0]; r[3] += pt[1];
    return 1;
}

static float f_tan(float x) { float r; __asm__("fptan\n\tfstp %%st(0)" : "=t"(r) : "0"(x)); return r; }
static float f_atan(float x) { float r; __asm__("fld1\n\tfpatan" : "=t"(r) : "0"(x)); return r; }
static float f_atan2(float y, float x) { float r; __asm__("fpatan" : "=t"(r) : "0"(x), "u"(y) : "st(1)"); return r; }
static float f_sin(float x) { float r; __asm__("fsin" : "=t"(r) : "0"(x)); return r; }
static float f_cos(float x) { float r; __asm__("fcos" : "=t"(r) : "0"(x)); return r; }
static float f_sqrt(float x) { float r; __asm__("fsqrt" : "=t"(r) : "0"(x)); return r; }
#define DEG2RAD 0.0174532925f
typedef HRESULT (WINAPI *PFN_QI)(void*, const u32*, void**);
typedef u32     (WINAPI *PFN_Rel)(void*);
/* ---- VRAM display: per-process video memory from DXGI (IDXGIAdapter3::QueryVideoMemoryInfo),
   drawn into the back buffer (top left) through a small system-memory surface ---- */
typedef HRESULT (WINAPI *PFN_CreateDXGIFactory1)(const u32*, void**);
typedef HRESULT (WINAPI *PFN_EnumAdapters1)(void*, u32, void**);
typedef HRESULT (WINAPI *PFN_GetDesc1)(void*, void*);
typedef HRESULT (WINAPI *PFN_QueryVidMem)(void*, u32, u32, void*);
typedef HRESULT (WINAPI *PFN_GetDC)(void*, void**);
typedef HRESULT (WINAPI *PFN_ReleaseDC)(void*, void*);
static const u32 IID_IDXGIFactory1_[4] = { 0x770AAE78, 0x4DBAF26F, 0x3C2529A8, 0x87B3D183 };
static const u32 IID_IDXGIAdapter3_[4] = { 0x645967A4, 0x43101392, 0x538098A7, 0xFD933ECE };
static void* g_dxgiAdapter;                /* IDXGIAdapter3 with the most dedicated memory */
static u32   g_vramTotalMB;
static int   g_dxgiState;                  /* 0 not tried, 1 ok, -1 not available */
static void* g_dd;                         /* DirectDraw object of the primary */
static void* g_vramSurf; static void* g_vramDD; static void* g_vramFont;
#define VR_W 680
#define VR_H 58

static void dxgiInit(void) {
    void* h; void* fac = NULL; void* ad = NULL;
    PFN_CreateDXGIFactory1 cf;
    u32 i, best = 0;
    g_dxgiState = -1;
    h = LoadLibraryA("dxgi.dll");
    if (!h || !(cf = (PFN_CreateDXGIFactory1)GetProcAddress(h, "CreateDXGIFactory1"))) { logS("VRAM: dxgi.dll not available"); return; }
    if (cf(IID_IDXGIFactory1_, &fac) != 0 || !fac) { logS("VRAM: CreateDXGIFactory1 failed"); return; }
    for (i = 0; i < 8; i++) {
        u32 desc[80];                       /* DXGI_ADAPTER_DESC1 (304 bytes) */
        void* a3 = NULL;
        ad = NULL;
        if (((PFN_EnumAdapters1)(*(void***)fac)[12])(fac, i, &ad) != 0 || !ad) break;
        memset(desc, 0, sizeof(desc));
        if (((PFN_GetDesc1)(*(void***)ad)[10])(ad, desc) == 0 && desc[68] > best &&
            ((PFN_QI)(*(void***)ad)[0])(ad, IID_IDXGIAdapter3_, &a3) == 0 && a3) {
            if (g_dxgiAdapter) ((PFN_Rel)(*(void***)g_dxgiAdapter)[2])(g_dxgiAdapter);
            g_dxgiAdapter = a3; best = desc[68];          /* DedicatedVideoMemory */
        } else if (a3) ((PFN_Rel)(*(void***)a3)[2])(a3);
        ((PFN_Rel)(*(void***)ad)[2])(ad);
    }
    ((PFN_Rel)(*(void***)fac)[2])(fac);
    if (!g_dxgiAdapter) { logS("VRAM: no DXGI 1.4 adapter found"); return; }
    g_vramTotalMB = best >> 20;
    g_dxgiState = 1;
    {
        char t[96], n[16];
        s_cpy(t, "VRAM display: graphics card with "); s_dec(n, (int)g_vramTotalMB); s_cat(t, n); s_cat(t, " MB");
        logS(t);
    }
}


/* ---------------- HUD scaling (experimental) ----------------
   The HUD window (wr_hud_wnd) looks up its bars by name with the UI FindChild 0x518C70
   (thiscall(node, name), ret 4; children at +0x14, siblings at +0x10, inline name at +0x18), called
   from the HUD init 0x4973C8.. with the constant strings below. A hook on FindChild captures the
   nodes. ui.tpl stores a 4x4 matrix per node (health_bar: 1.05 / 0.2886 / 1.05 scale), so the
   runtime node is searched for that matrix; its rotation/scale rows are multiplied by the slider. */
/* runtime UI node (from the v0.13 log): +0x58 rect x0,y0,x1,y1 (virtual 1024x768 screen), +0xB8 four
   vertices {x, y, u, v} of the drawn quad. Scaling = moving these points of the bar and all its
   children (icon, text) towards a fixed anchor: the bar corner nearest to the screen corner. */
#define HUDMAXN 48
typedef struct { float* p; int kind; float base[8], last[8]; u8* item; float sb[2], sl[2]; int nchg; } HudPart;  /* item: text/icon item (quad at item+0x4C), sb/sl: text scale base/last */    /* kind 0: rect x0,y0,x1,y1; 1: quad 4x{x,y,u,v} */
typedef struct { u8* node; int ofs; int np; HudPart p[HUDMAXN]; float ax, ay, dx, dy, ax0, ay0; int changes, frames, logged; } HudNode;
static HudNode g_hud[NHUD];
static u8 g_fcTramp[16];
typedef u8* (__thiscall *PFN_FindChild)(void* node, const char* name);
static u8* __thiscall h_FindChild(void* node, const char* name) {
    u8* r = ((PFN_FindChild)(void*)g_fcTramp)(node, name);
    int i;
    if (r) {
        for (i = 0; i < NHUD; i++) if (g_hudNameAddr[i] && (u32)name == g_hudNameAddr[i] && g_hud[i].node != r) { g_hud[i].node = r; g_hud[i].ofs = -1; }
        if (name && !IsBadReadPtr(name, 10) && name[0] == 'p' && name[1] == 'o' && name[6] == 'p' && name[7] == '0' &&
            name[8] >= '1' && name[8] <= '3' && !name[9] && name[2] == 'w' && name[3] == 'e' && name[4] == 'r' && name[5] == 'u') {
            i = 4 + (name[8] - '1');
            if (g_hud[i].node != r) { g_hud[i].node = r; g_hud[i].ofs = -1; }
        }
    }
    return r;
}
static void hookFindChild(void) {
    static const u8 orig[5] = { 0x8B, 0x41, 0x14, 0x53, 0x55 };
    u8* f = (u8*)0x00518C70;
    u32 old, i;
    if (IsBadReadPtr(f, 5)) return;
    for (i = 0; i < 5; i++) if (f[i] != orig[i]) { logS("HUD: unexpected FindChild code - HUD scaling off"); return; }
    for (i = 0; i < 5; i++) g_fcTramp[i] = orig[i];
    g_fcTramp[5] = 0xE9; *(u32*)(g_fcTramp + 6) = (u32)(f + 5) - (u32)(g_fcTramp + 10);
    VirtualProtect(g_fcTramp, sizeof(g_fcTramp), 0x40, &old);
    VirtualProtect(f, 5, 0x40, &old);
    f[0] = 0xE9; *(u32*)(f + 1) = (u32)h_FindChild - (u32)(f + 5);
    VirtualProtect(f, 5, old, &old);
    logS("HUD: FindChild hook installed (0x518C70)");
}
static int fnear(float a, float b, float e) { float d = a - b; return d < e && d > -e; }
static int hudNodeOk(HudNode* h, int i) {
    const char* nm;
    if (!h->node || IsBadReadPtr(h->node, 0x400)) return 0;
    nm = (const char*)(h->node + 0x18);
    return s_ieq(nm, g_hudName[i]);
}
static int partIdx(int kind, int k) { return kind == 0 ? k : (k >> 1) * 4 + (k & 1); }   /* k-th coordinate (x,y,x,y..) */
static void addPart(HudNode* h, float* p, int kind) {
    HudPart* q;
    int k;
    for (k = 0; k < h->np; k++) if (h->p[k].p == p) return;
    { int i, j; for (i = 0; i < NHUD; i++) if (&g_hud[i] != h && g_hud[i].ofs >= 0 && g_hud[i].node) for (j = 0; j < g_hud[i].np; j++) if (g_hud[i].p[j].p == p) return; }
    if (h->np >= HUDMAXN) return;
    q = &h->p[h->np++];
    q->p = p; q->kind = kind;
    for (k = 0; k < 8; k++) q->base[k] = q->last[k] = (kind == 0 && k >= 4) ? 0 : p[partIdx(kind, k)];
    q->item = 0; q->nchg = 0;
    if (kind == 1) {                                    /* quad of an iconbar item? (item: +0x40 flags, +0x48 sprite, +0x4C quad, +0x9C/+0xA0 text scale) */
        u8* it = (u8*)p - 0x4C;
        if (!IsBadReadPtr(it, 0xAC)) {
            float* sc = (float*)(it + 0x9C);
            q->item = it;
            if ((*(u32*)(it + 0x40) & 2) && sc[0] > 0.05f && sc[0] < 50.0f && sc[1] > 0.05f && sc[1] < 50.0f) {
                q->sb[0] = q->sl[0] = sc[0]; q->sb[1] = q->sl[1] = sc[1];
            } else q->sb[0] = 0;
        }
    }
}
static int inBox(float x, float y, const float* b) { return x >= b[0] && x <= b[2] && y >= b[1] && y <= b[3]; }
static int isQuad(const float* v, const float* box) {    /* 4 vertices {x,y,u,v}, axis-aligned, UV 0..1, inside box */
    return inBox(v[0], v[1], box) && inBox(v[4], v[5], box) && inBox(v[8], v[9], box) && inBox(v[12], v[13], box) &&
        v[2] >= -0.01f && v[2] <= 1.01f && v[3] >= -0.01f && v[3] <= 1.01f && v[14] >= -0.01f && v[14] <= 1.01f && v[15] >= -0.01f && v[15] <= 1.01f &&
        fnear(v[1], v[5], 0.01f) && fnear(v[4], v[8], 0.01f) && fnear(v[9], v[13], 0.01f) && fnear(v[12], v[0], 0.01f) &&
        !fnear(v[0], v[4], 0.5f) && !fnear(v[1], v[9], 0.5f);
}
static void hudSetup(HudNode* h, int i) {
    char t[200], x[16];
    float* r = (float*)(h->node + 0x58), box[4];
    int o, nq = 0, nr = 0, k;
    h->np = 0;
    box[0] = r[0] - 120; box[1] = r[1] - 120; box[2] = r[2] + 120; box[3] = r[3] + 120;
    addPart(h, r, 0);                                   /* the bar itself (grey field) */
    if (isQuad((float*)(h->node + 0xB8), box)) addPart(h, (float*)(h->node + 0xB8), 1);
    {   /* wrh_iconbar items (icon, text/timer): array at +0x118, count at +0x11C, 0xAC bytes each, quad at +0x4C
           (layout loop 0x49145E) */
        u8* it = *(u8**)(h->node + 0x118);
        int cnt = *(int*)(h->node + 0x11C);                 /* qsort(items, [+0x11C], 0xAC) at 0x49141F; +0x148 belongs to another list */
        if (cnt > 0 && cnt <= 16 && (u32)it > 0x10000 && !IsBadReadPtr(it, (u32)cnt * 0xAC))
            for (o = 0; o < cnt; o++) addPart(h, (float*)(it + o * 0xAC + 0x4C), 1);   /* also inactive ones (power-ups get their place later) */
    }
    h->ax = (r[0] + r[2]) * 0.5f < 512.0f ? r[0] : r[2];
    h->ay = (r[1] + r[3]) * 0.5f < 384.0f ? r[1] : r[3];
    h->ax0 = h->ax; h->ay0 = h->ay; h->dx = h->dy = 0;
    h->ofs = 0; h->changes = 0; h->frames = 0;
    for (k = 0; k < h->np; k++) { if (h->p[k].kind) nq++; else nr++; }
    s_cpy(t, "HUD: "); s_cat(t, g_hudName[i]); s_cat(t, " node "); s_hex(x, (u32)h->node); s_cat(t, x);
    s_cat(t, ", quads "); s_dec(x, nq); s_cat(t, x); s_cat(t, ", rects "); s_dec(x, nr); s_cat(t, x);
    s_cat(t, ", anchor "); s_flt1(x, h->ax); s_cat(t, x); s_cat(t, "/"); s_flt1(x, h->ay); s_cat(t, x);
    logS(t);
    for (k = 0; k < h->np && k < 12; k++) {
        HudPart* q = &h->p[k];
        u32 a = (u32)q->p;
        s_cpy(t, "   "); s_cat(t, q->kind ? "Quad " : "Rect "); s_hex(x, a); s_cat(t, x);
        if (a >= (u32)h->node && a < (u32)h->node + 0x800) { s_cat(t, " (node+"); s_hex(x, a - (u32)h->node); s_cat(t, x + 6); s_cat(t, ")"); }
        s_cat(t, "  "); s_flt1(x, q->base[0]); s_cat(t, x); s_cat(t, "/"); s_flt1(x, q->base[1]); s_cat(t, x);
        s_cat(t, " - "); s_flt1(x, q->base[q->kind ? 4 : 2]); s_cat(t, x); s_cat(t, "/"); s_flt1(x, q->base[q->kind ? 5 : 3]); s_cat(t, x);
        if (q->item && q->sb[0] > 0) { s_cat(t, "  text, font size "); s_flt1(x, q->sb[0]); s_cat(t, x); }
        else if (q->item) s_cat(t, "  image");
        logS(t);
    }
}
static void partApply(HudNode* h, HudPart* q, float sc) {
    int n = q->kind ? 8 : 4, changed = 0, k;
    if (IsBadReadPtr(q->p, 64)) return;
    for (k = 0; k < n; k++) if (!fnear(q->p[partIdx(q->kind, k)], q->last[k], 0.01f)) changed = 1;
    if (changed) { h->changes++; q->nchg++; for (k = 0; k < n; k++) q->base[k] = q->p[partIdx(q->kind, k)]; }
    for (k = 0; k < n; k++) {
        float a = (k & 1) ? h->ay : h->ax;
        q->last[k] = a + (q->base[k] - a) * sc + ((k & 1) ? h->dy : h->dx);
        q->p[partIdx(q->kind, k)] = q->last[k];
    }
    if (q->item && q->sb[0] > 0) {                      /* text: the font size is scaleText * screen size, see 0x52973E */
        float* f = (float*)(q->item + 0x9C);
        for (k = 0; k < 2; k++) {
            if (!fnear(f[k], q->sl[k], 0.0001f)) q->sb[k] = f[k];
            q->sl[k] = q->sb[k] * sc; f[k] = q->sl[k];
        }
    }
}
/* HUD layout. Every bar is scaled about the top-left corner of its rect (+0x58, base values) and moved
   so that its scaled rect lands at a target position. Bars of one row form a chain: gap 14 units (as in
   the original) scaled with the mean factor of both neighbours, so smaller bars move together.
   Layouts: 0 classic (health+armor bottom left, ammo+money top right = original places),
            1 all four bottom left, 2 all four bottom centre, 3 health+armor bottom left, ammo+money bottom right.
   g_hudMarginX/Y: extra distance from the screen edges. Virtual screen 1024x768. */
#define HUD_L   25.0f
#define HUD_R   1009.3f
#define HUD_T   25.1f
#define HUD_B   728.5f
#define HUD_GAP 14.0f
static float hudS(int i) { return g_hudAdv ? g_hudScale[i] : g_hudAll; }
static int hudReady(int i) { HudNode* h = &g_hud[i]; return h->ofs >= 0 && h->node && h->np >= 1 && hudNodeOk(h, i); }
static void hudChain(const int* ord, int n, float x, int dir, float y, int bottom) {
    int k; float sPrev = 0;
    for (k = 0; k < n; k++) {
        int i = ord[k];
        HudNode* h = &g_hud[i];
        float* b = h->p[0].base, s = hudS(i), w = (b[2] - b[0]) * s, hg = (b[3] - b[1]) * s, nx, ny;
        if (k) x += (float)dir * HUD_GAP * (s + sPrev) * 0.5f;
        if (dir > 0) { nx = x; x += w; } else { x -= w; nx = x; }
        ny = bottom ? y - hg : y;
        h->ax = b[0]; h->ay = b[1]; h->dx = nx - b[0]; h->dy = ny - b[1];
        sPrev = s;
    }
}
/* keep the original arrangement of a group (power-up slots): row or column, chained from the bar nearest
   to the screen edge with the original gaps (scaled with the mean factor of both neighbours) */
static void hudChainOrig(const int* ord0, int n) {
    int ord[NHUD], k, j, horiz, fromLo, bottomEdge, rightEdge;
    float cx = 0, cy = 0, minx = 1e9f, maxx = -1e9f, miny = 1e9f, maxy = -1e9f, cur = 0, sPrev = 0, prevEnd = 0;
    if (n <= 0) return;
    for (k = 0; k < n; k++) {
        float* b = g_hud[ord0[k]].p[0].base, x = (b[0] + b[2]) * 0.5f, y = (b[1] + b[3]) * 0.5f;
        ord[k] = ord0[k]; cx += x; cy += y;
        if (x < minx) minx = x; if (x > maxx) maxx = x; if (y < miny) miny = y; if (y > maxy) maxy = y;
    }
    cx /= (float)n; cy /= (float)n;
    horiz = (maxx - minx) >= (maxy - miny);
    rightEdge = cx >= 512.0f; bottomEdge = cy >= 384.0f;
    fromLo = horiz ? !rightEdge : !bottomEdge;           /* chain starts at the low (left/top) side? */
    for (k = 1; k < n; k++) for (j = k; j > 0; j--) {      /* sort along the chain axis, edge side first */
        float* a = g_hud[ord[j - 1]].p[0].base; float* b = g_hud[ord[j]].p[0].base;
        float ka = horiz ? (fromLo ? a[0] : -a[2]) : (fromLo ? a[1] : -a[3]);
        float kb = horiz ? (fromLo ? b[0] : -b[2]) : (fromLo ? b[1] : -b[3]);
        if (kb < ka) { int t = ord[j]; ord[j] = ord[j - 1]; ord[j - 1] = t; } else break;
    }
    for (k = 0; k < n; k++) {
        HudNode* h = &g_hud[ord[k]];
        float* b = h->p[0].base, s = hudS(ord[k]), w = (b[2] - b[0]) * s, hg = (b[3] - b[1]) * s, nx, ny;
        float lo = horiz ? b[0] : b[1], hi = horiz ? b[2] : b[3], len = horiz ? w : hg, r = horiz ? g_hudMarginX : g_hudMarginY;
        if (k == 0) cur = fromLo ? lo + r : hi - r;
        else cur += (fromLo ? 1.0f : -1.0f) * (fromLo ? lo - prevEnd : prevEnd - hi) * (s + sPrev) * 0.5f;
        prevEnd = fromLo ? hi : lo;
        if (fromLo) { if (horiz) nx = cur; else ny = cur; cur += len; } else { cur -= len; if (horiz) nx = cur; else ny = cur; }
        if (horiz) ny = bottomEdge ? b[3] - g_hudMarginY - hg : b[1] + g_hudMarginY;
        else       nx = rightEdge ? b[2] - g_hudMarginX - w : b[0] + g_hudMarginX;
        h->ax = b[0]; h->ay = b[1]; h->dx = nx - b[0]; h->dy = ny - b[1];
        sPrev = s;
    }
}
static float rowWidth(const int* ord, int n) {
    float tw = 0, sp = 0; int i;
    for (i = 0; i < n; i++) { float* b = g_hud[ord[i]].p[0].base; float s = hudS(ord[i]); tw += (b[2] - b[0]) * s + (i ? HUD_GAP * (s + sp) * 0.5f : 0); sp = s; }
    return tw;
}
static float rowHeight(const int* ord, int n) {
    float m = 0; int i;
    for (i = 0; i < n; i++) { float* b = g_hud[ord[i]].p[0].base; float hh = (b[3] - b[1]) * hudS(ord[i]); if (hh > m) m = hh; }
    return m;
}
/* boss bar: classic = original place (centred bars stay centred, otherwise towards their screen edge),
   all other layouts = top centre */
static void hudBoss(int classic) {
    HudNode* h = &g_hud[7];
    float* b; float s, w, hg, cx, cy, nx, ny;
    if (!hudReady(7)) return;
    b = h->p[0].base; s = hudS(7); w = (b[2] - b[0]) * s; hg = (b[3] - b[1]) * s;
    cx = (b[0] + b[2]) * 0.5f; cy = (b[1] + b[3]) * 0.5f;
    if (!classic) { nx = 512.0f - w * 0.5f; ny = HUD_T + g_hudMarginY; }
    else {
        if (cx > 362.0f && cx < 662.0f) nx = cx - w * 0.5f;
        else if (cx < 512.0f) nx = b[0] + g_hudMarginX; else nx = b[2] - g_hudMarginX - w;
        ny = cy < 384.0f ? b[1] + g_hudMarginY : b[3] - g_hudMarginY - hg;
    }
    h->ax = b[0]; h->ay = b[1]; h->dx = nx - b[0]; h->dy = ny - b[1];
}
static void hudLayout(void) {
    static const int all[4] = { 0, 1, 2, 3 }, left[2] = { 0, 1 }, right[2] = { 2, 3 }, pu[3] = { 4, 5, 6 }, topRow[3] = { 2, 3, 7 };   /* health, armor, ammo, money, power-ups */
    int ord[NHUD], pord[3], n, np, i;
    float yb = HUD_B - g_hudMarginY, ypu;
    for (i = 0; i < NHUD; i++) { HudNode* h = &g_hud[i]; h->dx = h->dy = 0; }
    #define PICK(o, cnt_, src, cnt) do { int k_; cnt_ = 0; for (k_ = 0; k_ < (cnt); k_++) if (hudReady((src)[k_])) o[cnt_++] = (src)[k_]; } while (0)
    PICK(pord, np, pu, 3);
    switch (g_hudLayout) {
    default:
    case 0:
        PICK(ord, n, left, 2);  hudChain(ord, n, HUD_L + g_hudMarginX, 1, yb, 1);
        PICK(ord, n, topRow, 3); hudChainOrig(ord, n);   /* ammo, money, boss: top row from the right edge, original gaps */
        hudChainOrig(pord, np);                          /* power-ups: original arrangement */
        break;
    case 1:
        PICK(ord, n, all, 4);   hudChain(ord, n, HUD_L + g_hudMarginX, 1, yb, 1);
        ypu = yb - rowHeight(ord, n) - HUD_GAP * g_hudAll;
        hudChain(pord, np, HUD_L + g_hudMarginX, 1, ypu, 1);          /* power-ups in a row above */
        break;
    case 2:
        PICK(ord, n, all, 4);   hudChain(ord, n, 512.0f - rowWidth(ord, n) * 0.5f, 1, yb, 1);
        ypu = yb - rowHeight(ord, n) - HUD_GAP * g_hudAll;
        hudChain(pord, np, 512.0f - rowWidth(pord, np) * 0.5f, 1, ypu, 1);
        break;
    case 3:
        PICK(ord, n, left, 2);  hudChain(ord, n, HUD_L + g_hudMarginX, 1, yb, 1);
        ypu = yb - rowHeight(ord, n) - HUD_GAP * g_hudAll;
        hudChain(pord, np, HUD_L + g_hudMarginX, 1, ypu, 1);          /* power-ups above health/armor */
        PICK(ord, n, right, 2); hudChain(ord, n, HUD_R - g_hudMarginX, -1, yb, 1);
        break;
    }
    if (g_hudLayout != 0) hudBoss(0);
    #undef PICK
}
static void hudApply(void) {
    int i, j;
    for (i = 0; i < NHUD; i++) {
        HudNode* h = &g_hud[i];
        if (hudNodeOk(h, i) && h->ofs == -1) hudSetup(h, i);
    }
    hudLayout();
    for (i = 0; i < NHUD; i++) {
        HudNode* h = &g_hud[i];
        if (!hudNodeOk(h, i)) continue;
        if (h->ofs < 0) continue;
        h->frames++;
        for (j = 0; j < h->np; j++) partApply(h, &h->p[j], hudS(i));
        if (h->frames == 300 && !h->logged++) {
            char t[200], x[16];
            s_cpy(t, "HUD: "); s_cat(t, g_hudName[i]); s_cat(t, " - set again by the game in 300 frames:");
            for (j = 0; j < h->np && j < 12; j++) { s_cat(t, " "); s_dec(x, h->p[j].nchg); s_cat(t, x); }
            logS(t);
        }
    }
}
/* the iconbar draws each item (icon or text) with 0x5295C0 (thiscall item, 1 arg). Applying the item's
   geometry and text size right here makes it independent of when the game rewrites it during the frame. */
static u8 g_idTramp[16];
typedef void (__thiscall *PFN_ItemDraw)(void* item, u32 a);
/* v0.24: who owns a drawn item. 0x5295C0 has exactly three callers:
   0x51A650 (ret 0x51A655): a UI window draws its own item at window+0x40,
   0x529FBA (ret 0x529FBF): the composite item of a tree node (node+0x6C, only caller 0x528B56 = node draw),
   0x529FE0 (ret 0x529FE5): the sub-items of that composite (array +0xAC, count +0xB0), right after it.
   Tree nodes: parent +0x08, prev +0x0C, next +0x10, first child +0x14 (unlink 0x51A154), name inline +0x18. */
#define TXC_OTHER 0
#define TXC_SUB   1
#define TXC_MENU  2
#define TXC_HUD   3
static u8* g_compNode;
/* v0.25: bottom edge (virtual y) of all subtitle/message lines drawn in the last frame = anchor for scaling,
   so the block keeps its lower edge and grows upwards; collected per frame, swapped at the present */
static float g_subBotCur, g_subBotPrev;
static int nameIs(const u8* n, const char* t) { int i = 0; while (t[i]) { if (n[i] != (u8)t[i]) return 0; i++; } return n[i] == 0; }
static int nameStarts(const u8* n, const char* t) { int i = 0; while (t[i]) { if (n[i] != (u8)t[i]) return 0; i++; } return 1; }
static int txtClassify(u8* node, u8** msgNode) {
    int d, hud = 0;
    u8* n = node;
    *msgNode = NULL;
    if (nameStarts(node + 0x18, "con_msg")) { /* parent is hud_messages */ u8* p = *(u8**)(node + 0x08); if ((u32)p > 0x10000) *msgNode = p; return TXC_SUB; }
    for (d = 0; d < 16 && (u32)n > 0x10000; d++) {
        const u8* nm = n + 0x18;
        if (nameIs(nm, "hud_messages")) { *msgNode = n; return TXC_SUB; }
        if (nm[0] == 'h' && nm[1] == 'u' && nm[2] == 'd') hud = 1;
        n = *(u8**)(n + 0x08);
    }
    return hud ? TXC_HUD : TXC_MENU;
}
/* log of the text nodes seen (first 120 distinct names), so the user's log shows which node a text belongs to */
static u8* g_txtSeenPtr[256];
static int g_txtSeenN, g_txtLogN;
static char g_txtLogName[120][24];
static void txtLog(u8* node, int cat, u32 ret) {
    int i;
    char t[160];
    for (i = 0; i < g_txtSeenN; i++) if (g_txtSeenPtr[i] == node) return;
    if (g_txtSeenN < 256) g_txtSeenPtr[g_txtSeenN++] = node; else return;
    if (g_txtLogN >= 120) return;
    { char nm[24]; int k; for (k = 0; k < 23 && node[0x18 + k] >= 32 && node[0x18 + k] < 127; k++) nm[k] = (char)node[0x18 + k]; nm[k] = 0;
      for (i = 0; i < g_txtLogN; i++) if (s_ieq(g_txtLogName[i], nm)) return;
      s_cpy(g_txtLogName[g_txtLogN++], nm);
      s_cpy(t, "Text: ");
      s_cat(t, cat == TXC_SUB ? "[subtitle] " : cat == TXC_MENU ? "[menu] " : cat == TXC_HUD ? "[HUD] " : "[?] ");
      s_cat(t, nm[0] ? nm : "(no name)");
      { u8* p = *(u8**)(node + 0x08); int d;
        for (d = 0; d < 6 && (u32)p > 0x10000; d++) { char pn[24]; for (k = 0; k < 23 && p[0x18 + k] >= 32 && p[0x18 + k] < 127; k++) pn[k] = (char)p[0x18 + k]; pn[k] = 0; s_cat(t, " < "); s_cat(t, pn); p = *(u8**)(p + 0x08); } }
      if (ret == 0x0051A655) s_cat(t, "  (window)");
      logS(t); }
}
/* v0.30: the game's menus mix 3D panels with 2D parts. The 3D panels are drawn with the UI camera (UI object
   [0x994568] +0x110, original H 80 / V 64.4 deg, looks at the 1024x768 plane from the front) and shrink when the
   menu FOV grows; texts, 2D images, click areas (node +0x58) and the cursor stay in fixed 1024x768 units.
   So every 2D part of a menu is drawn scaled about the screen centre by the same factor as the 3D scene.
   The game keeps its own coordinates (clicks are tested there); the cursor is drawn with the same factor. */
#define ADDR_UI_P 0x00994568u
static int  g_menuXf;                     /* a scaled menu was drawn in this frame -> scale the cursor too */
static float camRealH(u8* cam);           /* real horizontal FOV used by the projection */
static int menuUiScale(float* kx, float* ky) {
    static int logged;
    u8* ui; u8* cam;
    float h, v;
    if (!inMenu()) return 0;
    ui = *(u8**)ADDR_UI_P;
    if ((u32)ui < 0x10000) return 0;
    cam = *(u8**)(ui + 0x110);
    if ((u32)cam < 0x10000 || cam != *(u8**)ADDR_CAMERA_P) return 0;
    h = camRealH(cam); v = *(float*)(cam + 0x150);
    if (!(h > 10.0f && h < 175.0f && v > 10.0f && v < 175.0f)) return 0;
    *kx = 0.8390996f / f_tan(h * 0.5f * DEG2RAD);              /* tan(80 / 2) */
    *ky = 0.8390996f * 0.75f / f_tan(v * 0.5f * DEG2RAD);
    if (*kx > 0.995f && *kx < 1.005f && *ky > 0.995f && *ky < 1.005f) return 0;
    if (!logged++) { char t[96], n[16]; s_cpy(t, "Menu: 2D parts follow the menu FOV, x "); s_flt(n, *kx); s_cat(t, n); s_cat(t, ", y "); s_flt(n, *ky); s_cat(t, n); logS(t); }
    return 1;
}
/* frame = child of ui_top; loading/splash/comics are full-screen 2D pictures and stay as they are */
static int menuFrameScales(u8* node) {
    int d;
    for (d = 0; d < 16 && (u32)node > 0x10000; d++) {
        u8* p = *(u8**)(node + 0x08);
        if ((u32)p > 0x10000 && nameIs(p + 0x18, "ui_top")) {
            const u8* nm = node + 0x18;
            return !(nameIs(nm, "loading_frame") || nameIs(nm, "splash_frame") || nameIs(nm, "comics_frame") || nameStarts(nm, "hud"));
        }
        node = p;
    }
    return 0;
}
static void drawMenuItem(void* item, u32 a, float sc, float kx, float ky) {
    u8* it = (u8*)item;
    float* f = (float*)(it + 0x9C), *q = (float*)(it + 0x4C);
    float s0 = f[0], s1 = f[1], qs[16];
    int j;
    for (j = 0; j < 16; j++) qs[j] = q[j];
    f[0] = s0 * sc * kx; f[1] = s1 * sc * ky;
    for (j = 0; j < 4; j++) { q[j * 4] = 512.0f + (qs[j * 4] - 512.0f) * kx; q[j * 4 + 1] = 384.0f + (qs[j * 4 + 1] - 384.0f) * ky; }
    ((PFN_ItemDraw)(void*)g_idTramp)(item, a);
    for (j = 0; j < 16; j++) q[j] = qs[j];
    f[0] = s0; f[1] = s1;
}
static void __thiscall h_ItemDraw(void* item, u32 a) {
    int i, j, hudPart = 0;
    u8* it = (u8*)item;
    u32 ret = (u32)__builtin_return_address(0);
    u8* node = NULL;
    for (i = 0; i < NHUD; i++) {
        HudNode* h = &g_hud[i];
        if (h->ofs < 0 || !h->node) continue;
        for (j = 0; j < h->np; j++) if (h->p[j].item == it) { partApply(h, &h->p[j], hudS(i)); hudPart = 1; }
    }
    if (ret == 0x00529FBF) { node = it - 0x6C; g_compNode = node; }
    else if (ret == 0x00529FE5) node = g_compNode;
    if (photoOn()) {                                       /* photo mode: no HUD, and never the messages (the game writes "paused") */
        u8* msg = NULL;
        if (g_phHud || (node && txtClassify(node, &msg) == TXC_SUB)) return;
    } else if (g_phMsgT != 0) {
        u8* msg = NULL;
        if (qpcNowD() >= g_phMsgT) g_phMsgT = 0;
        else if (node && txtClassify(node, &msg) == TXC_SUB) return;
    }
    if (!hudPart && inMenu()) {                            /* v0.30: 2D parts of the menus + cursor */
        u32 fl = *(u32*)(it + 0x40);
        float kx, ky;
        u8* msg = NULL;
        if (((fl & 1) ? (fl & 2) : !(fl & 4)) && menuUiScale(&kx, &ky)) {
            if (ret == 0x0051A655) {                       /* cursor: drawn last, after the whole tree */
                int xf = g_menuXf;
                g_menuXf = 0;
                if (xf) { drawMenuItem(item, a, 1.0f, kx, ky); return; }
            } else if (node && txtClassify(node, &msg) == TXC_MENU && menuFrameScales(node)) {
                g_menuXf = 1;
                if ((fl & 2) && g_txtSeenN < 256) txtLog(node, TXC_MENU, ret);
                drawMenuItem(item, a, g_txtMenu, kx, ky);
                return;
            }
        }
    }
    if (!hudPart && (*(u32*)(it + 0x40) & 2)) {
        int cat = TXC_OTHER;
        u8* msg = NULL;
        if (node) cat = txtClassify(node, &msg);
        else if (ret == 0x0051A655) cat = *(u32*)(it - 0x40) == 0x00603F28u ? TXC_HUD : TXC_MENU;   /* window's own item; 0x603F28 = HUD window (ctor 0x48B6F0) */
        if (node && g_txtSeenN < 256) txtLog(node, cat, ret);
        if ((cat == TXC_SUB && (g_txtSub != 1.0f || g_txtSubX != 0.0f || g_txtSubY != 0.0f)) || (cat == TXC_MENU && g_txtMenu != 1.0f)) {
            float* f = (float*)(it + 0x9C), *q = (float*)(it + 0x4C);
            float s0 = f[0], s1 = f[1], qs[16];
            float sc = cat == TXC_SUB ? g_txtSub : g_txtMenu;
            f[0] = s0 * sc; f[1] = s1 * sc;
            if (cat == TXC_SUB) {
                float ay, lb;
                for (j = 0; j < 16; j++) qs[j] = q[j];
                lb = qs[1]; for (j = 1; j < 4; j++) if (qs[j * 4 + 1] > lb) lb = qs[j * 4 + 1];   /* bottom of this line */
                if (lb > g_subBotCur) g_subBotCur = lb;
                ay = g_subBotPrev > lb ? g_subBotPrev : lb;
                for (j = 0; j < 4; j++) { q[j * 4] = qs[j * 4] + g_txtSubX; q[j * 4 + 1] = ay + (qs[j * 4 + 1] - ay) * sc + g_txtSubY; }
                ((PFN_ItemDraw)(void*)g_idTramp)(item, a);
                for (j = 0; j < 16; j++) q[j] = qs[j];
            } else ((PFN_ItemDraw)(void*)g_idTramp)(item, a);
            f[0] = s0; f[1] = s1;
            return;
        }
    }
    ((PFN_ItemDraw)(void*)g_idTramp)(item, a);
}
static void hookItemDraw(void) {
    static const u8 orig[6] = { 0x83, 0xEC, 0x18, 0x56, 0x8B, 0xF1 };
    u8* f = (u8*)0x005295C0;
    u32 old, i;
    if (IsBadReadPtr(f, 6)) return;
    for (i = 0; i < 6; i++) if (f[i] != orig[i]) { logS("HUD: unexpected item draw code - text scaling only at present"); return; }
    for (i = 0; i < 6; i++) g_idTramp[i] = orig[i];
    g_idTramp[6] = 0xE9; *(u32*)(g_idTramp + 7) = (u32)(f + 6) - (u32)(g_idTramp + 11);
    VirtualProtect(g_idTramp, sizeof(g_idTramp), 0x40, &old);
    VirtualProtect(f, 6, 0x40, &old);
    f[0] = 0xE9; *(u32*)(f + 1) = (u32)h_ItemDraw - (u32)(f + 5); f[5] = 0x90;
    VirtualProtect(f, 6, old, &old);
    logS("HUD: item draw hook installed (0x5295C0)");
}
static void hudSave(int i) {
    char v[16];
    s_flt(v, g_hudScale[i]);
    WritePrivateProfileStringA("Graphics", g_hudKey[i], v, g_iniPath);
}
static void hudSaveLayout(void) {
    char v[16];
    s_dec(v, g_hudLayout); WritePrivateProfileStringA("Graphics", "HUDLayout", v, g_iniPath);
    s_dec(v, (int)g_hudMarginX); WritePrivateProfileStringA("Graphics", "HUDMarginX", v, g_iniPath);
    s_dec(v, (int)g_hudMarginY); WritePrivateProfileStringA("Graphics", "HUDMarginY", v, g_iniPath);
    s_flt(v, g_hudAll); WritePrivateProfileStringA("Graphics", "HUDAll", v, g_iniPath);
}
static void langToggle(void) {
    g_lang ^= 1; g_ovRefresh = 1;
    WritePrivateProfileStringA("Graphics", "Language", g_lang ? "de" : "en", g_iniPath);
}
static void infoToggle(void) {
    g_vram ^= 1;
    WritePrivateProfileStringA("Graphics", "InfoLine", g_vram ? "1" : "0", g_iniPath);
}
static void perfSave(void) {
    WritePrivateProfileStringA("Graphics", "FrameGraph", g_perfKey[g_perf], g_iniPath);
    WritePrivateProfileStringA("Graphics", "FrameGraphPos", g_perfPosKey[g_perfPos], g_iniPath);
    WritePrivateProfileStringA("Graphics", "FrameGraphSize", g_perfBig ? "large" : "small", g_iniPath);
}
static void perfReset(void);
static void txtSave(void) {
    char v[16];
    s_flt(v, g_txtSub);  WritePrivateProfileStringA("Graphics", "TextSubtitles", v, g_iniPath);
    s_flt(v, g_txtMenu); WritePrivateProfileStringA("Graphics", "TextMenu", v, g_iniPath);
    s_dec(v, (int)g_txtSubX); WritePrivateProfileStringA("Graphics", "TextSubtitlesX", v, g_iniPath);
    s_dec(v, (int)g_txtSubY); WritePrivateProfileStringA("Graphics", "TextSubtitlesY", v, g_iniPath);
}
static void picSave(void) {                                 /* v0.34: texture filter, brightness */
    char v[16];
    if (g_aniso) s_dec(v, g_anisoSteps[g_aniso]); else s_cpy(v, "off");
    WritePrivateProfileStringA("Graphics", "Anisotropy", v, g_iniPath);
    s_flt2(v, g_gamma); WritePrivateProfileStringA("Graphics", "Gamma", v, g_iniPath);
}
static void crossSave(void) {
    char v[16];
    WritePrivateProfileStringA("Graphics", "Crosshair", g_crossKey[g_cross], g_iniPath);
    s_dec(v, (int)(g_crSize + 0.5f)); WritePrivateProfileStringA("Graphics", "CrosshairSize", v, g_iniPath);
    s_dec(v, (int)(g_crThick + 0.5f)); WritePrivateProfileStringA("Graphics", "CrosshairThickness", v, g_iniPath);
    s_dec(v, (int)(g_crGap + 0.5f)); WritePrivateProfileStringA("Graphics", "CrosshairGap", v, g_iniPath);
    WritePrivateProfileStringA("Graphics", "CrosshairColor", g_crColKey[g_crCol], g_iniPath);
    s_dec(v, (int)(g_crOpac + 0.5f)); WritePrivateProfileStringA("Graphics", "CrosshairOpacity", v, g_iniPath);
    WritePrivateProfileStringA("Graphics", "CrosshairOutline", g_crOutline ? "1" : "0", g_iniPath);
}
static void photoSave(void) {
    char v[16];
    WritePrivateProfileStringA("Graphics", "PhotoHideWeapon", g_phWeapon ? "1" : "0", g_iniPath);
    WritePrivateProfileStringA("Graphics", "PhotoHideHUD", g_phHud ? "1" : "0", g_iniPath);
    WritePrivateProfileStringA("Graphics", "PhotoHelp", g_phHelp ? "1" : "0", g_iniPath);
    s_dec(v, (int)(g_phSpeed + 0.5f)); WritePrivateProfileStringA("Graphics", "PhotoSpeed", v, g_iniPath);
    s_flt2(v, g_phMouse); WritePrivateProfileStringA("Graphics", "PhotoMouse", v, g_iniPath);
}

/* ================================================================ */
/* Overlay + F6 menu (v0.12)
   Drawing follows the trainer's lesson (v1.5/v1.6): no GDI on the game's back buffer and no per-frame
   uploads. Text is drawn as textured quads from a font atlas (built once with GDI, kept as a plain
   video-memory texture - not D3D-managed, which broke on alt-tab in the trainer), panels and sliders
   as untextured triangles, all in one BeginScene/EndScene on the game's own D3D device.
   The device is read from the game ([0x656218]+0x77C, used at 0x4BF7AD for SetTransform) instead of
   hooking Direct3D, so the trainer's D3D hooks are never touched (two mods re-patching the same
   vtable slots would call each other forever). v0.34: only the texture filter hooks the device, in slots the
   trainer does not use. */
#define ADDR_RENDERER_P   0x00656218u      /* -> renderer, +0x77C = IDirect3DDevice7 */
typedef struct { float x, y, z, rhw; u32 c; } Vtx;
typedef struct { float x, y, z, rhw; u32 c; float u, v; } TVtx;
#define MAXBV 8192
#define MAXQV 18000
static Vtx  g_bv[MAXBV]; static int g_nbv;     /* panels, slider bars, crosshair (triangle list) */
static TVtx g_qv[MAXQV]; static int g_nqv;     /* text quads */
static Vtx  g_cv[64];    static int g_ncv;     /* mouse cursor */
static void* g_fontTex; static void* g_fontDD; static int g_fontFail;
static int   g_cw = 8, g_cwBig = 9, g_bigText;   /* character cell width in px (info line / menu font); g_bigText: qText uses the menu font */
static int   g_bigPx, g_bigWant = 17, g_bigCell = 21;
static void* g_fontBig;
static char  g_info1[128], g_info2[128];        /* info line; g_info1 is also the status line of the menu */
static int   g_surfW = 1920, g_surfH = 1080;

typedef HRESULT (WINAPI *PFN_Lock)(void*, void*, void*, u32, void*);
typedef HRESULT (WINAPI *PFN_Unlock)(void*, void*);
typedef HRESULT (WINAPI *PFN_Dev0)(void*);
typedef HRESULT (WINAPI *PFN_Dev1)(void*, void*);                    /* GetCaps, GetViewport, SetViewport */
typedef HRESULT (WINAPI *PFN_GetRS)(void*, u32, u32*);
typedef HRESULT (WINAPI *PFN_SetRS)(void*, u32, u32);
typedef HRESULT (WINAPI *PFN_DrawPrim)(void*, u32, u32, void*, u32, u32);
typedef HRESULT (WINAPI *PFN_GetTex)(void*, u32, void**);
typedef HRESULT (WINAPI *PFN_SetTex)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_GetTSS)(void*, u32, u32, u32*);
typedef HRESULT (WINAPI *PFN_SetTSS)(void*, u32, u32, u32);
typedef HRESULT (WINAPI *PFN_GetSurfDesc)(void*, void*);
typedef HRESULT (WINAPI *PFN_IsLost)(void*);

/* ---------------- screenshots (v0.33) ----------------
   The back buffer is copied on the game's thread (h_BltFast), PNG packing runs in an own thread so the game does not stop.
   g_shotReq: 1 = as on screen (copied after the trainer has drawn too), 2 = game picture only (copied before any overlay;
   brightness and own crosshair are already in it) */
static int   g_shotReq, g_shotW, g_shotH, g_shotRc;
static volatile int g_shotState;          /* 0 idle, 1 saving, 2 saved, 3 failed */
static u8*   g_shotBuf;
static char  g_shotDir[300], g_shotName[48], g_note[96];
static u16   g_shotPathW[360];
static u32   g_noteT;
static int   g_noteBad;
static int noteOn(void) { return g_note[0] && GetTickCount() - g_noteT < 4000 && g_shotReq != 1; }     /* never part of a screenshot */
static void noteSet(const char* s, int bad) { s_cpy(g_note, s); g_noteBad = bad; g_noteT = GetTickCount(); }
static void shotNote(int ok, int code) {
    char t[420], n[16];
    s_cpy(t, ok ? "Screenshot saved: " : "Screenshot failed, code "); s_dec(n, code); s_cat(t, ok ? g_shotDir : n);
    if (ok) { s_cat(t, "\\"); s_cat(t, g_shotName); }
    logS(t);
    s_cpy(g_note, ok ? TR("Gespeichert: screenshots\\", "Saved: screenshots\\") : TR("Screenshot fehlgeschlagen, siehe wrgfx_log.txt", "Screenshot failed, see wrgfx_log.txt"));
    if (ok) s_cat(g_note, g_shotName);
    g_noteBad = !ok; g_noteT = GetTickCount();
}
static u32 WINAPI shotThread(void* arg) {
    typedef int (WINAPI *PFN_Start)(u32*, u32*, void*);
    typedef void (WINAPI *PFN_Stop)(u32);
    typedef int (WINAPI *PFN_FromScan)(int, int, int, int, u8*, void**);
    typedef int (WINAPI *PFN_Save)(void*, const u16*, const u32*, void*);
    typedef int (WINAPI *PFN_Dispose)(void*);
    static const u32 png[4] = { 0x557CF406, 0x11D31A04, 0x0000739A, 0x2EF31EF8 };      /* encoder {557CF406-1A04-11D3-9A73-0000F81EF32E} */
    void *lib = LoadLibraryA("gdiplus.dll"), *bmp = NULL;
    PFN_Start    start = lib ? (PFN_Start)GetProcAddress(lib, "GdiplusStartup") : NULL;
    PFN_Stop     stop  = lib ? (PFN_Stop)GetProcAddress(lib, "GdiplusShutdown") : NULL;
    PFN_FromScan from  = lib ? (PFN_FromScan)GetProcAddress(lib, "GdipCreateBitmapFromScan0") : NULL;
    PFN_Save     save  = lib ? (PFN_Save)GetProcAddress(lib, "GdipSaveImageToFile") : NULL;
    PFN_Dispose  disp  = lib ? (PFN_Dispose)GetProcAddress(lib, "GdipDisposeImage") : NULL;
    u32 tok = 0, in[4] = { 1, 0, 0, 0 };
    int x, y, w = g_shotW, h = g_shotH, st = (w * 3 + 3) & ~3, rc = 100;
    (void)arg;
    for (y = 0; y < h; y++) {                              /* 32 -> 24 bit in place, the alpha byte is not picture data */
        const u8* s = g_shotBuf + y * w * 4; u8* o = g_shotBuf + y * st;
        for (x = 0; x < w; x++, s += 4, o += 3) { u8 b = s[0], g = s[1], r = s[2]; o[0] = b; o[1] = g; o[2] = r; }
    }
    if (start && stop && from && save && disp && (rc = start(&tok, in, NULL)) == 0) {
        rc = from(w, h, st, 0x00021808 /*24bppRGB*/, g_shotBuf, &bmp);
        if (!rc) { rc = save(bmp, g_shotPathW, png, NULL); disp(bmp); }
        stop(tok);
    }
    VirtualFree(g_shotBuf, 0, 0x8000);
    g_shotRc = rc; g_shotState = rc ? 3 : 2;
    return 0;
}
static u32 chan8(u32 v, u32 mask) {        /* one colour channel of a 16 bit pixel as 0..255 */
    if (!mask) return 0;
    v &= mask;
    while (!(mask & 1)) { mask >>= 1; v >>= 1; }
    return v * 255 / mask;
}
static void shotPath(void) {               /* <game>\screenshots\willrock_<date>_<time>[_n].png */
    char p[360], n[16];
    u16 st[8];
    int i, k;
    if (!g_shotDir[0]) {
        GetModuleFileNameA(NULL, g_shotDir, 260);
        for (k = 0; k < 2; k++) {          /* off with "WillRock.exe", then with "bin" */
            for (i = s_len(g_shotDir); i > 0 && g_shotDir[i] != '\\'; i--) {}
            if (k == 0 || s_ieq(g_shotDir + i, "\\bin")) g_shotDir[i] = 0;
        }
        s_cat(g_shotDir, "\\screenshots");
    }
    CreateDirectoryA(g_shotDir, NULL);
    GetLocalTime(st);
    s_cpy(g_shotName, "willrock_"); s_dec(n, st[0]); s_cat(g_shotName, n);
    for (i = 1; i < 7; i++) {
        if (i == 2) continue;              /* day of the week */
        s_cat(g_shotName, i == 4 ? "_" : i < 4 ? "-" : "");
        n[0] = (char)('0' + st[i] / 10); n[1] = (char)('0' + st[i] % 10); n[2] = 0; s_cat(g_shotName, n);
    }
    k = s_len(g_shotName);
    for (i = 1; i < 100; i++) {
        g_shotName[k] = 0;
        if (i > 1) { s_dec(n, i); s_cat(g_shotName, "_"); s_cat(g_shotName, n); }
        s_cat(g_shotName, ".png");
        s_cpy(p, g_shotDir); s_cat(p, "\\"); s_cat(p, g_shotName);
        if (GetFileAttributesA(p) == 0xFFFFFFFFu) break;
    }
    MultiByteToWideChar(0, 0, p, -1, g_shotPathW, 360);
}
static void shotTake(void* surf) {
    u32 d[31], x, y, w, h, *o;
    void** vt = *(void***)surf;
    int hr;
    HANDLE th;
    if (g_shotState) return;               /* still saving the last one: taken as soon as that is done */
    g_shotReq = 0;
    memset(d, 0, sizeof(d)); d[0] = 124;
    hr = ((PFN_Lock)vt[25])(surf, NULL, d, 0x11 /*WAIT|READONLY*/, NULL);
    if (hr) { shotNote(0, hr); return; }
    h = d[2]; w = d[3];
    o = w && h && ((d[21] == 32 && d[22] == 0xFF0000 && d[24] == 0xFF) || d[21] == 16) ? VirtualAlloc(NULL, w * h * 4, 0x3000, 4) : NULL;
    if (o) for (y = 0; y < h; y++) {
        const u8* s = (const u8*)d[9] + y * d[4];
        if (d[21] == 32) { void* di = o + y * w; u32 n = w; __asm__ volatile("cld; rep movsl" : "+S"(s), "+D"(di), "+c"(n) : : "memory", "cc"); }
        else for (x = 0; x < w; x++) { u32 v = ((const u16*)s)[x]; o[y * w + x] = chan8(v, d[22]) << 16 | chan8(v, d[23]) << 8 | chan8(v, d[24]); }
    }
    ((PFN_Unlock)vt[32])(surf, NULL);
    if (!o) { shotNote(0, 101); return; }
    g_shotBuf = (u8*)o; g_shotW = (int)w; g_shotH = (int)h;
    shotPath();
    g_shotState = 1;
    th = CreateThread(NULL, 0, (void*)shotThread, NULL, 0, NULL);
    if (th) { CloseHandle(th); return; }
    VirtualFree(o, 0, 0x8000); g_shotState = 0; shotNote(0, 102);
}
static void shotTick(void) {               /* result of the thread: log + message on the game's thread */
    if (g_shotState < 2) return;
    shotNote(g_shotState == 2, g_shotRc);
    g_shotState = 0;
}

static void* gameDevice(void) {
    u8* r;
    void* dev;
    if (IsBadReadPtr((void*)ADDR_RENDERER_P, 4) || !(r = *(u8**)ADDR_RENDERER_P) || IsBadReadPtr(r + 0x77C, 4)) return NULL;
    dev = *(void**)(r + 0x77C);
    if (!dev || IsBadReadPtr(dev, 4) || IsBadReadPtr(*(void**)dev, 40 * 4)) return NULL;
    return dev;
}

static void* makeSysSurface(int w, int h) {
    u32 d[31];
    void* s = NULL;
    memset(d, 0, sizeof(d));
    d[0] = 124; d[1] = 0x1 | 0x2 | 0x4; d[2] = (u32)h; d[3] = (u32)w;
    d[26] = 0x40 | 0x800;                               /* OFFSCREENPLAIN | SYSTEMMEMORY */
    if (!g_dd || !o_CreateSurface || o_CreateSurface(g_dd, d, &s, NULL) != 0) return NULL;
    return s;
}

/* menu size (like the trainer): font height in px, always small enough for the whole panel */
#define MENU_COLS 94           /* text columns of the panel */
#define MENU_BODY 24           /* lines of the page area */
#define MENU_ROWS (MENU_BODY + 4)      /* + title, status, help, keys */
static int menuPx(void) {
    int pct = g_menuSizes[g_menuSize], px;
    if (!pct) {
        pct = g_surfW * 9 / 16 < g_surfH ? g_surfW * 9 / 16 : g_surfH;
        pct /= 10;
        if (pct < 100) pct = 100;
        if (pct > 200) pct = 200;
    }
    px = (17 * pct + 50) / 100;
    while (px > 8 && (MENU_ROWS * (px + px / 8) + px + 2 * (px * 2 / 3) > g_surfH || MENU_COLS * px * 56 / 100 + 2 * (px * 2 / 3) > g_surfW)) px--;
    g_menuPct = (px * 100 + 8) / 17;
    return px;
}

/* font atlas 1024x512, ASCII 32..127, white with alpha: normal font (info line) 16x6 cells of 20x20 px at (0,0),
 * menu font (g_bigPx high, smoothed) 16x6 cells of g_bigCell px at (0,128). The 15 px font is 18 px high: with 16 px
 * cells (up to v0.28) g/p/y/_ were cut off and showed up as dashes above the letters of the next atlas row */
#define ATLAS_W 1024
#define ATLAS_H 512
#define SMALL_CELL 20
static void atlasText(void* dc) {
    int i, sz[2];
    char ch[2];
    void* old;
    if (!g_vramFont) g_vramFont = CreateFontA(-15, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 3, 0x31, "Consolas");
    if (g_fontBig && g_bigPx != g_bigWant) { DeleteObject(g_fontBig); g_fontBig = NULL; }
    g_bigPx = g_bigWant; g_bigCell = g_bigPx * 6 / 5 + 1;                    /* up to 34 px: 41 px cells */
    if (!g_fontBig) g_fontBig = CreateFontA(-g_bigPx, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 4 /*ANTIALIASED*/, 0x31, "Consolas");
    old = SelectObject(dc, g_vramFont);
    SetBkMode(dc, 1);
    SetTextColor(dc, 0x00FFFFFF);
    sz[0] = sz[1] = 0;
    GetTextExtentPoint32A(dc, "M", 1, sz);
    if (sz[0] >= 4 && sz[0] <= 16) g_cw = sz[0];
    ch[1] = 0;
    for (i = 32; i < 128; i++) { ch[0] = (char)i; TextOutA(dc, ((i - 32) % 16) * SMALL_CELL, ((i - 32) / 16) * SMALL_CELL, ch, 1); }
    if (g_fontBig) {
        SelectObject(dc, g_fontBig);
        sz[0] = sz[1] = 0;
        GetTextExtentPoint32A(dc, "M", 1, sz);
        if (sz[0] >= 4 && sz[0] <= g_bigCell) g_cwBig = sz[0];
        for (i = 32; i < 128; i++) { ch[0] = (char)i; TextOutA(dc, ((i - 32) % 16) * g_bigCell, 128 + ((i - 32) / 16) * g_bigCell, ch, 1); }
    }
    SelectObject(dc, old);
}
static void buildFont(void) {
    void* tmp; void* dc = NULL; u32 d[31], t[31], fx[25], r[4];
    int i, x, y, bpp, pitch, tpitch, tbpp;
    u8* src; u8* dst;
    if (g_fontTex && g_fontDD == g_dd && (g_bigPx != g_bigWant || ((PFN_IsLost)(*(void***)g_fontTex)[24])(g_fontTex) != 0)) {
        ((PFN_Rel)(*(void***)g_fontTex)[2])(g_fontTex);       /* same DirectDraw object: safe to release */
        g_fontTex = NULL;
    }
    if (g_fontFail || (g_fontTex && g_fontDD == g_dd) || !g_dd) return;
    g_fontTex = NULL;                                     /* older DirectDraw object: never touch it */
    tmp = makeSysSurface(ATLAS_W, ATLAS_H);
    if (!tmp) { g_fontFail = 1; logS("Overlay: could not create the font surface"); return; }
    memset(fx, 0, sizeof(fx)); fx[0] = 100; fx[20] = 0;
    r[0] = 0; r[1] = 0; r[2] = ATLAS_W; r[3] = ATLAS_H;
    o_Blt(tmp, (int*)r, NULL, NULL, 0x400 | 0x1000000, fx);
    if (((PFN_GetDC)(*(void***)tmp)[17])(tmp, &dc) == 0 && dc) {
        atlasText(dc);
        ((PFN_ReleaseDC)(*(void***)tmp)[26])(tmp, dc);
    } else {                                              /* no text yet: try again next frame, give up after a while */
        static int tries;
        ((PFN_Rel)(*(void***)tmp)[2])(tmp);
        if (++tries > 20) { g_fontFail = 1; logS("Overlay: no device context for the font surface"); }
        return;
    }
    for (i = 0; i < 2 && !g_fontTex; i++) {
        memset(t, 0, sizeof(t));
        t[0] = 124; t[1] = 0x1 | 0x2 | 0x4 | 0x1000;      /* CAPS|HEIGHT|WIDTH|PIXELFORMAT */
        t[2] = ATLAS_H; t[3] = ATLAS_W;
        t[18] = 32; t[19] = 0x40 | 0x1;                    /* DDPF_RGB | DDPF_ALPHAPIXELS */
        if (i == 0) { t[21] = 32; t[22] = 0xFF0000; t[23] = 0xFF00; t[24] = 0xFF; t[25] = 0xFF000000; }
        else        { t[21] = 16; t[22] = 0x0F00;   t[23] = 0x00F0; t[24] = 0x0F; t[25] = 0xF000; }
        t[26] = 0x1000 | 0x4000;                           /* TEXTURE | VIDEOMEMORY */
        if (o_CreateSurface(g_dd, t, &g_fontTex, NULL) != 0) g_fontTex = NULL;
    }
    if (!g_fontTex) { ((PFN_Rel)(*(void***)tmp)[2])(tmp); g_fontFail = 1; logS("Overlay: could not create the font texture - GDI fallback"); return; }
    memset(d, 0, sizeof(d)); memset(t, 0, sizeof(t));
    d[0] = 124; t[0] = 124;
    if (((PFN_Lock)(*(void***)tmp)[25])(tmp, NULL, d, 0x1, NULL) == 0) {
        if (((PFN_Lock)(*(void***)g_fontTex)[25])(g_fontTex, NULL, t, 0x1, NULL) == 0) {
            src = (u8*)d[9]; pitch = (int)d[4]; bpp = (int)d[21] / 8;
            dst = (u8*)t[9]; tpitch = (int)t[4]; tbpp = (int)t[21] / 8;
            for (y = 0; y < ATLAS_H; y++) for (x = 0; x < ATLAS_W; x++) {     /* white text: any channel = coverage */
                u8* sp = src + y * pitch + x * bpp;
                u32 a = bpp == 2 ? (u32)(*(unsigned short*)sp & 0x1F) * 255 / 31 : sp[0];
                if (tbpp == 4) *(u32*)(dst + y * tpitch + x * 4) = a << 24 | 0x00FFFFFF;
                else *(unsigned short*)(dst + y * tpitch + x * 2) = (unsigned short)((a >> 4) << 12 | 0x0FFF);
            }
            ((PFN_Unlock)(*(void***)g_fontTex)[32])(g_fontTex, NULL);
        }
        ((PFN_Unlock)(*(void***)tmp)[32])(tmp, NULL);
    }
    ((PFN_Rel)(*(void***)tmp)[2])(tmp);
    g_fontDD = g_dd;
    logS("Overlay: font texture created (drawn with Direct3D)");
}

static u32 bgr2argb(u32 bgr) { return 0xFF000000 | ((bgr & 0xFF) << 16) | (bgr & 0xFF00) | ((bgr >> 16) & 0xFF); }
static void qText(float x, float y, const char* str, u32 c) {
    int cs = g_bigText ? g_bigCell : SMALL_CELL, cw = g_bigText ? g_cwBig : g_cw, oy = g_bigText ? 128 : 0;
    for (; *str && g_nqv + 6 <= MAXQV; str++, x += (float)cw) {
        int ch = (u8)*str, col, row, k;
        float u0, v0, u1, v1, x0 = x - 0.5f, y0 = y - 0.5f, x1 = x0 + (float)cw, y1 = y0 + (float)cs;
        TVtx* q = &g_qv[g_nqv];
        if (ch < 33 || ch > 127) continue;
        col = (ch - 32) % 16; row = (ch - 32) / 16;
        u0 = (float)(col * cs) / (float)ATLAS_W; u1 = (float)(col * cs + cw) / (float)ATLAS_W;
        v0 = (float)(oy + row * cs) / (float)ATLAS_H; v1 = (float)(oy + row * cs + cs) / (float)ATLAS_H;
        q[0].x = x0; q[0].y = y0; q[0].u = u0; q[0].v = v0;
        q[1].x = x1; q[1].y = y0; q[1].u = u1; q[1].v = v0;
        q[2].x = x0; q[2].y = y1; q[2].u = u0; q[2].v = v1;
        q[3] = q[1];
        q[4].x = x1; q[4].y = y1; q[4].u = u1; q[4].v = v1;
        q[5] = q[2];
        for (k = 0; k < 6; k++) { q[k].z = 0; q[k].rhw = 1; q[k].c = c; }
        g_nqv += 6;
    }
}
static void qTextS(float x, float y, const char* str, u32 bgr) {     /* 1 px shadow, GDI-style BGR colour */
    qText(x + 1, y + 1, str, 0xFF000000);
    qText(x, y, str, bgr2argb(bgr));
}
static void addQuad(Vtx* arr, int* n, int max, float x0, float y0, float x1, float y1, u32 c) {
    Vtx v[6]; int k;
    if (*n + 6 > max) return;
    v[0].x = x0; v[0].y = y0; v[1].x = x1; v[1].y = y0; v[2].x = x0; v[2].y = y1;
    v[3].x = x1; v[3].y = y0; v[4].x = x1; v[4].y = y1; v[5].x = x0; v[5].y = y1;
    for (k = 0; k < 6; k++) { v[k].z = 0; v[k].rhw = 1; v[k].c = c; arr[(*n)++] = v[k]; }
}

/* states we change. The game keeps its own copy and only sends changes, so all of them have to be put back exactly */
static const u32 g_rsList[] = { 7 /*ZENABLE*/, 14 /*ZWRITE*/, 27 /*ALPHABLEND*/, 28 /*FOG*/, 22 /*CULL*/, 15 /*ALPHATEST*/, 8 /*FILLMODE*/, 19 /*SRCBLEND*/, 20 /*DESTBLEND*/, 52 /*STENCIL*/,
                                9 /*SHADEMODE*/, 26 /*DITHER*/, 29 /*SPECULAR*/, 41 /*COLORKEY*/, 128 /*WRAP0*/, 152 /*CLIPPLANES*/ };
static const u32 g_rsSet[]  = { 0, 0, 1, 0, 1, 0, 3, 5, 6, 0, 2, 0, 0, 0, 0, 0 };
#define NRS 16
static const u32 g_tsList[] = { 1, 2, 3, 4, 5, 6, 16, 17, 18, 11 /*TEXCOORDINDEX*/, 24 /*TEXTURETRANSFORM*/ };      /* texture stage 0 */
#define NTS 11
typedef struct { u32 rs[NRS], ts[NTS], ts1, vp[6]; int vpSet; void* tex; } DevState;

static void devSave(void* dev, DevState* s) {                        /* save + set our values: whole picture, no texture, only stage 0 */
    void** vt = *(void***)dev;
    int i;
    for (i = 0; i < NRS; i++) { s->rs[i] = 0; ((PFN_GetRS)vt[21])(dev, g_rsList[i], &s->rs[i]); ((PFN_SetRS)vt[20])(dev, g_rsList[i], g_rsSet[i]); }
    s->tex = NULL;
    ((PFN_GetTex)vt[34])(dev, 0, &s->tex);
    for (i = 0; i < NTS; i++) { s->ts[i] = 0; ((PFN_GetTSS)vt[36])(dev, 0, g_tsList[i], &s->ts[i]); }
    s->ts1 = 1; ((PFN_GetTSS)vt[36])(dev, 1, 1, &s->ts1);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, 1 /*DISABLE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 11, 0); ((PFN_SetTSS)vt[37])(dev, 0, 24, 0);
    ((PFN_SetTex)vt[35])(dev, 0, NULL);
    s->vpSet = ((PFN_Dev1)vt[15])(dev, s->vp) == 0 && (s->vp[0] || s->vp[1] || s->vp[2] != (u32)g_surfW || s->vp[3] != (u32)g_surfH);
    if (s->vpSet) { u32 v[6] = { 0, 0, (u32)g_surfW, (u32)g_surfH, 0, 0x3F800000u }; ((PFN_Dev1)vt[13])(dev, v); }
}
static void devRestore(void* dev, DevState* s) {
    void** vt = *(void***)dev;
    int i;
    if (s->vpSet) ((PFN_Dev1)vt[13])(dev, s->vp);
    for (i = 0; i < NTS; i++) ((PFN_SetTSS)vt[37])(dev, 0, g_tsList[i], s->ts[i]);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, s->ts1);
    ((PFN_SetTex)vt[35])(dev, 0, s->tex);
    if (s->tex) ((PFN_Rel)(*(void***)s->tex)[2])(s->tex);
    for (i = 0; i < NRS; i++) ((PFN_SetRS)vt[20])(dev, g_rsList[i], s->rs[i]);
}

static int d3dFlush(void* dev) {
    void** vt = *(void***)dev;
    DevState s;
    if (((PFN_Dev0)vt[5])(dev) != 0) return 0;                       /* BeginScene */
    devSave(dev, &s);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, 2 /*SELECTARG1*/); ((PFN_SetTSS)vt[37])(dev, 0, 2, 0 /*DIFFUSE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, 2); ((PFN_SetTSS)vt[37])(dev, 0, 5, 0);
    if (g_nbv) ((PFN_DrawPrim)vt[25])(dev, 4 /*TRIANGLELIST*/, 0x44 /*XYZRHW|DIFFUSE*/, g_bv, (u32)g_nbv, 0);
    if (g_nqv) {
        ((PFN_SetTex)vt[35])(dev, 0, g_fontTex);
        ((PFN_SetTSS)vt[37])(dev, 0, 1, 4 /*MODULATE*/); ((PFN_SetTSS)vt[37])(dev, 0, 2, 2 /*TEXTURE*/); ((PFN_SetTSS)vt[37])(dev, 0, 3, 0 /*DIFFUSE*/);
        ((PFN_SetTSS)vt[37])(dev, 0, 4, 4);               ((PFN_SetTSS)vt[37])(dev, 0, 5, 2);             ((PFN_SetTSS)vt[37])(dev, 0, 6, 0);
        ((PFN_SetTSS)vt[37])(dev, 0, 16, 1 /*POINT*/); ((PFN_SetTSS)vt[37])(dev, 0, 17, 1); ((PFN_SetTSS)vt[37])(dev, 0, 18, 1);
        ((PFN_DrawPrim)vt[25])(dev, 4, 0x144 /*XYZRHW|DIFFUSE|TEX1*/, g_qv, (u32)g_nqv, 0);
        ((PFN_SetTex)vt[35])(dev, 0, NULL);
        ((PFN_SetTSS)vt[37])(dev, 0, 1, 2); ((PFN_SetTSS)vt[37])(dev, 0, 2, 0);
        ((PFN_SetTSS)vt[37])(dev, 0, 4, 2); ((PFN_SetTSS)vt[37])(dev, 0, 5, 0);
    }
    if (g_ncv) ((PFN_DrawPrim)vt[25])(dev, 4, 0x44, g_cv, (u32)g_ncv, 0);
    devRestore(dev, &s);
    ((PFN_Dev0)vt[6])(dev);                                         /* EndScene */
    return 1;
}

/* ---------------- anisotropic texture filter (v0.34) ----------------
   The game sets its filters only through SetTextureStageState (0x4BEB40: MAG, MIN, MIP; MIN 1 = point, 2 = linear,
   3 = anisotropic) and never the level (MAXANISOTROPY), so even its 3 looks like linear. Both functions are hooked: a MIN filter
   above point becomes 3 with the chosen level, point (overlays of both mods) stays point. GetTextureStageState still
   returns what was set, so saving and restoring states works as before.
   Every Direct3D device has its own function table (d3dim700 copies it), the game builds a new device after alt-tab or a new
   resolution: checked in every frame. The trainer uses other slots of it (11, 20). */
static PFN_GetTSS o_GetTSS; static PFN_SetTSS o_SetTSS;
static void** g_tssVt;                      /* function table of the last device */
static int    g_anisoN = 1;                 /* level in use, 1 = off */
static u8     g_minF[8];                    /* MIN filter per texture stage as it was set from outside */
static int    g_capsBad;                    /* failed GetCaps calls in a row */
static HRESULT WINAPI h_SetTSS(void* dev, u32 st, u32 type, u32 v) {
    if (type == 17 /*MINFILTER*/ && st < 8) {
        g_minF[st] = (u8)v;
        if (v > 1 && g_anisoN > 1) { o_SetTSS(dev, st, 21 /*MAXANISOTROPY*/, (u32)g_anisoN); v = 3; }
    }
    return o_SetTSS(dev, st, type, v);
}
static HRESULT WINAPI h_GetTSS(void* dev, u32 st, u32 type, u32* v) {
    HRESULT hr = o_GetTSS(dev, st, type, v);
    if (hr == 0 && type == 17 && st < 8 && v && *v == 3 && g_minF[st] == 2) *v = 2;
    return hr;
}
static int anisoIdx(void) {                  /* chosen step, lowered to what the card can do */
    int n = g_aniso;
    while (n && g_anisoMax && g_anisoSteps[n] > g_anisoMax) n--;
    return n;
}
static int filterTick(void* dev) {           /* 1 = function table just hooked: a new device, also at the old address */
    static void* mod;
    void** vt = *(void***)dev;
    void* m = GetModuleHandleA("d3dim700.dll");
    int known, fresh = 0, n;
    u32 s, v, cd[64];                        /* D3DDEVICEDESC7: 59 values */
    if (m != mod) { mod = m; g_tssVt = NULL; }        /* loaded again, maybe somewhere else: o_GetTSS/o_SetTSS are read anew before they are used */
    known = vt == g_tssVt || vt[36] == (void*)h_GetTSS || vt[37] == (void*)h_SetTSS;
    if (!known) {
        char t[96], x[16];
        HRESULT hr;
        memset(cd, 0, sizeof(cd));
        hr = ((PFN_Dev1)vt[3])(dev, cd);
        if (hr && ++g_capsBad < 60) return 0;          /* no answer: asked again in the next frame, given up after 60 */
        g_capsBad = 0;
        g_anisoMax = !hr && cd[37] > 1 && (cd[24] & 0x400 /*MINFANISOTROPIC*/) ? (int)cd[37] : 1;
        s_cpy(t, "Texture filter: anisotropic "); s_cat(t, g_anisoMax > 1 ? "up to " : hr ? "off, GetCaps failed 60 times" : "not supported by the graphics card");
        if (g_anisoMax > 1) { s_dec(x, g_anisoMax); s_cat(t, x); s_cat(t, "x, set to "); s_dec(x, g_anisoSteps[anisoIdx()]); s_cat(x, "x"); s_cat(t, g_aniso ? x : "off"); }
        logS(t);
    }
    g_tssVt = vt;
    if (g_anisoMax < 2) return 0;
    /* a known table is only patched again where the original is back (new device at the same address): if another hook sat on
       top of ours, both would call each other forever */
    if (!known || vt[36] == (void*)o_GetTSS) { patchSlot(vt, 36, (void*)h_GetTSS, (void**)&o_GetTSS); fresh = 1; }
    if (!known || vt[37] == (void*)o_SetTSS) { patchSlot(vt, 37, (void*)h_SetTSS, (void**)&o_SetTSS); fresh = 1; }
    n = anisoIdx() ? g_anisoSteps[anisoIdx()] : 1;
    if (!fresh && n == g_anisoN) return 0;
    g_anisoN = n;
    for (s = 0; s < 8; s++) {                /* the game does not repeat values it has already set */
        v = 1;
        o_GetTSS(dev, s, 17, &v);
        if (fresh && !(v == 3 && g_minF[s] == 2)) g_minF[s] = (u8)v;
        o_SetTSS(dev, s, 21, (u32)n);
        if (v > 1) o_SetTSS(dev, s, 17, n > 1 ? 3 : g_minF[s] > 1 ? g_minF[s] : v);
    }
    return fresh;
}

/* ---------------- brightness of the game picture (v0.34) ----------------
   Done in the finished picture, the gamma ramp of the monitor is not touched: the picture is copied tile by tile into one texture
   and blended over itself. With d = pixel, T = its copy, c = |0.5 ^ (1 / gamma) - 0.5| * 4:
     brighter: d + c * T * (1 - d)          darker: d * ((1 - c) + c * T)
   Black and white stay as they are, medium grey gets the same value as with a real gamma curve. The game clears the back
   buffer after every present (0x51B959), so the effect cannot add up. */
static void* g_gamTex; static void* g_gamDD;
static u32   g_gamFor[10];                   /* height, width and pixel format of the picture the texture was made for */
static int   g_gamW, g_gamH, g_gamBad;       /* size of the texture; failed frames in a row */
static int gammaOn(void) { return g_gamma < 0.995f || g_gamma > 1.005f; }
static float f_half(float p) {               /* 0.5 ^ p, p = 0..2 */
    float r;
    __asm__("f2xm1" : "=t"(r) : "0"(p * -0.5f));
    r += 1.0f;
    return r * r;
}
static void gammaFail(const char* what, HRESULT hr) {      /* a few failures while surfaces are rebuilt are normal */
    char t[128], h[16];
    if (++g_gamBad < 60) return;
    g_gamFail = 1;
    s_cpy(t, "Gamma: "); s_cat(t, what); s_cat(t, " failed, hr "); s_hex(h, (u32)hr); s_cat(t, h); s_cat(t, " - brightness off");
    logS(t);
}
static int gammaTex(void* dev, const u32* bd) {            /* bd = description of the back buffer */
    u32 t[31], cd[64], mx, w = 0, h = 0;
    int i, same = 1;
    HRESULT hr = 0;
    for (i = 0; i < 10; i++) { u32 v = bd[i < 2 ? 2 + i : 16 + i]; if (g_gamFor[i] != v) same = 0; g_gamFor[i] = v; }
    if (g_gamDD != g_dd) g_gamTex = NULL;                  /* older DirectDraw object: never touch it */
    if (g_gamTex && (!same || ((PFN_IsLost)(*(void***)g_gamTex)[24])(g_gamTex) != 0)) {
        ((PFN_Rel)(*(void***)g_gamTex)[2])(g_gamTex);
        g_gamTex = NULL;
    }
    if (g_gamTex) return 1;
    memset(cd, 0, sizeof(cd));
    ((PFN_Dev1)(*(void***)dev)[3])(dev, cd);               /* GetCaps: largest texture */
    for (mx = 2048; mx > 256 && (mx > cd[33] || mx > cd[34]); mx /= 2) {}
    for (; mx >= 256; mx /= 2) {                           /* smaller tiles if the memory is not enough */
        for (w = 256; w < bd[3] && w < mx; w *= 2) {}
        for (h = 256; h < bd[2] && h < mx; h *= 2) {}
        memset(t, 0, sizeof(t));
        t[0] = 124; t[1] = 0x1 | 0x2 | 0x4 | 0x1000;       /* CAPS|HEIGHT|WIDTH|PIXELFORMAT */
        t[2] = h; t[3] = w;
        memcpy(t + 18, bd + 18, 32);                       /* pixel format of the back buffer */
        t[26] = 0x1000 | 0x4000;                           /* TEXTURE | VIDEOMEMORY, not D3D-managed (see font texture) */
        hr = o_CreateSurface(g_dd, t, &g_gamTex, NULL);
        if (hr == 0 && g_gamTex) {
            char m[96], n[16];
            g_gamDD = g_dd; g_gamW = (int)w; g_gamH = (int)h;
            s_cpy(m, "Gamma: texture "); s_dec(n, g_gamW); s_cat(m, n); s_cat(m, "x"); s_dec(n, g_gamH); s_cat(m, n); s_cat(m, " created");
            logS(m);
            return 1;
        }
        g_gamTex = NULL;
    }
    gammaFail("texture", hr);
    return 0;
}
static void gammaPass(void* dev, void* back, const u32* bd) {
    void** vt = *(void***)dev;
    float c = (f_half(1.0f / g_gamma) - 0.5f) * 4.0f;
    int dark = c < 0, x, y, k, w = (int)bd[3], h = (int)bd[2];
    u32 a, col;
    HRESULT hr = 0;
    DevState s;
    if (!gammaTex(dev, bd)) return;
    if (dark) c = -c;
    a = c > 1.0f ? 255 : (u32)(c * 255.0f + 0.5f);
    col = dark ? a << 24 | 0xFFFFFF : 0xFF000000 | a << 16 | a << 8 | a;
    devSave(dev, &s);
    ((PFN_SetRS)vt[20])(dev, 19, dark ? 1 /*ZERO*/ : 10 /*INVDESTCOLOR*/);
    ((PFN_SetRS)vt[20])(dev, 20, dark ? 3 /*SRCCOLOR*/ : 2 /*ONE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, dark ? 12 /*BLENDDIFFUSEALPHA*/ : 4 /*MODULATE*/); ((PFN_SetTSS)vt[37])(dev, 0, 2, 2 /*TEXTURE*/); ((PFN_SetTSS)vt[37])(dev, 0, 3, 0 /*DIFFUSE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, 2 /*SELECTARG1*/); ((PFN_SetTSS)vt[37])(dev, 0, 5, 0);
    ((PFN_SetTSS)vt[37])(dev, 0, 16, 1 /*POINT*/); ((PFN_SetTSS)vt[37])(dev, 0, 17, 1); ((PFN_SetTSS)vt[37])(dev, 0, 18, 1);
    ((PFN_SetTex)vt[35])(dev, 0, g_gamTex);
    for (y = 0; y < h && !hr; y += g_gamH) for (x = 0; x < w && !hr; x += g_gamW) {
        int x1 = x + g_gamW < w ? x + g_gamW : w, y1 = y + g_gamH < h ? y + g_gamH : h, r[4], d[4];
        TVtx q[6];
        r[0] = x; r[1] = y; r[2] = x1; r[3] = y1;
        d[0] = d[1] = 0; d[2] = x1 - x; d[3] = y1 - y;
        hr = o_Blt(g_gamTex, d, back, r, 0x1000000 /*WAIT*/, NULL);
        if (hr) { gammaFail("copy", hr); break; }
        for (k = 0; k < 6; k++) {                          /* 0 left top, 1 right top, 2 left bottom, 3 = 1, 4 right bottom, 5 = 2 */
            int rt = k == 1 || k == 3 || k == 4, bo = k == 2 || k == 4 || k == 5;
            q[k].x = (float)(rt ? x1 : x) - 0.5f; q[k].y = (float)(bo ? y1 : y) - 0.5f;        /* texel n exactly on pixel n */
            q[k].u = rt ? (float)d[2] / (float)g_gamW : 0.0f; q[k].v = bo ? (float)d[3] / (float)g_gamH : 0.0f;
            q[k].z = 0; q[k].rhw = 1; q[k].c = col;
        }
        hr = ((PFN_Dev0)vt[5])(dev);                       /* BeginScene; the copies run outside of it */
        if (!hr) {
            hr = ((PFN_DrawPrim)vt[25])(dev, 4, 0x144, q, 6, 0);
            ((PFN_Dev0)vt[6])(dev);
        }
        if (hr) gammaFail("drawing", hr);
    }
    devRestore(dev, &s);
    if (!hr) g_gamBad = 0;
}

/* ---------------- own crosshair (v0.34) ----------------
   Sizes are pixels at 1080 lines and grow with the height of the picture. All edges lie on whole pixels and equally far from the
   middle, so on a screen with an even size lines are an even number of pixels wide. Straight shapes are cut into rectangles that
   never overlap (a translucent colour must not add up), round ones are rings of triangles with soft edges. */
#define CR_SEG 48                            /* parts of a circle */
static float crHalf(float c, float v) {      /* half a width next to v that puts both edges around the middle c on whole pixels */
    float o = c - (float)(int)c, h = (float)(int)(v - o + 0.5f) + o;
    return h < 0.5f ? 1.0f : h;
}
static int crCell(float (*r)[4], int n, float o, float x, float y) {      /* 2 inside a rectangle, 1 in the dark edge around it */
    int i, c = 0;
    for (i = 0; i < n; i++) {
        if (x > r[i][0] && x < r[i][2] && y > r[i][1] && y < r[i][3]) return 2;
        if (x > r[i][0] - o && x < r[i][2] + o && y > r[i][1] - o && y < r[i][3] + o) c = 1;
    }
    return c;
}
static void crRects(float (*r)[4], int n, float o, u32 fill, u32 dark) {
    float g[2][17];                          /* all x and y at which something begins or ends, sorted */
    int m[2], a, i, j, k;
    for (a = 0; a < 2; a++) for (m[a] = 0, i = 0; i < n; i++) for (k = 0; k < 4; k++) {
        float v = r[i][a + (k & 2)] + ((k & 1) ? ((k & 2) ? o : -o) : 0.0f);
        for (j = 0; j < m[a] && g[a][j] < v; j++) {}
        if (j < m[a] && g[a][j] == v) continue;
        for (int q = m[a]++; q > j; q--) g[a][q] = g[a][q - 1];
        g[a][j] = v;
    }
    for (j = 0; j + 1 < m[1]; j++) {
        int run = 0;
        float x0 = 0;
        for (i = 0; i < m[0]; i++) {
            int c = i + 1 < m[0] ? crCell(r, n, o, (g[0][i] + g[0][i + 1]) * 0.5f, (g[1][j] + g[1][j + 1]) * 0.5f) : 0;
            if (c == run) continue;
            if (run) addQuad(g_bv, &g_nbv, MAXBV, x0 - 0.5f, g[1][j] - 0.5f, g[0][i] - 0.5f, g[1][j + 1] - 0.5f, run == 2 ? fill : dark);
            run = c; x0 = g[0][i];
        }
    }
}
static void crRing(float cx, float cy, float r0, float r1, u32 c0, u32 c1) {      /* colour c0 at radius r0 to c1 at r1 */
    static float dir[CR_SEG + 1][2];
    int i, k;
    if (dir[0][0] == 0.0f) for (i = 0; i <= CR_SEG; i++) {                        /* every eighth has the same numbers: exactly symmetric */
        int q = CR_SEG / 4, j = i % q, m = j * 2 <= q ? j : q - j, s = i / q % 4;
        float t = f_tan((float)m * 0.7853982f / (float)q), b = 2.0f * t / (1.0f + t * t), a = (1.0f - t * t) / (1.0f + t * t);
        if (m != j) { float z = a; a = b; b = z; }
        dir[i][0] = s == 0 ? a : s == 1 ? -b : s == 2 ? -a : b;
        dir[i][1] = s == 0 ? b : s == 1 ? a : s == 2 ? -b : -a;
    }
    if (r0 < 0) r0 = 0;
    if (r1 < r0 + 0.01f) return;
    for (i = 0; i < CR_SEG && g_nbv + 6 <= MAXBV; i++, g_nbv += 6) {
        Vtx* v = &g_bv[g_nbv];
        for (k = 0; k < 6; k++) {
            int out = k == 1 || k == 3 || k == 4, next = k == 2 || k == 4 || k == 5;
            float r = out ? r1 : r0;
            v[k].x = cx - 0.5f + dir[i + next][0] * r; v[k].y = cy - 0.5f + dir[i + next][1] * r;
            v[k].z = 0; v[k].rhw = 1; v[k].c = out ? c1 : c0;
        }
    }
}
static void crRound(float cx, float cy, float ri, float ro, float o, u32 fill, u32 dark) {      /* ring from ri to ro, ri = 0: disc */
    float r[8]; u32 c[8];
    int n = 0, i;
    #define CR_AT(radius, colour) (r[n] = (radius), c[n++] = (colour))
    if (ri > 0.0f) {
        if (o > 0.0f) { CR_AT(ri - o - 0.5f, dark & 0xFFFFFF); CR_AT(ri - o + 0.5f, dark); CR_AT(ri - 0.5f, dark); }
        else CR_AT(ri - 0.5f, fill & 0xFFFFFF);
        CR_AT(ri + 0.5f, fill);
    } else CR_AT(0.0f, fill);
    CR_AT(ro - 0.5f, fill);
    if (o > 0.0f) { CR_AT(ro + 0.5f, dark); CR_AT(ro + o - 0.5f, dark); CR_AT(ro + o + 0.5f, dark & 0xFFFFFF); }
    else CR_AT(ro + 0.5f, fill & 0xFFFFFF);
    #undef CR_AT
    for (i = 0; i + 1 < n; i++) crRing(cx, cy, r[i], r[i + 1], c[i], c[i + 1]);
}
static void crDot(float cx, float cy, float rad, float o, u32 fill, u32 dark) {
    float r[1][4], hx = crHalf(cx, rad), hy = crHalf(cy, rad);
    if (hx > 1.6f) { crRound(cx, cy, 0.0f, hx, o, fill, dark); return; }
    r[0][0] = cx - hx; r[0][1] = cy - hy; r[0][2] = cx + hx; r[0][3] = cy + hy;             /* too small to be round */
    crRects(r, 1, o, fill, dark);
}
/* adds the crosshair to g_bv; middle in edge coordinates (0 = left edge of the first pixel), k = pixels per unit */
static void crossGeometry(float cx, float cy, float k) {
    u32 a = (u32)(g_crOpac * 2.55f + 0.5f) << 24, fill = a | g_crColRgb[g_crCol], dark = a;
    float o = !g_crOutline ? 0.0f : k < 1.5f ? 1.0f : (float)(int)(k + 0.5f);
    float lx = crHalf(cx, g_crSize * k), ly = crHalf(cy, g_crSize * k), tx = crHalf(cx, g_crThick * k * 0.5f), ty = crHalf(cy, g_crThick * k * 0.5f);
    float r[4][4];
    if (g_cross == CR_DOT) crDot(cx, cy, g_crSize * k * 0.5f, o, fill, dark);
    else if (g_cross == CR_CROSS || (g_cross == CR_GAP && g_crGap * k < 0.5f)) {
        r[0][0] = cx - lx; r[0][1] = cy - ty; r[0][2] = cx + lx; r[0][3] = cy + ty;
        r[1][0] = cx - tx; r[1][1] = cy - ly; r[1][2] = cx + tx; r[1][3] = cy + ly;
        crRects(r, 2, o, fill, dark);
    } else if (g_cross == CR_GAP) {
        float gx = crHalf(cx, g_crGap * k), gy = crHalf(cy, g_crGap * k);
        lx = crHalf(cx, (g_crGap + g_crSize) * k); if (lx < gx + 1.0f) lx = gx + 1.0f;
        ly = crHalf(cy, (g_crGap + g_crSize) * k); if (ly < gy + 1.0f) ly = gy + 1.0f;
        r[0][0] = cx - lx; r[0][1] = cy - ty; r[0][2] = cx - gx; r[0][3] = cy + ty;
        r[1][0] = cx + gx; r[1][1] = cy - ty; r[1][2] = cx + lx; r[1][3] = cy + ty;
        r[2][0] = cx - tx; r[2][1] = cy - ly; r[2][2] = cx + tx; r[2][3] = cy - gy;
        r[3][0] = cx - tx; r[3][1] = cy + gy; r[3][2] = cx + tx; r[3][3] = cy + ly;
        crRects(r, 4, o, fill, dark);
    } else if (g_cross >= CR_CIRCLE) {
        float th = (float)(int)(g_crThick * k + 0.5f), ri, d;
        if (th < 1.0f) th = 1.0f;
        ri = lx - th;
        if (ri < 1.0f) ri = 0.0f;
        crRound(cx, cy, ri, lx, o, fill, dark);
        d = ri - 2.0f * o - 1.0f;                                  /* room for the dot */
        if (d > g_crThick * k) d = g_crThick * k;
        if (g_cross == CR_CIRCLEDOT && d >= 1.0f) crDot(cx, cy, d, o, fill, dark);
    }
}
static float crExtent(float k) {             /* half the size in pixels, with the edge */
    float s = g_cross == CR_DOT ? g_crSize * 0.5f : g_cross == CR_GAP ? g_crSize + g_crGap : g_crSize;
    if (s < g_crThick * 0.5f) s = g_crThick * 0.5f;
    return s * k + (k < 1.5f ? 1.0f : k) + 2.0f;
}
/* the game's own crosshair is drawn by 0x513F40, but only while its lock mask is 0. The game sets and clears the bits 0-3 of it
   (0x513F10: scope, menu, HUD off, cutscene); we use a bit of our own, so neither side disturbs the other */
#define CROSS_BIT 0x40000000u
static void crossHideGame(int hide) {
    volatile u32* m = (volatile u32*)(ADDR_CROSS + 0x1C);
    if (hide) *m |= CROSS_BIT; else *m &= ~CROSS_BIT;
}
/* ours is shown whenever the game would show its own: level running, no menu, no loading screen (flags of gsAppState, see 0x4ABF67) */
static int crossShown(void) {
    u32 f = *(volatile u32*)ADDR_APPSTATE;
    return (f & 0x40000u /*Loaded*/) && !(f & (0x1000u /*InMenu*/ | 0x20000u /*SL_Loading*/)) && *(void**)ADDR_PLAYER_P
        && !(*(volatile u32*)(ADDR_CROSS + 0x1C) & ~CROSS_BIT);
}
/* where the game aims, as a part of the picture (it may count in another resolution); whole or half pixels */
static void crossMiddle(float* x, float* y) {
    float w = (float)*(int*)ADDR_SCREEN, h = (float)*(int*)(ADDR_SCREEN + 4), a = 0.5f, b = 0.5f;
    if (w > 0.0f && h > 0.0f) {
        float u = *(float*)(ADDR_CROSS + 0x08) / w, v = *(float*)(ADDR_CROSS + 0x0C) / h;
        if (u >= 0.4f && u <= 0.6f && v >= 0.4f && v <= 0.6f) { a = u; b = v; }       /* anything else: not set yet */
    }
    *x = (float)(int)(a * (float)g_surfW * 2.0f + 0.5f) * 0.5f;
    *y = (float)(int)(b * (float)g_surfH * 2.0f + 0.5f) * 0.5f;
}

/* ---------------- current camera values ---------------- */
static int camFov(float* h, float* v) {
    u8* cam;
    float vv, a;
    if (IsBadReadPtr((void*)ADDR_CAMERA_P, 4) || !(cam = *(u8**)ADDR_CAMERA_P) || IsBadReadPtr(cam + 0x14C, 12)) return 0;
    vv = *(float*)(cam + 0x150); a = *(float*)(cam + 0x154);
    if (!(vv > 0.5f && vv < 179.0f && a > 0.05f && a < 5.0f)) return 0;
    *v = vv;
    *h = 2.0f * f_atan(f_tan(vv * 0.5f * DEG2RAD) / a) / DEG2RAD;
    return 1;
}

typedef void (__thiscall *PFN_SetFovT)(void* cam, float fov);
static void fovRebuild(void) {                 /* re-run SetFov on the main camera with its stored 4:3 value */
    u8* cam;
    if (!g_fovHooked || IsBadReadPtr((void*)ADDR_CAMERA_P, 4) || !(cam = *(u8**)ADDR_CAMERA_P) || IsBadReadPtr(cam + 0x14C, 12)) return;
    if (!(*(float*)(cam + 0x14C) > 1.0f && *(float*)(cam + 0x14C) < 179.0f)) return;
    ((PFN_SetFovT)FN_CAM_SETFOV)(cam, *(float*)(cam + 0x14C));
}
static void fovApply(void) {
    u8* cam;
    char v[16];
    if (g_fovH > 1.0f) s_dec(v, (int)(g_fovH + 0.5f)); else s_cpy(v, "auto");
    WritePrivateProfileStringA("Graphics", "FOV", v, g_iniPath);
    if (g_fovV > 1.0f) s_dec(v, (int)(g_fovV + 0.5f)); else s_cpy(v, "auto");
    WritePrivateProfileStringA("Graphics", "FOVV", v, g_iniPath);
    if (g_fovMH > 1.0f) s_dec(v, (int)(g_fovMH + 0.5f)); else s_cpy(v, "game");
    WritePrivateProfileStringA("Graphics", "MenuFOV", v, g_iniPath);
    if (g_fovMV > 1.0f) s_dec(v, (int)(g_fovMV + 0.5f)); else s_cpy(v, "auto");
    WritePrivateProfileStringA("Graphics", "MenuFOVV", v, g_iniPath);
    g_ovRefresh = 1;
    (void)cam;
    fovRebuild();
}

/* H-FOV / V-FOV steps; "both": H by dh, V keeps its ratio to H (same zoom in both directions) */
static float horPlus(float fov43, float aspect);
static float vFromH(float h, float r) { return 2.0f * f_atan(r * f_tan(h * 0.5f * DEG2RAD)) / DEG2RAD; }
static float hFromV(float v, float r) { return 2.0f * f_atan(f_tan(v * 0.5f * DEG2RAD) / r) / DEG2RAD; }
/* v0.31: real FOV the given settings (0 = auto) lead to, without weapon zoom. Same rules as h_SetFov; the current
   camera is not asked, because in the main/pause menu it is the menu camera with its own FOV */
static float camAspect(void) { float a = *(float*)ADDR_CAM_ASPECT; return a > 0.15f && a < 1.5f ? a : 0.75f; }
static void fovOf(float eh, float ev, float* h, float* v) {
    float a = camAspect();
    *h = eh > 1.0f ? eh : a < 0.749f ? horPlus(75.0f, a) : 75.0f;
    *v = ev > 1.0f ? ev : vFromH(*h, a);
}
/* "Link" off: H and V are independent. V = auto would follow H (undistorted), so before H is changed
   the current V is frozen as an explicit value. */
static void fovFreezeV(void) {
    float h, v;
    if (g_fovLink || g_fovV > 1.0f) return;
    fovOf(g_fovH, 0, &h, &v);
    g_fovV = (float)(int)(v + 0.5f);
}
static void fovStepH(float dh) {
    float h, v;
    fovOf(g_fovH, g_fovV, &h, &v);
    h = (float)(int)(h + 0.5f) + dh;
    if (h < 60.0f) h = 60.0f;
    if (h > 150.0f) h = 150.0f;
    g_fovH = h;
}
static void fovStepV(float dv) {
    float h, v;
    fovOf(g_fovH, g_fovV, &h, &v);
    v = (float)(int)(v + 0.5f) + dv;
    if (v < 30.0f) v = 30.0f;
    if (v > 130.0f) v = 130.0f;
    g_fovV = v;
}
/* set H (and with an explicit V the V that keeps ratio r = tan(V/2)/tan(H/2)), both kept inside their
   slider ranges (H 60-150, V 30-130): if V would leave its range, H stops where V hits the limit */
static void fovSetPair(float h, float r, int withV) {
    if (h < 60.0f) h = 60.0f;
    if (h > 150.0f) h = 150.0f;
    if (withV) {
        float v = vFromH(h, r);
        if (v > 130.0f) { v = 130.0f; h = hFromV(v, r); }
        if (v < 30.0f)  { v = 30.0f;  h = hFromV(v, r); }
        if (h < 60.0f || h > 150.0f) return;               /* ratio impossible inside both ranges: keep */
        g_fovV = v;
    }
    g_fovH = h;
}
static float fovRatio(void) {                              /* current tan(V/2)/tan(H/2) */
    float h, v;
    fovOf(g_fovH, g_fovV, &h, &v);
    return f_tan(v * 0.5f * DEG2RAD) / f_tan(h * 0.5f * DEG2RAD);
}
static void fovStepBoth(float dh) {
    float h, v;
    fovOf(g_fovH, g_fovV, &h, &v);
    fovSetPair((float)(int)(h + 0.5f) + dh, fovRatio(), g_fovV > 1.0f);   /* V = auto follows H by itself */
}
/* ---------------- photo mode: camera (v0.34; the rest is below the SetFov hook) ---------------- */
typedef struct { float row[9], pos[3], yaw, pitch, roll, fov; } PhotoCam;    /* rows like in the game's camera: right, up, forward; radians; real H-FOV in degrees */
static PhotoCam g_ph, g_ph0;                 /* now / at the start (key R) */
static float g_phSide = 1;                   /* 1: right = forward x up, as in the game's camera */
static int   g_phMx, g_phMy, g_phMz;         /* mouse and wheel since the last frame, taken from the game's DirectInput mouse */
static int   g_phHelpOn;                     /* key H: only for this time, the setting stays */
static void  photoStart(void);
static void  photoEnd(const char* why);
static void  photoTick(int focus);
/* axes from the angles: yaw 0 = +z, pitch up, roll 0 = right axis level */
static void photoRows(PhotoCam* c) {
    float sy = f_sin(c->yaw), cy = f_cos(c->yaw), sp = f_sin(c->pitch), cp = f_cos(c->pitch), sr = f_sin(c->roll), cr = f_cos(c->roll);
    float r[3], u[3];
    int i;
    r[0] = -cy * g_phSide; r[1] = 0.0f; r[2] = sy * g_phSide;
    u[0] = -sy * sp; u[1] = cp; u[2] = -cy * sp;
    c->row[6] = sy * cp; c->row[7] = sp; c->row[8] = cy * cp;
    for (i = 0; i < 3; i++) { c->row[i] = r[i] * cr - u[i] * sr; c->row[3 + i] = u[i] * cr + r[i] * sr; }
}
static int photoAngles(PhotoCam* c) {        /* angles from the axes, 0 = no usable camera */
    const float *R = c->row, *U = c->row + 3, *F = c->row + 6;
    float d = (F[1] * U[2] - F[2] * U[1]) * R[0] + (F[2] * U[0] - F[0] * U[2]) * R[1] + (F[0] * U[1] - F[1] * U[0]) * R[2];
    float n = f_sqrt(F[0] * F[0] + F[2] * F[2]), sy, cy, sp, cp;
    if (!((d > 0.8f && d < 1.2f) || (d < -0.8f && d > -1.2f))) return 0;
    g_phSide = d > 0.0f ? 1.0f : -1.0f;
    c->pitch = f_atan2(F[1], n);
    /* straight up or down forward has no direction in the plane, but up has */
    c->yaw = n > 0.0002f ? f_atan2(F[0], F[2]) : F[1] > 0.0f ? f_atan2(-U[0], -U[2]) : f_atan2(U[0], U[2]);
    sy = f_sin(c->yaw); cy = f_cos(c->yaw); sp = f_sin(c->pitch); cp = f_cos(c->pitch);
    c->roll = f_atan2((U[2] * sy - U[0] * cy) * g_phSide, U[1] * cp - (U[0] * sy + U[2] * cy) * sp);
    return 1;
}
/* ---------------- DirectInput mouse + menu keys (while the F6 menu is open), all input (photo mode) ----------------
   Patched once at the first present, from our own DirectInput object: the device vtable is shared
   with the game's devices. If the trainer hooked it before, our hook wraps the trainer's. */
typedef HRESULT (WINAPI *PFN_DICreateW)(void*, u32, void**, void*);
typedef HRESULT (WINAPI *PFN_DICreateDev)(void*, const u32*, void**, void*);
typedef HRESULT (WINAPI *PFN_DIGetState)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_DIGetData)(void*, u32, void*, u32*, u32);
typedef HRESULT (WINAPI *PFN_DIGetCaps)(void*, void*);
static PFN_DIGetState o_GetState; static PFN_DIGetData o_GetData; static PFN_DIGetCaps o_GetCaps;
static const u32 GUID_SysMouse_[4]    = { 0x6F1D2B60, 0x11CFD5A0, 0x4544C7BF, 0x00005453 };
static const u32 GUID_SysKeyboard_[4] = { 0x6F1D2B61, 0x11CFD5A0, 0x4544C7BF, 0x00005453 };
static void* g_devPtr[8]; static int g_devType[8], g_nDev, g_diState;
static int   g_menu, g_curX = 200, g_curY = 200, g_clickL, g_clickR, g_lmb;
static int   g_menuVis;                   /* menu was really drawn in the last frame: only then it takes mouse and keys */
static int   g_escHold;                   /* menu closed with Esc: hidden from the game until the key is up again */

/* keys of the open menu the game must not see (DirectInput codes) */
static int keyHidden(u32 dik) {
    if (dik == 0x01) return g_menuVis || g_escHold;                          /* Esc */
    if (!g_menuVis) return 0;
    switch (dik) {
    case 0xC8: case 0xD0: case 0xCB: case 0xCD:                              /* arrows */
    case 0x1C: case 0x9C: case 0xC9: case 0xD1: case 0xD3: case 0x26: return 1;   /* Enter, Num Enter, Page Up/Down, Del, L */
    }
    return 0;
}
static int diType(void* dev) {                            /* 2 mouse, 3 keyboard, 4 joystick */
    u32 caps[11];
    int i;
    for (i = 0; i < g_nDev; i++) if (g_devPtr[i] == dev) return g_devType[i];
    memset(caps, 0, sizeof(caps)); caps[0] = 44;
    i = 0;
    if (o_GetCaps && o_GetCaps(dev, caps) == 0) i = (int)(caps[2] & 0xFF);
    if (g_nDev < 8) { g_devPtr[g_nDev] = dev; g_devType[g_nDev] = i; g_nDev++; }
    return i;
}
static void curMove(int dx, int dy) {
    g_curX += dx; g_curY += dy;
    if (g_curX < 0) g_curX = 0;
    if (g_curY < 0) g_curY = 0;
    if (g_curX > g_surfW - 1) g_curX = g_surfW - 1;
    if (g_curY > g_surfH - 1) g_curY = g_surfH - 1;
}
static HRESULT WINAPI h_GetState(void* dev, u32 cb, void* data) {
    static u8 prev[2];
    HRESULT hr = o_GetState(dev, cb, data);
    int t;
    if (hr != 0 || !data || (!g_menuVis && !g_escHold && !g_photo)) return hr;
    t = diType(dev);
    if (g_photo && (t == 2 || t == 3)) {                   /* photo mode: the mouse turns our camera, the game sees nothing at all */
        if (t == 2 && cb >= 16) { int* ms = (int*)data; g_phMx += ms[0]; g_phMy += ms[1]; g_phMz += ms[2]; }
        memset(data, 0, cb);
        return hr;
    }
    if (g_photo && t == 4 && cb >= 0x50) {                 /* DIJOYSTATE: no buttons, hats in the middle. The axes stay, their rest position is not known */
        memset((u8*)data + 0x20, 0xFF, 16);
        memset((u8*)data + 0x30, 0, cb >= 0xB0 ? 0x80 : 0x20);
        return hr;
    }
    if (t == 2 && g_menuVis && cb >= 16) {
        int* ms = (int*)data; u8* b = (u8*)data + 12;
        curMove(ms[0], ms[1]);
        if ((b[0] & 0x80) && !prev[0]) g_clickL = 1;
        if ((b[1] & 0x80) && !prev[1]) g_clickR = 1;
        prev[0] = b[0] & 0x80; prev[1] = b[1] & 0x80;
        g_lmb = (b[0] & 0x80) != 0;
        memset(data, 0, cb);                               /* the game sees no mouse while the menu is open */
    } else if (t == 3 && cb >= 256) {
        u32 k;
        for (k = 0; k < 256; k++) if (keyHidden(k)) ((u8*)data)[k] = 0;
    }
    return hr;
}
static HRESULT WINAPI h_GetData(void* dev, u32 cbObj, void* rg, u32* inout, u32 flags) {
    HRESULT hr = o_GetData(dev, cbObj, rg, inout, flags);
    u32 i, n, k = 0;
    int t;
    if ((hr != 0 && hr != 1) || !inout || (!g_menuVis && !g_escHold && !g_photo)) return hr;
    t = diType(dev);
    n = *inout;
    if (g_photo && (t == 2 || t == 3 || t == 4)) {         /* photo mode: only releases of keys and buttons pass. The movement is already counted in h_GetState */
        if (!rg || cbObj < 16) return hr;                  /* the game empties the buffer (0x595200) */
        for (i = 0; i < n; i++) {
            u8* r = (u8*)rg + i * cbObj;
            if (t == 4 ? ((u32*)r)[0] >= 0x30 && (((u32*)r)[1] & 0x80) : (t == 2 && ((u32*)r)[0] < 12) || (((u32*)r)[1] & 0x80)) continue;
            if (k != i) memcpy((u8*)rg + k * cbObj, r, cbObj);
            k++;
        }
        *inout = k;
        return hr;
    }
    if (t == 3 && rg && cbObj >= 16) {                     /* drop presses of the menu keys, releases pass */
        for (i = 0; i < n; i++) {
            u8* r = (u8*)rg + i * cbObj;
            if ((((u32*)r)[1] & 0x80) && keyHidden(((u32*)r)[0])) continue;
            if (k != i) memcpy((u8*)rg + k * cbObj, r, cbObj);
            k++;
        }
        *inout = k;
    }
    if (t != 2 || !g_menuVis) return hr;
    if (rg && cbObj >= 16 && !(flags & 1)) {
        for (i = 0; i < n; i++) {
            u32* r = (u32*)((u8*)rg + i * cbObj);
            switch (r[0]) {
            case 0:  curMove((int)r[1], 0); break;
            case 4:  curMove(0, (int)r[1]); break;
            case 12: if (r[1] & 0x80) g_clickL = 1; g_lmb = (r[1] & 0x80) != 0; break;
            case 13: if (r[1] & 0x80) g_clickR = 1; break;
            }
        }
    }
    *inout = 0;
    return hr;
}
static void diHook(void) {
    void* h; void* di = NULL; void* dev = NULL;
    PFN_DICreateW cw;
    void** vt;
    if (g_diState) return;
    g_diState = -1;
    if (!(h = GetModuleHandleA("dinput.dll")) || !(cw = (PFN_DICreateW)GetProcAddress(h, "DirectInputCreateW"))) { logS("Menu: dinput.dll not found - no mouse in the menu"); return; }
    if (cw(GetModuleHandleA(NULL), 0x700, &di, NULL) != 0 || !di) { logS("Menu: DirectInputCreateW failed"); return; }
    if (((PFN_DICreateDev)(*(void***)di)[3])(di, GUID_SysMouse_, &dev, NULL) == 0 && dev) {
        vt = *(void***)dev;
        o_GetCaps = (PFN_DIGetCaps)vt[3];
        patchSlot(vt, 9,  (void*)h_GetState, (void**)&o_GetState);
        patchSlot(vt, 10, (void*)h_GetData,  (void**)&o_GetData);
        ((PFN_Rel)(*(void***)dev)[2])(dev);
        g_diState = 1;
        logS("Menu: mouse hook installed");
        dev = NULL;
        if (((PFN_DICreateDev)(*(void***)di)[3])(di, GUID_SysKeyboard_, &dev, NULL) == 0 && dev) {
            if ((*(void***)dev)[9] != (void*)h_GetState) logS("Menu: the keyboard has its own functions - the game sees the menu keys too");
            ((PFN_Rel)(*(void***)dev)[2])(dev);
        }
    }
    ((PFN_Rel)(*(void***)di)[2])(di);
}
/* The window procedure of the game takes keys too: Esc with Shift held hides the running game and opens its settings dialog
   (0x4A4FA3 -> 0x533530), and Shift is the fast key of the photo mode. So no key message gets through either */
typedef BOOL (WINAPI *PFN_PeekMessageA)(void*, void*, u32, u32, u32);
static PFN_PeekMessageA o_PeekMessageA;
static BOOL WINAPI h_PeekMessageA(void* msg, void* hwnd, u32 lo, u32 hi, u32 remove) {
    BOOL r = o_PeekMessageA(msg, hwnd, lo, hi, remove);
    u32* m = (u32*)msg;                                    /* window, message, key, ... */
    if (r && m && (m[1] == 0x100 /*WM_KEYDOWN*/ || m[1] == 0x102 /*WM_CHAR*/) && (g_photo || (g_escHold && m[2] == 0x1B))) m[1] = 0 /*WM_NULL*/;
    return r;
}

/* ---------------- F6 menu (v0.31: built like the trainer's F5 menu) ----------------
   Fixed-size panel in the middle of the screen: categories on the left, on the right the lines of the chosen
   category with the columns name / value / key. One table (g_items) drives drawing, mouse and keyboard.
   New entries: M_* + a line in g_items and g_itemsDe, value in sliderDef/sliderGet/sliderSet or itemStep/itemValue. */
enum { PG_FOV, PG_DISPLAY, PG_HUD, PG_CROSS, PG_SUB, PG_GMENU, PG_PHOTO, PG_SETUP, NPAGE };
static const char* const g_pageName[2][NPAGE] = {
    { "Field of view", "Display", "HUD", "Crosshair", "Subtitles", "Game menus", "Photo mode", "Settings" },
    { "Sichtfeld (FOV)", "Anzeige", "HUD", "Fadenkreuz", "Untertitel", "Spielmenues", "Fotomodus", "Einstellungen" }
};
enum { T_HEAD, T_SLIDER, T_CYCLE, T_TOGGLE, T_ACTION };
enum { H_FOV, M_HFOV, M_VFOV, M_FOVPRE, M_FOVLINK, M_ZOOM, M_ZOOMST, M_FOVRESET,
       H_FPS, M_FPS, M_FPSPRE, H_PERF, M_PERF, M_PERFPOS, M_PERFSIZE, M_PERFRESET, H_PIC, M_ANISO, M_GAMMA, H_WIN, M_MON, M_RES, M_BORDER, M_HORPLUS,
       H_HUD, M_HUDALL, M_HUDLAY, M_HUDX, M_HUDY, H_HUDSEP, M_HUDSEP,
       M_HUD0, M_HUD1, M_HUD2, M_HUD3, M_HUD4, M_HUD5, M_HUD6, M_HUD7, M_HUDRESET,
       H_CROSS, M_CRSTYLE, M_CRSIZE, M_CRTHICK, M_CRGAP, M_CRCOL, M_CROPAC, M_CROUT, M_CRRESET,
       H_SUB, M_SUB, M_SUBX, M_SUBY, M_SUBRESET,
       H_GMENU, M_MFOVH, M_MFOVV, M_TXTMENU, M_GMRESET,
       H_PHOTO, M_PHSTART, M_PHWEAPON, M_PHHUD, M_PHSPEED, M_PHMOUSE, M_PHHELP, M_PHRESET,
       H_OVL, M_LANG, M_MENUSIZE, M_INFO,
       H_SHOT, M_SHOT, M_SHOTGAME, M_COUNT };
typedef struct { u8 page, type; const char* name; const char* key; const char* help; } Item;     /* name: up to 20 characters */
#define HELP_SINGLE "Own size of this element; changing it switches the separate sizes on"
static const Item g_items[M_COUNT] = {
    [H_FOV]      = { PG_FOV, T_HEAD,   "In game", "", "" },
    [M_HFOV]     = { PG_FOV, T_SLIDER, "Horizontal (H-FOV)", "Ins/Home", "auto = widescreen default. Without link, V-FOV keeps the value it has now" },
    [M_VFOV]     = { PG_FOV, T_SLIDER, "Vertical (V-FOV)", "Shift+Ins/Home", "auto = matches H-FOV, image undistorted. An own value stretches or squeezes the image" },
    [M_FOVPRE]   = { PG_FOV, T_CYCLE,  "Preset", "", "Sets H-FOV and puts V-FOV back to auto (undistorted)" },
    [M_FOVLINK]  = { PG_FOV, T_TOGGLE, "Link H and V", "", "The two sliders above move together and keep their ratio" },
    [M_ZOOM]     = { PG_FOV, T_CYCLE,  "Zoom (H + V)", "Ctrl+Ins/Home", "Changes both by one zoom step, the ratio is kept" },
    [M_ZOOMST]   = { PG_FOV, T_CYCLE,  "Zoom step", "", "Degrees per step for the line above and for Ctrl+Ins/Home" },
    [M_FOVRESET] = { PG_FOV, T_ACTION, "Reset field of view", "", "H-FOV and V-FOV back to auto" },
    [H_FPS]      = { PG_DISPLAY, T_HEAD,   "Frame rate", "", "" },
    [M_FPS]      = { PG_DISPLAY, T_SLIDER, "FPS limit", "", "Highest frame rate, off = unlimited" },
    [M_FPSPRE]   = { PG_DISPLAY, T_CYCLE,  "Preset", "Num/", "Common frame rate limits" },
    [H_PERF]     = { PG_DISPLAY, T_HEAD,   "Frame time display", "", "" },
    [M_PERF]     = { PG_DISPLAY, T_CYCLE,  "Show", "Ctrl+F12", "FPS, average, 1% low (average of the slowest 1 % of frames), 0.1% low, longest frame" },
    [M_PERFPOS]  = { PG_DISPLAY, T_CYCLE,  "Position", "", "Corner of the screen" },
    [M_PERFSIZE] = { PG_DISPLAY, T_CYCLE,  "Size", "", "small = like the info line, large = like this menu" },
    [M_PERFRESET]= { PG_DISPLAY, T_ACTION, "Restart measurement", "", "The numbers cover the last 60 seconds of play, without menus and loading. This clears them" },
    [H_PIC]      = { PG_DISPLAY, T_HEAD,   "Picture", "", "" },
    [M_ANISO]    = { PG_DISPLAY, T_CYCLE,  "Anisotropic filter", "", "Sharper floors and walls at a flat angle. Limited by the graphics card, off = as in the game" },
    [M_GAMMA]    = { PG_DISPLAY, T_SLIDER, "Brightness (gamma)", "", "Brightness of the game picture only, the monitor is left alone. 1.00 = off" },
    [H_WIN]      = { PG_DISPLAY, T_HEAD,   "Window (used from the next start of the game)", "", "" },
    [M_MON]      = { PG_DISPLAY, T_CYCLE,  "Monitor", "", "auto = main monitor. The game also renders on the graphics adapter of this monitor" },
    [M_RES]      = { PG_DISPLAY, T_CYCLE,  "Resolution", "", "auto = size of the monitor, willrock.ini = resolution set in the game's options" },
    [M_BORDER]   = { PG_DISPLAY, T_TOGGLE, "Borderless window", "", "ON = window without a frame, OFF = as set in the game's options" },
    [M_HORPLUS]  = { PG_DISPLAY, T_TOGGLE, "Widescreen (Hor+)", "", "ON = wide screens show more at the sides, OFF = original 4:3 view, stretched" },
    [H_HUD]      = { PG_HUD, T_HEAD,   "Size and position", "", "" },
    [M_HUDALL]   = { PG_HUD, T_SLIDER, "Size", "", "Size of all HUD elements, also sets the single sizes below" },
    [M_HUDLAY]   = { PG_HUD, T_CYCLE,  "Layout", "", "Where health, armor, ammo and gold are shown" },
    [M_HUDX]     = { PG_HUD, T_SLIDER, "Margin X", "", "Extra distance to the left/right edge (no effect with the layout Bottom center)" },
    [M_HUDY]     = { PG_HUD, T_SLIDER, "Margin Y", "", "Extra distance to the top/bottom edge" },
    [H_HUDSEP]   = { PG_HUD, T_HEAD,   "Single elements", "", "" },
    [M_HUDSEP]   = { PG_HUD, T_TOGGLE, "Separate sizes", "", "Every element gets its own size, starting with the size above" },
    [M_HUD0]     = { PG_HUD, T_SLIDER, "Health", "", HELP_SINGLE },
    [M_HUD1]     = { PG_HUD, T_SLIDER, "Armor", "", HELP_SINGLE },
    [M_HUD2]     = { PG_HUD, T_SLIDER, "Ammo", "", HELP_SINGLE },
    [M_HUD3]     = { PG_HUD, T_SLIDER, "Gold", "", HELP_SINGLE },
    [M_HUD4]     = { PG_HUD, T_SLIDER, "Power-up 1", "", HELP_SINGLE },
    [M_HUD5]     = { PG_HUD, T_SLIDER, "Power-up 2", "", HELP_SINGLE },
    [M_HUD6]     = { PG_HUD, T_SLIDER, "Power-up 3", "", HELP_SINGLE },
    [M_HUD7]     = { PG_HUD, T_SLIDER, "Boss bar", "", HELP_SINGLE },
    [M_HUDRESET] = { PG_HUD, T_ACTION, "Reset HUD", "", "Sizes, layout and margins back to default" },
    [H_CROSS]    = { PG_CROSS, T_HEAD,   "Own crosshair", "", "" },
    [M_CRSTYLE]  = { PG_CROSS, T_CYCLE,  "Style", "", "game = the crosshair of the game, all others are drawn by this mod" },
    [M_CRSIZE]   = { PG_CROSS, T_SLIDER, "Size", "", "Length of the lines, radius of the circle, width of the dot; pixels at 1080 lines" },
    [M_CRTHICK]  = { PG_CROSS, T_SLIDER, "Thickness", "", "Width of the lines, rounded so that they stay exactly in the middle; dot in the circle" },
    [M_CRGAP]    = { PG_CROSS, T_SLIDER, "Gap", "", "Free space in the middle, only for the cross with gap" },
    [M_CRCOL]    = { PG_CROSS, T_CYCLE,  "Color", "", "Color of the crosshair, its outline is always black" },
    [M_CROPAC]   = { PG_CROSS, T_SLIDER, "Opacity", "", "100 % = solid, less = the picture shines through" },
    [M_CROUT]    = { PG_CROSS, T_TOGGLE, "Outline", "", "Thin dark edge, keeps the crosshair visible in front of bright walls and the sky" },
    [M_CRRESET]  = { PG_CROSS, T_ACTION, "Reset crosshair", "", "Back to the crosshair of the game, all values above back to default" },
    [H_SUB]      = { PG_SUB, T_HEAD,   "Subtitles and messages", "", "" },
    [M_SUB]      = { PG_SUB, T_SLIDER, "Size", "", "Text size of subtitles and messages in the game" },
    [M_SUBX]     = { PG_SUB, T_SLIDER, "Position X", "", "- = further left, + = further right" },
    [M_SUBY]     = { PG_SUB, T_SLIDER, "Position Y", "", "- = further up, + = further down" },
    [M_SUBRESET] = { PG_SUB, T_ACTION, "Reset subtitles", "", "Size and position back to default" },
    [H_GMENU]    = { PG_GMENU, T_HEAD,   "Main menu and pause menu", "", "" },
    [M_MFOVH]    = { PG_GMENU, T_SLIDER, "Horizontal (H-FOV)", "", "Field of view of the 3D scene behind the menus, independent of the game" },
    [M_MFOVV]    = { PG_GMENU, T_SLIDER, "Vertical (V-FOV)", "", "auto = matches the H-FOV above, image undistorted" },
    [M_TXTMENU]  = { PG_GMENU, T_SLIDER, "Text size", "", "Text in the game's menus and on the loading screen" },
    [M_GMRESET]  = { PG_GMENU, T_ACTION, "Reset game menus", "", "Field of view as in game, normal text size" },
    [H_PHOTO]    = { PG_PHOTO, T_HEAD,   "Free camera while the game stands still", "", "" },
    [M_PHSTART]  = { PG_PHOTO, T_ACTION, "Start photo mode", "Shift+F12", "Only in a running single-player level. The keys are shown at the bottom of the screen" },
    [M_PHWEAPON] = { PG_PHOTO, T_TOGGLE, "Hide weapon", "", "Weapon and legs are not drawn in photo mode" },
    [M_PHHUD]    = { PG_PHOTO, T_TOGGLE, "Hide HUD", "", "Health, ammo and the like are not drawn in photo mode; messages are always hidden" },
    [M_PHSPEED]  = { PG_PHOTO, T_SLIDER, "Move speed", "", "Speed of the camera. In photo mode Shift = 4 times faster, Ctrl = 4 times slower" },
    [M_PHMOUSE]  = { PG_PHOTO, T_SLIDER, "Mouse speed", "", "Speed of looking around, finer by itself when zoomed in" },
    [M_PHHELP]   = { PG_PHOTO, T_TOGGLE, "Key help", "", "Keys at the bottom of the screen, never part of the picture. In photo mode: key H" },
    [M_PHRESET]  = { PG_PHOTO, T_ACTION, "Reset photo mode", "", "All values above back to default" },
    [H_OVL]      = { PG_SETUP, T_HEAD,   "Overlay", "", "" },
    [M_LANG]     = { PG_SETUP, T_CYCLE,  "Sprache / Language", "L", "Language of this menu and the info line" },
    [M_MENUSIZE] = { PG_SETUP, T_CYCLE,  "Menu size", "", "Size of this menu, auto = by screen size. Reduced if it does not fit" },
    [M_INFO]     = { PG_SETUP, T_TOGGLE, "Info line", "F12", "Frame rate, video memory and field of view at the top left of the screen" },
    [H_SHOT]     = { PG_SETUP, T_HEAD,   "Screenshots (PNG, folder \"screenshots\" of the game)", "", "" },
    [M_SHOT]     = { PG_SETUP, T_ACTION, "Take screenshot", "F9", "Picture as on screen, with this menu, the info line and the trainer's display" },
    [M_SHOTGAME] = { PG_SETUP, T_ACTION, "Game picture only", "Shift+F9", "Screenshot without menus, info line and the trainer's display" },
};
/* German texts; missing entry or NULL = same as English */
#define HELP_SINGLE_DE "Eigene Groesse dieses Teils; beim Aendern gehen die einzelnen Groessen an"
typedef struct { const char* name; const char* key; const char* help; } ItemDe;
static const ItemDe g_itemsDe[M_COUNT] = {
    [H_FOV]      = { "Im Spiel", NULL, NULL },
    [M_HFOV]     = { NULL, "Einfg/Pos1", "auto = Breitbild-Standard. Ohne Koppeln behaelt V-FOV seinen jetzigen Wert" },
    [M_VFOV]     = { "Vertikal (V-FOV)", "Shift+Einfg/Pos1", "auto = passend zu H-FOV, unverzerrt. Ein eigener Wert streckt oder staucht das Bild" },
    [M_FOVPRE]   = { "Vorgabe", NULL, "Setzt H-FOV und stellt V-FOV zurueck auf auto (unverzerrt)" },
    [M_FOVLINK]  = { "H und V koppeln", NULL, "Die beiden Regler oben bewegen sich gemeinsam und behalten ihr Verhaeltnis" },
    [M_ZOOM]     = { NULL, "Strg+Einfg/Pos1", "Aendert beide um einen Zoom-Schritt, das Verhaeltnis bleibt" },
    [M_ZOOMST]   = { "Zoom-Schritt", NULL, "Grad pro Schritt fuer die Zeile darueber und fuer Strg+Einfg/Pos1" },
    [M_FOVRESET] = { "Sichtfeld zuruecksetzen", NULL, "H-FOV und V-FOV zurueck auf auto" },
    [H_FPS]      = { "Bildrate", NULL, NULL },
    [M_FPS]      = { "FPS-Limit", NULL, "Hoechste Bildrate, aus = unbegrenzt" },
    [M_FPSPRE]   = { "Vorgabe", NULL, "Uebliche Grenzen fuer die Bildrate" },
    [H_PERF]     = { "Bildzeit-Anzeige", NULL, NULL },
    [M_PERF]     = { "Anzeigen", "Strg+F12", "FPS, Mittel, 1% low (Mittel der langsamsten 1 % aller Bilder), 0.1% low, laengstes Bild" },
    [M_PERFPOS]  = { NULL, NULL, "Ecke des Bildschirms" },
    [M_PERFSIZE] = { "Groesse", NULL, "klein = wie die Info-Zeile, gross = wie dieses Menue" },
    [M_PERFRESET]= { "Messung neu starten", NULL, "Die Zahlen gelten fuer die letzten 60 s im Spiel, ohne Menues und Laden. Hier loeschen" },
    [H_PIC]      = { "Bild", NULL, NULL },
    [M_ANISO]    = { "Anisotroper Filter", NULL, "Schaerfere Boeden und Waende bei flachem Blick. Grenze: Grafikkarte, aus = wie im Spiel" },
    [M_GAMMA]    = { "Helligkeit (Gamma)", NULL, "Helligkeit nur im Spielbild, der Monitor bleibt unveraendert. 1.00 = aus" },
    [H_WIN]      = { "Fenster (gilt ab dem naechsten Spielstart)", NULL, NULL },
    [M_MON]      = { NULL, NULL, "auto = Hauptmonitor. Das Spiel nutzt auch den Grafikadapter dieses Monitors" },
    [M_RES]      = { "Aufloesung", NULL, "auto = Groesse des Monitors, willrock.ini = Aufloesung aus den Spieloptionen" },
    [M_BORDER]   = { "Randloses Fenster", NULL, "AN = Fenster ohne Rahmen, AUS = wie in den Spieloptionen eingestellt" },
    [M_HORPLUS]  = { "Breitbild (Hor+)", NULL, "AN = Breitbild zeigt seitlich mehr, AUS = urspruengliche 4:3-Ansicht, gestreckt" },
    [H_HUD]      = { "Groesse und Position", NULL, NULL },
    [M_HUDALL]   = { "Groesse", NULL, "Groesse aller HUD-Teile, setzt auch die einzelnen Groessen unten" },
    [M_HUDLAY]   = { "Anordnung", NULL, "Wo Leben, Ruestung, Munition und Gold stehen" },
    [M_HUDX]     = { "Abstand X", NULL, "Mehr Abstand zum linken/rechten Rand (ohne Wirkung bei der Anordnung Unten Mitte)" },
    [M_HUDY]     = { "Abstand Y", NULL, "Mehr Abstand zum oberen/unteren Rand" },
    [H_HUDSEP]   = { "Einzelne Teile", NULL, NULL },
    [M_HUDSEP]   = { "Einzelne Groessen", NULL, "Jedes Teil bekommt seine eigene Groesse, am Anfang die Groesse von oben" },
    [M_HUD0]     = { "Leben", NULL, HELP_SINGLE_DE },
    [M_HUD1]     = { "Ruestung", NULL, HELP_SINGLE_DE },
    [M_HUD2]     = { "Munition", NULL, HELP_SINGLE_DE },
    [M_HUD3]     = { "Gold", NULL, HELP_SINGLE_DE },
    [M_HUD4]     = { "Power-up 1", NULL, HELP_SINGLE_DE },
    [M_HUD5]     = { "Power-up 2", NULL, HELP_SINGLE_DE },
    [M_HUD6]     = { "Power-up 3", NULL, HELP_SINGLE_DE },
    [M_HUD7]     = { "Boss-Leiste", NULL, HELP_SINGLE_DE },
    [M_HUDRESET] = { "HUD zuruecksetzen", NULL, "Groessen, Anordnung und Abstaende zurueck auf Standard" },
    [H_CROSS]    = { "Eigenes Fadenkreuz", NULL, NULL },
    [M_CRSTYLE]  = { "Form", NULL, "Spiel = Fadenkreuz des Spiels, alle anderen zeichnet dieser Mod" },
    [M_CRSIZE]   = { "Groesse", NULL, "Laenge der Striche, Radius des Kreises, Breite des Punkts; Pixel bei 1080 Zeilen" },
    [M_CRTHICK]  = { "Dicke", NULL, "Breite der Striche, gerundet, damit sie genau in der Mitte bleiben; Punkt im Kreis" },
    [M_CRGAP]    = { "Luecke", NULL, "Freier Platz in der Mitte, nur beim Kreuz mit Luecke" },
    [M_CRCOL]    = { "Farbe", NULL, "Farbe des Fadenkreuzes, sein Rand ist immer schwarz" },
    [M_CROPAC]   = { "Deckkraft", NULL, "100 % = deckend, weniger = das Bild scheint durch" },
    [M_CROUT]    = { "Dunkler Rand", NULL, "Duenner dunkler Rand, damit das Fadenkreuz vor hellen Waenden und Himmel sichtbar bleibt" },
    [M_CRRESET]  = { "Fadenkreuz zuruecksetzen", NULL, "Zurueck zum Fadenkreuz des Spiels, alle Werte oben zurueck auf Standard" },
    [H_SUB]      = { "Untertitel und Meldungen", NULL, NULL },
    [M_SUB]      = { "Groesse", NULL, "Schriftgroesse von Untertiteln und Meldungen im Spiel" },
    [M_SUBX]     = { NULL, NULL, "- = weiter links, + = weiter rechts" },
    [M_SUBY]     = { NULL, NULL, "- = weiter oben, + = weiter unten" },
    [M_SUBRESET] = { "Untertitel zuruecksetzen", NULL, "Groesse und Position zurueck auf Standard" },
    [H_GMENU]    = { "Hauptmenue und Pausemenue", NULL, NULL },
    [M_MFOVH]    = { NULL, NULL, "Sichtfeld der 3D-Szene hinter den Menues, unabhaengig vom Spiel" },
    [M_MFOVV]    = { "Vertikal (V-FOV)", NULL, "auto = passend zum H-FOV darueber, Bild unverzerrt" },
    [M_TXTMENU]  = { "Schriftgroesse", NULL, "Schrift in den Menues des Spiels und im Ladebildschirm" },
    [M_GMRESET]  = { "Spielmenues zuruecksetzen", NULL, "Sichtfeld wie im Spiel, normale Schriftgroesse" },
    [H_PHOTO]    = { "Freie Kamera, das Spiel steht still", NULL, NULL },
    [M_PHSTART]  = { "Fotomodus starten", NULL, "Nur in einem laufenden Einzelspieler-Level. Die Tasten stehen dann unten im Bild" },
    [M_PHWEAPON] = { "Waffe ausblenden", NULL, "Waffe und Beine werden im Fotomodus nicht gezeichnet" },
    [M_PHHUD]    = { "HUD ausblenden", NULL, "Leben, Munition usw. werden im Fotomodus nicht gezeichnet; Meldungen sind immer aus" },
    [M_PHSPEED]  = { "Tempo der Kamera", NULL, "Geschwindigkeit der Kamera. Im Fotomodus Shift = 4-mal schneller, Strg = 4-mal langsamer" },
    [M_PHMOUSE]  = { "Tempo der Maus", NULL, "Geschwindigkeit beim Umsehen, bei Zoom von selbst feiner" },
    [M_PHHELP]   = { "Tastenhilfe", NULL, "Tasten unten im Bild, nie auf dem Foto. Im Fotomodus: Taste H" },
    [M_PHRESET]  = { "Fotomodus zuruecksetzen", NULL, "Alle Werte oben zurueck auf Standard" },
    [M_LANG]     = { NULL, NULL, "Sprache dieses Menues und der Info-Zeile" },
    [M_MENUSIZE] = { "Menuegroesse", NULL, "Groesse dieses Menues, auto = nach Bildgroesse. Wird bei Platzmangel verkleinert" },
    [M_INFO]     = { "Info-Zeile", NULL, "Bildrate, Grafikspeicher und Sichtfeld oben links im Bild" },
    [H_SHOT]     = { "Screenshots (PNG, Ordner \"screenshots\" im Spiel)", NULL, NULL },
    [M_SHOT]     = { "Screenshot machen", NULL, "Bild wie auf dem Schirm, mit diesem Menue, Info-Zeile und Trainer-Anzeige" },
    [M_SHOTGAME] = { "Nur das Spielbild", NULL, "Screenshot ohne Menues, Info-Zeile und Trainer-Anzeige" },
};
static const char* itemName(int id) { return g_lang && g_itemsDe[id].name ? g_itemsDe[id].name : g_items[id].name; }
static const char* itemKey(int id)  { return g_lang && g_itemsDe[id].key  ? g_itemsDe[id].key  : g_items[id].key; }
static const char* itemHelp(int id) { return g_lang && g_itemsDe[id].help ? g_itemsDe[id].help : g_items[id].help; }
/* overview on the settings page: name, value; NULL name = heading */
#define NKEYHELP 12
static const char* const g_keyHelp[2][NKEYHELP][2] = { {
    { NULL, "Keys in the game" },
    { "This menu", "F6" }, { "H-FOV", "Ins = -    Home = +    Del = auto" }, { "V-FOV", "the same with Shift" },
    { "H-FOV and V-FOV", "the same with Ctrl" }, { "FPS limit", "Num/ = next preset" }, { "Info line", "F12" }, { "Frame time display", "Ctrl+F12" }, { "Photo mode", "Shift+F12" },
    { NULL, "Mouse in this menu" },
    { "Name of a line", "click = + or switch, right click = -" }, { "Slider bar", "click or drag, right click = default" }
}, {
    { NULL, "Tasten im Spiel" },
    { "Dieses Menue", "F6" }, { "H-FOV", "Einfg = -    Pos1 = +    Entf = auto" }, { "V-FOV", "dasselbe mit Shift" },
    { "H-FOV und V-FOV", "dasselbe mit Strg" }, { "FPS-Limit", "Num/ = naechste Vorgabe" }, { "Info-Zeile", "F12" }, { "Bildzeit-Anzeige", "Strg+F12" }, { "Fotomodus", "Shift+F12" },
    { NULL, "Maus in diesem Menue" },
    { "Name einer Zeile", "Klick = + oder umschalten, Rechtsklick = -" }, { "Reglerbalken", "klicken oder ziehen, Rechtsklick = Standard" }
} };

#define ACT_NONE -1
#define ACT_CAT  1000                             /* + category */
#define MAXL 64
enum { PN_FULL, PN_SIDE, PN_PAGE };               /* whole width (title, status, help) / categories / page */
typedef struct {
    int   act, row, y, x0, x1;                    /* y, x0, x1 = click area on the surface */
    u8    pane, head, sl;                         /* head: section heading, sl: slider bar */
    u32   col, vcol, kcol;
    float frac;
    char  txt[128], val[64], key[40];             /* name, value column, right-aligned column */
} MLine;
static MLine g_ln[MAXL + 1];                      /* last one = scratch when full */
static int   g_nl, g_nLinesDrawn, g_rowC, g_rowH = 19, g_barX0, g_barX1, g_drag = -1;
static int   g_page, g_pageSel[NPAGE], g_sel;     /* selected line (item id); every page remembers its own */
static int   g_selX, g_selY;                      /* cursor position at the last selection by mouse */
static int   g_prevRow;                           /* crosshair page: first row of the preview, 0 = none */
static float g_dragRatio = 1.0f;
static float g_bothStep = 2.0f;

static void setSel(int id) { g_sel = id; g_pageSel[g_page] = id; }
static void goPage(int pg) { g_page = pg; g_sel = g_pageSel[pg]; g_drag = -1; }

/* ---- values ---- */
typedef struct { float mn, mx, inv, step; } SliderDef;      /* 1/inv = smallest step (drag), step = keys and clicks */
static int sliderDef(int id, SliderDef* d) {
    d->inv = 1; d->step = 1;
    if (id == M_HFOV || id == M_MFOVH) { d->mn = 60; d->mx = 150; }
    else if (id == M_VFOV || id == M_MFOVV) { d->mn = 30; d->mx = 130; }
    else if (id == M_FPS) { d->mn = 0; d->mx = 240; }
    else if (id == M_HUDX || id == M_HUDY) { d->mn = -20; d->mx = 300; }
    else if (id == M_SUBX || id == M_SUBY) { d->mn = -300; d->mx = 300; d->step = 5; }
    else if (id == M_GAMMA) { d->mn = 0.5f; d->mx = 2.4f; d->inv = 20; d->step = 0.05f; }
    else if (id == M_CRSIZE) { d->mn = 2; d->mx = 60; }
    else if (id == M_CRTHICK) { d->mn = 1; d->mx = 10; }
    else if (id == M_CRGAP) { d->mn = 0; d->mx = 30; }
    else if (id == M_CROPAC) { d->mn = 10; d->mx = 100; d->step = 5; }
    else if (id == M_PHSPEED) { d->mn = 1; d->mx = 30; }
    else if (id == M_PHMOUSE) { d->mn = 0.2f; d->mx = 3; d->inv = 10; d->step = 0.1f; }
    else if (id == M_HUDALL || id == M_SUB || id == M_TXTMENU || (id >= M_HUD0 && id <= M_HUD7)) { d->mn = 0.5f; d->mx = 3; d->inv = 20; d->step = 0.05f; }
    else return 0;
    return 1;
}
static float sliderGet(int id) {
    float h, v;
    if (id == M_HFOV || id == M_VFOV) { fovOf(g_fovH, g_fovV, &h, &v); return id == M_HFOV ? h : v; }
    if (id == M_MFOVH || id == M_MFOVV) {
        if (menuFovOn()) fovOf(g_fovMH, g_fovMV, &h, &v); else fovOf(g_fovH, g_fovV, &h, &v);
        return id == M_MFOVH ? h : v;
    }
    if (id >= M_HUD0 && id <= M_HUD7) return hudS(id - M_HUD0);
    switch (id) {
    case M_FPS:     return g_fpsLim;
    case M_HUDALL:  return g_hudAll;
    case M_HUDX:    return g_hudMarginX;
    case M_HUDY:    return g_hudMarginY;
    case M_SUB:     return g_txtSub;
    case M_SUBX:    return g_txtSubX;
    case M_SUBY:    return g_txtSubY;
    case M_TXTMENU: return g_txtMenu;
    case M_GAMMA:   return g_gamma;
    case M_CRSIZE:  return g_crSize;
    case M_CRTHICK: return g_crThick;
    case M_CRGAP:   return g_crGap;
    case M_CROPAC:  return g_crOpac;
    case M_PHSPEED: return g_phSpeed;
    case M_PHMOUSE: return g_phMouse;
    }
    return 0;
}
static void hudSetAll(float v) {
    int k;
    g_hudAll = v;
    for (k = 0; k < NHUD; k++) { g_hudScale[k] = v; hudSave(k); }
    hudSaveLayout();
}
static void hudSeparate(int on) {
    int k;
    g_hudAdv = on;
    if (on) for (k = 0; k < NHUD; k++) { g_hudScale[k] = g_hudAll; hudSave(k); }   /* start from the common size */
    WritePrivateProfileStringA("Graphics", "HUDSeparate", on ? "1" : "0", g_iniPath);
}
/* start: first value of a drag or a single step (H/V ratio and frozen V-FOV are taken then) */
static void sliderSet(int id, float v, int start) {
    SliderDef d;
    if (!sliderDef(id, &d)) return;
    if (v < d.mn) v = d.mn;
    if (v > d.mx) v = d.mx;
    v = (float)(int)(v * d.inv + (v < 0 ? -0.5f : 0.5f)) / d.inv;
    if (id == M_FPS && v > 0.5f && v < 10.0f) v = v < 5.0f ? 0.0f : 10.0f;        /* below 10 FPS the menu could hardly be used */
    if (start) { g_dragRatio = fovRatio(); if (id == M_HFOV) fovFreezeV(); }
    else if (v == sliderGet(id)) return;
    if (id >= M_HUD0 && id <= M_HUD7) {
        if (!g_hudAdv) hudSeparate(1);
        g_hudScale[id - M_HUD0] = v; hudSave(id - M_HUD0);
        return;
    }
    switch (id) {
    case M_HFOV:
        if (g_fovLink && g_fovV > 1.0f) fovSetPair(v, g_dragRatio, 1); else g_fovH = v;
        fovApply(); break;
    case M_VFOV:
        if (g_fovLink) { float hv = hFromV(v, g_dragRatio); if (hv >= 60.0f && hv <= 150.0f) { g_fovV = v; g_fovH = hv; } else fovSetPair(hv, g_dragRatio, 1); }
        else g_fovV = v;
        fovApply(); break;
    case M_MFOVH:   g_fovMH = v; fovApply(); break;
    case M_MFOVV:   g_fovMV = v; fovApply(); break;
    case M_FPS:     g_fpsLim = v; fpsSave(); break;
    case M_HUDALL:  hudSetAll(v); break;
    case M_HUDX:    g_hudMarginX = v; hudSaveLayout(); break;
    case M_HUDY:    g_hudMarginY = v; hudSaveLayout(); break;
    case M_SUB:     g_txtSub = v; txtSave(); break;
    case M_SUBX:    g_txtSubX = v; txtSave(); break;
    case M_SUBY:    g_txtSubY = v; txtSave(); break;
    case M_TXTMENU: g_txtMenu = v; txtSave(); break;
    case M_GAMMA:   g_gamma = v; g_gamFail = g_gamBad = 0; picSave(); break;       /* switched off after errors: a new value tries again */
    case M_CRSIZE:  g_crSize = v; crossSave(); break;
    case M_CRTHICK: g_crThick = v; crossSave(); break;
    case M_CRGAP:   g_crGap = v; crossSave(); break;
    case M_CROPAC:  g_crOpac = v; crossSave(); break;
    case M_PHSPEED: g_phSpeed = v; photoSave(); break;
    case M_PHMOUSE: g_phMouse = v; photoSave(); break;
    }
}
static void sliderFromCursor(int id, int start) {
    SliderDef d;
    float f;
    if (g_barX1 <= g_barX0 || !sliderDef(id, &d)) return;
    f = (float)(g_curX - g_barX0) / (float)(g_barX1 - g_barX0);
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    sliderSet(id, d.mn + f * (d.mx - d.mn), start);
}

/* next/previous entry of a sorted list, wraps around */
static int presetStep(const int* t, int n, float cur, int dir) {
    int k;
    if (dir > 0) { for (k = 0; k < n; k++) if ((float)t[k] > cur + 0.5f) return t[k]; return t[0]; }
    for (k = n - 1; k >= 0; k--) if ((float)t[k] < cur - 0.5f) return t[k];
    return t[n - 1];
}
static const int g_fovPre[5] = { 0, 90, 100, 110, 120 };
static void fovPreset(int deg) { g_fovH = (float)deg; g_fovV = 0; fovApply(); }

/* window settings: only written to wrgfx.ini, the running game keeps its own values */
static void winSave(int id) {
    char v[16];
    if (id == M_MON) { if (g_nextMon > 0) s_dec(v, g_nextMon); else s_cpy(v, g_nextMon ? "game" : "auto"); WritePrivateProfileStringA("Graphics", "Monitor", v, g_iniPath); }
    else if (id == M_RES) WritePrivateProfileStringA("Graphics", "Resolution", g_nextRes == 0 ? "auto" : g_nextRes == 1 ? "off" : g_resIni, g_iniPath);
    else if (id == M_BORDER) WritePrivateProfileStringA("Graphics", "Borderless", g_nextBorder ? "1" : "0", g_iniPath);
    else if (id == M_HORPLUS) WritePrivateProfileStringA("Graphics", "HorPlus", g_nextHorPlus ? "1" : "0", g_iniPath);
}
static int winChanged(void) { return g_nextMon != g_monSel || g_nextRes != g_resMode || g_nextBorder != g_borderless || g_nextHorPlus != g_horplus; }
static int nextMonIdx(void) {                               /* monitor "auto"/"game"/n stands for (like pickMonitor), -1 = none */
    int i;
    if (g_nextMon >= 1 && g_nextMon <= g_nMon) return g_nextMon - 1;
    if (g_nextMon == -1) for (i = 0; i < g_nMon; i++) if (s_ieq(g_mons[i].dev, g_monDev)) return i;
    for (i = 0; i < g_nMon; i++) if (g_mons[i].primary) return i;
    return g_nMon ? 0 : -1;
}

static int itemOn(int id) {
    return id == M_FOVLINK ? g_fovLink : id == M_BORDER ? g_nextBorder : id == M_HORPLUS ? g_nextHorPlus : id == M_HUDSEP ? g_hudAdv : id == M_CROUT ? g_crOutline
         : id == M_PHWEAPON ? g_phWeapon : id == M_PHHUD ? g_phHud : id == M_PHHELP ? g_phHelp : id == M_INFO ? g_vram : 0;
}
static void itemToggle(int id) {
    if (id == M_FOVLINK) { g_fovLink ^= 1; WritePrivateProfileStringA("Graphics", "FOVLink", g_fovLink ? "1" : "0", g_iniPath); }
    else if (id == M_BORDER) { g_nextBorder ^= 1; winSave(id); }
    else if (id == M_HORPLUS) { g_nextHorPlus ^= 1; winSave(id); }
    else if (id == M_HUDSEP) hudSeparate(!g_hudAdv);
    else if (id == M_CROUT) { g_crOutline ^= 1; crossSave(); }
    else if (id == M_PHWEAPON) { g_phWeapon ^= 1; photoSave(); }
    else if (id == M_PHHUD) { g_phHud ^= 1; photoSave(); }
    else if (id == M_PHHELP) { g_phHelp ^= 1; photoSave(); }
    else if (id == M_INFO) infoToggle();
}
/* lines with a value: one step up or down */
static void itemStep(int id, int dir) {
    SliderDef d;
    if (sliderDef(id, &d)) {
        float v = sliderGet(id);
        if (d.inv == 1) v = (float)(int)(v + (v < 0 ? -0.5f : 0.5f));             /* auto values have decimals */
        v += (float)dir * d.step;
        if (id == M_FPS && v > 0.5f && v < 10.0f) v = dir > 0 ? 10.0f : 0.0f;
        sliderSet(id, v, 1);
        return;
    }
    switch (id) {
    case M_FOVPRE: fovPreset(presetStep(g_fovPre, 5, g_fovH > 1.0f ? g_fovH : 0.0f, dir)); break;
    case M_FPSPRE: g_fpsLim = (float)presetStep(g_fpsPre, 7, g_fpsLim, dir); fpsSave(); break;
    case M_ZOOM:   fovStepBoth((float)dir * g_bothStep); fovApply(); break;
    case M_ZOOMST: g_bothStep = dir > 0 ? (g_bothStep < 1.5f ? 2.0f : g_bothStep < 3.0f ? 5.0f : 1.0f) : (g_bothStep < 1.5f ? 5.0f : g_bothStep < 3.0f ? 1.0f : 2.0f); break;
    case M_HUDLAY: g_hudLayout = (g_hudLayout + dir + 4) % 4; hudSaveLayout(); break;
    case M_RES:    { int n = g_resIni[0] ? 3 : 2; g_nextRes = (g_nextRes + dir + n) % n; winSave(id); break; }
    case M_MON: {                                            /* auto, adapter of willrock.ini (if known), 1..n */
        int lo = g_monDev[0] ? -1 : 0;
        g_nextMon += dir;
        if (g_nextMon > g_nMon) g_nextMon = lo;
        if (g_nextMon < lo) g_nextMon = g_nMon;
        winSave(id); break; }
    case M_ANISO: {                                          /* only what the graphics card can do */
        int n = NANISO;
        if (g_anisoMax == 1) break;
        while (n > 1 && g_anisoMax && g_anisoSteps[n - 1] > g_anisoMax) n--;
        g_aniso = (anisoIdx() + dir + n) % n; picSave(); break; }
    case M_CRSTYLE: g_cross = (g_cross + dir + NCROSS) % NCROSS; crossSave(); break;
    case M_CRCOL:  g_crCol = (g_crCol + dir + NCRCOL) % NCRCOL; crossSave(); break;
    case M_PERF:   g_perf = (g_perf + dir + NPERF) % NPERF; perfSave(); break;
    case M_PERFPOS: g_perfPos = (g_perfPos + dir + 4) % 4; perfSave(); break;
    case M_PERFSIZE: g_perfBig ^= 1; perfSave(); break;
    case M_LANG: langToggle(); break;
    case M_MENUSIZE: {
        char v[16];
        g_menuSize = (g_menuSize + dir + NMENUSIZE) % NMENUSIZE;
        if (g_menuSize) s_dec(v, g_menuSizes[g_menuSize]); else s_cpy(v, "auto");
        WritePrivateProfileStringA("Graphics", "MenuSize", v, g_iniPath); break; }
    }
}
static void itemDefault(int id) {
    int n = 0;
    if (id >= M_HUD0 && id <= M_HUD7) { if (g_hudAdv) sliderSet(id, 1.0f, 1); return; }
    switch (id) {
    case M_HFOV:    g_fovH = 0; fovApply(); break;
    case M_VFOV:    g_fovV = 0; fovApply(); break;
    case M_FOVPRE: case M_ZOOM: case M_FOVRESET: fovPreset(0); break;
    case M_ZOOMST:  g_bothStep = 2.0f; break;
    case M_FPS: case M_FPSPRE: g_fpsLim = 0; fpsSave(); break;
    case M_MFOVH:   g_fovMH = 0; fovApply(); break;
    case M_MFOVV:   g_fovMV = 0; fovApply(); break;
    case M_HUDALL: case M_SUB: case M_TXTMENU: case M_GAMMA: case M_PHMOUSE: sliderSet(id, 1.0f, 1); break;
    case M_PHSPEED: sliderSet(id, 6, 1); break;
    case M_HUDX: case M_HUDY: case M_SUBX: case M_SUBY: sliderSet(id, 0.0f, 1); break;
    case M_HUDLAY:  g_hudLayout = 0; hudSaveLayout(); break;
    case M_MON:     g_nextMon = 0; winSave(id); break;
    case M_RES:     g_nextRes = 0; winSave(id); break;
    case M_ANISO:   g_aniso = NANISO - 1; picSave(); break;
    case M_CRSTYLE: g_cross = CR_GAME; crossSave(); break;
    case M_CRSIZE:  sliderSet(id, 12, 1); break;
    case M_CRTHICK: sliderSet(id, 2, 1); break;
    case M_CRGAP:   sliderSet(id, 5, 1); break;
    case M_CRCOL:   g_crCol = 0; crossSave(); break;
    case M_CROPAC:  sliderSet(id, 100, 1); break;
    case M_PERF:    g_perf = PF_OFF; perfSave(); break;
    case M_PERFPOS: g_perfPos = 1; perfSave(); break;
    case M_PERFSIZE: g_perfBig = 0; perfSave(); break;
    case M_PERFRESET: perfReset(); break;
    case M_LANG:    if (g_lang) langToggle(); break;
    case M_MENUSIZE: while (g_menuSize && n++ < NMENUSIZE) itemStep(id, -1); break;
    case M_FOVLINK: case M_HUDSEP: if (itemOn(id)) itemToggle(id); break;
    case M_BORDER: case M_HORPLUS: case M_INFO: case M_CROUT: case M_PHWEAPON: case M_PHHUD: case M_PHHELP: if (!itemOn(id)) itemToggle(id); break;
    case M_HUDRESET:
        g_hudLayout = 0; g_hudMarginX = g_hudMarginY = 0; hudSeparate(0); hudSetAll(1.0f); break;
    case M_CRRESET:
        g_cross = CR_GAME; g_crSize = 12; g_crThick = 2; g_crGap = 5; g_crOpac = 100; g_crCol = 0; g_crOutline = 1; crossSave(); break;
    case M_SHOT:     g_shotReq = 1; break;
    case M_SHOTGAME: g_shotReq = 2; break;
    case M_PHSTART:  photoStart(); break;
    case M_PHRESET:  g_phWeapon = g_phHud = g_phHelp = 1; g_phSpeed = 6; g_phMouse = 1; photoSave(); break;
    case M_SUBRESET: g_txtSub = 1.0f; g_txtSubX = g_txtSubY = 0.0f; txtSave(); break;
    case M_GMRESET:  g_fovMH = g_fovMV = 0; fovApply(); g_txtMenu = 1.0f; txtSave(); break;
    }
}
static int itemIsValue(int id) { return g_items[id].type == T_SLIDER || g_items[id].type == T_CYCLE; }
static void itemClick(int id) {
    if (itemIsValue(id)) itemStep(id, 1);
    else if (g_items[id].type == T_TOGGLE) itemToggle(id);
    else if (g_items[id].type == T_ACTION) itemDefault(id);
}
/* differs from the default? (green value, number next to the category) */
static int itemChanged(int id) {
    if (id >= M_HUD0 && id <= M_HUD7) return g_hudAdv && g_hudScale[id - M_HUD0] != 1.0f;
    switch (id) {
    case M_HFOV:   return g_fovH > 1.0f;
    case M_VFOV:   return g_fovV > 1.0f;
    case M_MFOVH:  return g_fovMH > 1.0f;
    case M_MFOVV:  return g_fovMV > 1.0f;
    case M_FPS: case M_HUDX: case M_HUDY: case M_SUBX: case M_SUBY: return sliderGet(id) != 0.0f;
    case M_HUDALL: case M_SUB: case M_TXTMENU: case M_PHMOUSE: return sliderGet(id) != 1.0f;
    case M_GAMMA:  return gammaOn();
    case M_ANISO:  return g_aniso != NANISO - 1;
    case M_CRSTYLE: return g_cross != CR_GAME;
    case M_CRSIZE: return g_crSize != 12.0f;
    case M_CRTHICK: return g_crThick != 2.0f;
    case M_CRGAP:  return g_crGap != 5.0f;
    case M_CRCOL:  return g_crCol != 0;
    case M_CROPAC: return g_crOpac != 100.0f;
    case M_PHSPEED: return g_phSpeed != 6.0f;
    case M_FOVLINK: case M_HUDSEP: return itemOn(id);
    case M_BORDER: case M_HORPLUS: case M_INFO: case M_CROUT: case M_PHWEAPON: case M_PHHUD: case M_PHHELP: return !itemOn(id);
    case M_HUDLAY: return g_hudLayout != 0;
    case M_MON:    return g_nextMon != 0;
    case M_RES:    return g_nextRes != 0;
    case M_PERF:   return g_perf != PF_OFF;
    case M_PERFPOS: return g_perfPos != 1;
    case M_PERFSIZE: return g_perfBig;
    case M_MENUSIZE: return g_menuSize != 0;
    }
    return 0;
}
static int pageChanged(int pg) { int i, n = 0; for (i = 0; i < M_COUNT; i++) if (g_items[i].page == pg && itemChanged(i)) n++; return n; }

static void catDec(char* d, int v) { char t[16]; s_dec(t, v); s_cat(d, t); }
static void catDeg(char* d, float v, const char* tail) { catDec(d, (int)(v + 0.5f)); s_cat(d, tail); }
static void catSize(char* d, int w, int h) { catDec(d, w); s_cat(d, "x"); catDec(d, h); }
static void itemValue(int id, char* o) {
    float h, v = sliderGet(id);
    int i;
    o[0] = 0;
    switch (id) {
    case M_HFOV: case M_VFOV: case M_MFOVH: case M_MFOVV:
        if (itemChanged(id)) { catDeg(o, v, TR(" Grad", " deg")); break; }
        if ((id == M_MFOVH || id == M_MFOVV) && !menuFovOn()) { s_cpy(o, TR("wie im Spiel", "as in game")); break; }
        s_cpy(o, "auto ("); catDeg(o, v, ")"); break;
    case M_FOVPRE:
        if (g_fovV > 1.0f) { s_cpy(o, TR("eigener Wert", "custom")); break; }
        if (g_fovH < 1.0f) { s_cpy(o, "auto"); break; }
        for (i = 1; i < 5; i++) if ((int)(g_fovH + 0.5f) == g_fovPre[i]) catDeg(o, g_fovH, TR(" Grad", " deg"));
        if (!o[0]) s_cpy(o, TR("eigener Wert", "custom"));
        break;
    case M_ZOOM: fovOf(g_fovH, g_fovV, &h, &v); s_cpy(o, "H "); catDeg(o, h, "  V "); catDeg(o, v, ""); break;
    case M_ZOOMST: catDeg(o, g_bothStep, TR(" Grad", " deg")); break;
    case M_FPS: if (v < 0.5f) s_cpy(o, TR("aus", "off")); else catDeg(o, v, " FPS"); break;
    case M_FPSPRE:
        for (i = 0; i < 7; i++) if ((int)(g_fpsLim + 0.5f) == g_fpsPre[i]) { if (i) catDeg(o, g_fpsLim, " FPS"); else s_cpy(o, TR("aus", "off")); }
        if (!o[0]) s_cpy(o, TR("eigener Wert", "custom"));
        break;
    case M_MON:
        if (g_nextMon == 0) s_cpy(o, "auto: "); else if (g_nextMon < 0) s_cpy(o, "willrock.ini: ");
        if (g_nextMon > g_nMon) { catDec(o, g_nextMon); s_cat(o, TR(" (fehlt, Hauptmonitor wird benutzt)", " (not found, main monitor is used)")); break; }
        if ((i = nextMonIdx()) >= 0) { catDec(o, i + 1); s_cat(o, " ("); catSize(o, g_mons[i].r - g_mons[i].l, g_mons[i].b - g_mons[i].t); s_cat(o, g_mons[i].primary ? TR(", Hauptmonitor)", ", main monitor)") : ")"); }
        break;
    case M_RES:
        if (g_nextRes == 1) s_cpy(o, "willrock.ini");
        else if (g_nextRes == 2) s_cpy(o, g_resIni);
        else { s_cpy(o, "auto"); if ((i = nextMonIdx()) >= 0) { s_cat(o, " ("); catSize(o, g_mons[i].r - g_mons[i].l, g_mons[i].b - g_mons[i].t); s_cat(o, ")"); } }
        break;
    case M_HUDLAY: s_cpy(o, g_layoutName[g_lang][g_hudLayout]); break;
    case M_HUDX: case M_HUDY: case M_SUBX: case M_SUBY: if (v > 0.5f) s_cpy(o, "+"); catDec(o, (int)v); break;
    case M_ANISO:
        if (g_anisoMax == 1) s_cpy(o, TR("kann die Karte nicht", "not supported"));
        else if (!anisoIdx()) s_cpy(o, TR("aus", "off"));
        else { catDec(o, g_anisoSteps[anisoIdx()]); s_cat(o, "x"); }
        break;
    case M_GAMMA:
        s_flt2(o, v);
        if (g_gamFail) s_cat(o, TR("  (geht hier nicht)", "  (not available)")); else if (!gammaOn()) s_cat(o, TR(" (aus)", " (off)"));
        break;
    case M_CRSTYLE: s_cpy(o, g_crossName[g_lang][g_cross]); break;
    case M_CRSIZE: case M_CRTHICK: case M_CRGAP: catDec(o, (int)(v + 0.5f)); s_cat(o, " px"); break;
    case M_CRCOL: s_cpy(o, (g_lang ? g_crColDe : g_crColKey)[g_crCol]); break;
    case M_CROPAC: catDec(o, (int)(v + 0.5f)); s_cat(o, " %"); break;
    case M_PHSPEED: catDec(o, (int)(v + 0.5f)); s_cat(o, " m/s"); break;
    case M_PERF: s_cpy(o, g_perfName[g_lang][g_perf]); break;
    case M_PERFPOS: s_cpy(o, g_perfPosName[g_lang][g_perfPos]); break;
    case M_PERFSIZE: s_cpy(o, g_perfBig ? TR("gross", "large") : TR("klein", "small")); break;
    case M_LANG: s_cpy(o, g_lang ? "Deutsch" : "English"); break;
    case M_MENUSIZE:
        if (g_menuSize) { catDec(o, g_menuSizes[g_menuSize]); s_cat(o, " %"); }
        else { s_cpy(o, "auto ("); catDec(o, g_menuPct); s_cat(o, " %)"); }
        break;
    default:
        if (g_items[id].type == T_SLIDER) {                  /* sizes */
            s_flt2(o, v); s_cat(o, "x");
            if (id >= M_HUD0 && id <= M_HUD7 && !g_hud[id - M_HUD0].node) s_cat(o, TR("  (noch nicht da)", "  (not found yet)"));
        } else if (g_items[id].type == T_TOGGLE) s_cpy(o, itemOn(id) ? TR("AN", "ON") : TR("AUS", "OFF"));
    }
}

/* ---- keyboard ---- */
static u8 g_keyPrev[256];
static int keyDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }
static int keyPressed(int vk) { int d = keyDown(vk), p = g_keyPrev[vk]; g_keyPrev[vk] = (u8)d; return d && !p; }
/* up, down, left, right, Page Up, Page Down (repeat while held), Enter, Esc, Del, F5, L */
static const u8 g_navVk[] = { 0x26, 0x28, 0x25, 0x27, 0x21, 0x22, 0x0D, 0x1B, 0x2E, 0x74, 0x4C };
#define NNAV 11
static void menuOpen(int on) {
    int i;
    g_menu = on; g_drag = -1; g_clickL = g_clickR = 0;
    if (!on) { g_menuVis = 0; return; }
    g_curX = g_selX = g_surfW / 2; g_curY = g_selY = g_surfH / 2;
    for (i = 0; i < NNAV; i++) keyPressed(g_navVk[i]);          /* keys already held do not count */
    goPage(g_page);
    if (g_diState < 0) logS("Menu opened without mouse hook");
}
static void selStep(int d) {
    int i, n = 0, cur = -1, ix[MAXL];
    for (i = 0; i < g_nLinesDrawn; i++) if (g_ln[i].pane == PN_PAGE && g_ln[i].act != ACT_NONE) { if (g_ln[i].act == g_sel) cur = n; ix[n++] = g_ln[i].act; }
    if (n) setSel(ix[cur < 0 ? 0 : (cur + d + n) % n]);
}
static void navKey(int vk) {
    int id = g_sel, d = vk == 0x25 ? -1 : 1;
    if (id < 0 || id >= M_COUNT || g_items[id].page != g_page || g_items[id].type == T_HEAD) id = -1;      /* page not drawn yet */
    switch (vk) {
    case 0x26: selStep(-1); break;
    case 0x28: selStep(1); break;
    case 0x25: case 0x27:
        if (id < 0) break;
        if (itemIsValue(id)) itemStep(id, d);
        else if (g_items[id].type == T_TOGGLE && !itemOn(id) == (d > 0)) itemToggle(id);
        break;
    case 0x21: goPage((g_page + NPAGE - 1) % NPAGE); break;
    case 0x22: goPage((g_page + 1) % NPAGE); break;
    case 0x0D:
        if (id < 0) break;
        if (id == M_HFOV) itemStep(M_FOVPRE, 1); else if (id == M_FPS) itemStep(M_FPSPRE, 1);    /* sliders with presets */
        else if (g_items[id].type != T_SLIDER) itemClick(id);
        break;
    case 0x2E: if (id >= 0 && g_items[id].type != T_ACTION && !keyDown(0x10) && !keyDown(0x11)) itemDefault(id); break;
    case 0x1B: g_escHold = 3; menuOpen(0); break;                /* the game must not see this Esc */
    case 0x4C: langToggle(); break;
    case 0x74: menuOpen(0); break;                               /* F5 opens the trainer's menu: only one of them at a time */
    }
}
static void navTick(void) {
    static int held;
    static u32 next;
    int i;
    u32 now = GetTickCount();
    if (!g_menuVis) { held = 0; for (i = 0; i < NNAV; i++) keyPressed(g_navVk[i]); return; }
    for (i = 0; i < NNAV && g_menu; i++) if (keyPressed(g_navVk[i])) { navKey(g_navVk[i]); held = i < 6 ? g_navVk[i] : 0; next = now + 400; }
    if (held && !keyDown(held)) held = 0;
    if (held && g_menu && (int)(now - next) >= 0) { navKey(held); next = now + 70; }
}

/* ---- mouse ---- */
static int hitLine(void) {
    int i;
    for (i = 0; i < g_nLinesDrawn; i++)
        if (g_ln[i].act != ACT_NONE && g_curX >= g_ln[i].x0 && g_curX < g_ln[i].x1 && g_curY >= g_ln[i].y && g_curY < g_ln[i].y + g_rowH) return i;
    return -1;
}
static void menuInput(void) {
    int r = g_clickL || g_clickR ? hitLine() : -1;
    if (r >= 0) {
        int a = g_ln[r].act;
        if (a >= ACT_CAT) { if (g_clickL) goPage(a - ACT_CAT); }
        else {
            int bar = g_ln[r].sl && g_curX >= g_barX0 - 6 && g_curX <= g_barX1 + 6;
            setSel(a);
            if (g_clickR) { if (bar) itemDefault(a); else if (itemIsValue(a)) itemStep(a, -1); }
            else if (bar) { g_drag = a; sliderFromCursor(a, 1); }
            else itemClick(a);
        }
    }
    g_clickL = g_clickR = 0;
    if (g_drag >= 0) { if (g_lmb) sliderFromCursor(g_drag, 0); else g_drag = -1; }
}

/* ---- lines of the menu ---- */
#define C_WHITE  0x00FFFFFF     /* colours are GDI BGR, same as in the trainer */
#define C_LIGHT  0x00C0C0C0
#define C_GREY   0x00A0A0A0
#define C_DIM    0x00808080
#define C_GREEN  0x0050F050
#define C_YELLOW 0x0000FFFF
#define C_ORANGE 0x0000A5FF
#define C_HEAD   0x00FFC070
/* text columns: categories 1..19, page 22..92 */
#define SB_COL  1
#define SB_LEN  18
#define PG_COL  22
#define PG_LEN  71
#define VAL_COL (PG_COL + 21)                    /* value column; sliders: bar, then the value */
#define SL_LEN  22
#define SLV_COL (VAL_COL + SL_LEN + 1)
static MLine* addL(int pane, int row, u32 col, int act) {
    MLine* l = &g_ln[g_nl < MAXL ? g_nl++ : MAXL];
    l->act = act; l->row = row; l->pane = (u8)pane; l->head = l->sl = 0;
    l->col = l->vcol = col; l->kcol = C_GREY;
    l->txt[0] = l->val[0] = l->key[0] = 0;
    return l;
}
static MLine* pageLine(u32 col, int act) { return addL(PN_PAGE, g_rowC++, col, act); }
static void headLine(const char* s) {
    MLine* l;
    if (g_rowC > 1) g_rowC++;
    l = pageLine(C_HEAD, ACT_NONE); l->head = 1;
    s_cpy(l->txt, s);
}
static void clip(char* s, int n) { if (s_len(s) > n) s[n] = 0; }
static void addItemLine(int id) {
    const Item* it = &g_items[id];
    MLine* l;
    SliderDef d;
    if (it->type == T_HEAD) { headLine(itemName(id)); return; }
    if (it->type == T_ACTION && it->page != PG_SETUP && id != M_PHSTART && id != M_PERFRESET) g_rowC++;
    l = pageLine(C_WHITE, id);
    s_cpy(l->txt, itemName(id)); s_cpy(l->key, itemKey(id));
    itemValue(id, l->val);
    if (itemChanged(id)) l->vcol = C_GREEN;
    if (it->type == T_TOGGLE) l->vcol = itemOn(id) ? C_GREEN : C_DIM;
    else if (it->type == T_CYCLE) { char v[64]; s_cpy(v, l->val); s_cpy(l->val, "< "); s_cat(l->val, v); s_cat(l->val, " >"); }
    else if (it->type == T_SLIDER && sliderDef(id, &d)) {
        l->sl = 1; l->frac = (sliderGet(id) - d.mn) / (d.mx - d.mn);
        if (l->frac < 0) l->frac = 0;
        if (l->frac > 1) l->frac = 1;
    }
    if ((id >= M_HUD0 && id <= M_HUD7 && !g_hudAdv) || (id == M_HUDX && g_hudLayout == 2)
        || (id == M_ANISO && g_anisoMax == 1) || (id == M_GAMMA && g_gamFail) || (id > M_CRSTYLE && id <= M_CROUT && g_cross < CR_DOT)
        || (id == M_CRGAP && g_cross != CR_GAP) || (id == M_CRTHICK && g_cross == CR_DOT)) l->col = l->vcol = C_DIM;     /* no effect at present */
}
static void stretchHint(float eh, float ev) {                    /* own V-FOV that does not match H */
    float h, v, u, d;
    MLine* l;
    if (ev < 1.0f) return;
    fovOf(eh, ev, &h, &v); u = vFromH(h, camAspect()); d = v - u;
    if (d < 1.0f && d > -1.0f) return;
    g_rowC++;
    l = pageLine(C_ORANGE, ACT_NONE);
    s_cpy(l->txt, d > 0 ? TR("Bild ist senkrecht gestaucht", "Image is squeezed vertically") : TR("Bild ist senkrecht gestreckt", "Image is stretched vertically")); s_cat(l->txt, TR(", unverzerrt waere V-FOV ", ", undistorted would be V-FOV ")); catDeg(l->txt, u, "");
}
static void buildMenu(void) {
    int i, sel = -1, hov = hitLine(), hovPane = -1, hovAct = ACT_NONE;     /* hit test on the lines of the last frame */
    MLine* l;
    if (hov >= 0) { hovPane = g_ln[hov].pane; hovAct = g_ln[hov].act; }
    g_nl = 0;
    s_cpy(addL(PN_FULL, 0, C_YELLOW, ACT_NONE)->txt, TR("WILL ROCK GRAFIKMOD v" VERSION, "WILL ROCK GRAPHICS MOD v" VERSION));
    l = addL(PN_FULL, 1, C_LIGHT, ACT_NONE); l->kcol = C_LIGHT;
    s_cpy(l->txt, g_info1); clip(l->txt, MENU_COLS - 14); catSize(l->key, g_surfW, g_surfH);
    for (i = 0; i < NPAGE; i++) {                                /* categories with the number of changed settings */
        int n = pageChanged(i);
        l = addL(PN_SIDE, i, g_page == i ? C_WHITE : C_LIGHT, ACT_CAT + i);
        s_cpy(l->txt, g_pageName[g_lang][i]);
        if (n) { s_dec(l->key, n); l->kcol = C_GREEN; }
    }
    g_rowC = 0;
    s_cpy(pageLine(C_YELLOW, ACT_NONE)->txt, g_pageName[g_lang][g_page]);
    for (i = 0; i < M_COUNT; i++) if (g_items[i].page == g_page) addItemLine(i);
    g_prevRow = 0;
    if (g_page == PG_CROSS && g_cross >= CR_DOT) { headLine(TR("Vorschau", "Preview")); g_prevRow = g_rowC; }
    if (g_page == PG_FOV) stretchHint(g_fovH, g_fovV);
    else if (g_page == PG_GMENU && menuFovOn()) stretchHint(g_fovMH, g_fovMV);
    else if (g_page == PG_DISPLAY) {
        if (winChanged()) { g_rowC++; s_cpy(pageLine(C_ORANGE, ACT_NONE)->txt, TR("Gespeichert - gilt nach einem Neustart des Spiels", "Saved - restart the game to use the new window settings")); }
    } else if (g_page == PG_SETUP) for (i = 0; i < NKEYHELP; i++) {
        if (!g_keyHelp[g_lang][i][0]) { headLine(g_keyHelp[g_lang][i][1]); continue; }
        l = pageLine(C_LIGHT, ACT_NONE); s_cpy(l->txt, g_keyHelp[g_lang][i][0]); s_cpy(l->val, g_keyHelp[g_lang][i][1]);
    }
    /* selection: follows the mouse when it moves, otherwise it stays; a new page starts on its first line */
    if (g_curX != g_selX || g_curY != g_selY) {
        g_selX = g_curX; g_selY = g_curY;
        if (hovPane == PN_PAGE && g_drag < 0 && g_items[hovAct].page == g_page) setSel(hovAct);
    }
    for (i = 0; i < g_nl; i++) {
        if (g_ln[i].act == ACT_NONE) continue;
        if (g_ln[i].pane == PN_SIDE && hovPane == PN_SIDE && g_ln[i].act == hovAct) g_ln[i].col = C_YELLOW;
        if (g_ln[i].pane == PN_PAGE && g_ln[i].act == g_sel) sel = i;
    }
    for (i = 0; i < g_nl && sel < 0; i++) if (g_ln[i].pane == PN_PAGE && g_ln[i].act != ACT_NONE) sel = i;
    if (sel >= 0) { if (g_ln[sel].act != g_sel) setSel(g_ln[sel].act); g_ln[sel].col = C_YELLOW; }
    /* help for the selected line + keys */
    if (sel >= 0) { l = addL(PN_FULL, MENU_ROWS - 2, 0x0080FFFF, ACT_NONE); s_cpy(l->txt, itemHelp(g_sel)); if (noteOn()) { s_cpy(l->txt, g_note); l->col = g_noteBad ? C_ORANGE : C_GREEN; } }
    s_cpy(addL(PN_FULL, MENU_ROWS - 1, C_GREY, ACT_NONE)->txt, 
          TR("Pfeile + Enter  |  Bild auf/ab = Kategorie  |  Entf = Standard  |  L = English  |  Esc = zu",
             "Arrows + Enter  |  Page Up/Down = category  |  Del = default  |  L = Deutsch  |  Esc = close"));
}

/* ---- drawing ---- */
/* text pieces of a line: k = 0 name, 1 value, 2 right-aligned column; returns the text column, -1 = nothing to draw */
static int lineSeg(const MLine* l, int k, const char** s, u32* c) {
    int right = l->pane == PN_SIDE ? SB_COL + SB_LEN : PG_COL + PG_LEN;
    *s = k == 0 ? l->txt : k == 1 ? l->val : l->key;
    *c = k == 0 ? l->col : k == 1 ? l->vcol : l->kcol;
    if (!(*s)[0]) return -1;
    if (k == 0) return l->pane == PN_PAGE ? PG_COL : SB_COL;
    if (k == 1) return l->sl ? SLV_COL : VAL_COL;
    return right - s_len(*s);
}
/* panel size, position and click areas; cw/rowH = character cell, pad = border, gap = space above and below the page area */
typedef struct { int x, y, w, h, x0, body, foot; } Panel;
static void layout(int cw, int rowH, int pad, int gap, Panel* q) {
    int i;
    g_rowH = rowH;
    q->w = MENU_COLS * cw + 2 * pad; q->h = MENU_ROWS * rowH + 2 * gap + 2 * pad;
    q->x = (g_surfW - q->w) / 2; q->y = (g_surfH - q->h) / 2;
    if (q->x < 0) q->x = 0;
    if (q->y < 0) q->y = 0;
    q->x0 = q->x + pad;
    q->body = q->y + pad + 2 * rowH + gap;
    q->foot = q->body + MENU_BODY * rowH + gap;
    for (i = 0; i < g_nl; i++) {
        MLine* l = &g_ln[i];
        l->y = l->pane != PN_FULL ? q->body + l->row * rowH : l->row < 2 ? q->y + pad + l->row * rowH : q->foot + (l->row - (MENU_ROWS - 2)) * rowH;
        l->x0 = l->pane == PN_PAGE ? q->x0 + (PG_COL - 1) * cw : q->x;
        l->x1 = l->pane == PN_SIDE ? q->x0 + (PG_COL - 2) * cw : q->x + q->w;
    }
    g_barX0 = q->x0 + VAL_COL * cw; g_barX1 = g_barX0 + (SL_LEN - 1) * cw;
    g_nLinesDrawn = g_nl;
}
static void bvQuad(int x0, int y0, int x1, int y1, u32 c) { addQuad(g_bv, &g_nbv, MAXBV, (float)x0, (float)y0, (float)x1, (float)y1, c); }
static void menuGeometry(const Panel* q) {
    int i, k, cw = g_cwBig, px = g_bigPx, th = px / 12, gap = px / 2, right = q->x0 + (PG_COL + PG_LEN) * cw, sx = q->x0 + (PG_COL - 2) * cw;
    const char* s; u32 c;
    if (th < 1) th = 1;
    bvQuad(q->x, q->y, q->x + q->w, q->y + q->h, 0xE6101820);
    bvQuad(q->x, q->y, q->x + q->w, q->y + 2 * th, 0xFFE0A030);
    bvQuad(q->x, q->body - gap / 2, sx, q->foot - gap / 2, 0x90060A10);
    bvQuad(q->x, q->body - gap / 2 - th, q->x + q->w, q->body - gap / 2, 0xFF405870);
    bvQuad(q->x, q->foot - gap / 2, q->x + q->w, q->foot - gap / 2 + th, 0xFF405870);
    for (i = 0; i < g_nl; i++) {
        MLine* l = &g_ln[i];
        int yc = l->y + g_rowH / 2;
        if (l->pane == PN_SIDE && l->act == ACT_CAT + g_page) {
            bvQuad(q->x, l->y, sx, l->y + g_rowH, 0xFF2C4A66);
            bvQuad(q->x, l->y, q->x + 3 * th, l->y + g_rowH, 0xFFE0A030);
        }
        if (l->pane == PN_PAGE && l->act != ACT_NONE && l->act == g_sel) bvQuad(l->x0, l->y, right + cw / 2, l->y + g_rowH, 0xFF263E56);
        if (l->head) bvQuad(q->x0 + (PG_COL + s_len(l->txt) + 1) * cw, yc, right, yc + th, 0xFF405870);
        if (l->sl) {                                             /* slider: track, fill, knob */
            int xk = g_barX0 + (int)((float)(g_barX1 - g_barX0) * l->frac + 0.5f), h = px / 7, kw = px / 5, kh = px * 2 / 5, dim = l->vcol == C_DIM;
            bvQuad(g_barX0, yc - h, g_barX1, yc + h, 0xFF505860);
            bvQuad(g_barX0, yc - h, xk, yc + h, g_drag == l->act ? 0xFFFFD040 : dim ? 0xFF406848 : 0xFF30C050);
            bvQuad(xk - kw, yc - kh, xk + kw, yc + kh, dim ? 0xFF909090 : 0xFFFFFFFF);
        }
    }
    if (g_prevRow) {                                             /* own crosshair in its real size on a dark and a bright field */
        int y0 = q->body + g_prevRow * g_rowH + gap / 2, y1 = q->body + MENU_BODY * g_rowH - gap / 2, x0 = q->x0 + PG_COL * cw, w = (right - x0 - gap) / 2;
        float f = (float)g_surfH / 1080.0f, half = (float)(y1 - y0 < w ? y1 - y0 : w) * 0.5f;
        if (crExtent(f) > half) f *= half / crExtent(f);         /* does not fit: smaller */
        for (i = 0; i < 2; i++, x0 += w + gap) {
            bvQuad(x0, y0, x0 + w, y1, i ? 0xFFD0D8E0 : 0xFF283038);
            crossGeometry((float)(x0 + w / 2), (float)((y0 + y1) / 2), f);
        }
    }
    g_bigText = 1;
    for (i = 0; i < g_nl; i++) for (k = 0; k < 3; k++) {
        int col = lineSeg(&g_ln[i], k, &s, &c);
        if (col >= 0) qTextS((float)(q->x0 + col * cw), (float)g_ln[i].y, s, c);
    }
    g_bigText = 0;
}
static void cursorGeometry(void) {                               /* white arrow with a dark edge, grows with the menu font */
    static const u8 pt[9][2] = { { 0, 0 }, { 12, 12 }, { 0, 17 }, { 4, 12 }, { 7, 12 }, { 10, 19 }, { 4, 12 }, { 10, 19 }, { 7, 20 } };
    static const signed char of[5][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { 0, 0 } };
    float f = g_bigPx > 17 ? (float)g_bigPx / 17.0f : 1.0f;
    int j, k;
    for (j = 0; j < 5; j++) for (k = 0; k < 9; k++) {
        Vtx* v = &g_cv[g_ncv++];
        v->x = (float)(g_curX + of[j][0]) + f * pt[k][0]; v->y = (float)(g_curY + of[j][1]) + f * pt[k][1];
        v->z = 0; v->rhw = 1; v->c = j < 4 ? 0xFF000000 : 0xFFFFFFFF;
    }
}

/* ---------------- per-frame text of the info line ---------------- */
static u32  g_fpsShown;
static float g_frameMs;                                          /* average frame time that belongs to it */
static void infoUpdate(void) {
    static u32 frame, fpsCount, qf[2], qLast[2];
    u32 info[8], q[2];
    char n[24];
    float h, v;
    fpsCount++;
    if (!qf[0] && !qf[1]) { QueryPerformanceFrequency(qf); QueryPerformanceCounter(qLast); }
    QueryPerformanceCounter(q);
    {
        double f = (double)qf[1] * 4294967296.0 + (double)qf[0];
        double dt = ((double)q[1] * 4294967296.0 + (double)q[0] - ((double)qLast[1] * 4294967296.0 + (double)qLast[0])) / f;
        if (dt >= 0.5) { g_fpsShown = (u32)((double)fpsCount / dt + 0.5); g_frameMs = (float)(dt * 1000.0 / (double)fpsCount); fpsCount = 0; qLast[0] = q[0]; qLast[1] = q[1]; }
    }
    if ((frame++ % 15) && !g_ovRefresh) return;
    g_ovRefresh = 0;
    if (!g_dxgiState) dxgiInit();
    s_cpy(g_info1, "FPS "); s_dec(n, (int)g_fpsShown); s_cat(g_info1, n);
    memset(info, 0, sizeof(info));
    if (g_dxgiState > 0 && ((PFN_QueryVidMem)(*(void***)g_dxgiAdapter)[14])(g_dxgiAdapter, 0, 0 /*LOCAL*/, info) == 0) {
        s_cat(g_info1, "   VRAM "); s_dec(n, (int)((info[2] >> 20) | (info[3] << 12))); s_cat(g_info1, n);
        s_cat(g_info1, " MB (Budget "); s_dec(n, (int)((info[0] >> 20) | (info[1] << 12))); s_cat(g_info1, n); s_cat(g_info1, ")");
    }
    if (camFov(&h, &v)) {
        s_cat(g_info1, "   H-FOV "); s_flt1(n, h); s_cat(g_info1, n); s_cat(g_info1, "  V-FOV "); s_flt1(n, v); s_cat(g_info1, n);
    }
    s_cpy(g_info2, "H-FOV ");
    if (g_fovH > 1.0f) { s_dec(n, (int)(g_fovH + 0.5f)); s_cat(g_info2, n); } else s_cat(g_info2, TR("Standard", "default"));
    s_cat(g_info2, "   V-FOV ");
    if (g_fovV > 1.0f) { s_dec(n, (int)(g_fovV + 0.5f)); s_cat(g_info2, n); s_cat(g_info2, TR(" (verzerrt)", " (stretched)")); } else s_cat(g_info2, "auto");
    s_cat(g_info2, TR("   FPS-Limit ", "   FPS limit "));
    if (g_fpsLim > 0.5f) { s_dec(n, (int)(g_fpsLim + 0.5f)); s_cat(g_info2, n); } else s_cat(g_info2, TR("aus", "off"));
    s_cat(g_info2, TR("   F6 Menue   F12 Info-Zeile", "   F6 menu   F12 info line"));
}

/* fallback without a D3D device / font texture: the v0.7 GDI line in a system-memory surface */
static void infoDrawGdi(void* back) {
    u32 fx[25], r[4];
    void* dc = NULL;
    int dr[4];
    if (g_vramSurf && g_vramDD != g_dd) g_vramSurf = NULL;
    if (!g_vramSurf) { if (!(g_vramSurf = makeSysSurface(VR_W, VR_H))) return; g_vramDD = g_dd; }
    memset(fx, 0, sizeof(fx)); fx[0] = 100; fx[20] = 0x00101010;
    r[0] = 0; r[1] = 0; r[2] = VR_W; r[3] = VR_H;
    o_Blt(g_vramSurf, (int*)r, NULL, NULL, 0x400 | 0x1000000, fx);
    if (((PFN_GetDC)(*(void***)g_vramSurf)[17])(g_vramSurf, &dc) == 0 && dc) {
        if (!g_vramFont) g_vramFont = CreateFontA(-14, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 3, 0x31, "Consolas");
        SelectObject(dc, g_vramFont);
        SetBkMode(dc, 1);
        SetTextColor(dc, 0x0080FFFF); TextOutA(dc, 6, 2, g_info1, s_len(g_info1));
        SetTextColor(dc, 0x00C0C0C0); TextOutA(dc, 6, 21, g_info2, s_len(g_info2));
        ((PFN_ReleaseDC)(*(void***)g_vramSurf)[26])(g_vramSurf, dc);
    }
    dr[0] = 8; dr[1] = 8; dr[2] = 8 + VR_W; dr[3] = 8 + 40;
    o_Blt(back, dr, g_vramSurf, NULL, 0x1000000, NULL);
}

/* v0.34: the finished picture of the game before anything is shown on top: texture filter for the next frame, brightness, own crosshair */
static int g_newDD;                                              /* a new primary surface was created */
static void pictureFrame(void* back) {
    static void* last;
    void* dev;
    u32 d[31];
    if (!g_dd || !o_CreateSurface || !o_Blt) return;
    memset(d, 0, sizeof(d)); d[0] = 124;
    if (((PFN_GetSurfDesc)(*(void***)back)[22])(back, d) != 0 || !d[2] || !d[3]) return;
    g_surfH = (int)d[2]; g_surfW = (int)d[3];
    crossHideGame(g_cross != CR_GAME || g_photo);
    dev = gameDevice();
    if (!dev || ((PFN_IsLost)(*(void***)back)[24])(back) != 0) return;
    if (dev != last || g_newDD) {                                /* new Direct3D device (Alt+Tab, resolution): what failed on the old one is tried again */
        last = dev; g_newDD = 0;
        g_gamFail = g_gamBad = 0;
        if (g_anisoMax < 2) { g_anisoMax = g_capsBad = 0; g_tssVt = NULL; }
    }
    if (filterTick(dev)) g_gamFail = g_gamBad = 0;
    if (gammaOn() && !g_gamFail) gammaPass(dev, back, d);
    if (g_cross >= CR_DOT && !g_photo && crossShown()) {
        float x, y;
        crossMiddle(&x, &y);
        g_nbv = g_nqv = g_ncv = 0;
        crossGeometry(x, y, (float)g_surfH / 1080.0f);
        d3dFlush(dev);
    }
}

/* photo mode: the keys in two lines at the bottom of the screen, menu font (at most MENU_COLS columns, like the menu panel) */
static int photoHelpOn(void) { return g_photo && g_phHelpOn && g_shotReq != 1; }
static void photoHelpGeometry(void) {
    char t[2][128];
    int i, n, w, cw = g_cwBig, rh = g_bigPx + g_bigPx / 8, pad = g_bigPx / 2, x, y = g_surfH - 2 * rh - 3 * pad;
    s_cpy(t[0], TR("WASD = bewegen  |  Leer/C = hoch/runter  |  Shift/Strg = schnell/langsam  |  Maus = Blick",
                   "WASD = move  |  Space/C = up/down  |  Shift/Ctrl = fast/slow  |  Mouse = look  |  Q/E = tilt"));
    s_cpy(t[1], TR("Q/E = neigen  |  Rad = Zoom (", "Wheel = zoom (H-FOV ")); catDeg(t[1], g_ph.fov, ")");
    s_cat(t[1], TR("  |  R = Start  |  F9 = Bild  |  H = Hilfe  |  Esc = Ende", "  |  R = start view  |  F9 = picture  |  H = hide this  |  Esc = end"));
    n = s_len(t[0]) > s_len(t[1]) ? s_len(t[0]) : s_len(t[1]);
    w = n * cw; x = (g_surfW - w) / 2;
    if (x < 0) x = 0;
    bvQuad(x - pad, y - pad, x + w + pad, y + 2 * rh + pad, 0xC0101010);
    g_bigText = 1;
    for (i = 0; i < 2; i++) qTextS((float)(x + (n - s_len(t[i])) * cw / 2), (float)(y + i * rh), t[i], C_LIGHT);
    g_bigText = 0;
}

/* ---------------- frame time display (v0.35) ----------------
   perfTick measures once per frame, right before the picture goes to the screen (after the FPS limit). Two stores:
   - graph: one column per PF_COLMS milliseconds with the shortest and longest frame time in it, so no spike gets lost
   - statistics: the last 60 s of play, as a list plus a histogram in steps of 0.01 ms. Menus, loading screens, photo mode,
     a window in the background and the first second after them do not count */
#define PF_COLS  1024
#define PF_COLMS 25.0f
#define PF_RING  65535                     /* fits the u16 counters of the histogram */
#define PF_BINS  100001                    /* 0..1000 ms */
#define PF_SPAN  6000000u                  /* 60 s */
static float g_pfLo[PF_COLS], g_pfHi[PF_COLS];                  /* hi 0 = nothing measured */
static int   g_pfCol;                                           /* column being filled */
static float g_pfColT;
static u32   g_pfRing[PF_RING], g_pfPos, g_pfN, g_pfSum;
static u16   g_pfHist[PF_BINS];
static float g_pfAvg, g_pfLow1, g_pfLow01, g_pfMax;             /* FPS, FPS, FPS, ms; 0 = not enough frames yet */
static int   g_pfFresh;                                         /* 1 = values are up to date */

static void perfReset(void) {
    memset(g_pfHist, 0, sizeof(g_pfHist));
    g_pfPos = g_pfN = g_pfSum = 0;
    g_pfFresh = 0;
}
static void perfDrop(void) {                                    /* oldest frame leaves the statistics */
    u32 o = g_pfRing[(g_pfPos + PF_RING - g_pfN) % PF_RING];
    g_pfHist[o]--; g_pfSum -= o; g_pfN--;
}
static void perfCount(float ms) {
    u32 v = (u32)(ms * 100.0f + 0.5f);
    if (v < 1) v = 1;
    if (v >= PF_BINS) v = PF_BINS - 1;
    if (g_pfN >= PF_RING) perfDrop();
    g_pfRing[g_pfPos] = v; g_pfPos = (g_pfPos + 1) % PF_RING;
    g_pfHist[v]++; g_pfSum += v; g_pfN++;
    while (g_pfSum > PF_SPAN && g_pfN > 1) perfDrop();
}
static void perfColumn(float ms) {
    int i;
    if (ms > 1000.0f) {                                         /* loading, Alt+Tab: a gap, no measurement */
        for (i = 0; i < 4; i++) { g_pfCol = (g_pfCol + 1) % PF_COLS; g_pfLo[g_pfCol] = g_pfHi[g_pfCol] = 0; }
        g_pfColT = 0;
        return;
    }
    if (g_pfHi[g_pfCol] <= 0.0f) g_pfLo[g_pfCol] = g_pfHi[g_pfCol] = ms;
    else { if (ms < g_pfLo[g_pfCol]) g_pfLo[g_pfCol] = ms; if (ms > g_pfHi[g_pfCol]) g_pfHi[g_pfCol] = ms; }
    for (g_pfColT += ms; g_pfColT >= PF_COLMS; g_pfColT -= PF_COLMS) {      /* a long frame is as wide as it was long */
        g_pfCol = (g_pfCol + 1) % PF_COLS;
        g_pfLo[g_pfCol] = g_pfHi[g_pfCol] = g_pfColT - PF_COLMS >= PF_COLMS ? ms : 0.0f;
    }
}
static int perfPlaying(void) {                                  /* level running and in front: loaded, not menu, loading, finished, level change, video, end */
    return (*(volatile u32*)ADDR_APPSTATE & 0x00CE1008u) == 0x40000u && !g_photo && g_hwnd && GetForegroundWindow() == g_hwnd;
}
static void perfFrame(float ms, int playing) {
    static float calm;
    if (ms < 0.001f) return;
    perfColumn(ms);
    if (!playing || ms > 1000.0f) { calm = 0; return; }
    if (calm < 1000.0f) { calm += ms; return; }
    perfCount(ms);
}
static void perfTick(void) {
    static double freq, last;
    double now = qpcNowD();
    if (freq <= 0) { u32 li[2]; QueryPerformanceFrequency(li); freq = (double)li[1] * 4294967296.0 + (double)li[0]; }
    if (last > 0 && freq > 0) perfFrame((float)((now - last) * 1000.0 / freq), perfPlaying());
    last = now;
}
/* average FPS of the slowest part of all frames (1/div); 0 = too few frames for that */
static float perfLow(u32 div) {
    u32 want = g_pfN / div, left = want, sum = 0;
    int i;
    if (!want) return 0;
    for (i = PF_BINS - 1; i > 0 && left; i--) { u32 c = g_pfHist[i]; if (c > left) c = left; sum += c * (u32)i; left -= c; }
    return sum ? (float)want * 100000.0f / (float)sum : 0;
}
static void perfStats(void) {                                   /* twice a second */
    static u32 next;
    u32 now = GetTickCount();
    int i;
    if (g_pfFresh && (int)(now - next) < 0) return;
    g_pfFresh = 1; next = now + 500;
    g_pfAvg = g_pfN && g_pfSum ? (float)g_pfN * 100000.0f / (float)g_pfSum : 0;
    g_pfLow1 = perfLow(100); g_pfLow01 = perfLow(1000);
    for (i = PF_BINS - 1; i > 0 && !g_pfHist[i]; i--) {}
    g_pfMax = (float)i / 100.0f;
}
static int  perfOn(void) { return g_perf && !g_photo; }
static int  perfCw(void) { return g_perfBig ? g_cwBig : g_cw; }
static int  perfRh(void) { return g_perfBig ? g_bigPx + g_bigPx / 8 : 18; }
static int  perfPad(void) { return g_perfBig ? g_bigPx / 2 : 8; }
#define PF_CHARS 35
static int  perfW(void) { return PF_CHARS * perfCw() + 2 * perfPad(); }
static int  perfH(void) { return (g_perf == PF_GRAPH ? 7 : 3) * perfRh() + (g_perf == PF_GRAPH ? 3 : 2) * perfPad(); }
static void perfText(int x, int y, const char* name, const char* val, int cols, u32 c) {       /* value right-aligned */
    qTextS((float)x, (float)y, name, C_LIGHT);
    qTextS((float)(x + (cols - s_len(val)) * perfCw()), (float)y, val, c);
}
static void perfNum(char* o, float v) { if (v > 0) s_dec(o, (int)(v + 0.5f)); else s_cpy(o, "-"); }
static void perfMs(char* o, float v) { if (v > 0) { s_flt1(o, v); s_cat(o, " ms"); } else s_cpy(o, "-"); }
static void perfGeometry(int infoShown) {
    static const int tops[] = { 6, 10, 16, 20, 30, 40, 50, 60, 80, 100, 150, 200, 300, 500, 1200 };
    int cw = perfCw(), rh = perfRh(), pad = perfPad(), w = perfW(), h = perfH(), x, y, i, k, gx, gy, gw, gh, top, th;
    float mx = 0, ref;
    char t[24];
    perfStats();
    x = g_perfPos & 1 ? g_surfW - 8 - w : 8;
    y = g_perfPos & 2 ? g_surfH - 8 - h : g_perfPos == 0 && infoShown ? 56 : 8;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    bvQuad(x, y, x + w, y + h, 0xC0101010);
    g_bigText = g_perfBig;
    x += pad; y += pad;
    perfNum(t, (float)g_fpsShown);  perfText(x, y, "FPS", t, 14, C_YELLOW);
    perfMs(t, g_frameMs);           perfText(x + 17 * cw, y, TR("Bild", "Frame"), t, 18, C_YELLOW);
    perfNum(t, g_pfAvg);            perfText(x, y + rh, TR("Mittel", "Average"), t, 14, C_WHITE);
    perfMs(t, g_pfMax);             perfText(x + 17 * cw, y + rh, TR("Maximum", "Longest"), t, 18, C_WHITE);
    perfNum(t, g_pfLow1);           perfText(x, y + 2 * rh, "1% low", t, 14, C_WHITE);
    perfNum(t, g_pfLow01);          perfText(x + 17 * cw, y + 2 * rh, "0.1% low", t, 18, C_WHITE);
    if (g_perf == PF_GRAPH) {
        gx = x; gy = y + 3 * rh + pad; gw = PF_CHARS * cw; gh = 4 * rh;
        if (gw > PF_COLS - 8) gw = PF_COLS - 8;
        th = g_surfH / 1080; if (th < 1) th = 1;
        for (i = 0; i < gw; i++) { float v = g_pfHi[(g_pfCol + PF_COLS - i) % PF_COLS]; if (v > mx) mx = v; }
        ref = g_pfAvg > 0 ? 1000.0f / g_pfAvg : g_frameMs;       /* the usual frame time */
        for (k = 0; k < 14 && ((float)tops[k] < mx * 1.05f || (float)tops[k] < ref * 1.4f); k++) {}
        top = tops[k];
        bvQuad(gx, gy, gx + gw, gy + gh, 0x90000000);
        bvQuad(gx, gy, gx + gw, gy + 1, 0xFF405870);
        bvQuad(gx, gy + gh / 2, gx + gw, gy + gh / 2 + 1, 0xFF405870);
        bvQuad(gx, gy + gh - 1, gx + gw, gy + gh, 0xFF405870);
        for (i = 0; i < gw; i++) {                               /* newest column on the right */
            int c = (g_pfCol + PF_COLS - i) % PF_COLS, p = (c + PF_COLS - 1) % PF_COLS, y0, y1;
            float nx = i ? g_pfHi[(c + 1) % PF_COLS] : 0;
            float lo = g_pfLo[c], hi = g_pfHi[c];
            u32 col = ref > 0 && hi > ref * 2.5f ? 0xFFFF5040 : ref > 0 && hi > ref * 1.5f ? 0xFFFFC030 : 0xFF50F050;
            if (hi <= 0) continue;
            if (g_pfHi[p] > 0 && g_pfHi[p] < lo) lo = g_pfHi[p];      /* the higher one reaches down to its neighbours: no gaps in the line */
            if (nx > 0 && nx < lo) lo = nx;
            y0 = gy + gh - 1 - (int)(hi * (float)(gh - 2) / (float)top + 0.5f);
            y1 = gy + gh - 1 - (int)(lo * (float)(gh - 2) / (float)top + 0.5f) + th;
            if (y0 < gy) y0 = gy;
            if (y1 > gy + gh) y1 = gy + gh;
            bvQuad(gx + gw - 1 - i, y0, gx + gw - i, y1, col);
        }
        t[0] = 0; catDec(t, top); s_cat(t, " ms");
        qTextS((float)(gx + 3), (float)(gy + 1), t, C_GREY);
        t[0] = 0; catDec(t, top / 2);
        qTextS((float)(gx + 3), (float)(gy + gh / 2 + 1), t, C_GREY);
    }
    g_bigText = 0;
}

static void overlayFrame(void* back) {
    void* dev;
    int info, perf;
    if (!g_dd || !o_CreateSurface || !o_Blt) return;
    if (!g_diState) diHook();
    g_subBotPrev = g_subBotCur; g_subBotCur = 0.0f;
    if (g_lastMenu >= 0 && inMenu() != g_lastMenu && (menuFovOn() || g_lastMenu != inMenu())) fovRebuild();   /* v0.26: menu <-> game */      /* v0.25: subtitle block bottom of the frame just drawn */
    infoUpdate();
    shotTick();
    if (g_menu) menuInput();
    hudApply();
    info = g_vram && !g_photo;                             /* photo mode: nothing but its own help */
    perf = perfOn();
    if (!info && !perf && !g_menu && !noteOn() && !photoHelpOn()) return;
    dev = gameDevice();
    if (g_menu || g_photo || !g_bigPx) g_bigWant = menuPx();
    if (dev) buildFont();
    g_nbv = g_nqv = g_ncv = 0;
    if (dev && g_fontTex) {
        Panel q;
        if (perf) { perfGeometry(info); perf = d3dFlush(dev); g_nbv = g_nqv = 0; }      /* on its own: the menu keeps the whole buffers and covers it */
        if (g_menu) { buildMenu(); layout(g_cwBig, g_bigPx + g_bigPx / 8, g_bigPx * 2 / 3, g_bigPx / 2, &q); }
        if (info) {
            int w1 = s_len(g_info1), w2 = s_len(g_info2), w = (w1 > w2 ? w1 : w2) * g_cw + 16;
            if (!g_menu || q.x >= 8 + w || q.y >= 8 + 2 * 18 + 6) {      /* small screen: the menu covers it (same text in its status line) */
                addQuad(g_bv, &g_nbv, MAXBV, 8, 8, (float)(8 + w), 8 + 2 * 18 + 6, 0xC0101010);
                qTextS(14, 11, g_info1, 0x0080FFFF);
                qTextS(14, 29, g_info2, 0x00C0C0C0);
            }
        }
        if (!g_menu && noteOn()) {                             /* open menu: shown in its help line */
            float y0 = (info ? 56.0f : 8.0f) + (perf && g_perfPos == 0 ? (float)(perfH() + 6) : 0.0f);
            addQuad(g_bv, &g_nbv, MAXBV, 8, y0, (float)(8 + s_len(g_note) * g_cw + 16), y0 + 24, 0xC0101010);
            qTextS(14, y0 + 3, g_note, g_noteBad ? C_ORANGE : C_GREEN);
        }
        if (photoHelpOn()) photoHelpGeometry();
        if (g_menu) { menuGeometry(&q); cursorGeometry(); }
        if ((perf && !g_nbv && !g_nqv) || d3dFlush(dev)) { g_menuVis = g_menu; return; }
    }
    g_menuVis = 0;                                         /* menu not on screen: mouse and keys stay with the game */
    if (info) infoDrawGdi(back);                          /* fallback */
}

/* ---------------- FPS limit (same method as the trainer up to v2.8) ----------------
   called once per present: QPC deadline, Sleep(1) while more than 2 ms remain, then a short busy wait;
   timer resolution 1 ms (winmm timeBeginPeriod, loaded dynamically) */
static double qpcNowD(void) { u32 li[2]; QueryPerformanceCounter(li); return (double)li[1] * 4294967296.0 + (double)li[0]; }
static void fpsLimit(void) {
    static double freq, next;
    static int tbp;
    int fps = (int)(g_fpsLim + 0.5f);
    double now, period;
    if (fps <= 0) { next = 0; return; }
    if (freq == 0) { u32 li[2]; QueryPerformanceFrequency(li); freq = (double)li[1] * 4294967296.0 + (double)li[0]; if (freq <= 0) return; }
    if (!tbp) {
        typedef u32 (WINAPI *PFN_TBP)(u32);
        void* h = LoadLibraryA("winmm.dll");
        PFN_TBP f = h ? (PFN_TBP)GetProcAddress(h, "timeBeginPeriod") : NULL;
        tbp = 1;
        if (f) f(1);
    }
    period = freq / (double)fps;
    now = qpcNowD();
    if (next == 0 || now - next > period * 4) next = now;
    while (now < next) {
        if ((next - now) * 1000.0 / freq > 2.0) Sleep(1);
        now = qpcNowD();
    }
    next += period;
}
static void fpsSave(void) {
    char v[16];
    s_dec(v, (int)(g_fpsLim + 0.5f));
    WritePrivateProfileStringA("Graphics", "FPSLimit", v, g_iniPath);
    g_ovRefresh = 1;
}
/* keys: F6 menu, F9 screenshot, F12 info line, Ctrl+F12 frame time display, Shift+F12 photo mode, Num/ FPS limit, Ins/Home/Del = H-FOV, with Shift = V-FOV, with Ctrl = both.
   Photo mode: only F9 (always the game picture only), Shift+F12 and its own keys (photoTick) */
static void fovKeys(void) {
    static int prevF12, prevF6, prevF9, prevDiv, held[3];
    static const int vk[3] = { 0x2D /*Ins*/, 0x24 /*Home*/, 0x2E /*Del*/ };
    int focus = g_hwnd && GetForegroundWindow() == g_hwnd, i, d;
    int shift = (GetAsyncKeyState(0x10) & 0x8000) != 0, ctrl = (GetAsyncKeyState(0x11) & 0x8000) != 0;
    d = (GetAsyncKeyState(0x7B /*F12*/) & 0x8000) != 0;
    if (d && !prevF12 && focus) { if (shift) { if (g_photo) photoEnd("Shift+F12"); else photoStart(); } else if (g_photo) {} else if (ctrl) itemStep(M_PERF, 1); else infoToggle(); }
    prevF12 = d;
    d = (GetAsyncKeyState(0x75 /*F6*/) & 0x8000) != 0;
    if (d && !prevF6 && focus && !g_photo) menuOpen(!g_menu);
    prevF6 = d;
    d = (GetAsyncKeyState(0x78 /*F9*/) & 0x8000) != 0;
    if (d && !prevF9 && focus && !keyDown(0x12)) g_shotReq = shift || g_photo ? 2 : 1;      /* Alt+F9 belongs to the graphics driver's recorder */
    prevF9 = d;
    if (g_escHold) { if (keyDown(0x1B)) g_escHold = 3; else g_escHold--; }
    if (g_photo) photoTick(focus);
    else if (g_menu && focus) navTick();
    d = (GetAsyncKeyState(0x6F) & 0x8000) != 0;                      /* Num/ steps through the FPS presets (was the trainer's key) */
    if (d && !prevDiv && focus && !g_photo) itemStep(M_FPSPRE, 1);
    prevDiv = d;
    for (i = 0; i < 3; i++) {
        d = focus && !g_photo && (GetAsyncKeyState(vk[i]) & 0x8000) != 0;
        if (!d) { held[i] = 0; continue; }
        if (i == 2 && g_menu && !shift && !ctrl) continue;                          /* open menu: Del = default of the selected line */
        held[i]++;
        if (held[i] != 1 && (i == 2 || held[i] < 20 || (held[i] % 3))) continue;   /* auto-repeat after 20 frames */
        if (ctrl) { if (i == 2) { g_fovH = 0; g_fovV = 0; } else fovStepBoth(i == 0 ? -g_bothStep : g_bothStep); }
        else if (shift) { if (i == 2) g_fovV = 0; else fovStepV(i == 0 ? -1.0f : 1.0f); }
        else { if (i == 2) g_fovH = 0; else { fovFreezeV(); fovStepH(i == 0 ? -1.0f : 1.0f); } }
        fovApply();
    }
}

/* the game presents with BltFast(primary, x, y, backbuffer) (0x4BBC55): turn it into a stretching Blt */
static HRESULT presentFast(void* This, u32 x, u32 y, void* src, int* sr, u32 tr) {
    int r[4];
    if (This == g_primary && src && g_winW && (g_winW != g_gameW || g_winH != g_gameH) && clientScreenRect(r)) {
        static int logged;
        if (!logged++) {
            char t[128], n[16];
            s_cpy(t, "Present (BltFast) stretched to "); s_dec(n, r[2] - r[0]); s_cat(t, n); s_cat(t, "x"); s_dec(n, r[3] - r[1]); s_cat(t, n);
            logS(t);
        }
        return o_Blt(This, r, src, sr, 0x01000000 /*DDBLT_WAIT*/, NULL);
    }
    return o_BltFast(This, x, y, src, sr, tr);
}
static HRESULT WINAPI h_BltFast(void* This, u32 x, u32 y, void* src, int* sr, u32 tr) {
    HRESULT hr;
    if (This != g_primary || !src) return presentFast(This, x, y, src, sr, tr);
    fovKeys();
    pictureFrame(src);
    if (g_shotReq == 2) shotTake(src);                         /* game picture only: no menu, info line or trainer display yet */
    overlayFrame(src); fpsLimit(); perfTick();
    hr = presentFast(This, x, y, src, sr, tr);                 /* the trainer draws in here (its hook lies below this one) */
    if (g_shotReq == 1) shotTake(src);
    return hr;
}
static HRESULT WINAPI h_Blt(void* This, int* dst, void* src, int* srcRect, u32 flags, void* fx) {
    if (This == g_primary && src && g_hwnd && g_winW && (g_winW != g_gameW || g_winH != g_gameH)) {
        int r[4], pt[2];
        if (GetClientRect(g_hwnd, r) && r[2] > 0 && r[3] > 0) {
            static int logged;
            pt[0] = 0; pt[1] = 0; ClientToScreen(g_hwnd, pt);
            r[0] = pt[0]; r[1] = pt[1]; r[2] += pt[0]; r[3] += pt[1];
            if (!logged++) {
                char t[128], n[16];
                s_cpy(t, "Image stretched to "); s_dec(n, r[2] - r[0]); s_cat(t, n); s_cat(t, "x"); s_dec(n, r[3] - r[1]); s_cat(t, n);
                logS(t);
            }
            return o_Blt(This, r, src, srcRect, flags, fx);
        }
    }
    return o_Blt(This, dst, src, srcRect, flags, fx);
}

static HRESULT WINAPI h_CreateSurface(void* dd, void* desc, void** out, void* outer) {
    HRESULT hr = o_CreateSurface(dd, desc, out, outer);
    u32* d = (u32*)desc;
    u32 caps = d ? d[26] : 0;
    if (hr == (HRESULT)0x8876017C && d && (caps & 0x00800000u) && (caps & 0x4000u)) {
        /* Direct3D's internal execute/vertex buffer did not fit into "video memory" (DirectDraw emulation
           reports a small heap at high resolutions): build it in system memory instead */
        static int n;
        if (!n++) logVidMem(dd, "Execute buffer does not fit");
        d[26] = (caps & ~(0x4000u | 0x10000000u | 0x08000000u)) | 0x800u;
        hr = o_CreateSurface(dd, desc, out, outer);
        d[26] = caps;
        if (n <= 3) { char t[96], h[16]; s_cpy(t, "  -> retried in system memory, hr "); s_hex(h, (u32)hr); s_cat(t, h); logS(t); }
        return hr;
    }
    if (g_d3dimFix && (caps & 0x2000)) patchD3DIM(GetModuleHandleA("d3dim700.dll"));
    if (hr == 0 && d && out && *out && (caps & 0x200)) {
        void** vt = *(void***)*out;
        char t[160], n[16];
        g_primary = *out;
        g_dd = dd;
        g_newDD = 1;
        s_cpy(t, "Primary "); s_hex(n, (u32)*out); s_cat(t, n); s_cat(t, " vtable "); s_hex(n, (u32)vt); s_cat(t, n);
        s_cat(t, " Blt before "); s_hex(n, (u32)vt[5]); s_cat(t, n);
        patchSlot(vt, 5, (void*)h_Blt, (void**)&o_Blt);
        patchSlot(vt, 7, (void*)h_BltFast, (void**)&o_BltFast);
        s_cat(t, " after "); s_hex(n, (u32)vt[5]); s_cat(t, n);
        logS(t);
    }
    /* log primary / back buffer / z-buffer / render targets and every failure */
    if (d && (hr != 0 || (caps & (0x200 | 0x4 | 0x20000 | 0x2000)) || ((d[1] & 6) == 6 && d[3] * d[2] >= 1024u * 768u))) {
        char t[160], n[16];
        s_cpy(t, "CreateSurface ");
        if (d[1] & 4) { s_dec(n, (int)d[3]); s_cat(t, n); }
        s_cat(t, "x");
        if (d[1] & 2) { s_dec(n, (int)d[2]); s_cat(t, n); }
        s_cat(t, " caps "); s_hex(n, caps); s_cat(t, n);
        s_cat(t, " hr "); s_hex(n, (u32)hr); s_cat(t, n);
        logS(t);
    }
    return hr;
}


/* ---- probe (diagnostics): D3D device caps + how much 3D video memory can really be allocated ---- */
typedef HRESULT (WINAPI *PFN_QI)(void*, const u32*, void**);
typedef u32     (WINAPI *PFN_Rel)(void*);
typedef HRESULT (WINAPI *PFN_SetCoop)(void*, void*, u32);
typedef HRESULT (WINAPI *PFN_EnumDev)(void*, void*, void*);
static const u32 IID_IDirect3D7_[4] = { 0xF5049E77, 0x11D24861, 0xA00007A4, 0xA82906C9 };
static HRESULT WINAPI devEnumCb(char* descr, char* name, u32* d, void* ctx) {
    char t[200], n[16];
    (void)ctx;
    s_cpy(t, "  D3D device: "); if (name && !IsBadReadPtr(name, 1)) s_cat(t, name);
    s_cat(t, "  max texture "); s_dec(n, (int)d[33]); s_cat(t, n); s_cat(t, "x"); s_dec(n, (int)d[34]); s_cat(t, n);
    s_cat(t, "  render bits "); s_hex(n, d[29]); s_cat(t, n);
    s_cat(t, "  Z bits "); s_hex(n, d[30]); s_cat(t, n);
    (void)descr;
    logS(t);
    return 1;
}
static void probe(void* dd) {
    void* d3d = NULL;
    void* surf[64];
    u32 d[31];
    int i, n = 0, sz;
    char t[160], h[16];
    if (((PFN_QI)(*(void***)dd)[0])(dd, IID_IDirect3D7_, &d3d) == 0 && d3d) {
        ((PFN_EnumDev)(*(void***)d3d)[3])(d3d, (void*)devEnumCb, NULL);
        ((PFN_Rel)(*(void***)d3d)[2])(d3d);
    }
    if (((PFN_SetCoop)(*(void***)dd)[20])(dd, NULL, 0x8 /*DDSCL_NORMAL*/) != 0) { logS("  Test: SetCooperativeLevel failed"); return; }
    /* render-target sized surfaces: which sizes does the 3D hardware accept? */
    {
        static const int ws[] = { 2048, 2560, 3440, 4096 };
        for (i = 0; i < 4; i++) {
            void* s1 = NULL; HRESULT hr;
            memset(d, 0, sizeof(d));
            d[0] = 124; d[1] = 0x1 | 0x2 | 0x4; d[2] = 1440; d[3] = (u32)ws[i];
            d[26] = 0x40 | 0x2000 | 0x4000;            /* OFFSCREENPLAIN | 3DDEVICE | VIDEOMEMORY */
            hr = o_CreateSurface(dd, d, &s1, NULL);
            s_cpy(t, "  Test 3D surface "); s_dec(h, ws[i]); s_cat(t, h); s_cat(t, "x1440 hr "); s_hex(h, (u32)hr); s_cat(t, h);
            logS(t);
            if (s1) ((PFN_Rel)(*(void***)s1)[2])(s1);
        }
    }
    /* 3D video memory: allocate 1024x1024x32 (4 MB) blocks until it fails */
    for (sz = 0; n < 64; n++) {
        memset(d, 0, sizeof(d));
        d[0] = 124; d[1] = 0x1 | 0x2 | 0x4; d[2] = 1024; d[3] = 1024;
        d[26] = 0x40 | 0x2000 | 0x4000;
        surf[n] = NULL;
        if (o_CreateSurface(dd, d, &surf[n], NULL) != 0 || !surf[n]) break;
        sz += 4;
    }
    s_cpy(t, "  Test: 3D video memory that can be allocated: at least "); s_dec(h, sz); s_cat(t, h); s_cat(t, n >= 64 ? "+ MB (test limit)" : " MB");
    logS(t);
    for (i = 0; i < n; i++) if (surf[i]) ((PFN_Rel)(*(void***)surf[i])[2])(surf[i]);
}

static HRESULT WINAPI h_DDCreateEx(void* guid, void** dd, void* iid, void* outer) {
    HRESULT hr = o_DDCreateEx(guid, dd, iid, outer);
    if (hr == 0 && dd && *dd) {
        void** vt = *(void***)*dd;
        patchSlot(vt, 8, (void*)h_EnumModes, (void**)&o_EnumModes);
        patchSlot(vt, 6, (void*)h_CreateSurface, (void**)&o_CreateSurface);
        { static int n; if (n++ < 6) logVidMem(*dd, "DirectDrawCreateEx"); }
        {   /* one-time diagnostics on a separate DirectDraw object of the same adapter */
            static int probed;
            void* pdd = NULL;
            if (!probed && g_diag) {
                probed = 1;
                logS("Test (diagnostics) on a separate DirectDraw object:");
                if (o_DDCreateEx(guid, &pdd, iid, NULL) == 0 && pdd) { probe(pdd); ((PFN_Rel)(*(void***)pdd)[2])(pdd); }
            }
        }
    }
    return hr;
}

/* ---- Hor+ widescreen field of view ---- */
/* 4:3 horizontal FOV -> horizontal FOV for this aspect (height/width), same vertical FOV */
static float horPlus(float fov43, float aspect) {
    return 2.0f * f_atan(f_tan(fov43 * 0.5f * DEG2RAD) * 0.75f / aspect) / DEG2RAD;
}

/* SetFov hook: every caller passes 4:3 values (game 75, crossbow zoom, trainer slider). We build the
   camera with the Hor+ value for the real aspect, but leave the 4:3 value in cam+0x14C, so all game
   code that reads it (zoom start/restore, "zoomed < 50" checks, trainer) keeps its original meaning. */
static u8 g_tramp[16];                     /* original first 10 bytes + jmp back */
/* The projection matrix is built at 0x4BFA20 from cam+0x14C (horizontal) and cam+0x150 (vertical).
   cam+0x14C keeps the 4:3 value for the game logic, so the projection read at 0x4BFA27
   (mov edx,[eax+0x14C]) is redirected to a stub that returns the real horizontal FOV for that camera,
   as long as cam+0x14C still holds the value our SetFov hook left there. */
#define NPROJ 4
u32 g_pjCam[NPROJ], g_pj43[NPROJ], g_pjReal[NPROJ];
__asm__(".globl _projStub\n_projStub:\n"
        "\tmovl 0x14c(%eax), %edx\n"
        "\tpushl %esi\n"
        "\txorl %esi, %esi\n"
        "1:\tcmpl _g_pjCam(,%esi,4), %eax\n\tjne 2f\n\tcmpl _g_pj43(,%esi,4), %edx\n\tjne 2f\n"
        "\tmovl _g_pjReal(,%esi,4), %edx\n\tpopl %esi\n\tret\n"
        "2:\tincl %esi\n\tcmpl $4, %esi\n\tjb 1b\n"
        /* v0.23: no pointer match -> copy of a known camera (mirror cameras are 0x20C-byte copies of the
           main camera, 0x51E259/0x51E30A): same 4:3 value in +0x14C -> same real value */
        "\txorl %esi, %esi\n"
        "3:\tcmpl $0, _g_pjCam(,%esi,4)\n\tje 4f\n\tcmpl _g_pj43(,%esi,4), %edx\n\tjne 4f\n"
        "\tmovl _g_pjReal(,%esi,4), %edx\n\tpopl %esi\n\tret\n"
        "4:\tincl %esi\n\tcmpl $4, %esi\n\tjb 3b\n"
        "\tpopl %esi\n\tret\n");
void projStub(void);
/* same lookup for "fld dword [ecx+0x14C]" (camera in ecx): SetNearPlane 0x56A250 (every frame, rebuilds
   the culling frustum and the screen scale +0x158/+0x15C) and SetAspect 0x569EF0 */
__asm__(".globl _fldStub\n_fldStub:\n"
        "\tpushl %edx\n\tpushl %eax\n"
        "\tmovl %ecx, %eax\n"
        "\tcall _projStub\n"
        "\tpushl %edx\n\tflds (%esp)\n\taddl $4, %esp\n"
        "\tpopl %eax\n\tpopl %edx\n\tret\n");
void fldStub(void);
static void pjRemember(void* cam, float f43, float real) {
    static int next;
    int i;
    for (i = 0; i < NPROJ; i++) if (g_pjCam[i] == (u32)cam) break;
    if (i == NPROJ) { i = next; next = (next + 1) % NPROJ; }
    g_pjCam[i] = 0;                          /* invalidate while writing */
    g_pj43[i] = *(u32*)&f43; g_pjReal[i] = *(u32*)&real;
    g_pjCam[i] = (u32)cam;
}
static float camRealH(u8* cam) {           /* v0.30: same lookup as projStub */
    u32 v = *(u32*)(cam + 0x14C);
    int i;
    for (i = 0; i < NPROJ; i++) if (g_pjCam[i] == (u32)cam && g_pj43[i] == v) return *(float*)&g_pjReal[i];
    for (i = 0; i < NPROJ; i++) if (g_pjCam[i] && g_pj43[i] == v) return *(float*)&g_pjReal[i];
    return *(float*)(cam + 0x14C);
}
static int g_projHooked;
static void hookProjection(void) {
    static const u8 orig[6] = { 0x8B, 0x90, 0x4C, 0x01, 0x00, 0x00 };
    u8* f = (u8*)0x004BFA27;
    u32 old, i;
    if (IsBadReadPtr(f, 6)) return;
    for (i = 0; i < 6; i++) if (f[i] != orig[i]) { logS("Projection: unexpected code - not patched"); return; }
    VirtualProtect(f, 6, 0x40, &old);
    f[0] = 0xE8; *(u32*)(f + 1) = (u32)projStub - (u32)(f + 5); f[5] = 0x90;
    VirtualProtect(f, 6, old, &old);
    g_projHooked = 1;
    logS("Projection: the camera's horizontal FOV is really used now (0x4BFA27)");
    {   /* frustum / screen scale: SetNearPlane 0x56A250 and SetAspect 0x569EF0 start with fld [ecx+0x14C] */
        static const u32 sites[2] = { 0x0056A250u, 0x00569EF0u };
        static const u8 fo[6] = { 0xD9, 0x81, 0x4C, 0x01, 0x00, 0x00 };
        int k;
        for (k = 0; k < 2; k++) {
            u8* g = (u8*)sites[k];
            if (IsBadReadPtr(g, 6)) continue;
            for (i = 0; i < 6; i++) if (g[i] != fo[i]) break;
            if (i < 6) { logS("Frustum: unexpected code - place not patched"); continue; }
            VirtualProtect(g, 6, 0x40, &old);
            g[0] = 0xE8; *(u32*)(g + 1) = (u32)fldStub - (u32)(g + 5); g[5] = 0x90;
            VirtualProtect(g, 6, old, &old);
        }
        logS("Frustum: view frustum and screen scale use the real horizontal FOV (0x56A250, 0x569EF0)");
    }
}
typedef void (__thiscall *PFN_SetFov)(void* cam, float fov);
static void __thiscall h_SetFov(void* cam, float fov) {
    u8* c = (u8*)cam;
    float a = *(float*)ADDR_CAM_ASPECT, real = fov, def = 75.0f;   /* screen aspect (not cam+0x154: the V slider changes it) */
    int wide = a > 0.15f && a < 0.749f;
    int menu = inMenu();
    float eh = g_fovH, ev = g_fovV;
    if (menu && menuFovOn()) { eh = g_fovMH; ev = g_fovMV; }     /* v0.26: own values for the menu scene */
    if (cam == *(void**)ADDR_CAMERA_P) g_lastMenu = menu;
    if (wide && fov > 1.0f && fov < 140.0f) { real = horPlus(fov, a); def = horPlus(75.0f, a); }
    if (eh > 1.0f && fov > 1.0f && fov < 140.0f) {          /* FOV slider: scale relative to the standard */
        real = 2.0f * f_atan(f_tan(real * 0.5f * DEG2RAD) * f_tan(eh * 0.5f * DEG2RAD) / f_tan(def * 0.5f * DEG2RAD)) / DEG2RAD;
        if (real > 170.0f) real = 170.0f;
    }
    /* vertical slider: SetFov derives V = 2*atan(tan(H/2) * aspect) from cam+0x154, so a different "aspect"
       gives an independent vertical FOV (image is squashed/stretched). Ratio taken at the slider's H, so the
       crossbow zoom still scales both. */
    if (a > 0.15f && a < 1.5f) {
        float ae = a;
        if (ev > 1.0f) {
            float hn = eh > 1.0f ? eh : def;
            ae = f_tan(ev * 0.5f * DEG2RAD) / f_tan(hn * 0.5f * DEG2RAD);
            if (ae < 0.05f) ae = 0.05f;
            if (ae > 5.0f) ae = 5.0f;
        }
        *(float*)(c + 0x154) = ae;
    }
    ((PFN_SetFov)(void*)g_tramp)(cam, real);
    *(float*)(c + 0x14C) = fov;
    pjRemember(cam, fov, real);
}

static int hookSetFov(void) {
    static const u8 orig[10] = { 0xD9, 0x44, 0x24, 0x04, 0xD8, 0x0D, 0x54, 0x92, 0x5F, 0x00 };
    u8* f = (u8*)FN_CAM_SETFOV;
    u32 old, i;
    if (IsBadReadPtr(f, 10)) return 0;
    for (i = 0; i < 10; i++) if (f[i] != orig[i]) return 0;
    for (i = 0; i < 10; i++) g_tramp[i] = orig[i];
    g_tramp[10] = 0xE9; *(u32*)(g_tramp + 11) = (u32)(f + 10) - (u32)(g_tramp + 15);
    VirtualProtect(g_tramp, sizeof(g_tramp), 0x40, &old);
    VirtualProtect(f, 10, 0x40, &old);
    f[0] = 0xE9; *(u32*)(f + 1) = (u32)h_SetFov - (u32)(f + 5);
    for (i = 5; i < 10; i++) f[i] = 0x90;
    VirtualProtect(f, 10, old, &old);
    return 1;
}

/* ---------------- photo mode (v0.34) ----------------
   The game is paused exactly like with its pause key (0x4AB57D..0x4AB61C): time mode 2, flag 0x4000, sounds held. It goes on
   drawing the level, so its world render 0x51BA50 (scene, camera, flags; called for the main picture at 0x53E075, mirrors are
   drawn from inside with copies of the same camera) gets our position, axes and FOV in the game's own camera, and every byte
   is put back before anything else can read it. 0x4BF4E0 only hands a camera to Direct3D and runs several times per picture.
   HUD, messages and cursor are drawn by the UI function 0x51A620 and nowhere else. Outside of the photo mode both only pass through. */
#define FN_WORLD      0x0051BA50u          /* thiscall(scene, cam, flags), ret 8 */
#define FN_UIDRAW     0x0051A620u          /* thiscall(ui) */
#define FN_CAM_SETPOS 0x0056A440u          /* thiscall(cam, float pos[3]), ret 4: +0x30, normalizes the axes, view matrix at +0x40 */
#define FN_TIMEMODE   0x00510D50u          /* fastcall(mode): 2 = pause key on, 3 = off */
#define FN_SNDPAUSE   0x005118C0u          /* thiscall(sound, on, reason), ret 8; reason 1 = pause key */
#define ADDR_SOUND_P  0x0098E830u
#define ADDR_GAME_P   0x0098E850u          /* +0x28: 1 = single player */
#define CAM_BYTES     0x1FC                /* own data of a camera; behind it are pointers to objects of its own */
#define PH_TURN       (0.05f * DEG2RAD)    /* per mouse step */
typedef u32  (__thiscall *PFN_World)(void* scene, u8* cam, u32 flags);
typedef u32  (__thiscall *PFN_UiDraw)(void* ui);
typedef void (__thiscall *PFN_SetPos)(void* cam, const float* pos);
typedef void (__fastcall *PFN_TimeMode)(u32 mode);
typedef void (__thiscall *PFN_SndPause)(void* sound, u32 on, u32 reason);
static u8     g_wdTramp[16], g_uiTramp[16];
static int    g_phHook;                    /* world render wrapped: photo mode available */
static int    g_phPaused;                  /* the pause is ours */
static double g_phLast, g_phFreq;

static u8* ptrAt(u8* p, u32 ofs) {
    if ((u32)p < 0x10000 || IsBadReadPtr(p + ofs, 4)) return NULL;
    p = *(u8**)(p + ofs);
    return (u32)p < 0x10000 ? NULL : p;
}
static u8* weaponNode(u8* owner) {         /* model of the weapon in the hand of a player or body, see 0x41F2E0 */
    u8* list = ptrAt(owner, 0x1AF);
    u32 i;
    if (!list || IsBadReadPtr(owner + 0x1B3, 4) || (i = *(u32*)(owner + 0x1B3)) >= 64) return NULL;
    return ptrAt(ptrAt(list, i * 4), 0xC0);
}
/* flags (+4, bit 0 = invisible) of weapon, legs and the weapon of the legs; what does not exist is left out */
static int photoNodes(u32** fl) {
    u8 *p = g_phPlayer, *body = ptrAt(p, 0x2DB), *n[3];
    int i, k = 0;
    n[0] = weaponNode(p); n[1] = ptrAt(body, 0xC0); n[2] = body ? weaponNode(body) : NULL;
    for (i = 0; i < 3; i++) if (n[i] && !IsBadReadPtr(n[i] + 4, 4)) fl[k++] = (u32*)(n[i] + 4);
    return k;
}
static u32 __thiscall h_World(void* scene, u8* cam, u32 flags) {
    PFN_World world = (PFN_World)(void*)g_wdTramp;
    u32 save[CAM_BYTES / 4], *fl[3], was[3], r;
    float f43, real;
    union { float f; u32 u; } k;
    int i, n;
    if (cam != g_phCam || !photoOn()) return world(scene, cam, flags);
    memcpy(save, cam, CAM_BYTES);
    f43 = *(float*)(cam + 0x14C); real = camRealH(cam);
    n = g_phWeapon ? photoNodes(fl) : 0;
    for (i = 0; i < n; i++) { was[i] = *fl[i] & 1; *fl[i] |= 1; }
    for (i = 0; i < 9; i++) ((float*)cam)[i / 3 * 4 + i % 3] = g_ph.row[i];
    *(float*)(cam + 0x154) = camAspect();                      /* V-FOV follows, undistorted */
    k.f = g_ph.fov; k.u |= 1;                                  /* a value no other camera has: mirrors find their real FOV by it (projStub) */
    ((PFN_SetFov)(void*)g_tramp)(cam, k.f);
    pjRemember(cam, k.f, k.f);
    ((PFN_SetPos)FN_CAM_SETPOS)(cam, g_ph.pos);
    r = world(scene, cam, flags);
    memcpy(cam, save, CAM_BYTES);
    pjRemember(cam, f43, real);
    while (n-- > 0) *fl[n] = (*fl[n] & ~1u) | was[n];
    return r;
}
static u32 __thiscall h_UiDraw(void* ui) {
    if (g_phHud && photoOn()) return 0;
    return ((PFN_UiDraw)(void*)g_uiTramp)(ui);
}
static int codeIs(u32 addr, const u8* b, int n) {
    int i;
    if (IsBadReadPtr((void*)addr, (u32)n)) return 0;
    for (i = 0; i < n; i++) if (((u8*)addr)[i] != b[i]) return 0;
    return 1;
}
static void hook5(u32 addr, void* fn, u8* tramp) {             /* first 5 bytes = whole instructions without a relative part */
    u8* f = (u8*)addr;
    u32 old, i;
    for (i = 0; i < 5; i++) tramp[i] = f[i];
    tramp[5] = 0xE9; *(u32*)(tramp + 6) = (u32)(f + 5) - (u32)(tramp + 10);
    VirtualProtect(tramp, 16, 0x40, &old);
    VirtualProtect(f, 5, 0x40, &old);
    f[0] = 0xE9; *(u32*)(f + 1) = (u32)fn - (u32)(f + 5);
    VirtualProtect(f, 5, old, &old);
}
static void hookPhoto(void) {
    static const u8 world[]  = { 0x83, 0xEC, 0x3C, 0x55, 0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x28, 0x87, 0x97, 0x00 };
    static const u8 uiDraw[] = { 0xA0, 0x24, 0xE8, 0x98, 0x00, 0x56, 0xA8, 0x01, 0x8B, 0xF1 };
    static const u8 setPos[] = { 0x8B, 0x44, 0x24, 0x04, 0x81, 0xEC, 0x84, 0x00, 0x00, 0x00 };
    static const u8 mode[]   = { 0x51, 0x56, 0x8B, 0xF1, 0x83, 0xFE, 0x01, 0xC7, 0x05 };
    static const u8 snd[]    = { 0x53, 0x8B, 0xD9, 0x57, 0x8B, 0x83, 0xEC, 0x00, 0x00, 0x00 };
    if (!g_fovHooked || !codeIs(FN_WORLD, world, sizeof(world)) || !codeIs(FN_CAM_SETPOS, setPos, sizeof(setPos))
        || !codeIs(FN_TIMEMODE, mode, sizeof(mode)) || !codeIs(FN_SNDPAUSE, snd, sizeof(snd))) { logS("Photo mode: unexpected code - not available"); return; }
    hook5(FN_WORLD, (void*)h_World, g_wdTramp);
    g_phHook = 1;
    if (codeIs(FN_UIDRAW, uiDraw, sizeof(uiDraw))) hook5(FN_UIDRAW, (void*)h_UiDraw, g_uiTramp);
    else logS("Photo mode: unexpected UI code - the HUD is only hidden item by item");
    logS("Photo mode: world render and UI draw wrapped (0x51BA50, 0x51A620)");
}
static void photoPause(int on) {                               /* same steps in the same order as the pause key */
    volatile u32* st = (volatile u32*)ADDR_APPSTATE;
    void* snd;
    ((PFN_TimeMode)FN_TIMEMODE)(on ? 2 : 3);
    if (on) *st |= 0x4000u; else *st &= ~0x4000u;
    snd = *(void**)ADDR_SOUND_P;
    if (snd) ((PFN_SndPause)FN_SNDPAUSE)(snd, on, 1);
}
static void photoStart(void) {
    u8* game = ptrAt((u8*)ADDR_GAME_P, 0);
    u32 q[2];
    int i;
    if (g_photo) return;
    if (!g_phHook || g_diState != 1) { noteSet(TR("Fotomodus geht hier nicht, siehe wrgfx_log.txt", "Photo mode is not available, see wrgfx_log.txt"), 1); return; }
    g_phPlayer = *(void**)ADDR_PLAYER_P; g_phCam = *(u8**)ADDR_CAMERA_P;
    i = photoOk() && game && !IsBadReadPtr(game + 0x28, 4) && *(int*)(game + 0x28) == 1 && !IsBadReadPtr(g_phCam, CAM_BYTES);
    if (i) {
        for (i = 0; i < 9; i++) g_ph.row[i] = ((float*)g_phCam)[i / 3 * 4 + i % 3];
        for (i = 0; i < 3; i++) g_ph.pos[i] = ((float*)g_phCam)[12 + i];
        g_ph.fov = camRealH(g_phCam);
        i = photoAngles(&g_ph) && g_ph.fov > 1.0f && g_ph.fov < 179.0f;
    }
    if (!i) { noteSet(TR("Fotomodus: nur in einem laufenden Einzelspieler-Level", "Photo mode: only in a running single-player level"), 1); return; }
    g_ph0 = g_ph;
    if (g_menu) menuOpen(0);
    g_phMx = g_phMy = g_phMz = 0; g_phHelpOn = g_phHelp;
    keyPressed(0x1B); keyPressed(0x52); keyPressed(0x48);      /* keys already held do not count */
    QueryPerformanceFrequency(q); g_phFreq = (double)q[1] * 4294967296.0 + (double)q[0];
    g_phLast = qpcNowD();
    g_note[0] = 0;
    g_phPaused = !(*(volatile u32*)ADDR_APPSTATE & 0x4000u);   /* already paused by the player: stays paused afterwards */
    if (g_phPaused) photoPause(1);
    g_photo = 1;
    crossHideGame(1);
    logS(g_phPaused ? "Photo mode: on" : "Photo mode: on (the game was already paused)");
}
static void photoEnd(const char* why) {
    char t[96];
    if (!g_photo) return;
    g_photo = 0;
    if (g_phPaused && (*(volatile u32*)ADDR_APPSTATE & 0x4000u)) { photoPause(0); g_phMsgT = qpcNowD() + 1.2 * g_phFreq; }      /* flag gone: the game has already gone on by itself */
    g_phPaused = 0;
    crossHideGame(g_cross != CR_GAME);
    s_cpy(t, "Photo mode: off ("); s_cat(t, why); s_cat(t, ")"); logS(t);
}
/* once per frame: keys and mouse move our camera, the next picture is drawn with it */
static void photoTick(int focus) {
    PhotoCam* c = &g_ph;
    double now = qpcNowD();
    float dt = g_phFreq > 0.0 ? (float)((now - g_phLast) / g_phFreq) : 0.0f, slow, t, l, v[3];
    int esc = keyPressed(0x1B), back = keyPressed(0x52 /*R*/), help = keyPressed(0x48 /*H*/), mx = g_phMx, my = g_phMy, i, f, r, u;
    g_phLast = now; g_phMx = g_phMy = 0;
    if (!(dt > 0.0f)) dt = 0.0f;
    if (dt > 0.1f) dt = 0.1f;
    if (!photoOk()) { photoEnd("the level is not running any more"); return; }
    if (!(*(volatile u32*)ADDR_APPSTATE & 0x4000u)) { photoEnd("the game goes on by itself"); return; }        /* never without a picture and keys */
    if (!focus) { g_phMz = 0; return; }
    if (esc) { g_escHold = 3; photoEnd("Esc"); return; }        /* the game must not see this Esc */
    if (help) g_phHelpOn ^= 1;
    if (back) { g_ph = g_ph0; g_phMz = 0; return; }
    for (; g_phMz >= 120 || g_phMz <= -120; g_phMz += g_phMz > 0 ? -120 : 120) {      /* wheel: same zoom factor per step at every FOV */
        t = f_tan(c->fov * 0.5f * DEG2RAD);
        c->fov = 2.0f * f_atan(g_phMz > 0 ? t / 1.1f : t * 1.1f) / DEG2RAD;
        if (c->fov < 10.0f) c->fov = 10.0f;
        if (c->fov > 150.0f) c->fov = 150.0f;
    }
    slow = keyDown(0x11) ? 0.25f : 1.0f;
    r = keyDown(0x45 /*E*/) - keyDown(0x51 /*Q*/);
    if (mx || my || r) {
        float sr = f_sin(c->roll), cr = f_cos(c->roll);
        t = f_tan(c->fov * 0.5f * DEG2RAD);
        t = (t < 1.0f ? t : 1.0f) * g_phMouse * PH_TURN;       /* zoomed in: finer */
        c->yaw -= ((float)mx * cr - (float)my * sr) * t * g_phSide;          /* as seen on the screen, also with a tilted camera */
        c->pitch -= ((float)my * cr + (float)mx * sr) * t;
        c->roll += (float)r * 45.0f * DEG2RAD * slow * dt;
        if (c->pitch > 89.0f * DEG2RAD) c->pitch = 89.0f * DEG2RAD;
        if (c->pitch < -89.0f * DEG2RAD) c->pitch = -89.0f * DEG2RAD;
        while (c->yaw > 180.0f * DEG2RAD) c->yaw -= 360.0f * DEG2RAD;
        while (c->yaw < -180.0f * DEG2RAD) c->yaw += 360.0f * DEG2RAD;
        while (c->roll > 180.0f * DEG2RAD) c->roll -= 360.0f * DEG2RAD;
        while (c->roll < -180.0f * DEG2RAD) c->roll += 360.0f * DEG2RAD;
        photoRows(c);
    }
    f = (keyDown(0x57 /*W*/) || keyDown(0x26)) - (keyDown(0x53 /*S*/) || keyDown(0x28));
    r = (keyDown(0x44 /*D*/) || keyDown(0x27)) - (keyDown(0x41 /*A*/) || keyDown(0x25));
    u = keyDown(0x20) - keyDown(0x43 /*C*/);
    for (l = 0, i = 0; i < 3; i++) { v[i] = c->row[6 + i] * (float)f + c->row[i] * (float)r + (i == 1 ? (float)u : 0.0f); l += v[i] * v[i]; }
    if (l < 0.0001f) return;
    t = g_phSpeed * slow * dt * (keyDown(0x10) ? 4.0f : 1.0f) / (l > 1.0f ? f_sqrt(l) : 1.0f);         /* two directions at once are not faster */
    for (i = 0; i < 3; i++) c->pos[i] += v[i] * t;
}
int __cdecl wrgfx_photo(void) { return g_photo; }              /* export for the trainer: 1 = photo mode is running, then it draws nothing and ignores its keys */

static void applyHorPlus(void) {
    float aspect;
    char t[128], n[24];
    g_fovHooked = hookSetFov();
    if (g_fovHooked) hookProjection();
    hookFindChild();
    hookItemDraw();
    hookPhoto();
    if (!g_fovHooked) { logS("Unexpected SetFov code - Hor+ and FOV sliders inactive"); return; }
    if (!g_horplus || g_gameW <= 0 || g_gameH <= 0) return;
    aspect = (float)g_gameH / (float)g_gameW;
    if (aspect > 0.749f && aspect < 0.751f) { logS("Hor+: 4:3 resolution, nothing to do"); return; }
    *(float*)ADDR_CAM_ASPECT = aspect;                  /* .data: applied with the FOV on every level init */
    s_cpy(t, "Hor+: aspect ratio "); s_flt(n, aspect); s_cat(t, n);
    s_cat(t, ", horizontal FOV 75 -> "); s_flt(n, horPlus(75.0f, aspect)); s_cat(t, n);
    logS(t);
}

/* ---- exception log (first chance, does not handle anything) ---- */
static int g_nExc;
static long WINAPI vehLog(void** ep) {
    u32* rec = (u32*)ep[0];
    u8* ctx = (u8*)ep[1];
    u32 code = rec[0], addr = rec[3];
    char t[240], n[16], mod[260];
    void* hm = NULL;
    int b = 0;
    if (code < 0xC0000000u || g_nExc >= 12) return 0;   /* EXCEPTION_CONTINUE_SEARCH */
    mod[0] = 0;
    if (GetModuleHandleExA(4 | 2 /*FROM_ADDRESS|UNCHANGED_REFCOUNT*/, (void*)addr, &hm) && hm) {
        int i;
        GetModuleFileNameA(hm, mod, 259);
        for (i = 0; mod[i]; i++) if (mod[i] == '\\') b = i + 1;
    }
    /* IsBadReadPtr probes (trainer) fault inside kernelbase/kernel32 and are handled there: ignore */
    if (s_ieq(mod + b, "KERNELBASE.dll") || s_ieq(mod + b, "kernel32.dll")) return 0;
    g_nExc++;
    s_cpy(t, "Exception "); s_hex(n, code); s_cat(t, n); s_cat(t, " at "); s_hex(n, addr); s_cat(t, n);
    if (hm) { s_cat(t, " ("); s_cat(t, mod + b); s_cat(t, "+"); s_hex(n, addr - (u32)hm); s_cat(t, n); s_cat(t, ")"); }
    if (code == 0xC0000005u && rec[4] >= 2) { s_cat(t, rec[5] ? " writes " : " reads "); s_hex(n, rec[6]); s_cat(t, n); }
    logS(t);
    if (ctx) {
        static const char* rn[] = { "EAX", "EBX", "ECX", "EDX", "ESI", "EDI", "EBP", "ESP" };
        static const int ro[] = { 0xB0, 0xA4, 0xAC, 0xA8, 0xA0, 0x9C, 0xB4, 0xC4 };
        int i;
        t[0] = 0;
        for (i = 0; i < 8; i++) { s_cat(t, rn[i]); s_cat(t, "="); s_hex(n, *(u32*)(ctx + ro[i])); s_cat(t, n + 2); s_cat(t, " "); }
        logS(t);
        {   /* a few return-address candidates from the stack (inside the EXE) */
            u32* sp = *(u32**)(ctx + 0xC4);
            int k = 0;
            s_cpy(t, "  Stack (EXE): ");
            for (i = 0; i < 256 && k < 8; i++) {
                u32 v;
                if (IsBadReadPtr(sp + i, 4)) break;
                v = sp[i];
                if (v >= 0x401000 && v < 0x5F8000) { s_hex(n, v); s_cat(t, n + 2); s_cat(t, " "); k++; }
            }
            logS(t);
        }
    }
    return 0;
}

/* ================================================================ */
/* dsound exports (pass-through)                                     */
static void* g_realDS;
void* p_DirectSoundCreate; void* p_DirectSoundEnumerateA; void* p_DirectSoundEnumerateW;
void* p_DllCanUnloadNow; void* p_DllGetClassObject; void* p_DirectSoundCaptureCreate;
void* p_DirectSoundCaptureEnumerateA; void* p_DirectSoundCaptureEnumerateW; void* p_GetDeviceID;
void* p_DirectSoundFullDuplexCreate; void* p_DirectSoundCreate8; void* p_DirectSoundCaptureCreate8;
#define FW(n) __asm__(".globl _fw_" #n "\n_fw_" #n ":\n\tjmp *_p_" #n "\n");
FW(DirectSoundCreate) FW(DirectSoundEnumerateA) FW(DirectSoundEnumerateW) FW(DllCanUnloadNow)
FW(DllGetClassObject) FW(DirectSoundCaptureCreate) FW(DirectSoundCaptureEnumerateA)
FW(DirectSoundCaptureEnumerateW) FW(GetDeviceID) FW(DirectSoundFullDuplexCreate)
FW(DirectSoundCreate8) FW(DirectSoundCaptureCreate8)

static int loadRealDS(void) {
    char path[300];
    u32 n;
    void* h;
    if (g_realDS) return 1;
    n = GetSystemDirectoryA(path, 260);
    if (!n) return 0;
    path[n] = 0;
    s_cat(path, "\\dsound.dll");
    h = LoadLibraryA(path);
    if (!h) return 0;
#define R(x) p_##x = GetProcAddress(h, #x);
    R(DirectSoundCreate) R(DirectSoundEnumerateA) R(DirectSoundEnumerateW) R(DllCanUnloadNow)
    R(DllGetClassObject) R(DirectSoundCaptureCreate) R(DirectSoundCaptureEnumerateA)
    R(DirectSoundCaptureEnumerateW) R(GetDeviceID) R(DirectSoundFullDuplexCreate)
    R(DirectSoundCreate8) R(DirectSoundCaptureCreate8)
    g_realDS = h;
    return 1;
}

static int g_exeOk;                       /* the EXE we analysed: its addresses are valid */
static void install(void) {
    char t[160], n[16];
    s_cpy(t, "Graphics Mod v" VERSION " loaded");
    logS(t);
    /* only patch the 2003 EXE we analysed */
    if (IsBadReadPtr((void*)IAT_GETPROFSTR, 4) || IsBadReadPtr((void*)0x00632340, 12) ||
        !s_ieq((const char*)0x00632340, "VIDEO_SizeY")) { logS("Unknown WillRock.exe - graphics mod inactive"); return; }
    g_exeOk = 1;
    readSettings();
    if (g_d3dimFix) preloadD3DIM();
    pickMonitor();
    g_gameW = g_resW; g_gameH = g_resH;
    g_winW = g_winH = 0;
    if (g_gameW > 0 && g_borderless) {
        g_winW = g_gameW; g_winH = g_gameH;                  /* window = Resolution */
        if (g_renW > 0) { g_gameW = g_renW; g_gameH = g_renH; }
        else if (g_gameW > g_rtMax || g_gameH > g_rtMax) {   /* same aspect, fits the limit, even height */
            g_gameH = (int)((float)g_winH * (float)g_rtMax / (float)g_winW + 0.5f) & ~1;
            g_gameW = g_rtMax;
        }
        g_resW = g_gameW; g_resH = g_gameH;                /* what the game reads from the ini */
    }
    if (g_gameW <= 0) {
        char v[16];
        GetPrivateProfileStringA("Video", "VIDEO_SizeX", "640", v, sizeof(v), g_gameIni); g_gameW = parseInt(v, NULL);
        GetPrivateProfileStringA("Video", "VIDEO_SizeY", "480", v, sizeof(v), g_gameIni); g_gameH = parseInt(v, NULL);
    }
    s_cpy(t, "Settings: resolution "); s_dec(n, g_gameW); s_cat(t, n); s_cat(t, "x"); s_dec(n, g_gameH); s_cat(t, n);
    s_cat(t, g_resW > 0 ? " (from the graphics mod)" : " (from willrock.ini)");
    if (g_winW && (g_winW != g_gameW || g_winH != g_gameH)) { s_cat(t, ", stretched to "); s_dec(n, g_winW); s_cat(t, n); s_cat(t, "x"); s_dec(n, g_winH); s_cat(t, n); }
    s_cat(t, ", borderless "); s_cat(t, g_borderless ? "on" : "off");
    s_cat(t, ", Hor+ "); s_cat(t, g_horplus ? "on" : "off");
    logS(t);
    o_GetProfStr = (PFN_GetProfStr)iatSwap(IAT_GETPROFSTR, (void*)h_GetProfStr);
    o_DDCreateEx = (PFN_DDCreateEx)iatSwap(IAT_DDCREATEEX, (void*)h_DDCreateEx);
    o_CreateWindowExA = (PFN_CreateWindowExA)iatSwap(IAT_CREATEWINDOW, (void*)h_CreateWindowExA);
    o_SetWindowLongA = (PFN_SetWindowLongA)iatSwap(IAT_SETWINDOWLONG, (void*)h_SetWindowLongA);
    o_MoveWindow = (PFN_MoveWindow)iatSwap(IAT_MOVEWINDOW, (void*)h_MoveWindow);
    o_SetWindowPos = (PFN_SetWindowPos)iatSwap(IAT_SETWINDOWPOS, (void*)h_SetWindowPos);
    o_PeekMessageA = (PFN_PeekMessageA)iatSwap(IAT_PEEKMESSAGE, (void*)h_PeekMessageA);
    if (!o_GetProfStr || !o_DDCreateEx || !o_CreateWindowExA || !o_SetWindowLongA || !o_MoveWindow || !o_SetWindowPos || !o_PeekMessageA)
        logS("Warning: not all import hooks were set");
    applyHorPlus();
}

BOOL WINAPI DllMain(void* inst, u32 reason, void* res) {
    (void)res;
    if (reason == 1) {
        DisableThreadLibraryCalls(inst);
        CreateDirectoryA(GFX_DIR, NULL);                 /* bin\wrgfx\ (log + settings) */
        loadRealDS();
        AddVectoredExceptionHandler(1, (void*)vehLog);
        install();
    } else if (reason == 0) {
        g_photo = 0;                                     /* the game is not called any more, only its crosshair lock is given back */
        if (g_exeOk) crossHideGame(0);
        logS(res ? "Process is exiting (DLL_PROCESS_DETACH)" : "Graphics mod unloaded");
    }
    return 1;
}

/* ---- exports.def ----
LIBRARY dsound
EXPORTS
DirectSoundCreate = fw_DirectSoundCreate @1
DirectSoundEnumerateA = fw_DirectSoundEnumerateA @2
DirectSoundEnumerateW = fw_DirectSoundEnumerateW @3
DllCanUnloadNow = fw_DllCanUnloadNow @4 PRIVATE
DllGetClassObject = fw_DllGetClassObject @5 PRIVATE
DirectSoundCaptureCreate = fw_DirectSoundCaptureCreate @6
DirectSoundCaptureEnumerateA = fw_DirectSoundCaptureEnumerateA @7
DirectSoundCaptureEnumerateW = fw_DirectSoundCaptureEnumerateW @8
GetDeviceID = fw_GetDeviceID @9
DirectSoundFullDuplexCreate = fw_DirectSoundFullDuplexCreate @10
DirectSoundCreate8 = fw_DirectSoundCreate8 @11
DirectSoundCaptureCreate8 = fw_DirectSoundCaptureCreate8 @12
wrgfx_photo @13
*/
