# Google Calendar Glass Widget (Windhawk Mod)

A floating, frosted-glass desktop calendar widget for Windows built as a custom **Windhawk** mod (`google-calendar-widget.wh.cpp`). It automatically fetches your **Google Calendar** events (`.ics`), displays tasks and reminders, lets you resize freely from any edge or corner, and includes a live opacity slider right at the bottom.

## Features

- **Auto-sync with Google Calendar**: Fetches events, holidays, multi-day spanning bars, and recurring events (`RRULE` / `EXDATE` / `RECURRENCE-ID`) in the background using your Secret iCal (`.ics`) URL.
- **Tasks & Reminders**:
  - Supports left-accent reminder chips and `VTODO` feeds.
  - Built-in persistent local **Tasks / Reminders / Events** via the **`+`** button or by clicking any day cell (check off or delete items).
- **Live Opacity Slider**: Drag (or scroll the mouse wheel over) the slim bar at the bottom to adjust transparency in real time (`glass` background-only or `whole` widget mode). Automatically saved.
- **Resizable & Draggable**: Drag the header to move, or drag any edge or corner (all 8 directions) to resize. Both size and position are saved automatically.
- **Offline Cache**: Caches downloaded `.ics` feeds locally in `%LOCALAPPDATA%\WhGoogleCalendar\` for fast startup.
- **Frosted Glass UI**: Rounded dark translucent card with optional Windows blur-behind, red Sunday highlights, today pill badge, status indicator dot, context menu, and toggle hotkey (`Ctrl+Alt+C`).

---

## Setup & Installation

The mod code is already ready to use — you only need to add your Google Calendar iCal URL.

### 1. Install the mod in Windhawk
1. Open **Windhawk** and click **Create a new mod**.
2. Select all (`Ctrl+A`), delete the default template code, and paste the contents of `google-calendar-widget.wh.cpp`.
3. *(Optional default)* Line **79** inside `// ==WindhawkModSettings==` is where the default `calendarUrls` entry is located:
   ```yaml
   - calendarUrls:
     - "https://calendar.google.com/calendar/ical/.../basic.ics"
   ```
   > **Note:** Once a mod has been saved once, Windhawk keeps your saved **Settings** value instead of overwriting it from the code default — so make sure to also paste the URL in the **Settings** tab (Step 3 below).
4. Click **Compile Mod** (`Ctrl+B`), then click **Exit Editing Mode** and enable the mod.

### 2. Get your Google Calendar Secret iCal URL
1. Open [Google Calendar](https://calendar.google.com) → **Settings** (gear icon).
2. On the left sidebar, under **Settings for my calendars**, click **your calendar name** (the primary calendar with the colored dot).
3. In the right pane, scroll down to **Integrate calendar** (or click **Integrate calendar** in the sub-menu under your calendar).
4. Find **Secret address in iCal format** (`••••••••••`).
   - **Use:** **Secret address in iCal format** (ends in `/basic.ics`).
   - **Do NOT use:** *Public address in iCal format* (that won't work unless your calendar is public).
5. Click the **copy** icon on the right side of the **Secret address in iCal format** box (or click the reveal icon, select all, and copy).
   - It looks like: `https://calendar.google.com/calendar/ical/.../private-.../basic.ics`
   - **Keep this URL private** — anyone with it can view your calendar events. Do not share it publicly, commit it to GitHub, or paste it in chats.

### 3. Add the iCal URL in Windhawk Settings
1. Open **Windhawk** → **Google Calendar Glass Widget**.
2. Go to the **Settings** tab.
3. Paste your copied **Secret address in iCal format** into **Google Calendar iCal URLs (`.ics`)**.
4. Click **Save settings**.

> **Optional — Custom color & style per calendar:**  
> Format each entry as `URL|#HEX|pill` or `URL|#HEX|accent`:
> ```text
> https://calendar.google.com/calendar/ical/.../basic.ics|#7E57C2|pill
> https://calendar.google.com/calendar/ical/.../basic.ics|#2D86C8|accent
> ```

The status dot beside `>` will turn **yellow** (syncing) → **green** (synced — hover it to see the timestamp and event count). If anything goes wrong, a red error pill appears in the header and redacted diagnostics are saved to `%LOCALAPPDATA%\WhGoogleCalendar\sync.log`.

---

## Controls

| Action | Result |
| --- | --- |
| `<` / `>` or mouse wheel | Previous / next month |
| **`+`** button | Add a local Task, Reminder, or Event |
| **`[day]`** button | Jump back to today's month |
| Status dot (beside `>`) | Click to force refresh; hover for sync info |
| Click any day cell | View events & check off / delete local tasks |
| Drag header | Move the widget |
| Drag any edge or corner | Resize the widget (auto-saved) |
| Bottom slider / wheel over slider | Adjust opacity live (auto-saved) |
| Right-click | Refresh, Today, Add Task, Window Mode (`Pin to Desktop` / `Normal` / `Always on Top`), Lock Position & Size, Reset Position & Size, Open Google Calendar, Hide |
| `Ctrl+Alt+C` | Toggle show / hide (configurable in Settings) |

---

## Final Step

Paste your copied **Secret address in iCal format** (`.ics`) into:

**Windhawk → Google Calendar Glass Widget → Settings → Google Calendar iCal URLs (`.ics`) → Save settings**

## License

MIT
