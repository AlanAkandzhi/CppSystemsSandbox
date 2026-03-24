#pragma once
#include "Vector2.h"

class Entity
{
public:
    Entity() = default;

    Entity(int id, const Vector2& position, const Vector2& velocity, float radius)
        : m_id(id), m_position(position), m_velocity(velocity), m_radius(radius)
    {
    }

    virtual ~Entity() = default;

    virtual void Update(float deltaTime)
    {
        m_position += m_velocity * deltaTime;
    }

    const Vector2& GetPosition() const
    {
        return m_position;
    }

    float GetRadius() const
    {
        return m_radius;
    }

protected:
    int m_id = -1;
    Vector2 m_position;
    Vector2 m_velocity;
    float m_radius = 1.0f;
};
