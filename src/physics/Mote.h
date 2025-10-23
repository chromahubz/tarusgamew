#pragma once

#include "../utils/Math.h"
#include "../utils/Color.h"

namespace OsmosEngine {

enum class MoteType {
    PLAYER,
    PASSIVE,      // Drifts slowly
    HUNTER,       // Chases smaller motes
    FLEE,         // Avoids larger motes
    ATTRACTOR,    // Exerts gravitational pull
    REPULSOR      // Pushes motes away
};

class Mote {
public:
    Mote(const Vector2& position, float radius, const Color& color, MoteType type = MoteType::PASSIVE);

    // Physics update
    void Update(float deltaTime);

    // Apply force (F = ma, so acceleration = F / mass)
    void ApplyForce(const Vector2& force);

    // Eject mass in a direction (propulsion mechanics)
    void EjectMass(const Vector2& direction, float massAmount);

    // Collision detection
    bool Intersects(const Mote& other) const;
    float GetDistanceTo(const Mote& other) const;

    // Absorption (transfer mass from other to this)
    void Absorb(const Mote& other);

    // Getters
    const Vector2& GetPosition() const { return m_Position; }
    const Vector2& GetVelocity() const { return m_Velocity; }
    float GetRadius() const { return m_Radius; }
    float GetMass() const { return m_Mass; }
    const Color& GetColor() const { return m_Color; }
    MoteType GetType() const { return m_Type; }
    bool IsAlive() const { return m_IsAlive; }
    bool IsPlayer() const { return m_Type == MoteType::PLAYER; }

    // Setters
    void SetPosition(const Vector2& position) { m_Position = position; }
    void SetVelocity(const Vector2& velocity) { m_Velocity = velocity; }
    void SetColor(const Color& color) { m_Color = color; }
    void Kill() { m_IsAlive = false; }

    // Constants
    static constexpr float DENSITY = 1.0f;  // Mass per unit area
    static constexpr float MIN_RADIUS = 10.0f;
    static constexpr float MAX_RADIUS = 500.0f;

private:
    void UpdateMassAndRadius();

    Vector2 m_Position;
    Vector2 m_Velocity;
    Vector2 m_Acceleration;

    float m_Radius;
    float m_Mass;

    Color m_Color;
    MoteType m_Type;

    bool m_IsAlive;
};

} // namespace OsmosEngine
