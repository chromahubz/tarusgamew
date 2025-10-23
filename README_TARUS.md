# TARUS

A physics-based absorption game inspired by Osmos, featuring DirectX 11 graphics, realistic Newtonian physics, and beautiful glowing visual effects.

## 🎮 Game Concept

Control a glowing mote in a vast 2D space. Absorb smaller motes to grow larger while avoiding being absorbed by bigger ones. Strategic propulsion using mass ejection creates a unique risk-reward gameplay loop.

---

## ✨ Features

### Phase 2 COMPLETE - Core Physics! ✅

- ✅ **Newtonian Physics Engine**
  - Mass-based propulsion (eject mass → gain velocity)
  - Conservation of momentum
  - Realistic collision detection
  - Smooth physics integration

- ✅ **Absorption Mechanics**
  - Larger motes absorb smaller ones
  - Mass and momentum transfer
  - Color blending on absorption
  - Win/lose conditions

- ✅ **Player Control**
  - Click to propel toward cursor
  - Each propulsion costs mass (5%)
  - Smooth camera follow
  - Time scaling (slow-motion)

- ✅ **DirectX 11 Graphics**
  - Soft glowing mote shaders (HLSL)
  - HDR rendering pipeline
  - Anti-aliased edges
  - Beautiful color palettes

### In Development (Phase 3+)

- 🚧 Bloom post-processing
- 🚧 Particle effects (trails, bursts)
- 🚧 AI motes (hunter, flee behaviors)
- 🚧 Gravitational attractors/repulsors
- 🚧 Level progression
- 🚧 UI/HUD system

---

## 🎯 How to Play

### Objective
Absorb all motes to win! But be careful - if a larger mote touches you, you'll be absorbed!

### Controls

| Input | Action |
|-------|--------|
| **Left Mouse Click** | Propel toward cursor (costs mass!) |
| **Mouse Wheel / +/-** | Zoom in/out |
| **1** | 0.25x speed (slow motion) |
| **2** | 0.5x speed |
| **3** | 1.0x speed (normal) |
| **4** | 2.0x speed (fast forward) |
| **ESC** | Exit game |

### Tips
- **Strategy over speed**: Every propulsion costs mass
- **Plan your path**: Use slow motion (key 1) to plan
- **Size matters**: You can only absorb motes ~90% your size or smaller
- **Similar sizes**: Motes of similar size bounce off each other
- **Watch your mass**: Getting too small = game over!

---

## 🚀 Building TARUS

### Prerequisites (Windows)

1. **Visual Studio 2019+** with C++ desktop development
2. **CMake 3.15+**
3. **SDL2** (via vcpkg):
   ```powershell
   vcpkg install sdl2:x64-windows
   ```

### Quick Build

```powershell
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
cd bin/Release
./TARUS.exe
```

For detailed instructions, see [BUILD_INSTRUCTIONS.md](BUILD_INSTRUCTIONS.md)

---

## 🎨 Technical Highlights

### Physics Engine

**Conservation of Momentum**
```cpp
// When ejecting mass:
Vector2 newVelocity = (mass * velocity - ejectMass * ejectVelocity) / (mass - ejectMass);
```

**Mass-Radius Relationship**
```cpp
mass = π × radius² × density
radius = √(mass / (π × density))
```

**Collision Detection**
- O(n²) broad phase (spatial hashing planned)
- Circle-circle intersection: `distance < r1 + r2`
- Absorption when size difference > 10%
- Elastic collision for similar sizes

### Graphics Pipeline

**Soft Glow Shader (HLSL)**
```hlsl
// Radial distance field
float dist = length(texCoord * 2.0 - 1.0);

// Smooth falloff
float alpha = pow(1.0 - smoothstep(0.0, 1.0, dist), 1.5);

// HDR core brightness
float brightness = 1.0 + 0.8 * (1.0 - dist²);
```

**Rendering Features:**
- HDR render targets (DXGI_FORMAT_R16G16B16A16_FLOAT)
- Alpha blending for transparency
- Smooth camera follow
- Per-mote transform updates

---

## 📊 Project Statistics

- **Lines of Code**: ~2,500
- **Files**: 25+
- **Physics Motes**: 16 initial (player + 15 passive)
- **Frame Rate**: 60 FPS (VSync)
- **Language**: C++17
- **Graphics API**: DirectX 11
- **Shader Language**: HLSL 5.0

---

## 🎓 Physics Concepts

TARUS accurately simulates:

