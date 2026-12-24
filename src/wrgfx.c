/*
 * Will Rock Graphics Mod (wrgfx) - dsound.dll proxy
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

void* memset(void* d, int c, u32 n) { u8* p = d; while (n--) *p++ = (u8)c; return d; }
void* memcpy(void* d, const void* s, u32 n) { u8* p = d; const u8* q = s; while (n--) *p++ = *q++; return d; }
int _fltused = 0;

#define VERSION "0.30"

/* ================================================================ */
/* Game addresses (WillRock.exe, build 2003-07-30, ImageBase 0x400000) */
#define IAT_GETPROFSTR    0x009B153Cu   /* KERNEL32!GetPrivateProfileStringA (ini reader 0x4AF7E0/0x4AF940) */
#define IAT_DDCREATEEX    0x009B14A8u   /* DDRAW!DirectDrawCreateEx */
#define IAT_CREATEWINDOW  0x009B1718u   /* USER32!CreateWindowExA (0x4A48E2) */
#define IAT_SETWINDOWLONG 0x009B1724u   /* USER32!SetWindowLongA (0x4A4A52 / 0x4A4AD9) */
#define IAT_MOVEWINDOW    0x009B16ECu   /* USER32!MoveWindow (0x4A4ABF windowed sizing) */
#define IAT_SETWINDOWPOS  0x009B16F4u   /* USER32!SetWindowPos (0x4A4AFD fullscreen sizing) */
#define ADDR_HWND         0x00652018u   /* game window */
#define ADDR_CAM_ASPECT   0x00636BDCu   /* float 0.75: camera aspect (height/width) applied on level init */
#define ADDR_CAM_FOV      0x00636BD8u   /* float 75.0: horizontal FOV applied on level init */
#define CODE_FOV75_A      0x00544856u   /* push 0x42960000 (75.0) before SetFov */
#define CODE_FOV75_B      0x00544D28u
#define ADDR_CAMERA_P     0x0098E828u   /* -> main camera, +0x14C hfov, +0x154 aspect */
#define FN_CAM_SETASPECT  0x00569EF0u   /* thiscall(cam, float aspect), ret 4 */
#define FN_CAM_SETFOV     0x00569FF0u   /* thiscall(cam, float hfov), ret 4 */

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
static const char* g_hudLabel[NHUD]   = { "Health", "Armor", "Ammo", "Gold", "Power-up 1", "Power-up 2", "Power-up 3", "Boss bar" };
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
static const char* g_layoutName[4] = { "Classic", "Bottom left", "Bottom center", "Bottom L+R" };
static int  g_fovHooked, g_ovRefresh;
static int  g_resW, g_resH;               /* override (0 = keep willrock.ini) */
static int  g_gameW, g_gameH;             /* resolution the game renders in */
static int  g_renW, g_renH;               /* RenderResolution override (0 = auto, -1 = same as Resolution) */
static int  g_winW, g_winH;               /* borderless window size (monitor) */
static int  g_rtMax = 2048;                /* widest D3D7 render target: 2048 (d3dim700 limit) or 16384 after the patch */
static int  g_monSel;                      /* 0 = auto */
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
    "MenuFOVV=auto\r\n";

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
static void txtSave(void) {
    char v[16];
    s_flt(v, g_txtSub);  WritePrivateProfileStringA("Graphics", "TextSubtitles", v, g_iniPath);
    s_flt(v, g_txtMenu); WritePrivateProfileStringA("Graphics", "TextMenu", v, g_iniPath);
    s_dec(v, (int)g_txtSubX); WritePrivateProfileStringA("Graphics", "TextSubtitlesX", v, g_iniPath);
    s_dec(v, (int)g_txtSubY); WritePrivateProfileStringA("Graphics", "TextSubtitlesY", v, g_iniPath);
}

/* ================================================================ */
/* Overlay + F6 menu (v0.12)
   Drawing follows the trainer's lesson (v1.5/v1.6): no GDI on the game's back buffer and no per-frame
   uploads. Text is drawn as textured quads from a font atlas (built once with GDI, kept as a plain
   video-memory texture - not D3D-managed, which broke on alt-tab in the trainer), panels and sliders
   as untextured triangles, all in one BeginScene/EndScene on the game's own D3D device.
   The device is read from the game ([0x656218]+0x77C, used at 0x4BF7AD for SetTransform) instead of
   hooking Direct3D, so the trainer's D3D hooks are never touched (two mods re-patching the same
   vtable slots would call each other forever). */
#define ADDR_RENDERER_P   0x00656218u      /* -> renderer, +0x77C = IDirect3DDevice7 */
typedef struct { float x, y, z, rhw; u32 c; } Vtx;
typedef struct { float x, y, z, rhw; u32 c; float u, v; } TVtx;
#define MAXBV 1536
#define MAXQV 12000
static Vtx  g_bv[MAXBV]; static int g_nbv;     /* panels, slider bars (triangle list) */
static TVtx g_qv[MAXQV]; static int g_nqv;     /* text quads */
static Vtx  g_cv[64];    static int g_ncv;     /* mouse cursor */
static void* g_fontTex; static void* g_fontDD; static int g_fontFail;
static int   g_cw = 8;                          /* character cell width in px */
static int   g_surfW = 1920, g_surfH = 1080;

typedef HRESULT (WINAPI *PFN_Lock)(void*, void*, void*, u32, void*);
typedef HRESULT (WINAPI *PFN_Unlock)(void*, void*);
typedef HRESULT (WINAPI *PFN_Dev0)(void*);
typedef HRESULT (WINAPI *PFN_GetRS)(void*, u32, u32*);
typedef HRESULT (WINAPI *PFN_SetRS)(void*, u32, u32);
typedef HRESULT (WINAPI *PFN_DrawPrim)(void*, u32, u32, void*, u32, u32);
typedef HRESULT (WINAPI *PFN_GetTex)(void*, u32, void**);
typedef HRESULT (WINAPI *PFN_SetTex)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_GetTSS)(void*, u32, u32, u32*);
typedef HRESULT (WINAPI *PFN_SetTSS)(void*, u32, u32, u32);
typedef HRESULT (WINAPI *PFN_GetSurfDesc)(void*, void*);
typedef HRESULT (WINAPI *PFN_IsLost)(void*);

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

