// ==WindhawkMod==
// @id              google-calendar-widget
// @name            Google Calendar Glass Widget
// @description     Floating frosted-glass desktop calendar widget that auto-fetches Google Calendar (.ics) events, reminders, and tasks, with a live bottom opacity slider.
// @version         1.0.0
// @author          Custom
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lwinhttp -ldwmapi -lshell32 -lole32 -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Google Calendar Glass Widget

A sleek, translucent dark frosted-glass desktop calendar widget for Windows
inspired by modern mobile glass calendar widgets:

- **Auto-fetches Google Calendar** in the background via WinHTTP using your
  **Secret address in iCal format (`.ics`)** (no OAuth server required).
- **Tasks & Reminders**:
  - Supports multi-day spanning event bars, single-day event pills, and
    left-accent reminder/timed task chips.
  - Parses both `VEVENT` and `VTODO` entries (including recurring `RRULE`
    events and `EXDATE` exclusions).
  - Includes built-in persistent **local Tasks & Reminders** via the **`+`**
    button or by clicking any day cell (check off / delete items directly).
- **Live Opacity Slider at the Bottom**: Drag (or scroll the mouse wheel over)
  the slim bottom bar to adjust transparency in real time. The value is saved
  automatically across restarts.
- **Drag & Customize**: Drag the header to reposition, click `<` / `>` to browse
  months, click the `[day]` badge to jump back to today, click the status dot to
  force a sync, or right-click for window mode (`Pin to Desktop`, `Normal`,
  `Always on Top`), lock position, and reset options.

## How to connect your Google Calendar

1. Open [Google Calendar](https://calendar.google.com) on the web.
2. On the left sidebar, hover over your calendar -> click **⋮** ->
   **Settings and sharing**.
3. Scroll down to **Integrate calendar** and copy the
   **Secret address in iCal format** (`https://calendar.google.com/calendar/ical/.../private-.../basic.ics`).
4. Paste it into **Google Calendar iCal URLs** in this mod's **Settings** tab.

### Optional per-calendar color & style
Each line in `calendarUrls` can be either:
- Just the URL: `https://.../basic.ics`
- Or `URL|#HEX|style`, e.g.:
  - `https://.../study.ics|#7E57C2|pill`
  - `https://.../reminders.ics|#2D86C8|accent`

### About Google Tasks
Google Calendar's `.ics` feed exports all events, holidays, and multi-day
items, while standalone Google Tasks (`tasks.google.com`) are not exported by
Google into `.ics` feeds. You can:
- Put reminder events in a dedicated Google Calendar and paste its `.ics` URL
  into **Reminders Calendar URL** (auto-styled with a left accent bar).
- Add/check off quick local Tasks & Reminders directly inside the widget using
  the **`+`** button.
- Connect any CalDAV/iCloud/Nextcloud `.ics` feed that exports `VTODO` tasks.

## Controls
- **Left / Right arrows (`<` `>`)**: Previous / next month
- **`+` button**: Add a local Task, Reminder, or Event
- **`[day]` button**: Jump to today's month
- **Status dot (beside `>`)**: Click to refresh immediately
- **Click any day cell**: Open day details popup (view events, check/delete tasks)
- **Drag header**: Move the widget
- **Drag any edge or corner**: Resize the widget (auto-saved)
- **Bottom slider**: Drag or scroll wheel to adjust opacity live
- **Right-click**: Menu (Refresh, Today, Add Task, Window Mode, Lock, Reset Position & Size, Open Google Calendar)
- **Hotkey (default `Ctrl+Alt+C`)**: Toggle show / hide
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- calendarUrls:
  - ""
  $name: Google Calendar iCal URLs (.ics)
  $description: "Paste one or more Secret iCal URLs (basic.ics). Optional format: URL|#HEX|pill or URL|#HEX|accent"
- remindersUrl: ""
  $name: Reminders Calendar URL (.ics)
  $description: Optional separate Google Calendar iCal URL whose items are drawn with a left accent bar (like reminder chips).
- refreshMinutes: 10
  $name: Auto-refresh interval (minutes)
  $description: How often to re-fetch your calendars in the background (minimum 1 minute).
- weekStartsOnMonday: true
  $name: Week starts on Monday
  $description: Enabled shows M T W T F S S; disabled shows S M T W T F S.
- defaultOpacity: 82
  $name: Default opacity (%)
  $description: Initial opacity (15-100). Moving the bottom slider overrides and saves your live opacity.
- opacityMode: glass
  $name: Opacity slider mode
  $description: Glass keeps event pills and text crisp while fading the card background; Whole fades the entire widget.
  $options:
  - glass: Glass background only (keeps text crisp)
  - whole: Entire widget
- enableBlur: true
  $name: Frosted glass blur-behind
  $description: Enables Windows blur-behind clipped to the rounded widget shape.
- windowMode: desktop
  $name: Window mode
  $description: Choose whether the calendar stays pinned to the desktop, behaves normally, or stays always on top.
  $options:
  - desktop: Pin to desktop (behind other windows)
  - normal: Normal window
  - topmost: Always on top
- widgetWidth: 380
  $name: Widget width (px at 96 DPI)
  $description: Width of the calendar card (scaled automatically for monitor DPI).
- widgetHeight: 540
  $name: Widget height (px at 96 DPI)
  $description: Height of the calendar card (scaled automatically for monitor DPI).
- cornerRadius: 24
  $name: Corner radius (px)
  $description: Roundness of the outer card corners.
- lockPosition: false
  $name: Lock widget position & size
  $description: Prevents accidentally dragging or resizing the widget.
- showWeekendsRed: true
  $name: Highlight Sundays in red
  $description: Renders Sunday column header and day numbers in red.
- styleTimedAsAccent: true
  $name: Style timed short events as reminder chips
  $description: Single-day timed events render as dark chips with a colored left bar, like "Recharge".
- showDemoEventsWhenEmpty: true
  $name: Show sample preview when no URL is set
  $description: Displays sample events/reminders until you add a Google Calendar iCal URL.
- fontFamily: Segoe UI
  $name: Font family
  $description: Font used throughout the calendar widget.
- toggleHotkey: Ctrl+Alt+C
  $name: Toggle visibility hotkey
  $description: "Global hotkey to show or hide the widget (leave empty to disable). Examples: Ctrl+Alt+C, Ctrl+Shift+K."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <winhttp.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <map>
#include <mutex>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// ============================================================================
// Constants & Custom Window Messages
// ============================================================================

static constexpr wchar_t kWidgetClassName[]   = L"WhGoogleCalendarWidgetWnd";
static constexpr wchar_t kAddDlgClassName[]   = L"WhGoogleCalendarAddDlgWnd";
static constexpr wchar_t kDayPopupClassName[] = L"WhGoogleCalendarDayPopupWnd";
static constexpr wchar_t kMutexName[]         = L"Local\\WhGoogleCalendarWidgetSingleton";

static constexpr UINT WM_APP_DATA_UPDATED     = WM_APP + 1;
static constexpr UINT WM_APP_SETTINGS_CHANGED = WM_APP + 2;
static constexpr UINT WM_APP_QUIT             = WM_APP + 3;
static constexpr UINT WM_APP_REFRESH_STATUS   = WM_APP + 4;

static constexpr UINT_PTR TIMER_REFRESH_ID    = 1001;
static constexpr UINT_PTR TIMER_CLOCK_ID      = 1002;
static constexpr UINT_PTR TIMER_STATUS_FADE   = 1003;

static constexpr int HOTKEY_TOGGLE_ID         = 2001;

// Context menu IDs
enum {
    IDM_REFRESH = 3001,
    IDM_TODAY,
    IDM_ADD_TASK,
    IDM_MODE_DESKTOP,
    IDM_MODE_NORMAL,
    IDM_MODE_TOPMOST,
    IDM_LOCK_POS,
    IDM_RESET_POS,
    IDM_OPEN_GCAL,
    IDM_HIDE,
};

// Child control IDs for Quick Add dialog
enum {
    IDC_ADD_TITLE = 4001,
    IDC_ADD_DATE,
    IDC_ADD_TIME,
    IDC_ADD_TYPE,
    IDC_ADD_COLOR,
    IDC_ADD_NOTES,
    IDC_ADD_SAVE,
    IDC_ADD_CANCEL,
};

// Undocumented blur-behind API structs (loaded dynamically from user32.dll)
typedef enum _ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    ACCENT_INVALID_STATE = 5,
} ACCENT_STATE;

typedef struct _ACCENT_POLICY {
    ACCENT_STATE AccentState;
    DWORD AccentFlags;
    DWORD GradientColor;
    DWORD AnimationId;
} ACCENT_POLICY;

typedef struct _WINDOWCOMPOSITIONATTRIBDATA {
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
} WINDOWCOMPOSITIONATTRIBDATA;

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
using GetDpiForWindow_t = UINT(WINAPI*)(HWND);

// ============================================================================
// Data Models
// ============================================================================

enum class WindowMode {
    Desktop,
    Normal,
    Topmost,
};

enum class OpacityMode {
    Glass,
    Whole,
};

enum class EventStyle {
    Pill,
    Accent,
};

enum class EventKind {
    Event,
    Reminder,
    Task,
};

struct CalendarFeedConfig {
    std::wstring url;
    std::wstring colorHex;  // empty or "auto" for automatic palette
    EventStyle style = EventStyle::Pill;
    bool forceAccent = false;
};

struct ModSettings {
    std::vector<CalendarFeedConfig> feeds;
    int refreshMinutes = 10;
    bool weekStartsOnMonday = true;
    int defaultOpacity = 82;
    OpacityMode opacityMode = OpacityMode::Glass;
    bool enableBlur = true;
    WindowMode windowMode = WindowMode::Desktop;
    int widgetWidth = 380;
    int widgetHeight = 540;
    int cornerRadius = 24;
    bool lockPosition = false;
    bool showWeekendsRed = true;
    bool styleTimedAsAccent = true;
    bool showDemoEventsWhenEmpty = true;
    std::wstring fontFamily = L"Segoe UI";
    std::wstring toggleHotkey = L"Ctrl+Alt+C";
};

struct CalendarItem {
    std::wstring id;
    std::wstring title;
    std::wstring description;
    std::wstring location;
    int64_t startDay = 0;     // inclusive epoch day (days since 1970-01-01)
    int64_t endDay = 0;       // inclusive epoch day
    int startMinutes = -1;    // -1 for all-day, else 0..1439
    int endMinutes = -1;      // -1 for all-day, else 0..1439
    bool isAllDay = true;
    bool completed = false;
    bool isLocal = false;
    EventKind kind = EventKind::Event;
    EventStyle style = EventStyle::Pill;
    DWORD rgb = 0x7E57C2;     // 0x00RRGGBB
};

struct LocalTask {
    std::wstring id;
    std::wstring title;
    std::wstring notes;
    int year = 2026;
    int month = 1;
    int day = 1;
    int minutes = -1;         // -1 = all-day
    bool completed = false;
    EventKind kind = EventKind::Task;
    DWORD rgb = 0x2D86C8;
};

enum class SyncState {
    Idle,
    Syncing,
    Ok,
    Error,
};

struct HitButton {
    Gdiplus::RectF rect;
    int id = 0;
};

// Screenshot-matched rich dark-mode color palette (0x00RRGGBB)
static constexpr DWORD kPalette[] = {
    0x7E57C2,  // Purple (React / Three.js)
    0xA83A3A,  // Crimson (MATH / BIO / Universal / Upload)
    0x228E94,  // Teal / Cyan (Vue.js / Twitter clone)
    0x1E7E4A,  // Emerald Green (Holidays / Christmas)
    0xB58B16,  // Amber / Gold (Saloon / Tain)
    0x2D86C8,  // Sky Blue (Recharge / GIT)
    0x5D646B,  // Slate Gray (Movie)
};

// ============================================================================
// Global State
// ============================================================================

static HANDLE g_singletonMutex = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_fetchWakeEvent = nullptr;
static HANDLE g_uiThread = nullptr;
static HANDLE g_fetchThread = nullptr;
static ULONG_PTR g_gdiplusToken = 0;

static std::mutex g_stateMutex;
static ModSettings g_settings;
static std::vector<CalendarItem> g_remoteItems;
static std::vector<LocalTask> g_localTasks;
static SyncState g_syncState = SyncState::Idle;
static std::wstring g_syncStatusText;
static bool g_feedsDirty = true;

static std::atomic<HWND> g_hwndWidget{nullptr};
static std::atomic<HWND> g_hwndAddDlg{nullptr};
static std::atomic<HWND> g_hwndDayPopup{nullptr};
static std::atomic<bool> g_exiting{false};
static std::atomic<int> g_opacityPercent{82};

// UI thread-only state
static int g_viewYear = 2026;
static int g_viewMonth = 12;
static int g_todayYear = 2026;
static int g_todayMonth = 12;
static int g_todayDay = 22;
static int g_hoverId = 0;          // 0=none, 1=prev, 2=next, 3=add, 4=today, 5=sync, 6=slider, 100+cellIdx=day
static int g_hoverResizeEdge = 0;  // bitmask: 1=L, 2=R, 4=T, 8=B
static int g_resizeEdge = 0;
static bool g_draggingWindow = false;
static bool g_draggingSlider = false;
static bool g_resizingWindow = false;
static POINT g_dragStartMouse = {};
static POINT g_dragStartWin = {};
static RECT g_resizeStartRect = {};
static int g_currentWidth = 380;
static int g_currentHeight = 540;
static int g_currentRadius = 24;
static int g_blurW = 0;
static int g_blurH = 0;
static UINT g_currentDpi = 96;

static constexpr int RESIZE_LEFT   = 1;
static constexpr int RESIZE_RIGHT  = 2;
static constexpr int RESIZE_TOP    = 4;
static constexpr int RESIZE_BOTTOM = 8;
static bool g_widgetHidden = false;
static bool g_blurApplied = false;
static bool g_trackingMouse = false;
static bool g_showOkDotTemporarily = false;

static HitButton g_btnPrev, g_btnNext, g_btnAdd, g_btnToday, g_btnSync;
static Gdiplus::RectF g_sliderHitRect;
static Gdiplus::RectF g_sliderTrackRect;
static Gdiplus::RectF g_gridRect;
static int g_gridRows = 5;
static int64_t g_gridFirstDay = 0;

// Add-dialog state
static int g_addDefaultYear = 2026;
static int g_addDefaultMonth = 12;
static int g_addDefaultDay = 22;
static HBRUSH g_darkDlgBrush = nullptr;
static HBRUSH g_darkEditBrush = nullptr;
static HFONT g_dlgFont = nullptr;
static HFONT g_dlgBoldFont = nullptr;

// Day popup state
static int64_t g_popupEpochDay = 0;
static std::vector<CalendarItem> g_popupItems;
static int g_popupBtnAddHover = 0;
static Gdiplus::RectF g_popupAddRect;
struct PopupRowHit {
    Gdiplus::RectF toggleRect;
    Gdiplus::RectF deleteRect;
    std::wstring localId;
};
static std::vector<PopupRowHit> g_popupRowHits;

// ============================================================================
// String & Utility Helpers
// ============================================================================

static std::wstring GetSettingString(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring result = raw ? raw : L"";
    if (raw) Wh_FreeStringSetting(raw);
    return result;
}

static std::wstring GetSettingStringFmt(PCWSTR fmt, int idx) {
    PCWSTR raw = Wh_GetStringSetting(fmt, idx);
    std::wstring result = raw ? raw : L"";
    if (raw) Wh_FreeStringSetting(raw);
    return result;
}

static std::wstring Trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && iswspace(s[start])) start++;
    size_t end = s.size();
    while (end > start && iswspace(s[end - 1])) end--;
    return s.substr(start, end - start);
}

static std::string TrimA(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) start++;
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n')) end--;
    return s.substr(start, end - start);
}

static std::wstring ToLowerW(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)towlower(ch);
    return s;
}

static std::wstring ToUpperW(std::wstring s) {
    for (auto& ch : s) ch = (wchar_t)towupper(ch);
    return s;
}

static std::wstring Utf8ToWide(const std::string& u8) {
    if (u8.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, u8.data(), (int)u8.size(), nullptr, 0);
    if (len <= 0) {
        len = MultiByteToWideChar(CP_ACP, 0, u8.data(), (int)u8.size(), nullptr, 0);
        if (len <= 0) return L"";
        std::wstring out(len, L'\0');
        MultiByteToWideChar(CP_ACP, 0, u8.data(), (int)u8.size(), &out[0], len);
        return out;
    }
    std::wstring out(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, u8.data(), (int)u8.size(), &out[0], len);
    return out;
}

static std::string WideToUtf8(const std::wstring& ws) {
    if (ws.empty()) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), nullptr, 0, nullptr, nullptr);
    if (len <= 0) return "";
    std::string out(len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, ws.data(), (int)ws.size(), &out[0], len, nullptr, nullptr);
    return out;
}

static DWORD ParseHexColor(const std::wstring& hex, bool* ok = nullptr) {
    if (ok) *ok = false;
    std::wstring t = Trim(hex);
    if (t.empty()) return 0;
    if (t[0] == L'#') t = t.substr(1);
    if (t.size() == 3) {
        std::wstring expanded;
        for (wchar_t c : t) {
            expanded.push_back(c);
            expanded.push_back(c);
        }
        t = expanded;
    }
    if (t.size() != 6) return 0;
    wchar_t* endPtr = nullptr;
    unsigned long val = wcstoul(t.c_str(), &endPtr, 16);
    if (endPtr != t.c_str() + 6) return 0;
    if (ok) *ok = true;
    return (DWORD)(val & 0xFFFFFF);
}

static DWORD HashPaletteColor(const std::wstring& text) {
    uint32_t h = 2166136261u;
    for (wchar_t c : ToLowerW(text)) {
        h ^= (uint32_t)c;
        h *= 16777619u;
    }
    const size_t n = sizeof(kPalette) / sizeof(kPalette[0]);
    return kPalette[h % n];
}

static Gdiplus::Color MakeColor(BYTE a, DWORD rgb) {
    return Gdiplus::Color(a, (BYTE)((rgb >> 16) & 0xFF), (BYTE)((rgb >> 8) & 0xFF), (BYTE)(rgb & 0xFF));
}

static DWORD BrightenRgb(DWORD rgb, float factor) {
    int r = (int)(((rgb >> 16) & 0xFF) * factor + (1.0f - 1.0f / factor) * 30.0f);
    int g = (int)(((rgb >> 8) & 0xFF) * factor + (1.0f - 1.0f / factor) * 30.0f);
    int b = (int)((rgb & 0xFF) * factor + (1.0f - 1.0f / factor) * 30.0f);
    r = (std::max)(0, (std::min)(255, r));
    g = (std::max)(0, (std::min)(255, g));
    b = (std::max)(0, (std::min)(255, b));
    return (DWORD)((r << 16) | (g << 8) | b);
}

static UINT SafeGetDpiForWindow(HWND hwnd) {
    static GetDpiForWindow_t pGetDpiForWindow = nullptr;
    static bool loaded = false;
    if (!loaded) {
        loaded = true;
        HMODULE u32 = GetModuleHandleW(L"user32.dll");
        if (u32) pGetDpiForWindow = (GetDpiForWindow_t)GetProcAddress(u32, "GetDpiForWindow");
    }
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    HDC hdc = GetDC(hwnd);
    UINT dpi = hdc ? (UINT)GetDeviceCaps(hdc, LOGPIXELSX) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return dpi > 0 ? dpi : 96;
}

