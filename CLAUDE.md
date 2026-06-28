# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is **CS100 HW8: I, Zombie** — a C++ course project implementing a Plants vs. Zombies "I, Zombie" mode clone. Students fill in a provided game framework to build a playable game with OOP design.

The actual CMake C++ project lives in `attachment/`. The root directory contains Chinese-language assignment documentation (`.md` and `.pdf` files) and a reference executable under `example/`.

## Build Commands

All commands run from `attachment/` (the CMake project root):

```bash
# Configure and generate build system
cmake -S attachment -B attachment/build

# Build
cmake --build attachment/build -j

# Run the game
./attachment/build/bin/PvZ     # macOS
attachment/build/bin/Debug/PvZ.exe   # Windows (Visual Studio)

# Run reference executable (Windows)
cd example/windows && ./I-Zombie-Reference.exe
```

For VS Code: Open `attachment/` as the workspace root (the folder containing `CMakeLists.txt`). Use CMake Tools extension: `CMake: Configure` → `CMake: Build` → `CMake: Run Without Debugging`. Set `"cmake.debugConfig": { "cwd": "${workspaceFolder}/build" }` so assets resolve correctly.

## Architecture

### Framework (provided, do not modify)

The framework handles rendering (OpenGL/GLUT), input, sprite loading, and the game loop. Key classes:

- **`GameManager`** (`include/pvz/Framework/GameManager.hpp`) — Meyer's singleton. Owns the game loop (`Play()`), handles keyboard/mouse input, delegates to `WorldBase` for `Init()`/`Update()`/`CleanUp()`. Calls `ObjectBase::Update()` on all objects each tick and `ObjectBase::OnClick()` on the topmost object at click position.

- **`WorldBase`** (`include/pvz/Framework/WorldBase.hpp`) — Abstract base for the game world. Defines three pure virtuals:
  - `Init()` — called when a level starts (or restarts after loss)
  - `Update()` — called every tick (~30 FPS), returns `LevelStatus::{ONGOING, WINNING, LOSING}`
  - `CleanUp()` — called when the level ends; must destroy all objects, no leaks

- **`ObjectBase`** (`include/pvz/Framework/ObjectBase.hpp`) — Abstract base for every visible/interactive thing in the game. Non-copyable, non-movable. Key inherited properties (set via constructor, not stored again in subclasses): `imageID`, `x`, `y`, `layer`, `width`, `height`, `animID`. Pure virtuals: `Update()`, `OnClick()`. Key methods: `MoveTo()`, `ChangeImage()`, `PlayAnimation()`, `GetX()`, `GetY()`, `GetWidth()`, `GetHeight()`, `GetCurrentAnimation()`.

- **`SpriteManager`** (`include/pvz/Framework/SpriteManager.hpp`) — Meyer's singleton. Loads sprite sheets defined in `SpriteManager.cpp` and provides textures/`SpriteInfo` by `ImageID`+`AnimID`.

- **`TextBase`** (`include/pvz/Framework/TextBase.hpp`) — For rendering text on screen. Unlike `ObjectBase`, texts are NOT stored in `GameWorld`'s object list (they don't need per-tick `Update()`).

- **`utils.hpp`** (`include/pvz/utils.hpp`) — All game constants: `WINDOW_WIDTH`/`HEIGHT`, `GAME_ROWS`/`COLS`, lawn grid dimensions, `ImageID` enum, `AnimID` enum, `LayerID` enum (7 layers, lower values render on top), `LevelStatus` enum, `MS_PER_FRAME` (33ms ≈ 30 FPS), `randInt()`, and `ASSET_DIR` auto-discovery.

### Student Implementation

Students implement these files (currently stubs):

- **`GameWorld`** (`include/pvz/GameWorld/GameWorld.hpp`, `src/GameWorld/GameWorld.cpp`) — Inherits `WorldBase`. Must implement `Init()`, `Update()`, `CleanUp()`. Stores all `GameObject`s in a `std::list<std::shared_ptr<GameObject>>` (recommended; `std::list` supports insertion/deletion during iteration). Also stores game state: sun count, which zombie card is selected, brain status per row, red-line progress, etc.

