#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
"""Remove an AI tool's footer from an issue, a pull request description, a comment or a review.

    python3 tools/ci/remove_tool_footers.py     # in tool-footers.yml, for the event that started it

Only lines at the very start and the very end are candidates: a footer, a hidden marker, a session
link, and the rule drawn above them. A mention inside the text is reported and left for a person,
because removing it could change what the text says. A comment that holds nothing else is deleted.

This fails only for a pull request: a run for an issue or a comment reports on the tip of develop, and a red check
there would stop a release (docs/releasing.md).
"""

from __future__ import annotations

import json
import os
import re
import subprocess
import sys
from pathlib import Path

TOOL = r"(?:claude|anthropic)"
FOOTER_LINES = [
    re.compile(rf"^(?=.*\b{TOOL}\b).*(?<![A-Za-z])(?:generated|addressed|created|written|authored|assisted|made|posted)"
               r"\s+(?:with|by|using|via)\b", re.I),
    re.compile(rf"^[\W_]*(?:co-authored-by|{TOOL}-session)\s*:.*\b{TOOL}\b", re.I),
    re.compile(rf"^<!--.*\b{TOOL}\b.*-->$", re.I),
    re.compile(r"^[\W_]*requested by\b.*\bclaude\.(?:ai|com)/", re.I),
    re.compile(r"^[\W_]*https?://(?:www\.)?claude\.(?:ai|com)/\S*$", re.I),
]
LINK_TARGET = re.compile(r"\]\([^)]*\)|https?://\S+")
RULE = re.compile(r"^\s*(?:-{3,}|\*{3,}|_{3,})\s*$")
MENTION = re.compile(rf"\b{TOOL}\b", re.I)
# A footer is short. A longer last line is a sentence that somebody meant.
LONGEST_FOOTER = 100


def is_footer(line: str) -> bool:
    line = line.strip()
    if not any(pattern.search(line) for pattern in FOOTER_LINES):
        return False
    return line.startswith("<!--") or len(LINK_TARGET.sub("", line)) <= LONGEST_FOOTER


def clean(text: str) -> str:
    """The text without the footers at its two ends; the same text when it has none."""
    lines = text.splitlines()
    start, end = 0, len(lines)

    while True:
        last = end
        while last > start and not lines[last - 1].strip():
            last -= 1
        if last == start or not is_footer(lines[last - 1]):
            break
        end = last - 1
        # The rule that sets the footer off goes with it.
        above = end
        while above > start and not lines[above - 1].strip():
            above -= 1
        if above > start and RULE.match(lines[above - 1]):
            end = above - 1

    while True:
        first = start
        while first < end and not lines[first].strip():
            first += 1
        if first == end or not is_footer(lines[first]):
            break
        start = first + 1

    if (start, end) == (0, len(lines)):
        return text
    return "\n".join(lines[start:end]).strip("\r\n")


def target(event_name: str, event: dict, repo: str) -> tuple[str, str, bool] | None:
    """The API path of the text, the method that changes it, and whether an empty one is deleted."""
    if event_name == "issues":
        return f"repos/{repo}/issues/{event['issue']['number']}", "PATCH", False
    if event_name == "issue_comment":
        return f"repos/{repo}/issues/comments/{event['comment']['id']}", "PATCH", True
    if event_name == "pull_request_review_comment":
        return f"repos/{repo}/pulls/comments/{event['comment']['id']}", "PATCH", True
    if event_name == "pull_request_review":
        number = event["pull_request"]["number"]
        return f"repos/{repo}/pulls/{number}/reviews/{event['review']['id']}", "PUT", False
    if event_name == "pull_request":
        return f"repos/{repo}/pulls/{event['pull_request']['number']}", "PATCH", False
    return None


def api(path: str, method: str = "GET", body: str | None = None) -> dict:
    command = ["gh", "api", "-X", method, path]
    data = None
    if body is not None:
        command += ["--input", "-"]
        data = json.dumps({"body": body})
    result = subprocess.run(command, input=data, capture_output=True, text=True, check=False)
    if result.returncode != 0:
        raise RuntimeError(f"{method} {path}: {result.stderr.strip()}")
    return json.loads(result.stdout) if result.stdout.strip() else {}


def handle(event_name: str, event: dict, repo: str, call=api) -> list[str]:
    """Clean what the event is about. Returns what a person still has to look at."""
    place = target(event_name, event, repo)
    if place is None:
        return [f"no text to read for the event '{event_name}'"]
    path, method, delete_when_empty = place

    # Read it again: the text in the event is the one it had when the run was queued.
    text = call(path).get("body") or ""
    cleaned = clean(text)
    if cleaned != text:
        if cleaned.strip() or event_name in ("issues", "pull_request"):
            call(path, method, cleaned)
            print(f"removed a tool's footer from {path}")
        elif delete_when_empty:
            call(path, "DELETE")
            print(f"deleted {path}: it held only a tool's footer")
        else:
            call(path, method, "Footer removed.")
            print(f"replaced {path}: it held only a tool's footer")
    if MENTION.search(cleaned):
        return [f"{path} still names an AI tool; edit it by hand"]
    return []


def main() -> int:
    event_name = os.environ["GITHUB_EVENT_NAME"]
    event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text(encoding="utf-8"))
    try:
        problems = handle(event_name, event, os.environ["GITHUB_REPOSITORY"])
    except RuntimeError as problem:
        problems = [str(problem)]
    description = event_name == "pull_request"
    for problem in problems:
        print(f"::{'error' if description else 'warning'} title=Tool attribution::{problem}")
    return 1 if problems and description else 0


if __name__ == "__main__":
    sys.exit(main())
