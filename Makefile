PYTHON ?= python3
JOBS ?= 6
BUILD_DIR ?= .work/ccm1q-named-build
PREFIX ?= /usr/local

.DEFAULT_GOAL := build
.PHONY: build install check smoke test

# In a combined invocation these checks consume the output of build.
smoke test: | $(filter build,$(MAKECMDGOALS))

build:
	$(PYTHON) tools/build/build_compiler.py "$(BUILD_DIR)" "$(JOBS)"

install: build
	install -d -- "$(DESTDIR)$(PREFIX)/bin"
	@set -eu; \
	  directory="$(DESTDIR)$(PREFIX)/bin"; \
	  staging=$$(mktemp --tmpdir="$$directory" .ccm1q.XXXXXXXX); \
	  trap 'rm -f -- "$$staging"' EXIT; \
	  install -m 755 -- "$(BUILD_DIR)/ccm1q-named" "$$staging"; \
	  mv -fT -- "$$staging" "$$directory/ccm1q"

check:
	$(PYTHON) tools/compiler_sources.py


smoke:
	$(PYTHON) tools/compiler_test.py "$(BUILD_DIR)/ccm1q-named"

test: check smoke
