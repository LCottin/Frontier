#!/usr/bin/env bash

set -euo pipefail
cd "$(dirname "$0")/.."

BUILD_DIR="${BUILD_DIR:-build/lint}"
FIX=0
[[ "${1:-}" == "--fix" ]] && FIX=1

if ! command -v clang-tidy-18 >/dev/null || ! command -v run-clang-tidy-18 >/dev/null; then
  echo "Missing clang-tidy 18 - install it with: make install_dependencies" >&2
  exit 1
fi

if [[ ! -f "$BUILD_DIR/compile_commands.json" ]]; then
  echo "Missing $BUILD_DIR/compile_commands.json - run: cmake --preset lint" >&2
  exit 1
fi

TIDY_ARGS=(-p "$BUILD_DIR" -quiet
  -extra-arg=-Wno-unknown-warning-option
  -extra-arg=-Wno-unknown-pragmas)
[[ $FIX -eq 1 ]] && TIDY_ARGS+=(-fix)

# The regex only matches project files present in compile_commands.json.
OUTPUT_FILE="$(mktemp)"
trap 'rm -f "$OUTPUT_FILE"' EXIT

if run-clang-tidy-18 "${TIDY_ARGS[@]}" '(dev|integration)/.*\.cpp$' >"$OUTPUT_FILE" 2>&1; then
  exit 0
fi

if ! awk '
  /^.*:[0-9]+:[0-9]+: (fatal )?error:/ {
    show = 1
    found = 1
    print
    next
  }
  show && /^.*:[0-9]+:[0-9]+: warning:/ {
    show = 0
    next
  }
  show && (/^[0-9]+ warnings? generated\.?$/ || /^clang-tidy-[0-9]+ /) {
    show = 0
    next
  }
  show { print }
  END { if (!found) exit 1 }
' "$OUTPUT_FILE" >&2; then
  echo "clang-tidy failed without source diagnostics; full runner output follows:" >&2
  cat "$OUTPUT_FILE" >&2
fi

exit 1
