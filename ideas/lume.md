# Lume

## What it is

A local-first Warp alternative by `hugomyb`, in Rust + Tauri 2 +
SolidJS + TypeScript (`xterm.js`); `MIT`. Linux Wayland + X11 (via
WebKitGTK), cross-platform; new in 2026 (v1.5.1, 2026-10-06).
Repo: `https://github.com/hugomyb/Lume`.

Uses OSC 133 to draw command blocks with copy/rerun/exit badges, offers
BYOK/local AI, workspaces, and single-use E2E-encrypted QR pairing for
phone/browser remote control with no account or telemetry. Evidence
level: researched from upstream docs and web sources (2026-12-19); not
read from source.

## Ideas worth taking

- **Standards-based OSC 133 command metadata (exit badges, copy last
  command/output, rerun)** — consider (post-1.0, lightweight version
  matching `contour.md`). No WebView needed to jump between prompts,
  show exit status, or copy the previous command's output.
- **No account / no telemetry local-first posture** — adopt (already
  core to Tamlinux).
- **QR-paired local web server with optional tunnel, inline AI, and
  Tauri/WebKitGTK UI** — reject for `tam-last`.

## Tamlinux note

Shows strong user demand for exit-code badges and copy-last-output on
top of OSC 133 — achievable in `tam-last` in a couple hundred lines of
C without WebKitGTK.

## Things to avoid

- Tauri + WebKitGTK + SolidJS + `xterm.js` stack: far heavier RAM and
  startup footprint than a native C terminal, especially on old hardware.
- Built-in remote web servers and AI clients inside the terminal binary.

## Where to look

`https://github.com/hugomyb/Lume`; README and OSC 133 block parsing.
