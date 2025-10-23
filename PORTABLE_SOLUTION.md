# 🎮 TARUS - Simple Portable Solution

## ❌ THE PROBLEM

You're on Ubuntu, developing the code. But TARUS uses **DirectX 11** which:
- Only works on Windows
- Requires Windows build tools (Visual Studio compiler)
- Cannot be compiled on Linux

**You can't build a Windows .exe on Ubuntu.**

---

## ✅ SOLUTIONS

### **Option 1: Pre-Built Release Package (RECOMMENDED)**

Since you can't compile on Ubuntu, you need a **Windows machine to compile once**, then distribute the .exe.

**What you need:**

1. **One-time on Windows machine:**
   - Install Visual Studio (free)
   - Install CMake + vcpkg + SDL2
   - Build TARUS.exe
   - Package it with SDL2.dll

2. **Result: Portable Package**
   ```
   TARUS-Portable/
   ├── TARUS.exe           ← The game
   ├── SDL2.dll            ← Required library
   ├── assets/             ← Shaders
   │   └── shaders/
   └── README.txt          ← Controls
   ```

3. **Distribute:**
   - Zip this folder
   - Anyone can unzip and run TARUS.exe
   - No installation needed!

---

### **Option 2: Use GitHub Actions (AUTOMATED)**

Set up GitHub Actions to **automatically build** the Windows .exe whenever you push code.

**I can create this for you!** Would you like me to?

**How it works:**
1. You push code from Ubuntu to GitHub
2. GitHub builds it on Windows automatically
3. You download the .exe from GitHub Releases
4. Portable package ready!

---

### **Option 3: Cross-Compilation (COMPLEX)**

**NOT RECOMMENDED** - Would require:
- Rewriting renderer for OpenGL/Vulkan
- Replacing DirectX with cross-platform graphics
- Major code changes (days of work)

---

### **Option 4: Build on Windows VM**

Run Windows in a virtual machine on Ubuntu:
- Install VirtualBox or VMware
- Create Windows 10/11 VM
- Build TARUS inside VM
- Copy .exe out

---

## 🎯 RECOMMENDED PATH

### **For Portable .exe Distribution:**

**STEP 1: Build Once on Windows**

On any Windows machine (yours, friend's, VM, cloud):

```cmd
# Install prerequisites (one-time)
- Visual Studio Community (free)
- CMake
- vcpkg + SDL2

# Build TARUS
cd osmos-remake
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release

# Result:
build/bin/Release/TARUS.exe
```

**STEP 2: Create Portable Package**

```
TARUS-Portable/
├── TARUS.exe                    (from build/bin/Release/)
├── SDL2.dll                     (from vcpkg/installed/x64-windows/bin/)
├── assets/
│   └── shaders/
│       ├── mote.hlsl
│       └── fullscreen.hlsl
└── README.txt
```

**STEP 3: Distribute**

Zip the folder. Anyone can:
1. Unzip
2. Double-click TARUS.exe
3. Play!

**No installation needed!**

---

## 🤖 AUTOMATED SOLUTION (GitHub Actions)

Want me to create a GitHub Action that builds TARUS automatically?

**Workflow:**
```yaml
1. You edit code on Ubuntu
2. Git push to GitHub
3. GitHub Actions builds on Windows
4. Download .exe from Releases page
```

**Advantages:**
- No Windows machine needed
- Automatic builds
- Always up-to-date
- Free (GitHub Actions is free)

**I can create the workflow file for you!**

---

## 📦 What You Need for Portable Distribution

### **Minimum Files:**

```
TARUS.exe       - The game (compiled on Windows)
SDL2.dll        - SDL2 library (~1 MB)
```

### **Recommended:**

```
TARUS.exe
SDL2.dll
README.txt      - Controls and info
```

### **With Assets (if loading from files):**

```
TARUS.exe
SDL2.dll
assets/
  └── shaders/
      ├── mote.hlsl
      └── fullscreen.hlsl
```

**Total size: ~2-3 MB** (very portable!)

---

## 🔧 Alternative: Port to OpenGL

**If you want to build on Ubuntu:**

You'd need to:
1. Replace DirectX 11 with OpenGL
2. Replace HLSL shaders with GLSL
3. Update renderer code (~500 lines)
4. Test on Ubuntu

**Time:** 1-2 days of work

**Advantage:** Can build on Ubuntu, run on Linux too

**Would you like me to do this?**

---

## 💡 QUICK SOLUTION FOR RIGHT NOW

### **Do you have access to ANY Windows machine?**

Even temporarily?

**Build there once:**
```cmd
1. Copy osmos-remake folder to Windows
2. Install Visual Studio + CMake + SDL2
3. Run: build.bat
4. Copy build/bin/Release/TARUS.exe + SDL2.dll
5. That's your portable package!
```

### **Don't have Windows?**

**Option A: GitHub Actions**
- Push to GitHub
- Let GitHub build it
- Free, automatic

**Option B: Cloud Windows VM**
- Rent Windows VM for 1 hour (~$1)
- Build TARUS
- Download .exe
- Done!

**Option C: OpenGL Port**
- I rewrite renderer for OpenGL
- Can build on Ubuntu
- Cross-platform

---

## 🎯 WHAT DO YOU PREFER?

**Choose one:**

1. **Get Windows access** (friend's PC, VM, cloud) → Build once → Portable .exe
2. **GitHub Actions** → I create automated build → Download .exe
3. **OpenGL Port** → I rewrite renderer → Build on Ubuntu
4. **Accept Visual Studio** → Use it just to compile → Get .exe

**Each has trade-offs. Which fits your situation best?**

---

## 📝 REALITY CHECK

**Unfortunately:**
- DirectX 11 = Windows only
- Can't compile Windows .exe on Ubuntu
- Need Windows to build, even for portable distribution

**But:**
- Once built → .exe is portable
- GitHub Actions can automate this
- OR I can port to OpenGL (takes time)

**The choice is yours!** Let me know which direction you want to go. 🚀
