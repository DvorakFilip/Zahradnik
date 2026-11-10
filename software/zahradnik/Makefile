
PORT := /dev/ttyACM0
FQBN := esp32:esp32:esp32c6

# Firmware version = number of commits in the repo (override with make FW_VERSION=...)
FW_VERSION ?= $(shell git rev-list --count HEAD)

# Optional note compiled into the firmware, taken from the NOTE environment variable
# (the GitHub Action sets it from a repo variable). Without it zahradnik.ino uses "DEFAULT_NOTE".
# $(value NOTE) and the shell's $$NOTE take the text as is (plain $(NOTE) would let make run
# $(...) inside it). The single quotes keep a note with spaces in one compiler argument,
# so the compiler gets -DNOTE="<note>".
export NOTE
NOTE_FLAG := $(if $(value NOTE), '-DNOTE=\"$$NOTE\"')
VERSION_FLAGS := --build-property "compiler.cpp.extra_flags=-DFW_VERSION=$(FW_VERSION)$(NOTE_FLAG)"

all: compile upload monitor

compile: check-version
	arduino-cli compile . --fqbn "$(FQBN)" $(VERSION_FLAGS)

compile-profile: check-version
	arduino-cli compile . --fqbn "$(FQBN)" $(VERSION_FLAGS) --dump-profile

upload:
	arduino-cli upload . --port "$(PORT)" --fqbn "$(FQBN)"

monitor:
	arduino-cli monitor --port "$(PORT)" --config 115200

# Release build for the GitHub Action (not meant to be run locally):
# builds build/zahradnik.bin and build/manifest.json for the update server.
# Uses the "main" profile from sketch.yaml, so arduino-cli installs the pinned core and libraries.
# Usage: make release FW_BASE_URL=https://example.com/firmware
release: check-version check-no-secrets check-note
	$(if $(FW_BASE_URL),,$(error FW_BASE_URL is not set))
	arduino-cli compile . --profile main --clean $(VERSION_FLAGS) --output-dir build
	cp build/zahradnik.ino.bin build/zahradnik.bin
	printf '{"version": %s, "url": "%s/zahradnik.bin"}\n' "$(FW_VERSION)" "$(FW_BASE_URL)" > build/manifest.json
	@echo "Built build/zahradnik.bin and build/manifest.json (upload the .bin first)"

# apiconfig.h is gitignored, so it's missing in CI; an empty one keeps secrets out of the
# published .bin (stations use the values saved in NVS). Refuses a non-empty one.
check-no-secrets:
	@test ! -s apiconfig.h || (echo "apiconfig.h is not empty, its values would be compiled into the release" && false)
	@touch apiconfig.h

# Quotes or backslashes in the note would break the C string literal
check-note:
	@case "$$NOTE" in *[\"\'\\]*) echo "NOTE must not contain quotes or backslashes" && false;; esac

# A shallow clone or missing git gives a wrong commit count
check-version:
	@test -n "$(FW_VERSION)" || (echo "FW_VERSION is empty (is git available?)" && false)
	@test "$$(git rev-parse --is-shallow-repository 2>/dev/null)" != "true" || (echo "Shallow git clone, commit count would be wrong" && false)

.PHONY: all compile upload monitor release check-version check-no-secrets check-note
