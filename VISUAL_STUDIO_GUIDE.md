# 🎯 Visual Studio CMake Guide for TARUS

## 📂 You Opened CMakeLists.txt - Now What?

When you open a CMake project in Visual Studio, it works differently than a .sln solution. Here's your complete guide!

---

## 🔍 Where Is Everything?

### **1. Select Build Configuration (Debug/Release)**

**Location:** Top toolbar, center-left area

```
┌─────────────────────────────────────────┐
│ File  Edit  View  ...                  │
├─────────────────────────────────────────┤
│ ▶ [x64-Debug ▼]  [TARUS.exe ▼]        │  ← HERE!
│    ^^^^^^^^^^^                          │
│    Click this dropdown!                 │
└─────────────────────────────────────────┘
```

**You'll see options like:**
- `x64-Debug` ← Slower, easier to debug
- `x64-Release` ← **FASTER, CHOOSE THIS!**
- `x86-Debug`
- `x86-Release`

**👉 Select: `x64-Release`** for best performance!

---

### **2. Build the Project**

**Option A: Menu Bar**
```
Build → Build All
```
Or press: **Ctrl + Shift + B**

**Option B: Right-Click**
1. Right-click `CMakeLists.txt` in Solution Explorer
2. Click **"Build"**

**Option C: Toolbar**
Look for the **green play button (▶)** in the top toolbar

---

### **3. Find the Built .exe**

After building successfully, Visual Studio shows where the files are:

**Check the Output Window:**
- Go to: `View → Output` (or **Ctrl + Alt + O**)
- Look for a line like:
  ```
  TARUS.vcxproj -> C:\...\osmos-remake\out\build\x64-Release\TARUS.exe
  ```

**Default Locations:**

Visual Studio puts builds in the `out` folder:

```
osmos-remake/
├── out/
│   └── build/
│       ├── x64-Debug/
│       │   └── TARUS.exe       ← Debug build
│       └── x64-Release/
│           └── TARUS.exe       ← Release build (USE THIS!)
```

**Not in `build/bin/Release/` like the batch files!**

Visual Studio uses a different folder structure.

---

## ▶️ How to Run TARUS

### **Method 1: Run from Visual Studio (Easiest)**

1. **Make sure** you selected `x64-Release` (top toolbar)
2. Click the **green play button ▶** (next to the dropdown)
   - Or press **F5** (with debugging)
   - Or press **Ctrl + F5** (without debugging, BETTER!)

**What happens:**
- Visual Studio builds (if needed)
- Launches TARUS.exe
- Game window appears!

### **Method 2: Run Manually**

1. **Find the .exe** (see section 3 above)
2. **Navigate** to that folder in File Explorer
3. **Double-click** `TARUS.exe`

**Example path:**
```
C:\Users\YourName\source\repos\osmos-remake\out\build\x64-Release\TARUS.exe
```

---

## 🗂️ Visual Studio CMake Project Structure

### **Solution Explorer View:**

```
📁 osmos-remake (CMake Project)
├── 📁 out (Build output - auto-generated)
├── 📁 src
│   ├── 📁 core
│   ├── 📁 graphics
│   ├── 📁 physics
│   └── main.cpp
├── 📁 assets
│   └── 📁 shaders
├── 📄 CMakeLists.txt  ← This is what you opened
└── 📄 CMakeSettings.json (auto-generated)
```

**Note:** You won't see a traditional .sln file. CMake projects work differently!

---

## 🎛️ Visual Studio Toolbar Explained

```
┌───────────────────────────────────────────────────────────┐
│  ▶  [x64-Release ▼]  [TARUS.exe ▼]  [Local Windows Deb▼] │
│  │         │               │                  │            │
│  │         │               │                  └─ Platform  │
│  │         │               └─ Startup Item                 │
│  │         └─ Configuration (Debug/Release)                │
│  └─ Run button                                             │
└───────────────────────────────────────────────────────────┘
```

### **What Each Means:**

1. **▶ (Play Button)**: Build and run TARUS
2. **Configuration Dropdown**: Choose Debug or Release
3. **Startup Item**: Which executable to run (should say TARUS.exe)
4. **Platform**: Target architecture (should say "Local Windows Debugger" or similar)

---

## 🔧 First-Time Setup Checklist

When you first open the CMake project:

### **✅ Visual Studio Will:**

1. **Detect** it's a CMake project
2. **Generate** build files automatically
3. **Download** any needed components
4. **Show** "CMake generation finished" in Output window

