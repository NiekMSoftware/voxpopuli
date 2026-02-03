# Vox Populi - CMake Build

A voxel ray tracing engine adapted from Jacco Bikker's [voxpopuli](https://github.com/jbikker/voxpopuli).

## Prerequisites

- CMake 3.20+
- Visual Studio 2022 (C++ Desktop Development workload)
- OpenCL SDK (headers/libs bundled in `lib/OpenCL`)

## Building

### Initial Setup & Build

```powershell
# Configure and build (Debug)
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Debug --target demo

# Or Release
cmake --build build --config Release --target demo
```

Output: `x64/Debug/demo.exe` or `x64/Release/demo.exe`

### Clean Rebuild

```powershell
# Remove build artifacts
Remove-Item build -Recurse -Force
Remove-Item x64 -Recurse -Force

# Rebuild
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Debug --target demo
```

Or use a single command:
```powershell
cmake --build build --target clean
cmake --build build --config Debug --target demo
```

### Using Visual Studio IDE

1. Open the project root folder in Visual Studio 2022
2. Wait for CMake to configure automatically
3. Select `demo` target in the solution explorer
4. Build (`Ctrl+Shift+B`)

## Development

### Core Files

- **Renderer** (`engine/renderer.h`, `engine/renderer.cpp`)
    - `Init()` - Startup setup
    - `Tick(float deltaTime)` - Per-frame logic
    - `Trace(Ray&)` - Ray tracing implementation
    - `UI()` - ImGui debug interface

- **Scene** (`engine/scene.h`, `engine/scene.cpp`)
    - `FindNearest(Ray&)` - Ray-voxel intersection
    - `IsOccluded(Ray&)` - Occlusion testing
    - Grid-based voxel storage

- **Camera** (`engine/camera.h`, `engine/camera.cpp`)
    - `GetPrimaryRay()` - Generate camera rays
    - `HandleInput()` - Keyboard/mouse control

### Customization

**Modify Scene:**
Edit `WORLDSIZE` in `engine/scene.h` (power of 2, max 512)

**Change Screen Resolution:**
Edit `SCRWIDTH` and `SCRHEIGHT` in `tmpl8/template/common.h`

**Input Handling:**
Override in `Renderer` class:
```cpp
void MouseMove(int x, int y);
void MouseDown(int button);
void KeyDown(int key);
```

## Dependencies

- **GLFW** - Window management & input
- **GLAD** - OpenGL loader
- **ImGui** - Immediate mode GUI
- **OpenCL** - GPU parallel computing
- **zlib** - Data compression

## Configuration

**common.h settings:**
```cpp
#define SCRWIDTH    640         // Screen width
#define SCRHEIGHT   400         // Screen height
#define DOUBLESIZE              // 2x upscaling (comment to disable)
// #define FULLSCREEN            // Fullscreen mode (comment to disable)
```

**scene.h settings:**
```cpp
#define WORLDSIZE   128         // Voxel grid size (power of 2)
```

## Camera Controls

- **WASD** - Move forward/backward and strafe
- **Arrow Keys** - Look around
- **R/F** - Move up/down
- **Mouse** - Hover to inspect voxels in ImGui