# Vall-E – Super Mario Bros: Implementation Plan

Status: v2.2 (24 Nov 2026): Phase 1, Phase 2, the gameplay and the menus / saved data of Phase 3 implemented in code, see [section 2](#2-where-the-project-stands) for what is still open. This is a living document: when the class diagram or the scope changes, update the affected section in the same pull request.

The class diagram in `diagrams/` stays the design source of truth. Where this plan proposes something the diagram does not have yet, it is listed in [section 10](#10-class-diagram-changes-this-plan-requires) so the diagram can be updated deliberately.

## Contents

1. [Goals and scope](#1-goals-and-scope)
2. [Where the project stands](#2-where-the-project-stands)
3. [Use cases](#3-use-cases)
4. [Architecture](#4-architecture)
5. [Display: any resolution, any aspect ratio](#5-display-any-resolution-any-aspect-ratio)
6. [Physics](#6-physics)
7. [Collisions](#7-collisions)
8. [Animation, effects and audio](#8-animation-effects-and-audio)
9. [Assets and data formats](#9-assets-and-data-formats)
10. [Class diagram changes this plan requires](#10-class-diagram-changes-this-plan-requires)
11. [Team structure](#11-team-structure)
12. [Phases and milestones](#12-phases-and-milestones)
13. [Testing strategy](#13-testing-strategy)
14. [Planned extensions](#14-planned-extensions)
15. [Open decisions](#15-open-decisions)
16. [Risks](#16-risks)

---

## 1. Goals and scope

Build a 2D side-scrolling platformer in the style of Super Mario Bros that:

- feels like a Mario game (same kind of movement, jumping and stomping) but with **snappier controls**;
- looks correct on **any monitor**: 16:9, 16:10, 4:3, 5:4, ultrawide, any resolution, any refresh rate;
- has animations, visual effects and sound;
- keeps the architecture rules from the README: three projects, a Logic API made only of interfaces and enums, UI without game logic, Logic → UI communication through the Observer pattern, unit tests on the logic;
- can grow later (costumes, a costume menu, a level editor) without rewriting the core.

### Scope tiers

| Tier | Content |
|---|---|
| **MVP** (must exist at the first milestone) | Main menu → play → pause → game over / level complete. One complete level. Player: walk, run, variable jump, Small and Big forms. Goomba. Coins, brick blocks, question blocks, mushroom. Lives, score, HUD. Flagpole. Scalable display. Sound effects. Unit tests for physics, collisions, rules, level parsing and observer notifications. |
| **Target** (same milestone if time allows) | Koopa with shell, Fire Flower and fireballs, several levels with level select, profiles with saved progress, settings page (display, volume, key bindings), music, particle effects. |
| **Extensions** (after the first milestone) | Costumes and a costume selection menu, level editor, gamepad support, more enemies and power-ups. See [section 14](#14-planned-extensions). |

The class diagram describes the Target tier. The MVP implements a subset of it; nothing in the MVP should block the rest.

---

## 2. Where the project stands

State after `feature/phase-1-2-foundations` (24 Nov 2026):

| Area | State |
|---|---|
| Repository, build, dependencies | Done. `VallE.sln` with `VallE.Logic`, `VallE.UI`, `VallE.Tests`; vcpkg manifest (SFML 3.1.0, GoogleTest 1.18.0). Debug and Release build with no warnings. |
| Logic API | Done: interfaces and enums only; `Version.h/.cpp` removed. |
| Logic | Fixed-step loop (1/120 s), `PhysicsConfig`, `PhysicsBody`, `PhysicsSystem`, `CollisionSystem` (per-axis AABB, corner correction, one block per bump, level edges, pit), `TileMap`, `Level`, `LevelLegend`, `LevelParser`, `Entity`, `IGameContext`, `EntityFactory`, `Block`, `Player` (walk, run, skid, variable jump, coyote time, jump buffer, Small form), pause, pit death with respawn, flagpole completes the level. |
| UI | `Application`, `DisplayManager` (window from the desktop size, F11 fullscreen, vsync, resize), `ViewportLayout`, `SceneManager` / `IScene` (main menu, settings, game, pause overlay), `UiCanvas` + `Label` + `MenuList`, `InputMapper` (default bindings, rebindable), `AssetManager`, `Camera`, `EntityRenderer` (placeholder shapes), procedural `TileMapRenderer`. |
| Level | `VallE.UI/assets/levels/1-1.txt` (160 columns: blocks, pipes, pits, stairs, flagpole). |
| Phase 3 gameplay | `Goomba`, `Coin`, `Mushroom`, block contents (`Block::OnBumped`: coin, mushroom, brick breaking when Big), Big form, stomp vs side hit, damage and 2 s invincibility, death pause in Logic, scoring (`Points`), entity spawn and removal events. UI: `HudObserver` (score, coins, lives), placeholder shapes for the new entities, invincibility blink. |
| Phase 3 menus and saved data | API `IPreferences`, `IProfileManager` / `IProfile`, `ILevelCatalog`, `IGame::GetLevelIndex`; Logic `KeyValueFile` (versioned, atomic save), `Preferences`, `ProfileManager`, `Profile`, `LevelCatalog`. UI: main menu (Start Game, Select Level, Profiles, Options, About, Quit), `MenuPageScene` base for `SettingsScene` (volumes, fullscreen, FPS counter), `ControlsScene` (rebinding), `ProfilesScene`, `LevelSelectScene`, `AboutScene`; synthesized audio (`SoundSynthesizer`, `AudioPlayer`, `AudioObserver`); FPS counter. Data in `%APPDATA%\VallE\preferences.txt` and `profiles.txt`. |
| Phase 3 Target tier | `Enemy` base (shared by `Goomba` and `Koopa`: knock-out, turning away from each other), `Koopa` (shell, kick, sliding shell knocks out enemies, wakes up), `PowerUp` base (rising out of the block; the Fire Flower is a plain `PowerUp`), `Mushroom`, `Fireball` (Fire form, at most two at once), level timer (`IGame::GetRemainingTime`, `IGameObserver::OnTimeChanged`, death at zero, time bonus), entity-entity collisions, a bumped block knocks out the enemy on it, the player hitbox grows only when there is room and is small while crouching, stomps before landing double their points (`IGameContext::ReportEnemyStomped`), `IGameObserver::OnLevelStarted` (the music starts again after a death). UI: `EffectsObserver` (floating score numbers, brick debris, fireball sparks), time on the HUD, placeholder shapes for Koopa, Fire Flower, fireballs and the Fire form. A Koopa and a Fire Flower block (`F`) in 1-1. |
| Tests | 211 tests in 23 suites (4 Dec): the above plus entity rules (`EntityTests`), game-level scenarios (stomp, death pause, coin, mushroom, brick) and saved data (`SaveDataTests`: key-value file, preferences, profiles, level catalog), and the window-free UI classes (`ViewportLayoutTests`, `CameraTests`, `AnimationTests`, `PixelArtTests`). |
| Class diagram | v2 in `diagrams/` (2 Dec, split into 5 diagrams on 4 Dec), redrawn from the code: every class, interface and enum of the API, the Logic internals, the UI and the tests, with their relationships. API and Logic show every member; the UI shows the key operations. Interface operations appear only on the interface, and fields drawn as association ends are not repeated as attributes. Filled boxes are the public API (blue interfaces, green enums); interfaces and enums outside it have only a coloured border. One overview (packages and main classes) plus 4 detailed diagrams: API, Logic and Tests, UI Application and Scenes, UI Rendering and Audio; each exported to its own PDF. |
| Use Case diagram | Drawn in `diagrams/` ("Use Case Diagram - Vall-E") from [section 3](#3-use-cases), checked against the code. |
| Team | Roles R1–R4 not assigned yet ([section 11](#11-team-structure)); decisions D1–D8 applied as recommended, to be confirmed ([section 15](#15-open-decisions)). |

The two risks noted in v1 are resolved: the menus now share one UI foundation (`SceneManager`, `UiCanvas`, widgets), and the window size comes from the desktop mode instead of a hardcoded 1920×1080, with the toggle in `DisplayManager`.

---

## 3. Use cases

There is a single actor: the **Player**. The diagram below is the specification of the UML Use Case diagram in `diagrams/` ("Use Case Diagram - Vall-E"). Checked against the code: UC-09 (FPS counter) and UC-22 (crouch) were added because the game has them; UC-30 is implemented as the character selector on the main menu; UC-31 and UC-32 are still planned and drawn grey.

```mermaid
flowchart LR
    player(["Player"])

    subgraph system["Vall-E - Super Mario Bros"]
        direction TB

        subgraph menus["Menus"]
            uc01(["UC-01 Manage profiles"])
            uc02(["UC-02 Start game"])
            uc03(["UC-03 Select level"])
            uc04(["UC-04 Configure settings"])
            uc05(["UC-05 Change display mode"])
            uc06(["UC-06 Adjust volume"])
            uc07(["UC-07 Rebind keys"])
            uc08(["UC-08 Quit game"])
            uc09(["UC-09 Show FPS counter"])
            uc30(["UC-30 Choose character"])
        end

        subgraph gameplay["Gameplay"]
            uc10(["UC-10 Play level"])
            uc11(["UC-11 Move character"])
            uc12(["UC-12 Jump"])
            uc13(["UC-13 Run"])
            uc14(["UC-14 Throw fireball"])
            uc15(["UC-15 Collect coin"])
            uc16(["UC-16 Collect power-up"])
            uc17(["UC-17 Hit block"])
            uc18(["UC-18 Defeat enemy"])
            uc19(["UC-19 Pause and resume"])
            uc20(["UC-20 Complete level"])
            uc21(["UC-21 Retry after losing"])
            uc22(["UC-22 Crouch"])
        end

        subgraph planned["Planned extensions"]
            uc31(["UC-31 Edit level"])
            uc32(["UC-32 Play custom level"])
        end
    end

    player --- uc01
    player --- uc02
    player --- uc04
    player --- uc08
    player --- uc10
    player --- uc19
    player --- uc21
    player --- uc30
    player --- uc31

    uc02 -. "include" .-> uc10
    uc03 -. "extend" .-> uc02
    uc05 -. "extend" .-> uc04
    uc06 -. "extend" .-> uc04
    uc07 -. "extend" .-> uc04
    uc09 -. "extend" .-> uc04
    uc10 -. "include" .-> uc11
    uc12 -. "extend" .-> uc11
    uc13 -. "extend" .-> uc11
    uc14 -. "extend" .-> uc11
    uc22 -. "extend" .-> uc11
    uc15 -. "extend" .-> uc10
    uc16 -. "extend" .-> uc10
    uc17 -. "extend" .-> uc10
    uc18 -. "extend" .-> uc10
    uc20 -. "extend" .-> uc10
    uc32 -. "extend" .-> uc31
```

Reading the arrows: `A include B` means B always happens as part of A. `B extend A` means B is optional or conditional behaviour added to A, and the arrow points from the extension to the base.

Things that are deliberately **not** use cases: collision detection, enemy movement, observer notification, HUD display. They are internal mechanisms or passive output, not goals of the actor.

### Traceability: use case → API → scene

Every use case must have an entry point in the Logic API (a command) or be purely a UI concern. This table is the check that the Use Case and Class diagrams agree.

| ID | Use case | Command (UI → Logic) | Events (Logic → UI) | UI scene |
|---|---|---|---|---|
| UC-01 | Manage profiles | `IProfileManager` create / select / delete | – | Profile select |
| UC-02 | Start game | `IGame::Produce(levelPaths)` | `OnStatusChanged(Running)` | Main menu |
| UC-03 | Select level | `ILevelCatalog` queries | – | Level select |
| UC-04 | Configure settings | `IPreferences` get / set / save | – | Settings |
| UC-05 | Change display mode | – (UI only) | – | Settings, hotkey |
| UC-06 | Adjust volume | – (UI only) | – | Settings |
| UC-07 | Rebind keys | – (UI only, stored via `IPreferences`) | – | Settings |
| UC-08 | Quit game | – (UI only) | – | Main menu |
| UC-09 | Show FPS counter | – (UI only, stored via `IPreferences`) | – | Settings |
| UC-10 | Play level | `IGame::Update(deltaTime)` | all gameplay events | Game |
| UC-11 | Move character | `PressAction` / `ReleaseAction(MoveLeft, MoveRight)` | – (position is polled) | Game |
| UC-12 | Jump | `PressAction(Jump)` | `OnPlayerJumped` | Game |
| UC-13 | Run | `PressAction(Run)` | – | Game |
| UC-14 | Throw fireball | `PressAction(Fire)` | `OnEntitySpawned` | Game |
| UC-15 | Collect coin | – (result of a collision) | `OnCoinCollected`, `OnScoreChanged` | Game |
| UC-16 | Collect power-up | – (result of a collision) | `OnPlayerFormChanged`, `OnEntityRemoved` | Game |
| UC-17 | Hit block | – (result of a collision) | `OnBlockHit`, `OnEntitySpawned` | Game |
| UC-18 | Defeat enemy | – (result of a collision) | `OnEnemyDefeated`, `OnScoreChanged` | Game |
| UC-19 | Pause and resume | `PressAction(Pause)` | `OnStatusChanged(Paused / Running)` | Pause overlay |
| UC-20 | Complete level | – (reaching the flagpole); then `IGame::StartNextLevel()` if `HasNextLevel()` (score, coins, lives and form carry over) | `OnStatusChanged(LevelCompleted)`, then `OnStatusChanged(Running)` | Level complete |
| UC-21 | Retry after losing | `IGame::Restart()` (new run from the first level, counters reset) | `OnPlayerDied`, `OnStatusChanged(GameOver)` | Game over |
| UC-22 | Crouch | `PressAction` / `ReleaseAction(Crouch)` | – (action and hitbox are polled) | Game |
| UC-30 | Choose character | `IProfileManager::SetActiveCharacter` (the active profile keeps the index) | – | Main menu (character selector) |
| UC-31 | Edit level | `ILevelEditor` | – | Level editor |
| UC-32 | Play custom level | `IGame::Produce({customLevelPath})` | as UC-10 | Level editor, Game |

Of these, only the planned `ILevelEditor` is not in the class diagram yet; see [section 10](#10-class-diagram-changes-this-plan-requires).

---

## 4. Architecture

### 4.1 Projects and dependency rules

As in the README:

```
VallE.UI    -> VallE.Logic (public include/ only)
VallE.Tests -> VallE.Logic (include/ and src/)
VallE.Tests -> VallE.UI    (src/: only the window-free classes ViewportLayout, Camera, AnimationClip, Animator,
                            PixelArt, PlayerAnimation, PlayerFrames, UiIcons, compiled into the tests)
VallE.Logic -> nothing
```

### 4.2 The three channels between UI and Logic

| Channel | Direction | Mechanism | Used for |
|---|---|---|---|
| Commands | UI → Logic | method calls on `IGame` | input actions, update, restart |
| State queries | UI → Logic | getters on `IGame`, `IEntity`, `IPlayer`, `ILevel` | everything drawn every frame (positions, sizes, tiles) |
| Events | Logic → UI | `IGameObserver` | discrete things that happen: a jump, a coin, a death, a status change |

Rule of thumb: state that changes continuously is polled; things that happen once are events.

### 4.3 UI structure

`main.cpp` only creates an `Application` and calls `Run()`. Everything else lives in classes:

| Class | Responsibility |
|---|---|
| `Application` | Owns the window, the scene manager and the shared services; runs the frame loop. |
| `DisplayManager` | Window creation, windowed / fullscreen switching, resize handling, vsync. |
| `ViewportLayout` | Pure math: from window size to world view, UI view and letterbox rectangle; screen ↔ world conversion. No SFML types, so it stays testable. |
| `SceneManager`, `IScene` | Stack of scenes: main menu, profile select, level select, settings, game, pause overlay, game over. Later: costume select, level editor. `IScene` is a UI-internal interface. |
| `UiCanvas` and widgets (`Button`, `Label`, `Slider`, `MenuList`) | Resolution-independent layout with anchors. One implementation shared by every menu. |
| `InputMapper` | Physical keys (later: gamepad) → `EInputAction`, with rebindable bindings. |
| `AssetManager` | Loads and caches textures, fonts, sounds; resolves paths relative to the executable. |
| `Renderer`, `TileMapRenderer`, `EntityRenderer`, `Camera` | Draw the level and the entities from the Logic queries. |
| `SpriteAtlas`, `AnimationClip`, `Animator`, `SkinRegistry` | Animation system ([section 8](#8-animation-effects-and-audio)). |
| `HudObserver`, `AudioObserver`, `EffectsObserver` | Concrete observers. |

### 4.4 Frame loop

```
each frame:
    poll window events      -> DisplayManager (resize, close), InputMapper -> IGame::PressAction / ReleaseAction
    scene.Update(frameTime) -> IGame::Update(frameTime)      (Logic runs 0..n fixed steps internally)
    scene.Draw()            -> world view, then UI view
    window.display()        (vsync)
```

### 4.5 Time and determinism

- Logic advances in **fixed steps of 1/120 s** using an accumulator inside `Game::Update`. Physics constants are expressed per second, so the step rate can change without retuning.
- The frame time passed in is clamped (0.1 s) so a debugger pause or a window drag does not cause a burst of steps.
- Logic never reads the clock, the screen size or a global random generator. Time comes in through `Update`; randomness, if needed, comes from a seeded generator owned by `Game`. This is what makes the logic unit-testable.
- Presentation uses vsync. Because the logic step is fixed, the game behaves identically on 60, 75, 120, 144 and 240 Hz monitors.

---

## 5. Display: any resolution, any aspect ratio

### 5.1 Principles

1. **Logic works in world units, never in pixels.** One world unit is one tile. Positions, sizes, speeds and level dimensions are all in tiles.
2. **Logic does not know the screen exists.** No rule may depend on what is visible. Enemies activate by distance from the player (a constant in tiles), not by being "on screen".
3. **Sprites have a world size, not a pixel size.** The drawn size comes from the entity size in world units plus the sprite's own metadata. Each atlas declares its `pixelsPerTile`, so 16 px art and 64 px art both work without code changes.
4. **UI code never uses absolute pixel coordinates.** Menus and HUD are laid out on a virtual canvas with anchors.

### 5.2 World view policy: fixed height, flexible width

The visible world is always **15 tiles tall**. The visible width follows the window's aspect ratio, clamped to a supported range; outside that range, black bars are added.

```
worldHeight   = 15 tiles
aspect        = windowWidth / windowHeight
clampedAspect = clamp(aspect, 4/3, 21/9)
worldWidth    = worldHeight * clampedAspect          // 20 to 35 tiles

if aspect > 21/9:  pillarbox (bars left and right)
if aspect < 4/3:   letterbox (bars top and bottom)
```

| Window | Aspect | Visible world (tiles) | Pixels per tile | Bars |
|---|---|---|---|---|
| 1280×720 | 16:9 | 26.7 × 15 | 48 | none |
| 1366×768 | ≈16:9 | 26.7 × 15 | 51.2 | none |
| 1920×1080 | 16:9 | 26.7 × 15 | 72 | none |
| 2560×1440 | 16:9 | 26.7 × 15 | 96 | none |
| 3840×2160 | 16:9 | 26.7 × 15 | 144 | none |
| 1920×1200 | 16:10 | 24 × 15 | 80 | none |
| 1024×768 | 4:3 | 20 × 15 | 51.2 | none |
| 1280×1024 | 5:4 | 20 × 15 | 64 | 32 px top and bottom |
| 2560×1080 | ≈21:9 | 35 × 15 | 72 | 20 px left and right |
| 3440×1440 | ≈21:9 | 35 × 15 | 96 | 40 px left and right |
| 5120×1440 | 32:9 | 35 × 15 | 96 | 880 px left and right |

Consequences for level design:

- A wider screen shows more of the level ahead. Levels must be playable with only 20 tiles visible; nothing essential may require seeing further.
- Levels narrower than the view are centred. The camera clamps to the level bounds.
- Bars are filled with the level's background colour or a decorative border rather than plain black where possible.

Fallback if this proves too costly: fixed 16:9 world view with bars on every other aspect ratio. `ViewportLayout` isolates the choice, so switching is a local change.

### 5.3 Pixel-art quality at non-integer scales

With 16 px tiles, 1080p gives 4.5 screen pixels per art pixel, which is not an integer. Scaling pixel art by a non-integer factor makes pixels uneven and causes shimmer when the camera moves. Two stages:

- **Stage 1 (vertical slice):** one world `sf::View`, textures with smoothing off, camera position snapped to the screen pixel grid. Simple; slightly uneven pixels at non-integer scales.
- **Stage 2 (polish):** render the world into an `sf::RenderTexture` at the next integer scale, then draw that texture to the window with smoothing on. Pixels stay even at any window size.

A "pixel-perfect" setting (integer scale only, bars around) can be added to the settings page later; `ViewportLayout` already has the information.

### 5.4 UI canvas

- Menus and HUD draw in a second view, the **UI canvas**: 1080 virtual units tall, width following the window's aspect ratio. A 48-unit title is the same fraction of the screen on every monitor.
- Widgets are positioned by **anchor** (top-left, top-centre, centre, bottom-right, …) plus an offset in virtual units, with a safe margin from the edges.
- Font textures use smoothing; world sprites do not.
- The HUD anchors to the visible world area, not to the window, so it never sits on a black bar.

### 5.5 Window modes

- **Windowed:** default size derived from the desktop mode (for example 75% of the desktop height at 16:9), never a hardcoded resolution. The window is resizable with a minimum size. A resize event recomputes both views.
- **Fullscreen:** desktop resolution (`sf::VideoMode::getDesktopMode()`), no mode switching.
- Toggle hotkey plus an option in the settings page; the chosen mode and window size are saved in the preferences.
- Vsync on by default instead of a fixed frame limit.

### 5.6 Manual test matrix

UI code is not covered by unit tests, so each display change is checked against this list before merging:

- window sizes: 1280×720, 1366×768, 1920×1080, 1920×1200, 1280×1024, 2560×1080 (resize the window to those sizes if the monitor is not available);
- free resizing by dragging, including very narrow and very wide windows;
- windowed ↔ fullscreen, several times in a row;
- Windows display scaling at 125% and 150%;
- a monitor above 60 Hz if one is available.

---

## 6. Physics

### 6.1 Model

Arcade physics, not a rigid-body simulation. Each entity has a `PhysicsBody` (position, velocity, size, grounded flag). Each fixed step:

```
1. read input state            -> target acceleration
2. velocity += acceleration * dt        (ground or air values, gravity depends on jump state)
3. clamp velocity                       (max walk / run speed, terminal fall speed)
4. position.x += velocity.x * dt -> resolve tile collisions on X
5. position.y += velocity.y * dt -> resolve tile collisions on Y, update grounded
6. resolve entity-entity collisions
```

Coordinates: origin at the top-left of the level, +X right, +Y down, units are tiles. An entity's position is the top-left corner of its hitbox. When the player changes form, the bottom edge stays fixed.

### 6.2 Tuning values

The reference column is the original Super Mario Bros, converted from its internal units (60 frames per second, 16 px tiles) and rounded. These are community-documented approximations, useful as a baseline. The second column is our **starting point** for a snappier feel; final values come from playtesting.

| Parameter | SMB reference | Vall-E starting value | Effect of the change |
|---|---|---|---|
| Max walk speed | 5.9 tiles/s | 6.0 tiles/s | same |
| Max run speed | 9.6 tiles/s | 9.5 tiles/s | same |
| Walk acceleration | 8.4 tiles/s² | 14 tiles/s² | full walk speed in ≈0.4 s instead of ≈0.7 s |
| Run acceleration | 12.5 tiles/s² | 20 tiles/s² | faster build-up |
| Release deceleration | 11.4 tiles/s² | 16 tiles/s² | shorter slide when letting go |
| Skid (reverse) deceleration | 22.9 tiles/s² | 40 tiles/s² | quick turnarounds |
| Air control | reduced | 85% of ground acceleration | responsive in the air |
| Jump velocity (standing) | 15 tiles/s | 16 tiles/s | ≈4 tiles high |
| Jump velocity (at run speed) | 18.75 tiles/s | 18.5 tiles/s | ≈5.3 tiles high |
| Gravity while rising, jump held | 28 tiles/s² | 32 tiles/s² | slightly shorter hang |
| Gravity when falling or jump released | 98 tiles/s² | 90 tiles/s² | fast fall, as in the original |
| Terminal fall speed | ≈17 tiles/s | 17 tiles/s | same |
| Coyote time | none | 0.08 s | a jump still works just after leaving a ledge |
| Jump buffer | none | 0.10 s | a jump pressed just before landing still triggers |
| Stomp bounce | – | 12 tiles/s (16 with jump held) | – |

Variable jump height comes from the two gravity values: releasing the jump button while rising switches to the stronger gravity. Jump height is `v² / (2 · g)`: 16² / (2 · 32) = 4 tiles.

### 6.3 Implementation rules

- All values live in one internal `PhysicsConfig` in `VallE.Logic/src`. No physics number appears anywhere else.
- Integration is semi-implicit Euler (velocity first, then position), at the fixed step.
- At 120 steps per second the largest displacement per step is 17 / 120 ≈ 0.14 tiles, smaller than any hitbox, so entities cannot pass through a tile and no swept collision test is needed. If the step rate is ever lowered, this must be rechecked.
- Coyote time and jump buffering are timers in the player's input handling, in Logic, so they are testable.
- Enemies use the same `PhysicsBody` and gravity with their own constant walk speed.

---

## 7. Collisions

### 7.1 Tiles

- All hitboxes are axis-aligned rectangles (AABB). The level is a grid of tiles one unit wide.
- Resolution is per axis: move on X and push out of solid tiles, then move on Y and push out. Only the cells the hitbox overlaps are tested.
- Landing on a tile sets `isGrounded`; hitting a ceiling zeroes upward velocity; hitting a wall zeroes horizontal velocity.

### 7.2 What makes it feel snappy and fair

| Rule | Detail |
|---|---|
| Forgiving hitboxes | Hitboxes are narrower than the sprite (about 12 of 16 art pixels wide for the player; enemies slightly smaller than their sprite). |
| Corner correction | If the player's head clips the corner of a block by at most 0.25 tiles while rising, nudge the player sideways instead of stopping the jump. |
| One block per bump | When the head touches two blocks, only the one closer to the player's centre is hit. |
| Stomp test | A collision with an enemy is a stomp if the player is moving down and the player's feet were above the enemy's vertical midpoint in the previous step. Anything else damages the player. |
| Invincibility window | About 2 s after taking damage, during which enemy contact is ignored. |
| Pit death | Falling more than 2 tiles below the level kills the player. |

### 7.3 Entities

- `CollisionSystem::ResolveEntityCollisions` tests pairs among **active** entities only. An entity is active when it is within a fixed distance of the player (constant in tiles, larger than the widest supported view). This is the only "culling" rule in Logic and it does not depend on the screen.
- The collision side (`ECollisionSide`) decides the outcome; each entity type implements its reaction in `OnCollision`, reporting results through `IGameContext`.
- Backtracking is allowed: the player can walk left as far as the level start. There is no camera-based wall, because Logic has no camera.

### 7.4 Not in the first version

Slopes, one-way platforms, moving platforms, swimming. The per-axis AABB design does not prevent adding the first three later.

---

## 8. Animation, effects and audio

### 8.1 Division of responsibility

- **Logic decides what is happening; UI decides how it looks.** Logic exposes state (form, action, facing, entity state); the UI maps state to animation clips.
- **If the duration of an animation affects gameplay, the timer lives in Logic.** Example: the short freeze while the player grows or shrinks, the delay before a level restarts after death. The UI only mirrors it.
- Purely visual motion (squash and stretch, particles, screen shake, score pop-ups) lives entirely in the UI.

### 8.2 Animation system (UI)

| Piece | Role |
|---|---|
| `SpriteAtlas` | One texture plus metadata: frame rectangles, `pixelsPerTile`, pivot per frame. |
| `AnimationClip` | Named sequence of frames with durations and a loop flag (`idle`, `walk`, `run`, `skid`, `jump`, `fall`, `grow`, `die`, …). |
| `Animator` | Per visible entity: current clip, elapsed time, current frame. Walk and run playback speed scales with horizontal speed. |
| `EntityRenderer` | Keeps one `Animator` per entity id, picks the clip from the entity's type and state, draws the frame at the entity's world position and size. |
| `SkinRegistry` | Maps a skin id to an atlas. All player skins share the same clip names, which is what makes costumes a data-only feature. |

To support this, the API needs a stable entity id and an explicit state ([section 10](#10-class-diagram-changes-this-plan-requires)): the UI should not guess "skidding" or "shell" from position changes.

### 8.3 Effects (UI, driven by events)

A new observer, `EffectsObserver`, turns events into visuals:

| Event | Effect |
|---|---|
| `OnBlockHit` | block bump animation; brick debris particles when it breaks |
| `OnCoinCollected` | coin pop above the block, sparkle |
| points awarded | floating score number at the location |
| `OnEnemyDefeated` | squash or flip-and-fall, depending on how it was defeated |
| `OnPlayerFormChanged` | grow / shrink flicker |
| `OnPlayerDied` | death animation, music stop |
| `OnPlayerJumped`, landing | dust puff |

This also gives a consumer to the events that currently have none in the class diagram.

### 8.4 Audio (UI)

`AudioObserver` plays sound effects on events and switches music on `OnStatusChanged`. Master, music and effects volumes come from the preferences. Sounds are loaded once through `AssetManager`.

---

## 9. Assets and data formats

### 9.1 Layout

```
assets/
  levels/        *.txt        read by Logic (path passed in by the UI)
  sprites/
    player/<skin>/atlas.png + atlas.json
    enemies/, items/, tiles/, effects/
  fonts/
  sounds/
  music/
  CREDITS.md     source and licence of every asset
```

`assets/` is copied next to the executable by a post-build step, and `AssetManager` resolves paths relative to the executable, so the game runs both from Visual Studio and from the output folder.

### 9.2 Licensing

The original Nintendo sprites, sounds and music are copyrighted. The repository uses **original or freely licensed assets** (CC0 or similar) only, each recorded in `assets/CREDITS.md`. This matters as soon as the repository becomes public.

### 9.3 Level format (Logic)

Plain text, parsed by `LevelParser` with no external library (Logic has no dependencies):

```
name=Level 1
time=300
background=overworld
---
..........................
......?B?.................
..........................
M.....G..........C....|...
##########################
```

One character per tile or entity; the legend is defined in one place in Logic (`LevelLegend`):

| Symbol | Meaning | Symbol | Meaning |
|---|---|---|---|
| `.` | empty | `M` | player start (exactly one) |
| `#` | ground | `G` | Goomba |
| `H` | hard block | `K` | Koopa |
| `P` | pipe | `C` | coin |
| `\|` | flagpole, the goal (at least one) | `B` | brick block |
| `?` | question block with a coin | `*` | question block with a mushroom |
| `F` | question block with a Fire Flower | | |

A cell that holds an entity has an empty tile. `name` is required; `time` (default 300) and `background` (default `overworld`) are optional. Errors name the line and the column. Levels are 15 rows tall and any width of at least 35 columns. The same format will be written by the level editor, with a round-trip test (parse → serialize → parse gives the same level).

### 9.4 Atlas format (UI)

JSON, the format exported by common sprite tools, parsed with a JSON library added to `vcpkg.json` and used by `VallE.UI` only. See [open decision D4](#15-open-decisions).

### 9.5 Saved data

Profiles and preferences are stored under `%APPDATA%\VallE\`, never in the repository or next to the executable. The format carries a version number so later versions can read older files.

---

## 10. Class diagram changes this plan requires

The current diagram is a good base. These are the additions and changes implied by sections 3 to 9, to be reviewed and applied to the `.vpp` in Phase 1. Everything in the API stays an interface or an enum.

**2 Dec, class diagram v2:** everything listed below that exists in the code is now drawn, so the "still to be drawn" notes are done. Classes from the v1 diagram that the code does not have were removed: `PlayerState` and its subclasses, `Item`, `BrickBlock`, `QuestionBlock`, `FireFlower`, `Renderer`, and the `PhysicsTests` and `LevelTests` suites. Still planned and not drawn: `ILevelEditor`, `LevelSerializer`, `SkinRegistry`, `ParticleSystem`.

**4 Dec, split into 5 diagrams:** one diagram with all 128 classes had too many crossing lines to read, so the `.vpp` now holds an overview (`Class Diagram - Vall-E`, packages and main classes) and 4 detailed diagrams (`- 1 API`, `- 2 Logic and Tests`, `- 3 UI Application and Scenes`, `- 4 UI Rendering and Audio`). Every class has one home diagram where its members are shown; other diagrams show it as a name-only box inside its package frame when they need it for a relationship. Each relationship is drawn once across the 4 detailed diagrams; the overview repeats the main ones. Lines are orthogonal.

**24 Nov, Phase 3 menus:** new API `IPreferences`, `IProfileManager`, `IProfile`, `ILevelCatalog`, `IGame::GetLevelIndex`; Logic `KeyValueFile`, `Preferences`, `ProfileManager`, `Profile`, `LevelCatalog`; UI `MenuPageScene`, `ControlsScene`, `ProfilesScene`, `LevelSelectScene`, `AboutScene`, `ScopedGameObserver`, `AudioPlayer`, `AudioObserver`, `SoundSynthesizer`. All still to be drawn in the `.vpp`.

**24 Nov, Phase 3 Target tier:** new API `IGame::GetRemainingTime`, `IGameObserver::OnTimeChanged`, `IGameObserver::OnLevelStarted`; Logic `Enemy` (base of `Goomba`, `Koopa`), `Koopa`, `PowerUp` (base of `Mushroom`, also the Fire Flower), `Fireball`; `IGameContext::SpawnFireball`, `IGameContext::ReportEnemyStomped`, `CollisionSystem::IsAreaFree`; UI `EffectsObserver`. All still to be drawn in the `.vpp`.

**24 Nov, Phase 3:** new Logic classes `Goomba`, `Coin`, `Mushroom`, `Points`; `IGameContext` gained the scoring, coin, enemy, form, death and spawn reports; `Entity` gained removal marking and the shared `Walk`; UI gained `HudObserver`. All still to be drawn in the `.vpp`.

**24 Nov:** the API changes (except the profile, preferences, catalog and editor interfaces), every Logic internal except `LevelSerializer` and the profile / preferences classes, and the UI classes up to `EntityRenderer` now exist in code; they still have to be drawn in the `.vpp`. Additions not listed below: `Block`, `IGameContext`, `ECollisionSide`, `LevelLegend`, `LevelInfo` / `EntitySpawn` (Logic); `SceneContext`, `PauseScene`, `Label`, `InputChange` (UI). `IScreen` became `IScene`, and the `*Screen` classes became `*Scene`.

### API (`VallE.Logic/include/VallE`)

| Change | Reason |
|---|---|
| `IEntity::GetId() : int` | Stable identity so the UI can attach an animator and effects to an entity. |
| `IEntity::GetState() : EEntityState` (new enum) | Lets the UI draw a used question block, a Koopa shell, a stomped Goomba without guessing. |
| `IPlayer::GetAction() : EPlayerAction` (new enum: Idle, Walking, Running, Skidding, Jumping, Falling, Dead, …) | Animation selection. |
| `IGameObserver::OnPointsAwarded(points, x, y)` | Floating score numbers need a location; `OnScoreChanged` has none. |
| `EInputAction`: add `Crouch` (and `Up` later for pipes) | Big-form crouch. |
| `ILevel::GetTileSize()` removed | World units are tiles, so the tile size is always 1. |
| `IGame::GetRemainingTime()` | Level timer on the HUD, if the timer is kept. |
| `ILevelCatalog` | Lists the available levels for level select. |
| `IProfileManager`, `IProfile` | Profiles: name, progress, best scores, selected costume. |
| `IPreferences` | One persistence mechanism for settings ([open decision D3](#15-open-decisions)). |
| `ILevelEditor` (extension) | Level editor commands. |

### Logic internals (`VallE.Logic/src`)

| Change | Reason |
|---|---|
| `PhysicsConfig` | Single home for all tuning values. |
| `EntityFactory` (replaces `LevelParser::CreateEntity`) | One registry from entity type to constructor, shared by the parser, block contents, and later the editor. |
| `LevelSerializer` (extension) | Inverse of `LevelParser`. |
| Player input state (jump buffer, coyote timer) | Section 6. |
| `ProfileManager`, `Preferences`, `LevelCatalog` and one shared key-value file reader/writer | Implementations of the new interfaces without duplicated parsing code. |

### UI (`VallE.UI`)

| Change | Reason |
|---|---|
| `DisplayManager`, `ViewportLayout` | Section 5. |
| `SceneManager`, `IScene` and the concrete scenes | Menus, pause, game over; costume select and editor later. |
| `UiCanvas` and widgets | Shared by every menu. |
| `AssetManager` | Central loading and caching. |
| `SpriteSheet` → `SpriteAtlas`, plus `AnimationClip`, `Animator`, `EntityRenderer`, `TileMapRenderer`, `SkinRegistry` | Section 8. |
| `EffectsObserver`, `ParticleSystem` | Section 8.3. |

### Tests

Add `ProfileTests` and `PreferencesTests`; `LevelTests` covers parsing every shipped level.

---

## 11. Team structure

Four roles, one owner each. An owner drives the area and reviews changes to it; anyone can contribute anywhere. Names are assigned by the team.

| Role | Area | Main classes | Owner |
|---|---|---|---|
| **R1 – Logic core** | API headers, `Game` loop, observer infrastructure, level loading, physics and tile collisions | `IGame`, `IGameObserver`, `Game`, `ObserverList`, `Level`, `TileMap`, `LevelParser`, `PhysicsSystem`, `PhysicsBody`, `CollisionSystem` | to assign |
| **R2 – Gameplay** | Player and its states, enemies, items, blocks, scoring and lives rules, entity collisions | `Player`, `PlayerState` and subclasses, `Enemy`, `Goomba`, `Koopa`, `Item` and subclasses, `Block` and subclasses, `Fireball`, `EntityFactory` | to assign |
| **R3 – UI platform** | Window and display scaling, scene manager, widgets, menus (main, profiles, settings, level select), input and key bindings; Logic side of profiles and preferences | `Application`, `DisplayManager`, `ViewportLayout`, `SceneManager`, `UiCanvas`, `InputMapper`, `ProfileManager`, `Preferences` | to assign |
| **R4 – Game presentation** | Rendering, camera, atlases and animation, effects, audio, HUD, assets | `Renderer`, `Camera`, `SpriteAtlas`, `Animator`, `EntityRenderer`, `EffectsObserver`, `AudioObserver`, `HudObserver`, `AssetManager` | to assign |

Shared responsibilities:

- **Tests:** everyone writes unit tests for the Logic they add. R3 and R4 own the tests of the Logic pieces they consume (profiles, preferences, level parsing, observer notifications), so test work is spread across all four.
- **Diagrams:** one owner for the Class diagram and one for the Use Case diagram. The `.vpp` file is binary and cannot be merged: only one person edits it at a time, announced in the team chat.
- **Review:** every pull request is reviewed by someone from the other side (Logic ↔ UI) when it touches the API.

How the roles avoid blocking each other:

- The API headers land first (Phase 1). After that, the UI can be developed against the interfaces before the real `Game` exists, using a small stand-in implementation of `IGame` kept in the UI project for development only.
- R1 and R2 meet at `Entity`, `IGameContext` and `CollisionSystem`; that boundary is agreed in Phase 1.
- R3 and R4 meet at `Application`, `SceneManager` and `ViewportLayout`; R3 delivers those first.

---

## 12. Phases and milestones

Dates assume the first course milestone on **Sunday 6 December 2026** and the presentation on **Wednesday 9 December 2026**.

### Phase 0 – Foundation (done)

Repository, build, dependency management, class diagram v1.

### Phase 1 – Design and foundations (11 – 15 Nov)

Goal: everyone can work in parallel without stepping on each other.

| Role | Deliverables |
|---|---|
| All | Agree on the open decisions in [section 15](#15-open-decisions). Assign the roles. |
| Diagrams | Use Case diagram drawn from [section 3](#3-use-cases). Class diagram v2 with the changes from [section 10](#10-class-diagram-changes-this-plan-requires). |
| R1 | API headers in `include/VallE` (interfaces and enums, no implementation). `Version.h` removed. `Game` skeleton that compiles. |
| R2 | `Entity`, `IGameContext`, `EntityFactory` skeletons. Level legend agreed with R1. |
| R3 | `Application`, `DisplayManager`, `ViewportLayout`, `SceneManager`, `UiCanvas` with `Button` and `Label`. `main.cpp` reduced to creating the application. Existing feature branches rebased onto this. |
| R4 | `AssetManager`. Asset source chosen, first placeholder atlas and `CREDITS.md`. Post-build copy of `assets/`. |

Exit criteria: the solution builds; an empty main menu scales correctly on the test matrix; the API compiles and is reviewed by all four.

**Status (24 Nov):** all code deliverables done. `Button` is the row of `MenuList` (one widget instead of two). Still open, and not code: the team review of the API, role assignment, confirming D1–D8, the Use Case diagram and class diagram v2 in Visual Paradigm, and a CC0 asset pack (tiles are procedural, entities are placeholder shapes, the font falls back to Arial).

### Phase 2 – Vertical slice (16 – 22 Nov)

Goal: a character that runs and jumps through a real level, on any screen.

| Role | Deliverables |
|---|---|
| R1 | Fixed-step loop, `PhysicsSystem`, tile collisions, `LevelParser`, level 1 draft. Tests: physics, tile collisions, parser. |
| R2 | `Player` movement with the values from [section 6.2](#62-tuning-values), variable jump, coyote time, jump buffer, Small state. Tests: player movement and jump heights. |
| R3 | Main menu → game → pause → back. `InputMapper` with default bindings. Windowed / fullscreen toggle through `DisplayManager`. |
| R4 | `TileMapRenderer`, `EntityRenderer` with placeholder sprites, `Camera`, world view from `ViewportLayout`. |

Exit criteria: the player can traverse level 1 with tile collisions at every size in the test matrix; movement feels right to at least three team members.

**Status (24 Nov):** all deliverables done and unit-tested; checked in the running game at 16:9, 5:4 (letterbox) and ultrawide (pillarbox). Also done early from Phase 3: pit death with respawn, the flagpole completing the level, and the level-complete / game-over messages. Still open: the full manual test matrix of section 5.6 (Windows scaling 125 % / 150 %, a monitor above 60 Hz) and the playtest by three team members.

### Phase 3 – Core gameplay (23 – 29 Nov)

Goal: the MVP is feature-complete.

| Role | Deliverables |
|---|---|
| R1 | Observer notifications end to end, game status flow (running, paused, level complete, game over), lives and restart, flagpole. Tests with `MockGameObserver`. |
| R2 | Goomba, coins, brick and question blocks, mushroom, Big state, damage and invincibility, scoring. Then Koopa and Fire Flower if time allows. Tests: stomp vs side hit, block contents, form changes. |
| R3 | Settings page (display mode, volume, key bindings), profiles and level select if in scope, persistence. Tests: profiles and preferences. |
| R4 | Animations for player and enemies, `HudObserver`, `AudioObserver`, `EffectsObserver` with the main effects. |

Exit criteria: a full run of level 1 from the main menu to level complete or game over, with HUD, sound and animations; all tests pass.

**Status (24 Nov, later):** Koopa, Fire Flower and fireballs, the level timer, `EffectsObserver` and the three `shortcut:` simplifications below are done (see section 2). Still open from R4: sprite animations.

**Status (24 Nov):** R1 and R2 done except Koopa and Fire Flower (Target tier). R3 done: settings applied at once and saved, key rebinding, profiles, level select with unlocking, about page. R4: `HudObserver` and `AudioObserver` done; the sounds and the music are synthesized in code until the asset pack (D1) arrives. Still open: `EffectsObserver` and sprite animations (asset pack and atlas format, D4). The fullscreen key stays F11 (not rebindable) so a rebinding can never lock the player out of it. `OnPlayerDied` is now sent at the moment of death; the level restarts after the death pause. Known simplifications, marked `shortcut:` in the code: an item appears on top of its block at once instead of rising out of it; growing under a low ceiling can leave the head inside a block; enemies do not collide with each other and are not knocked out by a block bumped under them.

### Phase 4 – Stabilisation (30 Nov – 4 Dec)

No new features. Bug fixing, physics tuning from playtests, test coverage, removing duplicated code, diagrams synchronised with the code and re-exported to PDF, a clean clone built and run on a second machine, Release build checked. Saturday 5 December is buffer; the milestone build is tagged `v0.1`.

### Phase 5 and later – Extensions

Picked from [section 14](#14-planned-extensions) after the first milestone.

---

## 13. Testing strategy

| Layer | Approach |
|---|---|
| Physics | Step a body for N fixed steps and assert positions and velocities within a tolerance: time to reach walk speed, jump apex height for tap and hold, terminal velocity. |
| Tile collisions | Small levels written inline as text: wall, ceiling, floor edge, corner correction, pit. |
| Entity collisions | Stomp vs side hit, shell behaviour, item pickup, block bump from below. |
| Game rules | Score, coins, lives, status transitions, restart. |
| Observer | `MockGameObserver` with `EXPECT_CALL` for each event, including order where it matters. |
| Level parsing | Every file in `assets/levels` parses and has a spawn point and a goal; malformed input is rejected with a clear error. |
| Profiles, preferences | Save and load through a temporary directory; reading an older format version. |

Rules:

- Tests are deterministic: fixed step, no real time, seeded randomness, no dependence on files outside the test's own data.
- A test asserts concrete values. A change that breaks the logic must break a test.
- Coverage on `VallE.Logic` is measured with OpenCppCoverage; target at least 80% of lines by the end of Phase 4.
- UI is verified with the manual matrix in [section 5.6](#56-manual-test-matrix).

---

## 14. Planned extensions

The point of this section is to show that the first version does not need to be rewritten for them.

### Costumes and a costume selection menu

- A costume is a **skin**: an atlas with the same clip names as the default player. It is a UI-only concept; physics and hitboxes do not change.
- `SkinRegistry` lists the skins found in `assets/sprites/player/`. The selected skin id is stored in the profile.
- `CostumeSelectScene` shows each skin with a live `Animator` preview, using the same widgets as the other menus.
- If costumes are unlockable, the unlock rule and the unlocked set are Logic (in the profile); the UI only asks.
- If a costume should ever change abilities, that becomes a new `PlayerState` in Logic, not a property of the skin.

Prepared now by: clip names as a contract, `pixelsPerTile` per atlas, no texture path hardcoded outside `AssetManager`.

### Level editor

- `LevelEditorScene` in the UI: tile and entity palette built from `ETileType` and `EEntityType`, mouse placement, scrolling, save and load.
- `ILevelEditor` in the Logic API: create or load a level, set a tile, place or remove an entity, validate (spawn point and goal exist), save. `LevelSerializer` writes the same text format `LevelParser` reads.
- "Play" in the editor is just `IGame::Produce` on the saved file.
- Custom levels live in `%APPDATA%\VallE\levels\` and appear in `ILevelCatalog`.

Prepared now by: text-based levels, `EntityFactory`, no level content in code, screen ↔ world conversion in `ViewportLayout`.

### Others

| Extension | Notes |
|---|---|
| Gamepad | Another input source for `InputMapper`; Logic is unaffected. |
| More enemies and power-ups | New `Enemy` / `Item` subclasses plus `EEntityType` values and factory entries. |
| Taller and vertically scrolling levels | `Camera` gains vertical follow; the level format already allows any height. |
| One-way and moving platforms | Extension of tile and entity collision ([section 7.4](#74-not-in-the-first-version)). |
| Best times and scores per level | Stored in the profile. |
| Continuous integration | Build and run the tests on every pull request. |

---

## 15. Open decisions

To settle in Phase 1. The recommendation is what the rest of this plan assumes. The code follows every recommendation; the Status column says where, so the team can confirm or overrule each one.

| # | Decision | Options | Recommendation | Status (24 Nov) |
|---|---|---|---|---|
| D1 | Asset source | original art; a CC0 pack; a mix | A CC0 pack for the first milestone, original art later. | Pack not chosen yet; `assets/CREDITS.md` exists. |
| D2 | Logic step rate and render interpolation | 60 or 120 steps per second; with or without interpolation | 120 steps per second, no interpolation at first. Add interpolation only if motion looks uneven on high-refresh monitors. | Applied (`PhysicsConfig::StepDuration`). |
| D3 | Where settings are persisted | `IPreferences` implemented in Logic; a separate settings file handled in the UI | `IPreferences` in Logic: one parser, testable, shared with profiles. | Applied (`Preferences` and `ProfileManager` share `KeyValueFile`). |
| D4 | Atlas metadata format | JSON with a library from vcpkg (UI only); custom text | JSON, because sprite tools export it. | Phase 3, with the first atlas. |
| D5 | Aspect ratio policy | fixed height with flexible width; fixed 16:9 with bars | Fixed height with flexible width ([section 5.2](#52-world-view-policy-fixed-height-flexible-width)). | Applied (`ViewportLayout`). |
| D6 | Fullscreen hotkey | F5 (current branch); F11; Alt+Enter | F11, the usual convention, and rebindable. | F11 applied (`DisplayManager::FullscreenKey`); kept fixed, the game actions are rebindable. |
| D7 | Level timer | keep; drop | Keep in the Target tier, not in the MVP. | Applied: the player dies at zero; the seconds left become points (`Points::TimeBonusPerSecond`). |
| D8 | MVP cut | as in [section 1](#1-goals-and-scope) | Confirm or adjust as a team. | To confirm. |

---

## 16. Risks

| Risk | Mitigation |
|---|---|
| Scope is larger than the time until the first milestone. | Tiers in [section 1](#1-goals-and-scope); Phase 4 is a feature freeze; the Target tier is dropped first. |
| Parallel UI branches duplicate or conflict. | Shared UI foundation in Phase 1 before menu work continues. |
| Physics tuning eats time. | All values in `PhysicsConfig`; tune in short playtest sessions at the end of Phases 2 and 3 only. |
| API changes ripple through both sides. | API reviewed by all four in Phase 1; later changes go through a pull request reviewed by a Logic and a UI owner. |
| The `.vpp` file cannot be merged. | One editor at a time; diagram changes in their own small pull requests. |
| The diagrams drift from the code. | The pull request template already asks for it; a full sync is a Phase 4 deliverable. |
| The build only ever ran on one machine. | A clean clone built on a second machine in Phase 1, again in Phase 4. |
| Copyrighted assets end up in the repository. | `CREDITS.md` and the rule in [section 9.2](#92-licensing). |