static float S(float px) {
    return px * ((float)g_currentDpi / 96.0f);
}

static int SI(int px) {
    return MulDiv(px, (int)g_currentDpi, 96);
}

// ============================================================================
// Date Math (Howard Hinnant's exact civil <-> epoch day algorithms)
// ============================================================================

static bool IsLeapYear(int y) {
    return (y % 4 == 0) && ((y % 100 != 0) || (y % 400 == 0));
}

static int DaysInMonth(int y, int m) {
    static const int kDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m < 1 || m > 12) return 30;
    if (m == 2 && IsLeapYear(y)) return 29;
    return kDays[m - 1];
}

static int64_t ToEpochDay(int y, int m, int d) {
    int64_t yy = y - (m <= 2 ? 1 : 0);
    int64_t era = (yy >= 0 ? yy : yy - 399) / 400;
    int64_t yoe = yy - era * 400;
    int64_t mm = m;
    int64_t doy = (153 * (mm + (mm > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static void FromEpochDay(int64_t z, int& y, int& m, int& d) {
    z += 719468;
    int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    int64_t doe = z - era * 146097;
    int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int64_t yy = yoe + era * 400;
    int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int64_t mp = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp + (mp < 10 ? 3 : -9));
    y = (int)(yy + (m <= 2 ? 1 : 0));
}

// 0 = Sunday, 1 = Monday, ..., 6 = Saturday
static int DayOfWeekFromEpoch(int64_t z) {
    int64_t r = (z + 4) % 7;
    return (int)(r < 0 ? r + 7 : r);
}

static const wchar_t* MonthShortName(int m) {
    static const wchar_t* kNames[12] = {
        L"JAN", L"FEB", L"MAR", L"APR", L"MAY", L"JUN",
        L"JUL", L"AUG", L"SEP", L"OCT", L"NOV", L"DEC"
    };
    return (m >= 1 && m <= 12) ? kNames[m - 1] : L"---";
}

static const wchar_t* MonthFullName(int m) {
    static const wchar_t* kNames[12] = {
        L"January", L"February", L"March", L"April", L"May", L"June",
        L"July", L"August", L"September", L"October", L"November", L"December"
    };
    return (m >= 1 && m <= 12) ? kNames[m - 1] : L"";
}

static const wchar_t* WeekdayShortName(int dow) {
    static const wchar_t* kNames[7] = { L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat" };
    return (dow >= 0 && dow < 7) ? kNames[dow] : L"";
}

static std::wstring FormatTime12h(int minutes) {
    if (minutes < 0 || minutes >= 1440) return L"All day";
    int h = minutes / 60;
    int m = minutes % 60;
    const wchar_t* ap = (h >= 12) ? L"PM" : L"AM";
    int h12 = h % 12;
    if (h12 == 0) h12 = 12;
    wchar_t buf[32];
    swprintf_s(buf, L"%d:%02d %s", h12, m, ap);
    return buf;
}

static void RefreshTodayDate() {
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    g_todayYear = st.wYear;
    g_todayMonth = st.wMonth;
    g_todayDay = st.wDay;
}

// ============================================================================
// App Data Directory, Cache & Local Tasks Persistence
// ============================================================================

static std::wstring GetDataDir() {
    wchar_t buf[MAX_PATH] = {};
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", buf, MAX_PATH);
    std::wstring dir = (n > 0 && n < MAX_PATH) ? std::wstring(buf) : std::wstring(L"C:\\Temp");
    dir += L"\\WhGoogleCalendar";
    CreateDirectoryW(dir.c_str(), nullptr);
    return dir;
}

static std::wstring ReadAllTextFile(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    DWORD size = GetFileSize(h, nullptr);
    std::string raw;
    if (size > 0 && size < 16 * 1024 * 1024) {
        raw.resize(size);
        DWORD read = 0;
        ReadFile(h, &raw[0], size, &read, nullptr);
        raw.resize(read);
    }
    CloseHandle(h);
    return Utf8ToWide(raw);
}

static std::string ReadAllBytesFile(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return "";
    DWORD size = GetFileSize(h, nullptr);
    std::string raw;
    if (size > 0 && size < 16 * 1024 * 1024) {
        raw.resize(size);
        DWORD read = 0;
        ReadFile(h, &raw[0], size, &read, nullptr);
        raw.resize(read);
    }
    CloseHandle(h);
    return raw;
}

static void WriteAllBytesFile(const std::wstring& path, const std::string& data) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    if (!data.empty()) {
        WriteFile(h, data.data(), (DWORD)data.size(), &written, nullptr);
    }
    CloseHandle(h);
}

static std::wstring EscapeTaskField(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (c == L'\\') out += L"\\\\";
        else if (c == L'\t') out += L"\\t";
        else if (c == L'\n') out += L"\\n";
        else if (c == L'\r') {}
        else out.push_back(c);
    }
    return out;
}

static std::wstring UnescapeTaskField(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'\\' && i + 1 < s.size()) {
            i++;
            if (s[i] == L'n') out.push_back(L'\n');
            else if (s[i] == L't') out.push_back(L'\t');
            else out.push_back(s[i]);
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

static void SaveLocalTasksLocked() {
    std::wstring path = GetDataDir() + L"\\tasks.dat";
    std::wstring content;
    for (const auto& t : g_localTasks) {
        wchar_t meta[128];
        swprintf_s(meta, L"%04d-%02d-%02d\t%d\t%d\t%d\t%06X\t",
                   t.year, t.month, t.day, t.minutes, t.completed ? 1 : 0, (int)t.kind, t.rgb);
        content += EscapeTaskField(t.id) + L"\t";
        content += meta;
        content += EscapeTaskField(t.title) + L"\t";
        content += EscapeTaskField(t.notes) + L"\n";
    }
    WriteAllBytesFile(path, WideToUtf8(content));
}

static void LoadLocalTasksLocked() {
    g_localTasks.clear();
    std::wstring path = GetDataDir() + L"\\tasks.dat";
    std::wstring text = ReadAllTextFile(path);
    if (text.empty()) return;

    std::wstringstream ss(text);
    std::wstring line;
    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (line.empty()) continue;

        std::vector<std::wstring> parts;
        size_t start = 0;
        while (true) {
            size_t tab = line.find(L'\t', start);
            if (tab == std::wstring::npos) {
                parts.push_back(line.substr(start));
                break;
            }
            parts.push_back(line.substr(start, tab - start));
            start = tab + 1;
        }
        if (parts.size() < 8) continue;

        LocalTask t;
        t.id = UnescapeTaskField(parts[0]);
        swscanf_s(parts[1].c_str(), L"%d-%d-%d", &t.year, &t.month, &t.day);
        t.minutes = _wtoi(parts[2].c_str());
        t.completed = (_wtoi(parts[3].c_str()) != 0);
        int kindVal = _wtoi(parts[4].c_str());
        t.kind = (kindVal == 1) ? EventKind::Reminder : (kindVal == 0 ? EventKind::Event : EventKind::Task);
        t.rgb = (DWORD)wcstoul(parts[5].c_str(), nullptr, 16);
        t.title = UnescapeTaskField(parts[6]);
        t.notes = UnescapeTaskField(parts[7]);
        if (!t.title.empty() && t.month >= 1 && t.month <= 12 && t.day >= 1 && t.day <= 31) {
            g_localTasks.push_back(std::move(t));
        }
    }
}

// ============================================================================
// Demo Preview Events (shown only when no calendar URL is configured)
// ============================================================================

static std::vector<CalendarItem> BuildDemoItems(int year, int month) {
    std::vector<CalendarItem> items;
    auto addSpan = [&](int d1, int d2, const wchar_t* title, DWORD rgb, EventStyle style = EventStyle::Pill, int mins = -1) {
        int maxD = DaysInMonth(year, month);
        if (d1 > maxD) return;
        d2 = (std::min)(d2, maxD);
        CalendarItem it;
        it.title = title;
        it.startDay = ToEpochDay(year, month, d1);
        it.endDay = ToEpochDay(year, month, d2);
        it.isAllDay = (mins < 0);
        it.startMinutes = mins;
        it.endMinutes = (mins >= 0) ? (std::min)(1439, mins + 60) : -1;
        it.rgb = rgb;
        it.style = style;
        it.kind = (style == EventStyle::Accent) ? EventKind::Reminder : EventKind::Event;
        items.push_back(std::move(it));
    };

    addSpan(3, 3, L"MATH", 0xA83A3A);
    addSpan(3, 3, L"Recharge", 0x2D86C8, EventStyle::Accent, 9 * 60 + 30);
    addSpan(5, 5, L"BIO", 0xA83A3A);
    addSpan(10, 10, L"Universal", 0xA83A3A);
    addSpan(12, 12, L"Digital Electronics", 0xA83A3A);
    addSpan(12, 12, L"Haircut", 0xB58B16);
    addSpan(13, 15, L"Three.js", 0x7E57C2);
    addSpan(13, 13, L"GIT", 0x2D86C8, EventStyle::Accent, 18 * 60);
    addSpan(16, 16, L"Tailwind UI", 0x228E94);
    addSpan(17, 31, L"React", 0x7E57C2);
    addSpan(20, 20, L"Windows mail", 0xA83A3A);
    addSpan(23, 25, L"Holiday Break", 0x1E7E4A);
    addSpan(26, 27, L"Vue.js", 0x228E94);
    addSpan(31, 31, L"Upload cert", 0xA83A3A);
    return items;
}

// ============================================================================
// Settings Loading & Hotkey Parsing
// ============================================================================

static CalendarFeedConfig ParseFeedLine(const std::wstring& raw, bool forceAccent) {
    CalendarFeedConfig cfg;
    cfg.forceAccent = forceAccent;
    cfg.style = forceAccent ? EventStyle::Accent : EventStyle::Pill;

    std::wstring line = Trim(raw);
    if (line.empty()) return cfg;

    size_t p1 = line.find(L'|');
    if (p1 == std::wstring::npos) {
        cfg.url = line;
        return cfg;
    }

    cfg.url = Trim(line.substr(0, p1));
    size_t p2 = line.find(L'|', p1 + 1);
    std::wstring part2 = Trim(p2 == std::wstring::npos ? line.substr(p1 + 1) : line.substr(p1 + 1, p2 - p1 - 1));
    if (!part2.empty() && ToLowerW(part2) != L"auto") {
        cfg.colorHex = part2;
    }
    if (p2 != std::wstring::npos) {
        std::wstring part3 = ToLowerW(Trim(line.substr(p2 + 1)));
        if (part3 == L"accent" || part3 == L"reminder" || part3 == L"task") {
            cfg.style = EventStyle::Accent;
            cfg.forceAccent = true;
        } else if (part3 == L"pill" || part3 == L"event") {
            cfg.style = EventStyle::Pill;
            cfg.forceAccent = false;
        }
    }
    return cfg;
}

static bool ParseHotkey(const std::wstring& text, UINT& outMods, UINT& outVk) {
    outMods = 0;
    outVk = 0;
    std::wstring s = ToUpperW(Trim(text));
    if (s.empty()) return false;

    size_t start = 0;
    while (true) {
        size_t plus = s.find(L'+', start);
        std::wstring tok = Trim(plus == std::wstring::npos ? s.substr(start) : s.substr(start, plus - start));
        if (tok == L"CTRL" || tok == L"CONTROL") outMods |= MOD_CONTROL;
        else if (tok == L"ALT") outMods |= MOD_ALT;
        else if (tok == L"SHIFT") outMods |= MOD_SHIFT;
        else if (tok == L"WIN" || tok == L"SUPER") outMods |= MOD_WIN;
        else if (tok.size() == 1 && ((tok[0] >= L'A' && tok[0] <= L'Z') || (tok[0] >= L'0' && tok[0] <= L'9'))) {
            outVk = (UINT)tok[0];
        } else if (tok.size() >= 2 && tok[0] == L'F') {
            int fnum = _wtoi(tok.substr(1).c_str());
            if (fnum >= 1 && fnum <= 24) outVk = (UINT)(VK_F1 + fnum - 1);
        }
        if (plus == std::wstring::npos) break;
        start = plus + 1;
    }
    return outVk != 0;
}

static std::wstring CleanUrl(std::wstring s) {
    // Remove BOM, zero-width spaces, control chars, surrounding quotes & whitespace
    std::wstring cleaned;
    cleaned.reserve(s.size());
    for (wchar_t c : s) {
        if (c == L'\xFEFF' || c == L'\x200B' || c == L'\x200C' || c == L'\x200D' || c == L'\r' || c == L'\n') {
            continue;
        }
        cleaned.push_back(c);
    }
    cleaned = Trim(cleaned);
    while (cleaned.size() >= 2 &&
           ((cleaned.front() == L'"' && cleaned.back() == L'"') ||
            (cleaned.front() == L'\'' && cleaned.back() == L'\''))) {
        cleaned = Trim(cleaned.substr(1, cleaned.size() - 2));
    }
    std::wstring low = ToLowerW(cleaned);
    if (low.rfind(L"webcals://", 0) == 0) {
        cleaned = L"https://" + cleaned.substr(10);
    } else if (low.rfind(L"webcal://", 0) == 0) {
        cleaned = L"https://" + cleaned.substr(9);
    }
    return cleaned;
}

static void AppendSyncLog(const std::wstring& msg) {
    Wh_Log(L"%s", msg.c_str());
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t stamp[48];
    swprintf_s(stamp, L"[%04d-%02d-%02d %02d:%02d:%02d] ",
               st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    std::string line = WideToUtf8(std::wstring(stamp) + msg + L"\r\n");

    std::wstring path = GetDataDir() + L"\\sync.log";
    HANDLE h = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        DWORD sz = GetFileSize(h, nullptr);
        if (sz > 128 * 1024) {
            CloseHandle(h);
            h = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                            nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        }
        if (h != INVALID_HANDLE_VALUE) {
            DWORD written = 0;
            WriteFile(h, line.data(), (DWORD)line.size(), &written, nullptr);
            CloseHandle(h);
        }
    }
}

static void LoadSettings() {
    ModSettings ns;
    for (int i = 0; i < 16; i++) {
        std::wstring raw = Trim(GetSettingStringFmt(L"calendarUrls[%d]", i));
        if (raw.empty()) continue;
        auto cfg = ParseFeedLine(raw, false);
        cfg.url = CleanUrl(cfg.url);
        if (!cfg.url.empty()) ns.feeds.push_back(std::move(cfg));
    }

    std::wstring remUrl = Trim(GetSettingString(L"remindersUrl"));
    if (!remUrl.empty()) {
        auto cfg = ParseFeedLine(remUrl, true);
        cfg.url = CleanUrl(cfg.url);
        if (!cfg.url.empty()) ns.feeds.push_back(std::move(cfg));
    }
    AppendSyncLog(L"LoadSettings: " + std::to_wstring(ns.feeds.size()) + L" feed(s) configured");

    ns.refreshMinutes = (std::max)(1, (std::min)(1440, Wh_GetIntSetting(L"refreshMinutes")));
    ns.weekStartsOnMonday = (Wh_GetIntSetting(L"weekStartsOnMonday") != 0);
    ns.defaultOpacity = (std::max)(15, (std::min)(100, Wh_GetIntSetting(L"defaultOpacity")));

    std::wstring opMode = ToLowerW(Trim(GetSettingString(L"opacityMode")));
    ns.opacityMode = (opMode == L"whole") ? OpacityMode::Whole : OpacityMode::Glass;

    ns.enableBlur = (Wh_GetIntSetting(L"enableBlur") != 0);

    std::wstring wm = ToLowerW(Trim(GetSettingString(L"windowMode")));
    if (wm == L"topmost") ns.windowMode = WindowMode::Topmost;
    else if (wm == L"normal") ns.windowMode = WindowMode::Normal;
    else ns.windowMode = WindowMode::Desktop;

    ns.widgetWidth = (std::max)(280, (std::min)(900, Wh_GetIntSetting(L"widgetWidth")));
    ns.widgetHeight = (std::max)(340, (std::min)(1200, Wh_GetIntSetting(L"widgetHeight")));
    ns.cornerRadius = (std::max)(0, (std::min)(48, Wh_GetIntSetting(L"cornerRadius")));
    ns.lockPosition = (Wh_GetIntSetting(L"lockPosition") != 0);
    ns.showWeekendsRed = (Wh_GetIntSetting(L"showWeekendsRed") != 0);
    ns.styleTimedAsAccent = (Wh_GetIntSetting(L"styleTimedAsAccent") != 0);
    ns.showDemoEventsWhenEmpty = (Wh_GetIntSetting(L"showDemoEventsWhenEmpty") != 0);

    std::wstring ff = Trim(GetSettingString(L"fontFamily"));
    ns.fontFamily = ff.empty() ? L"Segoe UI" : ff;
    ns.toggleHotkey = Trim(GetSettingString(L"toggleHotkey"));

    std::lock_guard<std::mutex> lock(g_stateMutex);
    bool feedsChanged = (g_settings.feeds.size() != ns.feeds.size());
    if (!feedsChanged) {
        for (size_t i = 0; i < ns.feeds.size(); i++) {
            if (g_settings.feeds[i].url != ns.feeds[i].url ||
                g_settings.feeds[i].colorHex != ns.feeds[i].colorHex ||
                g_settings.feeds[i].style != ns.feeds[i].style) {
                feedsChanged = true;
                break;
            }
        }
    }
    g_settings = std::move(ns);
    if (feedsChanged) g_feedsDirty = true;
}

// ============================================================================
// RFC 5545 iCalendar (.ics) Parser
// ============================================================================

struct IcsDateTime {
    int year = 0, month = 0, day = 0;
    int hour = 0, minute = 0, second = 0;
    bool isDateOnly = false;
    bool isUtc = false;
    bool valid = false;
};

static bool ParseIcsDateTime(const std::string& val, bool forceDateOnly, IcsDateTime& out) {
    out = IcsDateTime{};
    std::string s = TrimA(val);
    if (s.size() < 8) return false;

    auto readDigits = [&](size_t pos, size_t len, int& dst) -> bool {
        if (pos + len > s.size()) return false;
        int v = 0;
        for (size_t i = 0; i < len; i++) {
            char c = s[pos + i];
            if (c < '0' || c > '9') return false;
            v = v * 10 + (c - '0');
        }
        dst = v;
        return true;
    };

    if (!readDigits(0, 4, out.year) || !readDigits(4, 2, out.month) || !readDigits(6, 2, out.day)) {
        return false;
    }
    if (out.month < 1 || out.month > 12 || out.day < 1 || out.day > 31) return false;

    if (forceDateOnly || s.size() == 8 || s[8] != 'T') {
        out.isDateOnly = true;
        out.valid = true;
        return true;
    }

    if (s.size() >= 13) {
        readDigits(9, 2, out.hour);
        readDigits(11, 2, out.minute);
    }
    if (s.size() >= 15) {
        readDigits(13, 2, out.second);
    }
    if (s.back() == 'Z' || s.back() == 'z') {
        out.isUtc = true;
    }

    if (out.isUtc) {
        SYSTEMTIME utc = {};
        utc.wYear = (WORD)out.year;
        utc.wMonth = (WORD)out.month;
        utc.wDay = (WORD)out.day;
        utc.wHour = (WORD)out.hour;
        utc.wMinute = (WORD)out.minute;
        utc.wSecond = (WORD)out.second;
        SYSTEMTIME local = {};
        if (SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) {
            out.year = local.wYear;
            out.month = local.wMonth;
            out.day = local.wDay;
            out.hour = local.wHour;
            out.minute = local.wMinute;
            out.second = local.wSecond;
            out.isUtc = false;
        }
    }

    out.isDateOnly = false;
    out.valid = true;
    return true;
}

static int ParseIcsDurationDays(const std::string& dur, int& outExtraMinutes) {
    outExtraMinutes = 0;
    std::string s = TrimA(dur);
    if (s.empty()) return 0;
    size_t i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    if (i >= s.size() || s[i] != 'P') return 0;
    i++;

    bool inTime = false;
    int days = 0;
    int num = 0;
    bool hasNum = false;
    for (; i < s.size(); i++) {
        char c = s[i];
        if (c == 'T') { inTime = true; continue; }
        if (c >= '0' && c <= '9') {
            num = num * 10 + (c - '0');
            hasNum = true;
            continue;
        }
        if (hasNum) {
            if (!inTime) {
                if (c == 'W') days += num * 7;
                else if (c == 'D') days += num;
            } else {
                if (c == 'H') outExtraMinutes += num * 60;
                else if (c == 'M') outExtraMinutes += num;
            }
            num = 0;
            hasNum = false;
        }
    }
    return days;
}

static std::string UnescapeIcsText(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); i++) {
        if (in[i] == '\\' && i + 1 < in.size()) {
            char n = in[++i];
            if (n == 'n' || n == 'N') out.push_back('\n');
            else if (n == ',' || n == ';' || n == '\\') out.push_back(n);
            else out.push_back(n);
        } else {
            out.push_back(in[i]);
        }
    }
    return out;
}

