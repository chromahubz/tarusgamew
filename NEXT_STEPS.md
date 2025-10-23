# Next Steps: Implementing Osmos Physics & Graphics

## 🎉 Phase 1 Complete!

You now have a working foundation with:
- ✅ DirectX 11 rendering system
- ✅ HLSL shader pipeline
- ✅ Soft glowing mote rendering
- ✅ 2D camera with zoom
- ✅ Time scaling system
- ✅ Game loop architecture

---

## 🚀 Phase 2: Core Physics Engine

### Step 1: Create Mote Entity Class

**File**: `src/physics/Mote.h` and `src/physics/Mote.cpp`

```cpp
class Mote {
public:
    Vector2 position;
    Vector2 velocity;
    float radius;
    float mass;  // mass = π * radius² * density
    Color color;
    bool isPlayer;

    // Physics methods
    void ApplyForce(const Vector2& force);
    void Update(float deltaTime);
    void EjectMass(const Vector2& direction, float massAmount);
    bool Intersects(const Mote& other) const;
    void AbsorbMote(const Mote& other);
};
```

**Key Concepts:**
- **Mass-Radius Relationship**: `mass = π * radius² * density`
- **Propulsion**: Ejecting mass creates opposite momentum
- **Collision**: Distance between centers < sum of radii

### Step 2: Implement Physics World

**File**: `src/physics/PhysicsWorld.h`

```cpp
class PhysicsWorld {
public:
    void AddMote(std::unique_ptr<Mote> mote);
    void Update(float deltaTime);

private:
    void IntegrateVelocities(float dt);
    void DetectCollisions();
    void ResolveCollisions();

    std::vector<std::unique_ptr<Mote>> m_Motes;
    SpatialHash m_SpatialHash;  // For efficient collision detection
};
```

**Physics Integration (Euler method):**
```cpp
velocity += acceleration * dt;
position += velocity * dt;
```

**Momentum Conservation (Propulsion):**
```cpp
// When ejecting mass
float ejectSpeed = 50.0f;
Vector2 ejectVelocity = direction * ejectSpeed;

// Conservation of momentum: p_before = p_after
// m1*v1 + m2*v2 = (m1-m_eject)*v1_new + m_eject*v2
// Solve for v1_new:
Vector2 newVelocity = (mass * velocity - ejectMass * ejectVelocity) / (mass - ejectMass);

velocity = newVelocity;
mass -= ejectMass;
radius = sqrt(mass / (PI * density));
```

### Step 3: Collision Detection & Response

**Circle-Circle Collision:**
```cpp
bool CheckCollision(const Mote& a, const Mote& b) {
    float distSq = Vector2::DistanceSquared(a.position, b.position);
    float radiusSum = a.radius + b.radius;
    return distSq < (radiusSum * radiusSum);
}

void ResolveCollision(Mote& a, Mote& b) {
    if (a.radius > b.radius) {
        // A absorbs B
        a.mass += b.mass;
        a.radius = sqrt(a.mass / (PI * density));
        // Momentum conservation:
        a.velocity = (a.velocity * a.mass + b.velocity * b.mass) / (a.mass + b.mass);
        // Mark B for removal
    } else {
        // B absorbs A
        // ...similar
    }
}
```

**Spatial Hashing (Optimization):**
```cpp
// Divide world into grid cells
// Only check collisions within same cell and neighbors
class SpatialHash {
    std::unordered_map<int, std::vector<Mote*>> cells;

    int Hash(const Vector2& pos) {
        int x = static_cast<int>(pos.x / cellSize);
        int y = static_cast<int>(pos.y / cellSize);
        return x + y * 1000;  // Simple hash
    }

    void Insert(Mote* mote);
    std::vector<Mote*> GetNearby(const Vector2& pos);
};
```

### Step 4: Advanced Physics - Gravitational Forces

**File**: `src/physics/ForceField.h`

