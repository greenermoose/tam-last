# wterm

## What it is

A Wayland port of suckless `st` by `majestrate`, in C using `wld`;
`MIT`. Wayland; unmaintained per README.
Repo: `https://github.com/majestrate/wterm/`.

Keeps `st`'s compile-time `config.h` model. Evidence level: starter
note from CSV and known design (check against source before acting).

## Ideas worth taking

- **Porting `st`'s small X11 core to Wayland** — historical reference
  only (`tam-last` already built a native Wayland client in C17 from
  scratch without `wld`).
- **Compile-time `config.h`** — reject (`st.md`); `tam-last` uses
  `tam_ini`.

## Things to avoid

- Unmaintained display helper libraries (`wld`) and compile-time
  configuration.

## Where to look

`https://github.com/majestrate/wterm/`; README and Wayland backend.
