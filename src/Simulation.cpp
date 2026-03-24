#include "Simulation.h"
#include "ObjectPool.h"
#include "Projectile.h"
#include <chrono>
#include <cmath>
#include <iostream>
#include <memory>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
    Vector2 RandomPosition(std::mt19937& rng)
    {
        std::uniform_real_distribution<float> dist(-100.0f, 100.0f);
        return Vector2(dist(rng), dist(rng));
    }

    Vector2 RandomVelocity(std::mt19937& rng)
    {
        std::uniform_real_distribution<float> dist(-10.0f, 10.0f);
        return Vector2(dist(rng), dist(rng));
    }

    int CountCollisionsNaive(const std::vector<Projectile*>& activeProjectiles)
    {
        int collisions = 0;

        for (std::size_t i = 0; i < activeProjectiles.size(); ++i)
        {
            for (std::size_t j = i + 1; j < activeProjectiles.size(); ++j)
            {
                const Projectile* a = activeProjectiles[i];
                const Projectile* b = activeProjectiles[j];

                float distance = Vector2::Distance(a->GetPosition(), b->GetPosition());
                float minDistance = a->GetRadius() + b->GetRadius();

                if (distance < minDistance)
                {
                    ++collisions;
                }
            }
        }

        return collisions;
    }

    struct CellKey
    {
        int x;
        int y;

        bool operator==(const CellKey& other) const
        {
            return x == other.x && y == other.y;
        }
    };

    struct CellKeyHash
    {
        std::size_t operator()(const CellKey& key) const
        {
            std::size_t hx = std::hash<int>{}(key.x);
            std::size_t hy = std::hash<int>{}(key.y);
            return hx ^ (hy << 1);
        }
    };

    CellKey GetCellKey(const Vector2& position, float cellSize)
    {
        return CellKey{
            static_cast<int>(std::floor(position.x / cellSize)),
            static_cast<int>(std::floor(position.y / cellSize))
        };
    }

    int CountCollisionsSpatialGrid(const std::vector<Projectile*>& activeProjectiles, float cellSize)
    {
        using Grid = std::unordered_map<CellKey, std::vector<Projectile*>, CellKeyHash>;
        Grid grid;

        for (Projectile* projectile : activeProjectiles)
        {
            CellKey key = GetCellKey(projectile->GetPosition(), cellSize);
            grid[key].push_back(projectile);
        }

        int collisions = 0;

        for (const auto& cellEntry : grid)
        {
            const CellKey& cell = cellEntry.first;
            const std::vector<Projectile*>& currentCellProjectiles = cellEntry.second;

            for (int offsetX = -1; offsetX <= 1; ++offsetX)
            {
                for (int offsetY = -1; offsetY <= 1; ++offsetY)
                {
                    CellKey neighborKey{ cell.x + offsetX, cell.y + offsetY };
                    auto neighborIt = grid.find(neighborKey);

                    if (neighborIt == grid.end())
                    {
                        continue;
                    }

                    const std::vector<Projectile*>& neighborProjectiles = neighborIt->second;

                    for (Projectile* a : currentCellProjectiles)
                    {
                        for (Projectile* b : neighborProjectiles)
                        {
                            if (a >= b)
                            {
                                continue;
                            }

                            float distance = Vector2::Distance(a->GetPosition(), b->GetPosition());
                            float minDistance = a->GetRadius() + b->GetRadius();

                            if (distance < minDistance)
                            {
                                ++collisions;
                            }
                        }
                    }
                }
            }
        }

        return collisions;
    }
}

void Simulation::RunWithoutPooling(int projectileCount, int frames, float deltaTime)
{
    std::mt19937 rng(42);
    int totalCollisions = 0;

    auto start = std::chrono::high_resolution_clock::now();

    for (int frame = 0; frame < frames; ++frame)
    {
        std::vector<Projectile*> activeProjectiles;
        std::vector<std::unique_ptr<Projectile>> projectiles;
        projectiles.reserve(projectileCount);

        for (int i = 0; i < projectileCount; ++i)
        {
            auto projectile = std::make_unique<Projectile>();
            projectile->Activate(i, RandomPosition(rng), RandomVelocity(rng), 1.0f);
            projectile->Update(deltaTime);

            activeProjectiles.push_back(projectile.get());
            projectiles.push_back(std::move(projectile));
        }

        totalCollisions += CountCollisionsNaive(activeProjectiles);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "[WITHOUT POOLING + NAIVE] Time: " << duration
              << " us | Collisions: " << totalCollisions << std::endl;
}

void Simulation::RunWithPooling(int projectileCount, int frames, float deltaTime)
{
    std::mt19937 rng(42);
    int totalCollisions = 0;
    ObjectPool<Projectile> pool(projectileCount);

    auto start = std::chrono::high_resolution_clock::now();

    for (int frame = 0; frame < frames; ++frame)
    {
        std::vector<Projectile*> activeProjectiles;
        activeProjectiles.reserve(projectileCount);

        for (int i = 0; i < projectileCount; ++i)
        {
            Projectile* projectile = pool.Acquire();
            projectile->Activate(i, RandomPosition(rng), RandomVelocity(rng), 1.0f);
            projectile->Update(deltaTime);
            activeProjectiles.push_back(projectile);
        }

        totalCollisions += CountCollisionsNaive(activeProjectiles);

        for (Projectile* projectile : activeProjectiles)
        {
            projectile->Deactivate();
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "[WITH POOLING + NAIVE]    Time: " << duration
              << " us | Collisions: " << totalCollisions
              << " | Pool size: " << pool.Size() << std::endl;
}

void Simulation::RunWithPoolingAndSpatialGrid(int projectileCount, int frames, float deltaTime)
{
    std::mt19937 rng(42);
    int totalCollisions = 0;
    ObjectPool<Projectile> pool(projectileCount);
    const float cellSize = 10.0f;

    auto start = std::chrono::high_resolution_clock::now();

    for (int frame = 0; frame < frames; ++frame)
    {
        std::vector<Projectile*> activeProjectiles;
        activeProjectiles.reserve(projectileCount);

        for (int i = 0; i < projectileCount; ++i)
        {
            Projectile* projectile = pool.Acquire();
            projectile->Activate(i, RandomPosition(rng), RandomVelocity(rng), 1.0f);
            projectile->Update(deltaTime);
            activeProjectiles.push_back(projectile);
        }

        totalCollisions += CountCollisionsSpatialGrid(activeProjectiles, cellSize);

        for (Projectile* projectile : activeProjectiles)
        {
            projectile->Deactivate();
        }
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "[WITH POOLING + GRID]     Time: " << duration
              << " us | Collisions: " << totalCollisions
              << " | Pool size: " << pool.Size()
              << " | Cell size: " << cellSize << std::endl;
}