struct IcsByDay {
    int ordinal = 0;  // 0 = every occurrence in month, else e.g. 1 = first, -1 = last
    int dow = 0;      // 0=Sun..6=Sat
};

struct IcsRRule {
    bool valid = false;
    std::string freq; // DAILY, WEEKLY, MONTHLY, YEARLY
    int interval = 1;
    int count = 0;    // 0 = unlimited
    int64_t untilDay = 0;
    bool hasUntil = false;
    std::vector<IcsByDay> byDay;
    std::vector<int> byMonthDay;
    std::vector<int> byMonth;
};

static int ParseDowCode(const std::string& code) {
    if (code == "SU") return 0;
    if (code == "MO") return 1;
    if (code == "TU") return 2;
    if (code == "WE") return 3;
    if (code == "TH") return 4;
    if (code == "FR") return 5;
    if (code == "SA") return 6;
    return -1;
}

static IcsRRule ParseRRule(const std::string& val) {
    IcsRRule r;
    std::stringstream ss(val);
    std::string part;
    while (std::getline(ss, part, ';')) {
        size_t eq = part.find('=');
        if (eq == std::string::npos) continue;
        std::string k = part.substr(0, eq);
        std::string v = TrimA(part.substr(eq + 1));
        for (auto& c : k) c = (char)toupper((unsigned char)c);

        if (k == "FREQ") {
            for (auto& c : v) c = (char)toupper((unsigned char)c);
            r.freq = v;
            r.valid = true;
        } else if (k == "INTERVAL") {
            r.interval = (std::max)(1, atoi(v.c_str()));
        } else if (k == "COUNT") {
            r.count = (std::max)(0, atoi(v.c_str()));
        } else if (k == "UNTIL") {
            IcsDateTime u;
            if (ParseIcsDateTime(v, false, u)) {
                r.untilDay = ToEpochDay(u.year, u.month, u.day);
                r.hasUntil = true;
            }
        } else if (k == "BYDAY") {
            std::stringstream ds(v);
            std::string tok;
            while (std::getline(ds, tok, ',')) {
                tok = TrimA(tok);
                if (tok.size() < 2) continue;
                std::string code = tok.substr(tok.size() - 2);
                for (auto& c : code) c = (char)toupper((unsigned char)c);
                int dow = ParseDowCode(code);
                if (dow < 0) continue;
                int ord = 0;
                if (tok.size() > 2) ord = atoi(tok.substr(0, tok.size() - 2).c_str());
                r.byDay.push_back({ ord, dow });
            }
        } else if (k == "BYMONTHDAY") {
            std::stringstream ds(v);
            std::string tok;
            while (std::getline(ds, tok, ',')) {
                int md = atoi(TrimA(tok).c_str());
                if (md != 0 && md >= -31 && md <= 31) r.byMonthDay.push_back(md);
            }
        } else if (k == "BYMONTH") {
            std::stringstream ds(v);
            std::string tok;
            while (std::getline(ds, tok, ',')) {
                int mo = atoi(TrimA(tok).c_str());
                if (mo >= 1 && mo <= 12) r.byMonth.push_back(mo);
            }
        }
    }
    return r;
}

static DWORD MapCssColorOrHex(const std::wstring& c, bool* ok = nullptr) {
    if (ok) *ok = false;
    std::wstring low = ToLowerW(Trim(c));
    if (low.empty()) return 0;
    if (low[0] == L'#') return ParseHexColor(low, ok);
    static const std::pair<const wchar_t*, DWORD> kNamed[] = {
        { L"tomato", 0xC43E32 }, { L"flamingo", 0xD46B6E }, { L"tangerine", 0xD96D1E },
        { L"banana", 0xC79B16 }, { L"sage", 0x268E68 }, { L"basil", 0x1E7E4A },
        { L"peacock", 0x228E94 }, { L"blueberry", 0x3D62BA }, { L"lavender", 0x7E57C2 },
        { L"grape", 0x8E44AD }, { L"graphite", 0x5D646B }, { L"red", 0xA83A3A },
        { L"blue", 0x2D86C8 }, { L"green", 0x1E7E4A }, { L"purple", 0x7E57C2 },
        { L"orange", 0xD96D1E }, { L"yellow", 0xB58B16 }, { L"teal", 0x228E94 },
        { L"cyan", 0x228E94 }, { L"gray", 0x5D646B }, { L"grey", 0x5D646B },
    };
    for (const auto& kv : kNamed) {
        if (low == kv.first) {
            if (ok) *ok = true;
            return kv.second;
        }
    }
    return ParseHexColor(low, ok);
}

static void ParseIcsFeedInto(const std::string& rawBytes,
                             const CalendarFeedConfig& feed,
                             int64_t windowStart,
                             int64_t windowEnd,
                             std::vector<CalendarItem>& out) {
    if (rawBytes.empty()) return;

    // Strip UTF-8 BOM if present
    size_t startPos = 0;
    if (rawBytes.size() >= 3 && (unsigned char)rawBytes[0] == 0xEF &&
        (unsigned char)rawBytes[1] == 0xBB && (unsigned char)rawBytes[2] == 0xBF) {
        startPos = 3;
    }

    // RFC 5545 line unfolding
    std::vector<std::string> lines;
    lines.reserve(2048);
    std::string cur;
    for (size_t i = startPos; i < rawBytes.size(); i++) {
        char c = rawBytes[i];
        if (c == '\r') continue;
        if (c == '\n') {
            if (i + 1 < rawBytes.size() && (rawBytes[i + 1] == ' ' || rawBytes[i + 1] == '\t')) {
                i++; // folded continuation line
                continue;
            }
            lines.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) lines.push_back(cur);

    bool hasFeedColor = false;
    DWORD feedColor = ParseHexColor(feed.colorHex, &hasFeedColor);

    struct RawComp {
        bool isTodo = false;
        std::wstring summary;
        std::wstring description;
        std::wstring location;
        std::wstring uid;
        std::wstring colorStr;
        std::wstring status;
        IcsDateTime dtStart;
        IcsDateTime dtEnd;
        IcsDateTime due;
        IcsDateTime recurrenceId;
        int durationDays = 0;
        int durationMins = 0;
        bool hasDuration = false;
        IcsRRule rrule;
        std::set<int64_t> exDates;
    };

    // First pass: collect all RECURRENCE-ID overrides so moved/edited occurrences
    // replace the original RRULE slot instead of showing duplicates.
    std::set<std::wstring> overrideKeys;
    {
        bool scanComp = false;
        int scanAlarm = 0;
        std::wstring scanUid;
        IcsDateTime scanRecId;
        for (const auto& line : lines) {
            if (line == "BEGIN:VEVENT" || line == "BEGIN:VTODO") {
                scanComp = true; scanAlarm = 0; scanUid.clear(); scanRecId = IcsDateTime{};
                continue;
            }
            if (line == "BEGIN:VALARM" && scanComp) { scanAlarm++; continue; }
            if (line == "END:VALARM" && scanComp) { if (scanAlarm > 0) scanAlarm--; continue; }
            if (line == "END:VEVENT" || line == "END:VTODO") {
                if (scanComp && !scanUid.empty() && scanRecId.valid) {
                    int64_t rd = ToEpochDay(scanRecId.year, scanRecId.month, scanRecId.day);
                    overrideKeys.insert(scanUid + L"|" + std::to_wstring(rd));
                }
                scanComp = false;
                continue;
            }
            if (!scanComp || scanAlarm > 0) continue;
            size_t colon = line.find(':');
            if (colon == std::string::npos) continue;
            std::string ph = line.substr(0, colon);
            std::string pv = line.substr(colon + 1);
            size_t semi = ph.find(';');
            std::string pn = TrimA(semi == std::string::npos ? ph : ph.substr(0, semi));
            std::string pp = (semi == std::string::npos) ? "" : ph.substr(semi + 1);
            for (auto& ch : pn) ch = (char)toupper((unsigned char)ch);
            for (auto& ch : pp) ch = (char)toupper((unsigned char)ch);
            if (pn == "UID") scanUid = Utf8ToWide(TrimA(pv));
            else if (pn == "RECURRENCE-ID") {
                bool dOnly = (pp.find("VALUE=DATE") != std::string::npos && pp.find("VALUE=DATE-TIME") == std::string::npos);
                ParseIcsDateTime(pv, dOnly, scanRecId);
            }
        }
    }

    bool inComp = false;
    int alarmDepth = 0;
    RawComp comp;
    std::wstring calColorStr;

    auto emitComp = [&](const RawComp& c) {
        if (c.summary.empty()) return;
        IcsDateTime start = c.dtStart.valid ? c.dtStart : c.due;
        if (!start.valid) return;

        int64_t baseStartDay = ToEpochDay(start.year, start.month, start.day);
        int64_t baseEndDay = baseStartDay;
        int startMins = start.isDateOnly ? -1 : (start.hour * 60 + start.minute);
        int endMins = -1;

        if (!c.isTodo) {
            if (c.dtEnd.valid) {
                int64_t rawEnd = ToEpochDay(c.dtEnd.year, c.dtEnd.month, c.dtEnd.day);
                if (start.isDateOnly || c.dtEnd.isDateOnly) {
                    // RFC 5545 exclusive DTEND for all-day events
                    baseEndDay = (rawEnd > baseStartDay) ? (rawEnd - 1) : baseStartDay;
                } else {
                    endMins = c.dtEnd.hour * 60 + c.dtEnd.minute;
                    if (rawEnd > baseStartDay && endMins == 0) {
                        baseEndDay = rawEnd - 1;
                        endMins = 1439;
                    } else {
                        baseEndDay = (std::max)(baseStartDay, rawEnd);
                    }
                }
            } else if (c.hasDuration) {
                if (start.isDateOnly) {
                    baseEndDay = baseStartDay + (std::max)(0, c.durationDays - 1);
                } else {
                    int totalMins = startMins + c.durationDays * 1440 + c.durationMins;
                    int extraDays = totalMins / 1440;
                    baseEndDay = baseStartDay + extraDays;
                    endMins = totalMins % 1440;
                }
            } else if (!start.isDateOnly) {
                endMins = (std::min)(1439, startMins + 60);
            }
        }

        int64_t spanDays = baseEndDay - baseStartDay;
        bool completed = (ToUpperW(c.status) == L"COMPLETED");

        // Resolve color
        DWORD rgb = 0;
        bool colorResolved = false;
        if (hasFeedColor) {
            rgb = feedColor;
            colorResolved = true;
        }
        if (!colorResolved && !c.colorStr.empty()) {
            rgb = MapCssColorOrHex(c.colorStr, &colorResolved);
        }
        if (!colorResolved && !calColorStr.empty()) {
            rgb = MapCssColorOrHex(calColorStr, &colorResolved);
        }
        if (!colorResolved) {
            rgb = HashPaletteColor(c.summary);
        }

        auto pushOcc = [&](int64_t occStart, bool fromRRule) {
            if (c.exDates.count(occStart)) return;
            if (fromRRule && !c.uid.empty() && overrideKeys.count(c.uid + L"|" + std::to_wstring(occStart))) return;
            int64_t occEnd = occStart + spanDays;
            if (occEnd < windowStart || occStart > windowEnd) return;

            CalendarItem item;
            item.id = c.uid;
            item.title = c.summary;
            item.description = c.description;
            item.location = c.location;
            item.startDay = occStart;
            item.endDay = occEnd;
            item.isAllDay = start.isDateOnly;
            item.startMinutes = startMins;
            item.endMinutes = endMins;
            item.completed = completed;
            item.isLocal = false;
            item.rgb = rgb;

            if (c.isTodo) {
                item.kind = EventKind::Task;
                item.style = EventStyle::Accent;
            } else if (feed.forceAccent) {
                item.kind = EventKind::Reminder;
                item.style = EventStyle::Accent;
            } else {
                item.kind = EventKind::Event;
                item.style = EventStyle::Pill;
            }
            out.push_back(std::move(item));
        };

        if (!c.rrule.valid) {
            pushOcc(baseStartDay, false);
            return;
        }

        // Expand RRULE within visible window
        const IcsRRule& r = c.rrule;
        int64_t hardEnd = r.hasUntil ? (std::min)(windowEnd, r.untilDay) : windowEnd;
        int emittedCount = 0;
        auto checkLimit = [&](int64_t day) -> bool {
            if (day > hardEnd) return false;
            if (r.count > 0 && emittedCount >= r.count) return false;
            return true;
        };

        if (r.freq == "DAILY") {
            int64_t step = (int64_t)r.interval;
            int64_t d = baseStartDay;
            if (r.count == 0 && d + spanDays < windowStart) {
                int64_t jump = (windowStart - spanDays - d) / step;
                if (jump > 0) d += jump * step;
            }
            for (int iter = 0; iter < 4000 && checkLimit(d); iter++, d += step) {
                if (c.exDates.count(d)) continue;
                emittedCount++;
                pushOcc(d, true);
            }
        } else if (r.freq == "WEEKLY") {
            // RFC 5545 default week start is Monday (WKST=MO)
            int64_t baseMonIdx = (DayOfWeekFromEpoch(baseStartDay) + 6) % 7;
            int64_t weekZero = baseStartDay - baseMonIdx;
            std::vector<int> monOffsets;
            if (!r.byDay.empty()) {
                for (const auto& bd : r.byDay) monOffsets.push_back((bd.dow + 6) % 7);
                std::sort(monOffsets.begin(), monOffsets.end());
                monOffsets.erase(std::unique(monOffsets.begin(), monOffsets.end()), monOffsets.end());
            } else {
                monOffsets.push_back((int)baseMonIdx);
            }

            int64_t weekStep = (int64_t)r.interval * 7;
            int64_t wk = weekZero;
            if (r.count == 0 && wk + 7 + spanDays < windowStart) {
                int64_t jump = (windowStart - spanDays - wk - 7) / weekStep;
                if (jump > 0) wk += jump * weekStep;
            }
            for (int iter = 0; iter < 1500 && wk <= hardEnd; iter++, wk += weekStep) {
                for (int off : monOffsets) {
                    int64_t d = wk + off;
                    if (d < baseStartDay) continue;
                    if (!checkLimit(d)) return;
                    if (c.exDates.count(d)) continue;
                    emittedCount++;
                    pushOcc(d, true);
                }
            }
        } else if (r.freq == "MONTHLY") {
            int y = start.year, m = start.month;
            for (int iter = 0; iter < 2400; iter++) {
                int dim = DaysInMonth(y, m);
                int64_t firstOfM = ToEpochDay(y, m, 1);
                if (firstOfM > hardEnd) break;

                if (!r.byDay.empty()) {
                    std::vector<int> days;
                    for (const auto& bd : r.byDay) {
                        if (bd.ordinal > 0) {
                            int firstDow = DayOfWeekFromEpoch(firstOfM);
                            int offset = (bd.dow - firstDow + 7) % 7;
                            int dayNum = 1 + offset + (bd.ordinal - 1) * 7;
                            if (dayNum <= dim) days.push_back(dayNum);
                        } else if (bd.ordinal < 0) {
                            int lastDow = DayOfWeekFromEpoch(ToEpochDay(y, m, dim));
                            int back = (lastDow - bd.dow + 7) % 7;
                            int dayNum = dim - back + (bd.ordinal + 1) * 7;
                            if (dayNum >= 1) days.push_back(dayNum);
                        } else {
                            for (int dn = 1; dn <= dim; dn++) {
                                if (DayOfWeekFromEpoch(ToEpochDay(y, m, dn)) == bd.dow) days.push_back(dn);
                            }
                        }
                    }
                    std::sort(days.begin(), days.end());
                    for (int dn : days) {
                        int64_t d = ToEpochDay(y, m, dn);
                        if (d < baseStartDay) continue;
                        if (!checkLimit(d)) return;
                        if (c.exDates.count(d)) continue;
                        emittedCount++;
                        pushOcc(d, true);
                    }
                } else if (!r.byMonthDay.empty()) {
                    std::vector<int> days;
                    for (int md : r.byMonthDay) {
                        int dn = (md > 0) ? md : (dim + 1 + md);
                        if (dn >= 1 && dn <= dim) days.push_back(dn);
                    }
                    std::sort(days.begin(), days.end());
                    for (int dn : days) {
                        int64_t d = ToEpochDay(y, m, dn);
                        if (d < baseStartDay) continue;
                        if (!checkLimit(d)) return;
                        if (c.exDates.count(d)) continue;
                        emittedCount++;
                        pushOcc(d, true);
                    }
                } else {
                    if (start.day <= dim) {
                        int64_t d = ToEpochDay(y, m, start.day);
                        if (d >= baseStartDay) {
                            if (!checkLimit(d)) return;
                            if (!c.exDates.count(d)) {
                                emittedCount++;
                                pushOcc(d, true);
                            }
                        }
                    }
                }

                m += r.interval;
                while (m > 12) { m -= 12; y++; }
            }
        } else if (r.freq == "YEARLY") {
            int y = start.year;
            std::vector<int> months = r.byMonth.empty() ? std::vector<int>{ start.month } : r.byMonth;
            std::sort(months.begin(), months.end());
            for (int iter = 0; iter < 300; iter++, y += r.interval) {
                if (ToEpochDay(y, 1, 1) > hardEnd) break;
                for (int mo : months) {
                    int dim = DaysInMonth(y, mo);
                    if (start.day > dim) continue;
                    int64_t d = ToEpochDay(y, mo, start.day);
                    if (d < baseStartDay) continue;
                    if (!checkLimit(d)) return;
                    if (c.exDates.count(d)) continue;
                    emittedCount++;
                    pushOcc(d, true);
                }
            }
        } else {
            pushOcc(baseStartDay, false);
        }
    };

    for (const auto& line : lines) {
        if (line == "BEGIN:VEVENT") {
            inComp = true;
            alarmDepth = 0;
            comp = RawComp{};
            comp.isTodo = false;
            continue;
        }
        if (line == "BEGIN:VTODO") {
            inComp = true;
            alarmDepth = 0;
            comp = RawComp{};
            comp.isTodo = true;
            continue;
        }
        if (line == "BEGIN:VALARM" && inComp) {
            alarmDepth++;
            continue;
        }
        if (line == "END:VALARM" && inComp) {
            if (alarmDepth > 0) alarmDepth--;
            continue;
        }
        if (line == "END:VEVENT" || line == "END:VTODO") {
            if (inComp) emitComp(comp);
            inComp = false;
            alarmDepth = 0;
            continue;
        }
        if (inComp && alarmDepth > 0) continue;

        size_t colon = line.find(':');
        if (colon == std::string::npos) continue;
        std::string propHead = line.substr(0, colon);
        std::string propVal = line.substr(colon + 1);

        size_t semi = propHead.find(';');
        std::string propName = TrimA((semi == std::string::npos) ? propHead : propHead.substr(0, semi));
        std::string propParams = (semi == std::string::npos) ? "" : propHead.substr(semi + 1);
        for (auto& c : propName) c = (char)toupper((unsigned char)c);
        std::string paramsUpper = propParams;
        for (auto& c : paramsUpper) c = (char)toupper((unsigned char)c);

        if (!inComp) {
            if (propName == "X-APPLE-CALENDAR-COLOR" || propName == "COLOR") {
                calColorStr = Utf8ToWide(TrimA(propVal));
            }
            continue;
        }

        bool isDateOnly = (paramsUpper.find("VALUE=DATE") != std::string::npos &&
                           paramsUpper.find("VALUE=DATE-TIME") == std::string::npos);

        if (propName == "SUMMARY") {
            comp.summary = Utf8ToWide(UnescapeIcsText(propVal));
        } else if (propName == "DESCRIPTION") {
            comp.description = Utf8ToWide(UnescapeIcsText(propVal));
        } else if (propName == "LOCATION") {
            comp.location = Utf8ToWide(UnescapeIcsText(propVal));
        } else if (propName == "UID") {
            comp.uid = Utf8ToWide(TrimA(propVal));
        } else if (propName == "COLOR") {
            comp.colorStr = Utf8ToWide(TrimA(propVal));
        } else if (propName == "STATUS") {
            comp.status = Utf8ToWide(TrimA(propVal));
        } else if (propName == "DTSTART") {
            ParseIcsDateTime(propVal, isDateOnly, comp.dtStart);
        } else if (propName == "DTEND") {
            ParseIcsDateTime(propVal, isDateOnly, comp.dtEnd);
        } else if (propName == "DUE") {
            ParseIcsDateTime(propVal, isDateOnly, comp.due);
        } else if (propName == "DURATION") {
            comp.durationDays = ParseIcsDurationDays(propVal, comp.durationMins);
            comp.hasDuration = true;
        } else if (propName == "RRULE") {
            comp.rrule = ParseRRule(propVal);
        } else if (propName == "EXDATE") {
            std::stringstream es(propVal);
            std::string tok;
            while (std::getline(es, tok, ',')) {
                IcsDateTime ex;
                if (ParseIcsDateTime(tok, isDateOnly, ex)) {
                    comp.exDates.insert(ToEpochDay(ex.year, ex.month, ex.day));
                }
            }
        }
    }
}

// ============================================================================
// WinHTTP Fetching & Background Sync Thread
// ============================================================================

static std::mutex g_httpMutex;
static HINTERNET g_activeHttpRequest = nullptr;

static bool HttpGetBytes(const std::wstring& url, std::string& outBytes, std::wstring& outErr) {
    outBytes.clear();
    outErr.clear();

    if (url.empty()) {
        outErr = L"Empty URL";
        return false;
    }

    std::wstring lowUrl = ToLowerW(url);
    if (lowUrl.find(L"/calendar/embed") != std::wstring::npos) {
        outErr = L"Use Secret iCal (.ics) URL, not embed";
        return false;
    }

    URL_COMPONENTS uc = {};
    uc.dwStructSize = sizeof(uc);
    std::vector<wchar_t> hostBuf(512, 0);
    std::vector<wchar_t> pathBuf(4096, 0);
    std::vector<wchar_t> extraBuf(4096, 0);
    uc.lpszHostName = hostBuf.data();
    uc.dwHostNameLength = (DWORD)hostBuf.size();
    uc.lpszUrlPath = pathBuf.data();
    uc.dwUrlPathLength = (DWORD)pathBuf.size();
    uc.lpszExtraInfo = extraBuf.data();
    uc.dwExtraInfoLength = (DWORD)extraBuf.size();

    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &uc)) {
        outErr = L"Invalid calendar URL";
        return false;
    }

    std::wstring fullPath = std::wstring(pathBuf.data()) + std::wstring(extraBuf.data());
    if (fullPath.empty()) fullPath = L"/";

    HINTERNET hSession = WinHttpOpen(L"WhGoogleCalendarWidget/1.0",
                                     WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        hSession = WinHttpOpen(L"WhGoogleCalendarWidget/1.0",
                               WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                               WINHTTP_NO_PROXY_NAME,
                               WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if (!hSession) {
        outErr = L"WinHttpOpen failed";
        return false;
    }

    WinHttpSetTimeouts(hSession, 8000, 10000, 15000, 15000);
    DWORD redir = WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS;
    WinHttpSetOption(hSession, WINHTTP_OPTION_REDIRECT_POLICY, &redir, sizeof(redir));

    bool isHttps = (uc.nScheme == INTERNET_SCHEME_HTTPS);
    INTERNET_PORT port = uc.nPort ? uc.nPort : (isHttps ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT);

    HINTERNET hConnect = WinHttpConnect(hSession, hostBuf.data(), port, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        outErr = L"Connection failed";
        return false;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", fullPath.c_str(), nullptr,
                                            WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                            isHttps ? WINHTTP_FLAG_SECURE : 0);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        outErr = L"Request creation failed";
        return false;
    }

    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        g_activeHttpRequest = hRequest;
    }

    BOOL ok = WinHttpSendRequest(hRequest,
                                 L"Accept: text/calendar, text/plain, */*\r\nCache-Control: no-cache\r\n",
                                 (DWORD)-1L,
                                 WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
    if (ok) ok = WinHttpReceiveResponse(hRequest, nullptr);

    auto closeHttpHandles = [&]() {
        HINTERNET toClose = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_httpMutex);
            if (g_activeHttpRequest == hRequest) {
                toClose = hRequest;
                g_activeHttpRequest = nullptr;
            }
        }
        if (toClose) WinHttpCloseHandle(toClose);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
    };

    if (!ok) {
        DWORD err = GetLastError();
        wchar_t buf[64];
        swprintf_s(buf, L"HTTP error (%lu)", err);
        outErr = buf;
        closeHttpHandles();
        return false;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    WinHttpQueryHeaders(hRequest, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusSize, WINHTTP_NO_HEADER_INDEX);
    if (statusCode < 200 || statusCode >= 300) {
        wchar_t buf[64];
        if (statusCode == 404) swprintf_s(buf, L"HTTP 404 (check Secret .ics URL)");
        else if (statusCode == 403 || statusCode == 401) swprintf_s(buf, L"HTTP %lu (not public; use Secret URL)", statusCode);
        else swprintf_s(buf, L"HTTP %lu", statusCode);
        outErr = buf;
        closeHttpHandles();
        return false;
    }

    char chunk[16384];
    DWORD read = 0;
    while (WinHttpReadData(hRequest, chunk, sizeof(chunk), &read) && read > 0) {
        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) break;
        if (outBytes.size() + read > 12 * 1024 * 1024) break;
        outBytes.append(chunk, read);
        read = 0;
    }

    closeHttpHandles();
    if (outBytes.empty()) {
        outErr = L"Empty response from server";
        return false;
    }
    if (outBytes.find("BEGIN:VCALENDAR") == std::string::npos) {
        outErr = L"Got HTML/text, not .ics (use Secret URL)";
        return false;
    }
    return true;
}