```cpp
class Attractor : public Mote {
public:
    float gravitationalConstant = 1000.0f;

    Vector2 CalculateForce(const Mote& other) const {
        Vector2 dir = position - other.position;
        float distSq = dir.LengthSquared();
        float dist = sqrt(distSq);

        // F = G * m1 * m2 / r²
        float forceMagnitude = gravitationalConstant * mass * other.mass / distSq;

        // Clamp to prevent extreme forces at very close range
        forceMagnitude = std::min(forceMagnitude, 10000.0f);

        return dir.Normalized() * forceMagnitude;
    }
};

class Repulsor : public Attractor {
    // Same as Attractor but force is negative
};
```

---

## 🎨 Phase 3: Enhanced Graphics (Bloom Pipeline)

### Step 1: Create Render Target Manager

**File**: `src/graphics/RenderTarget.h`

```cpp
class RenderTarget {
public:
    bool Create(ID3D11Device* device, int width, int height, DXGI_FORMAT format);

    ID3D11Texture2D* GetTexture() const;
    ID3D11RenderTargetView* GetRTV() const;
    ID3D11ShaderResourceView* GetSRV() const;

    void Clear(ID3D11DeviceContext* context, const Color& color);
    void Bind(ID3D11DeviceContext* context);
};
```

**You'll Need:**
- **HDR Buffer** (DXGI_FORMAT_R16G16B16A16_FLOAT) - Main scene
- **Bright Pass** (Half resolution, float16)
- **Blur Temp 1** (Half resolution)
- **Blur Temp 2** (Half resolution)

### Step 2: Implement Bloom Shaders

**File**: `assets/shaders/bloom_bright.hlsl`
```hlsl
// Extract bright areas above threshold
float4 PSMain(PS_INPUT input) : SV_TARGET {
    float4 color = sceneTexture.Sample(samplerState, input.texCoord);
    float luminance = dot(color.rgb, float3(0.2126, 0.7152, 0.0722));

    // Extract pixels brighter than threshold
    float threshold = 0.8;
    float softThreshold = 0.2;
    float brightness = smoothstep(threshold - softThreshold,
                                  threshold + softThreshold,
                                  luminance);

    return color * brightness;
}
```

**File**: `assets/shaders/bloom_blur.hlsl`
```hlsl
// Separable Gaussian blur (7-tap)
cbuffer BlurParams : register(b0) {
    float2 texelSize;    // 1.0 / textureSize
    float2 direction;    // (1,0) for horizontal, (0,1) for vertical
};

float4 PSMain(PS_INPUT input) : SV_TARGET {
    // Gaussian weights for 7-tap blur
    float weights[7] = {
        0.0702, 0.1311, 0.1989, 0.2298, 0.1989, 0.1311, 0.0702
    };

    float3 result = float3(0, 0, 0);

    for (int i = -3; i <= 3; i++) {
        float2 offset = direction * texelSize * float(i);
        float3 sample = sceneTexture.Sample(samplerState, input.texCoord + offset).rgb;
        result += sample * weights[i + 3];
    }

    return float4(result, 1.0);
}
```

**File**: `assets/shaders/bloom_composite.hlsl`
```hlsl
// Combine scene + bloom and tone map
Texture2D sceneTexture : register(t0);
Texture2D bloomTexture : register(t1);

float4 PSMain(PS_INPUT input) : SV_TARGET {
    float3 scene = sceneTexture.Sample(samplerState, input.texCoord).rgb;
    float3 bloom = bloomTexture.Sample(samplerState, input.texCoord).rgb;

    // Additive bloom
    float3 result = scene + bloom * 0.8;  // Bloom intensity

    // Reinhard tone mapping
    result = result / (result + 1.0);

    // Gamma correction
    result = pow(result, 1.0 / 2.2);

    return float4(result, 1.0);
}
```

### Step 3: Bloom Rendering Pipeline

