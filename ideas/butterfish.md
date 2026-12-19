# Butterfish

## What it is

A PTY wrapper adding AI shell prompts by Peter Bakkum (`bakks`), in Go;
`MIT`. Runs inside any existing terminal on Linux/macOS; active 2026.
Repo: `https://github.com/bakks/butterfish`.

Wraps `bash`/`zsh` rather than replacing the terminal emulator: offers
capital-letter AI prompt detection, autosuggest, and Goal Mode agent
commands with configurable providers. Evidence level: starter note from
CSV and known design (check against source before acting).

## Ideas worth taking

- **Composable PTY wrapper outside the terminal emulator** — adopt as
  architectural boundary: AI assistance (if desired) stays completely
  outside `tam-last`, working identically in `tam-last`, `tmux`, or a
  text VT.
- **Embedding AI prompts/API keys inside `tam-last`** — reject.

## Things to avoid

- Coupling terminal binaries to cloud LLM providers or API keys.

## Where to look

`https://github.com/bakks/butterfish`.