/* font atlas: 16x6 cells of 16xFONT_CH px, ASCII 32..127, white with alpha. The font is 18 px high: with 16 px cells
 * (up to v0.28) g/p/y/_ were cut off and showed up as dashes above the letters of the next atlas row */
#define FONT_CH 20                                       /* 6 * 20 = 120, fits the 256x128 texture */
static void buildFont(void) {
    void* tmp; void* dc = NULL; u32 d[31], t[31], fx[25], r[4];
    int i, x, y, bpp, pitch, tpitch, tbpp;
    u8* src; u8* dst;
    if (g_fontTex && g_fontDD == g_dd && ((PFN_IsLost)(*(void***)g_fontTex)[24])(g_fontTex) != 0) {
        ((PFN_Rel)(*(void***)g_fontTex)[2])(g_fontTex);       /* same DirectDraw object: safe to release */
        g_fontTex = NULL;
    }
    if (g_fontFail || (g_fontTex && g_fontDD == g_dd) || !g_dd) return;
    g_fontTex = NULL;                                     /* older DirectDraw object: never touch it */
    if (!g_vramFont) g_vramFont = CreateFontA(-15, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 3, 0x31, "Consolas");
    tmp = makeSysSurface(256, 128);
    if (!tmp) { g_fontFail = 1; logS("Overlay: could not create the font surface"); return; }
    memset(fx, 0, sizeof(fx)); fx[0] = 100; fx[20] = 0;
    r[0] = 0; r[1] = 0; r[2] = 256; r[3] = 128;
    o_Blt(tmp, (int*)r, NULL, NULL, 0x400 | 0x1000000, fx);
    if (((PFN_GetDC)(*(void***)tmp)[17])(tmp, &dc) == 0 && dc) {
        char ch[2]; int sz[2] = { 0, 0 };
        SelectObject(dc, g_vramFont);
        SetBkMode(dc, 1);
        SetTextColor(dc, 0x00FFFFFF);
        GetTextExtentPoint32A(dc, "M", 1, sz);
        if (sz[0] >= 4 && sz[0] <= 16) g_cw = sz[0];
        ch[1] = 0;
        for (i = 32; i < 128; i++) { ch[0] = (char)i; TextOutA(dc, ((i - 32) % 16) * 16, ((i - 32) / 16) * FONT_CH, ch, 1); }
        ((PFN_ReleaseDC)(*(void***)tmp)[26])(tmp, dc);
    }
    for (i = 0; i < 2 && !g_fontTex; i++) {
        memset(t, 0, sizeof(t));
        t[0] = 124; t[1] = 0x1 | 0x2 | 0x4 | 0x1000;      /* CAPS|HEIGHT|WIDTH|PIXELFORMAT */
        t[2] = 128; t[3] = 256;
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
            for (y = 0; y < 128; y++) for (x = 0; x < 256; x++) {
                u8* sp = src + y * pitch + x * bpp;
                int on = (bpp == 4) ? ((*(u32*)sp & 0xFFFFFF) != 0) : (bpp == 2) ? (*(unsigned short*)sp != 0) : (sp[0] | sp[1] | sp[2]) != 0;
                if (tbpp == 4) *(u32*)(dst + y * tpitch + x * 4) = on ? 0xFFFFFFFF : 0x00FFFFFF;
                else *(unsigned short*)(dst + y * tpitch + x * 2) = on ? 0xFFFF : 0x0FFF;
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
    for (; *str && g_nqv + 6 <= MAXQV; str++, x += (float)g_cw) {
        int ch = (u8)*str, col, row, k;
        float u0, v0, u1, v1, x0 = x - 0.5f, y0 = y - 0.5f, x1 = x0 + (float)g_cw, y1 = y0 + FONT_CH;
        TVtx* q = &g_qv[g_nqv];
        if (ch < 33 || ch > 127) continue;
        col = (ch - 32) % 16; row = (ch - 32) / 16;
        u0 = (float)(col * 16) / 256.0f; u1 = (float)(col * 16 + g_cw) / 256.0f;
        v0 = (float)(row * FONT_CH) / 128.0f; v1 = (float)(row * FONT_CH + FONT_CH) / 128.0f;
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

static const u32 g_rsList[] = { 7 /*ZENABLE*/, 14 /*ZWRITE*/, 27 /*ALPHABLEND*/, 28 /*FOG*/, 22 /*CULL*/, 15 /*ALPHATEST*/, 8 /*FILLMODE*/, 19 /*SRCBLEND*/, 20 /*DESTBLEND*/, 52 /*STENCIL*/ };
static const u32 g_rsSet[]  = { 0, 0, 1, 0, 1, 0, 3, 5, 6, 0 };
#define NRS 10

static int d3dFlush(void* dev) {
    void** vt = *(void***)dev;
    static const u32 tssList[] = { 1, 2, 3, 4, 5, 6, 16, 17, 18 };
    u32 save[NRS], ts[9], ts1;
    void* tex = NULL;
    int i;
    if (((PFN_Dev0)vt[5])(dev) != 0) return 0;                       /* BeginScene */
    for (i = 0; i < NRS; i++) { save[i] = 0; ((PFN_GetRS)vt[21])(dev, g_rsList[i], &save[i]); ((PFN_SetRS)vt[20])(dev, g_rsList[i], g_rsSet[i]); }
    ((PFN_GetTex)vt[34])(dev, 0, &tex);
    for (i = 0; i < 9; i++) ((PFN_GetTSS)vt[36])(dev, 0, tssList[i], &ts[i]);
    ((PFN_GetTSS)vt[36])(dev, 1, 1, &ts1);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, 1 /*DISABLE*/);
    ((PFN_SetTex)vt[35])(dev, 0, NULL);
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
    for (i = 0; i < 9; i++) ((PFN_SetTSS)vt[37])(dev, 0, tssList[i], ts[i]);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, ts1);
    ((PFN_SetTex)vt[35])(dev, 0, tex);
    if (tex) ((PFN_Rel)(*(void***)tex)[2])(tex);
    for (i = 0; i < NRS; i++) ((PFN_SetRS)vt[20])(dev, g_rsList[i], save[i]);
    ((PFN_Dev0)vt[6])(dev);                                         /* EndScene */
    return 1;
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
/* "Link" off: H and V are independent. V = auto would follow H (undistorted), so before H is changed
   the current V is frozen as an explicit value. */
static void fovFreezeV(void) {
    float h, v;
    if (g_fovLink || g_fovV > 1.0f) return;
    if (camFov(&h, &v)) g_fovV = (float)(int)(v + 0.5f);
}
static void fovStepH(float dh) {
    float h = g_fovH, v;
    if (h < 1.0f) { h = 108.0f; camFov(&h, &v); h = (float)(int)(h + 0.5f); }
    h += dh;
    if (h < 60.0f) h = 60.0f;
    if (h > 150.0f) h = 150.0f;
    g_fovH = h;
}
static void fovStepV(float dv) {
    float h, v = g_fovV;
    if (v < 1.0f) { v = 60.0f; camFov(&h, &v); v = (float)(int)(v + 0.5f); }
    v += dv;
    if (v < 30.0f) v = 30.0f;
    if (v > 130.0f) v = 130.0f;
    g_fovV = v;
}
/* set H (and with an explicit V the V that keeps ratio r = tan(V/2)/tan(H/2)), both kept inside their
   slider ranges (H 60-150, V 30-130): if V would leave its range, H stops where V hits the limit */
static float vFromH(float h, float r) { return 2.0f * f_atan(r * f_tan(h * 0.5f * DEG2RAD)) / DEG2RAD; }
static float hFromV(float v, float r) { return 2.0f * f_atan(f_tan(v * 0.5f * DEG2RAD) / r) / DEG2RAD; }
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
    float h = 108.0f, v = 60.0f;
    camFov(&h, &v);
    if (g_fovH > 1.0f) h = g_fovH;
    if (g_fovV > 1.0f) v = g_fovV;
    return f_tan(v * 0.5f * DEG2RAD) / f_tan(h * 0.5f * DEG2RAD);
}
static void fovStepBoth(float dh) {
    float h = 108.0f, v = 60.0f;
    camFov(&h, &v);
    if (g_fovH > 1.0f) h = g_fovH;
    fovSetPair((float)(int)(h + 0.5f) + dh, fovRatio(), g_fovV > 1.0f);   /* V = auto follows H by itself */
}
/* ---------------- DirectInput mouse (only for the F6 menu) ----------------
   Patched once at the first present, from our own DirectInput object: the device vtable is shared
   with the game's devices. If the trainer hooked it before, our hook wraps the trainer's. */
typedef HRESULT (WINAPI *PFN_DICreateW)(void*, u32, void**, void*);
typedef HRESULT (WINAPI *PFN_DICreateDev)(void*, const u32*, void**, void*);
typedef HRESULT (WINAPI *PFN_DIGetState)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_DIGetData)(void*, u32, void*, u32*, u32);
typedef HRESULT (WINAPI *PFN_DIGetCaps)(void*, void*);
static PFN_DIGetState o_GetState; static PFN_DIGetData o_GetData; static PFN_DIGetCaps o_GetCaps;
static const u32 GUID_SysMouse_[4] = { 0x6F1D2B60, 0x11CFD5A0, 0x4544C7BF, 0x00005453 };
static void* g_devPtr[8]; static int g_devType[8], g_nDev, g_diState;
static int   g_menu, g_curX = 200, g_curY = 200, g_clickL, g_clickR, g_lmb;

static int diType(void* dev) {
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
    if (hr == 0 && data && g_menu && cb >= 16 && diType(dev) == 2) {
        int* ms = (int*)data; u8* b = (u8*)data + 12;
        curMove(ms[0], ms[1]);
        if ((b[0] & 0x80) && !prev[0]) g_clickL = 1;
        if ((b[1] & 0x80) && !prev[1]) g_clickR = 1;
        prev[0] = b[0] & 0x80; prev[1] = b[1] & 0x80;
        g_lmb = (b[0] & 0x80) != 0;
        memset(data, 0, cb);                               /* the game sees no mouse while the menu is open */
    }
    return hr;
}
static HRESULT WINAPI h_GetData(void* dev, u32 cbObj, void* rg, u32* inout, u32 flags) {
    HRESULT hr = o_GetData(dev, cbObj, rg, inout, flags);
    u32 i, n;
    if ((hr != 0 && hr != 1) || !inout || !g_menu || diType(dev) != 2) return hr;
    n = *inout;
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
    }
    ((PFN_Rel)(*(void***)di)[2])(di);
}

