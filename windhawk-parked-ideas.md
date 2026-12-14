# Windhawk — parked ideas

Things asked for but not built. Live work has its own sessions (TopBar fork,
Window Animation Blocker, Browser Media Bridge); finished and dormant mods are
indexed in the "Windhawk mods — parked archive" session. This file is for the
ideas with no code yet.

---

## Open a window with an animation out of its taskbar button

**Asked for:** a window should animate *out of its taskbar button* as it opens,
rather than using Windows' own open transition. In the user's words: *"the one
where I wanted it to open with animation from the taskbar and stuff."*

**Status: nothing exists.** No code, no design. Checked across every branch —
eleven mods have ever been committed and `window-animation-blocker.wh.cpp` is
the only animation-related one, so if this was discussed before it was in a
session or repo not reachable from here. **The description above is all that is
recorded; the user should fill in what they remember and this file amended.**

### What is already known and directly reusable

The Window Animation Blocker established how Windows' own open/close transition
is controlled, which any custom animation has to deal with first:

- `DWMWA_TRANSITIONS_FORCEDISABLED` suppresses it, but **only** when set inside
  the app's own process, in the same breath as the call that shows or hides the
  window, and released shortly after. Setting it from outside, reacting to a
  window that already exists, is always too late.
- The calls to hook for that are `ShowWindow`, `SetWindowPos`, `DestroyWindow`
  and `AnimateWindow`. `window-animation-blocker.wh.cpp` v3.0 has that
  scaffolding working, gated per-app, and is the obvious starting point: a
  custom animation needs the default one suppressed at exactly the same moment.
- Shell window classes `Shell_TrayWnd`, `Progman`, `WorkerW`,
  `Windows.UI.Core.CoreWindow` and `DV2ControlHost` must be left alone or
  Explorer destabilises.

The blocker's app-picking mechanism should be reused too: shortcuts dropped into
a folder, resolved by Explorer and published to every process through shared
memory. The user does not want to type process names.

### Open questions — none of this is settled

1. **Where is the window's taskbar button?** The animation needs that rectangle
   as its origin, and there is no obvious documented call that returns it for a
   given HWND. `SHAppBarMessage(ABM_GETTASKBARPOS)` gives the bar, not the
   button. UI Automation over the taskbar is a candidate; so is whatever
   Windows' own minimise animation uses internally. **Unverified — establish
   this first, because the whole idea rests on it.**
2. **What actually gets animated?** Moving and scaling the real window is
   simplest but likely to look wrong and to fight the app's own layout. A
   stand-in — a layered window, a DWM thumbnail, or a D2D overlay drawing a
   snapshot — is more likely to look right and is far more work.
3. **Is the window even paintable that early?** At the moment it is first shown
   there may be nothing to snapshot yet.
4. **Per-monitor DPI and taskbar position** (bottom, left, right, auto-hide,
   multi-monitor) all change the geometry.

### Before building

Check the Windhawk catalogue first. The blocker was rewritten from scratch after
discovering `disable-open-close-anims` by Lockframe already had the technique
right; it is worth an hour of searching the catalogue for prior art on taskbar
animations before writing anything.
