#!/usr/bin/env python3
"""Lightweight lint checks for the Obsidian vault.

Checks:
- broken wikilinks to vault notes/files
- missing YAML frontmatter on markdown notes (except generated/index dirs)
- duplicate wikilink entries within 01 Maps/*.md

Exit code 1 if any issues are found.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

VAULT = Path(__file__).resolve().parent.parent
SKIP_DIRS = {".git", ".obsidian", ".claude", ".serena", ".trash"}
SKIP_FILES = {"INDEX.md"}
FM_RE = re.compile(r"^---\r?\n.*?\r?\n---\r?\n?", re.DOTALL)
WIKILINK_RE = re.compile(r"\[\[([^\]|#]+)(?:#[^\]|]+)?(?:\|[^\]]+)?\]\]")
FENCE_RE = re.compile(r"^```.*?^```", re.MULTILINE | re.DOTALL)
CODESPAN_RE = re.compile(r"`[^`\n]+`")


def link_text(text: str) -> str:
    """Strip code fences and inline code spans so examples aren't treated as links."""
    return CODESPAN_RE.sub("", FENCE_RE.sub("", text))


def iter_notes():
    for p in sorted(VAULT.rglob("*.md")):
        rel = p.relative_to(VAULT).as_posix()
        if rel in SKIP_FILES:
            continue
        if any(rel == d or rel.startswith(d + "/") for d in SKIP_DIRS):
            continue
        yield p, rel


def build_file_index():
    files = []
    for p in VAULT.rglob("*"):
        if not p.is_file():
            continue
        rel = p.relative_to(VAULT).as_posix()
        if any(rel == d or rel.startswith(d + "/") for d in SKIP_DIRS):
            continue
        files.append(rel)
    by_lower = {f.lower() for f in files}
    by_name = {}
    for f in files:
        by_name.setdefault(Path(f).name.lower(), []).append(f)
    by_stem = {}
    for f in files:
        if f.lower().endswith(".md"):
            by_stem.setdefault(Path(f).stem.lower(), []).append(f)
    return by_lower, by_name, by_stem


def resolve_target(target: str, by_lower, by_name, by_stem) -> bool:
    t = target.strip().replace("\\", "/")
    if not t:
        return True
    # ignore obvious external/template placeholders
    if t.startswith("http://") or t.startswith("https://"):
        return True
    candidates = [t, t + ".md"] if not Path(t).suffix else [t]
    for c in candidates:
        if c.lower() in by_lower or (VAULT / c).exists():
            return True
    name = Path(t).name.lower()
    if name in by_name or (name + ".md") in by_name:
        return True
    stem = Path(t).stem.lower()
    if stem in by_stem:
        return True
    return False


def main() -> int:
    by_lower, by_name, by_stem = build_file_index()
    broken = []
    missing_fm = []
    duplicate_map_links = []

    for p, rel in iter_notes():
        text = p.read_text(encoding="utf-8", errors="replace")
        if not FM_RE.match(text):
            missing_fm.append(rel)
        links_body = link_text(text)
        for m in WIKILINK_RE.finditer(links_body):
            target = m.group(1).strip()
            # skip shell false positives / code-like tokens
            if not target or target.startswith("!") or "$" in target or target.startswith("-") or "EUID" in target:
                continue
            if not resolve_target(target, by_lower, by_name, by_stem):
                broken.append((rel, target))

        if rel.startswith("01 Maps/") and rel.endswith(".md"):
            seen = {}
            for m in WIKILINK_RE.finditer(links_body):
                target = m.group(1).strip()
                if not target:
                    continue
                key = target.lower()
                seen.setdefault(key, 0)
                seen[key] += 1
            for target, count in seen.items():
                if count > 1:
                    duplicate_map_links.append((rel, target, count))

    if broken:
        print("BROKEN_WIKILINKS")
        for src, target in broken:
            print(f"- {src} -> {target}")
    if missing_fm:
        print("MISSING_FRONTMATTER")
        for rel in missing_fm:
            print(f"- {rel}")
    if duplicate_map_links:
        print("DUPLICATE_MAP_LINKS")
        for rel, target, count in duplicate_map_links:
            print(f"- {rel} -> {target} ({count}x)")

    total = len(broken) + len(missing_fm) + len(duplicate_map_links)
    if total:
        print(f"kb-lint: FAIL ({len(broken)} broken links, {len(missing_fm)} missing frontmatter, {len(duplicate_map_links)} duplicate map links)")
        return 1
    print("kb-lint: OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
