# inshellisense

## What it is

Microsoft's PTY autocomplete runtime using Fig completion specs (600+
tools), in TypeScript/Node.js; `MIT`. Runs inside any existing terminal
cross-platform; active again 2026.
Repo: `https://github.com/microsoft/inshellisense`.

Provides IDE-style dropdown completions across shells without replacing
the terminal emulator. Evidence level: starter note from CSV and known
design (check against source before acting).

## Ideas worth taking

- **Reusable declarative completion-spec format** — minor note for
  shells/`tam` completion tooling (outside `tam-last`).
- **Node.js PTY wrapper** — reject for `tam-last` and heavy compared
  to `lig` (Rust) or native shell completions.

## Things to avoid

- Requiring a Node.js runtime just for interactive CLI tab-completion.

## Where to look

`https://github.com/microsoft/inshellisense`.
