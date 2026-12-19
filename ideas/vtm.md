# vtm

## What it is

Virtual Terminal Multiplexer by `directvt`, in C++ with embedded Lua
(plus FreeType, HarfBuzz, `lunasvg`, `stb`); `MIT`. Cross-platform
terminal/console; active Dec 2026.
Repo: `https://github.com/directvt/vtm`.

Single-executable text desktop with infinite nesting, DirectVT binary
protocol over SSH, session sharing, and Lua scripting (including APC
`\e_lua:...` execution). Evidence level: researched from upstream docs
and web sources (2026-12-19); not read from source.

## Ideas worth taking

- **DirectVT binary transport over SSH** — interesting remote-desktop
  idea outside `tam-last`, though redundant with SSH + Wayland/tmux
  for Tamlinux.
- **APC escape sequences executing Lua (`\e_lua:...`)** — **reject**
  emphatically! Letting terminal output run arbitrary code directly
  violates `tam-last`'s core security invariant ("untrusted input stays
  harmless", `arch/principles.md`).
- **Text desktop, infinite nesting, FreeType/HarfBuzz/SVG stack** —
  reject.

## Things to avoid

- Any escape sequence that executes scripts, writes files, or bypasses
  explicit user approval (even with capability tokens, the attack
  surface in `cat` of untrusted files is unacceptable).

## Where to look

`https://github.com/directvt/vtm`; DirectVT protocol and APC security
discussions.
