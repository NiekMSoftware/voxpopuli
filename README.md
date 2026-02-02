# Vox Populi CMake Project

Adapted to CMake from Jacco Bikker's [voxpopuli](https://github.com/jbikker/voxpopuli).

## Prerequisites

Before building the project, ensure you have the following installed:

- **CMake** (version 3.20 or higher)
- **Visual Studio 2022** (with C++ Desktop Development workload)
- **OpenCL SDK** (usually included with GPU drivers, but headers/libs are bundled in `lib/OpenCL`)

## Building the Project

The project uses CMake for building. It is configured to output executables to the `x64/` directory, following a Visual Studio-like layout.

### Using CLion or Visual Studio

1. Open the project root folder in your IDE.
2. Select a CMake profile (e.g., `Debug` or `Release`).
3. Build the `demo` target.

### Using Command Line (PowerShell)

To build from the command line using one of the pre-configured profiles:

```powershell
# For Debug build
cmake --build cmake-build-debug --target demo

# For Release build
cmake --build cmake-build-release --target demo
```

The compiled executable will be located at `x64/Debug/demo.exe` or `x64/Release/demo.exe`.

## Extending the Project

The main logic for the application resides in the `apps/demo` directory. The project is designed to be extended by modifying the `Renderer` class.

### The Renderer Class

To implement your own ray tracing logic or visual features, focus on `apps/demo/renderer.h` and its implementation. The `Renderer` class inherits from `TheApp` and provides several hooks:

- `Init()`: Called once at startup. Use this to initialize your scene, allocate buffers, or set up the camera.
- `Trace(Ray& ray)`: The core ray tracing function. Implement your lighting, shading, and intersection logic here.
- `Tick(float deltaTime)`: Called every frame. Use this for animations, physics updates, or camera movement logic.
- `UI()`: Called every frame to render the ImGui interface. Add your own sliders, buttons, and debug information here.
- `Shutdown()`: Called before the application closes.

### Adding New Scenes or Objects

1. Modify `apps/demo/scene.h` to define new primitives or scene structures.
2. Update the `Renderer::scene` member and use it within your `Trace` method.

### Input Handling

Override the following methods in the `Renderer` class to handle user interaction:
- `MouseDown` / `MouseUp`
- `MouseMove`
- `KeyDown` / `KeyUp`

## Project Structure

- `apps/demo/`: Main application source code and `Renderer` implementation.
- `tmpl8/`: The core template framework including math utilities, camera, and basic ray structures.
- `lib/`: External dependencies (GLFW, GLAD, ImGui, OpenCL, zlib).
- `x64/`: Build output directory for executables.

## Dependencies

- **GLFW**: Window and input management.
- **GLAD**: OpenGL loader.
- **ImGui**: Immediate mode graphical user interface.
- **OpenCL**: Parallel computing support.
- **zlib**: Compression library.

## License

This project is licensed under the terms found in the `LICENSE` file.