/* ---------------- F6 menu ---------------- */
enum { MI_TITLE,
       MI_SEC_FOV, MI_HFOV, MI_VFOV, MI_BOTH, MI_FOVPRE, MI_MFOVH, MI_MFOVV,
       MI_SEC_FPS, MI_FPS, MI_FPSPRE,
       MI_SEC_HUD, MI_HUDALL, MI_HUDLAY, MI_HUDRX, MI_HUDRY, MI_HUDADV,
       MI_HUD0, MI_HUD1, MI_HUD2, MI_HUD3, MI_HUD4, MI_HUD5, MI_HUD6, MI_HUD7, MI_HUDRESET,
       MI_SEC_TXT, MI_TXTSUB, MI_TXTSUBX, MI_TXTSUBY, MI_TXTMENU, MI_TXTRESET,
       MI_SEC_MISC, MI_INFO, MI_CLOSE, MI_COUNT };
#define MI_HUDLAST MI_HUD7
static int rowVisible(int i) { return !(i >= MI_HUD0 && i <= MI_HUDLAST) || g_hudAdv; }
static int isHeaderRow(int r) { return r == MI_SEC_FOV || r == MI_SEC_FPS || r == MI_SEC_HUD || r == MI_SEC_TXT || r == MI_SEC_MISC; }
static int isButtonRow(int r) { return r == MI_BOTH || r == MI_FOVPRE || r == MI_FPSPRE || r == MI_HUDLAY; }
static int isSliderRow(int r) { return r == MI_HFOV || r == MI_VFOV || r == MI_MFOVH || r == MI_MFOVV || r == MI_FPS || r == MI_HUDALL || r == MI_HUDRX || r == MI_HUDRY || (r >= MI_HUD0 && r <= MI_HUDLAST) || (r >= MI_TXTSUB && r <= MI_TXTMENU); }
#define SL_W 360                                   /* slider bar width in px */
static int g_rowY[MI_COUNT], g_panX, g_panY, g_panW, g_rowH = 22, g_barX, g_drag = -1;
static int g_btnMinus[4], g_btnPlus[4], g_btnStep[4], g_btnLink[4], g_btnPre[5][4], g_btnLay[4][4], g_btnFps[7][4];
static const int g_fovPre[5] = { 0, 90, 100, 110, 120 };
static float g_dragRatio = 1.0f;
static int g_nVisRows = MI_COUNT;
static float g_bothStep = 2.0f;

