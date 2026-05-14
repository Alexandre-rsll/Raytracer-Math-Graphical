# Raytracer

## Project Presentation

Raytracer is a C++20 ray tracing engine made for the EPITECH OOP project.

The goal of the project is to render 3D scenes from configuration files. A scene describes the camera, the ambient light, the objects, their materials and the lights. The program then computes the image and exports the result as a `.ppm` file.

The project is built around a plugin architecture. Primitives, materials, lights and the optional SFML display are loaded through shared libraries, which makes the renderer easier to extend.

## Features

- Scene loading from `.cfg` files using `libconfig++`
- Default raytracing renderer
- Plugin-based architecture
- Optional SFML preview window
- Export to `.ppm`
- Configurable samples per pixel
- Configurable maximum ray depth

### Supported primitives

- Sphere
- Plane
- Cylinder
- Limited cylinder
- Cone
- Limited cone
- Torus
- Triangle

### Supported materials

- Flat color
- Mirror

### Supported lights

- Global light

## Requirements

You need:

- C++20 compiler
- CMake
- Make
- pkg-config
- libconfig++
- SFML

On Ubuntu/Debian, you can install the dependencies with:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config libconfig++-dev libsfml-dev
```

## Build

From the root of the repository:

```bash
cmake -S . -B build
cmake --build build -j
```

This will build the `raytracer` executable and the plugin shared libraries.

## Usage

The program must be launched from the root of the repository so it can find the `plugins/` directory.

Basic usage:

```bash
./build/raytracer <scene_file> [options]
```

Example:

```bash
./build/raytracer ./scenes/test.cfg
```

The output image is saved next to the scene file with the `.ppm` extension.

For example:

```text
scenes/test.cfg.ppm
```

## Options

| Option | Short | Description | Default |
| --- | --- | --- | --- |
| `--renderer` | `-e` | Renderer to use | `default` |
| `--spp` | | Samples per pixel | `128` |
| `--max-depth` | `-md` | Maximum ray bounce depth | `8` |
| `--gui` | `-g` | Enable the SFML preview window | disabled |

## Usage Examples

Render the test scene:

```bash
./build/raytracer ./scenes/test.cfg
```

Render with fewer samples for a faster result:

```bash
./build/raytracer ./scenes/test.cfg --spp 16
```

Render with a lower ray depth:

```bash
./build/raytracer ./scenes/test.cfg --max-depth 4
```

Render with the SFML preview window:

```bash
./build/raytracer ./scenes/test.cfg --gui
```

Render the heavy example scene:

```bash
./build/raytracer ./scenes/huge.cfg --spp 32 --max-depth 6
```

## Scene File Format

Scenes are written in `.cfg` format.

A scene contains:

- a name
- ambient light
- a camera
- entities
- lights

Example:

```cfg
name = "Example Scene";

ambient: {
    r = 0.1;
    g = 0.1;
    b = 0.1;
};

camera: {
    direction: { x = 1.0; y = 0.0; z = 0.0; };
    position: { x = -12.0; y = 0.0; z = 0.0; };
    fov = 35.0;
    aspect: { x = 1920.0; y = 1080.0; };
    roll = 0.0;
};

entities = (
    {
        name = "sphere";
        position: { x = 8.0; y = 0.0; z = 0.0; };
        radius = 2.0;
        material: {
            name = "flat_color";
            color: { r = 1.0; g = 0.1; b = 0.1; };
        };
    }
);

lights = (
    {
        name = "global";
        direction: { x = -1.0; y = -1.0; z = -1.0; };
        color: { r = 2.0; g = 2.0; b = 2.0; };
    }
);
```


## Project architecture

Here is the project architecture:

![architecture project](./doc/architecture.png)