**This takes 30-60 seconds the first time.**

### **⚠️ If You See Errors:**

**"SDL2 not found"**
```
Solution:
1. Install vcpkg: C:\vcpkg
2. Install SDL2: vcpkg install sdl2:x64-windows
3. Tell Visual Studio about vcpkg:
   - Project → CMake Settings for TARUS
   - Add CMake toolchain file:
     C:\vcpkg\scripts\buildsystems\vcpkg.cmake
```

**"CMake generation failed"**
```
Solution:
1. View → Output
2. Select "CMake" from dropdown
3. Read error message
4. Usually: missing SDK or SDL2
```

---

## 📊 CMake Settings (Advanced)

To configure CMake in Visual Studio:

1. **Right-click** `CMakeLists.txt` in Solution Explorer
2. Click **"CMake Settings for TARUS"**
3. You'll see a JSON editor

**Example configuration:**

```json
{
  "configurations": [
    {
      "name": "x64-Release",
      "generator": "Ninja",
      "configurationType": "Release",
      "buildRoot": "${projectDir}\\out\\build\\${name}",
      "installRoot": "${projectDir}\\out\\install\\${name}",
      "cmakeCommandArgs": "-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake",
      "buildCommandArgs": "",
      "ctestCommandArgs": "",
      "inheritEnvironments": [ "msvc_x64_x64" ]
    }
  ]
}
```

**Key part:**
```json
"cmakeCommandArgs": "-DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
```
This tells CMake where to find SDL2!

---

## 🎮 Step-by-Step: First Run

### **Complete Walkthrough:**

#### **1. Open the Project**
```
File → Open → CMake
Navigate to: osmos-remake folder
Select: CMakeLists.txt
Click: Open
```

#### **2. Wait for CMake Generation**
- Check **Output** window (View → Output)
- Select **"CMake"** from dropdown
- Wait for "CMake generation finished"
- Should take 30-60 seconds

#### **3. Configure for vcpkg (if SDL2 not found)**
```
Project → CMake Settings for TARUS
Add this line in cmakeCommandArgs:
  -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
Save (Ctrl+S)
Wait for CMake to regenerate
```

#### **4. Select Release Build**
- Top toolbar: Click dropdown that says "x64-Debug"
- Select: **x64-Release**

#### **5. Build**
```
Build → Build All
Or: Ctrl + Shift + B
```

Watch the **Output** window for progress.

#### **6. Run**
```
Click green ▶ button
Or: Ctrl + F5 (without debugger - BETTER!)
Or: F5 (with debugger)
```

#### **7. Play!**
- Game window should appear
- Console shows initialization
- You see glowing motes
- **SUCCESS!** 🎉

---

## 🐛 Troubleshooting Visual Studio

### **Problem: "Cannot find SDL2"**

**Solution:**
1. Install SDL2:
   ```
   vcpkg install sdl2:x64-windows
   ```

2. Configure CMake settings:
   ```
   Project → CMake Settings for TARUS
   Add vcpkg toolchain file path
   ```

3. Regenerate:
   ```
   Project → Delete Cache and Reconfigure
   ```

### **Problem: "Green play button is grayed out"**

**Solution:**
- CMake generation might have failed
- Check Output → CMake for errors
- Make sure "TARUS.exe" is selected in startup item dropdown

### **Problem: "Can't find the .exe file"**

**Check Output window:**
```
View → Output
Dropdown: "Build"
Look for line: "TARUS.vcxproj -> [path to exe]"
```

**Common paths:**
```
out\build\x64-Release\TARUS.exe
out\build\x64-Debug\TARUS.exe
```

### **Problem: "SDL2.dll not found" when running**

**Solution:**
Visual Studio should copy it automatically, but if not:

```
Copy from: C:\vcpkg\installed\x64-windows\bin\SDL2.dll
To: out\build\x64-Release\SDL2.dll
```

Or add this to CMakeLists.txt (already done):
```cmake
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)
```

### **Problem: Builds but crashes immediately**

**Check:**
1. Built in **Release** mode (not Debug)?
2. Console window shows error messages?
3. Graphics drivers up to date?
4. GPU supports DirectX 11?

---

## 🎯 Quick Reference

### **Keyboard Shortcuts:**

