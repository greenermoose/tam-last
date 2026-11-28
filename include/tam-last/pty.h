/* The pseudo-terminal pair and the program running on it. */
#ifndef TL_PTY_H
#define TL_PTY_H

#include <stdbool.h>
#include <stddef.h>
#include <sys/types.h>

struct tl_pty {
	int master;
	pid_t pid;
	/* Bytes waiting to be written to the program (keys, replies). */
	char *out;
	size_t out_len, out_cap;
};

/* Start argv (NULL: shell_override, else $SHELL, else /bin/sh) on a new pty
 * of the given size, optionally chdir'ing into cwd in the child.
 * term_name overrides $TERM when non-NULL and non-empty; otherwise tam-last
 * is used when its terminfo entry is installed, falling back to xterm-256color.
 * Never mutates the parent process's environment or cwd.
 * Returns 0, or -1 with a message in err. */
int tl_pty_spawn_in(struct tl_pty *p, char *const argv[], const char *term_name,
	const char *cwd, const char *shell_override, int cols, int rows,
	int width, int height, char *err, size_t errlen);
int tl_pty_spawn(struct tl_pty *p, char *const argv[], const char *term_name,
	int cols, int rows, int width, int height, char *err, size_t errlen);
void tl_pty_resize(struct tl_pty *p, int cols, int rows, int width,
	int height);
/* Queue bytes for the program; returns -1 when the queue is full (1 MiB). */
int tl_pty_queue(struct tl_pty *p, const void *data, size_t len);
/* Write what is queued without blocking: 0 done, 1 more left, -1 error. */
int tl_pty_flush(struct tl_pty *p);
void tl_pty_close(struct tl_pty *p);

/* Read and sanitize <proc_root>/<pid>/comm (proc_root NULL uses "/proc").
 * Strips control characters and NUL-terminates within cap. Returns 0 or -1. */
int tl_pty_read_proc_comm(pid_t pid, const char *proc_root, char *out,
	size_t cap);

/* Read and sanitize <proc_root>/<pid>/cwd symlink target (proc_root NULL uses "/proc").
 * Strips control characters and NUL-terminates within cap. Returns 0 or -1. */
int tl_pty_read_proc_cwd(pid_t pid, const char *proc_root, char *out,
	size_t cap);

/* Foreground process group id for p->master, or -1 if unavailable. */
pid_t tl_pty_fg_pgrp(const struct tl_pty *p);

/* True when p->master has a foreground process group distinct from p->pid.
 * Writes sanitized process name (or "running command") into comm_out if non-NULL. */
bool tl_pty_has_fg_child(const struct tl_pty *p, char *comm_out,
	size_t comm_cap);

/* Format a length-bounded, control-char-sanitized fallback window title:
 * "<comm> - tam-last", else "<short-cwd> - tam-last", else "tam-last". */
void tl_title_format_fallback(const char *comm, const char *cwd,
	char *out, size_t cap);

#endif
