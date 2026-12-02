# 3D Solar System Simulation

A 3D Solar System simulation written in C using OpenGL and GLUT (`<GL/glut.h>`). It renders a central Sun, eight orbiting planets with distinct sizes, colors, and orbital radii, a ring around Saturn, toggleable orbit paths, and interactive keyboard controls.

## Features

- **Central Sun & 8 Planets:** Renders the Sun at the origin and 8 planets (Mercury through Neptune) with individual radii, orbital distances, and RGB colors.
- **Planetary Motion:** Each planet revolves around the Sun while rotating on its own axis, updated on a 16 ms timer loop (`glutTimerFunc`).
- **Saturn's Ring:** Renders a ring (`drawSaturnRing`) around the 6th planet (Saturn).
- **Toggleable Orbits:** Displays circular 3D orbit paths (`drawOrbit`) that can be turned on or off during the simulation.
- **3D Lighting & Perspective:** Configured with double buffering (`GLUT_DOUBLE`), depth testing (`GL_DEPTH_TEST`), `GL_LIGHT0` lighting, `GL_COLOR_MATERIAL`, and a `1200x800` perspective viewport.

## Planet Configuration

| # | Planet | Orbital Distance | Radius | Color (RGB) |
|---|---------|------------------|--------|-------------|
| 1 | Mercury | `4` | `0.35` | `(0.6, 0.6, 0.6)` |
| 2 | Venus | `6` | `0.55` | `(1.0, 0.7, 0.2)` |
| 3 | Earth | `8` | `0.65` | `(0.1, 0.3, 1.0)` |
| 4 | Mars | `11` | `0.48` | `(1.0, 0.2, 0.1)` |
| 5 | Jupiter | `15` | `1.30` | `(0.9, 0.6, 0.2)` |
| 6 | Saturn | `19` | `1.10` | `(0.8, 0.7, 0.5)` *(with ring)* |
| 7 | Uranus | `23` | `0.90` | `(0.3, 0.8, 0.8)` |
| 8 | Neptune | `27` | `0.85` | `(0.2, 0.3, 0.9)` |

## Keyboard Controls

| Key | Action |
|-----|--------|
| `Space` | Pause / resume animation |
| `+` / `=` | Increase orbital speed (`+0.2`) |
| `-` / `_` | Decrease orbital speed (`-0.2`) |
| `O` / `o` | Toggle orbit lines |
| `W` / `w` | Zoom in |
| `S` / `s` | Zoom out |
| `R` / `r` | Reset speed, zoom, and planet positions |
| `Esc` | Exit the application |

## Prerequisites

- A C compiler (such as GCC / MinGW)
- OpenGL, GLU, and GLUT / FreeGLUT development libraries

## Build & Run

### Windows (MinGW + FreeGLUT)

```bash
gcc SolarSystem.c -o SolarSystem.exe -lfreeglut -lopengl32 -lglu32
SolarSystem.exe
```

### Linux (GCC + FreeGLUT)

Install FreeGLUT if needed (e.g., on Debian/Ubuntu: `sudo apt install freeglut3-dev`), then compile and run:

```bash
gcc SolarSystem.c -o SolarSystem -lGL -lGLU -lglut -lm
./SolarSystem
```

## Project Structure

```text
.
├── SolarSystem.c   # Main OpenGL/GLUT source file
└── README.md       # Project documentation
```