static int inRect(const int* r) { return g_curX >= r[0] && g_curX < r[2] && g_curY >= r[1] && g_curY < r[3]; }
static int hitRow(void) {
    int i;
    if (g_curX < g_panX || g_curX > g_panX + g_panW) return -1;
    for (i = 1; i < MI_COUNT; i++) if (!isHeaderRow(i) && g_curY >= g_rowY[i] && g_curY < g_rowY[i] + g_rowH) return i;
    return -1;
}
static void sliderFromCursor(int item) {
    float f = (float)(g_curX - g_barX) / (float)SL_W;
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    if (item == MI_HUDALL) {
        int k;
        float v = (float)(int)((0.5f + f * 2.5f) * 20.0f + 0.5f) / 20.0f;
        g_hudAll = v;
        for (k = 0; k < NHUD; k++) { g_hudScale[k] = v; hudSave(k); }
        hudSaveLayout();
        return;
    }
    if (item == MI_FPS) {
        g_fpsLim = (float)(int)(f * 240.0f + 0.5f);       /* 0 = off */
        fpsSave();
        return;
    }
    if (item == MI_HUDRX || item == MI_HUDRY) {
        float v = (float)(int)(-20.0f + f * 320.0f + 0.5f);
        if (item == MI_HUDRX) g_hudMarginX = v; else g_hudMarginY = v;
        hudSaveLayout();
        return;
    }
    if (item == MI_TXTSUB || item == MI_TXTMENU) {
        float v = (float)(int)((0.5f + f * 2.5f) * 20.0f + 0.5f) / 20.0f;   /* 0.5 .. 3.0 */
        if (item == MI_TXTSUB) g_txtSub = v; else g_txtMenu = v;
        txtSave();
        return;
    }
    if (item == MI_TXTSUBX || item == MI_TXTSUBY) {
        float v = (float)(int)(-300.0f + f * 600.0f + (f * 600.0f >= 300.0f ? 0.5f : -0.5f));   /* -300 .. 300 units of 1024x768 */
        if (item == MI_TXTSUBX) g_txtSubX = v; else g_txtSubY = v;
        txtSave();
        return;
    }
    if (item >= MI_HUD0 && item <= MI_HUDLAST) {
        float v = 0.5f + f * 2.5f;                     /* 0.5 .. 3.0 in 0.05 steps */
        v = (float)(int)(v * 20.0f + 0.5f) / 20.0f;
        g_hudScale[item - MI_HUD0] = v; hudSave(item - MI_HUD0);
        return;
    }
    if (item == MI_MFOVH) { g_fovMH = (float)(int)(60.0f + f * 90.0f + 0.5f); fovApply(); return; }
    if (item == MI_MFOVV) { g_fovMV = (float)(int)(30.0f + f * 100.0f + 0.5f); fovApply(); return; }
    if (item == MI_HFOV) {
        float h = (float)(int)(60.0f + f * 90.0f + 0.5f);
        if (g_fovLink && g_fovV > 1.0f) fovSetPair(h, g_dragRatio, 1); else g_fovH = h;
    } else if (item == MI_VFOV) {
        float v = (float)(int)(30.0f + f * 100.0f + 0.5f);
        if (g_fovLink) { float hv = hFromV(v, g_dragRatio); if (hv >= 60.0f && hv <= 150.0f) { g_fovV = v; g_fovH = hv; } else fovSetPair(hv, g_dragRatio, 1); }
        else g_fovV = v;
    }
    fovApply();
}
static void menuInput(void) {
    int r = hitRow();
    if (g_clickL) {
        if (isSliderRow(r)) {
            if (g_curX >= g_barX - 6 && g_curX <= g_barX + SL_W + 6) { g_dragRatio = fovRatio(); if (r == MI_HFOV) fovFreezeV(); g_drag = r; sliderFromCursor(r); }
        } else if (r == MI_BOTH) {
            if (inRect(g_btnMinus)) { fovStepBoth(-g_bothStep); fovApply(); }
            else if (inRect(g_btnPlus)) { fovStepBoth(g_bothStep); fovApply(); }
            else if (inRect(g_btnStep)) g_bothStep = g_bothStep < 1.5f ? 2.0f : g_bothStep < 3.0f ? 5.0f : 1.0f;
            else if (inRect(g_btnLink)) { g_fovLink ^= 1; WritePrivateProfileStringA("Graphics", "FOVLink", g_fovLink ? "1" : "0", g_iniPath); }
        } else if (r == MI_FOVPRE) {
            int k;
            for (k = 0; k < 5; k++) if (inRect(g_btnPre[k])) { g_fovH = (float)g_fovPre[k]; g_fovV = 0; fovApply(); }
        } else if (r == MI_FPSPRE) {
            int k;
            for (k = 0; k < 7; k++) if (inRect(g_btnFps[k])) { g_fpsLim = (float)g_fpsPre[k]; fpsSave(); }
        } else if (r == MI_HUDLAY) {
            int k;
            for (k = 0; k < 4; k++) if (inRect(g_btnLay[k])) { g_hudLayout = k; hudSaveLayout(); }
        } else if (r == MI_HUDADV) {
            int k;
            g_hudAdv ^= 1;
            if (g_hudAdv) for (k = 0; k < NHUD; k++) { g_hudScale[k] = g_hudAll; hudSave(k); }   /* start from the common size */
            WritePrivateProfileStringA("Graphics", "HUDSeparate", g_hudAdv ? "1" : "0", g_iniPath);
        } else if (r == MI_HUDRESET) { int k; for (k = 0; k < NHUD; k++) { g_hudScale[k] = 1.0f; hudSave(k); } g_hudAll = 1.0f; g_hudLayout = 0; g_hudMarginX = g_hudMarginY = 0; g_hudAdv = 0; WritePrivateProfileStringA("Graphics", "HUDSeparate", "0", g_iniPath); hudSaveLayout(); }
        else if (r == MI_TXTRESET) { g_txtSub = g_txtMenu = 1.0f; g_txtSubX = g_txtSubY = 0.0f; txtSave(); }
        else if (r == MI_INFO) g_vram ^= 1;
        else if (r == MI_CLOSE) g_menu = 0;
    }
    if (g_clickR) {                                    /* right click on a slider = back to standard/auto */
        if (r == MI_HFOV) { g_fovH = 0; fovApply(); }
        else if (r == MI_VFOV) { g_fovV = 0; fovApply(); }
        else if (r == MI_MFOVH) { g_fovMH = 0; fovApply(); }
        else if (r == MI_MFOVV) { g_fovMV = 0; fovApply(); }
        else if (r == MI_FPS) { g_fpsLim = 0; fpsSave(); }
        else if (r == MI_BOTH) { fovStepBoth(-g_bothStep); fovApply(); }
        else if (r >= MI_HUD0 && r <= MI_HUDLAST) { g_hudScale[r - MI_HUD0] = 1.0f; hudSave(r - MI_HUD0); }
        else if (r == MI_HUDALL) { int k; for (k = 0; k < NHUD; k++) { g_hudScale[k] = 1.0f; hudSave(k); } g_hudAll = 1.0f; hudSaveLayout(); }
        else if (r == MI_HUDRX) { g_hudMarginX = 0; hudSaveLayout(); }
        else if (r == MI_HUDRY) { g_hudMarginY = 0; hudSaveLayout(); }
        else if (r == MI_TXTSUB) { g_txtSub = 1.0f; txtSave(); }
        else if (r == MI_TXTSUBX) { g_txtSubX = 0.0f; txtSave(); }
        else if (r == MI_TXTSUBY) { g_txtSubY = 0.0f; txtSave(); }
        else if (r == MI_TXTMENU) { g_txtMenu = 1.0f; txtSave(); }
    }
    g_clickL = g_clickR = 0;
    if (g_drag >= 0) { if (g_lmb) sliderFromCursor(g_drag); else g_drag = -1; }
}

