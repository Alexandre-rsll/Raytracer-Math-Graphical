# Raytracer

A path tracer written in C++20 that renders 3D scenes described in `.cfg` files to PPM images. Every primitive, material, light and texture lives in a shared library loaded at runtime, so the engine can be extended without recompiling it.

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C)
![CMake](https://img.shields.io/badge/build-CMake-064F8C)
![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

<!-- TODO: add a rendered image here (for example a PNG export of scenes/Room2.cfg.ppm) -->

## The problem

A ray tracer is a good test of object-oriented design: the core algorithm is short, but the list of shapes, materials and lights keeps growing. The goal of this project was to build a renderer where adding a new primitive means writing one class and one factory in a plugin, with no change to the engine, the scene parser or the renderer.

Typical use: describe a room with a camera, a few spheres and triangles, a mirror and a glass material, then run `./build/raytracer scenes/Room2.cfg` and get `scenes/Room2.cfg.ppm`.

## Features

- **Plugin architecture**: primitives, materials, lights, textures and the preview window are 5 shared libraries loaded with `dlopen` from `plugins/` at startup.
- **9 primitives**: sphere, plane, cylinder, limited cylinder, cone, limited cone, torus (quartic solver), triangle, Mobius strip.
- **4 materials**: flat (diffuse), mirror, glass (refraction with Schlick reflectance), transparent (colored shadows through transparent objects).
- **Lights and textures**: directional (`global`) and `point` lights, solid color, checker and image textures.
- **Path tracing**: Monte Carlo sampling with configurable samples per pixel and bounce depth, cosine-weighted diffuse bounces, direct light sampling with shadow rays.
- **Transformations**: translation, rotation, scale and shear on every primitive, applied through 4x4 matrices.
- **BVH acceleration**: scene objects are stored in a bounding volume hierarchy of axis-aligned boxes.
- **Multithreaded rendering**: the image is split into 32x32 tiles distributed to all CPU cores through an atomic counter.
- **Progressive output**: a fast preview pass (8 samples, depth 4) runs before the final render, and the optional SFML window shows the image while it is computed.
- **Shared scene objects**: textures and materials can be declared once by name and referenced by many entities.

## Architecture

```mermaid
flowchart LR
    M[main] --> E[CoreEngine]
    E -->|dlopen plugins/*.so| P[Plugins]
    P -->|register CLI options| C[CLIManager]
    P -->|register factories| R[Registries]
    S[scene .cfg] --> SP[SceneParser + libconfig++]
    R --> SP
    SP --> SC[Scene + BVH]
    SC --> DR[DefaultRenderer: tiles x threads]
    DR --> CV[Canva]
    CV --> PPM[scene.cfg.ppm]
    CV --> GUI[SFML preview, optional]
```

The code is split into static libraries and plugins:

- `libs/core`: engine, plugin loader, registries, scene parser, camera, BVH and the default renderer.
- `libs/math`: vectors, points, intervals, AABB, 4x4 transformation matrices and a polynomial solver (quadratic, cubic, quartic).
- `libs/cli`: a small option parser where each plugin can register its own flags.
- `libs/logger`: leveled, colored logging.
- `plugins/*PL`: one shared library per family of objects, each exporting a `buildInstance` C symbol.

**Technical choices**

- **Interfaces only in the core.** `libs/core` defines `IEntity`, `IMaterial`, `ITexture`, `ILight`, `IRenderer`, `IPlugin` and their factory interfaces, and contains no concrete shape, material or light.
- **Portable loader.** Library loading sits behind `APluginLibrary`, with a `dlopen`/`dlsym` implementation for Unix and a `LoadLibrary` one for Windows, chosen by `PluginLibraryFactory`.
- **Plugins with a lifecycle.** Each plugin implements `IPlugin` (`initialize`, `load`, `start`, `stop`, `waitEnd`). `initialize` lets it add CLI options (the SFML plugin adds `--gui`), `load` lets it register factories by name. The scene parser only looks names up in the registries, so it knows no concrete class.
- **Factories by name.** `name = "sphere"` in a scene file maps to the factory registered under `"sphere"`. Adding a shape is a new class, a new factory and one `addToRegistry` line.
- **Main-thread task queue.** The renderer runs on worker threads, but SFML windows must be driven from the main thread. Plugins post work with `runOnMainThread`, and `main` drains that queue until every plugin has finished.
- **Tile scheduling.** Workers pull 32x32 tiles from a shared atomic index, which balances the load when some regions (glass, mirrors) cost more than others.

The class diagram is in [`doc/architecture.png`](doc/architecture.png) (source: [`doc/architecture.puml`](doc/architecture.puml)).

## Tech stack

| Component | Technology | Role |
|---|---|---|
| Language | C++20 | Engine, plugins, libraries |
| Build | CMake 3.28+ | Executable, static libs, shared plugins |
| Scene format | libconfig++ | Parsing `.cfg` scene files |
| Plugin loading | `dlopen` / `dlsym` | Runtime loading of `plugins/*.so` |
| Display and images | SFML 2 (graphics) | Live preview window, image textures |
| Concurrency | `std::thread`, `std::atomic`, `std::async` | Tile rendering, preview window |
| Docs | PlantUML | Class diagram |

## Installation

Requirements: Linux, CMake 3.28 or newer, a C++20 compiler with `constexpr std::string` and `std::source_location` (GCC 12 or newer), `pkg-config`, libconfig++ and SFML 2.

On Ubuntu 24.04:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libconfig++-dev libsfml-dev
```

Build:

```bash
git clone <repo-url> raytracer && cd raytracer
cmake -S . -B build
cmake --build build -j
```

This produces `build/raytracer` and copies the 5 plugin libraries (`primitivesPL.so`, `materialsPL.so`, `lightsPL.so`, `texturesPL.so`, `SfmlPL.so`) into `plugins/`.

## Usage

### Quick start

Run from the repository root, because plugins are loaded from the relative `plugins/` folder:

```bash
./build/raytracer scenes/test.cfg --spp 16
```

The image is written next to the scene, as `scenes/test.cfg.ppm` (plain-text PPM, `P3`, 1080x720). At the end of each pass the renderer logs the render time, the number of rays traced, the throughput in Mrays/s and the number of threads used.

Open the live preview window while rendering:

```bash
./build/raytracer scenes/Room2.cfg --gui
```

### Options

The scene path must be the first argument. Options follow it.

| Option | Short | Default | Description |
|---|---|---|---|
| `<scene>` | | required | Path to the `.cfg` scene file |
| `--spp N` | | `128` | Samples per pixel |
| `--max-depth N` | `-md` | `8` | Maximum number of ray bounces |
| `--renderer NAME` | `-e` | `default` | Renderer to use (only `default` is registered) |
| `--gui` | `-g` | off | Show the SFML preview window (added by the SFML plugin) |
| `--threads N` | `-t` | all cores | Parsed and validated, see Known limitations |
| `--help` | `-h` | | Print the registered options, for example `./build/raytracer scenes/test.cfg --help` |

The program exits with code `84` on a bad option or an invalid scene, and `0` otherwise.

## Scene file format

Scenes use the libconfig syntax. A minimal scene:

```cfg
ambient:  { r = 0.1; g = 0.1; b = 0.1; };
bg_color: { r = 0.0; g = 0.0; b = 0.0; };

camera: {
    position:  { x = -12.0; y = 0.0; z = 0.0; };
    direction: { x = 1.0;   y = 0.0; z = 0.0; };
    fov = 35.0;
    aspect: { x = 1080.0; y = 720.0; };
    roll = 0.0;
};

textures:  { red: { name = "color"; color: { r = 1.0; g = 0.1; b = 0.1; }; }; };
materials: { red_flat: { name = "flat"; texture = "red"; }; };

entities = (
    { name = "sphere"; position: { x = 8.0; y = 0.0; z = 0.0; }; radius = 2.0; material = "red_flat"; }
);

lights = (
    { name = "global"; direction: { x = -1.0; y = -1.0; z = -1.0; }; color: { r = 2.0; g = 2.0; b = 2.0; }; }
);
```

| Section | Required | Content |
|---|---|---|
| `ambient`, `bg_color` | yes | RGB colors |
| `camera` | yes | `position`, `direction`, `fov`, `aspect`, `roll` |
| `textures` | no | Named textures: `color` (`color`), `checker` (`even`, `odd`, `scale`), `image` (`path`) |
| `materials` | no | Named materials: `flat` (`texture`), `mirror` (`reflectance`), `glass` (`texture`, `ior`), `transparent` (`texture`, `opacity`) |
| `entities` | yes | List of primitives, each with `name`, its geometry keys, `material` and optional `transformations` |
| `lights` | yes | `global` (`direction`, `color`) or `point` (`position`, `color`, `intensity`) |

A `material` or `texture` field accepts either the name of a shared definition or an inline group. `transformations` accepts `translation`, `rotation`, `scale` and `shear`. An entity that fails to parse is skipped with a warning, the rest of the scene still renders.

Example scenes are in [`scenes/`](scenes/): `test.cfg` (torus), `Room2.cfg`, `new-Room2.cfg` and `new-Room3.cfg` (rooms built from triangles, with mirror and glass).

## Project structure

```
src/main.cpp           # CLI options, engine startup, render and PPM export
libs/
├── core/              # engine, plugin loader, registries, scene parser, BVH, renderer
├── math/              # vectors, AABB, matrices, polynomial solver
├── cli/               # option parser
└── logger/            # leveled logging
plugins/
├── primitivesPL/      # 9 primitives and their factories
├── materialsPL/       # flat, mirror, glass, transparent
├── lightsPL/          # global and point lights
├── texturesPL/        # color and checker textures
└── SfmlPL/            # preview window and image textures
scenes/                # example .cfg scenes
doc/                   # class diagram (PlantUML + PNG)
```

## Known limitations

- The output size is fixed at 1080x720 in `CoreEngine`. The camera `aspect` only changes the projection, not the image size.
- `--threads` is parsed but the tile renderer always uses `std::thread::hardware_concurrency()`.
- `scenes/Room1.cfg` and `scenes/huge.cfg` still use an old material name (`flat_color`), so most of their entities are skipped. They need to be migrated to `flat`.
- Only Linux is supported in practice: the Windows plugin loader exists but `PluginLibraryFactory.hpp` includes it from a wrong path, so it does not compile.
- Output is plain-text PPM only, with no conversion to PNG and no automated tests.

## Documentation

- [Class diagram](doc/architecture.png), generated from [`doc/architecture.puml`](doc/architecture.puml).

## My role

Built in 4 weeks at Epitech (module G-OOP-400), graded A. I worked across the entire codebase and master every technical part of the project:

- **Rendering**: Monte Carlo path tracing, cosine-weighted hemisphere sampling, direct light sampling, shadow rays with transmittance, progressive preview pass.
- **Geometry**: ray intersection for 9 primitives, including a quartic solver for the torus and a Mobius strip, plus 4x4 matrix transformations.
- **Materials and optics**: diffuse, mirror reflection, refraction with Snell's law and Schlick's approximation, transparency, procedural and image textures.
- **Performance**: BVH over axis-aligned bounding boxes, tile-based multithreading with an atomic work queue.
- **Software architecture**: plugin system with `dlopen`, `IPlugin` lifecycle, named factory registries, a main-thread task queue for SFML.
- **Tooling**: CMake build of static libraries and shared plugins, libconfig++ scene parsing with error reporting, a pluggable CLI parser.

### Team

Team of 4 at Epitech.
