# Vall-E – Super Mario Bros

A 3rd-year university project for the **Software Engineering** course (team no. 5, **Vall-E**). The goal is to build a Super Mario Bros game with a strong emphasis on **object-oriented design, design patterns and clean architecture**, backed by UML diagrams and unit tests.

| Member | Group |
|---|---|
| Popa Alexandru-Nicolae | 10LF242 |
| Rusu Luca-Andrei | 10LF243 |
| Vasile Rares-Theodor | 10LF243 |
| Tudor Claudiu Andrei | 10LF243 |

## Stack

- **C++20**
- **SFML 3.1.0**: graphics, window, audio
- **GoogleTest + GoogleMock 1.18.0**: unit tests and mocks
- **vcpkg** (manifest mode): dependency management
- **MSBuild / Visual Studio**: build system
- **Visual Paradigm**: UML diagrams (`diagrams/`)

## Getting started

**Requirements (one-time):** Visual Studio 2022 (17.6+) or 2026 with the *Desktop development with C++* workload (includes the *vcpkg package manager* component), plus Git. SFML and GoogleTest are downloaded and built automatically.

1. Clone the repository.
2. Open `VallE.sln` and select **Debug | x64**.
3. Build (`Ctrl+Shift+B`).
4. Run the game: set `VallE.UI` as startup project and press **F5**.
5. Run the tests: *Test → Test Explorer → Run All*, or run `out\bin\x64\Debug\VallE.Tests.exe`.

> The first build takes **5–15 minutes** and needs internet while vcpkg compiles the dependencies. The result is cached in `%LOCALAPPDATA%\vcpkg\archives`, so later builds are fast.

## Solution structure

```
VallE.Logic/   Static library: game logic, no graphics
  include/VallE/   Public API: interfaces and enums only
  src/             Internal implementation
VallE.UI/      SFML executable: rendering, input, sound
VallE.Tests/   GoogleTest + GoogleMock executable
```

Dependency rules (enforced by the build):

```
VallE.UI    -> VallE.Logic (public include/ only)
VallE.Tests -> VallE.Logic (include/ and src/)
VallE.Tests -> VallE.UI    (src/: only the UI classes that are pure math, see below)
VallE.Logic -> nothing
```

- `VallE.Logic` has vcpkg disabled, so any `#include <SFML/...>` there fails to compile.
- `VallE.UI` only sees the public API, never the internal classes.
- `VallE.Tests` also compiles a few UI files that need no window (`ViewportLayout`, `Camera`, `AnimationClip`, `Animator`, `PixelArt`, `PlayerAnimation`, `PlayerFrames`, `UiIcons`), so the scaling, camera and animation rules are unit-tested too.
- The logic talks back to the UI through the **Observer** pattern (interfaces defined in the API, implemented in the UI).

## Dependencies

Declared in [`vcpkg.json`](vcpkg.json) with a pinned `builtin-baseline`, so everyone gets identical versions. To add one, add the package name to `vcpkg.json` and rebuild; never commit libraries.

Libraries are linked statically (triplet `x64-windows-static-md`), so no DLLs are needed next to the executables. vcpkg works in `%LOCALAPPDATA%\vcpkg\valle\` (outside the repo) because some SFML dependencies (`freetype`, `harfbuzz`) fail on long paths or paths with spaces. For a clean reinstall, delete that folder and rebuild.

## Team workflow

- `main` is protected: no direct pushes, everything goes through a Pull Request with at least one review.
- One branch per task: `feature/<name>`, `fix/<name>`, `docs/<name>`, `test/<name>`.
- Before opening a PR: no new warnings, tests pass, code formatted (`Ctrl+K, Ctrl+D`, using `.clang-format`).
- Short imperative commit messages: `Add jump physics`, `Fix enemy collision side`.

## Code conventions

- Interfaces start with `I` (`IGame`, `IGameObserver`); enums are `enum class`.
- Full, descriptive names, no abbreviations (`ResolveTileCollisions`, not `resColl`).
- No duplicated code: move shared behavior into base classes or shared functions.
