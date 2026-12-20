# tam-last: the Tamlinux terminal. Plain Make; no other build system.
#
#   make            build build/tam-last
#   make test       unit tests, then the headless check (needs tam-pane)
#   make sanitize   build in build/sanitize with ASan and UBSan, run the tests
#   make install    install to PREFIX (default $HOME/.local)
#   make uninstall  remove what install put there
#   make clean      remove build/
#
# The only dependencies are the C library and libtam, linked statically
# from LIBTAM_PREFIX (see arch/dependencies.md). No pkg-config, no
# wayland-scanner: the Wayland code is our own.

LUA ?= lua
TIMING ?= 1
export TIMING

MAKE_TIMER  := $(if $(wildcard $(CURDIR)/tools/make-timer.lua),$(LUA) $(CURDIR)/tools/make-timer.lua,)
RUN_SESSION  = $(if $(MAKE_TIMER),$(MAKE_TIMER) session,)
RUN_STAGE    = $(if $(MAKE_TIMER),$(MAKE_TIMER) run,sh -c 'shift; exec "$$@"' _)

PREFIX ?= $(HOME)/.local
BINDIR ?= $(PREFIX)/bin
DATADIR ?= $(PREFIX)/share
TERMINFODIR ?= $(DATADIR)/terminfo
TIC ?= tic
LIBTAM_PREFIX ?= $(HOME)/.local
# A tam-pane build for the headless check; skipped when it is missing.
TAM_PANE ?= ../tam-pane/build/tam-pane

# Where objects and binaries go; make sanitize uses build/sanitize.
B ?= build

VERSION := $(shell tr -d '[:space:]' < VERSION)

CFLAGS ?= -O2 -g
override CFLAGS += -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wvla \
	-D_XOPEN_SOURCE=700 -DTL_VERSION='"$(VERSION)"' \
	-Iinclude -I$(LIBTAM_PREFIX)/include \
	-ffile-prefix-map=$(CURDIR)=. -MMD -MP
LIBTAM := $(LIBTAM_PREFIX)/lib/libtam.a
LIBTAM_KEYMAP := $(LIBTAM_PREFIX)/lib/libtam-keymap.a
LDLIBS = $(LIBTAM_KEYMAP) $(LIBTAM) -lm

# Compiled-in keyboard layouts (us first so 'include us' resolves) and compose.
LAYOUT_SRCS = layouts/us.layout layouts/us-intl.layout layouts/dvorak.layout \
	layouts/colemak.layout layouts/uk.layout layouts/de.layout \
	layouts/fr.layout
COMPOSE_SRC = layouts/compose

# Everything but main.c, so the unit tests can link it.
CORE_SRCS = src/wl/conn.c src/wl/proto.c src/window.c src/shm.c \
	src/font/ttf.c src/font/raster.c src/font/box.c src/font/symbols.c \
	src/font/font.c \
	src/config.c src/vt.c src/osc.c src/term.c src/select.c src/search.c \
	src/url.c src/action.c src/ipc.c src/render.c \
	src/keys/keymap.c src/keys/compose.c src/keys/encode.c \
	src/keys/trace.c src/pty.c
CORE_OBJS = $(patsubst src/%.c,$(B)/%.o,$(CORE_SRCS)) $(B)/keys/layouts_gen.o
TESTS = $(B)/tests/test_wire $(B)/tests/test_vt $(B)/tests/test_ttf \
	$(B)/tests/test_keys $(B)/tests/test_render $(B)/tests/test_config \
	$(B)/tests/test_modes $(B)/tests/test_ipc \
	$(B)/tests/test_session_keys

all:
	+@$(RUN_SESSION) "tam-last: all" $(MAKE) --no-print-directory _all

_all:
	@$(RUN_STAGE) "Build tam-last" $(MAKE) --no-print-directory $(B)/tam-last
	@$(RUN_STAGE) "Compile terminfo" $(MAKE) --no-print-directory $(B)/terminfo/t/tam-last

$(B)/terminfo/t/tam-last: terminfo/tam-last.ti
	@mkdir -p $(B)/terminfo
	$(TIC) -x -o $(B)/terminfo terminfo/tam-last.ti

$(B)/gen-layouts: tools/gen-layouts.c include/tam-last/evdev.h include/tam-last/keys.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ tools/gen-layouts.c

$(B)/layouts_gen.c: $(B)/gen-layouts $(LAYOUT_SRCS) $(COMPOSE_SRC)
	$(B)/gen-layouts -o $@ -c $(COMPOSE_SRC) $(LAYOUT_SRCS)

$(B)/keys/layouts_gen.o: $(B)/layouts_gen.c include/tam-last/keys.h include/tam-last/evdev.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

$(B)/tam-last: $(B)/main.o $(CORE_OBJS) $(LIBTAM_KEYMAP) $(LIBTAM)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(B)/main.o $(CORE_OBJS) $(LDLIBS)

$(B)/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

# main.c, term.c, and render.c report the version, so rebuild them when VERSION changes.
$(B)/main.o $(B)/term.o $(B)/render.o: VERSION

$(B)/tests/test_session_keys: src/main.c VERSION

$(B)/tests/test_%: tests/test_%.c $(CORE_OBJS) $(LIBTAM_KEYMAP) $(LIBTAM) tests/check.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -Itests $(LDFLAGS) -o $@ $< $(CORE_OBJS) $(LDLIBS)

test:
	+@$(RUN_SESSION) "tam-last: test" $(MAKE) --no-print-directory _test

_test:
	@$(RUN_STAGE) "Build tam-last" $(MAKE) --no-print-directory $(B)/tam-last
	@$(RUN_STAGE) "Compile terminfo" $(MAKE) --no-print-directory $(B)/terminfo/t/tam-last
	@$(RUN_STAGE) "Build unit tests" $(MAKE) --no-print-directory $(TESTS)
	@$(RUN_STAGE) "Unit tests" sh -c 'for t in $(TESTS); do "$$t" "$(B)/tests" || exit 1; done'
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
	@$(RUN_STAGE) "Build tam-last" $(MAKE) --no-print-directory $(B)/tam-last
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
