# tam-last: the Tamlinux terminal. Plain Make; no other build system.
#
#   make            build build/tam-last
#   make test       unit tests, then the headless check (needs tam-pane)
#   make sanitize   build in build/sanitize with ASan and UBSan, run the tests
#   make install    install to PREFIX (default $HOME/.local)
#   make uninstall  remove what install put there
#   make clean      remove build/
#
# The only dependencies are the C library, libtam and tam-atom, the last two
# linked statically from LIBTAM_PREFIX and ATOM_PREFIX (see
# arch/dependencies.md). No pkg-config, no wayland-scanner: the Wayland code
# is our own, in libtam (messages) and tam-atom (windows).

LUA ?= lua5.5
TIMING ?= 1
export TIMING

# The timer needs Lua 5.5 with the bit and ffi modules that tam-moon installs.
# Without them, or with "make MAKE_TIMER=", the same stages run without
# progress lines, times, stall checks or the block on sudo and pkexec in tests.
ifneq ($(origin MAKE_TIMER),command line)
MAKE_TIMER  := $(LUA) $(CURDIR)/tools/make-timer.lua
ifneq ($(shell TAM_MAKE_STAGE_WAIT_FILE= $(MAKE_TIMER) wait true >/dev/null 2>&1 && echo yes),yes)
MAKE_TIMER  :=
ifeq ($(MAKELEVEL),0)
$(warning no timing, stall checks or root block: $(LUA) cannot load bit and ffi; install tam-moon)
endif
endif
endif
RUN_SESSION  = $(if $(MAKE_TIMER),$(MAKE_TIMER) session,sh -c 'shift; exec "$$@"' _)
RUN_STAGE    = $(if $(MAKE_TIMER),$(MAKE_TIMER) run,sh -c 'shift; exec "$$@"' _)
RUN_EACH     = $(if $(MAKE_TIMER),$(MAKE_TIMER) each,sh -c 'shift; for c; do sh -c "$$c" || exit 1; done' _)
# Build stages use every CPU, or share the jobs of an outer "make -j".
JOBS        ?= $(shell nproc)
PAR          = $(if $(findstring jobserver,$(MAKEFLAGS)),,-j$(JOBS))

PREFIX ?= $(HOME)/.local
BINDIR ?= $(PREFIX)/bin
DATADIR ?= $(PREFIX)/share
TERMINFODIR ?= $(DATADIR)/terminfo
TIC ?= tic
LIBTAM_PREFIX ?= $(HOME)/.local
ATOM_PREFIX ?= $(HOME)/.local
# A tam-pane build for the headless check; skipped when it is missing.
TAM_PANE ?= ../tam-pane/build/tam-pane

# Where objects and binaries go; make sanitize uses build/sanitize.
B ?= build

VERSION := $(shell tr -d '[:space:]' < VERSION)

CFLAGS ?= -O2 -g
override CFLAGS += -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wvla \
	-D_XOPEN_SOURCE=700 -DTL_VERSION='"$(VERSION)"' \
	-Iinclude -I$(ATOM_PREFIX)/include -I$(LIBTAM_PREFIX)/include \
	-ffile-prefix-map=$(CURDIR)=. -MMD -MP
LIBTAM := $(LIBTAM_PREFIX)/lib/libtam.a
LIBTAM_KEYMAP := $(LIBTAM_PREFIX)/lib/libtam-keymap.a
# The terminal itself (parser, grid, fonts, keys, pty, drawing).
LIBTAM_VTE := $(LIBTAM_PREFIX)/lib/libtam-vte.a
# Windows, input and the clipboard. Its widgets are not linked in.
LIBATOM := $(ATOM_PREFIX)/lib/libatom.a
LIBS = $(LIBATOM) $(LIBTAM_VTE) $(LIBTAM_KEYMAP) $(LIBTAM)
LDLIBS = $(LIBS) -lm

# Everything but main.c, so the unit tests can link it.
CORE_SRCS = src/config.c src/action.c src/ipc.c
CORE_OBJS = $(patsubst src/%.c,$(B)/%.o,$(CORE_SRCS))
TESTS = $(B)/tests/test_config $(B)/tests/test_modes \
	$(B)/tests/test_ipc $(B)/tests/test_session_keys

all:
	+@$(RUN_SESSION) "tam-last: all" $(MAKE) --no-print-directory _all

