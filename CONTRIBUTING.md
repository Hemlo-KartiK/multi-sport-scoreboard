# Contributing to multi-sport-scoreboard

Thanks for your interest in contributing! This is a C++ scoreboard server (built on the single-header [cpp-httplib](https://github.com/yhirose/cpp-httplib)) with a vanilla HTML/CSS/JS frontend for live-scoring Cricket, Football, Basketball, and Badminton matches. No prior experience with this specific stack is required; comfort with basic C++ and HTTP is enough to get started.

## Code of Conduct

Be respectful, be patient with beginners, and keep discussion focused on the work. Harassment or personal attacks will get you removed from the project.

## Labels

Issues are tagged along three axes:

- **Difficulty:** `easy`, `medium`, or `hard`. Pick based on your comfort level, not just to grab something quick.
- **Type:** `enhancement`, `bug`, or `security`. A `security` label means it's a known, scoped piece of hardening work and safe to discuss and work on in the open, unlike an undisclosed vulnerability (see "Reporting bugs" below).
- **Program:** issues tagged `osdc-woc` are part of Winter of Code; issues with no such tag are open to anyone, any time, not tied to the program.

## Before you start

- Check the Issues tab for something labeled `easy` if you're new.
- If you want to work on something not yet filed, open an issue first describing the scope so a maintainer can weigh in before you invest time.
- A few starter issues if you're looking for where to begin:
  - `[chore] Remove main.exe and add CMake build system & .gitignore` [#1]
  - `[feature] Port Tennis and Volleyball modules to the Sport interface` [#2]
  - `[feature] Add keyboard shortcuts and responsive dark/light UI` [#3]

## Local setup

> **Note:** the project currently only documents a Windows/MinGW build (see the CMake issue above; that's exactly what it's meant to fix). On Linux/macOS you can build directly with g++, see below.

1. **Fork** this repository to your own GitHub account (the "Fork" button, top right of the repo page). You don't have push access to `ManOfDiamond/multi-sport-scoreboard` directly, so all work happens on your fork.
2. Clone **your fork**, not the original:

```bash
git clone https://github.com/<your-username>/multi-sport-scoreboard
cd multi-sport-scoreboard

# optional but recommended: track the original repo as "upstream" so you can pull in new changes later
git remote add upstream https://github.com/ManOfDiamond/multi-sport-scoreboard
```

3. Build and run:

```bash
# Windows (MinGW):
g++ -g main.cpp -o main.exe -lws2_32 -D_WIN32_WINNT=0x0A00
./main.exe

# Linux / macOS:
g++ -g main.cpp -o main -pthread
./main
```

This opens a browser automatically at `http://localhost:8080`. If a CMake build has landed by the time you read this, prefer that, check `README.md` for the current instructions.

## Project layout

- `main.cpp`, entrypoint, starts the server and opens the browser.
- `Sport.h`, shared base interface every sport implements.
- `Badminton.h`, `Basketball.h`, `Cricket.h`, `Football.h`, per-sport scoring logic (subclasses of `Sport`).
- `ScoreboardServer.h`, HTTP routes (built on `httplib.h`), wires requests to the active `Sport`.
- `ArchiveManager.h`, persists finished matches to `scores.csv`.
- `index.html`, the browser-based scoreboard UI; talks to the server over plain HTTP/JSON.
- `httplib.h`, vendored third-party dependency; don't hand-edit it (see the dependency-update issue if it needs bumping).

## Making changes

- **Adding a new sport?** Subclass `Sport.h`, following the pattern in an existing sport file (e.g. `Badminton.h`), then register it in `ScoreboardServer.h` and add UI controls in `index.html`.
- **Touching `ScoreboardServer.h`?** Be mindful that `httplib` serves on a multi-threaded worker pool; shared state (the active `Sport`, the archive) isn't currently guarded by a mutex, so don't assume single-threaded access.
- Keep JSON responses consistent with the existing hand-rolled format in `ScoreboardServer.h` (there's no JSON library vendored in).
- Branch names: `feature/tennis-sport`, `fix/race-condition-scoreboard`, `chore/cmake-build`. Create the branch on your fork, not on the original repo.

## Submitting a pull request

1. Push your branch to **your fork** (`git push origin <branch-name>`), then open a PR from your fork's branch against `ManOfDiamond/multi-sport-scoreboard`'s `master` branch, referencing the issue with `Fixes #N`. GitHub's "Compare & pull request" button after a push sets this up correctly by default.
2. Confirm you compiled and ran the server locally and briefly describe what you tested (which sport, which endpoints).
3. For any UI change, a screenshot of `index.html` is appreciated.
4. There's no CI yet (see the testing issue), so be extra explicit in the PR description about what you verified by hand.

## Reporting bugs

Open an issue with the exact command you compiled with, your OS/compiler version, steps to reproduce, and the server output or crash message. If a gap is already covered by an open issue (including ones labeled `security`), it's fine to discuss and work on it in the open. If you find a **new**, undisclosed way to crash the server or corrupt its state, don't open a public issue for it; contact a maintainer directly so it can be fixed before the details are visible to everyone.

---

## Winter of Code contributors

This project participates in **Winter of Code** by **OSDC**. A few extra rules apply if you're contributing under that program:

- You must claim an issue on [woc.osdc.dev](https://woc.osdc.dev) before you start working on it. A claim made only in a GitHub comment doesn't count.
- Wait for your claim to be approved by a mentor before you begin; starting work before approval risks it being rejected or given to someone else.
- Every PR must mention **"Fixes #x"** (with the real issue number) in its description, so it links correctly and closes the issue automatically on merge.
