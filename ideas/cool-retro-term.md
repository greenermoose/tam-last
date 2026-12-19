# Cool Retro Term

## What it is

A CRT-simulation terminal emulator by Filippo Scognamiglio, in C++ and
QML (`QTermWidget`); `GPL-3.0-or-later`. Qt Wayland + X11; active
(2.0.0-beta2 in 2026).
Repo: `https://github.com/Swordfish90/cool-retro-term`.

Evidence level: starter note from CSV and known design.

## Ideas worth taking

- **None for `tam-last`** — reject. Continuous CRT fragment shaders
  drain battery and keep GPUs busy, the exact opposite of
  `arch/principles.md` ("Energy is a feature").

## Things to avoid

- Heavy decorative GPU shader pipelines and Qt/QML dependencies.

## Where to look

`https://github.com/Swordfish90/cool-retro-term`.
