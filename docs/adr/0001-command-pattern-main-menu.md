# ADR 0001: Command pattern for main-menu actions

- **Status:** Accepted
- **Date:** 16 December 2026
- **Owner:** Member A (design pattern)
- **Baseline:** `main` at `b77507c`, before the Part 2 changes

## Context

Part 2 requires a new design-pattern application; work that already existed in the repository does not count. The pre-Part-2 code already uses Observer (`IGameObserver` / `ObserverList`), Factory (`IGame::Produce`, `EntityFactory`) and Strategy (`ITileGenerator`), so those are baseline only and are not presented as the Part 2 deliverable.

`MainMenuScene::ActivateOption` switched on the selected row index and directly pushed, replaced or cleared scenes through `SceneManager`. The menu selection was therefore coupled to every receiver action: adding, removing or reordering a menu option meant editing the scene's switch.

## Decision

Introduce the **Command** pattern in `VallE.UI/src/Commands`:

| Role | Participant |
|---|---|
| Command | `IMenuCommand` with `Execute()` |
| Concrete commands | `StartGameCommand`, `OpenLevelSelectCommand`, `OpenProfilesCommand`, `OpenSettingsCommand`, `OpenAboutCommand`, `QuitGameCommand` |
| Invoker | `MenuCommandInvoker`, which owns the commands in menu order and exposes `Invoke(index)` |
| Receiver | `IMenuReceiver`, implemented by `MainMenuScene` |
| Client | `MainMenuScene::HandleEvent`, which turns the selected row into `menuCommands.Invoke(index)` |

Each concrete command binds one request to one receiver operation. `MainMenuScene` supplies the actual scene navigation in its receiver methods; the invoker and commands know nothing about SFML or scene construction. The six commands are created in the same order as the labels passed to the main-menu `MenuList`.

## Why this pattern

- **Command instead of Strategy:** the problem is turning a selected menu request into an executable object and decoupling the invoker from the receiver, not selecting between interchangeable algorithms. Strategy is also already part of the pre-Part-2 baseline (`ITileGenerator`).
- **Command instead of Singleton:** the game does not need a single global command instance, and Singleton is reserved for exceptional cases.
- **Kept small:** the pattern covers the whole main-menu action flow, not a wrapper around one class. Each menu option is a real, separately testable command.

## Consequences

- `MainMenuScene` no longer switches on menu indices; `HandleEvent` always calls `menuCommands.Invoke`.
- Adding or replacing a main-menu action means adding/replacing a command without changing the event-handling logic.
- The new command layer is pure C++ and has no SFML dependency, so it is compiled into `VallE.Tests` and tested with a mocked `IMenuReceiver`.
- `MainMenuScene` still owns scene construction, so UI behavior and build rules stay unchanged.

## Verification

- Unit tests in `VallE.Tests/src/MenuCommandTests.cpp` check every concrete command, invoker dispatch order, repeated invocation, the command count, and out-of-range indexes.
- `VallE.UI`, `VallE.Tests` and `VallE.Logic` build in Debug and Release x64 with no new warnings; the full test suite passes.
- Manual/smoke check: the game starts and the main-menu scene constructs normally.

## Class-diagram handoff (for Member D)

Add `IMenuCommand`, the six concrete command classes, `MenuCommandInvoker` and `IMenuReceiver` to the UI Application/Scenes diagram; show `MainMenuScene` realizing `IMenuReceiver`, `MenuCommandInvoker` aggregating `IMenuCommand`, and each concrete command referencing `IMenuReceiver`.
