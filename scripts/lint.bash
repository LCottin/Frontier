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
run-clang-tidy-18 "${TIDY_ARGS[@]}" '(dev|integration)/.*\.cpp$'
