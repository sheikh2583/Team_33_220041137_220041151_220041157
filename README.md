# Platformer on a custom C++ game engine

A 2D side-scrolling platformer built on a small game engine we wrote from scratch in C++20 with [SFML 2](https://www.sfml-dev.org/). It was a team project (Team 33) for our object-oriented programming course.

## What's in the engine

- **Entity-component-system.** Entities are plain IDs with components (`CTransform`, `CBoundingBox`, `CInput`, `CLifespan`, animation and gravity). Behaviour lives in systems such as `sMovement`, `sCollision`, `sAnimation` and `sRender`.
- **Scenes.** A `GameEngine` runs a stack of scenes. `Scene_Menu` picks a level and `Scene_Play` runs it. Input is mapped to named `Action`s so scenes never read raw keys.
- **Data-driven assets and levels.** Textures, animations and fonts are declared in `assets/config/assets.txt`. Levels are text files of tiles, decorations and player settings on a grid. The formats are documented in [`specs.md`](Team33_220041137_220041151_220041157/specs.md).
- **Physics and gameplay.** AABB collision with overlap resolution, jumping and gravity, shooting with timed bullets, breakable bricks and question blocks that release coins.

## Build and run

You need a C++20 compiler and SFML 2.

```sh
cd Team33_220041137_220041151_220041157
make run
```

The `Makefile` points at Homebrew's `sfml@2` on macOS. On Linux, install `libsfml-dev` and remove the `-I/opt/homebrew/...` and `-L/opt/homebrew/...` paths.

## Layout

```text
include/   engine and game headers (Entity, EntityManager, Components, Scene_*, Physics, vec2)
src/       implementations
assets/    config (assets.txt, level1-3.txt), fonts, sprites, sounds
main.cpp   entry point
```

The sprites and sounds are placeholders taken from classic games and are used here only for coursework.
