# Repository Guidelines

This document is a short contributor guide for the Doom-like engine and game in this repository.

## Project Structure & Module Organization

- `engine/` – core C++ engine code. Organize into subfolders such as `core/`, `window/`, `graphics/`, `resources/`, and `math/`.
- `game/` – game entry point (`main.cpp`) and gameplay-specific code. Place assets (textures, models, sounds) under `game/assets/`.
- `docs/` – design notes, milestones, and technical plans. Update when adding major systems.
- `tests/` (when introduced) – C++ tests mirroring the layout of `engine/` and `game/`.

## Build, Test, and Development Commands

Use out-of-source CMake builds:

- Configure: `cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug`
- Build: `cmake --build build --config Debug`
- Run: execute the built game binary from `build/` (for example, under `build/game/`).
- Tests (once added): `ctest --test-dir build --output-on-failure`

Keep debug builds fast; prefer incremental builds while iterating on the engine.

## Coding Style & Naming Conventions

- Language: modern C++ (C++17 or later where possible).
- Indentation: 4 spaces, no tabs; keep lines reasonably short.
- Class prefixes (Unreal-inspired, DoomClone flavor):
-   Engine/game classes: `D` + name (e.g., `DApplication`, `DWindowManager`, `DShaderManager`).
-   World objects (actors): `A` + name (e.g., `APlayer`, `AEnemy`, `ALevelBlock`).
-   Value/struct-like types: `F` + name (e.g., `FVector3`, `FTransform`, `FColor`).
-   Interfaces: `I` + name (e.g., `IRenderPass`, `IUpdatable`).
-   Enums: `E` + name (e.g., `ELogLevel`, `EKeyCode`).
- Functions and methods: `PascalCase` (e.g., `Initialize`, `Tick`, `UpdateWorldTime`).
- Member variables: `PascalCase`; booleans prefixed with `b` (e.g., `bIsVisible`, `bUseGravity`).
- Local variables and parameters: Unreal-style `PascalCase` (e.g., `DeltaTime`, `CurrentTime`, `VertexShader`); for parameters, you may optionally use `In`/`Out` prefixes (e.g., `InDeltaTime`, `OutColor`). 
- Constants: `UPPER_SNAKE_CASE`.
- Pointer style: write pointers with the asterisk bound to the variable name, e.g., `DWindow *Window`, `GLFWwindow *WindowHandle`, `DWindow *OtherWindow`.
- Memory ownership: prefer stack allocation and value semantics; avoid smart pointers (`std::unique_ptr`, `std::shared_ptr`, etc.). If heap allocation is unavoidable, use raw pointers with clear ownership and lifetime.
- Class names use the `D`/`A`/`F`/`I`/`E` prefixes above, but file names omit the prefix and match the base type name (e.g., `Application.h` / `Application.cpp` for `DApplication`).
- If a `.clang-format` file exists, run `clang-format` before committing.

### Class Layout Order

- Overall order by member kind:
  1. `const` data members
  2. `static` data members
  3. non-static data members
  4. constructors / destructors
  5. operator overloads
  6. `static` member functions
  7. regular member functions
- For each kind above, group by access in this order: `public` → `protected` → `private`.
- Whenever you start a new group (e.g., moving from data members to constructors, or from `public` to `private` functions), explicitly write the access specifier again (`public:`, `protected:`, `private:`) instead of relying on the previous section.

## Testing Guidelines

- Place tests in `tests/`, mirroring engine modules (e.g., `tests/graphics/Renderer_test.cpp`).
- Focus on fast, deterministic tests; prefer unit tests for math, resources, and core loop logic.
- Add regression tests when fixing bugs and ensure all tests pass via `ctest` before opening a PR.

## Commit & Pull Request Guidelines

- Use clear, imperative commit messages, optionally scoped, e.g., `engine: implement basic game loop`.
- Group related changes in a single commit; avoid mixing large refactors with feature work.
- Pull requests should include: a concise description, links to relevant docs in `docs/`, and screenshots or short videos for visual or gameplay changes.
- Keep diffs focused and small; prefer incremental PRs when evolving engine architecture.

## Agent-Specific Instructions

- Automated tools should respect this guide, keep changes minimal and localized, and avoid introducing new dependencies or build steps without updating `docs/` and this file if needed.
