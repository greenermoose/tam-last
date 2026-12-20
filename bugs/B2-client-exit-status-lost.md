# B2: tam-last --client sometimes exits 0 when its program failed

- **Status:** Fix available
- **Severity:** medium (a script that runs a command through
  `tam-last --client -e` can see success when the command failed)
- **Affected versions:** since the server/client mode (the 50 ms reap
  wait dates from `b6f618f`, 0.0.4); seen on 0.3.5 to 0.3.7
- **Fixed in:** 0.3.20
- **Reported:** 2026-11-30, Claude Opus 5.5
- **Found by:** the libtam 0.20.7 consumer upgrade (libtam work/W36):
  `make test`'s headless check failed once in a full rebuild run.
  Earlier the same failure on a libtam 0.18.1 build had been read as a
  libtam difference; it is this race. Not caused by libtam.

## What happens

`tests/headless.sh` runs two clients on one server at once. One runs
`sh -c '...; sleep 0.5; exit 0'` and the other `sh -c '...; sleep 0.5;
exit 7'`. Now and then the second client exits 0:

    headless: client exit status: FAILED (got '0', want 7)

Idle, 6 runs out of 6 pass. With four busy CPU loops running, 3 runs
out of 12 fail (2026-11-30, on `dev` at `e2b5675`, libtam 0.20.7).

## What should happen

`tam-last --client -e CMD` exits with CMD's status (128+N for signal N),
however busy the machine is and whatever other windows do. If the
status really cannot be known, it exits non-zero rather than 0.

## Steps to reproduce

1. `make` in tam-last, with a tam-pane build at `../tam-pane/build`.
2. Start some CPU load, for example four `sh -c 'while :; do :; done'`
   loops under `timeout 120`.
3. Run `sh tests/headless.sh build/tam-last ../tam-pane/build/tam-pane`
   a dozen times and count `client exit status: FAILED`.

## Cause

There are two parts, both in `src/main.c` and `src/ipc.c`.

1. **The server gives up on the child too soon.** In the server loop's
   "Finalize and remove any finished or closed sessions"
   (`src/main.c`, about line 2322):
   - When a session's pty reaches EOF and `reap_session` (waitpid
     WNOHANG) has not collected the child, the loop waits at most 50 ms
     for any byte on the SIGCHLD pipe and tries once more.
   - Then it calls `session_destroy` even if the child was never
     reaped. `session_destroy` sends `a->exit_status` to the client,
     and that is still 0 from `calloc`. It also sends SIGHUP to the
     process group.
   - The child closes its pty side before it becomes a zombie. Under
     load that gap can exceed 50 ms.
   - A SIGCHLD from another session's child (here the other client's
     `exit 0`) also ends the wait at once without reaping this child.
2. **The client takes a lost status as success.** `tl_ipc_client_run`
   (`src/ipc.c`, about line 512) returns 0 when the exit frame cannot
   be read, so a server that dies or closes early looks like success
   too.

**Correction, 2026-12-20.** The 50 ms was never really waited. The
child's own SIGCHLD interrupts the `poll`, which returns -1 (EINTR), and
the code took anything but a positive result for a timeout. Probes on
Void glibc and musl showed the wait ending after 11 to 35 microseconds
with no status in every failure. The exit frame always arrived, so
part 2 did not cause them. Windows started without `--client` use the
same loop and also returned 0.

## Proposed fix

1. Do not finalize a session until its child is reaped.
   - After pty EOF, keep the session as "closing, waiting for the
     child". Reap it in the normal SIGCHLD handling at line 2240,
     which runs for every session.
   - Destroy the session and send the exit frame only once
     `child_done` is set.
   - Bound the wait: after about 2 s, SIGHUP the process group; after
     another 2 s, SIGKILL it. Report 128+signal, which `reap_session`
     already computes.
   - Simpler with libtam 0.18.1 or later: watch each session's child
     with `tam_loop_add_child` / a pidfd, so its exit is its own event
     and is not shared through one pipe.
2. Start `exit_status` at a value that means "unknown" (for example
   -1). Send 255, or 128+SIGHUP when tam-last sent that signal, if the
   child really could not be collected. Never send 0 by default.
3. In the client, return a non-zero status (for example 255, with a
   message on stderr) when the exit frame is missing or cannot be
   decoded.
4. Make `tests/headless.sh` reliable instead of lucky. Run the
   two-client check several times, or add a unit test that kills the
   pty early and delays the child's exit, and expect the exact status.

## Fix and verification

0.3.20, without the timers proposed above:

- A session ends when SIGCHLD lets the server collect its program, not
  when the pty ends. A program that closes its terminal and keeps running
  keeps its window until it exits or the window is closed.
- Closing the window, or stopping the server, while the program runs
  reports 129 (128 + SIGHUP).
- A client that gets no exit status prints an error and returns 255.

`tests/headless.sh` runs a program that closes its terminal 0.3 s before
`exit 7`, and stops the server under a running client. 0.3.19 returns 0
for both, every time. `tests/test_ipc.c` drops the connection before the
exit frame.

Repeated headless checks, 30 idle and 30 beside 16 busy loops, on
2026-12-20. Runs with a wrong status:

- 0.3.19: Void glibc 3 and 4, Void musl 4 and 5.
- 0.3.20: none on Void glibc, Void musl or Arch.

Still to do: check it in the build Fred runs.
