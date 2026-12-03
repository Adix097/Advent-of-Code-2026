.PHONY: FORCE

FORCE:

day-%: FORCE
	@set -eu; \
	day="$@"; \
	number="$${day#day-}"; \
	case "$$number" in ''|*[!0-9]*) echo "Invalid day target: $$day (expected day-N)" >&2; exit 2 ;; esac; \
	source="$$day/solution.cpp"; \
	if [ ! -f "$$source" ]; then echo "Solution not found: $$source" >&2; exit 2; fi; \
	executable=$$(mktemp "$${TMPDIR:-/tmp}/aoc-2026.XXXXXX"); \
	trap 'rm -f "$$executable"' EXIT; \
	trap 'exit 129' HUP; \
	trap 'exit 130' INT; \
	trap 'exit 143' TERM; \
	"$${CXX:-g++}" -std=c++14 -Wall -Wextra -pedantic "$$source" -o "$$executable"; \
	cd "$$day"; \
	"$$executable"
