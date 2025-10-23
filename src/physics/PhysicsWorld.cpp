#include "PhysicsWorld.h"
#include <algorithm>
#include <iostream>

namespace OsmosEngine {

PhysicsWorld::PhysicsWorld()
    : m_PlayerMote(nullptr)
    , m_HasBounds(false)
    , m_BoundsLeft(-5000.0f)
    , m_BoundsRight(5000.0f)
    , m_BoundsBottom(-5000.0f)
    , m_BoundsTop(5000.0f)
    , m_GravitationalConstant(5000.0f)
    , m_EnableGravity(false)
{
}

PhysicsWorld::~PhysicsWorld() {
    Clear();
}

void PhysicsWorld::Update(float deltaTime) {
    // Update all mote physics
    UpdatePhysics(deltaTime);

    // Apply gravitational forces (if enabled)
    if (m_EnableGravity) {
        ApplyGravitationalForces();
    }

    // Detect and resolve collisions
    DetectCollisions();

    // Enforce world boundaries
    if (m_HasBounds) {
        EnforceBounds();
    }

    // Remove dead motes
    RemoveDeadMotes();
}

Mote* PhysicsWorld::AddMote(const Vector2& position, float radius, const Color& color, MoteType type) {
    auto mote = std::make_unique<Mote>(position, radius, color, type);
    Mote* motePtr = mote.get();

    // Track player mote
    if (type == MoteType::PLAYER) {
        m_PlayerMote = motePtr;
    }

    m_Motes.push_back(std::move(mote));
    return motePtr;
}

void PhysicsWorld::RemoveMote(Mote* mote) {
    if (!mote) return;

    auto it = std::find_if(m_Motes.begin(), m_Motes.end(),
        [mote](const std::unique_ptr<Mote>& m) { return m.get() == mote; });

    if (it != m_Motes.end()) {
        m_Motes.erase(it);
    }

    if (m_PlayerMote == mote) {
        m_PlayerMote = nullptr;
    }
}

void PhysicsWorld::Clear() {
    m_Motes.clear();
    m_PlayerMote = nullptr;
}

std::vector<Mote*> PhysicsWorld::GetMotesInRadius(const Vector2& position, float radius) {
    std::vector<Mote*> result;
    float radiusSq = radius * radius;

    for (auto& mote : m_Motes) {
        if (!mote->IsAlive()) continue;

        float distSq = Vector2::DistanceSquared(position, mote->GetPosition());
        if (distSq <= radiusSq) {
            result.push_back(mote.get());
        }
    }

    return result;
}

Mote* PhysicsWorld::GetNearestMote(const Vector2& position, MoteType type) {
    Mote* nearest = nullptr;
    float minDistSq = FLT_MAX;

    for (auto& mote : m_Motes) {
        if (!mote->IsAlive()) continue;
        if (type != MoteType::PASSIVE && mote->GetType() != type) continue;

        float distSq = Vector2::DistanceSquared(position, mote->GetPosition());
        if (distSq < minDistSq) {
            minDistSq = distSq;
            nearest = mote.get();
        }
    }

    return nearest;
}

void PhysicsWorld::SetBounds(float left, float right, float bottom, float top) {
    m_HasBounds = true;
    m_BoundsLeft = left;
    m_BoundsRight = right;
    m_BoundsBottom = bottom;
    m_BoundsTop = top;
}

void PhysicsWorld::EnforceBounds() {
    for (auto& mote : m_Motes) {
        if (!mote->IsAlive()) continue;

        Vector2 pos = mote->GetPosition();
        Vector2 vel = mote->GetVelocity();
        float radius = mote->GetRadius();
        bool bounced = false;

        // Left/Right bounds
        if (pos.x - radius < m_BoundsLeft) {
            pos.x = m_BoundsLeft + radius;
            vel.x = std::abs(vel.x) * 0.8f;  // Bounce with energy loss
            bounced = true;
        } else if (pos.x + radius > m_BoundsRight) {
            pos.x = m_BoundsRight - radius;
            vel.x = -std::abs(vel.x) * 0.8f;
            bounced = true;
        }

        // Bottom/Top bounds
        if (pos.y - radius < m_BoundsBottom) {
            pos.y = m_BoundsBottom + radius;
            vel.y = std::abs(vel.y) * 0.8f;
            bounced = true;
        } else if (pos.y + radius > m_BoundsTop) {
            pos.y = m_BoundsTop - radius;
            vel.y = -std::abs(vel.y) * 0.8f;
            bounced = true;
        }

        if (bounced) {
            mote->SetPosition(pos);
            mote->SetVelocity(vel);
        }
    }
}

size_t PhysicsWorld::GetAliveCount() const {
    return std::count_if(m_Motes.begin(), m_Motes.end(),
        [](const std::unique_ptr<Mote>& m) { return m->IsAlive(); });
}

void PhysicsWorld::UpdatePhysics(float deltaTime) {
    for (auto& mote : m_Motes) {
        if (mote->IsAlive()) {
            mote->Update(deltaTime);
        }
    }
}

void PhysicsWorld::DetectCollisions() {
    // Simple O(n²) collision detection (optimize later with spatial hashing)
    size_t count = m_Motes.size();

    for (size_t i = 0; i < count; ++i) {
        if (!m_Motes[i]->IsAlive()) continue;

        for (size_t j = i + 1; j < count; ++j) {
            if (!m_Motes[j]->IsAlive()) continue;

            // Check collision
            if (m_Motes[i]->Intersects(*m_Motes[j])) {
                ResolveCollisions();
            }
        }
    }
}

void PhysicsWorld::ResolveCollisions() {
    // Process all collisions
    std::vector<std::pair<Mote*, Mote*>> collisions;

    size_t count = m_Motes.size();
    for (size_t i = 0; i < count; ++i) {
        if (!m_Motes[i]->IsAlive()) continue;

        for (size_t j = i + 1; j < count; ++j) {
            if (!m_Motes[j]->IsAlive()) continue;

            if (m_Motes[i]->Intersects(*m_Motes[j])) {
                collisions.push_back({ m_Motes[i].get(), m_Motes[j].get() });
            }
        }
    }

    // Resolve collisions (absorption)
    for (auto& collision : collisions) {
        Mote* mote1 = collision.first;
        Mote* mote2 = collision.second;

        if (!mote1->IsAlive() || !mote2->IsAlive()) continue;

        // Determine which mote absorbs the other
        // Require larger mote to be at least 90% of smaller mote's size
        float ratio = 0.9f;

        if (mote1->GetRadius() > mote2->GetRadius() * ratio) {
            // Mote1 absorbs mote2
            mote1->Absorb(*mote2);
            mote2->Kill();
            std::cout << "Absorption! Mote1 (r=" << mote1->GetRadius() << ") absorbed Mote2" << std::endl;
        } else if (mote2->GetRadius() > mote1->GetRadius() * ratio) {
            // Mote2 absorbs mote1
            mote2->Absorb(*mote1);
            mote1->Kill();
            std::cout << "Absorption! Mote2 (r=" << mote2->GetRadius() << ") absorbed Mote1" << std::endl;
        } else {
            // Similar sizes - push apart (elastic collision)
            Vector2 delta = mote2->GetPosition() - mote1->GetPosition();
            float dist = delta.Length();
            if (dist > 0.01f) {
                Vector2 normal = delta.Normalized();
                float overlap = (mote1->GetRadius() + mote2->GetRadius() - dist) * 0.5f;

                // Push apart
                mote1->SetPosition(mote1->GetPosition() - normal * overlap);
                mote2->SetPosition(mote2->GetPosition() + normal * overlap);

                // Exchange some velocity (simplified elastic collision)
                Vector2 relVel = mote2->GetVelocity() - mote1->GetVelocity();
                float velAlongNormal = relVel.Dot(normal);

                if (velAlongNormal < 0) {  // Moving towards each other
                    float restitution = 0.5f;  // Bounciness
                    float m1 = mote1->GetMass();
                    float m2 = mote2->GetMass();
                    float impulse = -(1 + restitution) * velAlongNormal / (1/m1 + 1/m2);

                    mote1->SetVelocity(mote1->GetVelocity() - normal * (impulse / m1));
                    mote2->SetVelocity(mote2->GetVelocity() + normal * (impulse / m2));
                }
            }
        }
    }
}

void PhysicsWorld::RemoveDeadMotes() {
    m_Motes.erase(
        std::remove_if(m_Motes.begin(), m_Motes.end(),
            [](const std::unique_ptr<Mote>& m) { return !m->IsAlive(); }),
        m_Motes.end()
    );
}

void PhysicsWorld::ApplyGravitationalForces() {
    // Apply forces from attractor/repulsor motes
    for (auto& mote : m_Motes) {
        if (!mote->IsAlive()) continue;
        if (mote->GetType() != MoteType::ATTRACTOR && mote->GetType() != MoteType::REPULSOR) {
            continue;
        }

        // This mote exerts force on all others
        for (auto& target : m_Motes) {
            if (!target->IsAlive() || target.get() == mote.get()) continue;

            Vector2 delta = mote->GetPosition() - target->GetPosition();
            float distSq = delta.LengthSquared();
            float dist = std::sqrt(distSq);

            if (dist < 1.0f) continue;  // Avoid division by zero

            // F = G * m1 * m2 / r²
            float forceMagnitude = m_GravitationalConstant * mote->GetMass() * target->GetMass() / distSq;

            // Clamp force to prevent extreme values
            forceMagnitude = std::min(forceMagnitude, 50000.0f);

            Vector2 forceDirection = delta.Normalized();

            // Repulsor inverts the force
            if (mote->GetType() == MoteType::REPULSOR) {
                forceMagnitude = -forceMagnitude;
            }

            target->ApplyForce(forceDirection * forceMagnitude);
        }
    }
}

} // namespace OsmosEngine
