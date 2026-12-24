# CI & dependencies

## Workflows

| Workflow | Purpose | Blocking? | In the merge queue? |
| --- | --- | --- | --- |
| `ci.yml` | `clang-format`, `clang-tidy` and the `platform-isolation` check; build + test matrix (Linux/macOS/Windows, release only), system tests (Linux, under Xvfb), Android build (Qt/QML app, release only), Web build (the same app as WebAssembly, release only), iOS build-only (release only), coverage gate; a wall-time performance leg that only a manual run can name | Yes on `main`; on `develop` as each check goes green | Yes, the required legs only |
| `fuzz.yml` | The mutation runs of the fuzz harnesses ([Fuzz tests](testing.md#fuzz-tests)): 60 seconds each on a push to `develop`, 10 minutes each every night with the corpus carried on in the Actions cache. The replay of the seeds and regressions is not here: ctest runs it, and the `clang-tidy` leg of `ci.yml` runs it on every pull request. A night that fails before any harness ran (a download, a package, the build) opens the `nightly-analysis` issue too, and says so rather than that a harness crashed | No | No |
| `release.yml` | On a version tag on a commit of `develop`: builds the desktop packages (an installer for Windows, a disk image for macOS, a `.deb` and an `.rpm` for Linux), the web build's zip and the iPhone app (to TestFlight), makes the SBOMs, and hands the packages to the shared `release-publish.yml` of `icl-common-infra`, which writes `SHA512SUMS`, signs with the organisation's GPG key, attests, reads the attestations back, and creates the GitHub Release with notes rendered from `CHANGELOG.md` ([Cutting a release](releasing.md)); a final release then fast-forwards `main` with the release bot. The Windows files are test-signed when the variable `SIGN_WINDOWS` is `test`. Run by hand it is a rehearsal: it builds everything and publishes nothing. A PR that changes it, `tag-release.yml`, `packaging/check-package.sh` or `tools/release/` runs only the release tools' self-test | N/A (tags and manual runs) | No |
| `nightly.yml` | Every evening (UTC), against the tip of `develop`: the whole of `ci.yml` with every leg including `perf` and `web-perf`, read job by job; the library under ASan + UBSan and under TSan; the Qt app under ASan + UBSan; clang-tidy over `src/app`. Opens one `nightly` issue when something that gates is red, closes it when a night is green ([Nightly](#nightly)) | No (an issue, never a check) | No |
| `spike-sweep.yml` | Mondays: a `spike/*` branch whose tip is 30 days old is tagged `archive/spike-<name>` and deleted ([Investigations](investigations/README.md)). Run by hand it is a dry run unless `dry_run` is unticked | N/A (schedule and manual runs) | No |
| `tag-release.yml` | Run by hand on `develop` (*Tag a release*, with the version): checks that the version, the changelog and the tag agree (`tools/release/check_release.py --tag`), refuses a tag that exists, and creates `v<version>` on the tip of `develop` with the release bot's token, so that the tag starts `release.yml` (a tag made with the workflow's own token would not) | N/A (manual runs) | No |
| `codeql.yml` | Static analysis (C++) | Yes on `main`; on `develop` once green | Yes |
| `dependency-review.yml` | Fails on a moderate+ vulnerability newly introduced in a PR | Yes | Yes |
| `osv-scanner.yml` | Scans `vcpkg.json` against the OSV database | No (visible only) | No |
| `zizmor.yml` | Lints the workflow YAML itself | No (visible only) | No |
| `scorecard.yml` | OpenSSF Scorecard supply-chain health score. Publishes only from a run on `main` (push, weekly, or a branch-protection change), so the README badge reads "invalid repo path" until the first release has merged ([Cutting a release](releasing.md#preparing-the-release), step 10) | No (badge/score) | No |
| `docs.yml` | The company site's pages of Cubeulator, <https://iainchesworthlabs.com/cubeulator/> ([The Cubeulator pages](#the-cubeulator-pages)). A pull request builds the pages with `--strict` and puts a preview at `_preview/cubeulator/pr-<n>/`, removed when the pull request closes. A push to the branch `site` builds the pages, takes the web app (built with `.github/actions/web-build`, the same action `ci.yml`'s Web leg uses, only when something it is built from changed) and publishes both: the app under `/cubeulator/app/` | N/A (pull requests and pushes to `site`) | No |
| `publish-site.yml` | A push to `develop` that changes a page or another site file (or by hand): lists what would change, then pushes one commit of site files only to the branch `site`, which starts the publication of `docs.yml` ([Publishing the site between releases](#publishing-the-site-between-releases)). It is the shared workflow of the same name in `icl-common-infra` | N/A (pushes to `develop` that change site files, and manual runs) | No |
| `dependabot-auto-merge.yml` | Enables auto-merge on Dependabot's minor/patch PRs for GitHub Actions and pip | No (acts on Dependabot PRs only) | No |
| `tool-footers.yml` | Takes an AI tool's footer off an issue, a comment, a review or an edited pull request description, which `Policy` does not see ([Policy](#policy)). A mention elsewhere in an issue or a comment is a warning; in a description it fails the run | No | No |
| `cache-hygiene.yml` | Prunes the Actions cache quota: closed PRs' and deleted branches' entries, superseded vcpkg and Qt generations ([below](#the-vcpkg-binary-cache)) | No (acts on the cache only) | No |

See [Branch protection and the merge queue](branch-protection.md) for which
checks are required on `develop` and `main`, how the queue is configured, and
the `merge_group` rule a workflow has to follow to be part of it.

### CI Status

`ci.yml` ends in one job, `CI Status`, that collects the others (`needs:` lists the
clang-format, platform-isolation, site, clang-tidy, plan, build, Android, web, web test,
iOS, system test and coverage jobs). It uses the shared `ci-status` action: it fails when a
collected job failed or was cancelled, and when a job the plan asked for was skipped,
because a check that silently did not run is a failure of the gate. Which jobs the plan
asks for is the `expected` map in the job: the mobile, web and system jobs skip as a
whole on a documentation-only change and on a merge-queue entry, and platform-isolation
and site skip on a queue entry. Add a job to `ci.yml` by adding it to `needs:`, and to `expected`
if it can skip.

This is the check that branch protection and the merge queue will name, instead of each
leg. A manual dispatch renames its jobs and runs only the legs it names, so it has no
`CI Status`. The two performance jobs run on a dispatch alone and are not collected.

### Policy

The `Policy` job in `ci.yml` calls the shared `policy.yml` of icl-common-infra on pull requests and merge-queue
entries, drafts included. One run does what three small workflows used to do between them
(branch name, changelog fragment, vcpkg baseline), and more: the branch name, commit and pull request
text, the text of committed files, the preprocessor check (`tools/preprocessor-baseline.json` and
`tools/preprocessor-allowlist.txt`), action pinning, the changelog fragment, the vcpkg baseline in the fork, and REUSE
once there is a `REUSE.toml`. `CI Status` collects it. The prefixes this project adds to the standard's
(`spike/`) are in `.github/branch-prefixes.txt`, which the check and the `branch-names` ruleset both read; the shared
scripts at the pinned commit have to be new enough to read it (infra v0.1.18).

The three workflows were removed once the rulesets stopped requiring `Validate gitflow branch name`, because a
required check whose workflow is gone never reports and blocks every pull request. Unlike the old changelog check,
which was advisory, the fragment check inside `Policy` blocks, as `CI Status` does.

`Policy` reads a description as it was at the last push, and never reads an issue or a comment. `tool-footers.yml` runs
`tools/ci/remove_tool_footers.py` on those. It removes footer lines at the start and the end of the text, deletes a
comment that held nothing else, and does not touch a mention inside the text. A run for an issue or a comment
always passes, because it reports on the tip of `develop`, where a red check would stop a release.

### CodeQL

`codeql.yml` builds the library, the Qt app and their tests on Linux; CodeQL reads only what that build compiles, so
code for the other platforms is not analysed. It configures the build with `CMAKE_CXX_SCAN_FOR_MODULES=OFF`: with the
scan on, CMake compiles with GCC's `-fmodules-ts`, and CodeQL's extractor skips every file compiled with it, so the
run passes having read none of the C++. The `CodeQL scanned N out of M C++ files` line in the analysis step's log says
how much it read. Only a run on `develop` or `main` prints it; a pull request's run also reports alerts on changed
lines alone.

### Documentation-only changes

A draft pull request, and a pull request (or merge-queue entry) whose every
changed file is documentation, build and test nothing. `plan` runs
`.github/actions/changed-code`, which outputs `code=false` for a draft pull
request, and otherwise diffs the merge commit against its first parent (a queue
entry against its `base_sha`) and outputs `code=false` when each changed file is
under `docs/` (except `docs/design/`, which the icon rasterising, the packaging
and the translation tests read), `changelog.d/`, `.github/ISSUE_TEMPLATE/`, is
`.github/PULL_REQUEST_TEMPLATE.md`, `.github/CODEOWNERS`, `mkdocs.yml`, a
root-level `*.md` or `LICENSE*`, or one of the company site's files: `tools/docs/`
(the theme, the hooks and the kit copy), `tools/ci/check_site_*.py`,
`tools/tests/test_check_site.py`, `.github/workflows/docs.yml` and
`.github/workflows/publish-site.yml`, which the Site job runs and nothing builds. Anything else, an empty or failed diff, and
every event that is not a pull request or queue entry (a push, a manual run, a
schedule), is `code=true`.

**Drafts.** A draft runs the planner and the static checks (`Policy`,
`clang-format`, `platform-isolation`, `Site`, the dependency diff), and its build, test and analysis jobs report success in seconds without a
step. `ci.yml` and `codeql.yml` list `ready_for_review` among the pull request
types, so marking the pull request ready starts the full gate on the same
commit. A draft cannot be queued, and the queue runs the required legs on its own
merge commit whatever the pull request showed. Open a pull request as a draft
while the work moves, and mark it ready when it is complete and
`tools/ci/precheck.py` is clean.

What `code=false` does (for a draft as for a documentation change), and why it is built this way:

- **The required checks still report.** A job skipped by `if:` reports under
  the raw text of its `name:` expression, not under the name it would have had,
  so a required check skipped that way is never reported and the pull request
  waits for it for ever (`workflow-level paths:` filters have the same
  fault). So `clang-tidy`, the three build legs, `Coverage (Linux, GCC)` and
  CodeQL's `Analyze (C++)` are not skipped: they run, say "Nothing to build or
  test (documentation only)" and skip every other step, and finish in seconds
  as successes. The build legs are given an Ubuntu runner for it, not a macOS
  or Windows one.
- **The rest skips whole.** Android, iOS, Web, Web tests and the Linux system
  tests are not required, so they are skipped by `if:`. If one is ever made a
  required check it needs the same treatment as the legs above first.
- **Still runs on documentation:** `clang-format`, `platform-isolation`,
  `Policy`, `Site`, `Scan dependency diff`, Zizmor and OSV-Scanner.

### Running some legs by hand

A push or pull request always runs every leg of `ci.yml` (a queue entry runs
only the legs `develop` requires). A manual
dispatch can name just the ones it needs, which matters because the whole
matrix is hours of hosted runners and the pool is shared:

```sh
gh workflow run ci.yml --ref <branch> -f legs=macos
gh workflow run ci.yml --ref <branch> -f legs=clang-format,linux
```

`legs` is a comma-separated list (no spaces) of `clang-format`,
`platform-isolation`, `clang-tidy`, `linux`, `macos`, `windows`, `coverage`,
`system`, `android`, `ios`, `web`, `web-test`, `perf`, `web-perf`, or `all` (the
default, which includes neither `perf` nor `web-perf`). An unknown name fails
the run rather than running nothing. `platform-isolation` is the no-`#ifdef` check
([platform-isolation.md](platform-isolation.md)): fast, and independent of the
build legs.
`system` is the Linux job that runs the system tests under Xvfb (see
[testing.md](testing.md#system-tests)); on Windows and macOS the same suite
runs as a step of their build legs, which fails the leg.
`web-test` is the browser's tests ([testing.md](testing.md#browser-tests)): it
builds the `web-emscripten-diagnostics` app and the `web-emscripten-tests`
binaries from one vcpkg tree, runs the unit, integration and performance cases
as WebAssembly under Node with `ctest`, and then drives the app in Chromium with
Playwright (`tests/web`). It uploads the Playwright report and traces. Like
`web`, it is not a required check until it has run green on `develop`.
`web-perf` is its wall-time half: the same diagnostics build, the `perf`
Playwright project on one worker with `CUBEULATOR_WEB_PERF_TIMING=1`, and the
journeys' summaries, Chrome traces and CSVs uploaded as
`cubeulator-web-perf-reports`. It runs only when named, for the reason `perf`
does.
`perf` is the wall-time half of the performance tier: it builds only
`cube_perf_tests` on the Linux Release preset (no Qt, no app) and runs
`ctest --preset linux-gcc-perf`. It runs only when it is named - `all` leaves it
out - because a stopwatch on a shared runner is the one check that can fail
for no reason of its own; the work budgets are exact and already run in every
build leg's plain `ctest` ([testing.md](testing.md#performance-tests)).

Jobs of a dispatched run are named `dispatch - <leg>`, deliberately not the
names of the required checks: a run that skips legs would otherwise report
"skipped" (which counts as a pass) under a required check's name on the
branch's head commit.

### Self-hosted runners

The org's hosted pool (20 jobs, 5 macOS) is shared with ICL Forge, and under
load even a seconds-long required check queues for half an hour. Seven jobs can
therefore run on the organisation's self-hosted fleet instead (the
`iainchesworthlabs/ci-runners` repository builds it; the org's runner groups,
not this repo, decide who may use it):

| Job | Workflow |
| --- | --- |
| `Scan dependency diff` | `dependency-review.yml` |
| `Policy` | `ci.yml` |
| `clang-format` | `ci.yml` |
| `platform-isolation` | `ci.yml` |
| `Plan build legs` | `ci.yml` |
| `Prune Actions caches` | `cache-hygiene.yml` |

They are routed by the `CONTROL_RUNNER_JSON` repository variable, a JSON array
of runner labels. Unset, each job runs on the hosted image it names, exactly as
before.

```sh
gh variable set CONTROL_RUNNER_JSON --body '["self-hosted","Linux","X64","shared"]'   # on
gh variable delete CONTROL_RUNNER_JSON                                                # off
```

- **Deleting the variable is the kill switch.** It is read fresh on every run,
  so a dead fleet can never lock it shut. Required checks queued on a dead
  fleet do not fail on their own; delete the variable and re-run them.
- **Fork pull requests never leave the hosted pool.** The `runs-on:`
  expression pins them to the hosted image whatever the variable says, because
  fork code must not run on a runner inside the owner's network. Any job added
  to this routing must carry the whole expression, pin included.
- **Keep `shared` in the label set.** It selects the general pool (on-prem VMs,
  and AWS spot instances that start only when the on-prem pool is busy) and
  excludes the `big` runners, which another repository's heavy builds depend
  on.
- **Not routed:** the build, coverage, clang-tidy and system-test legs (cold
  vcpkg builds of ONNX Runtime and OpenCV took 87-131 minutes on hosted
  runners in July, against the fleet's 12 GB of RAM and AWS's 90-minute
  limit; ONNX Runtime has since been removed, which has not been
  re-measured), and everything macOS, iOS and Android, which the fleet cannot
  build. Moving one is a measured, separate change.
- **Local actions are referenced as `$/.github/actions/...`, not
  `./.github/actions/...`** (the vcpkg cache restore/save steps; zizmor's
  `self-repository` audit asks for it). `$/` resolves to this repository at
  the workflow's own commit, so the action does not depend on the workspace.
  It needs runner **2.336.0 or newer** and is github.com-only. Every job that
  uses it today runs on a hosted image; the fleet reported 2.337.0 on
  2026-10-13. Check the fleet's runner version before routing such a job
  there: GitHub's changelog makes 2.336.0 the minimum.
  actionlint does not parse `$/` yet (as of 1.7.12,
  [rhysd/actionlint#711](https://github.com/rhysd/actionlint/issues/711));
  nothing in this repository runs it.

## The Cubeulator pages

The public documentation of Cubeulator is served by iainchesworthlabs.com under `/cubeulator/`, built from this repository as one
MkDocs build, as the Snake, Field Test and ARINC Data Loader pages are. What is published is the part for people who use
Cubeulator; the rest of `docs/` stays in the repository, where GitHub shows it.

**What is published.** The pages (home, Features, FAQ, Privacy, Support, What's new, Accessibility, Press), the user guide
(`docs/guide/`), and the web app under `app/`. The pages are Markdown files, some with an HTML body (the home page, Features,
Press), drawn by `tools/docs/theme/marketing.html`: no script (only a JSON-LD block on the home page), no inline style and
relative links, because a preview blocks every script and serves the pages from another address. The guide is MkDocs Material
(`tools/docs/theme/main.html` adds a slim bar that takes the reader back to the pages). `exclude_docs` in `mkdocs.yml` lists
everything else in `docs/` (building, architecture, testing, this page, the plans, the design system and the rest); a new
developer page goes in that list, and a test fails until it does. `docs/privacy.md` is the page the guide and the stores link
to; `privacy/` and `support/` never move once a store listing prints them.

**The look** is the company site's shell:

- `tools/docs/site-kit/v1/` is a **pinned copy** of the company kit (`icl.css`, the header and footer, the palette checker).
  Nothing is fetched at build or run time. `tools/docs/site_shell_hook.py` lets the templates include the kit's header and footer,
  puts `data-app="cubeulator"` on any page that lacks it (the guide's) and copies `icl.css` to `assets/icl.css` of the site. To move
  to a newer kit, copy the files of its `/assets/v1/` folder over the copy, with the same layout (the checksum file is
  `kit/SHA256SUMS.txt`, the version `kit/VERSION.txt`), run `check_site_kit.py` and note the version in the pull request. The copy
  is kit 1.1.2.
- `docs/theme.css` is the Cubeulator palette: eight colour roles, light and dark, in one file. Its colours are the app's own, from
  `docs/design/tokens.json` (see the comment at the top of the file). To change a colour, change that file only.
- `docs/assets/cubeulator.css` is the layout the shell does not have, and `docs/assets/guide.css` sets Material's colours from the
  palette. They use the shell's variables and hold no colour of their own.
- `tools/docs/site_assets_hook.py` copies the app icon (three SVG files) from `docs/design/identity/` to `assets/img/` of the site, so
  the icon has one source.
- `docs/icl-app.json` is the tile manifest the company site reads to list Cubeulator on its home page, in its Games menu and in its
  footer. A change to it shows at the company site's next deploy (`icl-site`, README, "Product lists").

**The checks.** `tools/ci/check_site_kit.py` fails when a file of the kit copy differs from the kit's `SHA256SUMS.txt`, or the palette
fails the company's checker (`check-palette.mjs`, Node 20 or later: shape, and WCAG 2.2 AA contrast against the shell's neutrals).
`tools/ci/check_site_pages.py` builds the site (`mkdocs build --strict`) and fails on

- a page with no title, no canonical address or not one `h1`;
- a Cubeulator page (not the guide) with no `lang="en-AU"`, a `<script>` (except JSON-LD), a `<style>` or `style=`, anything loaded
  from another host, a link to an email address, or an `<img>` with no `width` and `height` in pixels or of another shape than its
  file (PNG and WebP are read);
- on any page, an `<img>` with no `alt` attribute (`alt=""` is for a picture that only decorates), or an alt that is a file name or
  shorter than 10 characters;
- a link to a file or an anchor that is not in the built site, or to `/cubeulator/` instead of a relative link (a link into `app/` is
  not followed: the web app is added after the build);
- a built site that lacks `privacy/`, `support/`, `guide/` or one of the other pages;
- a "What's new" page that does not name the newest release of `CHANGELOG.md` in bold (a release changes `docs/whats-new.md` as well);
- a key fingerprint on `guide/verify/` that is not the one of `docs/SECURITY.md`.

Both run in the **Site** job of `ci.yml`, which `CI Status` waits for. Their unit tests are `tools/tests/test_check_site.py`, which the
Site job runs with Node and jinja2 required (`CUBEULATOR_SITE_TESTS_STRICT=1`). To look at the site: `pip install --require-hashes -r docs/requirements.txt`,
then `mkdocs serve`. The web app is not part of that; `docs.yml` adds it.

**Pictures.** The pictures of the guide (`docs/guide/img/`) are screenshots of the app, made by its own screenshot tour with a drawn camera
frame (`python tools/docs/update_guide_screenshots.py`), so nobody is in them. To take them again, run the tour, **look at each picture**, and
update the alt text and the `width` and `height` in the markup (a unit test compares them with the files).

A change to a page needs no changelog fragment: the pages are under `docs/` and `tools/`. A change to the app does, and a release changes
`docs/whats-new.md`.

### Publishing the site

`docs.yml` builds the pages on every pull request that touches `docs/**`, `mkdocs.yml`, `tools/docs/**` or the workflow, and publishes
them with the shared `docs-deploy-aws.yml` of `icl-common-infra`:

| Event | What happens |
|---|---|
| Pull request from this repository | The pages are built (not the web app: a preview blocks every script, so it could not run) and uploaded to `https://iainchesworthlabs.com/_preview/cubeulator/pr-<n>/` through the preview role (`_preview/cubeulator/*` only). One comment on the pull request carries the address. A preview needs the secrets below; without them the step says so and is skipped. |
| Pull request closed | The preview is deleted. |
| Push to the branch `site` | The pages and the web app are built, and synced to `cubeulator/` of the bucket with `--delete`, the app under `cubeulator/app/`, and the path is invalidated, through the production role (`cubeulator/*` only). It refuses any other ref. |

A merge to `develop` does not publish by itself. The branch `site` holds the commit that the site was last built from, and two things
move it, both with the release bot's App token (a push made with `GITHUB_TOKEN` does not start workflows):

- **A release** moves `site` to the tag, once the release exists: the job `site` of `release.yml`, which is the shared `site-move.yml` of
  `icl-common-infra` ([The site](releasing.md#the-site)). A beta and a candidate move it too, so the site describes the latest release
  and the web app on it is that release's.
- **A pages-only change** goes live between releases with `publish-site.yml` ([below](#publishing-the-site-between-releases)).

Every push to `site` starts `docs.yml` and nothing else. The job `guard` checks the push first: it may change site files and nothing
else, unless it moves `site` to a release. The pages and the web app are built only when it passes.

The `site-publish-only` ruleset (`.github/rulesets/`) lets the release bot, and nothing else, create or move `site`, with no deletion and no
force push, because the company site's deploy role trusts a push to that branch. `branch-names` lets the name `site` exist.

This replaced the publication to GitHub Pages (`https://iainchesworthlabs.github.io/cubeulator/`), which went out on a push to `main`.
The setup is the owner's, once:

1. In `icl-site`, the `cubeulator` entry of `APPS` (`infra/lib/apps.ts`: slug `cubeulator`, repo `iainchesworthlabs/cubeulator`, its numeric
   repository id, the role `icl-site-deploy-cubeulator`, `publishRef: 'site'`), deployed with its `deploy-infra` workflow. The role then
   trusts a push to `site` and a pull request of this repository.
2. Customise this repository's OIDC subject claim as the other apps' are (immutable subject, keys `repo`, `context`, `event_name`):

   ```bash
   gh api -X PUT repos/iainchesworthlabs/cubeulator/actions/oidc/customization/sub \
     -F use_default=false -f 'include_claim_keys[]=repo' -f 'include_claim_keys[]=context' -f 'include_claim_keys[]=event_name'
   ```

3. Set the repository secrets `DOCS_ROLE_ARN` (the stack output `DeployRoleArnCubeulator`), `DOCS_PREVIEW_ROLE_ARN`
   (`PreviewRoleArnCubeulator`), `DOCS_BUCKET` (`BucketName`) and `DOCS_DISTRIBUTION_ID` (`DistributionId`). They are identifiers, not
   credentials; the trust policy is the protection (`icl-site`, README, "Values for the app repos").
4. Apply the rulesets in `.github/rulesets/` (`branch-names`, updated to allow `site`, and `site-publish-only`, new) with `admin/apply.sh`
   of `icl-common-infra` (`--only rulesets`, with `RELEASE_BOT_APP_ID` set). `branch-names` has to come first.
5. Create the environment `site-release` ([below](#publishing-the-site-between-releases)). Run `gh workflow run publish-site.yml --ref develop`, or move `site` with a release. If the production deploy fails, the job *Explain a failed deploy* says what to
   check.
6. Point the repository's homepage (and `homepage` in `.github/repo-settings.json`) at `https://iainchesworthlabs.com/cubeulator/`, and turn
   Pages off (`gh api -X DELETE repos/iainchesworthlabs/cubeulator/pages`). Both were done on 2026-11-22, after the first publish. Pages
   must stay off: the shared `admin/apply.sh` creates it again whenever its `pages` step runs, and it ignores `repo-settings.json`, so run
   it with `--only` and a list that leaves `pages` out (for the rulesets alone, `--only rulesets`).
7. After the first publish, the company site lists Cubeulator from its own `icl-app.json` at its next deploy (a push to `main` of `icl-site`
   that touches `site/`, `tools/` or `data/`, or **Re-run all jobs** of its latest `site-deploy` run).

#### Publishing the site between releases

A release moves `site`, so a fix to a page would wait for the next release. `publish-site.yml` puts a change that touches only site files
live without a release and without the application CI. The whole flow is the shared one of `icl-common-infra`
(`docs/using.md`, "Publishing the site between releases"), the same in every repository that has a site.

**The site paths.** `tools/docs/site_paths.json` is the one list of what the pages are made of: the top level of `docs/` (the pages, the
guide's `docs/guide/`, `docs/assets/`, `icl-app.json`, `theme.css`, `requirements.txt` and the key), `mkdocs.yml`, `tools/docs/`, and the
site's checks and their tests. `*` stays within one folder name and `**` crosses folders. The `paths:` of the push trigger in
`publish-site.yml` is the same list, and `tools/tests/test_publish_site.py` fails when the two differ. The list leaves out `docs/design/`
(the app icon is made from it, and its strings and tokens feed the app), the source, the build files, the workflows and the changelog.

**What the workflow does.** A push to `develop` that changes a site path starts it, and so does a run by hand from `develop`.

1. `plan` compares the site paths of the pushed commit with the site paths of `site` and writes the files that would change into the job
   summary (A added, M changed, D deleted). When nothing differs it says so and the run ends.
2. `release` runs in the environment `site-release`, which has no required reviewer, so it does not wait. It makes one commit
   with `scripts/publish_site.py build`: the tree of `site` with each file under a site path replaced by its
   version in the pushed commit (a site file that the pushed commit no longer has is deleted), and `site` as its only parent. Nothing else
   is touched. It pushes the commit to `site`, never forced, so the push is a fast-forward or it fails.
3. The push starts `docs.yml`, which builds and deploys.

Runs go one at a time, in the order of the pushes, and a run that is waiting is not cancelled by a later one. Each run publishes the site
files of the commit that started it. A run whose commit is already in the history of
`site` (a release was cut after it) publishes nothing. To publish the same commit again, re-run the Docs run of the push to `site`.

**A change to the pages goes up without a full CI.** A pull request that touches only pages, the guide, the theme, the site's checks or its
two workflows is a documentation change to `changed-code`: the build, test and analysis jobs report success without building, and `Site` (a
minute) is the check that matters. Merged, it starts `publish-site.yml`, and no CI runs for the push to `site`.

**What is never published this way.** The source, the build files, the workflows, the changelog and `docs/design/` reach `site` only with a
release. The web app on the site is therefore the app of the last release: `docs.yml` builds it from the tree of `site`. The web app is the
slow part of `docs.yml` (vcpkg builds OpenCV for WebAssembly), so the `web` job keys the built app in the Actions cache by the hash of
`src/`, `cmake/`, `third_party/`, `vcpkg-overlay-ports/`, `packaging/web/`, `docs/design/identity/`, `CMakeLists.txt`, `CMakePresets.json`,
`vcpkg.json` and the build action, and on a hit uses it as it is (the job summary says which). A publish of pages alone finds the app of the
release in the cache and finishes in a minute or two. A cache entry unused for seven days is evicted, and the next publish then builds the
app again, which is slow and correct. A page that depends on a change to the app goes out with the release that has the change.

**A workflow reaches `site` with a release too.** A push to `site` runs `docs.yml` as it is on `site`, so a change to `docs.yml` or to the
action `.github/actions/web-build` takes effect at the next release, not at the next publish.

**The environment `site-release`.** The workflows name it and the owner creates it, because a pull request does not change repository
settings. It has no required reviewer: what `develop` holds has been through the merge queue, so the merge is the decision and the
workflow publishes at once. This makes it:

```powershell
gh api --method PUT repos/iainchesworthlabs/cubeulator/environments/site-release
```

## Nightly

`nightly.yml` runs what is too heavy or too unstable for every pull request,
once a day, against `develop`. It reports; it blocks nothing: no ruleset names
a check from it, and it has no `merge_group` trigger.

| Job | What it runs | Counts as |
| --- | --- | --- |
| `full-ci` | Dispatches `ci.yml` on `develop` with every leg (`legs=` all of them, plus `perf` and `web-perf`, which `all` leaves out) and waits for it. The report reads the run **job by job**, because a run is "success" when a `continue-on-error` job or step failed (only Web performance is left that way; Android, iOS, Web, Web tests and the Windows and macOS system tests were until 2026-10-21, and two real faults sat red behind that for days). A "success" job that carries a failure annotation is listed as a hidden failure. | gating, except the two wall-time legs (`perf`, `web-perf`); a "success" job that carries a failure annotation is listed as a hidden failure |
| `sanitizers` | `cube::lib` and `cube::platform` (no Qt, no app) in two builds: the debug preset's own ASan + UBSan at `-O1`, and Release flags with `-fsanitize=thread` (without the `slow` corpora, which are single-threaded). No other leg runs a sanitizer build: `clang-tidy` builds one and never runs it, and the coverage leg turns them off. | gating |
| `sanitizers-app` | The same ASan + UBSan debug build with the Qt app: the controller and QML tests, then the system tests under Xvfb. Leak detection is off here (Mesa and fontconfig leak by design). | informational |
| `clang-tidy-app` | clang-tidy over `src/app`, which the `clang-tidy` leg of `ci.yml` cannot see (it configures with the app off). It does not fail: it counts distinct findings by check in the run summary and uploads the log, so a baseline and a no-new-findings ratchet can be set from real numbers. | informational |
| `report` | A table in the run summary, and one issue labelled `nightly`: opened (or commented on) when a gating job is red, commented on and closed when a night is green. | - |

*Informational* means shown, never the reason an issue is opened. Promote a job
to gating by editing the `kind` table in `ci/nightly-report.sh` once it has been
green for a while.

Running it by hand:

```sh
gh workflow run nightly.yml                                  # everything, on develop
gh workflow run nightly.yml -f jobs=sanitizers               # one job (comma-separated)
gh workflow run nightly.yml -f jobs=sanitizers -f ref=feature/x
```

A pull request that changes `nightly.yml` or `ci/nightly-*.sh` runs `sanitizers`,
`sanitizers-app` and `clang-tidy-app` on itself (not `full-ci`, which would run
all of CI a second time, nor `report`, which needs a token that can write
issues): the only way to see the workflow work before it is on `main`.

Things worth knowing:

- **A scheduled run starts from `main`.** GitHub reads the schedule from the
  default branch and checks that branch out; every checkout here names `ref:
  develop`, but the file itself has to be on `main` before the first night. Until
  the next release (or a hotfix PR to `main` that carries just this file, as
  `cache-hygiene.yml` once did) neither the schedule nor `gh workflow run` can
  find it; the scripts it runs are read from `develop`, so only the workflow
  file has to travel. The local actions (`$/.github/actions/...`) resolve at
  the workflow's own commit, so they come from `main` too.
- **Its cache is `main`'s.** A scheduled run's `ref` is `main`, so its own vcpkg
  cache reads and writes are `main`'s (see [Where an entry can be read
  from](#where-an-entry-can-be-read-from)), not `develop`'s; the dispatched CI
  run is on `develop`, and uses `develop`'s. The first night after a dependency
  change is a cold one for the `sanitizers`, `sanitizers-app` and
  `clang-tidy-app` jobs. They share the `x64-linux` triplet cache with the other
  Linux legs, so they add no cache family of their own.
- **Pool use.** `full-ci` is a waiting job plus the up-to-twelve jobs of the
  dispatched run, so the nightly's other jobs `need` it: the peak is about 14
  of the 20 hosted jobs for the first hour and a half and 3 after. It starts at
  20:41 UTC, hours before the weekly scans (03:17-03:50 Monday).
- **Timeouts and shape.** 6 h for `full-ci` (the dispatched run's own slowest
  leg is the macOS build), 4-5 h for the sanitizer jobs, one matrix entry at
  a time.

## ccache

The Linux and macOS legs of `ci.yml` compile the project's own sources through
ccache, set up by the shared `setup-ccache` action (it installs ccache if the image
lacks it, points `CMAKE_CXX_COMPILER_LAUNCHER` at it, and restores the newest cache of
the leg). A run of `develop` (a push, or a manual or scheduled run) saves the cache under
a key of its own commit; a pull request restores the newest one `develop` saved and saves
nothing, so a branch cannot plant what the next run restores. Every run writes `ccache --show-stats` to its job
summary, which is how to tell whether it is working: a leg whose "Hits" stays near zero
is not using the cache.

vcpkg's ports are not compiled through ccache; they have the binary cache below. The
Windows leg has no ccache: MSVC caches only with embedded debug information (`/Z7`,
`CMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded`), and the Windows presets use the
default, so it would be a change of the build's debug format to make. The entries are of
the family `ccache-<leg>-<OS>-<ARCH>-<sha>`, which `ci/prune-actions-cache.sh` keeps one
of per ref ([Cache hygiene](#the-vcpkg-binary-cache)).

## The vcpkg binary cache

A cold vcpkg install is the longest thing CI does: with ONNX Runtime still in
the manifest (it has since been removed, and these figures have not been
re-measured) ONNX Runtime alone was 39 minutes on the Windows leg, OpenCV 14 on
Linux, and a whole macOS or iOS configure was over an hour. With the cache
restored it is seconds (96 of 98 Linux packages came back in 19 s; a macOS
configure took 43 s instead of 67 minutes). Every job that runs vcpkg uses two
shared actions of `icl-common-infra`, pinned by commit like every other
reference: `setup-vcpkg` clones the labs' fork at the `builtin-baseline` of
`vcpkg.json`, bootstraps it, exports `VCPKG_ROOT` and restores the caches, and
`save-vcpkg-cache` is the job's last step, with `if: always()`. They wrap vcpkg's
`files` binary-cache provider (its `x-gha` provider was removed) around
`actions/cache`.

| Step | What it does |
| --- | --- |
| `setup-vcpkg` | Points `VCPKG_DEFAULT_BINARY_CACHE` and `VCPKG_DOWNLOADS` at `~/.cache/vcpkg` and fills them from the **newest** entry whose key starts `vcpkg-<OS>-<arch>-<baseline>-<hash of vcpkg.json>-<lineage>-`, then the same manifest, the same baseline and the same OS and architecture. The lineage is the `cache-key-suffix`, which is the triplet here. |
| *(build)* | vcpkg restores every archive whose ABI hash matches and builds only the rest. |
| `save-vcpkg-cache` | Runs with `if: always()`, so a red or cancelled leg keeps what it already built. Stores the directory under the key plus a hash of its file listing - **only if** this is a run of `develop` ([below](#where-an-entry-can-be-read-from)), an archive was added since the restore **and** that exact key is not already readable from this ref. |

The job summary of every leg carries one line saying which of those happened,
and the log has `vcpkg cache: restored N archive(s) from <key>` and
`vcpkg cache: N package(s); restored X, now Y; save=...`.

### One cache per triplet, not per build type

Keying by the CMake preset (Debug, Release, coverage) was tried and removed: it
stored near-identical copies of the same archives. vcpkg names an archive by an
ABI hash that already covers what actually changes the binaries - the port and
its dependencies' versions, the triplet, the compiler - and every archive holds
both the debug and the release variant of the library (`Building x64-windows-dbg`
and `-rel` happen in one pass). The project's own `CMAKE_BUILD_TYPE` and the
compiler it is built with are not in that hash: `fmt:x64-linux` has ABI
`51a55f9e...` in the Coverage (g++-16), Linux (g++-16) and clang-tidy
(clang++-23) jobs of one run. So the triplet is the whole cache identity:

| Triplet | Legs that share it |
| --- | --- |
| `x64-linux` | Linux (GCC 16), Coverage, System tests, clang-tidy, CodeQL |
| `x64-windows` | Windows (MSVC) |
| `arm64-osx` | macOS (AppleClang) |
| `arm64-ios` | iOS (also holds the `arm64-osx` host tools it builds) |
| `arm64-android` | Android |
| `wasm32-emscripten-threads` | Web (`ci.yml`'s Web leg, and `docs.yml`'s `web` job); an overlay triplet, `cmake/triplets/`, that is vcpkg's `wasm32-emscripten` plus `-pthread` |

Keying finer than that would not make a restore any more correct; it would only
multiply the 10 GB quota's consumption.

### Where an entry can be read from

An Actions cache entry is readable from **its own ref, the base branch of a pull
request, and the default branch (`develop`)** - nothing else. So the shared
actions write only from `develop`: a push to it, or a manual or scheduled run of
it. Every other run restores and saves nothing:

| Run | Reads | Writes to |
| --- | --- | --- |
| Pull request, merge-queue entry | its base branch and `develop` | nothing |
| Push, manual or scheduled run of `develop` | `develop` | `develop` |
| Push to `main` or `site`, a tag, a manual run on another branch | its own ref and `develop` | nothing |

`setup-vcpkg` and `setup-ccache` take a `cache-write` input (`auto` by default,
which is the rule above). The release workflow passes `"false"` to `setup-vcpkg`,
so that a release writes no vcpkg cache even when it is rehearsed from `develop`.

Consequences worth knowing:

- `develop` is where the cache every pull request starts from is made, so a
  push to `develop` must run to the end. `ci.yml` and `codeql.yml` therefore do
  not cancel an in-progress run on `develop` or `main` (pull requests and
  dispatches still supersede themselves).
- A pull request that *changes* the dependency set builds the changed packages in
  every job, on every push, until it is merged and `develop` has saved them. An
  entry saved on the pull request's own ref would help only that pull request,
  and such copies used to fill the quota: on 2026-10-13 four closed PRs held
  6.5 GB of the 10 GB between them.

### Keeping inside the quota

The quota is 10 GB per repository. Past it GitHub evicts least-recently-used
entries without regard to what they cost: a one-hour macOS cache was gone within
two hours of being saved. [`cache-hygiene.yml`](https://github.com/iainchesworthlabs/cubeulator/blob/main/.github/workflows/cache-hygiene.yml)
runs `ci/prune-actions-cache.sh` when a pull request is pushed to or closes, on
every push to `develop` or `main`, and when a CI or CodeQL run on one of them
finishes (that last trigger only works once the file is on `main`), and removes

1. entries whose ref no longer exists (closed PR, deleted branch or tag, merge
   queue branch) - nothing can read them again;
2. superseded generations: per ref, the newest vcpkg entry of each triplet, the
   newest Qt install of each OS and target, the newest vcpkg tool and the newest
   package set that `setup-gcc` kept, unless something read the older one in the
   last 20 minutes.

Content-addressed keys mean every change stores a *full* new copy, and vcpkg
never forgets an archive, so a family grows by the stale archives of every
dependency bump it has been through. There is no automatic reset (a wrong one
would throw an hour of work away); when `Largest families kept` in a hygiene
run's summary shows a triplet far past what its install plan needs, reset it (the family's keys start `vcpkg-<OS>-<arch>-`, and the lineage is the triplet):

```sh
gh workflow run cache-hygiene.yml -f purge=vcpkg-Windows-X64-x64-windows -f dry_run=false
```

The next run on that triplet builds from cold and stores a clean entry.
`./ci/prune-actions-cache.sh --dry-run --repo iainchesworthlabs/cubeulator`
shows the same report locally (it needs `gh` and `jq`).

### Not done, and why

- **Release-only triplets** (`VCPKG_BUILD_TYPE=release`) would halve both the
  archives and the build time, but the Coverage and clang-tidy legs build Debug
  and the Windows Debug runtime does not mix with release libraries. The one
  exception is `wasm32-emscripten-threads`, which is release-only: there is no
  debug C runtime to mix, and the web app links release libraries in every
  configuration.
- **A per-package remote store** (vcpkg's `nuget` provider on GitHub Packages,
  or S3) uploads each archive the moment it is built - so a cancel loses
  seconds, not a 39-minute build - has no quota, and is readable from every
  ref. It is the structural fix for the scoping and eviction above; it costs
  `packages: write` on the build jobs, `mono` on the Linux and macOS images, and
  a decision about sharing one feed with the other repositories. Take it if the
  measures above are not enough.

### The same shape in the other repositories

The contract any repository should follow: one directory of archives per
triplet; restore the newest entry of the triplet; save under a key derived from
the directory's contents, from an `always()` step, only from the default branch,
and only when something was added and the key is not already readable; prune
closed-PR and superseded entries. `ci/prune-actions-cache.sh` is a copy of
`scripts/prune_actions_cache.sh` in `icl-common-infra`.
The others differed from this in ways that cost them, and have a pull request
each: aqualink-automate's hosted Linux and macOS legs restored a ~200-byte
cache because `lukka/run-vcpkg` redirected vcpkg to another directory
([#223](https://github.com/iainchesworthlabs/aqualink-automate/pull/223));
ICL Forge threw a failed job's built packages away
([#1569](https://github.com/iainchesworthlabs/iclforge/pull/1569)) and had
4.8 GB of ccache generations and merge-queue copies
([#1568](https://github.com/iainchesworthlabs/iclforge/pull/1568));
CountdownSolver's vcpkg set is Catch2 only, and its quota problem is Qt
installs stored per pull request
([#111](https://github.com/iainchesworth/CountdownSolver/pull/111)).

## Toolchain versions

What CI builds with, and why anything is not simply "the newest". The pins that
are bumped by hand are listed under [Dependabot](#pins-dependabot-cannot-see).

The values are held in `.github/toolchain-versions.json` (Qt, the aqtinstall
commit, CMake, Ninja, GCC, LLVM, the MSVC toolset, Emscripten and the Android
NDK, platform and build-tools). The workflows, actions and install scripts still
carry their own copies; `tools/ci/check_toolchain_versions.py` runs in the
`platform-isolation` job and fails when one differs from the file, so a bump is
a change to the file followed by the places the check names. The shared setup
actions of `icl-common-infra` read the same file.

| Component | In use | Newer exists? |
| --- | --- | --- |
| Qt | 6.12.0 (LTS; every fourth minor, 6.8 before it) | No - 6.12.0 is the newest release. The Windows kit is `msvc2022_64`; Qt ships no MSVC 2026 x64 kit, and it works with the VS 2026 toolset. Installing the Windows kit, and the WebAssembly kit, needs an unreleased aqtinstall (the pinned commit in `ci.yml`, `release.yml`, `.github/actions/web-build/action.yml` and `ci/install-qt.ps1`): the last release predates Qt 6.11's per-architecture repository layout. |
| MSVC | Visual Studio 2026, via `windows-2025-vs2026` | No. |
| GCC | 16 (`g++-16`, `gcov-16`): ubuntu-26.04's archive `gcc-16`, `16-20260322`, installed by `.github/actions/install-gcc` (the runner image ships 13 to 15) | Yes: that package is a March 2026 snapshot of trunk (it reports `16.0.1 20260322 (experimental)`), not a release, so it is frozen by the archive and not by a version number. 16 is used because `std::mdspan` needs libstdc++ 16, and the N x N library reads cubes through it (`docs/nxn-solver.md`). The clang-tidy job installs it too, for the libstdc++ Clang then finds. The `Linux (GCC 16)` check name is required on `main`. |
| clang-format | 23.1.5, pinned PyPI wheel (`ci/requirements-lint.txt`) | No. |
| clang-tidy and its compiler | Clang 23.x from apt.llvm.org | No, but it is a snapshot of `release/23.x` rebuilt as the branch moves, not a frozen version; there is no clang-tidy 23 wheel on PyPI yet. |
| AppleClang | Xcode 26 on `macos-26` (desktop); `macos-15` (iOS) | iOS stays on `macos-15` for the open vcpkg pkg-config issue [microsoft/vcpkg#50681](https://github.com/microsoft/vcpkg/issues/50681). |
| Emscripten | 5.0.5 (`.github/actions/web-build`) | **No: Qt decides.** Qt 6.12.0 requires exactly 5.0.5 and its toolchain file stops the configure on any other (doc.qt.io/qt-6/wasm.html). Qt 6.11 and 6.10 named 4.0.7. Move it when Qt moves, to the version Qt names for that release. |
| Playwright | 1.61.1 (`tests/web/package.json`, exact) | Maybe: the browser tests' only dependency. Pinned exactly because the Chromium it drives is the build that release names; a bump is a deliberate change to that file and the lockfile, checked by the `web-test` leg. Dependabot does not watch it (an npm entry would put test-runner bumps in the auto-merge lane). |
| Android | NDK r28c (28.2.13676358), JDK 21, platform 36, build-tools 36.0.0 | r30 exists. r28c is newer than the r27c Qt 6.12 names and builds its libraries with: Qt recommends matching it but does not rule a newer NDK out, so this is outside Qt's tested configuration on purpose (r27c is the fallback). r28c's libc++ has `std::expected::transform`/`and_then`, `std::format`/`std::print`, `ranges::contains`/`fold_left` and `mdspan`, which r26b lacks; it still lacks float `from_chars`, `views::enumerate` and `flat_map`. |
| CMake | 4.4.2, exact (`lukka/get-cmake`'s catalog; the project's policies go to 4.4) | Yes: Kitware has 4.4.4, which the pinned action cannot install until it is bumped (see [What CI pins](#what-ci-pins)). |
| mkdocs / mkdocs-material | 1.6.x / 9.8.x, exact (`docs/requirements.txt`, from `docs/requirements.in`) | mkdocs 2.0 is still only a development release and mkdocs-material has no series newer than 9, so the pins stay on those lines. |
| vcpkg libraries | OpenCV 4.x, fmt, Catch2 (the `tests` feature), Tracy (the `profiling` feature, on by default on the desktop and in the iPhone and iPad app, built from the overlay port in `vcpkg-overlay-ports/tracy`) | Upstream is ahead (OpenCV 5.0) but vcpkg's registry has no newer major, so it cannot move without a port of our own. A newer baseline only brings minors. |
| iOS deployment target | 18.0 (`CMakePresets.json`) | No - 18 is Qt 6.12's minimum iOS (it was 16.3 for Qt 6.8), built with Xcode 16's iOS 18 SDK. iOS CI is build-only and does not build Qt, so this is the project's own floor, not something Qt exercises there. |

## What CI pins

Almost nothing CI runs floats, so a green run is reproducible and a supply-chain
change is a reviewed diff (the exceptions are listed under the table):

| | pinned to | kept current by |
|---|---|---|
| Every GitHub Action, and the composite actions in `.github/actions` | A full commit SHA, with the version in a trailing comment | Dependabot, weekly, grouped, with a **7-day cooldown**: a release is not proposed until it has been out a week. It reads only the directories `dependabot.yml` names (`.github/workflows` and `.github/actions/web-build`), so the `actions/cache` pin in `.github/actions/vcpkg-cache` is bumped by hand |
| CMake and Ninja (`lukka/get-cmake`) | `cmakeVersion` / `ninjaVersion`, exact, and one the pinned action's catalog lists: a CMake newer than the action (4.4.4 against `get-cmake` 4.4.2, in October 2026) fails with "Cannot match ... in the catalog" until the action is bumped. The exception is the web build (`.github/actions/web-build`), which asks for `latest` | By hand, with the actions |
| NSIS (`choco install nsis`) | `--version`, exact | By hand |
| `gcovr` | `ci/requirements-coverage.txt`, exact **with hashes** (`pip install --require-hashes`), dependencies included | Dependabot (`pip`, `/ci`), weekly |
| zizmor | `ci/requirements-zizmor.txt`, exact | Dependabot (`pip`, `/ci`), weekly |
| mkdocs and its theme | `docs/requirements.txt`, exact **with hashes**, dependencies included (`pip install --require-hashes`); made from `docs/requirements.in` with `uv pip compile --generate-hashes --universal` | Dependabot (`pip`, `/docs`), weekly |
| `aqtinstall` (`ci/install-qt.sh`) | `ci/requirements-aqtinstall.txt`, exact **with hashes**, dependencies included | Dependabot (`pip`, `/ci`), weekly |
| Qt (`install-qt-action`) | `6.12.0`, the LTS line (see Toolchain versions above) | By hand, deliberately: moving Qt moves the app's platform, and its minimum macOS and Windows with it |
| vcpkg and the ports | `builtin-baseline` in `vcpkg.json`, a commit of the labs' fork | Dependabot's `vcpkg` ecosystem, monthly, reviewed by hand; the `vcpkg-baseline-in-fork` check fails until the fork holds the commit |
| Runner images | The label (`ubuntu-26.04`, `macos-26`, `windows-2025-vs2026`; `macos-15` for iOS; `ubuntu-24.04` for the short control jobs and the scanners) | By hand |

What is **not** pinned: the apt packages installed on a runner
(`libx11-dev`, `rpm`, `xvfb`, ...), which come with the image and have no
sensible pin short of a mirror; the documentation jobs (`docs.yml`'s `assemble`, and the `Site` job of `ci.yml`),
which run on a hosted Ubuntu and Python 3.12, though they install the pinned mkdocs; and the CMake of the web
build, above.

An action is bumped to the newest release that is at least a week old. A
newer one is not skipped for good: Dependabot proposes it once it has aged,
and the same rule applies when bumping by hand.

## Dependencies

vcpkg (the labs' fork, manifest mode) supplies fmt, OpenCV and (behind the
`tests` feature) Catch2 on every triplet, desktop and mobile alike, via a
chainloaded toolchain on `arm64-ios`/`arm64-android` — see below. Qt is a
separate prebuilt install (`jurplel/install-qt-action` in CI,
`ci/install-qt.*` locally) — kept out of vcpkg for build size and Windows
`MAX_PATH` reasons.

Every install step asks for the modules `qtquick3d qtshadertools qtmultimedia
qtspeech`; the last two are for read aloud
([building](building.md#read-aloud)). The WebAssembly one asks for the first two
only, since the browser build speaks with the browser. The Linux jobs that
build the app also `apt-get install libpulse0 libspeechd2`, the system
libraries those two modules load.

Mobile (arm64-ios/arm64-android) vcpkg builds of opencv4 are
new; they have been green on 39 of the last 40 runs, so the `android-build`/
`ios-build` jobs have no `continue-on-error` since 2026-10-21 — see
[Dependency strategy](dependency-strategy.md) for the evidence and the
fallback plan if it doesn't work out.

## Dependabot

`.github/dependabot.yml` keeps the pins Dependabot *can* see current. Every
pull request targets `develop`, and a version is only proposed a week after it
is published (`cooldown`), so a compromised release has time to be caught.

| Ecosystem | What it updates | Cadence | Merges itself? |
| --- | --- | --- | --- |
| `github-actions` | The SHA-pinned actions in `.github/workflows` and `.github/actions/web-build` | Weekly | Minor/patch, grouped in one PR. A major is its own PR and waits for a human. |
| `pip` (`/docs`) | `mkdocs`, `mkdocs-material` (the exact pins in `docs/requirements.txt`) | Weekly | Minor/patch |
| `pip` (`/ci`) | `zizmor` (`ci/requirements-zizmor.txt`) and `clang-format` (`ci/requirements-lint.txt`) | Weekly | Minor/patch |
| `vcpkg` | `builtin-baseline` in `vcpkg.json` | Monthly | No |

"Merges itself" means `dependabot-auto-merge.yml` runs `gh pr merge --auto
--merge` on the PR, which puts it in `develop`'s merge queue once the required
checks pass. It is the same command a maintainer would run: no ruleset is
bypassed, and a PR that fails a required check simply leaves the queue.

Auto-merge is only as safe as the required checks behind it, and today those
are `CI Status` and `Scan dependency diff` (see
[Required checks](branch-protection.md#required-checks)). The vcpkg baseline,
which rebuilds every dependency, stays manual on purpose: a bump is reviewed by
hand. Add an ecosystem to `ALLOWED_ECOSYSTEMS` in `dependabot-auto-merge.yml`
when it should merge itself.

### Pins Dependabot cannot see

These are bumped by hand, and are the first place to look when asked "are we on
the latest?":

- **Qt** — `ci/install-qt.sh`, `ci/install-qt.ps1`, and the `version:` of every
  `jurplel/install-qt-action` step: three in `ci.yml` (desktop, Android and the
  system tests), the build job in `release.yml`, the one in `codeql.yml`, and the
  WebAssembly one in `.github/actions/web-build/action.yml`.
- **Android NDK / SDK / JDK** — the `sdkmanager --install` lines and
  `JAVA_HOME` in the `android-build` job. Qt pins the NDK it was built with;
  follow Qt's *Qt for Android* page, not the newest NDK.
- **Emscripten** — `version:` of `emscripten-core/setup-emsdk` in
  `.github/actions/web-build/action.yml`, with the Qt version in the same file
  and the `emsdk` version in `docs/building.md`. Qt names the one Emscripten
  each release is built with; follow Qt's *Qt for WebAssembly* page.
- **Compilers** — `g++-16`/`gcov-16` in `ci.yml`, `codeql.yml` and
  `release.yml`, and the Clang packages the `clang-tidy` job installs.
- **Runner images** — every `runs-on:` label, and the `matrix.os` values (in
  `ci.yml` and `release.yml`).
- **CMake policy range** — the upper bound in `cmake_minimum_required()`.
- **Libraries built by vcpkg** (OpenCV, ...) — these move
  only with the `builtin-baseline`, and only as far as the vcpkg registry has
  them.
