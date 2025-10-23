# Quick Build & Run Guide for TARUS

## 🚀 Fastest Way to Build & Run

### **Option 1: Use the Build Scripts (Easiest)**

#### **Windows:**

1. **Build:**
   ```cmd
   build.bat
   ```

2. **Run:**
   ```cmd
   run.bat
   ```

That's it! 🎉

---

### **Option 2: Manual Build (More Control)**

#### **Prerequisites:**

1. **Install Visual Studio 2019+** with C++ tools
2. **Install CMake 3.15+**
3. **Install SDL2** via vcpkg:
   ```powershell
   # Install vcpkg (one-time)
   git clone https://github.com/Microsoft/vcpkg.git C:\vcpkg
   cd C:\vcpkg
   .\bootstrap-vcpkg.bat

   # Install SDL2
   .\vcpkg install sdl2:x64-windows

   # Set environment variable (optional but helpful)
   setx VCPKG_ROOT "C:\vcpkg"
   ```

#### **Build Steps:**

```powershell
# 1. Open PowerShell in the TARUS directory
cd path\to\osmos-remake

# 2. Create build directory
mkdir build
cd build

# 3. Configure (with vcpkg)
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

# 4. Build
cmake --build . --config Release

# 5. Run
cd bin\Release
.\TARUS.exe
```

---

## 🎮 What You'll See

When you run **TARUS.exe**, you'll see:

1. **Console window** with initialization messages
2. **Game window** (1280x720) with dark space background
3. **Your cyan player mote** in the center
4. **15 colorful passive motes** around you
5. **Beautiful bloom glow** around all motes ✨

---

## 🕹️ Controls

| Input | Action |
|-------|--------|
| **Left Click** | Propel toward mouse cursor |
| **1** | 0.25x time (slow motion) |
| **2** | 0.5x time |
| **3** | 1.0x time (normal) |
| **4** | 2.0x time (fast) |
| **B** | Toggle bloom on/off |
| **[** | Decrease bloom intensity |
| **]** | Increase bloom intensity |
| **+** | Zoom in |
| **-** | Zoom out |
| **ESC** | Exit game |

---

## 🐛 Troubleshooting

### **"SDL2.dll not found"**

**Solution 1** (Automatic with vcpkg):
- CMake should copy it automatically
- Check `build\bin\Release\` for SDL2.dll

**Solution 2** (Manual):
```cmd
copy C:\vcpkg\installed\x64-windows\bin\SDL2.dll build\bin\Release\
```

### **"d3d11.lib not found"**

**Solution:**
- Install Windows SDK via Visual Studio Installer
- Modify VS installation → Add "Windows 10 SDK"

### **"CMake not found"**

**Solution:**
- Download from https://cmake.org/download/
- During install, choose "Add CMake to PATH"

### **Black screen / Immediate crash**

**Check:**
1. Console window for error messages
2. Your GPU supports DirectX 11
3. Graphics drivers are up to date

### **Shader compilation errors**

**This is unlikely** (shaders are embedded), but if it happens:
- Check console for specific HLSL errors
- Ensure you have the latest code (no manual edits to shaders)

---

## 📊 Build Output

After successful build, you'll have:

```
build/
├── bin/
│   └── Release/
│       ├── TARUS.exe          ← The game!
│       └── SDL2.dll           ← Required library
└── [cmake files...]
```

**File Sizes (approximate):**
- TARUS.exe: ~200-500 KB
- SDL2.dll: ~1-2 MB

---

## ⚡ Quick Test Checklist

After running TARUS.exe, verify:

- [ ] Window opens (1280x720)
- [ ] You see a cyan glowing mote (player)
- [ ] You see ~15 other colored motes
- [ ] Motes have beautiful bloom glow
- [ ] Clicking mouse propels your mote
- [ ] You can absorb smaller motes
- [ ] Pressing B toggles bloom
- [ ] FPS shown in title bar

If all checked ✅ - **SUCCESS!** 🎉

---

## 🎯 First Time Playing?

**Try this sequence:**

1. **Launch** TARUS.exe
2. **Press 1** (slow motion for learning)
3. **Click near a smaller mote** (green or purple)
4. **Watch yourself move** toward it
5. **Absorb it** when you collide (you'll grow!)
6. **Press B** to see bloom difference
7. **Press 3** to return to normal speed
8. **Absorb all motes** to win!

---

## 🔧 Development Build

For debugging:

```powershell
# Build Debug version
cmake --build . --config Debug

# Run with debugger
cd bin\Debug
TARUS.exe
```

Debug builds have:
- ✅ Better error messages
- ✅ Slower but more detailed
- ✅ Great for development

---

## 📈 Performance Tips

If you experience low FPS:

1. **Press B** to disable bloom (saves ~1ms)
2. **Close other apps** to free GPU
3. **Update graphics drivers**
4. **Build Release** not Debug
5. **Check GPU usage** (should be ~10-15%)

**Target Performance:**
- FPS: 60 (VSync on)
- Frame time: ~16.6ms
- GPU usage: 10-20%

---

## 🎨 Visual Quality Settings

Modify bloom settings in-game:

- **Subtle glow**: Press **[** several times
- **Strong bloom**: Press **]** several times
- **No bloom**: Press **B**
- **Default**: Bloom ON, intensity 0.8

---

## 🌟 What Makes TARUS Special

When you run it, you'll notice:

1. **Physics**: Every propulsion feels realistic
2. **Bloom**: Professional-quality glow effects
3. **Colors**: Each mote has unique color
4. **Smooth**: 60 FPS even with effects
5. **Strategic**: Every move costs mass

**This isn't just a demo - it's a real game!** 🎮

---

## 📞 Still Having Issues?

**Check these files:**
1. **BUILD_INSTRUCTIONS.md** - Detailed build guide
2. **README_TARUS.md** - Full game documentation
3. **PHASE_3_COMPLETE.md** - Latest features

**Common solutions:**
- Reinstall Visual Studio with C++ tools
- Reinstall SDL2: `vcpkg remove sdl2:x64-windows && vcpkg install sdl2:x64-windows`
- Use Visual Studio CMake integration (File → Open → CMake)
- Check Windows SDK is installed

---

## 🎉 Success!

Once you see the glowing motes on screen:

**You've successfully built and run TARUS!**

Now go absorb some motes and enjoy the beautiful bloom! ✨

---

**Happy Gaming!** 🚀🎮🌌
