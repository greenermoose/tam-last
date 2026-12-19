# Shell In A Box

## What it is

A self-contained C web-terminal daemon by Markus Gutschke
(`shellinabox` org), with its own HTTP/TLS server and JS VT100/AJAX
frontend; `GPL-2.0-only` with linking exception (per package metadata).
Web browser; stale/historical (v2.21, 2019 still packaged).
Repo: `https://github.com/shellinabox/shellinabox`.

Supports `LOGIN`/`SSH`/command services, PAM, and TLS. Evidence level:
starter note from CSV and known design (check against source before
acting).

## Ideas worth taking

- **Proof that a tiny C web-terminal daemon needs minimal deps** —
  reject. Historical note only; `ttyd` is the maintained modern
  replacement.

## Things to avoid

- Deploying stale, unmaintained TLS/HTTP/PAM C daemons (audit burden
  and CVE risk).

## Where to look

`https://github.com/shellinabox/shellinabox`.
