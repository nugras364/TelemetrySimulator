#!/usr/bin/env python3
"""Check requirement-to-test traceability using `// Verifies: FR-xxx` tags.

Fails if any MUST requirement in the SRS with status Implemented or Verified
has no matching `// Verifies: FR-xxx` comment in the test tree.
"""

from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

FR_ROW_RE = re.compile(r"^\|\s*(FR-\d{3})\s*\|.*$")
FR_ID_RE = re.compile(r"\bFR-\d{3}\b")
VERIFIES_RE = re.compile(r"//\s*Verifies:\s*(.+)")


def parse_srs(srs_path: Path) -> dict[str, tuple[str, str]]:
    """Return {fr_id: (priority, status)} from the SRS Markdown table."""
    requirements: dict[str, tuple[str, str]] = {}
    for line in srs_path.read_text(encoding="utf-8").splitlines():
        stripped = line.strip()
        if not FR_ROW_RE.match(stripped):
            continue
        cells = [cell.strip() for cell in stripped.strip("|").split("|")]
        if len(cells) < 4:
            continue
        req_id = cells[0]
        priority = cells[2].upper()
        status = cells[3]
        requirements[req_id] = (priority, status)
    return requirements


def scan_tests(tests_dir: Path) -> dict[str, set[str]]:
    """Return {fr_id: {relative_test_paths}} for all `// Verifies:` tags."""
    verified: dict[str, set[str]] = {}
    if not tests_dir.exists():
        return verified
    for path in sorted(tests_dir.rglob("*")):
        if not path.is_file() or path.suffix not in {".cpp", ".hpp"}:
            continue
        rel = path.relative_to(tests_dir.parent).as_posix() if tests_dir.parent != Path("") else path.as_posix()
        for line in path.read_text(encoding="utf-8").splitlines():
            match = VERIFIES_RE.search(line)
            if not match:
                continue
            for req_id in FR_ID_RE.findall(match.group(1)):
                verified.setdefault(req_id, set()).add(rel)
    return verified


def main() -> int:
    parser = argparse.ArgumentParser(description="Verify SRS requirement-to-test traceability.")
    parser.add_argument(
        "--srs",
        type=Path,
        default=Path("docs/requirements/software-requirements.md"),
        help="Path to the SRS markdown file.",
    )
    parser.add_argument(
        "--tests",
        type=Path,
        default=Path("tests"),
        help="Directory containing test source files.",
    )
    parser.add_argument(
        "--require-srs",
        action="store_true",
        help="Fail instead of warning when the SRS file does not exist.",
    )
    args = parser.parse_args()

    if not args.srs.exists():
        if args.require_srs:
            print(f"ERROR: SRS file not found: {args.srs}", file=sys.stderr)
            return 1
        print(f"WARN: SRS file not found ({args.srs}); skipping traceability check.")
        return 0

    requirements = parse_srs(args.srs)
    verified = scan_tests(args.tests)

    must_reqs = {rid: status for rid, (prio, status) in requirements.items() if prio == "MUST"}
    active_must = {rid: status for rid, status in must_reqs.items() if status in {"Implemented", "Verified"}}
    covered = sorted(rid for rid in active_must if rid in verified)
    missing = sorted(rid for rid in active_must if rid not in verified)

    print(
        f"Traceability: {len(must_reqs)} MUST requirement(s), "
        f"{len(active_must)} Implemented/Verified, {len(covered)} tagged in tests."
    )
    if missing:
        print("ERROR: MUST requirements marked Implemented/Verified without `// Verifies:` tags:", file=sys.stderr)
        for rid in missing:
            print(f"  - {rid} (status: {active_must[rid]})", file=sys.stderr)
        return 1

    print("Traceability check passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
