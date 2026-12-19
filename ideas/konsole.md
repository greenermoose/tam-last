# Konsole

## What it is

KDE's flagship terminal emulator, in C++; `GPL-2.0-or-later` with LGPL
components. Wayland + X11 via Qt/KDE; active Dec 2026.
Repo: `https://invent.kde.org/utilities/konsole`.

Provides the `KonsolePart` embeddable KPart component, split views,
detachable tabs, rich profiles/bookmarks, D-Bus scripting, SSH Manager
and Quick Commands plugins, and line reflow. Evidence level: researched
from upstream docs and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **Embeddable terminal component (`KonsolePart`)** — consider (P6,
  1.1.1). Same core lesson as `kwi.md` and `libghostty-vt.md`: keep
  VT/screen logic embeddable so other tools can reuse it cleanly.
- **Distinct visual profiles for SSH/root sessions** — consider
  (via `--config` / lightweight theme flags rather than a profile DB).
  Ties into `ptyxis.md`'s header-bar indicator idea.
- **D-Bus scripting, split views, detachable tabs, SSH Manager, and
  Quick Commands sidebar** — reject for `tam-last`. Belongs in
  `tam-pane`, `tam-dock` Quick Launch, or shell aliases.

## Tamlinux note

Tamlinux already covers Quick Commands via `tam-dock` Quick Launch and
SSH shortcuts via `~/.ssh/config`. Keep `tam-last` free of sidebars and
D-Bus dependencies.

## Things to avoid

- Heavy Qt + KDE Frameworks + D-Bus dependency stack.
- Bundling plugin sidebars, SSH managers, and layout managers inside
  the terminal emulator.

## Where to look

`https://invent.kde.org/utilities/konsole`; Konsole docs on profiles
and `KonsolePart` embedding boundary.