_all:
	@$(RUN_STAGE) "Build tam-last" $(MAKE) $(PAR) --no-print-directory $(B)/tam-last
	@$(RUN_STAGE) "Compile terminfo" $(MAKE) --no-print-directory $(B)/terminfo/t/tam-last

$(B)/terminfo/t/tam-last: terminfo/tam-last.ti
	@mkdir -p $(B)/terminfo
	$(TIC) -x -o $(B)/terminfo terminfo/tam-last.ti

$(B)/tam-last: $(B)/main.o $(CORE_OBJS) $(LIBS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(B)/main.o $(CORE_OBJS) $(LDLIBS)

$(B)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

# main.c reports the version, so rebuild it when VERSION changes.
$(B)/main.o: VERSION

$(B)/tests/test_session_keys: src/main.c VERSION

$(B)/tests/test_%: tests/test_%.c $(CORE_OBJS) $(LIBS) tests/check.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -Itests $(LDFLAGS) -o $@ $< $(CORE_OBJS) $(LDLIBS)

test:
	+@$(RUN_SESSION) "tam-last: test" $(MAKE) --no-print-directory _test

_test:
	@$(RUN_STAGE) "Build tam-last" $(MAKE) $(PAR) --no-print-directory $(B)/tam-last
	@$(RUN_STAGE) "Compile terminfo" $(MAKE) --no-print-directory $(B)/terminfo/t/tam-last
	@$(RUN_STAGE) "Build unit tests" $(MAKE) $(PAR) --no-print-directory $(TESTS)
	@$(RUN_EACH) "Unit tests" $(foreach t,$(TESTS),"$(t) $(B)/tests")
	@$(RUN_STAGE) "Version and terminfo check" sh -c '\
		test "$$($(B)/tam-last --version)" = "tam-last $(VERSION)" || \
			{ echo "version: FAILED (binary does not say $(VERSION))"; exit 1; }; \
		echo "version: tam-last $(VERSION): ok"; \
		TERMINFO=$(B)/terminfo infocmp -x tam-last >/dev/null && \
			TERMINFO=$(B)/terminfo infocmp -x tam-last-direct >/dev/null || \
			{ echo "terminfo: FAILED"; exit 1; }; \
		echo "terminfo: tam-last, tam-last-direct: ok"'
	@$(RUN_STAGE) "Headless compositor check" sh tests/headless.sh $(B)/tam-last $(TAM_PANE)

sanitize:
	+@$(RUN_SESSION) "tam-last: sanitize" $(MAKE) --no-print-directory _sanitize

_sanitize:
	+@$(MAKE) --no-print-directory B=build/sanitize \
		CFLAGS='-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all' \
		_test

install:
	+@$(RUN_SESSION) "tam-last: install" $(MAKE) --no-print-directory _install

_install:
	@$(RUN_STAGE) "Build tam-last" $(MAKE) $(PAR) --no-print-directory $(B)/tam-last
	@$(RUN_STAGE) "Install tam-last" sh -c '\
		install -Dm755 "$(B)/tam-last" "$(DESTDIR)$(BINDIR)/tam-last" && \
		ln -sf tam-last "$(DESTDIR)$(BINDIR)/tam-last-client" && \
		mkdir -p "$(DESTDIR)$(TERMINFODIR)" && \
		"$(TIC)" -x -o "$(DESTDIR)$(TERMINFODIR)" terminfo/tam-last.ti'

uninstall:
	+@$(RUN_SESSION) "tam-last: uninstall" $(MAKE) --no-print-directory _uninstall

_uninstall:
	@$(RUN_STAGE) "Uninstall tam-last" rm -f $(DESTDIR)$(BINDIR)/tam-last \
		$(DESTDIR)$(BINDIR)/tam-last-client \
		$(DESTDIR)$(TERMINFODIR)/t/tam-last \
		$(DESTDIR)$(TERMINFODIR)/t/tam-last-direct

clean:
	+@$(RUN_SESSION) "tam-last: clean" $(MAKE) --no-print-directory _clean

_clean:
	@$(RUN_STAGE) "Remove build output" rm -rf build

.PHONY: all _all test _test sanitize _sanitize install _install uninstall _uninstall clean _clean

-include $(shell find $(B) -name '*.d' 2>/dev/null)
