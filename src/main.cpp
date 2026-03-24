#include "Simulation.h"
#include <iostream>

int main()
{
    std::cout << "=== CppSystemsSandbox ===" << std::endl;

    Simulation simulation;

    const int projectileCount = 1000;
    const int frames = 20;
    const float deltaTime = 0.016f;

    std::cout << "Projectile count: " << projectileCount << std::endl;
    std::cout << "Frames: " << frames << std::endl;
    std::cout << std::endl;

    simulation.RunWithoutPooling(projectileCount, frames, deltaTime);
    simulation.RunWithPooling(projectileCount, frames, deltaTime);
    simulation.RunWithPoolingAndSpatialGrid(projectileCount, frames, deltaTime);

    std::cout << std::endl;
    std::cout << "Done." << std::endl;

    return 0;
}