/* ---------------- per-frame text of the info line ---------------- */
static char g_info1[128], g_info2[128];
static u32  g_fpsShown;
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
        if (dt >= 0.5) { g_fpsShown = (u32)((double)fpsCount / dt + 0.5); fpsCount = 0; qLast[0] = q[0]; qLast[1] = q[1]; }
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
    if (g_fovH > 1.0f) { s_dec(n, (int)(g_fovH + 0.5f)); s_cat(g_info2, n); } else s_cat(g_info2, "default");
    s_cat(g_info2, "   V-FOV ");
    if (g_fovV > 1.0f) { s_dec(n, (int)(g_fovV + 0.5f)); s_cat(g_info2, n); s_cat(g_info2, " (stretched)"); } else s_cat(g_info2, "auto");
    s_cat(g_info2, "   FPS limit ");
    if (g_fpsLim > 0.5f) { s_dec(n, (int)(g_fpsLim + 0.5f)); s_cat(g_info2, n); } else s_cat(g_info2, "off");
    s_cat(g_info2, "   F6 menu   F12 info line");
}

static void sliderGeometry(int item, float frac, int active) {
    float y = (float)g_rowY[item] + 11.0f, x0 = (float)g_barX, x1 = x0 + SL_W, xk;
    if (frac < 0) frac = 0;
    if (frac > 1) frac = 1;
    xk = x0 + (x1 - x0) * frac;
    addQuad(g_bv, &g_nbv, MAXBV, x0, y - 2, x1, y + 2, 0xFF505860);
    addQuad(g_bv, &g_nbv, MAXBV, x0, y - 2, xk, y + 2, active ? 0xFFFFD040 : 0xFF30C050);
    addQuad(g_bv, &g_nbv, MAXBV, xk - 3, y - 7, xk + 3, y + 7, 0xFFFFFFFF);
}
static void button(int* r, int x, int y, const char* label, int hover) {
    int w = s_len(label) * g_cw + 12;
    r[0] = x; r[1] = y + 1; r[2] = x + w; r[3] = y + g_rowH - 2;
    addQuad(g_bv, &g_nbv, MAXBV, (float)r[0], (float)r[1], (float)r[2], (float)r[3], hover ? 0xFF606878 : 0xFF3A4048);
    qTextS((float)(x + 6), (float)(y + 3), label, 0x00FFFFFF);
}
static void cursorGeometry(void) {
    float x = (float)g_curX, y = (float)g_curY;
    Vtx* v = g_cv; int k;
    v[0].x = x;     v[0].y = y;      v[1].x = x + 12; v[1].y = y + 12; v[2].x = x;      v[2].y = y + 17;
    v[3].x = x + 4; v[3].y = y + 12; v[4].x = x + 7;  v[4].y = y + 12; v[5].x = x + 10; v[5].y = y + 19;
    v[6].x = x + 4; v[6].y = y + 12; v[7].x = x + 10; v[7].y = y + 19; v[8].x = x + 7;  v[8].y = y + 20;
    for (k = 0; k < 9; k++) { v[k].z = 0; v[k].rhw = 1; v[k].c = 0xFFFFFFFF; }
    g_ncv = 9;
}

