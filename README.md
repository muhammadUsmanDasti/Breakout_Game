# Breakout Game

A 2D Breakout arcade game built with C++, OpenGL, GLFW, GLAD, GLM, and CMake.

## Demo

[![Breakout gameplay demo](assets/thumnail.png)](assets/demo-video.webm)

*Click the image to watch the gameplay video.*

## Features

- OpenGL 3.3 Core rendering
- Paddle and ball physics
- Circle-to-brick and paddle collision detection
- Solid and destructible brick types
- Four selectable levels
- Spacebar launch mechanic
- Keyboard controls and an Escape-key exit
- CMake-based build system

## Controls

| Action | Key |
| --- | --- |
| Move left | `A` or `Left Arrow` |
| Move right | `D` or `Right Arrow` |
| Launch the ball | `Space` |
| Select level | `1`, `2`, `3`, or `4` |
| Exit | `Escape` |

## Requirements

- C++17-compatible compiler
- CMake 3.20 or newer
- OpenGL development libraries
- GLFW 3.3 or newer
- GLM

On Debian or Ubuntu, install the required packages with:

```bash
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libglm-dev libgl1-mesa-dev
```

## Build and Run

From the project root:

```bash
cmake -S . -B build
cmake --build build
./build/opengl_demo
```

The application opens an 800 x 600 window. It initializes all shaders, textures, and level data from the project's source directories.

## Project Structure

```text
breakout_game/
├── CMakeLists.txt
├── external/
│   └── glad/
├── levels/
├── shaders/
├── src/
├── textures/
└── build/       # Generated CMake build files
```

- `src/` contains the game, paddle, ball, level, shader, texture, and renderer implementation.
- `external/` contains the bundled GLAD source and headers.
- `shaders/` contains the GLSL vertex and fragment shaders.
- `textures/` contains the game sprites and background image.
- `levels/` contains the four text-based brick layouts.

## Technical Overview

The game uses GLFW for window creation and input, GLAD for loading OpenGL functions, and GLM for matrices and vector math. Sprites are rendered with a shared orthographic projection and shader.

Paddle impact position adjusts the ball's horizontal velocity. Bricks respond differently depending on whether they are solid or destructible, and the ball resets after falling below the game window.

## License

This project is licensed under the [MIT License](LICENSE).
