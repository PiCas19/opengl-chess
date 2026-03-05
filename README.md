# opengl-chess

A 3D interactive chess game built on top of a custom OpenGL rendering engine, developed as a Computer Graphics course project.

**Authors:** Luca Del Curto, Mattia Christen, Pierpaolo Casati

---

## Overview

The project is split into two independent components:

- **Engine** — a reusable C++ shared library wrapping OpenGL with a scene graph, lighting, material, and camera system.
- **Client** — the chess application built on top of the engine, with interactive piece movement, multiple camera views, and undo/redo support.

---

## Features

### Rendering Engine

| Feature | Description |
|---|---|
| Scene graph | Hierarchical `Node` tree with parent/child transforms |
| Cameras | Perspective and orthographic projections, multi-camera switching |
| Lighting | Directional, omnidirectional (point), and spot lights with attenuation |
| Shadows | Shadow rendering support |
| Materials | Ambient, diffuse, specular, and emissive properties |
| Textures | DDS texture loading via FreeImage |
| Scene loader | Reads custom `.ovo` binary scene files |
| Mouse picking | Ray-based object selection on click |
| HUD text | On-screen 2D text rendering |
| FPS counter | Real-time frame rate monitoring |

### Chess Game

| Feature | Description |
|---|---|
| 3 camera views | Free Camera, White Player, Black Player |
| Free camera | Full 6-DoF navigation with configurable speed |
| Piece selection | Click a piece to select it; a spotlight follows the selection |
| Move execution | Click an empty tile to move the selected piece there |
| Undo / Redo | Full move history using the Memento pattern (`Z` / `Y`) |
| HUD overlay | FPS, active camera, movement/rotation speed displayed on screen |
| Window resize | Cameras and HUD positions update dynamically |

---

## Project Structure

```
opengl-chess/
├── engine/
│   ├── include/                    # Public engine headers
│   │   ├── engine.h
│   │   ├── node.h
│   │   ├── mesh.h
│   │   ├── material.h
│   │   ├── texture.h
│   │   ├── camera.h / camera_perspective.h / camera_orthographic.h
│   │   ├── light.h / light_directional.h / light_omnidirectional.h / light_spot.h
│   │   ├── shadow.h
│   │   ├── ovo_reader.h
│   │   └── ...
│   ├── src/                        # Engine implementation
│   └── test/                       # Unit tests
├── client/
│   ├── include/
│   │   ├── chessgame.h
│   │   ├── free_camera.h
│   │   ├── move_memento.h
│   │   └── move_caretaker.h
│   ├── src/
│   │   ├── main.cpp
│   │   ├── chessgame.cpp
│   │   └── free_camera.cpp
│   ├── scene.ovo                   # 3D scene file
│   └── textures/                   # DDS marble textures
├── Demo/
│   ├── Linux/                      # Pre-built Linux binaries
│   └── Windows/                    # Pre-built Windows binaries
├── dependencies/
│   ├── freeglut/
│   ├── glm/
│   └── freeimage/
├── latex/                          # Doxygen LaTeX documentation
├── cg.sln                          # Visual Studio solution
├── Doxyfile                        # Doxygen configuration
└── Makefile                        # Root build script
```

---

## Dependencies

| Library | Purpose |
|---|---|
| [FreeGLUT](http://freeglut.sourceforge.net/) | Window creation and OpenGL context management |
| [GLM](https://github.com/g-truc/glm) | Mathematics (vectors, matrices, transforms) |
| [FreeImage](https://freeimage.sourceforge.io/) | Texture loading (DDS and other formats) |
| OpenGL / GLU | GPU rendering API |

---

## Build Instructions

### Linux

**1. Build the engine shared library:**

```bash
cd engine
make release        # optimized build
# or
make debug          # debug build with symbols
```

Produces `engine/bin/Release/libengine.so`.

**2. Build the chess client:**

```bash
cd client
make release
```

Produces `client/bin/Release/client`.

**3. Run:**

```bash
cd client
make run
```

The Makefile automatically sets `LD_LIBRARY_PATH` to locate `libengine.so`.

**Clean:**

```bash
make clean
```

### Windows

Open `cg.sln` in Visual Studio and build the solution. Pre-built binaries (`engine.dll`, `client.exe`) are available under `Demo/Windows/` if you want to skip compilation.

---

## Running the Demo

Pre-built binaries are provided for both platforms under `Demo/`.

**Linux:**

```bash
cd Demo/Linux
./client
```

**Windows:**

Run `Demo/Windows/client.exe` directly.

`scene.ovo` and the `textures/` directory must be in the same folder as the executable.

---

## Controls

### Chess

| Input | Action |
|---|---|
| Left click on a piece | Select the piece |
| Left click on a tile | Move the selected piece there |
| `Z` | Undo last move |
| `Y` | Redo last undone move |
| `C` | Cycle to the next camera |

### Free Camera

| Input | Action |
|---|---|
| `W / A / S / D` | Move forward / left / backward / right |
| `Q / E` | Move down / up |
| Arrow keys | Rotate (pitch / yaw) |
| `F / G` | Increase / decrease movement speed |
| `R / T` | Increase / decrease rotation speed |

---

## Architecture

| Pattern | Usage |
|---|---|
| Singleton | `Engine::getInstance()` — single engine instance |
| PIMPL | `Engine` and `Node` hide internals behind a private `Impl` class |
| Scene Graph | `Node` hierarchy; world transforms computed by accumulating parent matrices |
| Memento | `MoveMemento` + `Caretaker` implement the chess move undo/redo stack |
| Callbacks | `setKeyCallback`, `setMouseCallback`, `setDisplayCallback`, etc. decouple the client from engine internals |

---

## Documentation

Doxygen configuration is at the root (`Doxyfile`). To rebuild the PDF:

```bash
cd latex
make
```
