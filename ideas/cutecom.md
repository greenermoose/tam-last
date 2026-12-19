# CuteCom

## What it is

A line-oriented graphical serial terminal by Alexander Neundorf and
Meinhard Ritscher, in C++ (transitioning to Qt 6 Dec 2026);
`GPL-3.0-or-later`. Qt GUI serial; active.
Repo: `https://gitlab.com/cutecom/cutecom`.

Features command history, typed-vs-echoed distinction, hex I/O, line
delays, and opening a port without changing its settings. Evidence
level: starter note from CSV and known design.

## Ideas worth taking

- **"Open without changing port settings" & typed-vs-echoed clarity**
  — reject for `tam-last` (minor serial-tool UX notes only; skip the
  Qt serial GUI).

## Things to avoid

- Pulling Qt 6 serial GUIs into a minimal Wayland terminal stack.

## Where to look

`https://gitlab.com/cutecom/cutecom`.
