# A note on licensing: GPL-3.0-or-later and app stores

Cubeulator's source is licensed GPL-3.0-or-later, matching
[CountdownSolver](https://github.com/iainchesworthlabs/countdownsolver) exactly.
The programs built from it are GPL-3.0-only, because they include Qt Quick 3D
(see 2026-10-30, below).

## Where things stand

At 0.2.0-beta.4 (the facts were last checked on 2026-11-22):

- **Licence:** the source is GPL-3.0-or-later (each source file says so in its
  SPDX header, and [`REUSE.toml`](REUSE.toml) covers the other files) and the
  binaries are GPL-3.0-only (2026-10-30, below). [LICENSE](LICENSE) is the GPL
  text. Nothing in this note changes any of it.
- **Apple App Store (iPhone):** the goal for 1.0.0, as a free app
  (2026-12-09, below). The Mac App Store is still skipped.
- **The iPhone:** since 0.2.0-beta.2 the iPhone app goes to TestFlight for the
  maintainer's internal testers. That is not an App Store submission, and the
  question below is about the stores. [docs/licensing.md](docs/licensing.md)
  (Option D) lists TestFlight among the routes it expects to be possible; that
  has not been examined in a primary source.
- **Everything else:** the Windows, macOS and Linux packages are ordinary
  GPL-3.0 distribution: the licence and the third-party notices are in the
  package and the source is in this repository. Google Play and F-Droid are
  planned once the app can capture on a phone (the Android camera backend is
  still a stub), and no conflict has been found with either. The
  channel-by-channel reading, including the browser build,
  is in [docs/licensing.md](docs/licensing.md); it is an engineering
  analysis, not legal advice.

## The open question

Unlike CountdownSolver, Cubeulator was meant from the start to be offered
through app stores as well as by direct download, and GPLv3 has a documented
history of friction with Apple's App Store terms in particular. Apple's terms
impose restrictions (DRM/FairPlay, device and transfer limits) that a strict
reading of GPLv3 section 10 ("no further restrictions") and section 6
(Installation Information) arguably conflicts with. The FSF and various
commentators have written about this at length; there is no single settled
answer, and outcomes have varied by project.

**This is intentionally left open for now.** Flagging it here, rather than
silently picking GPLv3 or silently switching away from it, means the decision
gets made deliberately, with real store-submission context, rather than by
default months from now when it is expensive to change.

One finding changes how the question has to be read. The app links Qt Quick
3D, which The Qt Company offers only under GPL-3.0-only or a commercial
licence, and that code is not the maintainer's to relicense. A store exception
on Cubeulator's own code would therefore probably not settle Apple's terms by
itself. The routes that would (a Qt commercial licence, drawing the cube
without Quick 3D, or staying off the Apple stores) and what they cost are in
[docs/licensing.md](docs/licensing.md).

**Revisit this before the first Apple submission.** Options worth considering
at that point include a store-specific distribution exception, dual-licensing
(which, because of Qt Quick 3D, would need a Qt commercial licence for the
store build), or re-licensing before any Apple-bound build is made. Whatever
is decided, update this file (or replace it) with the actual resolution and
reasoning.

---

**2026-10-13 - analysis added, conclusion unchanged.** The question above was
still open and still the maintainer's to decide.
[docs/licensing.md](docs/licensing.md) now holds the inventory of third-party
components, the check of Qt's licences (Qt Quick 3D is GPL-3.0-only or
commercial; it matters more than the app's own code does), and the options for
the App Store with their cost.

**2026-10-13 - decision on the Apple stores.** The maintainer decided to skip
the iOS App Store and the Mac App Store for now. Cubeulator remains
GPL-3.0-or-later and ships elsewhere (desktop downloads, Linux
packages, later Google Play and F-Droid). The Apple-store question above is
deferred, not resolved: it returns before any Apple submission, and the
options are in [docs/licensing.md](docs/licensing.md).

**2026-10-30 - the licence of the source and of the binaries.** The source
stays GPL-3.0-or-later, and every file that carries a licence identifier says
so. A program built with Qt Quick 3D is a combined work whose Qt part is
available only under GPL-3.0-only (or a commercial licence), so the **binaries
are distributed under GPL-3.0-only**, and the project says so where a person
looks: the About screen reads "version 3" and notes that the source code may
also be used under any later version, the RPM's licence field is GPL-3.0-only,
and [docs/licensing.md](docs/licensing.md) gives the reasoning. Qt Quick 3D
stays; dropping it, or buying the commercial licence, is the Apple-store
question above and is not decided here. This is recorded in the Licence row of
the decisions in [docs/migration.md](docs/migration.md#decisions-made), and
the wording went in with pull request #277.

**2026-12-09 - decision: the iPhone app goes to the App Store, free.** The
maintainer checked the position and decided that the app, with Qt Quick 3D
linked and the full source published under the GPL, goes to the Apple App
Store for 1.0.0, at no price. This replaces the 2026-10-13 decision to skip
the Apple stores for the iPhone. What that rests on is the maintainer's own
check, not a ruling or legal advice, and the engineering analysis in
[docs/licensing.md](docs/licensing.md) (the FSF's reading of Apple's terms,
GPLv3 section 6) is kept as the record of what was weighed. What the
submission keeps true: the licence text, the third-party notices and the
address of the source are in the app (Settings, then About, then Licences) and
in the listing, and the binaries stay GPL-3.0-only. The Mac App Store was not
part of this decision and is still skipped.

**2026-11-22 - facts brought up to date, conclusion unchanged.** The facts this
note rests on were checked against 0.2.0-beta.4: the About screen, the RPM's
licence field, `vcpkg.json`, `REUSE.toml` and the generated notices say what the
2026-10-30 entry says; the source files carry SPDX headers (pull request #280);
the iPhone app goes to TestFlight rather than the App Store; and the pointer to
the migration plan, which named a decision "(b)" that the plan does not label,
now names the row. No decision in this note changed.
