#pragma once

#include "Mote.h"
#include <vector>
#include <memory>

namespace OsmosEngine {

class PhysicsWorld {
public:
    PhysicsWorld();
    ~PhysicsWorld();

    // Update all physics
    void Update(float deltaTime);

    // Mote management
    Mote* AddMote(const Vector2& position, float radius, const Color& color, MoteType type = MoteType::PASSIVE);
    void RemoveMote(Mote* mote);
    void Clear();

    // Get motes
    const std::vector<std::unique_ptr<Mote>>& GetMotes() const { return m_Motes; }
    Mote* GetPlayerMote() const { return m_PlayerMote; }

    // Find nearby motes (useful for AI)
    std::vector<Mote*> GetMotesInRadius(const Vector2& position, float radius);
    Mote* GetNearestMote(const Vector2& position, MoteType type = MoteType::PASSIVE);

    // World boundaries
    void SetBounds(float left, float right, float bottom, float top);
    void EnforceBounds();  // Keep motes within bounds

    // Statistics
    size_t GetMoteCount() const { return m_Motes.size(); }
    size_t GetAliveCount() const;

private:
    void UpdatePhysics(float deltaTime);
    void DetectCollisions();
    void ResolveCollisions();
    void RemoveDeadMotes();
    void ApplyGravitationalForces();

    std::vector<std::unique_ptr<Mote>> m_Motes;
    Mote* m_PlayerMote;  // Quick reference to player

    // World bounds
    bool m_HasBounds;
    float m_BoundsLeft;
    float m_BoundsRight;
    float m_BoundsBottom;
    float m_BoundsTop;

    // Physics settings
    float m_GravitationalConstant;
    bool m_EnableGravity;
};

} // namespace OsmosEngine
