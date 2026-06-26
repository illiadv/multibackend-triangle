# Multi-Backend OpenGL Triangle

An exercise in creating a modern, decoupled C++ architecture for OpenGL applications. This project renders a simple triangle but allows you to swap out the entire windowing and context management layer (GLFW or SDL3) at compile-time without changing a single line of application code.

![screenshot](assets/screenshot-sdl3.png)

## Features

- Abstract architecture: `Renderer` only knows about OpenGL and is fully decoupled from `Window`.
- Works with SDL3 or GLFW, more libraries can be added easily.
- Does not use preprocessor logic: backends are swapped via link-time substitution.
- Modern CMake: `FetchContent` is used to download and build dependencies automatically.
- CMake Presets provided for easy configuration and building across different environments.

## Building and running

To build and run using the GLFW library:

```
# Configure the project
cmake --preset glfw

# Build
cmake --build --preset glfw

# Run
./build/glfw/triangle
```

To build and run using the SDL3 library:

```
# Configure the project
cmake --preset sdl3

# Build
cmake --build --preset sdl3

# Run
./build/sdl3/triangle
```
