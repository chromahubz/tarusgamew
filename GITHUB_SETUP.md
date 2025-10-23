# 🚀 Get Your TARUS.exe Without Windows Tools!

## The Problem You Had

- Developing on Ubuntu
- TARUS uses DirectX 11 (Windows-only)
- Can't compile Windows .exe on Linux
- Don't want to install Visual Studio

## ✅ The Solution: GitHub Actions

GitHub will automatically build TARUS.exe for you on Windows servers - **for free!**

---

## 📋 Setup (One-Time, 5 Minutes)

### Step 1: Push to GitHub

If you don't have a GitHub repo yet:

```bash
cd /home/ubuntu/Desktop/claudecode/osmos-remake

# Initialize git (if not done)
git init

# Add all files
git add .

# First commit
git commit -m "Initial TARUS project"

# Create repo on GitHub (go to github.com, create new repo called "tarus")
# Then connect:
git remote add origin https://github.com/YOUR_USERNAME/tarus.git
git branch -M main
git push -u origin main
```

### Step 2: That's It!

GitHub Actions will automatically:
1. Detect the `.github/workflows/build.yml` file
2. Start building on Windows servers
3. Create a portable TARUS.exe package

---

## 📦 How to Get Your .exe

### After Every Push:

1. Go to your GitHub repo
2. Click **"Actions"** tab
3. Click the latest workflow run
4. Wait for it to finish (2-3 minutes)
5. Download **"TARUS-Windows-x64"** artifact

### What You Get:

```
TARUS-Windows-x64.zip
├── TARUS.exe           ← The game!
├── SDL2.dll            ← Required library
├── assets/             ← Shaders
│   └── shaders/
└── README.txt          ← Controls
```

### Unzip and Run:

```
unzip TARUS-Windows-x64.zip
cd TARUS-Windows-x64
./TARUS.exe
```

**No installation needed!** Just double-click TARUS.exe on Windows.

---

## 🔄 Your New Workflow

### On Ubuntu (Development):

```bash
# Make changes to code
nano src/core/Game.cpp

# Commit
git add .
git commit -m "Added new feature"

# Push to GitHub
git push
```

### On GitHub (Automatic Build):

- GitHub Actions builds TARUS.exe
- Takes 2-3 minutes
- No action needed from you!

### Download & Test:

1. Go to GitHub → Actions
2. Download artifact
3. Test on Windows

---

## 🎯 Benefits

✅ **No Windows tools needed** on your Ubuntu machine
✅ **Automatic builds** every time you push
✅ **Free** (GitHub Actions is free for public repos)
✅ **Portable .exe** ready to distribute
✅ **Always up-to-date** builds

---

## 🐛 Troubleshooting

### "Actions tab is disabled"

- Go to Settings → Actions → General
- Enable "Allow all actions and reusable workflows"

### "Build failed"

- Click on the failed workflow
- Check the error logs
- Usually: missing files or compilation errors
- Fix the code and push again

### "Can't find artifact"

- Make sure workflow finished successfully (green checkmark)
- Artifacts expire after 90 days (configurable)
- Just push again to trigger new build

---

## 📊 Checking Build Status

### View Build Progress:

```
Repo → Actions → Click latest run → Watch live logs
```

### Build Steps:

1. ✅ Checkout code
2. ✅ Setup CMake
3. ✅ Setup vcpkg
4. ✅ Install SDL2
5. ✅ Configure CMake
6. ✅ Build TARUS (compilation happens here)
7. ✅ Package portable build
8. ✅ Upload artifact

Each step shows live output!

---

## 🎮 Distribute Your Game

### To Share TARUS:

1. Download artifact from GitHub Actions
2. Rename to `TARUS-v1.0.zip`
3. Share the zip file
4. Users unzip and run TARUS.exe

### For Official Releases:

Tag your commit:

```bash
git tag -a v1.0 -m "First release"
git push origin v1.0
```

GitHub Actions will automatically create a **Release** with TARUS.exe attached!

---

## 🔧 Advanced: Customize the Build

Edit `.github/workflows/build.yml`:

```yaml
# Change when builds trigger
on:
  push:
    branches: [ main, master, develop ]  # Add branches

# Change build config
cmake --build build --config Release  # or Debug
```

---

## 💡 Quick Commands Reference

### Development Cycle:

```bash
# On Ubuntu - Make changes
nano src/physics/Mote.cpp

# Commit & push
git add .
git commit -m "Updated physics"
git push

# Wait 2-3 minutes → GitHub builds TARUS.exe
# Download from Actions tab
# Test on Windows
```

---

## ✨ What This Solves

Before:
- ❌ Can't build on Ubuntu
- ❌ Need Visual Studio
- ❌ Manual Windows setup

After:
- ✅ Develop on Ubuntu
- ✅ Push to GitHub
- ✅ Download .exe
- ✅ Zero Windows tools needed!

---

## 🚀 Next Steps

1. **Push your code to GitHub** (if not done)
2. **Check Actions tab** - build should start automatically
3. **Download artifact** - get your TARUS.exe
4. **Test on Windows** - just run it!

That's it! No Visual Studio, no Windows build tools, no hassle. 🎉
