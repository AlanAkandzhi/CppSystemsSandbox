#pragma once

class Simulation
{
public:
    void RunWithoutPooling(int projectileCount, int frames, float deltaTime);
    void RunWithPooling(int projectileCount, int frames, float deltaTime);
    void RunWithPoolingAndSpatialGrid(int projectileCount, int frames, float deltaTime);
};