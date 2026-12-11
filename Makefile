PYTHON ?= python3
JOBS ?= 6
BUILD_DIR ?= .work/ccm1q-named-build

.DEFAULT_GOAL := build
.PHONY: build check smoke test

# In a combined invocation these checks consume the output of build.
smoke test: | $(filter build,$(MAKECMDGOALS))

build:
	$(PYTHON) analysis/ccm1q-linux-sources-v1/named_build.py "$(BUILD_DIR)" "$(JOBS)"

check:
	mkdir -p .work
	$(PYTHON) tools/audit/check_pairs.py --strict
	$(PYTHON) tools/audit/check_pairs_selftest.py
	$(PYTHON) tools/audit/prototype_check.py --selftest
	$(PYTHON) tools/audit/prototype_check.py --strict

smoke:
	$(PYTHON) tools/compiler_smoke.py "$(BUILD_DIR)/ccm1q-named"

test:
	CCM1Q_BUILD_DIR="$(BUILD_DIR)" $(PYTHON) tools/test_inverse_suite.py
