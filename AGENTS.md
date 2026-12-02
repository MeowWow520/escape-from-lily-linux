# Repository Guidelines

## Project Structure

`src/main.cpp` starts the Linux SDL game. In `src/core/`, `GameManager` drives the frame loop and `GameCtx` manages the SDL window, renderer, and text engine. Put scene logic in `src/core/Scenes/` and entity behavior in `src/core/Entities/`. Follow `Scenetitle.cpp` for an example of creating a `Text` entity through the scene’s `EntityManager`.

Runtime fonts and images live under `assets/fonts/` and `assets/images/`. The repository ignores `assets/`, so document how to obtain any new asset your change requires.

## Build and Run

Use a C++20 compiler, GNU Make, GLM headers, and development packages that provide the `pkg-config` modules `sdl3`, `sdl3-ttf`, `sdl3-mixer`, and `spdlog`. Run commands from the repository root so relative asset paths resolve.

- `make -j2` builds `build/escape-from-lily` using two parallel jobs.
- `make run` builds the executable if needed and launches the game.
- `make clean` removes the generated `build/` directory.

The Makefile discovers source files through `src/core/*/*.cpp`. Update its source list if you introduce a deeper directory.

## Coding Style and Naming

Use four spaces per indentation level. Match class names to their headers and implementations, as in `EntityManager.h` and `EntityManager.cpp`. Use PascalCase for methods, camelCase for locals, and the existing `m_` prefix for class members. Preserve the `Prama` spelling when extending APIs such as `TextPrama`. Use the checked-in `.clangd` configuration for editor diagnostics.

## Testing

Validation is currently manual. The project has no automated test target or coverage threshold. Run `make clean`, `make -j2`, and `make run`. For rendering changes, check that the title scene displays the expected text, exercise the changed behavior, then close the window and check the log for errors. If introducing automated tests, use `tests/*_test.cpp` and add a Makefile target to run them.

## Commits and Pull Requests

Follow the short, scoped messages used in Git history, such as `feat(text): add Text class`. Keep each commit focused. In a pull request, describe the behavior change, link any related issue, and list the build and manual checks performed. Include a screenshot or recording for visible changes.
