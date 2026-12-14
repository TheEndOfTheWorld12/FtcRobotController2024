# Windhawk — parked notes

Live work has its own sessions (TopBar fork, Window Animation Blocker, Browser
Media Bridge); mods we wrote are indexed in the "Windhawk mods — parked archive"
session. This file holds work that is ours but lives in no repo.

---

## Windows Animations 1.4.2 — our fork (NOT IN GIT, recover it)

A fork of ReDrag's `windows-animations` (MIT, github.com/redrag2105) that we
worked on in this Windhawk session. **The source is in no commit, no branch and
no repo — the only copies are the user's Windhawk install and a chat paste.**
Recover it before it is lost.

The behaviour remembered as "opens with animation from the taskbar" is the
mod's **Genie** (default) and **Windows 10** minimize/restore styles: the window
is pulled into, and expands back out of, its taskbar button. The other six
styles (Ink Splash, Scorch, Splinter, Mirage, Stipple, Swell) animate in place.

### What is ours

Verified by diffing against the catalogue copy
(`ramensoftware/windhawk-mods/mods/windows-animations.wh.cpp`, at **1.3.7**).
These exist in our 1.4.2 and nowhere upstream:

| Symbol | What it does |
|---|---|
| `ForegroundEarlyProc` | `WINEVENT_INCONTEXT` foreground hook — runs on the window's own UI thread, synchronously, *before* DWM composites the raise. The only moment it can be cloaked without the user seeing a frame of it. |
| `CaptureRestorePixelsHere` | the `PrintWindow` capture, legal only on that thread; crops raw window rect into extended-frame space. |
| `TaskbarRestoreGuardThread` | safety net — uncloaks after 1.2 s if the out-of-context handler never arrives, so a cloaked window can't be stranded invisible. |
| `kPropSuppressReveal` / `RevealSuppressed` | cross-process mark separating "the user clicked this app's taskbar button" from "this window got revealed because the one above it minimized". Both hooks must honour it or the fallback animates anyway. |
| `taskbar_switch` setting | "Animate switching apps from the taskbar". |

`NativeMinimizeBarrier`, the six close effects, the UIA dock-button caching and
`random_effect` are all present upstream — those are ReDrag's, not ours.

### The fork diverges from upstream in both directions

Upstream 1.3.7 is ~14,500 lines; ours is roughly a third of that and carries
code upstream has (`g_TranslucentWindowsAccentPolicies`,
`CloseSharedEffectShuffleState`) **not at all**. So ours branched from an
earlier upstream and was numbered 1.4.2 ahead of the catalogue, rather than
being 1.3.7 plus a feature. A merge forward is a real piece of work, not a
rebase.

### How the taskbar button is located

UI Automation over `Shell_TrayWnd` (`UiaWorkerThread`), scoring each button's
name against the window title and process name, cached per-HWND and invalidated
by taskbar WinEvents plus a shared-memory layout epoch. There is no documented
API for a window's taskbar button rect; this is the answer to that question.

### It conflicts with our Window Animation Blocker

Both are `@include *`; both hook `ShowWindow`, `SetWindowPos` and
`DestroyWindow`; and **both drive `DWMWA_TRANSITIONS_FORCEDISABLED` on the same
windows**. Ours clears it ~50 ms after the show call, which lands inside the
other's animation, which holds it off for the animation's full length and
restores it in its cloak/uncloak teardown. Expect a half-suppressed transition,
a flash of the real window, or a window left cloaked. Keep the blocker's folder
and this mod's targets disjoint — suppressing the default transition and
replacing it are the same lever, and nothing arbitrates between them.

Worth noting the lesson transferred: `ForegroundEarlyProc`'s in-context insight
is the same one the blocker needed, and the blocker's
`2496783 "the DWM attribute works, my timing did not"` came later.