static void menuGeometry(void) {
    char t[96], n[24];
    float h = 108, v = 60;
    int i, hov = g_menu ? hitRow() : -1, x;
    camFov(&h, &v);
    g_panW = 14 * g_cw + SL_W + 40 * g_cw + 40;
    g_panX = 8; g_panY = g_vram ? 8 + 2 * 18 + 16 : 8;
    { int vis = 0; for (i = 0; i < MI_COUNT; i++) g_rowY[i] = rowVisible(i) ? g_panY + 8 + (vis++) * g_rowH : -10000; g_nVisRows = vis; }
    g_barX = g_panX + 12 + 14 * g_cw;
    addQuad(g_bv, &g_nbv, MAXBV, (float)g_panX, (float)g_panY, (float)(g_panX + g_panW), (float)(g_panY + 16 + g_nVisRows * g_rowH), 0xD0101820);
    for (i = 0; i < MI_COUNT; i++) if (isHeaderRow(i) && g_rowY[i] > -1000) {      /* section headers with a rule */
        static const char* hd[5] = { "FIELD OF VIEW (FOV)", "FRAME RATE", "HUD", "TEXT", "MISC" };
        int k = i == MI_SEC_FOV ? 0 : i == MI_SEC_FPS ? 1 : i == MI_SEC_HUD ? 2 : i == MI_SEC_TXT ? 3 : 4;
        float ly = (float)g_rowY[i] + (float)g_rowH * 0.5f + 1.0f, tx = (float)(g_panX + 12 + (s_len(hd[k]) + 1) * g_cw);
        qTextS((float)(g_panX + 12), (float)(g_rowY[i] + 3), hd[k], 0x0040C0FF);
        addQuad(g_bv, &g_nbv, MAXBV, tx, ly, (float)(g_panX + g_panW - 12), ly + 1, 0x80406080);
    }
    if (hov > 0 && !isButtonRow(hov) && !isHeaderRow(hov)) addQuad(g_bv, &g_nbv, MAXBV, (float)g_panX + 2, (float)g_rowY[hov], (float)(g_panX + g_panW - 2), (float)(g_rowY[hov] + g_rowH), 0x40FFFFFF);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TITLE] + 3), "GRAPHICS MOD v" VERSION "      F6 close  |  right click on slider = default", 0x0000FFFF);
    /* H-FOV */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HFOV] + 3), "H-FOV", 0x00FFFFFF);
    sliderGeometry(MI_HFOV, ((g_fovH > 1 ? g_fovH : h) - 60.0f) / 90.0f, g_drag == MI_HFOV);
    if (g_fovH > 1) { s_dec(t, (int)(g_fovH + 0.5f)); s_cat(t, " deg"); } else { s_cpy(t, "default ("); s_dec(n, (int)(h + 0.5f)); s_cat(t, n); s_cat(t, ")"); }
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_HFOV] + 3), t, g_fovH > 1 ? 0x0000FF00 : 0x00C0C0C0);
    /* V-FOV */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_VFOV] + 3), "V-FOV", 0x00FFFFFF);
    sliderGeometry(MI_VFOV, ((g_fovV > 1 ? g_fovV : v) - 30.0f) / 100.0f, g_drag == MI_VFOV);
    if (g_fovV > 1) { s_dec(t, (int)(g_fovV + 0.5f)); s_cat(t, " deg (stretched)"); } else { s_cpy(t, "auto ("); s_dec(n, (int)(v + 0.5f)); s_cat(t, n); s_cat(t, ")"); }
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_VFOV] + 3), t, g_fovV > 1 ? 0x0060C0FF : 0x00C0C0C0);
    /* both */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_BOTH] + 3), "H + V", 0x00FFFFFF);
    x = g_barX;
    button(g_btnMinus, x, g_rowY[MI_BOTH], "- smaller", g_menu && inRect(g_btnMinus)); x = g_btnMinus[2] + 8;
    button(g_btnPlus, x, g_rowY[MI_BOTH], "+ larger", g_menu && inRect(g_btnPlus)); x = g_btnPlus[2] + 8;
    s_cpy(t, "Step "); s_dec(n, (int)g_bothStep); s_cat(t, n); s_cat(t, " deg");
    button(g_btnStep, x, g_rowY[MI_BOTH], t, g_menu && inRect(g_btnStep)); x = g_btnStep[2] + 8;
    button(g_btnLink, x, g_rowY[MI_BOTH], g_fovLink ? "Link: ON" : "Link: off", g_menu && inRect(g_btnLink));
    if (g_fovLink) addQuad(g_bv, &g_nbv, MAXBV, (float)g_btnLink[0], (float)g_btnLink[3] - 2, (float)g_btnLink[2], (float)g_btnLink[3], 0xFF30C050);
    qTextS((float)(g_btnLink[2] + 10), (float)(g_rowY[MI_BOTH] + 3), g_fovLink ? "H+V sliders together" : "keeps ratio", 0x00A0A0A0);
    /* FOV presets */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_FOVPRE] + 3), "Presets", 0x00FFFFFF);
    x = g_barX;
    for (i = 0; i < 5; i++) {
        int on = g_fovPre[i] ? (g_fovH > 1 && (int)(g_fovH + 0.5f) == g_fovPre[i] && g_fovV < 1) : (g_fovH < 1 && g_fovV < 1);
        if (g_fovPre[i]) { s_dec(t, g_fovPre[i]); s_cat(t, " deg"); } else s_cpy(t, "Default");
        button(g_btnPre[i], x, g_rowY[MI_FOVPRE], t, g_menu && inRect(g_btnPre[i]));
        if (on) addQuad(g_bv, &g_nbv, MAXBV, (float)g_btnPre[i][0], (float)g_btnPre[i][3] - 2, (float)g_btnPre[i][2], (float)g_btnPre[i][3], 0xFF30C050);
        x = g_btnPre[i][2] + 8;
    }
    /* menu FOV (v0.26) */
    {
        int im = inMenu();
        qTextS((float)(g_panX + 12), (float)(g_rowY[MI_MFOVH] + 3), "Menu H-FOV", 0x00FFFFFF);
        sliderGeometry(MI_MFOVH, ((g_fovMH > 1 ? g_fovMH : (g_fovH > 1 ? g_fovH : h)) - 60.0f) / 90.0f, g_drag == MI_MFOVH);
        if (g_fovMH > 1) { s_dec(t, (int)(g_fovMH + 0.5f)); s_cat(t, " deg"); } else s_cpy(t, menuFovOn() ? "default" : "same as game");
        s_cat(t, im ? "   (in menu now)" : "   (for main/pause menu)");
        qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_MFOVH] + 3), t, g_fovMH > 1 ? 0x0000FF00 : 0x00C0C0C0);
        qTextS((float)(g_panX + 12), (float)(g_rowY[MI_MFOVV] + 3), "Menu V-FOV", 0x00FFFFFF);
        sliderGeometry(MI_MFOVV, ((g_fovMV > 1 ? g_fovMV : v) - 30.0f) / 100.0f, g_drag == MI_MFOVV);
        if (g_fovMV > 1) { s_dec(t, (int)(g_fovMV + 0.5f)); s_cat(t, " deg (stretched)"); } else s_cpy(t, menuFovOn() ? "auto" : "same as game");
        qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_MFOVV] + 3), t, g_fovMV > 1 ? 0x0060C0FF : 0x00C0C0C0);
    }
    /* FPS limit */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_FPS] + 3), "FPS limit", 0x00FFFFFF);
    sliderGeometry(MI_FPS, g_fpsLim / 240.0f, g_drag == MI_FPS);
    if (g_fpsLim > 0.5f) { s_dec(t, (int)(g_fpsLim + 0.5f)); s_cat(t, " FPS"); } else s_cpy(t, "off (unlimited)");
    s_cat(t, "   now "); s_dec(n, (int)g_fpsShown); s_cat(t, n);
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_FPS] + 3), t, g_fpsLim > 0.5f ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_FPSPRE] + 3), "Presets", 0x00FFFFFF);
    x = g_barX;
    for (i = 0; i < 7; i++) {
        if (g_fpsPre[i]) s_dec(t, g_fpsPre[i]); else s_cpy(t, "Off");
        button(g_btnFps[i], x, g_rowY[MI_FPSPRE], t, g_menu && inRect(g_btnFps[i]));
        if ((int)(g_fpsLim + 0.5f) == g_fpsPre[i]) addQuad(g_bv, &g_nbv, MAXBV, (float)g_btnFps[i][0], (float)g_btnFps[i][3] - 2, (float)g_btnFps[i][2], (float)g_btnFps[i][3], 0xFF30C050);
        x = g_btnFps[i][2] + 8;
    }
    qTextS((float)(x + 6), (float)(g_rowY[MI_FPSPRE] + 3), "Num/ = next step", 0x00A0A0A0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDALL] + 3), "Size", 0x00FFFFFF);
    sliderGeometry(MI_HUDALL, (g_hudAll - 0.5f) / 2.5f, g_drag == MI_HUDALL);
    s_flt1(n, g_hudAll); s_cpy(t, n); s_cat(t, g_hudAdv ? "x  (drag = set all elements equal)" : "x  (all elements)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_HUDALL] + 3), t, g_hudAll > 1.001f || g_hudAll < 0.999f ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDADV] + 3), g_hudAdv ? "[-] Advanced: single elements (ON)" : "[+] Advanced: single elements",
           g_hudAdv ? 0x0000FF00 : 0x00FFFFFF);
    if (g_hudAdv) for (i = 0; i < NHUD; i++) {
        int it = MI_HUD0 + i;
        HudNode* hn = &g_hud[i];
        s_cpy(t, "   "); s_cat(t, g_hudLabel[i]);
        qTextS((float)(g_panX + 12), (float)(g_rowY[it] + 3), t, 0x00FFFFFF);
        sliderGeometry(it, (g_hudScale[i] - 0.5f) / 2.5f, g_drag == it);
        s_flt1(n, g_hudScale[i]); s_cpy(t, n); s_cat(t, "x");
        s_cat(t, !hn->node ? "  (not found yet)" : "");
        qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[it] + 3), t, g_hudScale[i] > 1.001f || g_hudScale[i] < 0.999f ? 0x0000FF00 : 0x00C0C0C0);
    }
    /* HUD layout presets + edge distance */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDLAY] + 3), "Layout", 0x00FFFFFF);
    x = g_barX;
    for (i = 0; i < 4; i++) {
        button(g_btnLay[i], x, g_rowY[MI_HUDLAY], g_layoutName[i], g_menu && inRect(g_btnLay[i]));
        if (g_hudLayout == i) addQuad(g_bv, &g_nbv, MAXBV, (float)g_btnLay[i][0], (float)g_btnLay[i][3] - 2, (float)g_btnLay[i][2], (float)g_btnLay[i][3], 0xFF30C050);
        x = g_btnLay[i][2] + 8;
    }
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDRX] + 3), "Margin X", 0x00FFFFFF);
    sliderGeometry(MI_HUDRX, (g_hudMarginX + 20.0f) / 320.0f, g_drag == MI_HUDRX);
    s_dec(t, (int)g_hudMarginX); s_cat(t, g_hudLayout == 2 ? "  (no effect when centered)" : "  (distance to side edge)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_HUDRX] + 3), t, g_hudMarginX != 0 ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDRY] + 3), "Margin Y", 0x00FFFFFF);
    sliderGeometry(MI_HUDRY, (g_hudMarginY + 20.0f) / 320.0f, g_drag == MI_HUDRY);
    s_dec(t, (int)g_hudMarginY); s_cat(t, "  (distance to top/bottom edge)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_HUDRY] + 3), t, g_hudMarginY != 0 ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_HUDRESET] + 3), " >  Reset HUD (size, layout, margins)", 0x00FFFFFF);
    /* texts (v0.24) */
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TXTSUB] + 3), "Subtitles", 0x00FFFFFF);
    sliderGeometry(MI_TXTSUB, (g_txtSub - 0.5f) / 2.5f, g_drag == MI_TXTSUB);
    s_flt1(n, g_txtSub); s_cpy(t, n); s_cat(t, "x  (subtitles / messages)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_TXTSUB] + 3), t, g_txtSub != 1.0f ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TXTSUBX] + 3), "  Pos. X", 0x00FFFFFF);
    sliderGeometry(MI_TXTSUBX, (g_txtSubX + 300.0f) / 600.0f, g_drag == MI_TXTSUBX);
    s_dec(t, (int)g_txtSubX); s_cat(t, "  (- left / + right)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_TXTSUBX] + 3), t, g_txtSubX != 0 ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TXTSUBY] + 3), "  Pos. Y", 0x00FFFFFF);
    sliderGeometry(MI_TXTSUBY, (g_txtSubY + 300.0f) / 600.0f, g_drag == MI_TXTSUBY);
    s_dec(t, (int)g_txtSubY); s_cat(t, "  (- up / + down)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_TXTSUBY] + 3), t, g_txtSubY != 0 ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TXTMENU] + 3), "Menu font", 0x00FFFFFF);
    sliderGeometry(MI_TXTMENU, (g_txtMenu - 0.5f) / 2.5f, g_drag == MI_TXTMENU);
    s_flt1(n, g_txtMenu); s_cpy(t, n); s_cat(t, "x  (game menus, loading screen)");
    qTextS((float)(g_barX + SL_W + 14), (float)(g_rowY[MI_TXTMENU] + 3), t, g_txtMenu != 1.0f ? 0x0000FF00 : 0x00C0C0C0);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_TXTRESET] + 3), " >  Reset texts", 0x00FFFFFF);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_INFO] + 3), g_vram ? "[X] Info line top left (F12)" : "[ ] Info line top left (F12)", g_vram ? 0x0000FF00 : 0x00FFFFFF);
    qTextS((float)(g_panX + 12), (float)(g_rowY[MI_CLOSE] + 3), " >  Close (F6)", 0x00FFFFFF);
    if (g_menu) cursorGeometry();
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

