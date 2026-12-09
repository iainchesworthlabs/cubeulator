# SPDX-FileCopyrightText: 2026 Iain Chesworth
# SPDX-License-Identifier: GPL-3.0-or-later
"""Tests of the wiring of the site publication: tools/docs/site_paths.json, publish-site.yml, docs.yml and release.yml.

Run with: python3 -m unittest discover -s tools/tests -v

The work itself (plan, build and guard) is scripts/publish_site.py of icl-common-infra, tested there. What breaks here is the
glue: the `paths:` of the push trigger drifting from the list, the guard not being waited for, or the release not moving `site`.
They read the files as text, so they need no YAML library and no network.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
WORKFLOWS = ROOT / ".github" / "workflows"
PATHS = json.loads((ROOT / "tools" / "docs" / "site_paths.json").read_text(encoding="utf-8"))["paths"]


def read(name: str) -> str:
    return (WORKFLOWS / name).read_text(encoding="utf-8")


def job(text: str, name: str) -> str:
    """The text of the top-level job `name`, up to the next job."""
    match = re.search(rf"(?ms)^  {re.escape(name)}:\n(.*?)(?=^  [A-Za-z0-9_-]+:\n|\Z)", text)
    if match is None:
        raise AssertionError(f"no job {name}")
    return match.group(1)


def quoted_items_under(text: str, key: str, after: str) -> list[str]:
    """The items of the list that follows `key:` after the first line that holds `after`."""
    lines = text.splitlines()
    start = next(n for n, line in enumerate(lines) if after in line)
    for index in range(start, len(lines)):
        if lines[index].strip() == f"{key}:":
            indent = len(lines[index]) - len(lines[index].lstrip())
            items = []
            for line in lines[index + 1 :]:
                match = re.match(r"^(\s*)- (.*?)\s*$", line)
                if not match or len(match.group(1)) <= indent:
                    break
                items.append(match.group(2).strip("\"'"))
            return items
    raise AssertionError(f"no list {key}")


class SitePaths(unittest.TestCase):
    def test_the_list_is_well_formed(self) -> None:
        self.assertTrue(PATHS)
        self.assertEqual(len(PATHS), len(set(PATHS)))
        for pattern in PATHS:
            self.assertFalse(pattern.startswith("/"), pattern)
            self.assertNotIn("\\", pattern)

    def test_the_push_trigger_of_publish_site_is_the_list(self) -> None:
        text = read("publish-site.yml")
        self.assertEqual(quoted_items_under(text, "paths", "  push:"), PATHS)

    def test_the_app_and_its_inputs_are_not_site_paths(self) -> None:
        for forbidden in ("docs/design", "src/", "CMakeLists.txt", ".github/workflows", "CHANGELOG", "vcpkg.json", "packaging/"):
            for pattern in PATHS:
                self.assertFalse(pattern.startswith(forbidden), f"{pattern} would publish {forbidden}")

    def test_every_pattern_names_something_in_the_repository(self) -> None:
        for pattern in PATHS:
            fixed = pattern.split("*")[0].rstrip("/")
            if fixed:
                self.assertTrue((ROOT / fixed).exists() or "*" in pattern, pattern)

    def test_the_changed_code_action_counts_these_files_as_documentation(self) -> None:
        action = (ROOT / ".github" / "actions" / "changed-code" / "action.yml").read_text(encoding="utf-8")
        for name in ("tools/docs/*", "tools/ci/check_site_*.py", "tools/tests/test_check_site.py", "tools/tests/test_publish_site.py"):
            self.assertIn(name, action)


class PublishSite(unittest.TestCase):
    def setUp(self) -> None:
        self.text = read("publish-site.yml")

    def test_it_runs_on_develop_and_by_hand_never_on_a_pull_request(self) -> None:
        self.assertRegex(self.text, r"(?m)^  push:\n    branches: \[develop\]\n")
        self.assertRegex(self.text, r"(?m)^  workflow_dispatch:")
        triggers = self.text.split("\njobs:")[0].split("\non:")[1]
        self.assertNotIn("pull_request", re.sub(r"(?m)^\s*#.*$", "", triggers))

    def test_publishes_go_one_at_a_time_and_a_waiting_one_is_kept(self) -> None:
        self.assertRegex(self.text, r"(?m)^concurrency:\n  group: publish-site\n  cancel-in-progress: false$")

    def test_it_calls_the_shared_workflow_and_passes_the_bot_secrets(self) -> None:
        body = job(self.text, "publish")
        self.assertRegex(body, r"uses: iainchesworthlabs/icl-common-infra/\.github/workflows/publish-site\.yml@[0-9a-f]{40}")
        self.assertIn("RELEASE_BOT_APP_ID: ${{ secrets.RELEASE_BOT_APP_ID }}", body)
        self.assertIn("RELEASE_BOT_PRIVATE_KEY: ${{ secrets.RELEASE_BOT_PRIVATE_KEY }}", body)
        self.assertRegex(self.text, r"(?m)^permissions: \{\}$")


class Guard(unittest.TestCase):
    def setUp(self) -> None:
        self.text = read("docs.yml")

    def test_the_guard_is_the_shared_one(self) -> None:
        self.assertRegex(job(self.text, "guard"), r"uses: iainchesworthlabs/icl-common-infra/\.github/workflows/site-guard\.yml@[0-9a-f]{40}")

    def test_nothing_is_built_for_a_push_that_fails_the_guard(self) -> None:
        self.assertIn("needs: guard", job(self.text, "web"))

    def test_the_deploy_waits_for_the_guard_and_runs_only_for_a_push_to_site(self) -> None:
        deploy = job(self.text, "deploy")
        self.assertIn("needs: [assemble, guard]", deploy)
        self.assertIn("needs.guard.result == 'success'", deploy)
        self.assertIn("needs.assemble.result == 'success'", deploy)
        self.assertIn("github.event_name == 'push'", deploy)
        self.assertIn("production-ref: refs/heads/site", deploy)

    def test_the_workflow_runs_for_a_push_to_site_and_no_other_branch(self) -> None:
        self.assertRegex(self.text, r"(?m)^  push:\n    branches: \[site\]\n")


class Release(unittest.TestCase):
    def test_the_release_moves_the_site_branch_once_it_is_published(self) -> None:
        text = read("release.yml")
        site = job(text, "site")
        self.assertIn("needs: [publish]", site)
        self.assertIn("needs.publish.result == 'success'", site)
        self.assertIn("github.ref_type == 'tag'", site)
        self.assertRegex(site, r"uses: iainchesworthlabs/icl-common-infra/\.github/workflows/site-move\.yml@[0-9a-f]{40}")
        self.assertRegex(site, r"(?m)^    permissions: \{\}$")
        self.assertIn("RELEASE_BOT_PRIVATE_KEY: ${{ secrets.RELEASE_BOT_PRIVATE_KEY }}", site)


class OnePin(unittest.TestCase):
    def test_the_three_shared_workflows_are_pinned_to_the_same_commit(self) -> None:
        pins = set()
        for name, workflow in (("publish-site.yml", "publish-site"), ("docs.yml", "site-guard"), ("release.yml", "site-move")):
            match = re.search(rf"workflows/{workflow}\.yml@([0-9a-f]{{40}})", read(name))
            self.assertIsNotNone(match, name)
            pins.add(match.group(1))
        self.assertEqual(len(pins), 1, pins)


if __name__ == "__main__":
    unittest.main()
