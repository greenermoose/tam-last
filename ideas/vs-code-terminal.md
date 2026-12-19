# VS Code integrated terminal

## What it is

Microsoft's editor-embedded terminal inside Code-OSS/VS Code, in
TypeScript (`xterm.js` + `node-pty`); `MIT` (Code-OSS). Electron
cross-platform; active Dec 2026.
Repo: `https://github.com/microsoft/vscode`.

Features mature shell integration (command decorations, cwd tracking,
navigation), profiles, headless serialize reconnect, and an extension
API. Evidence level: starter note from CSV and known design (check
against source before acting).

## Ideas worth taking

- **Shell-integration UX (OSC 133 command decorations, jump-to-prompt,
  exit status, OSC 7 cwd)** — consider (same low-cost OSC 133 pattern
  as `contour.md`, `lume.md`, `otty.md`).
- **Headless serialize/reconnect for surviving window reloads** —
  consider conceptually alongside `shpool.md` and `vt100-rust.md`.
- **Electron / `node-pty` / extension host** — reject.

## Things to avoid

- Electron memory weight and coupling terminal state to an IDE plugin
  runtime.

## Where to look

`https://github.com/microsoft/vscode`; terminal shell-integration docs
(OSC 133 / 633).
