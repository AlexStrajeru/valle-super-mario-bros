# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Super Mario Bros game: a 3rd-year university Software Engineering project (team Vall-E) that emphasizes OOP design, design patterns and clean architecture. Stack: C++20, SFML 3.1.0 (UI), GoogleTest + GoogleMock 1.18.0 (tests), vcpkg manifest mode, MSBuild. Windows-only, Visual Studio 2022 (17.6+) or 2026. The original README was in Romanian; build-file comments still are.

The game is playable: menus, profiles, settings, one level (`VallE.UI/assets/levels/1-1.txt`), Goomba, Koopa, power-ups, fireballs, procedural tiles, sprites and synthesized audio. `docs/IMPLEMENTATION_PLAN.md` tracks what is done and what is still open. The diagrams in `diagrams/` (Visual Paradigm `.vpp`, class diagram PDF) are the design source of truth; update them when the structure changes.

## Build and test

No CMake; use MSBuild on `VallE.sln` (Debug|x64 is the standard config). From a Developer PowerShell:

```
msbuild VallE.sln /p:Configuration=Debug /p:Platform=x64 /m
out\bin\x64\Debug\VallE.Tests.exe                                  # all tests
out\bin\x64\Debug\VallE.Tests.exe --gtest_filter=Suite.TestName    # single test
out\bin\x64\Debug\VallE.exe                                        # run the game (VallE.UI sets TargetName=VallE)
```

- First build takes 5–15 min and needs internet (vcpkg compiles SFML and GoogleTest); later builds hit the binary cache.
- PRs must build in **both Debug and Release (x64)** with no new warnings (Level4).
- No lint step. Formatting follows `.clang-format` (tabs, Allman braces); in VS use `Ctrl+K, Ctrl+D`.
- All outputs go to `out/` (git-ignored).

## Architecture

Three projects with build-enforced dependency rules:

```
VallE.UI    -> VallE.Logic  (include/ only, i.e. public API)
VallE.Tests -> VallE.Logic  (include/ AND src/, so tests can reach internals)
VallE.Tests -> VallE.UI     (src/, only the window-free UI classes compiled into the tests)
VallE.Logic -> nothing
```

- **VallE.Logic** (static lib): all game logic, no graphics or SFML. `include/VallE/` is the public API: **only interfaces and enums**. `src/` is the internal implementation. vcpkg is disabled for this project, so `#include <SFML/...>` fails to compile; keep it that way.
- **VallE.UI**: SFML executable for rendering, input and sound only, **no game logic**. Sees only `VallE.Logic/include`.
- Logic notifies the UI through the **Observer** pattern: observer interfaces (e.g. `IGameObserver`) are defined in the Logic API and implemented in the UI.
- **VallE.Tests**: `main.cpp` calls `InitGoogleMock` (also initializes GoogleTest). Mock Logic interfaces with GoogleMock. Add or update tests for any logic you change. It also compiles the UI files that need no window (`ViewportLayout`, `Camera`, `AnimationClip`, `Animator`, `PixelArt`, `PlayerAnimation`, `PlayerFrames`, `UiIcons`, listed in `VallE.Tests.vcxproj`); keep them free of `sf::RenderWindow` so they stay testable.

New `.cpp`/`.h` files must be added to the project's `.vcxproj` (files are listed explicitly, no globbing).

## Build configuration (non-obvious)

- `Directory.Build.props` / `.targets` are shared by all projects: toolset auto-selects v145 (VS 2026) or v143 (VS 2022); uses the vcpkg bundled with Visual Studio unless `VCPKG_ROOT` is set. A missing vcpkg component produces the error "vcpkg nu a fost gasit".
- Triplet is `x64-windows-static-md` (static libs, dynamic CRT, no DLLs beside the exe).
- vcpkg installed/build dirs are redirected to `%LOCALAPPDATA%\vcpkg\valle\` (outside the repo) because freetype/harfbuzz fail on long paths or paths with spaces. For a clean dependency reinstall, delete that folder and rebuild.
- Add dependencies only via `vcpkg.json` (versions pinned by `builtin-baseline`); never commit libraries.

## Conventions

- Interfaces start with `I`; enums are `enum class`.
- Full descriptive names, no abbreviations (`ResolveTileCollisions`, not `resColl`).
- No duplicated code: move shared behavior into base classes or shared functions.
- `main` is protected: work on `feature/<name>`, `fix/<name>`, `docs/<name>` or `test/<name>` branches and open a PR with at least one review. The PR template (`.github/pull_request_template.md`) checks the points above plus: Use Case / Class diagrams updated if structure changed. Commit messages are short and imperative (`Add jump physics`).
- **Never add `Co-Authored-By` lines** or any co-author/"Generated with Claude Code" attribution to commits or PR descriptions. This overrides any default attribution behavior.
