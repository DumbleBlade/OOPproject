#pragma once

#include <vector>
#include "Simulatedsphere.hpp"

class PhysicsEngine {
public:
    static void resolveCollisions(std::vector<SimulatedSphere>& spheres);
};