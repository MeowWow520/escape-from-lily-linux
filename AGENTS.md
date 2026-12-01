# Repository Guidelines

## Project Structure & Module Organization

- `src/main.cpp` is the executable entry point.
- `src/core/` contains shared infrastructure: `Object`, `GameCtx`, `GameManager`, and `EntityManager`.
- `src/core/Entities/` contains entity base types and concrete entities such as `Text`.
- `src/core/Scenes/` contains the scene base class and concrete scenes.
- `assets/` stores runtime fonts and images. Keep new assets grouped by purpose.
- `build/` contains generated objects and binaries; do not commit it.
- There is currently no `tests/` directory or automated test framework.

## Build, Test, and Development Commands

Install the `pkg-config` packages `sdl3`, `sdl3-ttf`, `sdl3-mixer`, and `spdlog` before building.

```sh
make -j2        # Build build/escape-from-lily
make run        # Build if needed, then launch the game
make clean      # Remove all generated build artifacts
```

The project requires C++20 and the SDL3/TTF libraries. `.clangd` supplies editor analysis flags and a workaround for the installed Clang/spdlog combination.

## Coding Style & Naming Conventions

- Use four-space indentation and C++20.
- Use PascalCase for types and methods, camelCase for local variables and members, and `m_`/`m_p` prefixes for persistent members and pointers where already established.
- Preserve the repository’s existing `Prama` spelling in identifiers (`TextPrama`, `EntityPrama`, `ScenePrama`). Do not normalize it to `Params` in unrelated changes.
- Prefer `std::unique_ptr` ownership and project-relative includes.
- Keep resource cleanup idempotent: set released SDL/TTF pointers to `nullptr`.

## Testing Guidelines

No automated tests are configured yet. Before submitting a change, run a clean build and launch the application:

```sh
make -j2
make run
```

Add future tests under `tests/`, name files `*_test.cpp`, and wire them into the Makefile. Rendering or lifecycle changes should also be exercised through a windowed run.

## Architecture & Entity Lifecycle

`GameManager` owns `GameCtx` and the active scene. A scene owns its `EntityManager`; the manager exclusively owns entities through `unique_ptr` and creates them through `Create<T>()`. Scenes access entities through `Entities()` but must not retain pointers after destruction. Mark an entity destroyed with `MarkAsBeDestory()`; cleanup occurs at the start of the next manager update. Destroy entities before the TTF engine, renderer, and window.

## Commit & Pull Request Guidelines

Recent history follows messages such as `feat(text): add Text class` and `chore(): fix spelling`. Use `type(scope): imperative summary`, with small focused commits.

Pull requests should summarize behavior, list validation commands, link related issues, and include a screenshot or recording for visible rendering changes.