- **`GameObject`** (`include/pvz/GameObject/GameObject.hpp`, `src/GameObject/GameObject.cpp`) — Inherits `ObjectBase`. Abstract intermediate base for all game entities. Students add shared members here (HP, state flags like "is dead", virtual methods like `IsZombie()`, `IsPlant()`, `TakeDamage()`).

- **Concrete GameObject subclasses** (students create these): Background, Sun, Brain, Zombie (Regular/Conehead/Buckethead/PoleVaulter/Bungee), Plant (Sunflower/Peashooter/Wallnut/Repeater/RedRepeater), Pea, RedPea, ZombieCard, DeploymentZone, RedLine, ProgressMeter, etc.

### Game Loop Flow

1. `GameManager::Play()` creates window, shows title screen
2. On Enter press: calls `m_world->Init()`, then enters the main loop
3. Main loop each tick: processes input → `m_world->Update()` → render all `ObjectBase`s by layer → swap buffers
4. When `Update()` returns non-`ONGOING`: calls `m_world->CleanUp()`, shows game over screen

### OOP Design Rules (assignment-enforced)

These are core constraints the student's code must follow:

- **Never** use `dynamic_cast` or type-checking to determine an object's concrete type. Use virtual functions that express a category or behavior (e.g., `IsZombie()`, `IsPlant()`, `CanBeEaten()`).
- Object "death" is done by marking (e.g., `m_isDead = true`), never by self-deletion. `GameWorld::Update()` sweeps the list and removes dead objects.
- `GameWorld` must NOT expose its object list or iterators publicly. Objects communicate with `GameWorld` via `shared_from_this()` and `GameWorld`'s public methods.
- Member variables should be `private` with accessors/mutators, not `public`.
- Use `shared_from_this()` (from `std::enable_shared_from_this`) instead of raw `this` when an object needs to pass a pointer to itself to `GameWorld`.

### Adding New Source Files

Each new subdirectory needs:
1. A `CMakeLists.txt` with `add_library(YourLib STATIC YourFile.cpp ...)`
2. `target_link_libraries(YourLib DependencyLib1 DependencyLib2)` for any dependencies
3. `target_include_directories(YourLib PUBLIC ${CMAKE_SOURCE_DIR}/include)` if needed
4. Add `add_subdirectory(src/YourDir/)` to the root `CMakeLists.txt`

All `#include` paths start from `pvz/` since `include_directories(${CMAKE_SOURCE_DIR}/include)` is set in the root CMakeLists. Example: `#include "pvz/Framework/ObjectBase.hpp"`.

### Dependencies

- **freeglut** (bundled in `third_party/`) — OpenGL Utility Toolkit for windowing/input
- **SOIL** (bundled in `third_party/`) — Simple OpenGL Image Library for loading PNG textures
- C++17, CMake ≥ 3.16

### Layer Rendering Order

`MAX_LAYERS = 7`. Lower numeric layer = rendered later = appears on top. Defined in `utils.hpp`:
- Layer 0: SUN (on top)
- Layer 1: ZOMBIES
- Layer 2: PROJECTILES
- Layer 3: PLANTS
- Layer 4: COOLDOWN_MASK
- Layer 5: UI
- Layer 6: BACKGROUND (bottom)

### Key Coordinates (from utils.hpp)

- Window: 800×600 pixels, origin at bottom-left
- Lawn grid: 5 rows × 9 columns, each cell 80×100 pixels, starting at center (75, 75)
- `FIRST_ROW_CENTER = 75`, `FIRST_COL_CENTER = 75`
- Zombie cards aligned at y = `WINDOW_HEIGHT - 44` (near top)
- Sun counter at (58, WINDOW_HEIGHT - 82)

### Sprite Animation

Sprites use sprite sheets (single image containing all animation frames). `SpriteManager.cpp` hard-codes the mapping from `(ImageID, AnimID)` to `SpriteInfo` (filename, total dimensions, frame dimensions, columns, frame count). To add custom art: add an entry in `SpriteManager.cpp` and a new `ImageID`/`AnimID` value in `utils.hpp`.
