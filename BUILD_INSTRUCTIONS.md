# Build Instructions for Osmos Remake

## Platform: Windows (Primary Target)

This project is designed for **Windows** as it uses DirectX 11 for rendering.

---

## Prerequisites

### 1. Install Visual Studio 2019 or Later
- Download from: https://visualstudio.microsoft.com/
- During installation, select **"Desktop development with C++"**
- Make sure **Windows SDK** is included

### 2. Install CMake
- Download from: https://cmake.org/download/
- Version 3.15 or later required
- Add CMake to system PATH during installation

### 3. Install vcpkg (Recommended for SDL2)
```powershell
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
.\bootstrap-vcpkg.bat

# Install SDL2
.\vcpkg install sdl2:x64-windows

# Integrate with Visual Studio (optional)
.\vcpkg integrate install
```

**Alternative:** Download SDL2 manually from https://www.libsdl.org/download-2.0.php
- Download the "Development Libraries" (SDL2-devel-x.x.x-VC.zip)
- Extract to a known location
- You'll need to specify SDL2 path when running CMake

---

## Building the Project

### Method 1: Using vcpkg (Recommended)

1. **Open PowerShell or Command Prompt**

2. **Navigate to project directory:**
```powershell
cd path\to\osmos-remake
```

3. **Create build directory:**
```powershell
mkdir build
cd build
```

4. **Generate project files with CMake:**
```powershell
cmake .. -DCMAKE_TOOLCHAIN_FILE="C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
```

5. **Build the project:**
```powershell
# Debug build
cmake --build . --config Debug

# Or Release build (recommended for better performance)
cmake --build . --config Release
```

6. **Run the executable:**
```powershell
cd bin\Release
.\OsmosRemake.exe
```

### Method 2: Using Visual Studio Solution

1. **Open Visual Studio**
2. **File → Open → CMake** and select `CMakeLists.txt`
3. Visual Studio will automatically configure the project
4. Select build configuration (Debug/Release) from toolbar
5. Press **F5** to build and run

### Method 3: Manual SDL2 Installation

If not using vcpkg:

1. **Download SDL2** development libraries
2. **Extract** to a folder (e.g., `C:\SDL2`)
3. **Set environment variable:**
```powershell
$env:SDL2_DIR = "C:\SDL2"
```

4. **Generate with CMake:**
```powershell
cmake .. -DSDL2_DIR="C:/SDL2"
```

---

## Troubleshooting

### Problem: CMake can't find SDL2
**Solution:**
- Make sure vcpkg is properly integrated
- Or set SDL2_DIR environment variable to SDL2 installation path
- Try: `cmake .. -DCMAKE_PREFIX_PATH="C:/path/to/SDL2"`

### Problem: DirectX headers not found
**Solution:**
- Install Windows SDK via Visual Studio Installer
- Ensure you're building on Windows (DirectX 11 is Windows-only)

### Problem: "d3d11.lib not found"
**Solution:**
- Open Visual Studio Installer
- Modify your VS installation
- Under "Individual Components", ensure "Windows 10 SDK" is checked

### Problem: Runtime error "SDL2.dll not found"
**Solution:**
- Copy SDL2.dll to the executable directory (bin/Release or bin/Debug)
- With vcpkg, this should happen automatically
- Manual: Copy from SDL2\lib\x64\SDL2.dll to bin folder

### Problem: Shader compilation errors
**Solution:**
- Shaders are embedded in Game.cpp for now (no external files needed)
- Check console output for specific HLSL errors
- Common issues: typos in HLSL syntax, missing semicolons

---

## Project Structure After Build

```
osmos-remake/
├── build/
│   ├── bin/
│   │   ├── Debug/
│   │   │   ├── OsmosRemake.exe
│   │   │   └── SDL2.dll
│   │   └── Release/
│   │       ├── OsmosRemake.exe
│   │       └── SDL2.dll
│   └── [cmake files]
├── src/
├── assets/
└── CMakeLists.txt
```

---

## Running the Application

### First Run
```powershell
cd build\bin\Release
.\OsmosRemake.exe
```

### What You Should See
- A window titled "Osmos Remake"
- Dark blue/purple background
- A glowing cyan circle in the center
- The circle pulses and changes color
- FPS counter in window title

### Controls
- **ESC** - Exit
- **1** - 0.25x time scale (slow motion)
- **2** - 0.5x time scale
- **3** - 1.0x time scale (normal)
- **4** - 2.0x time scale (fast forward)
- **+** - Zoom in
- **-** - Zoom out

---

## Development Workflow

### Quick Rebuild
```powershell
# From build directory
cmake --build . --config Release

# Run
cd bin\Release
.\OsmosRemake.exe
```

### Clean Build
```powershell
# Delete build directory
cd ..
rmdir /s /q build

# Regenerate
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE="path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake --build . --config Release
```

### Adding New Files
1. Create new .cpp/.h files in appropriate src/ subdirectory
2. Add them to `CMakeLists.txt` under `SOURCES` or `HEADERS`
3. Regenerate CMake: `cmake ..` (from build directory)
4. Build: `cmake --build . --config Release`

---

## Performance Tips

- **Use Release build** for actual gameplay (20-30% faster than Debug)
- **Enable VSync** (default) to prevent screen tearing
- **HDR rendering** is enabled by default for bloom effects
- Monitor FPS in window title

---

## Next Steps After Successful Build

✅ **Phase 1 Complete!** You now have:
- Working DirectX 11 renderer
- Soft glowing mote shader
- Camera system with zoom
- Time scaling

🚀 **Next: Phase 2 - Physics Engine**
See PHYSICS_IMPLEMENTATION.md for detailed physics implementation guide.

---

## Support

If you encounter issues:
1. Check this troubleshooting section
2. Verify all prerequisites are installed
3. Check CMake output for specific errors
4. Ensure you're on Windows (DirectX 11 requirement)

Common Windows SDK versions that work:
- Windows 10 SDK (10.0.19041.0 or later)
- Windows 11 SDK

---

## Build Configuration Options

You can customize the build with CMake options:

```powershell
# Specify build type
cmake .. -DCMAKE_BUILD_TYPE=Release

# Specify generator (Visual Studio version)
cmake .. -G "Visual Studio 16 2019" -A x64

# Enable verbose output
cmake --build . --config Release --verbose
```

---

## Linux/Mac Note

This project uses DirectX 11, which is **Windows-only**. To port to Linux/Mac:
- Replace DirectX 11 with OpenGL or Vulkan
- Replace HLSL shaders with GLSL
- Significant renderer changes required

A future version may include OpenGL backend for cross-platform support.
