# Teaching mode: build plan

> [!NOTE]
> **Ready to start, 2026-12-10.** Built by several agents, on this Windows
> machine, with GitHub CI used once at the end.

What is being built: [README.md](README.md) and [lessons.md](lessons.md).

## How the work flows

```text
develop ──> feature/teaching-mode  (local only; the coordinator's)
               │        ▲
               │        └── merge, one package at a time, then the gate
               └──> agent/teach-p1-engine, agent/teach-p2-cards, ...
                       (one branch and one worktree per package)

when everything is in:  feature/teaching-mode ──one push, one PR──> develop ──> 1.0.0
```

- **Integration branch:** `feature/teaching-mode`, in
  `C:\Repos\wt\Cubeulator-teach`, started from `develop` at `5bb9ba5`.
- **Coordinator:** one session. It alone writes to the integration branch.
- **Package:** branch `agent/teach-<id>-<slug>` from the integration branch, in
  its own worktree `C:\Repos\wt\Cubeulator-teach-<id>`, building on `D:`.
- **At most four packages at once.**
- **Nothing is pushed** until the end.

## Start with these

1. **iPad support.** The app is iPhone-only on `develop`
   (`TARGETED_DEVICE_FAMILY` is 1). Uncommitted iPad work is in
   `E:\wt\Cubeulator\cubulator-v1-app-store-fa35c2`, and it edits
   `LaunchScreen.qml`, `SolveScreen.qml` and the system tests. Once it is
   committed, the coordinator merges it into the integration branch, preferably
   before P0. Nobody on this plan edits that worktree.
