#!/usr/bin/env python3
"""Generate the Checks scalar in .clang-tidy from the JSON check manifest."""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MANIFEST = ROOT / "scripts" / "clang-tidy-checks.json"
CONFIG = ROOT / ".clang-tidy"
CHECK_PATTERN = re.compile(r"[a-z0-9-]+(?:\.[A-Za-z0-9.*-]+)?")
CHECK_CATEGORIES = {
    "bugprone",
    "clang-analyzer",
    "cppcoreguidelines",
    "misc",
    "modernize",
    "performance",
    "readability",
}
CHECKS_BLOCK = re.compile(
    r"(?:^# Check list generated from scripts/clang-tidy-checks\.(?:txt|json)\.\n)*"
    r"^Checks: >.*?(?=\n\n)",
    re.MULTILINE | re.DOTALL,
)


def load_manifest() -> tuple[bool, list[str]]:
    manifest = json.loads(MANIFEST.read_text())
    if not isinstance(manifest, dict):
        raise ValueError("The manifest root must be a JSON object.")

    if set(manifest) != {"schema_version", "disable_default_checks", "checks"}:
        raise ValueError(
            "The manifest must contain exactly schema_version, "
            "disable_default_checks, and checks.")

    if type(manifest["schema_version"]) is not int or manifest["schema_version"] != 1:
        raise ValueError(f"Unsupported manifest schema_version: {manifest['schema_version']!r}")

    if not isinstance(manifest["disable_default_checks"], bool):
        raise ValueError("disable_default_checks must be a boolean.")

    if not isinstance(manifest["checks"], list) or not manifest["checks"]:
        raise ValueError("checks must be a non-empty array.")

    check_names: list[str] = []
    for index, check in enumerate(manifest["checks"]):
        location = f"{MANIFEST}: checks[{index}]"

        if not isinstance(check, dict) or set(check) != {"name", "category", "purpose"}:
            raise ValueError(f"{location} must contain exactly name, category, and purpose.")

        name     = check["name"]
        category = check["category"]
        purpose  = check["purpose"]

        if not isinstance(name, str) or CHECK_PATTERN.fullmatch(name) is None:
            raise ValueError(f"{location}.name must be a clang-tidy check name.")

        if not isinstance(category, str) or category not in CHECK_CATEGORIES:
            raise ValueError(f"{location}.category is not a supported check category.")

        if not name.startswith(f"{category}-"):
            raise ValueError(f"{location}.name must start with {category}-.")

        if not isinstance(purpose, str) or not purpose.strip():
            raise ValueError(f"{location}.purpose must be a non-empty string.")

        if name in check_names:
            raise ValueError(f"{location}: duplicate check name {name!r}.")

        check_names.append(name)

    return manifest["disable_default_checks"], check_names


def render_block(disable_default_checks: bool, checks: list[str]) -> str:
    entries = (["-*"] if disable_default_checks else []) + checks
    lines = [
        "# Check list generated from scripts/clang-tidy-checks.json.",
        "Checks: >",
        *[f"  {check}," for check in entries[:-1]],
        f"  {entries[-1]}",
    ]
    return "\n".join(lines)


def main() -> int:
    try:
        disable_default_checks, checks = load_manifest()
    except (OSError, ValueError, json.JSONDecodeError) as error:
        print(error, file=sys.stderr)
        return 1

    config = CONFIG.read_text()
    updated, replacements = CHECKS_BLOCK.subn(
        render_block(disable_default_checks, checks),
        config,
        count=1,
    )
    if replacements != 1:
        print(f"Expected exactly one Checks block in {CONFIG}", file=sys.stderr)
        return 1

    if updated != config:
        CONFIG.write_text(updated)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