**In `Renderer` class:**
```cpp
void Renderer::RenderWithBloom() {
    // 1. Render scene to HDR buffer
    m_HDRTarget->Bind(context);
    RenderAllMotes();

    // 2. Extract bright areas
    m_BrightPassTarget->Bind(context);
    m_BrightPassShader->Bind();
    RenderFullscreenQuad(m_HDRTarget->GetSRV());

    // 3. Blur horizontally
    m_BlurTemp1->Bind(context);
    m_BlurShader->Bind();
    SetBlurDirection(1.0f, 0.0f);  // Horizontal
    RenderFullscreenQuad(m_BrightPassTarget->GetSRV());

    // 4. Blur vertically
    m_BlurTemp2->Bind(context);
    SetBlurDirection(0.0f, 1.0f);  // Vertical
    RenderFullscreenQuad(m_BlurTemp1->GetSRV());

    // Optional: Repeat blur for stronger glow
    // ...

    // 5. Composite: Scene + Bloom → Backbuffer
    m_BackBufferRTV->Bind(context);
    m_CompositeShader->Bind();
    BindTextures(m_HDRTarget->GetSRV(), m_BlurTemp2->GetSRV());
    RenderFullscreenQuad();
}
```

---

## 💫 Phase 4: Particle Systems

### Particle Emitter

**File**: `src/graphics/ParticleSystem.h`

```cpp
struct Particle {
    Vector2 position;
    Vector2 velocity;
    Color color;
    float lifetime;
    float size;
};

class ParticleEmitter {
public:
    void Emit(const Vector2& position, const Vector2& velocity, int count);
    void Update(float deltaTime);
    void Render(Renderer* renderer);

private:
    std::vector<Particle> m_Particles;
    ComPtr<ID3D11Buffer> m_ParticleBuffer;  // Dynamic vertex buffer
};
```

**Use Cases:**
- **Ejection Trail**: Spawn particles when mote propels
- **Absorption Burst**: Explosion of particles when motes merge
- **Internal Particles**: Rotating sprites inside motes
- **Ambient Field**: Background drifting particles

---

## 🤖 Phase 5: AI Behaviors

### Behavior System

**File**: `src/gameplay/AIController.h`

```cpp
enum class AIBehavior {
    PASSIVE,      // Random drift
    HUNTER,       // Chase smaller motes
    FLEE,         // Avoid larger motes
    ORBITAL,      // Orbit attractors
    TERRITORIAL   // Defend area
};

class AIController {
public:
    void Update(Mote& mote, const PhysicsWorld& world, float deltaTime);

private:
    Vector2 CalculateHunterBehavior(const Mote& self, const PhysicsWorld& world);
    Vector2 CalculateFleeBehavior(const Mote& self, const PhysicsWorld& world);
    Vector2 CalculateOrbitalBehavior(const Mote& self, const PhysicsWorld& world);

    AIBehavior m_Behavior;
    float m_DecisionTimer;  // Time between behavior changes
};
```

**Hunter AI Example:**
```cpp
Vector2 CalculateHunterBehavior(const Mote& self, const PhysicsWorld& world) {
    Mote* target = nullptr;
    float closestDist = FLT_MAX;

    // Find nearest smaller mote
    for (const auto& mote : world.GetMotes()) {
        if (mote->radius < self.radius * 0.9f) {  // Only chase smaller
            float dist = Vector2::Distance(self.position, mote->position);
            if (dist < closestDist) {
                closestDist = dist;
                target = mote.get();
            }
        }
    }

    if (target) {
        Vector2 direction = (target->position - self.position).Normalized();
        float massToEject = self.mass * 0.01f;  // Eject 1% of mass
        return direction * massToEject;
    }

    return Vector2::Zero();
}
```

---

## 📊 Recommended Implementation Order

1. **Physics Foundation** (1-2 days)
   - [ ] Mote class with physics properties
   - [ ] Basic integration (position/velocity update)
   - [ ] Simple collision detection (no spatial hashing yet)

2. **Core Gameplay** (1-2 days)
   - [ ] Player input (mouse click to propel)
   - [ ] Mass ejection mechanics
   - [ ] Absorption on collision
   - [ ] Multiple motes on screen

