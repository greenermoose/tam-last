# QTermWidget

## What it is

LXQt's embeddable Qt 6 terminal widget library (Konsole lineage), in
C++; `GPL-2.0-or-later` overall. Qt 6 Linux/BSD/macOS; active (2.5.0,
Nov 2026).
Repo: `https://github.com/lxqt/qtermwidget`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **Small embedding API surface (`qtbase`-only runtime dep)** —
  validation for keeping widget/core boundaries minimal; **reject**
  Qt 6 / `QTermWidget` for `tam-last`.

## Things to avoid

- Toolkit-locked terminal widget libraries when `tam-last` targets libc
  + `libtam`.

## Where to look

`https://github.com/lxqt/qtermwidget`.
