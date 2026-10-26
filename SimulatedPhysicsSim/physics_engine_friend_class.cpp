// Contributor: Alex M. & Physics Team - Friend class access implementation
#include "SimulatedSphere.hpp"

class PhysicsEngine {
public:
    static void DirectStateOverride(SimulatedSphere& sphere, raylib::Vector2 newPos, raylib::Vector2 newVel) {
        // Direct access to private member variables via friend access privilege
        sphere.pos = newPos;
        sphere.vel = newVel;
    }
};