| Shortcut | Action |
|----------|--------|
| **Ctrl + Shift + B** | Build All |
| **F5** | Run with debugger |
| **Ctrl + F5** | Run without debugger (BETTER for games!) |
| **Ctrl + Alt + O** | Open Output window |
| **Ctrl + Shift + O** | Open file |
| **Ctrl + ,** | Quick search |

### **Important Windows:**

| Window | How to Open |
|--------|-------------|
| **Output** | View → Output (Ctrl + Alt + O) |
| **Error List** | View → Error List (Ctrl + \\, E) |
| **Solution Explorer** | View → Solution Explorer (Ctrl + Alt + L) |
| **CMake Settings** | Right-click CMakeLists.txt → CMake Settings |

---

## 📁 Where Files Actually Are

### **Your Code (Source):**
```
osmos-remake/src/
osmos-remake/assets/
```

### **Build Output (Generated by VS):**
```
osmos-remake/out/build/x64-Release/
  ├── TARUS.exe          ← The game!
  ├── SDL2.dll           ← Required library
  └── assets/            ← Copied shaders
      └── shaders/
```

### **Intermediate Files (Can delete):**
```
osmos-remake/out/build/x64-Release/
  ├── CMakeFiles/
  ├── *.obj
  └── other build artifacts
```

---

## 💡 Pro Tips

### **Tip 1: Always Use Release for Gaming**
```
Debug: Slower, easier to find bugs
Release: FAST, optimized, smooth 60 FPS
```

### **Tip 2: Use Ctrl+F5 (Not F5)**
```
F5: Runs with debugger (slower, pauses on errors)
Ctrl+F5: Runs standalone (faster, better for games)
```

### **Tip 3: Check Output Window**
```
Output window tells you everything:
- Where the .exe is
- Compilation errors
- CMake status
```

### **Tip 4: Rebuild Clears Everything**
```
Build → Rebuild All
This fixes 90% of weird issues
```

### **Tip 5: Delete Cache If Stuck**
```
Project → Delete Cache and Reconfigure
Forces CMake to start fresh
```

---

## 🎨 Visual Studio Layout

### **Recommended Layout for CMake Projects:**

```
┌─────────────────────────────────────────────┐
│  Menu Bar: File Edit View Build...         │
├─────────────────────────────────────────────┤
│  Toolbar: ▶ [x64-Release▼] [TARUS.exe▼]   │
├──────────────┬──────────────────────────────┤
│              │                              │
│  Solution    │    Code Editor               │
│  Explorer    │    (main.cpp, etc.)          │
│              │                              │
│  - src/      │                              │
│  - assets/   │                              │
│  - CMake...  │                              │
│              │                              │
├──────────────┴──────────────────────────────┤
│  Output Window                              │
│  CMake generation finished.                 │
│  Build succeeded.                           │
└─────────────────────────────────────────────┘
```

---

## ✅ Success Checklist

After opening in Visual Studio:

- [ ] CMake generation succeeded (check Output)
- [ ] SDL2 found (no errors about SDL2)
- [ ] Selected `x64-Release` configuration
- [ ] Build succeeded (Ctrl+Shift+B)
- [ ] Found TARUS.exe in output folder
- [ ] Can run with Ctrl+F5
- [ ] Game window appears
- [ ] See glowing motes
- [ ] Can play the game!

**All checked? You're done!** 🎉

---

## 🚀 Now You're Ready!

### **To Build & Run:**

1. **Open** `CMakeLists.txt` in Visual Studio
2. **Select** `x64-Release` (top toolbar)
3. **Press** `Ctrl + F5`
4. **Play!** 🎮

### **To Make Changes:**

1. **Edit** source files (.cpp, .h)
2. **Save** (Ctrl + S)
3. **Build** (Ctrl + Shift + B)
4. **Run** (Ctrl + F5)

---

## 🎁 Quick Summary

**Q: Where is Debug/Release?**
**A:** Top toolbar dropdown (center-left)

**Q: How to build?**
**A:** Ctrl + Shift + B

**Q: Where is the .exe?**
**A:** Check Output window, usually in `out\build\x64-Release\`

**Q: How to run?**
**A:** Green play button ▶ or Ctrl + F5

**Q: Nothing works!**
**A:**
1. Check Output window for errors
2. Make sure SDL2 installed via vcpkg
3. Select x64-Release configuration
4. Try: Project → Delete Cache and Reconfigure

---

**You've got this!** Visual Studio's CMake support is powerful once you know where everything is! 🚀

**Now go build TARUS and enjoy those beautiful glowing motes!** ✨🎮