static void overlayFrame(void* back) {
    void* dev;
    u32 d[31];
    if (!g_dd || !o_CreateSurface || !o_Blt) return;
    if (!g_diState) diHook();
    memset(d, 0, sizeof(d)); d[0] = 124;
    if (((PFN_GetSurfDesc)(*(void***)back)[22])(back, d) == 0 && d[2] && d[3]) { g_surfH = (int)d[2]; g_surfW = (int)d[3]; }
    g_subBotPrev = g_subBotCur; g_subBotCur = 0.0f;
    if (g_lastMenu >= 0 && inMenu() != g_lastMenu && (menuFovOn() || g_lastMenu != inMenu())) fovRebuild();   /* v0.26: menu <-> game */      /* v0.25: subtitle block bottom of the frame just drawn */
    infoUpdate();
    if (g_menu) menuInput();
    hudApply();
    if (!g_vram && !g_menu) return;
    dev = gameDevice();
    if (dev) buildFont();
    g_nbv = g_nqv = g_ncv = 0;
    if (dev && g_fontTex) {
        if (g_vram) {
            int w1 = s_len(g_info1), w2 = s_len(g_info2), w = (w1 > w2 ? w1 : w2) * g_cw + 16;
            addQuad(g_bv, &g_nbv, MAXBV, 8, 8, (float)(8 + w), 8 + 2 * 18 + 6, 0xC0101010);
            qTextS(14, 11, g_info1, 0x0080FFFF);
            qTextS(14, 29, g_info2, 0x00C0C0C0);
        }
        if (g_menu) menuGeometry();
        if (d3dFlush(dev)) return;
    }
    if (g_vram) infoDrawGdi(back);                        /* fallback */
}

