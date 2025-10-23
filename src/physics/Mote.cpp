#include "Mote.h"
#include <cmath>
#include <algorithm>

namespace OsmosEngine {

Mote::Mote(const Vector2& position, float radius, const Color& color, MoteType type)
    : m_Position(position)
    , m_Velocity(0, 0)
    , m_Acceleration(0, 0)
    , m_Radius(std::max(MIN_RADIUS, std::min(MAX_RADIUS, radius)))
    , m_Color(color)
    , m_Type(type)
    , m_IsAlive(true)
{
    // Calculate mass from radius: mass = π * r² * density
    m_Mass = PI * m_Radius * m_Radius * DENSITY;
}

void Mote::Update(float deltaTime) {
    if (!m_IsAlive) return;

    // Euler integration: v = v + a*dt, p = p + v*dt
    m_Velocity += m_Acceleration * deltaTime;
    m_Position += m_Velocity * deltaTime;

    // Apply slight drag to prevent infinite acceleration
    float drag = 0.98f;
    m_Velocity *= drag;

    // Reset acceleration (forces are applied each frame)
    m_Acceleration = Vector2::Zero();
}

void Mote::ApplyForce(const Vector2& force) {
    // F = ma => a = F/m
    m_Acceleration += force / m_Mass;
}

void Mote::EjectMass(const Vector2& direction, float massAmount) {
    if (massAmount <= 0.0f || massAmount >= m_Mass * 0.5f) return;

    // Normalize direction
    Vector2 dir = direction.Normalized();

    // Eject velocity (speed of ejected matter)
    float ejectSpeed = 200.0f;
    Vector2 ejectVelocity = dir * ejectSpeed;

    // Conservation of momentum: p_before = p_after
    // m1*v1 = (m1-dm)*v1_new + dm*v_eject
    // v1_new = (m1*v1 - dm*v_eject) / (m1-dm)

    float newMass = m_Mass - massAmount;
    Vector2 newVelocity = (m_Velocity * m_Mass - ejectVelocity * massAmount) / newMass;

    // Update mote
    m_Velocity = newVelocity;
    m_Mass = newMass;
    UpdateMassAndRadius();
}

bool Mote::Intersects(const Mote& other) const {
    float distSq = Vector2::DistanceSquared(m_Position, other.m_Position);
    float radiusSum = m_Radius + other.m_Radius;
    return distSq < (radiusSum * radiusSum);
}

float Mote::GetDistanceTo(const Mote& other) const {
    return Vector2::Distance(m_Position, other.m_Position);
}

void Mote::Absorb(const Mote& other) {
    // Conservation of momentum: p_total = p1 + p2
    Vector2 totalMomentum = m_Velocity * m_Mass + other.m_Velocity * other.m_Mass;
    float totalMass = m_Mass + other.m_Mass;

    // New velocity after absorption
    m_Velocity = totalMomentum / totalMass;

    // Add mass
    m_Mass = totalMass;
    UpdateMassAndRadius();

    // Color blending (weighted by mass)
    float ratio = other.m_Mass / totalMass;
    m_Color = Color::Lerp(m_Color, other.m_Color, ratio * 0.3f);  // Subtle color shift
}

void Mote::UpdateMassAndRadius() {
    // Calculate radius from mass: r = sqrt(mass / (π * density))
    m_Radius = std::sqrt(m_Mass / (PI * DENSITY));

    // Clamp radius to reasonable bounds
    m_Radius = std::max(MIN_RADIUS, std::min(MAX_RADIUS, m_Radius));

    // Recalculate mass to match clamped radius
    m_Mass = PI * m_Radius * m_Radius * DENSITY;

    // If mote gets too small, mark for death
    if (m_Radius <= MIN_RADIUS) {
        m_IsAlive = false;
    }
}

} // namespace OsmosEngine
