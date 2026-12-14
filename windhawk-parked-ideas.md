# Windhawk — parked notes

Live work has its own sessions (TopBar fork, Window Animation Blocker, Browser
Media Bridge); finished and dormant mods we wrote are indexed in the "Windhawk
mods — parked archive" session. This file is for everything else worth keeping.

---

## Windows Animations (ReDrag) — the taskbar open/close animations

**This is not ours and is not an idea; it is a published third-party mod.**

| | |
|---|---|
| id | `windows-animations` |
| version | 1.4.2 |
| author | ReDrag — https://github.com/redrag2105 |
| license | MIT |
| scope | `@include *`, excluding TextInputHost, ShellExperienceHost, StartMenuExperienceHost, SearchHost, dwm.exe |

The behaviour remembered as "opens with animation from the taskbar" is its
**minimize/restore** animation, under `Minimize and restore → Animation style`:

- **Genie** — the window is pulled toward the taskbar and bends/compresses into
  its button, macOS-style, and expands back out of it on restore. This is the
  default (`effect_style: genie`).
- **Windows 10** — the classic thumbnail transition, collapsing into the taskbar
  button and expanding back from it. Fixed timing; ignores the duration setting.

Six more minimize/restore styles (Ink Splash, Scorch, Splinter, Mirage, Stipple,
Swell) animate in place and never aim at the taskbar. It also has six close
effects (Square Shatter, Thanos Snap, Perlin Dissolve, Cyber Glitch, Retro TV
Off, Pixel Melt), an Alt+Tab switch animation, and an off-by-default launch
animation (`launch_animation`) that replays the restore effect when a window
first opens.

Only Genie and Windows 10 locate the actual taskbar button. It does that through
UI Automation over `Shell_TrayWnd` (`UiaWorkerThread`), scoring each button by
name against the window title and process name, with a per-HWND cache that is
invalidated by taskbar WinEvents and a shared-memory layout epoch. That answers
the question the blocker's work left open — there is no documented API for a
window's taskbar button rect, and UIA scoring is how this mod solves it.

### It conflicts with our Window Animation Blocker — do not run both on one app

Both are `@include *` and both hook the same entry points: `ShowWindow`,
`SetWindowPos` and `DestroyWindow` (ReDrag's adds `ShowWindowAsync`,
`SetWindowPlacement`, `CloseWindow` and `DefWindowProcW`; ours adds
`AnimateWindow`). Worse, **both drive `DWMWA_TRANSITIONS_FORCEDISABLED` on the
same windows**: ours sets it at the show/hide call and clears it ~50 ms later on
a timer, while ReDrag's `UpdateDwmTransitions` holds it off for the whole length
of its own animation and restores it as part of its cloak/uncloak teardown. Our
50 ms restore lands in the middle of that.

So on any app selected in the blocker's folder, expect the two to fight: a
half-suppressed default transition, a flash of the real window mid-animation, or
a window left cloaked. Keep the two sets of apps disjoint. Blocking and
replacing the transition are the same lever; nothing arbitrates between them.

### If a custom taskbar animation is ever wanted anyway

Read this mod first rather than starting over. It already solves suppressing the
default transition in-process at the moment of the show call, finding the
taskbar button, rendering to a layered ghost window kept just below the taskbar,
reversing mid-animation when the user clicks again, per-monitor DPI, and the
cross-process handoff between Explorer's taskbar hooks and the app's own. That
is most of the hard part.
