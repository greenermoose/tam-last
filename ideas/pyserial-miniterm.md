# pySerial miniterm

## What it is

The simple console serial terminal bundled with `pySerial` by Chris
Liechti, in Python; `BSD-3-Clause`. Text console serial / network-serial;
stable/dormant (`pySerial` 3.5, 2020).
Repo: `https://github.com/pyserial/pyserial`.

Supports RFC2217 and `socket://` URL-addressable serial ports while
inheriting the host VT. Evidence level: starter note from CSV and known
design.

## Ideas worth taking

- **URL-addressable serial/network transports** — reject for `tam-last`
  and avoid the Python runtime (`tio` replaces `miniterm` in C + Lua).

## Things to avoid

- Python dependencies for basic serial console tools.

## Where to look

`https://github.com/pyserial/pyserial`.