static size_t ParseAndPublishFeeds(const std::vector<CalendarFeedConfig>& feeds,
                                   const std::vector<std::string>& rawFeeds) {
    // Expand a generous range: 14 months back through 24 months forward
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    int64_t nowDay = ToEpochDay(st.wYear, st.wMonth, st.wDay);
    int64_t winStart = nowDay - 450;
    int64_t winEnd = nowDay + 750;

    std::vector<CalendarItem> parsed;
    for (size_t i = 0; i < feeds.size() && i < rawFeeds.size(); i++) {
        if (!rawFeeds[i].empty()) {
            ParseIcsFeedInto(rawFeeds[i], feeds[i], winStart, winEnd, parsed);
        }
    }

    size_t count = parsed.size();
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_remoteItems = std::move(parsed);
    }
    HWND hwnd = g_hwndWidget.load();
    if (hwnd) PostMessageW(hwnd, WM_APP_DATA_UPDATED, 0, 0);
    return count;
}

static DWORD WINAPI FetchThreadProc(LPVOID) {
    // Step 1: Load cached .ics feeds immediately for instant startup
    {
        std::vector<CalendarFeedConfig> feeds;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            feeds = g_settings.feeds;
        }
        if (!feeds.empty()) {
            std::vector<std::string> cached(feeds.size());
            std::wstring dir = GetDataDir();
            bool anyCache = false;
            for (size_t i = 0; i < feeds.size(); i++) {
                wchar_t fname[64];
                swprintf_s(fname, L"\\cache_%zu.ics", i);
                cached[i] = ReadAllBytesFile(dir + fname);
                if (!cached[i].empty()) anyCache = true;
            }
            if (anyCache) ParseAndPublishFeeds(feeds, cached);
        }
    }

    HANDLE handles[2] = { g_stopEvent, g_fetchWakeEvent };
    while (true) {
        std::vector<CalendarFeedConfig> feeds;
        {
            std::lock_guard<std::mutex> lock(g_stateMutex);
            feeds = g_settings.feeds;
            g_feedsDirty = false;
        }

        if (!feeds.empty()) {
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                g_syncState = SyncState::Syncing;
                g_syncStatusText = L"Syncing calendars...";
            }
            HWND hwnd = g_hwndWidget.load();
            if (hwnd) PostMessageW(hwnd, WM_APP_REFRESH_STATUS, 0, 0);

            std::vector<std::string> rawFeeds(feeds.size());
            std::wstring dir = GetDataDir();
            int okCount = 0;
            std::wstring lastErr;

            for (size_t i = 0; i < feeds.size(); i++) {
                if (WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return 0;
                std::string bytes;
                std::wstring err;
                wchar_t fname[64];
                swprintf_s(fname, L"\\cache_%zu.ics", i);

                if (HttpGetBytes(feeds[i].url, bytes, err)) {
                    okCount++;
                    wchar_t logBuf[128];
                    swprintf_s(logBuf, L"Feed %zu OK: %zu bytes", i, bytes.size());
                    AppendSyncLog(logBuf);
                    rawFeeds[i] = std::move(bytes);
                    WriteAllBytesFile(dir + fname, rawFeeds[i]);
                } else {
                    lastErr = err;
                    AppendSyncLog(L"Feed " + std::to_wstring(i) + L" ERROR: " + err);
                    rawFeeds[i] = ReadAllBytesFile(dir + fname);
                }
            }

            size_t totalItems = ParseAndPublishFeeds(feeds, rawFeeds);
            AppendSyncLog(L"Parsed total visible items: " + std::to_wstring(totalItems));

            SYSTEMTIME st = {};
            GetLocalTime(&st);
            wchar_t timeBuf[32];
            swprintf_s(timeBuf, L"%02d:%02d", st.wHour, st.wMinute);

            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                if (okCount == (int)feeds.size()) {
                    g_syncState = SyncState::Ok;
                    g_syncStatusText = std::wstring(L"Synced ") + timeBuf + L" (" + std::to_wstring(totalItems) + L")";
                } else if (okCount > 0) {
                    g_syncState = SyncState::Error;
                    g_syncStatusText = std::wstring(L"Partial: ") + lastErr;
                } else {
                    g_syncState = SyncState::Error;
                    g_syncStatusText = lastErr.empty() ? L"Sync failed" : lastErr;
                }
            }
            hwnd = g_hwndWidget.load();
            if (hwnd) PostMessageW(hwnd, WM_APP_REFRESH_STATUS, 1, 0);
        } else {
            AppendSyncLog(L"No calendar URL configured in settings.");
            std::lock_guard<std::mutex> lock(g_stateMutex);
            g_remoteItems.clear();
            g_syncState = SyncState::Idle;
            g_syncStatusText = L"No URL set (open Settings)";
            HWND hwnd = g_hwndWidget.load();
            if (hwnd) PostMessageW(hwnd, WM_APP_DATA_UPDATED, 0, 0);
        }

        DWORD waitRes = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
        if (waitRes == WAIT_OBJECT_0) break; // stop requested
    }
    return 0;
}

static void TriggerSyncNow() {
    if (g_fetchWakeEvent) SetEvent(g_fetchWakeEvent);
}

// ============================================================================
// GDI+ Drawing Helpers
// ============================================================================

static void AddRoundedRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& r, float radius) {
    path.Reset();
    float maxR = (std::min)(r.Width, r.Height) * 0.5f;
    float rad = (std::max)(0.0f, (std::min)(radius, maxR));
    if (rad <= 0.1f) {
        path.AddRectangle(r);
        return;
    }
    float d = rad * 2.0f;
    path.AddArc(r.X, r.Y, d, d, 180.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270.0f, 90.0f);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void AddCustomRoundedRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& r,
                                     float rTL, float rTR, float rBR, float rBL) {
    path.Reset();
    float maxR = (std::min)(r.Width, r.Height) * 0.5f;
    rTL = (std::max)(0.0f, (std::min)(rTL, maxR));
    rTR = (std::max)(0.0f, (std::min)(rTR, maxR));
    rBR = (std::max)(0.0f, (std::min)(rBR, maxR));
    rBL = (std::max)(0.0f, (std::min)(rBL, maxR));

    if (rTL > 0.1f) path.AddArc(r.X, r.Y, rTL * 2, rTL * 2, 180.0f, 90.0f);
    else path.AddLine(r.X, r.Y, r.X, r.Y);

    if (rTR > 0.1f) path.AddArc(r.X + r.Width - rTR * 2, r.Y, rTR * 2, rTR * 2, 270.0f, 90.0f);
    else path.AddLine(r.X + r.Width, r.Y, r.X + r.Width, r.Y);

    if (rBR > 0.1f) path.AddArc(r.X + r.Width - rBR * 2, r.Y + r.Height - rBR * 2, rBR * 2, rBR * 2, 0.0f, 90.0f);
    else path.AddLine(r.X + r.Width, r.Y + r.Height, r.X + r.Width, r.Y + r.Height);

    if (rBL > 0.1f) path.AddArc(r.X, r.Y + r.Height - rBL * 2, rBL * 2, rBL * 2, 90.0f, 90.0f);
    else path.AddLine(r.X, r.Y + r.Height, r.X, r.Y + r.Height);

    path.CloseFigure();
}

static void FillRoundedRect(Gdiplus::Graphics& g, const Gdiplus::RectF& r, float radius, const Gdiplus::Brush& brush) {
    Gdiplus::GraphicsPath p;
    AddRoundedRectPath(p, r, radius);
    g.FillPath(&brush, &p);
}

static void DrawRoundedRect(Gdiplus::Graphics& g, const Gdiplus::RectF& r, float radius, const Gdiplus::Pen& pen) {
    Gdiplus::GraphicsPath p;
    AddRoundedRectPath(p, r, radius);
    g.DrawPath(&pen, &p);
}

static bool PointInRectF(const Gdiplus::RectF& r, float x, float y) {
    return x >= r.X && x <= r.X + r.Width && y >= r.Y && y <= r.Y + r.Height;
}

// ============================================================================
// Window Blur & Z-Order Helpers
// ============================================================================

static void ApplyWindowBlur(HWND hwnd, bool enable, int width, int height, int radius) {
    static SetWindowCompositionAttribute_t pSetWCA = nullptr;
    static bool loaded = false;
    if (!loaded) {
        loaded = true;
        HMODULE u32 = GetModuleHandleW(L"user32.dll");
        if (u32) {
            pSetWCA = (SetWindowCompositionAttribute_t)GetProcAddress(u32, "SetWindowCompositionAttribute");
        }
    }

    if (enable) {
        int rad = (std::max)(0, (std::min)(radius, (std::min)(width, height) / 2));
        HRGN rgn = CreateRoundRectRgn(0, 0, width + 1, height + 1, rad * 2, rad * 2);
        if (rgn) SetWindowRgn(hwnd, rgn, FALSE); // OS takes ownership of rgn
    } else {
        SetWindowRgn(hwnd, nullptr, FALSE);
    }

    if (pSetWCA) {
        ACCENT_POLICY accent = {};
        accent.AccentState = enable ? ACCENT_ENABLE_BLURBEHIND : ACCENT_DISABLED;
        accent.AccentFlags = 0;
        accent.GradientColor = 0;
        WINDOWCOMPOSITIONATTRIBDATA data = {};
        data.Attrib = 19; // WCA_ACCENT_POLICY
        data.pvData = &accent;
        data.cbData = sizeof(accent);
        pSetWCA(hwnd, &data);
    }
    g_blurApplied = enable;
    g_blurW = width;
    g_blurH = height;
}

