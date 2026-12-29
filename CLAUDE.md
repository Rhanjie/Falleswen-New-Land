# Falleswen: New Land

Isometric RTS inspired by Stronghold and Empire Earth. C++17, SFML 2.6, Lua through sol2, CMake.

## Working rules

- Small steps and small changes. Change only what the task needs, without refactoring along the way.
- Read the relevant code before changing it. Do not guess names, signatures or behaviour.
- Explain why a solution works, not only what to change.
- Separate facts checked in the code from assumptions. Do not claim that something works if it was not run.
- Add new dependencies only after agreement, with a licence that allows selling the game.

## Code

- Classes in `PascalCase`, methods, fields and variables in `camelCase`, 4 spaces for indentation. In older files, follow their existing style.
- New code: `std::unique_ptr` for the owner of an object, no new `new` or `delete`.
- Code must compile with MSVC and GCC. Include the headers you use and match the letter case in paths.
- Game state, SFML and Lua only on the main thread.
- Comment only when a name is not enough.

## Git

- `master`: stable releases. `development`: integration branch, changes go in through PRs.
- Working branches start from `development`: `Feature/...`, `Fix/...`, `Refactor/...`, with an English PascalCase name, e.g. `Feature/ProjectSetup`.
- Commits in English, one short sentence, no prefixes and no period at the end. Start with an imperative verb: `Add`, `Fix`, `Update`, `Improve`, `Remove`, `Move`, e.g. `Add project guidelines for claude`.
- No `--force`, `reset --hard` or `clean -fd` without the owner's approval.

## Code map (`source/`)

| Directory | Role |
|---|---|
| `main.cpp`, `GameManager` | Game startup and main loop, stage switching |
| `stages/` | Stages: menu and gameplay |
| `maps/` | Map, generator, tiles, rendering |
| `maps/objects/` | Objects, buildings, plants, people |
| `maps/objects/people/tasks/` | Unit tasks (go, gather, wait) |
| `players/` | Player data, enemy, mouse handling |
| `utilities/pathfinding/` | Algorithms behind `IPathfinding`, selected in `PathfindingMediator` |
| `utilities/graphics/ResourceManager` | Textures and Lua scripts |
| `userInterface/` | Custom UI library (immediate mode) |
| `gui/hud/` | HUD, minimap, research |

Object definitions in Lua: `assets/scripts/resources/`.

## Pitfalls

- `master` starts in pathfinding test mode and skips the menu.
- `Logger::error` prints nothing, so Lua errors are invisible.
- Asset paths depend on the working directory.
- `MapObject::getTiledSize()` returns the wrong size.

Remove an entry once the problem is gone.
