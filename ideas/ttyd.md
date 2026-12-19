# ttyd

## What it is

A compact command-sharing web daemon by Shuanglei Tao, in C (`libuv` +
`libwebsockets`) with a TypeScript (`xterm.js`/WebGL2) frontend; `MIT`.
Web browser (Linux/macOS/BSD host); maintained (v1.7.7 packaged Dec
2026).
Repo: `https://github.com/tsl0922/ttyd`.

Supports CJK/IME, Sixel, ZMODEM, TLS, Unix domain sockets, shared PTY,
and **read-only mode by default** (requiring explicit `-W` to allow
client input). Evidence level: researched from upstream docs and web
sources (2026-12-19); not read from source.

## Ideas worth taking

- **Read-only by default for any session sharing (opt-in write)** —
  adopt as a security invariant for any Tamlinux sharing/support tool.
- **Unix domain socket binding with filesystem-permission gating** —
  adopt (matches `tam-last --server`'s Unix socket IPC model).
- **Web server / browser terminal inside `tam-last`** — reject.

## Tamlinux note

If Tamlinux needs a tiny browser-based demo or local support view of a
terminal command (e.g., behind a reverse proxy or SSH tunnel), `ttyd`
is the smallest maintained C daemon in the field. Keep `tam-last`
itself strictly local Wayland.

## Things to avoid

- Default-writable remote terminal endpoints.
- Pulling `libuv`, `libwebsockets`, TLS stacks, or JS assets into
  `tam-last`.

## Where to look

`https://github.com/tsl0922/ttyd`; CLI flags (`-W`, `-i`, `-U`) and
server event loop.
