#pragma once
#include <memory>
#include <vector>

template <typename T>
class ObjectPool
{
public:
    explicit ObjectPool(std::size_t initialSize)
    {
        m_objects.reserve(initialSize);
        for (std::size_t i = 0; i < initialSize; ++i)
        {
            m_objects.push_back(std::make_unique<T>());
        }
    }

    T* Acquire()
    {
        for (auto& object : m_objects)
        {
            if (!object->IsActive())
            {
                return object.get();
            }
        }

        m_objects.push_back(std::make_unique<T>());
        return m_objects.back().get();
    }

    std::size_t Size() const
    {
        return m_objects.size();
    }

private:
    std::vector<std::unique_ptr<T>> m_objects;
};
