# Osmos Remake

A recreation of the classic physics-based game **Osmos** featuring enhanced graphics, realistic Newtonian physics, and mesmerizing visual effects.

## Features

### ✨ Current Implementation (Phase 1)
- **DirectX 11 Rendering Pipeline** with HDR support
- **HLSL Shaders** for soft glowing mote effects
- **2D Camera System** with zoom and pan
- **Time Scaling** (slow-motion feature)
- **SDL2 Window Management**
- Basic mote rendering with pulsing animation

### 🎮 Planned Features

#### Phase 2: Core Physics
- Newtonian physics engine
- Mass-based propulsion (conservation of momentum)
- Circle-circle collision detection
- Absorption mechanics
- Gravitational attractors and repulsors
- Orbital mechanics

#### Phase 3: Enhanced Graphics
- Multi-pass Gaussian bloom shader
- Bright pass extraction
- HDR tone mapping
- Particle systems (internal particles, trails, absorption effects)
- Motion blur
- Color gradients and dynamic lighting

#### Phase 4: AI & Gameplay
- AI behaviors (hunter, flee, orbital, territorial)
- Level progression system
- Multiple world types
- Victory/defeat conditions
- Win conditions

#### Phase 5: Polish
- User interface and HUD
- Menu system
- Ambient music and sound effects
- Screen shake and camera effects
- Save/load system
- Settings menu

## Building the Project

### Prerequisites

**Windows:**
- Visual Studio 2019 or later (with C++ desktop development)
- CMake 3.15+
- SDL2 (can be installed via vcpkg or manually)
- Windows SDK (for DirectX 11)

**Installing SDL2 via vcpkg:**
```bash
vcpkg install sdl2:x64-windows
```

### Build Instructions

1. **Clone or extract the project**

2. **Generate build files:**
```bash
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
```

3. **Build:**
```bash
cmake --build . --config Release
```

4. **Run:**
```bash
cd bin
./OsmosRemake.exe
```

## Controls

- **ESC** - Exit game
- **1** - Time scale 0.25x (slow motion)
- **2** - Time scale 0.5x
- **3** - Time scale 1.0x (normal)
- **4** - Time scale 2.0x (fast forward)
- **+/-** - Zoom in/out

## Technical Details

### Architecture

```
osmos-remake/
├── src/
│   ├── core/          # Game loop, window, timing
│   ├── graphics/      # Renderer, shaders, camera
│   ├── physics/       # Physics engine (TODO)
│   ├── gameplay/      # AI, levels, game modes (TODO)
│   └── utils/         # Math, color utilities
├── assets/
│   ├── shaders/       # HLSL shader files
│   ├── textures/      # Particle textures (TODO)
│   └── levels/        # Level definitions (TODO)
└── CMakeLists.txt
```

### Graphics Pipeline

The rendering system uses DirectX 11 with the following pipeline:

1. **Geometry Pass**: Render motes as billboarded quads
2. **Shader Effects**: HLSL pixel shader creates soft radial gradients
3. **HDR Rendering**: Float16 render targets for overbright values
4. **Bloom (Planned)**: Multi-pass Gaussian blur for glow effect
5. **Tone Mapping (Planned)**: HDR to LDR conversion
6. **Present**: Display to screen

### Physics System (Planned)

- **Newton's Laws**: F = ma, conservation of momentum
- **Collision**: Spatial partitioning (quadtree) for efficiency
- **Absorption**: Larger mote absorbs smaller on collision
- **Propulsion**: Eject mass → gain velocity (momentum conservation)
- **Gravity**: F = G * m1 * m2 / r² for attractor/repulsor motes

### Shader Details

**Mote Shader (`mote.hlsl`):**
- Vertex shader: Transforms quad vertices to world space
- Pixel shader: Creates radial gradient with smooth falloff
- Core brightness boost for HDR bloom
- Soft edges using `smoothstep` and `pow` functions

## Development Roadmap

- [x] **Phase 1**: Foundation (window, renderer, basic shaders) ✅
- [ ] **Phase 2**: Core physics (movement, collision, absorption)
- [ ] **Phase 3**: Enhanced graphics (bloom, particles, effects)
- [ ] **Phase 4**: AI and gameplay systems
- [ ] **Phase 5**: Polish and release

## License

This is an educational project recreating Osmos mechanics. Original Osmos © Hemisphere Games.

## Credits

- **Original Osmos**: Hemisphere Games
- **Recreation**: OsmosEngine team
- **Graphics**: DirectX 11, HLSL
- **Window Management**: SDL2

---

**Note**: This is currently in active development. Phase 1 is complete with basic rendering. Physics and gameplay features coming soon!
