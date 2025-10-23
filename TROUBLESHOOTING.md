# 🔧 TARUS Troubleshooting Guide

## ❌ Problem: build.bat does nothing, window closes immediately

### **Diagnosis:**

This usually means:
1. CMake is not installed or not in PATH
2. vcpkg/SDL2 is not set up correctly
3. Script failed silently

### **Solution:**

**STEP 1: Run the Diagnostic Script**

```cmd
diagnose.bat
```

This will tell you exactly what's missing.

**STEP 2: Run the Verbose Build**

```cmd
build-verbose.bat
```

This shows ALL output and saves it to `build.log`.

---

## 🔍 Common Issues & Fixes

### **Issue 1: CMake Not Found**

**Symptoms:**
- build.bat closes immediately
- "cmake is not recognized" error

**Fix:**

1. **Download CMake**: https://cmake.org/download/
2. **During install**: Check "Add CMake to system PATH"
3. **Restart** your command prompt
4. **Test**: Type `cmake --version`

---

### **Issue 2: SDL2 Not Found**

**Symptoms:**
- CMake runs but can't find SDL2
- Error: "Could NOT find SDL2"

**Fix:**

```cmd
# Install vcpkg (one-time)
cd C:\
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Install SDL2
.\vcpkg install sdl2:x64-windows

# Set environment variable
setx VCPKG_ROOT "C:\vcpkg"

# Restart your command prompt!
```

---

### **Issue 3: Visual Studio Not Found**

**Symptoms:**
- CMake can't find compiler
- Error: "No CMAKE_CXX_COMPILER could be found"

**Fix:**

**Option A: Install Visual Studio**
1. Download: https://visualstudio.microsoft.com/
2. Install "Community" edition (free)
3. Select "Desktop development with C++"
4. Restart computer

**Option B: Use Developer Command Prompt**
1. Open Start Menu
2. Search: "Developer Command Prompt for VS"
3. Run build.bat from there

---

### **Issue 4: Build Folder is Empty**

**Symptoms:**
- build.bat runs but build/ folder is empty
- No error messages shown

**This means CMake failed silently.**

**Fix:**

```cmd
# Run verbose build to see what happened
build-verbose.bat

# Check the log
notepad build.log
```

Look for the first ERROR in build.log and fix it.

---

## 🛠️ Step-by-Step Manual Build

If scripts don't work, try building manually:

### **Step 1: Check Prerequisites**

```cmd
# Check CMake
cmake --version
# Should show: cmake version 3.xx.x

# Check compiler (from Developer Command Prompt)
cl
# Should show: Microsoft C/C++ Compiler

# Check vcpkg
dir C:\vcpkg
# Should show vcpkg.exe

# Check SDL2
dir C:\vcpkg\installed\x64-windows\include\SDL2
# Should show SDL.h
```

### **Step 2: Configure**

```cmd
cd osmos-remake
mkdir build
cd build

# With vcpkg:
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

# Without vcpkg (if SDL2 installed system-wide):
cmake ..
```

**Watch for errors!** If you see errors, fix them before continuing.

### **Step 3: Build**

```cmd
cmake --build . --config Release
```

**This should show:**
```
Building CXX object...
Linking CXX executable...
```

### **Step 4: Find the .exe**

```cmd
dir /s /b TARUS.exe
```

This searches for TARUS.exe and shows its full path.

---

## 📋 Checklist Before Building

Before running build.bat, verify:

- [ ] CMake is installed: `cmake --version` works
- [ ] Visual Studio is installed (or running from Developer Command Prompt)
- [ ] vcpkg is installed at C:\vcpkg (or VCPKG_ROOT is set)
- [ ] SDL2 is installed: `vcpkg list` shows sdl2
- [ ] You're in the osmos-remake folder
- [ ] CMakeLists.txt exists in current folder

---

## 🎯 Quick Fix Flow Chart

```
Can't build TARUS?
    ↓
Run: diagnose.bat
    ↓
Any [ERROR] items?
    ↓ YES
Fix the errors:
  - [ERROR] CMake not found → Install CMake
  - [ERROR] SDL2 not found → vcpkg install sdl2:x64-windows
  - [ERROR] No compiler → Install Visual Studio
    ↓
Run: build-verbose.bat
    ↓
Check build.log for errors
    ↓
Fix errors and try again
    ↓
Success! TARUS.exe created
```

---

## 🔬 Advanced Troubleshooting

### **Enable Maximum Debug Output**

```cmd
cd osmos-remake
mkdir build
cd build

# Configure with verbose output
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake --debug-output --trace

# Build with verbose output
cmake --build . --config Release --verbose
```

### **Check CMake Cache**

```cmd
cd build
notepad CMakeCache.txt
```

Look for:
- `SDL2_DIR` - Should point to vcpkg SDL2
- `CMAKE_CXX_COMPILER` - Should point to Visual Studio

### **Clean and Rebuild**

```cmd
# Delete build folder
rmdir /s /q build

# Try again
build-verbose.bat
```

---

## 💡 Alternative: Use Visual Studio Directly

If batch files don't work, use Visual Studio:

1. **Open Visual Studio**
2. **File → Open → CMake**
3. **Select** `CMakeLists.txt`
4. **Wait** for CMake to configure (watch Output window)
5. **Build → Build All** (or Ctrl+Shift+B)
6. **Look for** .exe in Output window

Visual Studio shows errors clearly and handles dependencies better.

---

## 📞 Still Stuck?

### **Gather Information:**

Run these and save output:

```cmd
# System info
diagnose.bat > diagnosis.txt

# Detailed build log
build-verbose.bat
```

Then check:
1. `diagnosis.txt` - Shows what's missing
2. `build.log` - Shows why build failed

### **Common Error Messages:**

**"SDL2 not found"**
```
Fix: vcpkg install sdl2:x64-windows
```

**"No CMAKE_CXX_COMPILER"**
```
Fix: Install Visual Studio with C++ tools
Or: Run from "Developer Command Prompt for VS"
```

**"cmake is not recognized"**
```
Fix: Install CMake and add to PATH
Or: Provide full path to cmake.exe
```

**"d3d11.lib not found"**
```
Fix: Install Windows SDK via Visual Studio Installer
```

---

## 🎓 Understanding the Build Process

### **What build.bat Does:**

```
1. Check for vcpkg/SDL2
   ↓
2. Create build/ folder
   ↓
3. Run CMake (configure)
   - Finds compiler
   - Finds SDL2
   - Generates build files
   ↓
4. Run CMake --build (compile)
   - Compiles .cpp files
   - Links libraries
   - Creates TARUS.exe
   ↓
5. Done!
```

### **If Step 3 Fails:**
- CMake can't find something
- Check diagnose.bat output

### **If Step 4 Fails:**
- Code has errors
- Missing libraries
- Check build.log

---

## ✅ Success Signs

**Build is working when you see:**

```
-- The CXX compiler identification is MSVC
-- Found SDL2: ...
-- Configuring done
-- Generating done
-- Build files written to: ...
[100%] Built target TARUS
Build succeeded.
```

**Build succeeded when:**
```
build\bin\Release\TARUS.exe exists
```

---

## 🚀 Once You Fix the Issue

After fixing:

```cmd
# Clean start
rmdir /s /q build

# Try again
build.bat

# If that works, run the game
run.bat
```

---

**Most issues are:**
1. Missing CMake (install it)
2. Missing SDL2 (vcpkg install)
3. Missing Visual Studio (install it)

**Run diagnose.bat to find out which!** 🔍
