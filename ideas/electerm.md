# electerm

## What it is

An Electron terminal plus SSH/SFTP/FTP/Telnet/serial/RDP/VNC/Spice
client by ZHAO Xudong, in JavaScript; `MIT`. Cross-platform Electron;
active Dec 2026.
Repo: `https://github.com/electerm/electerm`.

Pairs terminal and SFTP side-by-side with bookmarks, tunnels, jump
hosts, and Zmodem/Trzsz. Evidence level: starter note from CSV and
known design.

## Ideas worth taking

- **Bookmarked multi-protocol targets** — reject for `tam-last`; use
  dedicated CLI tools (`ssh`, `sftp`, `tio`) and `tam-dock` Quick
  Launch.

## Things to avoid

- Electron multi-protocol kitchen-sink scope.

## Where to look

`https://github.com/electerm/electerm`.
