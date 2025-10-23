# Quick Start Guide - Osmos Remake

## 🚀 Get Running in 5 Minutes

### Step 1: Install Tools (5 minutes)

**Windows Users:**

1. **Visual Studio 2019 or later**
   - Download: https://visualstudio.microsoft.com/
   - Select "Desktop development with C++"

2. **CMake**
   - Download: https://cmake.org/download/
   - Add to PATH

3. **vcpkg (for SDL2)**
   ```powershell
   git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
   cd C:\vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg install sdl2:x64-windows
   ```

### Step 2: Build Project (2 minutes)

```powershell
# Navigate to project
cd osmos-remake

# Create build directory
mkdir build
cd build

# Configure
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

# Build
cmake --build . --config Release

# Run
cd bin\Release
.\OsmosRemake.exe
```

### Step 3: Enjoy! 🎮

You should see:
- A window with a glowing cyan circle
- The circle pulses and changes color
- FPS counter in title bar

---

## 📋 Controls

| Key | Action |
|-----|--------|
| **ESC** | Exit game |
| **1** | 0.25x speed (slow motion) |
| **2** | 0.5x speed |
| **3** | 1.0x speed (normal) |
| **4** | 2.0x speed (fast forward) |
| **+** | Zoom in |
| **-** | Zoom out |

---

## ❓ Troubleshooting

### "SDL2 not found"
```powershell
# Re-run vcpkg
cd C:\vcpkg
.\vcpkg install sdl2:x64-windows
```

### "d3d11.lib not found"
- Open Visual Studio Installer
- Modify installation
- Add "Windows 10 SDK"

### "SDL2.dll not found" at runtime
- Copy from `C:\vcpkg\installed\x64-windows\bin\SDL2.dll`
- To `osmos-remake\build\bin\Release\`

### Black screen
- Check console for errors
- Verify shaders compiled (should see "Shaders compiled successfully")

---

## 🎯 Next Steps

After you have it running:

1. **Read**: `PROJECT_SUMMARY.md` for overview
2. **Study**: `NEXT_STEPS.md` for implementation guide
3. **Implement**: Phase 2 (Physics Engine)
4. **Create**: Something amazing!

---

## 📁 Key Files

- `src/main.cpp` - Entry point
- `src/core/Game.cpp` - Main game loop (start here!)
- `assets/shaders/mote.hlsl` - Glow shader
- `src/graphics/Renderer.cpp` - DirectX 11 rendering

---

## 🎨 Customization Ideas

### Change Mote Color
In `Game.cpp`, line ~14:
```cpp
m_TestMoteColor = Color::PlayerCyan();  // Change to any color!
```

### Change Background
In `Game.cpp`, `Render()` function:
```cpp
m_Renderer->BeginFrame(Color(0.02f, 0.02f, 0.08f)); // RGB values
```

### Adjust Glow Intensity
In `Game.cpp`, shader source:
```hlsl
float coreBrightness = 1.0 + 0.8 * (1.0 - dist * dist);
//                            ^ Increase for stronger glow
```

### Change Pulse Speed
In `Game.cpp`, `Update()` function:
```cpp
float pulseSpeed = 2.0f;  // Increase for faster pulsing
```

---

## 🛠️ Development Workflow

### Making Changes

1. **Edit source files** in `src/`
2. **Rebuild**: `cmake --build . --config Release` (from build dir)
3. **Run**: `.\bin\Release\OsmosRemake.exe`

### Adding New Files

1. Create `.cpp`/`.h` in appropriate `src/` folder
2. Add to `CMakeLists.txt` under `SOURCES` or `HEADERS`
3. Regenerate: `cmake ..` (from build dir)
4. Build: `cmake --build . --config Release`

### Debugging

1. Build Debug version: `cmake --build . --config Debug`
2. Open in Visual Studio: `start OsmosRemake.sln`
3. Set breakpoints and press F5

---

## 📊 Project Status

**Phase 1: Foundation** ✅ COMPLETE
- DirectX 11 renderer
- HLSL shaders
- Camera system
- Time scaling

**Phase 2: Physics** 🚧 TODO
- Mote physics
- Collision detection
- Player control

**Phase 3: Graphics** 📅 PLANNED
- Bloom pipeline
- Particle systems
- Visual effects

**Phase 4+: Gameplay** 📅 PLANNED
- AI behaviors
- Levels
- Polish

---

## 💻 System Requirements

**Minimum:**
- Windows 10
- DirectX 11 capable GPU
- 2 GB RAM
- Visual Studio 2019+

**Recommended:**
- Windows 10/11
- Modern GPU (GTX 1060 or equivalent)
- 4 GB RAM
- Visual Studio 2022

---

## 🌐 Resources

- **Full Documentation**: See `README.md`
- **Build Help**: See `BUILD_INSTRUCTIONS.md`
- **Implementation Guide**: See `NEXT_STEPS.md`
- **Project Overview**: See `PROJECT_SUMMARY.md`

---

## 🎉 You're Ready!

Start exploring the code, make changes, and build your Osmos recreation!

**Key Starting Points:**
- `src/core/Game.cpp` - Main logic
- `src/graphics/Renderer.cpp` - Rendering
- `assets/shaders/mote.hlsl` - Shader effects

**Have fun and happy coding! 🚀✨**