2. **Open pull requests** (#330 App Store, #332 site, #333 look-alike sides):
   merge `origin/develop` into the integration branch as each lands. #333
   changes the scan code that P7 and P8 build on.

## Packages

### Wave 0: alone

**P0. Scaffold.** Everything that two packages would otherwise both edit, done
once.

- A **Learn** button on Home, in both layouts; the routes in `AppState.qml` and
  `Main.qml`.
- An empty file for every new screen, controller, library source and test,
  **already listed** in `src/app/CMakeLists.txt`, `src/lib/CMakeLists.txt`,
  `tests/CMakeLists.txt`, `tests/system/CMakeLists.txt` and
  `tests/system/reach.cpp`.
- The headers below, with stub bodies.
- The camera no longer sends every finished scan to the solver
  (`controllers/app_controllers.cpp`), and runs on the lesson screens too.
- All the English strings from `lessons.md` into `../strings.json`.
- Proves the commands under [Checks](#checks) and corrects this page.

*Done when* the full local gate passes and Learn opens an empty path.

### Wave 1: in parallel, after P0

| id | package | owns | done when |
|---|---|---|---|
| **P1** | Teaching engine, 3x3 and 2x2 | `src/lib/**/teach/`, `tests/unit/teach/` | On 10,000 scrambles per course, following `next_step` lesson by lesson solves every cube; no lesson undoes an earlier one; after lesson 2 only the taught patterns and top turns are used; every drill can be solved |
| **P2** | Learner records and the three ways in (iPhone, iPad, web) | learner reader/writer and its fuzz harness, `LearnerStore`, the who's-learning screens, device kind in `src/app/platform/` | Progress survives a restart, **in the browser too**; each way in has a QML test |
| **P3** | Path and lesson screens, narrow and wide | path and lesson QML, `LearnController` | Every control pressed by a system test; both layouts match the design; works against P1's stubs |
| **P4** | Drawings and the twelve card pictures | `src/app/qt/learn/art/` | The maintainer has approved them |
| **P5** | Read aloud | `ReadAloud` and its platform versions, the Qt speech module in the build, third-party notices | Speaks on Windows; the button hides where there is no voice |
| **P6** | The on-screen cube you can turn | `TurnableCube.qml` | Swipe, keys and screen reader all turn it |
| **P7** | Trial: checking from only some sides | a spike and a note in `docs/investigations/` | Measured on real recordings; says **use it** or **always scan all six** |

Start P1, P2, P3 and P4 first. P5, P6 and P7 take slots as they free up.

### Wave 2: after P1 and P3

| id | package | also needs | done when |
|---|---|---|---|
| **P8** | Check my cube | P7 | All four answers reachable in tests with the fake camera |
| **P9** | Help in three layers, with Show me followed by the camera | | A learner can finish both courses on Show me alone |
| **P10** | Practise this, and coming back (warm up, take me there, on-screen) | P6 | Drills work on screen and on a real cube; leaving loses nothing |

### Wave 3: finishing

| id | package | done when |
|---|---|---|
| **P11** | Translations into the other eight languages. Needs the maintainer's OK on the English | The i18n tests pass; right-to-left screens checked |
| **P12** | Accessibility pass, tour tests, user guide, privacy page, one changelog fragment, update `../brief.md` | The gate passes |
| **P13** | Release candidate | The maintainer has learned a step from it with a real cube, ideally watching someone new; then the one pull request |

## Interfaces

P0 writes these first, so that packages can be built against each other before
any of them is finished. A package that needs one changed asks the coordinator.

```cpp
namespace cube::teach {

enum class CourseId : std::uint8_t { Cube3, Cube2 };
enum class LessonId : std::uint8_t {
    Meet3, Daisy, WhiteCross, WhiteCorners, MiddleLayer,
    YellowCross, MatchEdges, PlaceCorners3, TwistCorners3,
    Meet2, WhiteSide2, PlaceCorners2, TwistCorners2,
};
enum class Pattern : std::uint8_t { Lift, SlideRight, SlideLeft, Door, Fish, Chase, Twist };

struct Report {
    enum class Verdict : std::uint8_t { Done, Nearly, EarlierBroken };
    Verdict verdict;
    LessonId first_undone;              // the lesson itself when Nearly
    int pieces_left;
    std::vector<std::size_t> facelets;  // to light up
};
[[nodiscard]] Result<Report> check(const nxn::NCube& cube, LessonId lesson);

struct Step {
    std::vector<std::size_t> piece;     // the piece to work on
    std::optional<Pattern> pattern;     // empty for free turns and top turns
    solver::Face front;                 // the side held towards the learner; yellow stays up
    std::vector<solver::Move> turns;    // in the cube's own frame, ready to follow
};
[[nodiscard]] Result<Step> next_step(const nxn::NCube& cube, LessonId lesson);

struct Drill {
    nxn::NCube start;
    std::vector<solver::Move> setup_from_solved;
};
[[nodiscard]] Result<Drill> make_drill(LessonId lesson, std::uint32_t seed);

struct Learner {
    std::uint32_t id;
    std::uint8_t picture;               // 0 to 11
    std::string name;                   // may be empty; at most 20 characters
    std::uint32_t ticked;               // one bit per LessonId
    LessonId last;
    bool read_aloud;
};
[[nodiscard]] std::string write_learners(std::span<const Learner> learners);
[[nodiscard]] Result<std::vector<Learner>> read_learners(std::string_view text);

}  // namespace cube::teach
```

In the app:

| name | what it offers |
|---|---|
| `Learn` (controller) | the device kind (`onePerson`, `family`, `visitor`), the learners, the current one, the course, its lessons and ticks, `openLesson`, `tick` |
| `ReadAloud` | `available`, `say(text)`, `stop()` |
| `TurnableCube.qml` | `size`, `faceletColors`, `playMove(face, turns)`, signal `turned(face, turns)` |

Three things learned from the code that packages must respect:

- Lessons get **their own `SolveController` and `HeldCube`**. The shared pair
  would overwrite the person's own solve and write it into their history.
- **Files do not survive a reload in the browser.** Learner records go through
  `QSettings` there.
- Their reader lives in `cube::lib`, with a fuzz harness: harnesses cannot link
  Qt.

## Sharing files without conflicts

- After P0, only the coordinator edits the `CMakeLists.txt` files, `Main.qml`,
  `AppState.qml` and `controllers/app_controllers.*`.
- `strings.json`: add under your own prefix (`learn.check.*`, `learn.cards.*`).
  Regenerate the catalogues to test, but **commit only `strings.json`**; the
  coordinator regenerates at merge:

  ```powershell
  python tools/i18n/strings_to_ts.py --write
  ```

  ```powershell
  python docs/design/tools/build.py
  ```

- `reach.cpp`: add your states in one block of your own.

## Checks

These stand in for CI. The design check and the pre-check have been run here and
pass. **The build and test commands were read from the workflows and not yet run;
P0 proves them.**

Each package, once per shell (`$id` is the package):

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64 -SkipAutomaticLocation
$id = 'p1'
$bd = "D:/cubeulator-build/teach-$id"
$qt = 'C:/Repos/common/qt/6.12.0/msvc2022_64'
$env:PATH = "$env:APPDATA\Python\Python314\Scripts;$env:PATH"
$env:ICL_COMMON_INFRA = 'C:\Repos\icl-common-infra'
$env:TEMP = $env:TMP = "D:\cubeulator-build\tmp\teach-$id"
New-Item -ItemType Directory -Force $env:TEMP | Out-Null
cmake --preset windows-msvc-fastdebug -B $bd -DCMAKE_PREFIX_PATH=$qt "-DVCPKG_INSTALL_OPTIONS=--x-buildtrees-root=D:/cubeulator-build/vcpkg-buildtrees/teach-$id;--x-packages-root=D:/cubeulator-build/vcpkg-packages/teach-$id"
```

**Before handing a package back** (all must pass, after rebasing on the
integration branch):

```powershell
cmake --build $bd --parallel 8
ctest --test-dir $bd -LE system -j 8 --output-on-failure
ctest --test-dir $bd -L system --output-on-failure
./tools/checks/check_platform_isolation.ps1 -Root $PWD
python docs/design/tools/check_design.py
python tools/ci/precheck.py --base feature/teaching-mode
```

**After each merge** the coordinator runs the same on the integration branch.
**After each wave**, also a `windows-msvc-release` build, its tests and the
package check (`docs/building.md`); before P13, one `windows-msvc-debug` run for
AddressSanitizer.

Sharing the machine:

- Configure one build first, to warm the vcpkg cache.
- `C:` has about 35 GB free: build trees (2 to 3 GB each) stay on `D:`.
- Each worktree has its own `TEMP`; some tests use fixed file names there.
- **One system-test run at a time** on the whole machine.

## What cannot be checked here

| check | what that means |
|---|---|
| macOS, iPhone, iPad | Nothing Apple is compiled until the pull request. Read aloud and the iPad layout on a device are unproven until then |
| Linux build, 80% coverage, clang-tidy, fuzzing under UBSan | First seen on the pull request; plan for a round of fixes |
| Browser build | Needs Emscripten **5.0.5** installed beside the 6.0.6 that is here. With it, the web version can be built and tried locally |
| Dependency review, CodeQL | GitHub only |

## The one trip to GitHub

When P12 is in and CI is working again: merge `origin/develop` into the
integration branch, push it, and open one pull request as a **draft** (cheap
checks only). Mark it ready for the single full run. Then the usual 1.0.0
release ([releasing](../../releasing.md)), which also needs working CI.

## Brief for every agent

Paste this with the package's section.

> You are building package P_ of Cubeulator's teaching mode. Read `AGENTS.md`,
> then `docs/design/teaching/`. Work only in your own worktree and branch, and
> only in the files your package owns. Do not push, open pull requests or run
> GitHub workflows. Commit with `git commit -s` using the configured git
> identity (do not set `user.email`); the only trailer is `Signed-off-by`.
> Never use `git stash`: it is shared between worktrees. Build and test with the
> commands in `plan.md`, one system-test run at a time. When done: rebase on
> `feature/teaching-mode`, run the checks, and report what passed, what you
> could not check, and anything you changed outside your package. Leave no
> background processes running.
