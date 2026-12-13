PYTHON ?= python3
JOBS ?= 6
BUILD_DIR ?= build
PREFIX ?= /usr/local

.DEFAULT_GOAL := build
.PHONY: build options install check smoke test

# In a combined invocation these checks consume the output of build.
smoke test: | $(filter build,$(MAKECMDGOALS))

build: options
	$(PYTHON) tools/build/build_compiler.py "$(BUILD_DIR)" "$(JOBS)"

options:
	mkdir -p -- "$(BUILD_DIR)"
	$(CC) -std=c11 -O2 -Wall -Wextra $(CPPFLAGS) $(CFLAGS) -I src/include/host tools/options/ccm1q-options.c $(LDFLAGS) -o "$(BUILD_DIR)/ccm1q-options" $(LDLIBS)

install: build
	install -d -- "$(DESTDIR)$(PREFIX)/bin"
	@set -eu; \
	  directory="$(DESTDIR)$(PREFIX)/bin"; \
	  for program in ccm1q ccm1q-options; do \
	    staging=$$(mktemp --tmpdir="$$directory" ".$$program.XXXXXXXX"); \
	    trap 'rm -f -- "$$staging"' EXIT; \
	    install -m 755 -- "$(BUILD_DIR)/$$program" "$$staging"; \
	    mv -fT -- "$$staging" "$$directory/$$program"; \
	  done

check:
	$(PYTHON) tools/build/compiler_sources.py

smoke: options
	$(PYTHON) tests/run.py "$(BUILD_DIR)/ccm1q"
	$(PYTHON) tests/options_generator.py "$(BUILD_DIR)/ccm1q-options" "$(BUILD_DIR)/ccm1q"

test: check smoke