/* keys: F6 menu, F12 info line, Ins/Home/Del = H-FOV, with Shift = V-FOV, with Ctrl = both */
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
static void fovKeys(void) {
    static int prevF12, prevF6, held[3];
    static const int vk[3] = { 0x2D /*Ins*/, 0x24 /*Home*/, 0x2E /*Del*/ };
    int focus = g_hwnd && GetForegroundWindow() == g_hwnd, i, d;
    int shift = (GetAsyncKeyState(0x10) & 0x8000) != 0, ctrl = (GetAsyncKeyState(0x11) & 0x8000) != 0;
    d = (GetAsyncKeyState(0x7B /*F12*/) & 0x8000) != 0;
    if (d && !prevF12 && focus) g_vram ^= 1;
    prevF12 = d;
    d = (GetAsyncKeyState(0x75 /*F6*/) & 0x8000) != 0;
    if (d && !prevF6 && focus) {
        g_menu ^= 1; g_drag = -1;
        if (g_menu) { g_curX = g_surfW / 3; g_curY = 200; if (g_diState < 0) logS("Menu opened without mouse hook"); }
    }
    prevF6 = d;
    {   /* Num/ steps through the FPS presets (was the trainer's key) */
        static int prevDiv;
        d = (GetAsyncKeyState(0x6F) & 0x8000) != 0;
        if (d && !prevDiv && focus) {
            int k;
            for (k = 0; k < 7; k++) if ((float)g_fpsPre[k] > g_fpsLim + 0.5f) break;
            g_fpsLim = (float)g_fpsPre[k < 7 ? k : 0]; fpsSave();
        }
        prevDiv = d;
    }
    for (i = 0; i < 3; i++) {
        d = focus && (GetAsyncKeyState(vk[i]) & 0x8000) != 0;
        if (!d) { held[i] = 0; continue; }
        held[i]++;
        if (held[i] != 1 && (i == 2 || held[i] < 20 || (held[i] % 3))) continue;   /* auto-repeat after 20 frames */
        if (ctrl) { if (i == 2) { g_fovH = 0; g_fovV = 0; } else fovStepBoth(i == 0 ? -g_bothStep : g_bothStep); }
        else if (shift) { if (i == 2) g_fovV = 0; else fovStepV(i == 0 ? -1.0f : 1.0f); }
        else { if (i == 2) g_fovH = 0; else { fovFreezeV(); fovStepH(i == 0 ? -1.0f : 1.0f); } }
        fovApply();
    }
}

/* the game presents with BltFast(primary, x, y, backbuffer) (0x4BBC55): turn it into a stretching Blt */
static HRESULT WINAPI h_BltFast(void* This, u32 x, u32 y, void* src, int* sr, u32 tr) {
    int r[4];
    if (This == g_primary && src) { fovKeys(); overlayFrame(src); fpsLimit(); }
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

static void applyHorPlus(void) {
    float aspect;
    char t[128], n[24];
    g_fovHooked = hookSetFov();
    if (g_fovHooked) hookProjection();
    hookFindChild();
    hookItemDraw();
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

static void install(void) {
    char t[160], n[16];
    s_cpy(t, "Graphics Mod v" VERSION " loaded");
    logS(t);
    /* only patch the 2003 EXE we analysed */
    if (IsBadReadPtr((void*)IAT_GETPROFSTR, 4) || IsBadReadPtr((void*)0x00632340, 12) ||
        !s_ieq((const char*)0x00632340, "VIDEO_SizeY")) { logS("Unknown WillRock.exe - graphics mod inactive"); return; }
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
    if (!o_GetProfStr || !o_DDCreateEx || !o_CreateWindowExA || !o_SetWindowLongA || !o_MoveWindow || !o_SetWindowPos)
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
    } else if (reason == 0) logS(res ? "Process is exiting (DLL_PROCESS_DETACH)" : "Graphics mod unloaded");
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
*/