1. **Newton's Laws**
   - F = ma (force equals mass times acceleration)
   - Action-reaction pairs (propulsion)
   - Inertia (larger motes harder to move)

2. **Conservation Laws**
   - Momentum conservation in collisions
   - Mass conservation in absorption
   - Energy dissipation (drag, collision loss)

3. **Circular Motion** (planned)
   - Gravitational forces: F = G×m1×m2/r²
   - Orbital mechanics around attractors

---

## 🛠️ Architecture

```
TARUS/
├── Core Engine
│   ├── Game Loop (fixed timestep option)
│   ├── Window Management (SDL2)
│   └── Time System (scaling support)
├── Physics
│   ├── Mote (entity with mass, velocity)
│   ├── PhysicsWorld (simulation manager)
│   └── Collision System
├── Graphics
│   ├── DirectX 11 Renderer
│   ├── Shader System (HLSL)
│   └── 2D Camera
└── Utilities
    ├── Vector2 Math
    └── Color System (HDR)
```

---

## 🎮 Gameplay Loop

```
1. Player clicks mouse
   ↓
2. Calculate direction to cursor
   ↓
3. Eject 5% of player's mass
   ↓
4. Apply momentum (player moves opposite direction)
   ↓
5. Physics update (position += velocity * dt)
   ↓
6. Collision detection
   ↓
7. Absorption (if applicable)
   ↓
8. Render all motes
   ↓
9. Check win/lose conditions
```

---

## 📈 Performance

**Current (Phase 2):**
- 60 FPS with 16 motes
- ~5-10% GPU usage
- ~50 MB RAM
- O(n²) collision (acceptable for <100 motes)

**Planned Optimizations:**
- Spatial hashing for O(n) collisions
- Instanced rendering for motes
- Frustum culling
- Object pooling

---

## 🔮 Future Features (Roadmap)

### Phase 3: Enhanced Graphics (2-3 weeks)
- [ ] Bloom pipeline (bright pass, blur, composite)
- [ ] Particle systems (trails, absorption bursts)
- [ ] Internal rotating particles
- [ ] Motion blur
- [ ] Screen shake effects

### Phase 4: AI & Gameplay (2-3 weeks)
- [ ] Hunter AI (chases smaller motes)
- [ ] Flee AI (avoids larger motes)
- [ ] Orbital AI (circles attractors)
- [ ] Gravitational attractors
- [ ] Repulsor motes
- [ ] Multiple levels

### Phase 5: Polish (ongoing)
- [ ] UI/HUD (health bar, score)
- [ ] Main menu
- [ ] Sound effects and music
- [ ] Settings menu
- [ ] Save/load system
- [ ] Achievements

---

## 🎯 Design Philosophy

**Simple Yet Deep**
- Easy to learn (click to move)
- Hard to master (strategic mass management)
- Emergent gameplay from physics

**Beautiful Minimalism**
- Glowing orbs against dark space
- Soothing color palette
- Clean visual design
- No UI clutter

**Scientific Accuracy**
- Real Newtonian physics
- Accurate momentum conservation
- Orbital mechanics (planned)
- Educational potential

---

## 📚 Learning Resources

If you want to understand how TARUS works:

1. **Physics**: See `src/physics/` for Newtonian simulation
2. **Shaders**: See `assets/shaders/mote.hlsl` for glow effect
3. **Architecture**: See `src/core/Game.cpp` for game loop
4. **Math**: See `src/utils/Math.h` for vector operations

Detailed technical docs:
- [SHADER_REFERENCE.md](SHADER_REFERENCE.md) - HLSL techniques
- [NEXT_STEPS.md](NEXT_STEPS.md) - Implementation guide
- [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) - Architecture overview

---

## 🙏 Credits

- **Original Inspiration**: Osmos by Hemisphere Games
- **Engine**: Custom C++ with DirectX 11
- **Physics**: Newtonian mechanics
- **Graphics**: HLSL shaders
- **Libraries**: SDL2, DirectXMath

---

## 📝 License

This is an educational project inspired by Osmos.
Original Osmos © Hemisphere Games.

---

## 🎉 Current Status

**Phase 2 COMPLETE!** ✅

You can now:
- ✅ Control a player mote
- ✅ Propel by ejecting mass
- ✅ Absorb smaller motes
- ✅ Be absorbed by larger ones
- ✅ Win by absorbing all motes
- ✅ Lose if you get absorbed
- ✅ Use time scaling for strategy
- ✅ Enjoy smooth physics

**Try it now!** Build and play TARUS! 🚀

---

**Play smart. Grow big. Survive.** 🌌