3. **Optimization** (1 day)
   - [ ] Spatial hashing for collisions
   - [ ] Frustum culling (don't render off-screen motes)
   - [ ] Object pooling for particles

4. **Bloom Graphics** (2-3 days)
   - [ ] Render target management
   - [ ] Bright pass shader
   - [ ] Gaussian blur (horizontal + vertical)
   - [ ] Composite shader with tone mapping
   - [ ] Tweak parameters for aesthetics

5. **Particle Effects** (1-2 days)
   - [ ] Particle system infrastructure
   - [ ] Ejection trails
   - [ ] Absorption bursts
   - [ ] Internal rotating particles

6. **Advanced Physics** (1-2 days)
   - [ ] Attractor motes (gravity)
   - [ ] Repulsor motes
   - [ ] Orbital mechanics testing

7. **AI Behaviors** (2-3 days)
   - [ ] Basic AI state machine
   - [ ] Hunter behavior
   - [ ] Flee behavior
   - [ ] Behavior blending

8. **Levels & Progression** (2-3 days)
   - [ ] Level definition format (JSON)
   - [ ] Level loading system
   - [ ] Win/lose conditions
   - [ ] Level progression

9. **Polish** (ongoing)
   - [ ] UI/HUD
   - [ ] Sound effects
   - [ ] Screen shake
   - [ ] Settings menu

---

## 🔧 Development Tips

### Debugging Physics
```cpp
// Add debug visualization
void RenderDebug() {
    // Draw velocity vectors
    for (auto& mote : motes) {
        Vector2 end = mote->position + mote->velocity * 0.1f;
        DrawLine(mote->position, end, Color::Red());
    }

    // Draw collision bounds
    DrawCircle(mote->position, mote->radius, Color::Green());
}
```

### Performance Profiling
```cpp
auto start = std::chrono::high_resolution_clock::now();
// ... code to profile ...
auto end = std::chrono::high_resolution_clock::now();
float ms = std::chrono::duration<float, std::milli>(end - start).count();
std::cout << "Physics update: " << ms << "ms" << std::endl;
```

### Tweakable Parameters
Create a config file or constants header:
```cpp
// Constants.h
namespace Config {
    constexpr float EJECT_SPEED = 50.0f;
    constexpr float EJECT_MASS_RATIO = 0.05f;  // 5% of mass per eject
    constexpr float ABSORPTION_RATIO = 0.9f;   // Absorb if radius > 90%
    constexpr float GRAVITATIONAL_CONSTANT = 1000.0f;
    constexpr float BLOOM_THRESHOLD = 0.8f;
    constexpr float BLOOM_INTENSITY = 0.8f;
}
```

---

## 📚 Resources

### Physics
- **Game Physics Engine Development** - Ian Millington
- **2D Physics Tutorial**: https://www.toptal.com/game/video-game-physics-part-i-an-introduction-to-rigid-body-dynamics

### Graphics
- **LearnOpenGL Bloom**: https://learnopengl.com/Advanced-Lighting/Bloom (concepts apply to DirectX)
- **GPU Gems - Real-Time Glow**: https://developer.nvidia.com/gpugems/gpugems/part-iv-image-processing/chapter-21-real-time-glow

### DirectX 11
- **RasterTek Tutorials**: http://www.rastertek.com/tutdx11.html
- **Microsoft DirectX Docs**: https://docs.microsoft.com/en-us/windows/win32/direct3d11/

---

## 🎯 Milestones

- **Milestone 1**: Player can propel around screen by clicking (physics working)
- **Milestone 2**: Player can absorb smaller motes and grow
- **Milestone 3**: AI motes exhibit basic behaviors (hunter, flee)
- **Milestone 4**: Bloom effect makes everything glow beautifully
- **Milestone 5**: Full game loop with levels and progression
- **Milestone 6**: Polish, particles, sound, and release!

---

Good luck with your Osmos recreation! The foundation is solid - now it's time to bring the physics and visual magic to life! 🚀✨
