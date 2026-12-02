#!/usr/bin/env python3
"""Validate the small requirements -> design -> code -> test trace chain."""

import argparse
import csv
import re
import sys
from pathlib import Path

REQUIRED_COLUMNS = [
    "requirement_id",
    "level",
    "parent_ref",
    "statement",
    "design_ref",
    "code_ref",
    "test_ref",
]
REQ_RE = re.compile(r"^(HLR|LLR)-[A-Z0-9]+-\d{3}$")
TEST_RE = re.compile(r"\bTEST-[A-Z0-9]+-\d{3}\b")
TEST_FILE_SUFFIXES = {".c", ".h", ".py"}


def split_refs(value):
    return [item.strip() for item in value.split(";") if item.strip()]


def cell(row, key):
    return (row.get(key) or "").strip()


def scan_test_markers(test_root):
    markers = {}
    for path in sorted(test_root.rglob("*")):
        if not path.is_file() or path.suffix not in TEST_FILE_SUFFIXES:
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        for match in TEST_RE.finditer(text):
            markers.setdefault(match.group(0), []).append(path)
    return markers


def validate_file_refs(root, refs, row_id, column, errors):
    if not refs:
        errors.append(f"{row_id}: {column} is empty")
        return
    for ref in refs:
        candidate = (root / ref).resolve()
        try:
            candidate.relative_to(root)
        except ValueError:
            errors.append(f"{row_id}: {column} escapes project root: {ref}")
            continue
        if not candidate.is_file():
            errors.append(f"{row_id}: missing {column} file: {ref}")


def validate(csv_path, test_root, project_root):
    errors = []
    rows = []

    if not csv_path.is_file():
        return [f"traceability CSV not found: {csv_path}"], [], {}
    if not test_root.is_dir():
        return [f"test directory not found: {test_root}"], [], {}

    with csv_path.open("r", encoding="utf-8", newline="") as handle:
        reader = csv.DictReader(handle)
        if reader.fieldnames != REQUIRED_COLUMNS:
            errors.append(
                "traceability header mismatch: "
                f"expected {REQUIRED_COLUMNS}, got {reader.fieldnames}"
            )
            return errors, [], {}
        for line_number, row in enumerate(reader, start=2):
            row["_line"] = line_number
            rows.append(row)

    seen = set()
    hlrs = set()
    referenced_tests = set()
    markers = scan_test_markers(test_root)

    for row in rows:
        row_id = cell(row, "requirement_id")
        level = cell(row, "level")
        parent = cell(row, "parent_ref")
        statement = cell(row, "statement")

        if not REQ_RE.match(row_id):
            errors.append(f"line {row['_line']}: invalid requirement id: {row_id!r}")
        if row_id in seen:
            errors.append(f"{row_id}: duplicate requirement id")
        seen.add(row_id)

        if level == "HLR":
            hlrs.add(row_id)
            if parent:
                errors.append(f"{row_id}: HLR must not have a parent")
        elif level == "LLR":
            if not parent:
                errors.append(f"{row_id}: LLR requires parent_ref")
        else:
            errors.append(f"{row_id}: level must be HLR or LLR")

        if "shall" not in statement.lower():
            errors.append(f"{row_id}: statement must use testable 'shall' wording")

        validate_file_refs(
            project_root,
            split_refs(cell(row, "design_ref")),
            row_id,
            "design_ref",
            errors,
        )
        validate_file_refs(
            project_root,
            split_refs(cell(row, "code_ref")),
            row_id,
            "code_ref",
            errors,
        )

        tests = split_refs(cell(row, "test_ref"))
        if not tests:
            errors.append(f"{row_id}: no test reference")
        for test_id in tests:
            referenced_tests.add(test_id)
            if not TEST_RE.match(test_id):
                errors.append(f"{row_id}: invalid test id: {test_id}")
            elif test_id not in markers:
                errors.append(f"{row_id}: test marker not found: {test_id}")

    for row in rows:
        if cell(row, "level") == "LLR":
            parent = cell(row, "parent_ref")
            if parent and parent not in hlrs:
                errors.append(f"{cell(row, 'requirement_id')}: parent is not a known HLR: {parent}")

    for test_id, paths in sorted(markers.items()):
        if test_id not in referenced_tests:
            locations = ", ".join(str(path.relative_to(test_root)) for path in paths)
            errors.append(f"untraced test marker {test_id} in {locations}")

    return errors, rows, markers


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("csv", help="traceability CSV, relative to the project root unless absolute")
    parser.add_argument("tests", help="test source directory, relative to the project root unless absolute")
    args = parser.parse_args(argv)

    project_root = Path(__file__).resolve().parents[1]
    csv_path = Path(args.csv)
    test_root = Path(args.tests)
    if not csv_path.is_absolute():
        csv_path = project_root / csv_path
    if not test_root.is_absolute():
        test_root = project_root / test_root

    errors, rows, markers = validate(csv_path.resolve(), test_root.resolve(), project_root)
    if errors:
        for error in errors:
            print(f"trace_check: ERROR: {error}", file=sys.stderr)
        return 1

    print(f"trace_check: OK ({len(rows)} requirements, {len(markers)} test markers)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
