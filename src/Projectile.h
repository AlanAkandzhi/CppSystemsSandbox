#pragma once
#include "Entity.h"

class Projectile : public Entity
{
public:
    Projectile() = default;

    void Activate(int id, const Vector2& position, const Vector2& velocity, float radius)
    {
        m_id = id;
        m_position = position;
        m_velocity = velocity;
        m_radius = radius;
        m_active = true;
        m_lifetime = 3.0f;
    }

    void Deactivate()
    {
        m_active = false;
    }

    bool IsActive() const
    {
        return m_active;
    }

    void Update(float deltaTime) override
    {
        if (!m_active)
        {
            return;
        }

        Entity::Update(deltaTime);
        m_lifetime -= deltaTime;

        if (m_lifetime <= 0.0f)
        {
            m_active = false;
        }
    }

private:
    bool m_active = false;
    float m_lifetime = 0.0f;
};