static void ApplyWindowMode(HWND hwnd, WindowMode mode) {
    HWND insertAfter = HWND_NOTOPMOST;
    if (mode == WindowMode::Topmost) insertAfter = HWND_TOPMOST;
    else if (mode == WindowMode::Desktop) insertAfter = HWND_BOTTOM;
    SetWindowPos(hwnd, insertAfter, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static void RegisterOrClearHotkey(HWND hwnd, const std::wstring& hotkeyText) {
    UnregisterHotKey(hwnd, HOTKEY_TOGGLE_ID);
    UINT mods = 0, vk = 0;
    if (ParseHotkey(hotkeyText, mods, vk)) {
        RegisterHotKey(hwnd, HOTKEY_TOGGLE_ID, mods | MOD_NOREPEAT, vk);
    }
}

static void SaveWidgetPosition(HWND hwnd) {
    RECT rc = {};
    if (GetWindowRect(hwnd, &rc)) {
        Wh_SetIntValue(L"posX", rc.left);
        Wh_SetIntValue(L"posY", rc.top);
        Wh_SetIntValue(L"hasSavedPos", 1);
    }
}

static POINT GetInitialWidgetPosition(int w, int h) {
    RECT work = {};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    int defaultX = work.right - w - SI(28);
    int defaultY = work.top + SI(28);

    if (Wh_GetIntValue(L"hasSavedPos", 0) == 0) {
        return { defaultX, defaultY };
    }

    POINT pt = { Wh_GetIntValue(L"posX", defaultX), Wh_GetIntValue(L"posY", defaultY) };
    HMONITOR hMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (GetMonitorInfoW(hMon, &mi)) {
        RECT m = mi.rcWork;
        if (pt.x < m.left - w + 40) pt.x = m.left + 12;
        if (pt.x > m.right - 40) pt.x = m.right - w - 12;
        if (pt.y < m.top) pt.y = m.top + 12;
        if (pt.y > m.bottom - 40) pt.y = m.bottom - h - 12;
    }
    return pt;
}

// ============================================================================
// Collect Combined Visible Items (Remote + Local + Optional Demo)
// ============================================================================

static std::vector<CalendarItem> CollectItemsForRange(int64_t rangeStart, int64_t rangeEnd, int refYear, int refMonth) {
    ModSettings settings;
    std::vector<CalendarItem> remote;
    std::vector<LocalTask> local;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        settings = g_settings;
        remote = g_remoteItems;
        local = g_localTasks;
    }

    std::vector<CalendarItem> out;
    out.reserve(remote.size() + local.size() + 16);

    for (auto it : remote) {
        if (it.endDay < rangeStart || it.startDay > rangeEnd) continue;
        if (settings.styleTimedAsAccent && !it.isAllDay && it.startDay == it.endDay && it.kind == EventKind::Event) {
            it.style = EventStyle::Accent;
        }
        out.push_back(std::move(it));
    }

    if (settings.feeds.empty() && settings.showDemoEventsWhenEmpty) {
        auto demo = BuildDemoItems(refYear, refMonth);
        for (auto& d : demo) {
            if (d.endDay >= rangeStart && d.startDay <= rangeEnd) {
                out.push_back(std::move(d));
            }
        }
    }

    for (const auto& t : local) {
        int64_t d = ToEpochDay(t.year, t.month, t.day);
        if (d < rangeStart || d > rangeEnd) continue;
        CalendarItem it;
        it.id = t.id;
        it.title = t.title;
        it.description = t.notes;
        it.startDay = d;
        it.endDay = d;
        it.isAllDay = (t.minutes < 0);
        it.startMinutes = t.minutes;
        it.endMinutes = (t.minutes >= 0) ? (std::min)(1439, t.minutes + 30) : -1;
        it.completed = t.completed;
        it.isLocal = true;
        it.kind = t.kind;
        it.style = (t.kind == EventKind::Event) ? EventStyle::Pill : EventStyle::Accent;
        it.rgb = t.rgb;
        out.push_back(std::move(it));
    }

    return out;
}

// ============================================================================
// Main Widget Rendering (32-bit Premultiplied ARGB Layered Window)
// ============================================================================

static void RenderWidget(HWND hwnd) {
    ModSettings settings;
    SyncState syncState;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        settings = g_settings;
        syncState = g_syncState;
    }

    int w = g_currentWidth;
    int h = g_currentHeight;
    if (w <= 0 || h <= 0) return;

    int opPct = (std::max)(15, (std::min)(100, g_opacityPercent.load()));
    float opT = (float)opPct / 100.0f;

    // Update blur-behind region when blur state or window size changes
    bool wantBlur = settings.enableBlur && (opPct >= 20);
    if (wantBlur != g_blurApplied || (wantBlur && (w != g_blurW || h != g_blurH))) {
        ApplyWindowBlur(hwnd, wantBlur, w, h, g_currentRadius);
    }

    HDC hdcScreen = GetDC(nullptr);
    if (!hdcScreen) return;
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    if (!hdcMem) { ReleaseDC(nullptr, hdcScreen); return; }

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; // top-down DIB
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hbm) {
        DeleteDC(hdcMem);
        ReleaseDC(nullptr, hdcScreen);
        return;
    }
    HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbm);

    {
        Gdiplus::Graphics g(hdcMem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        // AntiAliasGridFit writes proper per-pixel alpha (ClearType does NOT!)
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        float fw = (float)w;
        float fh = (float)h;
        float rad = (float)g_currentRadius;
        Gdiplus::RectF cardRect(0.5f, 0.5f, fw - 1.0f, fh - 1.0f);

        // Alpha calculation
        BYTE bgAlpha = 216;
        BYTE borderAlpha = 46;
        BYTE pillAlpha = 232;
        BYTE globalAlpha = 255;

        if (settings.opacityMode == OpacityMode::Glass) {
            // Smooth curve: 15% -> alpha ~28, 82% -> alpha ~192, 100% -> alpha ~242
            bgAlpha = (BYTE)(14 + opT * 228.0f);
            borderAlpha = (BYTE)(22 + opT * 52.0f);
            pillAlpha = (BYTE)(150 + opT * 96.0f);
        } else {
            bgAlpha = 222;
            borderAlpha = 52;
            pillAlpha = 238;
            globalAlpha = (BYTE)(opT * 255.0f);
        }

        // Clip entire card to rounded rectangle
        Gdiplus::GraphicsPath cardPath;
        AddRoundedRectPath(cardPath, cardRect, rad);

        // Glass gradient background (subtle warm dark frosted tint matching screenshot)
        Gdiplus::LinearGradientBrush bgBrush(
            Gdiplus::PointF(0, 0),
            Gdiplus::PointF(0, fh),
            Gdiplus::Color(bgAlpha, 26, 26, 28),
            Gdiplus::Color((BYTE)((std::min)(255, (int)bgAlpha + 12)), 14, 14, 16)
        );
        g.FillPath(&bgBrush, &cardPath);

        // Subtle inner top sheen
        g.SetClip(&cardPath);
        Gdiplus::LinearGradientBrush sheenBrush(
            Gdiplus::PointF(0, 0),
            Gdiplus::PointF(0, fh * 0.22f),
            Gdiplus::Color((BYTE)(18 + opT * 18), 255, 255, 255),
            Gdiplus::Color(0, 255, 255, 255)
        );
        g.FillRectangle(&sheenBrush, 0.0f, 0.0f, fw, fh * 0.22f);
        g.ResetClip();

        // Outer glass border
        Gdiplus::Pen borderPen(Gdiplus::Color(borderAlpha, 255, 255, 255), 1.0f);
        g.DrawPath(&borderPen, &cardPath);

        // Fonts
        Gdiplus::FontFamily ff(settings.fontFamily.c_str());
        if (ff.GetLastStatus() != Gdiplus::Ok) {
            // Fallback handled below
        }
        const Gdiplus::FontFamily* pFamily = (ff.GetLastStatus() == Gdiplus::Ok)
                                               ? &ff : Gdiplus::FontFamily::GenericSansSerif();

        Gdiplus::Font fontMonth(pFamily, S(16.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fontDow(pFamily, S(11.5f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fontDay(pFamily, S(13.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fontEvent(pFamily, S(10.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fontEventReg(pFamily, S(10.0f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font fontBadge(pFamily, S(10.5f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fontTiny(pFamily, S(9.5f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

        Gdiplus::StringFormat sfCenter;
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sfCenter.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        Gdiplus::StringFormat sfLeft;
        sfLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        sfLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfLeft.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sfLeft.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        float padX = S(12.0f);
        float headerTop = S(12.0f);
        float headerH = S(36.0f);

        // ---- Header Bar: <  MONTH  >  [dot]        +  [22] ----
        float btnSz = S(28.0f);
        float btnY = headerTop + (headerH - btnSz) * 0.5f;

        g_btnPrev.id = 1;
        g_btnPrev.rect = Gdiplus::RectF(padX + S(2.0f), btnY, btnSz, btnSz);
        g_btnNext.id = 2;
        g_btnNext.rect = Gdiplus::RectF(padX + S(106.0f), btnY, btnSz, btnSz);
        g_btnSync.id = 5;
        g_btnSync.rect = Gdiplus::RectF(padX + S(138.0f), btnY + S(5.0f), S(18.0f), S(18.0f));

        g_btnToday.id = 4;
        g_btnToday.rect = Gdiplus::RectF(fw - padX - btnSz - S(2.0f), btnY, btnSz, btnSz);
        g_btnAdd.id = 3;
        g_btnAdd.rect = Gdiplus::RectF(g_btnToday.rect.X - btnSz - S(8.0f), btnY, btnSz, btnSz);

        // Hover pills for header buttons
        Gdiplus::SolidBrush hoverBrush(Gdiplus::Color(48, 255, 255, 255));
        if (g_hoverId == 1) FillRoundedRect(g, g_btnPrev.rect, S(7.0f), hoverBrush);
        if (g_hoverId == 2) FillRoundedRect(g, g_btnNext.rect, S(7.0f), hoverBrush);
        if (g_hoverId == 3) FillRoundedRect(g, g_btnAdd.rect, S(7.0f), hoverBrush);
        if (g_hoverId == 4) FillRoundedRect(g, g_btnToday.rect, S(7.0f), hoverBrush);
        if (g_hoverId == 5) FillRoundedRect(g, g_btnSync.rect, S(9.0f), hoverBrush);

        // Draw crisp vector chevrons (< and >)
        Gdiplus::Pen iconPen(Gdiplus::Color(225, 255, 255, 255), S(1.6f));
        iconPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
        iconPen.SetLineJoin(Gdiplus::LineJoinRound);

        {
            float cx = g_btnPrev.rect.X + g_btnPrev.rect.Width * 0.5f;
            float cy = g_btnPrev.rect.Y + g_btnPrev.rect.Height * 0.5f;
            Gdiplus::PointF pts[3] = {
                { cx + S(2.5f), cy - S(5.5f) },
                { cx - S(3.0f), cy },
                { cx + S(2.5f), cy + S(5.5f) },
            };
            g.DrawLines(&iconPen, pts, 3);
        }
        {
            float cx = g_btnNext.rect.X + g_btnNext.rect.Width * 0.5f;
            float cy = g_btnNext.rect.Y + g_btnNext.rect.Height * 0.5f;
            Gdiplus::PointF pts[3] = {
                { cx - S(2.5f), cy - S(5.5f) },
                { cx + S(3.0f), cy },
                { cx - S(2.5f), cy + S(5.5f) },
            };
            g.DrawLines(&iconPen, pts, 3);
        }

        // Month label (short uppercase, e.g. "DEC")
        Gdiplus::RectF monthRect(g_btnPrev.rect.GetRight(), headerTop,
                                 g_btnNext.rect.X - g_btnPrev.rect.GetRight(), headerH);
        Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(246, 255, 255, 255));
        g.DrawString(MonthShortName(g_viewMonth), -1, &fontMonth, monthRect, &sfCenter, &whiteBrush);

        // Subtle sync status dot beside '>'
        {
            float sx = g_btnSync.rect.X + g_btnSync.rect.Width * 0.5f;
            float sy = g_btnSync.rect.Y + g_btnSync.rect.Height * 0.5f;
            float dr = S(3.2f);
            Gdiplus::Color dotColor(95, 255, 255, 255);
            if (syncState == SyncState::Syncing) dotColor = Gdiplus::Color(240, 245, 190, 66);
            else if (syncState == SyncState::Error) dotColor = Gdiplus::Color(240, 235, 87, 87);
            else if (syncState == SyncState::Ok && (g_showOkDotTemporarily || g_hoverId == 5)) {
                dotColor = Gdiplus::Color(235, 62, 207, 142);
            }
            Gdiplus::SolidBrush dotBrush(dotColor);
            g.FillEllipse(&dotBrush, sx - dr, sy - dr, dr * 2.0f, dr * 2.0f);

            // Always show status pill on error, or on hover over sync dot
            if (g_hoverId == 5 || syncState == SyncState::Error) {
                std::wstring statusText;
                {
                    std::lock_guard<std::mutex> lock(g_stateMutex);
                    statusText = g_syncStatusText;
                }
                if (!statusText.empty()) {
                    float availW = (std::max)(S(50.0f), g_btnAdd.rect.X - g_btnSync.rect.GetRight() - S(6.0f));
                    Gdiplus::RectF stRect(g_btnSync.rect.GetRight() + S(3.0f), btnY + S(5.0f), availW, S(18.0f));
                    Gdiplus::SolidBrush stBg(syncState == SyncState::Error
                        ? Gdiplus::Color(210, 120, 32, 32)
                        : Gdiplus::Color(195, 20, 22, 28));
                    FillRoundedRect(g, stRect, S(6.0f), stBg);
                    Gdiplus::SolidBrush stTxt(Gdiplus::Color(242, 245, 238, 240));
                    g.DrawString(statusText.c_str(), -1, &fontTiny,
                                 Gdiplus::RectF(stRect.X + S(5.0f), stRect.Y, stRect.Width - S(8.0f), stRect.Height),
                                 &sfLeft, &stTxt);
                }
            }
        }

        // '+' vector button
        {
            float cx = g_btnAdd.rect.X + g_btnAdd.rect.Width * 0.5f;
            float cy = g_btnAdd.rect.Y + g_btnAdd.rect.Height * 0.5f;
            float arm = S(6.0f);
            g.DrawLine(&iconPen, cx - arm, cy, cx + arm, cy);
            g.DrawLine(&iconPen, cx, cy - arm, cx, cy + arm);
        }

        // Today badge button (rounded outline with today's day number inside)
        {
            Gdiplus::RectF tb(g_btnToday.rect.X + S(3.0f), g_btnToday.rect.Y + S(3.5f),
                              g_btnToday.rect.Width - S(6.0f), g_btnToday.rect.Height - S(7.0f));
            Gdiplus::Pen badgePen(Gdiplus::Color(220, 255, 255, 255), S(1.4f));
            DrawRoundedRect(g, tb, S(5.0f), badgePen);
            wchar_t dayStr[8];
            swprintf_s(dayStr, L"%d", g_todayDay);
            g.DrawString(dayStr, -1, &fontBadge, tb, &sfCenter, &whiteBrush);
        }

        // ---- Weekday Header Row ----
        float dowTop = headerTop + headerH + S(4.0f);
        float dowH = S(24.0f);
        float gridLeft = padX;
        float gridW = fw - padX * 2.0f;
        float colW = gridW / 7.0f;

        Gdiplus::SolidBrush dowBrush(Gdiplus::Color(215, 235, 235, 240));
        Gdiplus::SolidBrush redBrush(Gdiplus::Color(242, 232, 72, 68));

        for (int c = 0; c < 7; c++) {
            int dow = settings.weekStartsOnMonday ? ((c + 1) % 7) : c;
            const wchar_t* letters[7] = { L"S", L"M", L"T", L"W", L"T", L"F", L"S" };
            Gdiplus::RectF cr(gridLeft + c * colW, dowTop, colW, dowH);
            bool isSun = (dow == 0 && settings.showWeekendsRed);
            g.DrawString(letters[dow], 1, &fontDow, cr, &sfCenter, isSun ? &redBrush : &dowBrush);
        }

        // ---- Bottom Opacity Slider Reserve ----
        float footerH = S(34.0f);
        float gridTop = dowTop + dowH + S(2.0f);
        float gridBottom = fh - footerH - S(4.0f);
        float gridH = gridBottom - gridTop;

        // Calculate exact number of week rows needed (5 or 6)
        int64_t firstOfMonth = ToEpochDay(g_viewYear, g_viewMonth, 1);
        int dim = DaysInMonth(g_viewYear, g_viewMonth);
        int firstDow = DayOfWeekFromEpoch(firstOfMonth);
        int leadCols = settings.weekStartsOnMonday ? ((firstDow + 6) % 7) : firstDow;
        int totalCells = leadCols + dim;
        g_gridRows = (totalCells > 35) ? 6 : 5;
        g_gridFirstDay = firstOfMonth - leadCols;
        g_gridRect = Gdiplus::RectF(gridLeft, gridTop, gridW, gridH);

        float rowH = gridH / (float)g_gridRows;
        int64_t todayEpoch = ToEpochDay(g_todayYear, g_todayMonth, g_todayDay);
        int64_t gridEndDay = g_gridFirstDay + (int64_t)g_gridRows * 7 - 1;

        auto items = CollectItemsForRange(g_gridFirstDay, gridEndDay, g_viewYear, g_viewMonth);

        // ---- Subtle Horizontal Hairline Dividers & Day Numbers ----
        Gdiplus::Pen rowDivPen(Gdiplus::Color(42, 255, 255, 255), 1.0f);
        Gdiplus::SolidBrush mutedDayBrush(Gdiplus::Color(115, 210, 210, 218));
        Gdiplus::SolidBrush mutedRedBrush(Gdiplus::Color(115, 224, 92, 88));
        Gdiplus::SolidBrush darkTextBrush(Gdiplus::Color(250, 18, 18, 22));
        Gdiplus::SolidBrush cellHoverBrush(Gdiplus::Color(22, 255, 255, 255));

        float dayHeaderH = S(22.0f);

        for (int r = 0; r < g_gridRows; r++) {
            float ry = gridTop + r * rowH;
            if (r > 0) {
                g.DrawLine(&rowDivPen, gridLeft + S(2.0f), ry, gridLeft + gridW - S(2.0f), ry);
            }

            // First draw day cells, hover highlight, and today outline
            for (int c = 0; c < 7; c++) {
                int cellIdx = r * 7 + c;
                int64_t ep = g_gridFirstDay + cellIdx;
                int dy, dm, dd;
                FromEpochDay(ep, dy, dm, dd);
                bool inMonth = (dm == g_viewMonth && dy == g_viewYear);
                bool isToday = (ep == todayEpoch);
                bool isSun = (DayOfWeekFromEpoch(ep) == 0 && settings.showWeekendsRed);

                Gdiplus::RectF cellRect(gridLeft + c * colW, ry, colW, rowH);
                if (g_hoverId == 100 + cellIdx && !isToday) {
                    Gdiplus::RectF hr(cellRect.X + S(1.0f), cellRect.Y + S(1.0f),
                                      cellRect.Width - S(2.0f), cellRect.Height - S(2.0f));
                    FillRoundedRect(g, hr, S(6.0f), cellHoverBrush);
                }

                if (isToday) {
                    Gdiplus::RectF outline(cellRect.X + S(1.0f), cellRect.Y + S(1.5f),
                                           cellRect.Width - S(2.0f), cellRect.Height - S(3.0f));
                    Gdiplus::Pen todayPen(Gdiplus::Color(150, 255, 255, 255), S(1.1f));
                    DrawRoundedRect(g, outline, S(7.0f), todayPen);
                }

                // Day number
                wchar_t numBuf[8];
                swprintf_s(numBuf, L"%d", dd);
                Gdiplus::RectF numRect(cellRect.X, ry + S(2.0f), cellRect.Width, dayHeaderH);

                if (isToday) {
                    float bw = S(21.0f);
                    float bh = S(17.5f);
                    Gdiplus::RectF pill(cellRect.X + (cellRect.Width - bw) * 0.5f,
                                        ry + S(4.0f), bw, bh);
                    FillRoundedRect(g, pill, S(4.5f), whiteBrush);
                    g.DrawString(numBuf, -1, &fontDay, pill, &sfCenter, &darkTextBrush);
                } else {
                    const Gdiplus::Brush* nb = inMonth
                        ? (isSun ? &redBrush : &whiteBrush)
                        : (isSun ? &mutedRedBrush : &mutedDayBrush);
                    g.DrawString(numBuf, -1, &fontDay, numRect, &sfCenter, nb);
                }
            }

            // ---- Event / Task / Reminder Lane Packing for Week Row r ----
            int64_t weekStart = g_gridFirstDay + r * 7;
            int64_t weekEnd = weekStart + 6;

            struct WeekSeg {
                const CalendarItem* item;
                int segStart;
                int segEnd;
                bool contLeft;
                bool contRight;
                bool isMultiDay;
            };
            std::vector<WeekSeg> segs;
            for (const auto& it : items) {
                if (it.endDay < weekStart || it.startDay > weekEnd) continue;
                WeekSeg s;
                s.item = &it;
                s.segStart = (int)((std::max)(it.startDay, weekStart) - weekStart);
                s.segEnd = (int)((std::min)(it.endDay, weekEnd) - weekStart);
                s.contLeft = (it.startDay < weekStart);
                s.contRight = (it.endDay > weekEnd);
                s.isMultiDay = (it.endDay > it.startDay);
                segs.push_back(s);
            }

            // Multi-day spans first (longest first), then pills before accents, then time, then title
            std::sort(segs.begin(), segs.end(), [](const WeekSeg& a, const WeekSeg& b) {
                if (a.isMultiDay != b.isMultiDay) return a.isMultiDay > b.isMultiDay;
                int lenA = a.segEnd - a.segStart;
                int lenB = b.segEnd - b.segStart;
                if (lenA != lenB) return lenA > lenB;
                if (a.item->style != b.item->style) return a.item->style < b.item->style;
                if (a.item->startMinutes != b.item->startMinutes) return a.item->startMinutes < b.item->startMinutes;
                return a.item->title < b.item->title;
            });

            float laneAreaTop = ry + dayHeaderH + S(2.0f);
            float laneAreaH = rowH - dayHeaderH - S(5.0f);
            float pillH = S(15.5f);
            float laneGap = S(2.0f);
            int maxLanes = (std::max)(1, (int)((laneAreaH + laneGap) / (pillH + laneGap)));
            // Dynamically allow more lanes when the user resizes the widget taller
            if (maxLanes > 10) maxLanes = 10;

            std::vector<std::array<bool, 7>> laneUsed;
            std::array<int, 7> overflowCount = {};

            for (const auto& s : segs) {
                // Single-day accent chips look extra sharp and allow 2 lines when space permits
                int assigned = -1;
                for (size_t li = 0; li < laneUsed.size(); li++) {
                    bool free = true;
                    for (int cc = s.segStart; cc <= s.segEnd; cc++) {
                        if (laneUsed[li][cc]) { free = false; break; }
                    }
                    if (free) { assigned = (int)li; break; }
                }
                if (assigned < 0) {
                    assigned = (int)laneUsed.size();
                    std::array<bool, 7> empty = {};
                    laneUsed.push_back(empty);
                }
                for (int cc = s.segStart; cc <= s.segEnd; cc++) {
                    laneUsed[assigned][cc] = true;
                }

                if (assigned >= maxLanes) {
                    for (int cc = s.segStart; cc <= s.segEnd; cc++) overflowCount[cc]++;
                    continue;
                }

                float bx = gridLeft + s.segStart * colW + (s.contLeft ? 0.0f : S(1.5f));
                float bw = (s.segEnd - s.segStart + 1) * colW - (s.contLeft ? 0.0f : S(1.5f)) - (s.contRight ? 0.0f : S(1.5f));
                float by = laneAreaTop + assigned * (pillH + laneGap);
                float bh = pillH;

                Gdiplus::RectF barRect(bx, by, (std::max)(S(8.0f), bw), bh);
                BYTE itemAlpha = s.item->completed ? (BYTE)(pillAlpha * 0.45f) : pillAlpha;

                if (s.item->style == EventStyle::Accent) {
                    // Dark translucent chip with thick colored left bar (like "Recharge" in screenshot!)
                    Gdiplus::SolidBrush chipBg(Gdiplus::Color((BYTE)(itemAlpha * 0.65f), 20, 22, 28));
                    FillRoundedRect(g, barRect, S(3.0f), chipBg);

                    float accentW = S(2.8f);
                    Gdiplus::RectF accRect(barRect.X, barRect.Y, accentW, barRect.Height);
                    Gdiplus::SolidBrush accBrush(MakeColor(248, BrightenRgb(s.item->rgb, 1.15f)));
                    FillRoundedRect(g, accRect, S(1.4f), accBrush);

                    Gdiplus::RectF tr(barRect.X + accentW + S(2.5f), barRect.Y - S(0.5f),
                                      (std::max)(0.0f, barRect.Width - accentW - S(4.0f)), barRect.Height + S(1.0f));
                    Gdiplus::SolidBrush txtBrush(Gdiplus::Color(s.item->completed ? 140 : 242, 255, 255, 255));
                    std::wstring label = s.item->completed ? (L"\x2713 " + s.item->title) : s.item->title;
                    g.DrawString(label.c_str(), -1, &fontEventReg, tr, &sfLeft, &txtBrush);
                } else {
                    // Filled rounded event pill / multi-day bar
                    float rL = s.contLeft ? 0.5f : S(3.5f);
                    float rR = s.contRight ? 0.5f : S(3.5f);
                    Gdiplus::GraphicsPath bp;
                    AddCustomRoundedRectPath(bp, barRect, rL, rR, rR, rL);
                    Gdiplus::SolidBrush barBrush(MakeColor(itemAlpha, s.item->rgb));
                    g.FillPath(&barBrush, &bp);

                    // Subtle top gloss edge for multi-day bars
                    if (s.isMultiDay) {
                        Gdiplus::Pen topGlow(Gdiplus::Color(35, 255, 255, 255), 0.75f);
                        g.DrawLine(&topGlow, barRect.X + rL, barRect.Y + 0.5f,
                                   barRect.GetRight() - rR, barRect.Y + 0.5f);
                    }

                    Gdiplus::RectF tr(barRect.X + S(3.0f), barRect.Y - S(0.5f),
                                      (std::max)(0.0f, barRect.Width - S(6.0f)), barRect.Height + S(1.0f));
                    Gdiplus::SolidBrush txtBrush(Gdiplus::Color(s.item->completed ? 160 : 248, 255, 255, 255));
                    std::wstring label = s.item->completed ? (L"\x2713 " + s.item->title) : s.item->title;
                    g.DrawString(label.c_str(), -1, &fontEvent, tr,
                                 s.isMultiDay ? &sfCenter : &sfLeft, &txtBrush);
                }
            }

            // Overflow "+N" indicator
            for (int c = 0; c < 7; c++) {
                if (overflowCount[c] > 0) {
                    wchar_t ob[16];
                    swprintf_s(ob, L"+%d", overflowCount[c]);
                    Gdiplus::RectF oRect(gridLeft + c * colW + S(2.0f),
                                         ry + rowH - S(13.0f), colW - S(4.0f), S(12.0f));
                    Gdiplus::SolidBrush obBrush(Gdiplus::Color(185, 220, 225, 235));
                    g.DrawString(ob, -1, &fontTiny, oRect, &sfCenter, &obBrush);
                }
            }
        }

        // ---- Bottom Opacity Adjusting Bar ----
        float footerTop = fh - footerH;
        Gdiplus::Pen footerDiv(Gdiplus::Color(28, 255, 255, 255), 1.0f);
        g.DrawLine(&footerDiv, padX + S(10.0f), footerTop + S(2.0f), fw - padX - S(10.0f), footerTop + S(2.0f));

        float centerY = footerTop + footerH * 0.5f + S(1.0f);
        float iconX = padX + S(10.0f);
        // Tiny opacity sun/contrast icon on the left
        {
            float ir = S(5.2f);
            Gdiplus::Pen opIconPen(Gdiplus::Color(190, 235, 235, 240), S(1.2f));
            g.DrawEllipse(&opIconPen, iconX, centerY - ir, ir * 2.0f, ir * 2.0f);
            Gdiplus::SolidBrush halfBrush(Gdiplus::Color(200, 235, 235, 240));
            g.FillPie(&halfBrush, iconX, centerY - ir, ir * 2.0f, ir * 2.0f, 90.0f, 180.0f);
        }

        float pctW = S(34.0f);
        float trackLeft = iconX + S(18.0f);
        float trackRight = fw - padX - pctW - S(8.0f);
        float trackW = (std::max)(S(60.0f), trackRight - trackLeft);
        float trackH = S(4.0f);

        g_sliderTrackRect = Gdiplus::RectF(trackLeft, centerY - trackH * 0.5f, trackW, trackH);
        g_sliderHitRect = Gdiplus::RectF(trackLeft - S(8.0f), footerTop, trackW + S(16.0f), footerH);

        // Track background
        Gdiplus::SolidBrush trackBg(Gdiplus::Color(62, 255, 255, 255));
        FillRoundedRect(g, g_sliderTrackRect, trackH * 0.5f, trackBg);

        // Filled active track (normalized 15..100%)
        float norm = (float)(opPct - 15) / 85.0f;
        norm = (std::max)(0.0f, (std::min)(1.0f, norm));
        float fillW = norm * trackW;
        if (fillW > 1.0f) {
            Gdiplus::RectF fillRect(trackLeft, centerY - trackH * 0.5f, fillW, trackH);
            Gdiplus::SolidBrush fillBrush(Gdiplus::Color(235, 255, 255, 255));
            FillRoundedRect(g, fillRect, trackH * 0.5f, fillBrush);
        }

        // Thumb knob
        float knobR = (g_draggingSlider || g_hoverId == 6) ? S(6.5f) : S(5.2f);
        float knobX = trackLeft + fillW;
        Gdiplus::SolidBrush knobGlow(Gdiplus::Color(g_draggingSlider ? 90 : 45, 255, 255, 255));
        g.FillEllipse(&knobGlow, knobX - knobR - S(2.5f), centerY - knobR - S(2.5f),
                      (knobR + S(2.5f)) * 2.0f, (knobR + S(2.5f)) * 2.0f);
        Gdiplus::SolidBrush knobBrush(Gdiplus::Color(255, 255, 255, 255));
        g.FillEllipse(&knobBrush, knobX - knobR, centerY - knobR, knobR * 2.0f, knobR * 2.0f);

        // Percentage text on the right
        wchar_t pctText[16];
        swprintf_s(pctText, L"%d%%", opPct);
        Gdiplus::RectF pctRect(trackRight + S(4.0f), footerTop + S(2.0f), pctW + S(4.0f), footerH - S(2.0f));
        Gdiplus::SolidBrush pctBrush(Gdiplus::Color(195, 230, 230, 238));
        g.DrawString(pctText, -1, &fontTiny, pctRect, &sfCenter, &pctBrush);

        // Subtle bottom-right resize grip indicator (brightens on hover/resize)
        if (!settings.lockPosition) {
            bool gripHot = (g_resizingWindow || ((g_hoverResizeEdge & RESIZE_RIGHT) && (g_hoverResizeEdge & RESIZE_BOTTOM)));
            BYTE gripAlpha = gripHot ? 210 : 72;
            Gdiplus::Pen gripPen(Gdiplus::Color(gripAlpha, 255, 255, 255), S(1.25f));
            gripPen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound, Gdiplus::DashCapRound);
            float inset = S(6.5f);
            float r0 = S(4.5f), r1 = S(8.5f);
            g.DrawLine(&gripPen, fw - inset - r0, fh - inset, fw - inset, fh - inset - r0);
            g.DrawLine(&gripPen, fw - inset - r1, fh - inset, fw - inset, fh - inset - r1);
        }

        g.Flush(Gdiplus::FlushIntentionSync);

        // Push premultiplied ARGB bitmap to layered window
        POINT ptSrc = { 0, 0 };
        SIZE sz = { w, h };
        RECT wr = {};
        GetWindowRect(hwnd, &wr);
        POINT ptDst = { wr.left, wr.top };
        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = globalAlpha;
        blend.AlphaFormat = AC_SRC_ALPHA;

        UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &sz, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
    }

    SelectObject(hdcMem, hbmOld);
    DeleteObject(hbm);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

static void SetOpacityFromSliderX(HWND hwnd, float x) {
    if (g_sliderTrackRect.Width <= 1.0f) return;
    float norm = (x - g_sliderTrackRect.X) / g_sliderTrackRect.Width;
    norm = (std::max)(0.0f, (std::min)(1.0f, norm));
    int pct = 15 + (int)std::lround(norm * 85.0f);
    pct = (std::max)(15, (std::min)(100, pct));
    if (pct != g_opacityPercent.load()) {
        g_opacityPercent.store(pct);
        RenderWidget(hwnd);
    }
}

// ============================================================================
// Day Details Popup Window
// ============================================================================

static void CloseDayPopup() {
    HWND p = g_hwndDayPopup.load();
    if (p && IsWindow(p)) {
        DestroyWindow(p);
    }
    g_hwndDayPopup.store(nullptr);
}

static void RebuildPopupItems() {
    int y, m, d;
    FromEpochDay(g_popupEpochDay, y, m, d);
    g_popupItems = CollectItemsForRange(g_popupEpochDay, g_popupEpochDay, y, m);
    std::sort(g_popupItems.begin(), g_popupItems.end(), [](const CalendarItem& a, const CalendarItem& b) {
        if (a.isAllDay != b.isAllDay) return a.isAllDay > b.isAllDay;
        if (a.startMinutes != b.startMinutes) return a.startMinutes < b.startMinutes;
        return a.title < b.title;
    });
}

static void RenderDayPopup(HWND hwnd) {
    RECT rc = {};
    GetClientRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    ModSettings settings;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        settings = g_settings;
    }

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hbm = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HBITMAP oldBm = (HBITMAP)SelectObject(hdcMem, hbm);

    g_popupRowHits.clear();

    {
        Gdiplus::Graphics g(hdcMem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
        g.Clear(Gdiplus::Color(0, 0, 0, 0));

        Gdiplus::RectF card(0.5f, 0.5f, (float)w - 1.0f, (float)h - 1.0f);
        Gdiplus::SolidBrush bg(Gdiplus::Color(242, 24, 24, 28));
        FillRoundedRect(g, card, S(14.0f), bg);
        Gdiplus::Pen border(Gdiplus::Color(70, 255, 255, 255), 1.0f);
        DrawRoundedRect(g, card, S(14.0f), border);

        Gdiplus::FontFamily ff(settings.fontFamily.c_str());
        const Gdiplus::FontFamily* pFamily = (ff.GetLastStatus() == Gdiplus::Ok)
                                               ? &ff : Gdiplus::FontFamily::GenericSansSerif();
        Gdiplus::Font fTitle(pFamily, S(14.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fItem(pFamily, S(12.0f), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font fSub(pFamily, S(10.5f), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);

        Gdiplus::StringFormat sfLeft;
        sfLeft.SetAlignment(Gdiplus::StringAlignmentNear);
        sfLeft.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        sfLeft.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sfLeft.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        Gdiplus::StringFormat sfCenter;
        sfCenter.SetAlignment(Gdiplus::StringAlignmentCenter);
        sfCenter.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        int y, m, d;
        FromEpochDay(g_popupEpochDay, y, m, d);
        wchar_t header[64];
        swprintf_s(header, L"%s, %s %d", WeekdayShortName(DayOfWeekFromEpoch(g_popupEpochDay)),
                   MonthFullName(m), d);

        Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(245, 255, 255, 255));
        Gdiplus::SolidBrush dimBrush(Gdiplus::Color(175, 205, 208, 220));
        g.DrawString(header, -1, &fTitle, Gdiplus::RectF(S(14.0f), S(10.0f), (float)w - S(28.0f), S(26.0f)),
                     &sfLeft, &whiteBrush);

        float curY = S(42.0f);
        if (g_popupItems.empty()) {
            g.DrawString(L"No events or tasks for this day.", -1, &fSub,
                         Gdiplus::RectF(S(14.0f), curY, (float)w - S(28.0f), S(32.0f)), &sfLeft, &dimBrush);
            curY += S(38.0f);
        } else {
            int maxShow = (std::min)((int)g_popupItems.size(), 9);
            for (int i = 0; i < maxShow; i++) {
                const auto& it = g_popupItems[i];
                Gdiplus::RectF row(S(10.0f), curY, (float)w - S(20.0f), S(40.0f));
                Gdiplus::SolidBrush rowBg(Gdiplus::Color(it.completed ? 95 : 165, 38, 39, 46));
                FillRoundedRect(g, row, S(8.0f), rowBg);

                // Left accent bar
                Gdiplus::SolidBrush bar(MakeColor(245, it.rgb));
                FillRoundedRect(g, Gdiplus::RectF(row.X, row.Y, S(3.5f), row.Height), S(1.75f), bar);

                float textLeft = row.X + S(11.0f);
                float textRight = row.GetRight() - S(8.0f);

                if (it.isLocal) {
                    // Checkbox toggle + Delete 'x'
                    Gdiplus::RectF chk(row.X + S(9.0f), row.Y + S(11.0f), S(18.0f), S(18.0f));
                    Gdiplus::Pen chkPen(Gdiplus::Color(200, 220, 225, 235), S(1.2f));
                    DrawRoundedRect(g, chk, S(4.0f), chkPen);
                    if (it.completed) {
                        FillRoundedRect(g, chk, S(4.0f), bar);
                        g.DrawString(L"\x2713", -1, &fItem, chk, &sfCenter, &whiteBrush);
                    }
                    textLeft = chk.GetRight() + S(8.0f);

                    Gdiplus::RectF del(row.GetRight() - S(26.0f), row.Y + S(10.0f), S(20.0f), S(20.0f));
                    Gdiplus::SolidBrush delBrush(Gdiplus::Color(180, 235, 95, 95));
                    g.DrawString(L"\x00D7", -1, &fTitle, del, &sfCenter, &delBrush);
                    textRight = del.X - S(4.0f);

                    g_popupRowHits.push_back({ chk, del, it.id });
                }

                std::wstring timeStr = it.isAllDay ? L"All day" : FormatTime12h(it.startMinutes);
                if (it.endDay > it.startDay) timeStr = L"Multi-day";
                if (it.kind == EventKind::Reminder) timeStr += L"  \x2022  Reminder";
                else if (it.kind == EventKind::Task) timeStr += L"  \x2022  Task";

                Gdiplus::SolidBrush tBrush(Gdiplus::Color(it.completed ? 140 : 245, 255, 255, 255));
                g.DrawString(it.title.c_str(), -1, &fItem,
                             Gdiplus::RectF(textLeft, row.Y + S(4.0f), textRight - textLeft, S(18.0f)),
                             &sfLeft, &tBrush);
                g.DrawString(timeStr.c_str(), -1, &fSub,
                             Gdiplus::RectF(textLeft, row.Y + S(21.0f), textRight - textLeft, S(15.0f)),
                             &sfLeft, &dimBrush);
                curY += S(45.0f);
            }
        }

        // Bottom "+ Add Task / Reminder" button
        g_popupAddRect = Gdiplus::RectF(S(12.0f), (float)h - S(42.0f), (float)w - S(24.0f), S(30.0f));
        Gdiplus::SolidBrush addBg(Gdiplus::Color(g_popupBtnAddHover ? 235 : 200, 62, 114, 218));
        FillRoundedRect(g, g_popupAddRect, S(8.0f), addBg);
        g.DrawString(L"+  Add Task / Reminder", -1, &fItem, g_popupAddRect, &sfCenter, &whiteBrush);

        g.Flush(Gdiplus::FlushIntentionSync);

        RECT wr = {};
        GetWindowRect(hwnd, &wr);
        POINT ptSrc = { 0, 0 };
        POINT ptDst = { wr.left, wr.top };
        SIZE sz = { w, h };
        BLENDFUNCTION blend = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
        UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &sz, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
    }

    SelectObject(hdcMem, oldBm);
    DeleteObject(hbm);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

static void OpenAddTaskDialog(HWND parent, int y, int m, int d);

static LRESULT CALLBACK DayPopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEMOVE: {
            float x = (float)(short)LOWORD(lParam);
            float y = (float)(short)HIWORD(lParam);
            int hov = PointInRectF(g_popupAddRect, x, y) ? 1 : 0;
            if (hov != g_popupBtnAddHover) {
                g_popupBtnAddHover = hov;
                RenderDayPopup(hwnd);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            float x = (float)(short)LOWORD(lParam);
            float y = (float)(short)HIWORD(lParam);

            for (const auto& rh : g_popupRowHits) {
                if (PointInRectF(rh.toggleRect, x, y)) {
                    {
                        std::lock_guard<std::mutex> lock(g_stateMutex);
                        for (auto& t : g_localTasks) {
                            if (t.id == rh.localId) {
                                t.completed = !t.completed;
                                SaveLocalTasksLocked();
                                break;
                            }
                        }
                    }
                    RebuildPopupItems();
                    RenderDayPopup(hwnd);
                    HWND w = g_hwndWidget.load();
                    if (w) RenderWidget(w);
                    return 0;
                }
                if (PointInRectF(rh.deleteRect, x, y)) {
                    {
                        std::lock_guard<std::mutex> lock(g_stateMutex);
                        g_localTasks.erase(std::remove_if(g_localTasks.begin(), g_localTasks.end(),
                            [&](const LocalTask& t) { return t.id == rh.localId; }), g_localTasks.end());
                        SaveLocalTasksLocked();
                    }
                    RebuildPopupItems();
                    RenderDayPopup(hwnd);
                    HWND w = g_hwndWidget.load();
                    if (w) RenderWidget(w);
                    return 0;
                }
            }

            if (PointInRectF(g_popupAddRect, x, y)) {
                int dy, dm, dd;
                FromEpochDay(g_popupEpochDay, dy, dm, dd);
                CloseDayPopup();
                OpenAddTaskDialog(g_hwndWidget.load(), dy, dm, dd);
                return 0;
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) { CloseDayPopup(); return 0; }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                CloseDayPopup();
                return 0;
            }
            break;
        case WM_DESTROY:
            g_hwndDayPopup.store(nullptr);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void OpenDayPopup(HWND widget, int64_t epochDay) {
    CloseDayPopup();
    g_popupEpochDay = epochDay;
    RebuildPopupItems();

    int rows = (std::min)((int)g_popupItems.size(), 9);
    int w = SI(286);
    int h = SI(98) + (rows == 0 ? SI(38) : rows * SI(45));

    RECT wr = {};
    GetWindowRect(widget, &wr);
    HMONITOR mon = MonitorFromWindow(widget, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfoW(mon, &mi);

    int px = wr.left - w - SI(10);
    if (px < mi.rcWork.left + 8) px = wr.right + SI(10);
    if (px + w > mi.rcWork.right - 8) px = mi.rcWork.right - w - 8;
    int py = wr.top + SI(50);
    if (py + h > mi.rcWork.bottom - 8) py = mi.rcWork.bottom - h - 8;

    HWND popup = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        kDayPopupClassName, L"Day Details",
        WS_POPUP,
        px, py, w, h,
        widget, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!popup) return;

    g_hwndDayPopup.store(popup);
    RenderDayPopup(popup);
    ShowWindow(popup, SW_SHOW);
    SetForegroundWindow(popup);
}

// ============================================================================
// Quick Add Task / Reminder / Event Dialog (Pure Win32 Dark Theme)
// ============================================================================

static void EnsureDarkDlgResources() {
    if (!g_darkDlgBrush) g_darkDlgBrush = CreateSolidBrush(RGB(28, 29, 34));
    if (!g_darkEditBrush) g_darkEditBrush = CreateSolidBrush(RGB(42, 43, 50));
    if (!g_dlgFont) {
        g_dlgFont = CreateFontW(-SI(13), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    }
    if (!g_dlgBoldFont) {
        g_dlgBoldFont = CreateFontW(-SI(13), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    }
}

static void SaveFromAddDialog(HWND dlg) {
    wchar_t titleBuf[256] = {};
    wchar_t dateBuf[32] = {};
    wchar_t timeBuf[32] = {};
    wchar_t notesBuf[512] = {};

    GetDlgItemTextW(dlg, IDC_ADD_TITLE, titleBuf, 256);
    GetDlgItemTextW(dlg, IDC_ADD_DATE, dateBuf, 32);
    GetDlgItemTextW(dlg, IDC_ADD_TIME, timeBuf, 32);
    GetDlgItemTextW(dlg, IDC_ADD_NOTES, notesBuf, 512);

    std::wstring title = Trim(titleBuf);
    if (title.empty()) {
        MessageBoxW(dlg, L"Please enter a title.", L"Add Task / Reminder", MB_OK | MB_ICONINFORMATION);
        return;
    }

    int y = g_addDefaultYear, m = g_addDefaultMonth, d = g_addDefaultDay;
    if (swscanf_s(dateBuf, L"%d-%d-%d", &y, &m, &d) != 3 || m < 1 || m > 12 || d < 1 || d > DaysInMonth(y, m)) {
        MessageBoxW(dlg, L"Please use date format YYYY-MM-DD.", L"Add Task / Reminder", MB_OK | MB_ICONINFORMATION);
        return;
    }

    int mins = -1;
    std::wstring tStr = Trim(timeBuf);
    if (!tStr.empty()) {
        int hh = 0, mm = 0;
        if (swscanf_s(tStr.c_str(), L"%d:%d", &hh, &mm) == 2 && hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
            mins = hh * 60 + mm;
        }
    }

    int typeIdx = (int)SendDlgItemMessageW(dlg, IDC_ADD_TYPE, CB_GETCURSEL, 0, 0);
    int colorIdx = (int)SendDlgItemMessageW(dlg, IDC_ADD_COLOR, CB_GETCURSEL, 0, 0);
    static const DWORD kColors[] = { 0x7E57C2, 0xA83A3A, 0x2D86C8, 0x228E94, 0x1E7E4A, 0xB58B16, 0x5D646B };
    DWORD rgb = kColors[(colorIdx >= 0 && colorIdx < 7) ? colorIdx : 2];

    LocalTask nt;
    SYSTEMTIME st = {};
    GetSystemTime(&st);
    wchar_t idBuf[64];
    swprintf_s(idBuf, L"loc_%04d%02d%02d%02d%02d%02d_%lu",
               st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, GetTickCount());
    nt.id = idBuf;
    nt.title = title;
    nt.notes = Trim(notesBuf);
    nt.year = y;
    nt.month = m;
    nt.day = d;
    nt.minutes = mins;
    nt.completed = false;
    nt.kind = (typeIdx == 1) ? EventKind::Reminder : ((typeIdx == 2) ? EventKind::Event : EventKind::Task);
    nt.rgb = rgb;

    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        g_localTasks.push_back(std::move(nt));
        SaveLocalTasksLocked();
    }

    DestroyWindow(dlg);
    HWND w = g_hwndWidget.load();
    if (w) RenderWidget(w);
}

static LRESULT CALLBACK AddDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            EnsureDarkDlgResources();
            BOOL dark = TRUE;
            DwmSetWindowAttribute(hwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark, sizeof(dark));

            HINSTANCE hi = GetModuleHandleW(nullptr);
            auto mkLabel = [&](const wchar_t* txt, int x, int y, int w, int h) {
                HWND s = CreateWindowExW(0, L"STATIC", txt, WS_CHILD | WS_VISIBLE,
                                         x, y, w, h, hwnd, nullptr, hi, nullptr);
                SendMessageW(s, WM_SETFONT, (WPARAM)g_dlgBoldFont, TRUE);
            };
            auto mkEdit = [&](int id, const wchar_t* val, int x, int y, int w, int h, DWORD extra = 0) {
                HWND e = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", val,
                                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | extra,
                                         x, y, w, h, hwnd, (HMENU)(INT_PTR)id, hi, nullptr);
                SendMessageW(e, WM_SETFONT, (WPARAM)g_dlgFont, TRUE);
                return e;
            };

            int pad = SI(16);
            int fw = SI(296);

            mkLabel(L"Title", pad, SI(14), fw, SI(18));
            HWND hTitle = mkEdit(IDC_ADD_TITLE, L"", pad, SI(34), fw, SI(26));

            mkLabel(L"Date (YYYY-MM-DD)", pad, SI(68), SI(142), SI(18));
            wchar_t dateStr[32];
            swprintf_s(dateStr, L"%04d-%02d-%02d", g_addDefaultYear, g_addDefaultMonth, g_addDefaultDay);
            mkEdit(IDC_ADD_DATE, dateStr, pad, SI(88), SI(142), SI(26));

            mkLabel(L"Time (HH:MM, optional)", pad + SI(154), SI(68), SI(142), SI(18));
            mkEdit(IDC_ADD_TIME, L"", pad + SI(154), SI(88), SI(142), SI(26));

            mkLabel(L"Type", pad, SI(122), SI(142), SI(18));
            HWND hType = CreateWindowExW(0, L"COMBOBOX", L"",
                                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
                                         pad, SI(142), SI(142), SI(120), hwnd,
                                         (HMENU)(INT_PTR)IDC_ADD_TYPE, hi, nullptr);
            SendMessageW(hType, WM_SETFONT, (WPARAM)g_dlgFont, TRUE);
            SendMessageW(hType, CB_ADDSTRING, 0, (LPARAM)L"Task");
            SendMessageW(hType, CB_ADDSTRING, 0, (LPARAM)L"Reminder");
            SendMessageW(hType, CB_ADDSTRING, 0, (LPARAM)L"Event");
            SendMessageW(hType, CB_SETCURSEL, 0, 0);

            mkLabel(L"Color", pad + SI(154), SI(122), SI(142), SI(18));
            HWND hCol = CreateWindowExW(0, L"COMBOBOX", L"",
                                        WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
                                        pad + SI(154), SI(142), SI(142), SI(160), hwnd,
                                        (HMENU)(INT_PTR)IDC_ADD_COLOR, hi, nullptr);
            SendMessageW(hCol, WM_SETFONT, (WPARAM)g_dlgFont, TRUE);
            const wchar_t* colNames[] = { L"Purple", L"Red", L"Blue", L"Teal", L"Green", L"Amber", L"Gray" };
            for (auto n : colNames) SendMessageW(hCol, CB_ADDSTRING, 0, (LPARAM)n);
            SendMessageW(hCol, CB_SETCURSEL, 2, 0);

            mkLabel(L"Notes (optional)", pad, SI(176), fw, SI(18));
            mkEdit(IDC_ADD_NOTES, L"", pad, SI(196), fw, SI(26));

            HWND bSave = CreateWindowExW(0, L"BUTTON", L"Save",
                                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                                         pad + SI(144), SI(238), SI(72), SI(28),
                                         hwnd, (HMENU)(INT_PTR)IDC_ADD_SAVE, hi, nullptr);
            SendMessageW(bSave, WM_SETFONT, (WPARAM)g_dlgBoldFont, TRUE);

            HWND bCancel = CreateWindowExW(0, L"BUTTON", L"Cancel",
                                           WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                                           pad + SI(224), SI(238), SI(72), SI(28),
                                           hwnd, (HMENU)(INT_PTR)IDC_ADD_CANCEL, hi, nullptr);
            SendMessageW(bCancel, WM_SETFONT, (WPARAM)g_dlgFont, TRUE);

            SetFocus(hTitle);
            return 0;
        }
        case WM_CTLCOLORSTATIC: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, RGB(230, 232, 240));
            SetBkColor(hdc, RGB(28, 29, 34));
            return (LRESULT)g_darkDlgBrush;
        }
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            HDC hdc = (HDC)wParam;
            SetTextColor(hdc, RGB(245, 245, 250));
            SetBkColor(hdc, RGB(42, 43, 50));
            return (LRESULT)g_darkEditBrush;
        }
        case WM_ERASEBKGND: {
            RECT rc;
            GetClientRect(hwnd, &rc);
            FillRect((HDC)wParam, &rc, g_darkDlgBrush);
            return 1;
        }
        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == IDC_ADD_SAVE || id == IDOK) {
                SaveFromAddDialog(hwnd);
                return 0;
            }
            if (id == IDC_ADD_CANCEL || id == IDCANCEL) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_DESTROY:
            g_hwndAddDlg.store(nullptr);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void OpenAddTaskDialog(HWND parent, int y, int m, int d) {
    HWND existing = g_hwndAddDlg.load();
    if (existing && IsWindow(existing)) {
        SetForegroundWindow(existing);
        return;
    }

    g_addDefaultYear = y;
    g_addDefaultMonth = m;
    g_addDefaultDay = d;

    RECT wr = { 0, 0, SI(328), SI(282) };
    AdjustWindowRectEx(&wr, WS_CAPTION | WS_SYSMENU | WS_POPUP, FALSE, WS_EX_TOOLWINDOW | WS_EX_TOPMOST);
    int w = wr.right - wr.left;
    int h = wr.bottom - wr.top;

    RECT pr = {};
    GetWindowRect(parent, &pr);
    int x = pr.left + (pr.right - pr.left - w) / 2;
    int yy = pr.top + (pr.bottom - pr.top - h) / 2;

    HWND dlg = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        kAddDlgClassName, L"Add Task / Reminder",
        WS_CAPTION | WS_SYSMENU | WS_POPUP,
        x, yy, w, h,
        parent, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!dlg) return;

    g_hwndAddDlg.store(dlg);
    ShowWindow(dlg, SW_SHOW);
    SetForegroundWindow(dlg);
}

// ============================================================================
// Context Menu
// ============================================================================

static void ShowWidgetContextMenu(HWND hwnd, POINT screenPt) {
    ModSettings settings;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        settings = g_settings;
    }

    HMENU menu = CreatePopupMenu();
    if (!menu) return;

    AppendMenuW(menu, MF_STRING, IDM_REFRESH, L"Refresh Now");
    AppendMenuW(menu, MF_STRING, IDM_TODAY, L"Go to Today");
    AppendMenuW(menu, MF_STRING, IDM_ADD_TASK, L"Add Task / Reminder...");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuW(menu, MF_STRING | (settings.windowMode == WindowMode::Desktop ? MF_CHECKED : 0),
                IDM_MODE_DESKTOP, L"Pin to Desktop");
    AppendMenuW(menu, MF_STRING | (settings.windowMode == WindowMode::Normal ? MF_CHECKED : 0),
                IDM_MODE_NORMAL, L"Normal Window");
    AppendMenuW(menu, MF_STRING | (settings.windowMode == WindowMode::Topmost ? MF_CHECKED : 0),
                IDM_MODE_TOPMOST, L"Always on Top");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);

    AppendMenuW(menu, MF_STRING | (settings.lockPosition ? MF_CHECKED : 0),
                IDM_LOCK_POS, L"Lock Position && Size");
    AppendMenuW(menu, MF_STRING, IDM_RESET_POS, L"Reset Position && Size");
    AppendMenuW(menu, MF_STRING, IDM_OPEN_GCAL, L"Open Google Calendar");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, IDM_HIDE, L"Hide Widget");

    SetForegroundWindow(hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, screenPt.x, screenPt.y, 0, hwnd, nullptr);
    PostMessageW(hwnd, WM_NULL, 0, 0);
    DestroyMenu(menu);

    switch (cmd) {
        case IDM_REFRESH:
            TriggerSyncNow();
            break;
        case IDM_TODAY:
            RefreshTodayDate();
            g_viewYear = g_todayYear;
            g_viewMonth = g_todayMonth;
            RenderWidget(hwnd);
            break;
        case IDM_ADD_TASK:
            RefreshTodayDate();
            OpenAddTaskDialog(hwnd, g_todayYear, g_todayMonth, g_todayDay);
            break;
        case IDM_MODE_DESKTOP:
            { std::lock_guard<std::mutex> lock(g_stateMutex); g_settings.windowMode = WindowMode::Desktop; }
            ApplyWindowMode(hwnd, WindowMode::Desktop);
            break;
        case IDM_MODE_NORMAL:
            { std::lock_guard<std::mutex> lock(g_stateMutex); g_settings.windowMode = WindowMode::Normal; }
            ApplyWindowMode(hwnd, WindowMode::Normal);
            break;
        case IDM_MODE_TOPMOST:
            { std::lock_guard<std::mutex> lock(g_stateMutex); g_settings.windowMode = WindowMode::Topmost; }
            ApplyWindowMode(hwnd, WindowMode::Topmost);
            break;
        case IDM_LOCK_POS:
            { std::lock_guard<std::mutex> lock(g_stateMutex); g_settings.lockPosition = !g_settings.lockPosition; }
            break;
        case IDM_RESET_POS: {
            Wh_SetIntValue(L"hasSavedPos", 0);
            Wh_SetIntValue(L"hasSavedSize", 0);
            ModSettings s;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                s = g_settings;
            }
            g_currentWidth = SI(s.widgetWidth);
            g_currentHeight = SI(s.widgetHeight);
            g_currentRadius = SI(s.cornerRadius);
            POINT pt = GetInitialWidgetPosition(g_currentWidth, g_currentHeight);
            SetWindowPos(hwnd, nullptr, pt.x, pt.y, g_currentWidth, g_currentHeight, SWP_NOZORDER | SWP_NOACTIVATE);
            bool wantBlur = s.enableBlur && (g_opacityPercent.load() >= 20);
            ApplyWindowBlur(hwnd, wantBlur, g_currentWidth, g_currentHeight, g_currentRadius);
            RenderWidget(hwnd);
            break;
        }
        case IDM_OPEN_GCAL:
            ShellExecuteW(nullptr, L"open", L"https://calendar.google.com", nullptr, nullptr, SW_SHOWNORMAL);
            break;
        case IDM_HIDE:
            g_widgetHidden = true;
            CloseDayPopup();
            ShowWindow(hwnd, SW_HIDE);
            break;
    }
}

// ============================================================================
// Main Widget Window Procedure
// ============================================================================

static int HitTestResizeEdge(float x, float y) {
    bool locked = false;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        locked = g_settings.lockPosition;
    }
    if (locked) return 0;

    float w = (float)g_currentWidth;
    float h = (float)g_currentHeight;
    float edge = S(7.0f);
    float corner = S(16.0f);

    bool nearL = (x <= edge);
    bool nearR = (x >= w - edge);
    bool nearT = (y <= edge);
    bool nearB = (y >= h - edge);

    // Extra generous grab zone on the 4 rounded corners
    if (x <= corner && y <= corner) return RESIZE_LEFT | RESIZE_TOP;
    if (x >= w - corner && y <= corner) return RESIZE_RIGHT | RESIZE_TOP;
    if (x <= corner && y >= h - corner) return RESIZE_LEFT | RESIZE_BOTTOM;
    if (x >= w - corner && y >= h - corner) return RESIZE_RIGHT | RESIZE_BOTTOM;

    int mask = 0;
    if (nearL) mask |= RESIZE_LEFT;
    if (nearR) mask |= RESIZE_RIGHT;
    if (nearT) mask |= RESIZE_TOP;
    if (nearB) mask |= RESIZE_BOTTOM;
    return mask;
}

static LPCWSTR CursorForResizeEdge(int edge) {
    bool l = (edge & RESIZE_LEFT) != 0;
    bool r = (edge & RESIZE_RIGHT) != 0;
    bool t = (edge & RESIZE_TOP) != 0;
    bool b = (edge & RESIZE_BOTTOM) != 0;
    if ((l && t) || (r && b)) return IDC_SIZENWSE;
    if ((r && t) || (l && b)) return IDC_SIZENESW;
    if (l || r) return IDC_SIZEWE;
    if (t || b) return IDC_SIZENS;
    return IDC_ARROW;
}

static int HitTestWidget(float x, float y) {
    if (PointInRectF(g_btnPrev.rect, x, y)) return 1;
    if (PointInRectF(g_btnNext.rect, x, y)) return 2;
    if (PointInRectF(g_btnAdd.rect, x, y)) return 3;
    if (PointInRectF(g_btnToday.rect, x, y)) return 4;
    if (PointInRectF(g_btnSync.rect, x, y)) return 5;
    if (PointInRectF(g_sliderHitRect, x, y)) return 6;

    if (PointInRectF(g_gridRect, x, y) && g_gridRows > 0) {
        float colW = g_gridRect.Width / 7.0f;
        float rowH = g_gridRect.Height / (float)g_gridRows;
        int col = (std::max)(0, (std::min)(6, (int)((x - g_gridRect.X) / colW)));
        int row = (std::max)(0, (std::min)(g_gridRows - 1, (int)((y - g_gridRect.Y) / rowH)));
        return 100 + row * 7 + col;
    }
    return 0;
}

static void ResetRefreshTimer(HWND hwnd) {
    int mins = 10;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        mins = (std::max)(1, g_settings.refreshMinutes);
    }
    SetTimer(hwnd, TIMER_REFRESH_ID, (UINT)(mins * 60 * 1000), nullptr);
}

static void ApplyLayoutSettings(HWND hwnd, bool rebindHotkey) {
    ModSettings s;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        s = g_settings;
    }
    g_currentDpi = SafeGetDpiForWindow(hwnd);
    int nw = SI(s.widgetWidth);
    int nh = SI(s.widgetHeight);
    if (Wh_GetIntValue(L"hasSavedSize", 0) != 0) {
        nw = (std::max)(SI(260), (std::min)(SI(1100), Wh_GetIntValue(L"savedWidth", nw)));
        nh = (std::max)(SI(300), (std::min)(SI(1200), Wh_GetIntValue(L"savedHeight", nh)));
    }
    int nr = SI(s.cornerRadius);
    bool sizeChanged = (nw != g_currentWidth || nh != g_currentHeight || nr != g_currentRadius);
    g_currentWidth = nw;
    g_currentHeight = nh;
    g_currentRadius = nr;

    if (sizeChanged) {
        SetWindowPos(hwnd, nullptr, 0, 0, nw, nh, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    bool wantBlur = s.enableBlur && (g_opacityPercent.load() >= 20);
    ApplyWindowBlur(hwnd, wantBlur, nw, nh, nr);
    ApplyWindowMode(hwnd, s.windowMode);
    if (rebindHotkey) RegisterOrClearHotkey(hwnd, s.toggleHotkey);
    ResetRefreshTimer(hwnd);
    RenderWidget(hwnd);
}

static LRESULT CALLBACK WidgetWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            RefreshTodayDate();
            g_viewYear = g_todayYear;
            g_viewMonth = g_todayMonth;
            ApplyLayoutSettings(hwnd, true);
            SetTimer(hwnd, TIMER_CLOCK_ID, 60 * 1000, nullptr);
            return 0;
        }
        case WM_WINDOWPOSCHANGING: {
            WINDOWPOS* pos = (WINDOWPOS*)lParam;
            WindowMode mode;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                mode = g_settings.windowMode;
            }
            if (mode == WindowMode::Desktop && !(pos->flags & SWP_SHOWWINDOW)) {
                pos->hwndInsertAfter = HWND_BOTTOM;
                pos->flags &= ~SWP_NOZORDER;
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!g_trackingMouse) {
                TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
                TrackMouseEvent(&tme);
                g_trackingMouse = true;
            }
            float x = (float)(short)LOWORD(lParam);
            float y = (float)(short)HIWORD(lParam);

            if (g_draggingSlider) {
                SetOpacityFromSliderX(hwnd, x);
                return 0;
            }
            if (g_resizingWindow) {
                POINT pt;
                GetCursorPos(&pt);
                int dx = pt.x - g_dragStartMouse.x;
                int dy = pt.y - g_dragStartMouse.y;

                int minW = SI(260), maxW = SI(1100);
                int minH = SI(300), maxH = SI(1200);
                int left = g_resizeStartRect.left;
                int right = g_resizeStartRect.right;
                int top = g_resizeStartRect.top;
                int bottom = g_resizeStartRect.bottom;

                if (g_resizeEdge & RESIZE_LEFT) {
                    left = (std::max)(right - maxW, (std::min)(right - minW, left + dx));
                } else if (g_resizeEdge & RESIZE_RIGHT) {
                    right = (std::max)(left + minW, (std::min)(left + maxW, right + dx));
                }
                if (g_resizeEdge & RESIZE_TOP) {
                    top = (std::max)(bottom - maxH, (std::min)(bottom - minH, top + dy));
                } else if (g_resizeEdge & RESIZE_BOTTOM) {
                    bottom = (std::max)(top + minH, (std::min)(top + maxH, bottom + dy));
                }

                int nw = right - left;
                int nh = bottom - top;
                if (nw != g_currentWidth || nh != g_currentHeight) {
                    g_currentWidth = nw;
                    g_currentHeight = nh;
                    SetWindowPos(hwnd, nullptr, left, top, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
                    RenderWidget(hwnd);
                }
                SetCursor(LoadCursorW(nullptr, CursorForResizeEdge(g_resizeEdge)));
                return 0;
            }
            if (g_draggingWindow) {
                POINT pt;
                GetCursorPos(&pt);
                int nx = g_dragStartWin.x + (pt.x - g_dragStartMouse.x);
                int ny = g_dragStartWin.y + (pt.y - g_dragStartMouse.y);
                SetWindowPos(hwnd, nullptr, nx, ny, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                return 0;
            }

            int rEdge = HitTestResizeEdge(x, y);
            int hit = (rEdge != 0) ? 0 : HitTestWidget(x, y);
            if (rEdge != g_hoverResizeEdge || hit != g_hoverId) {
                g_hoverResizeEdge = rEdge;
                g_hoverId = hit;
                RenderWidget(hwnd);
            }
            if (rEdge != 0) {
                SetCursor(LoadCursorW(nullptr, CursorForResizeEdge(rEdge)));
            } else {
                SetCursor(LoadCursorW(nullptr, (hit >= 1 && hit <= 6) ? IDC_HAND : IDC_ARROW));
            }
            return 0;
        }
        case WM_MOUSELEAVE: {
            g_trackingMouse = false;
            if (!g_draggingSlider && !g_resizingWindow && (g_hoverId != 0 || g_hoverResizeEdge != 0)) {
                g_hoverId = 0;
                g_hoverResizeEdge = 0;
                RenderWidget(hwnd);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            float x = (float)(short)LOWORD(lParam);
            float y = (float)(short)HIWORD(lParam);

            int rEdge = HitTestResizeEdge(x, y);
            if (rEdge != 0) {
                g_resizingWindow = true;
                g_resizeEdge = rEdge;
                SetCapture(hwnd);
                GetCursorPos(&g_dragStartMouse);
                GetWindowRect(hwnd, &g_resizeStartRect);
                SetCursor(LoadCursorW(nullptr, CursorForResizeEdge(rEdge)));
                return 0;
            }

            int hit = HitTestWidget(x, y);

            if (hit == 1) { // Prev month
                g_viewMonth--;
                if (g_viewMonth < 1) { g_viewMonth = 12; g_viewYear--; }
                RenderWidget(hwnd);
                return 0;
            }
            if (hit == 2) { // Next month
                g_viewMonth++;
                if (g_viewMonth > 12) { g_viewMonth = 1; g_viewYear++; }
                RenderWidget(hwnd);
                return 0;
            }
            if (hit == 3) { // '+' Add Task / Reminder
                RefreshTodayDate();
                OpenAddTaskDialog(hwnd, g_todayYear, g_todayMonth, g_todayDay);
                return 0;
            }
            if (hit == 4) { // Today badge
                RefreshTodayDate();
                g_viewYear = g_todayYear;
                g_viewMonth = g_todayMonth;
                RenderWidget(hwnd);
                return 0;
            }
            if (hit == 5) { // Sync dot
                TriggerSyncNow();
                return 0;
            }
            if (hit == 6) { // Opacity slider
                g_draggingSlider = true;
                SetCapture(hwnd);
                SetOpacityFromSliderX(hwnd, x);
                return 0;
            }
            if (hit >= 100) { // Day cell clicked -> open day details popup
                int64_t ep = g_gridFirstDay + (hit - 100);
                OpenDayPopup(hwnd, ep);
                return 0;
            }

            // Drag window from header/empty space
            bool locked = false;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                locked = g_settings.lockPosition;
            }
            if (!locked) {
                g_draggingWindow = true;
                SetCapture(hwnd);
                GetCursorPos(&g_dragStartMouse);
                RECT wr = {};
                GetWindowRect(hwnd, &wr);
                g_dragStartWin.x = wr.left;
                g_dragStartWin.y = wr.top;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_draggingSlider) {
                g_draggingSlider = false;
                ReleaseCapture();
                Wh_SetIntValue(L"savedOpacity", g_opacityPercent.load());
                RenderWidget(hwnd);
                return 0;
            }
            if (g_resizingWindow) {
                g_resizingWindow = false;
                g_resizeEdge = 0;
                ReleaseCapture();
                Wh_SetIntValue(L"savedWidth", g_currentWidth);
                Wh_SetIntValue(L"savedHeight", g_currentHeight);
                Wh_SetIntValue(L"hasSavedSize", 1);
                SaveWidgetPosition(hwnd);
                RenderWidget(hwnd);
                return 0;
            }
            if (g_draggingWindow) {
                g_draggingWindow = false;
                ReleaseCapture();
                SaveWidgetPosition(hwnd);
                return 0;
            }
            break;
        }
        case WM_MOUSEWHEEL: {
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            ScreenToClient(hwnd, &pt);
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (PointInRectF(g_sliderHitRect, (float)pt.x, (float)pt.y)) {
                int step = (delta > 0) ? 4 : -4;
                int np = (std::max)(15, (std::min)(100, g_opacityPercent.load() + step));
                g_opacityPercent.store(np);
                Wh_SetIntValue(L"savedOpacity", np);
                RenderWidget(hwnd);
                return 0;
            }
            if (delta > 0) {
                g_viewMonth--;
                if (g_viewMonth < 1) { g_viewMonth = 12; g_viewYear--; }
            } else if (delta < 0) {
                g_viewMonth++;
                if (g_viewMonth > 12) { g_viewMonth = 1; g_viewYear++; }
            }
            RenderWidget(hwnd);
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT pt;
            GetCursorPos(&pt);
            ShowWidgetContextMenu(hwnd, pt);
            return 0;
        }
        case WM_HOTKEY: {
            if (wParam == HOTKEY_TOGGLE_ID) {
                g_widgetHidden = !g_widgetHidden;
                if (g_widgetHidden) CloseDayPopup();
                ShowWindow(hwnd, g_widgetHidden ? SW_HIDE : SW_SHOWNOACTIVATE);
                if (!g_widgetHidden) {
                    WindowMode mode;
                    { std::lock_guard<std::mutex> lock(g_stateMutex); mode = g_settings.windowMode; }
                    ApplyWindowMode(hwnd, mode);
                    RenderWidget(hwnd);
                }
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == TIMER_REFRESH_ID) {
                TriggerSyncNow();
                return 0;
            }
            if (wParam == TIMER_CLOCK_ID) {
                int prevDay = g_todayDay;
                int prevMonth = g_todayMonth;
                RefreshTodayDate();
                if (g_todayDay != prevDay || g_todayMonth != prevMonth) {
                    RenderWidget(hwnd);
                }
                return 0;
            }
            if (wParam == TIMER_STATUS_FADE) {
                KillTimer(hwnd, TIMER_STATUS_FADE);
                g_showOkDotTemporarily = false;
                RenderWidget(hwnd);
                return 0;
            }
            break;
        }
        case WM_DISPLAYCHANGE: {
            POINT pt = GetInitialWidgetPosition(g_currentWidth, g_currentHeight);
            SetWindowPos(hwnd, nullptr, pt.x, pt.y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            RenderWidget(hwnd);
            return 0;
        }
        case WM_APP_DATA_UPDATED: {
            RenderWidget(hwnd);
            return 0;
        }
        case WM_APP_REFRESH_STATUS: {
            if (wParam == 1) {
                g_showOkDotTemporarily = true;
                SetTimer(hwnd, TIMER_STATUS_FADE, 4000, nullptr);
            }
            RenderWidget(hwnd);
            return 0;
        }
        case WM_APP_SETTINGS_CHANGED: {
            bool dirty = false;
            {
                std::lock_guard<std::mutex> lock(g_stateMutex);
                dirty = g_feedsDirty;
            }
            ApplyLayoutSettings(hwnd, true);
            if (dirty) TriggerSyncNow();
            return 0;
        }
        case WM_APP_QUIT: {
            CloseDayPopup();
            HWND dlg = g_hwndAddDlg.load();
            if (dlg && IsWindow(dlg)) DestroyWindow(dlg);
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_DESTROY: {
            KillTimer(hwnd, TIMER_REFRESH_ID);
            KillTimer(hwnd, TIMER_CLOCK_ID);
            KillTimer(hwnd, TIMER_STATUS_FADE);
            UnregisterHotKey(hwnd, HOTKEY_TOGGLE_ID);
            g_hwndWidget.store(nullptr);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// UI Thread Entry Point
// ============================================================================

static DWORD WINAPI UiThreadProc(LPVOID) {
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WidgetWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kWidgetClassName;
    RegisterClassExW(&wc);

    WNDCLASSEXW wcPopup = {};
    wcPopup.cbSize = sizeof(wcPopup);
    wcPopup.lpfnWndProc = DayPopupProc;
    wcPopup.hInstance = hInst;
    wcPopup.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcPopup.lpszClassName = kDayPopupClassName;
    RegisterClassExW(&wcPopup);

    WNDCLASSEXW wcDlg = {};
    wcDlg.cbSize = sizeof(wcDlg);
    wcDlg.lpfnWndProc = AddDlgProc;
    wcDlg.hInstance = hInst;
    wcDlg.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcDlg.lpszClassName = kAddDlgClassName;
    RegisterClassExW(&wcDlg);

    int defW = 380, defH = 540, defR = 24;
    WindowMode mode = WindowMode::Desktop;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        defW = g_settings.widgetWidth;
        defH = g_settings.widgetHeight;
        defR = g_settings.cornerRadius;
        mode = g_settings.windowMode;
    }

    g_currentDpi = SafeGetDpiForWindow(nullptr);
    g_currentWidth = SI(defW);
    g_currentHeight = SI(defH);
    if (Wh_GetIntValue(L"hasSavedSize", 0) != 0) {
        g_currentWidth = (std::max)(SI(260), (std::min)(SI(1100), Wh_GetIntValue(L"savedWidth", g_currentWidth)));
        g_currentHeight = (std::max)(SI(300), (std::min)(SI(1200), Wh_GetIntValue(L"savedHeight", g_currentHeight)));
    }
    g_currentRadius = SI(defR);

    POINT pt = GetInitialWidgetPosition(g_currentWidth, g_currentHeight);
    DWORD exStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    if (mode == WindowMode::Topmost) exStyle |= WS_EX_TOPMOST;

    HWND hwnd = CreateWindowExW(
        exStyle, kWidgetClassName, L"Google Calendar Widget",
        WS_POPUP,
        pt.x, pt.y, g_currentWidth, g_currentHeight,
        nullptr, nullptr, hInst, nullptr);

    if (!hwnd) {
        Wh_Log(L"Failed to create calendar widget window (err=%lu)", GetLastError());
        return 1;
    }

    g_hwndWidget.store(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    ApplyWindowMode(hwnd, mode);
    RenderWidget(hwnd);

    // Start background Google Calendar sync thread
    g_fetchThread = CreateThread(nullptr, 0, FetchThreadProc, nullptr, 0, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        HWND dlg = g_hwndAddDlg.load();
        if (dlg && IsDialogMessageW(dlg, &msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    UnregisterClassW(kWidgetClassName, hInst);
    UnregisterClassW(kDayPopupClassName, hInst);
    UnregisterClassW(kAddDlgClassName, hInst);
    return 0;
}

// ============================================================================
// Windhawk Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Google Calendar Glass Widget: Init");

    // Ensure only one instance runs inside the primary shell explorer.exe
    g_singletonMutex = CreateMutexW(nullptr, TRUE, kMutexName);
    if (!g_singletonMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        Wh_Log(L"Secondary explorer.exe detected, skipping duplicate widget.");
        if (g_singletonMutex) {
            CloseHandle(g_singletonMutex);
            g_singletonMutex = nullptr;
        }
        return TRUE;
    }

    Gdiplus::GdiplusStartupInput gdipInput;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdipInput, nullptr) != Gdiplus::Ok) {
        Wh_Log(L"GdiplusStartup failed.");
        return FALSE;
    }

    LoadSettings();
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        LoadLocalTasksLocked();
        int savedOp = Wh_GetIntValue(L"savedOpacity", g_settings.defaultOpacity);
        g_opacityPercent.store((std::max)(15, (std::min)(100, savedOp)));
    }

    g_exiting.store(false);
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_fetchWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);

    return TRUE;
}

void Wh_ModUninit() {
    Wh_Log(L"Google Calendar Glass Widget: Uninit");

    g_exiting.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_fetchWakeEvent) SetEvent(g_fetchWakeEvent);

    // Cancel any in-flight WinHTTP request immediately so the thread exits promptly
    {
        HINTERNET toCancel = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_httpMutex);
            toCancel = g_activeHttpRequest;
            g_activeHttpRequest = nullptr;
        }
        if (toCancel) WinHttpCloseHandle(toCancel);
    }

    HWND hwnd = g_hwndWidget.load();
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_APP_QUIT, 0, 0);
    }

    if (g_fetchThread) {
        WaitForSingleObject(g_fetchThread, 3000);
        CloseHandle(g_fetchThread);
        g_fetchThread = nullptr;
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 3000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }

    if (g_darkDlgBrush) { DeleteObject(g_darkDlgBrush); g_darkDlgBrush = nullptr; }
    if (g_darkEditBrush) { DeleteObject(g_darkEditBrush); g_darkEditBrush = nullptr; }
    if (g_dlgFont) { DeleteObject(g_dlgFont); g_dlgFont = nullptr; }
    if (g_dlgBoldFont) { DeleteObject(g_dlgBoldFont); g_dlgBoldFont = nullptr; }

    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
    if (g_fetchWakeEvent) { CloseHandle(g_fetchWakeEvent); g_fetchWakeEvent = nullptr; }

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }

    if (g_singletonMutex) {
        ReleaseMutex(g_singletonMutex);
        CloseHandle(g_singletonMutex);
        g_singletonMutex = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Google Calendar Glass Widget: SettingsChanged");

    int oldDefOp = 82;
    int oldDefW = 380;
    int oldDefH = 540;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        oldDefOp = g_settings.defaultOpacity;
        oldDefW = g_settings.widgetWidth;
        oldDefH = g_settings.widgetHeight;
    }

    LoadSettings();

    int newDefOp = 82;
    int newDefW = 380;
    int newDefH = 540;
    {
        std::lock_guard<std::mutex> lock(g_stateMutex);
        newDefOp = g_settings.defaultOpacity;
        newDefW = g_settings.widgetWidth;
        newDefH = g_settings.widgetHeight;
    }
    if (newDefOp != oldDefOp) {
        g_opacityPercent.store(newDefOp);
        Wh_SetIntValue(L"savedOpacity", newDefOp);
    }
    if (newDefW != oldDefW || newDefH != oldDefH) {
        Wh_SetIntValue(L"hasSavedSize", 0);
    }

    HWND hwnd = g_hwndWidget.load();
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_APP_SETTINGS_CHANGED, 0, 0);
    }
}
