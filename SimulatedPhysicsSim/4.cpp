#include "SimulatedSphere.hpp"

void SimulatedSphere::AddExternalForce(raylib::Vector2 appliedForce) {
    activeAcceleration.x += appliedForce.x * inverseMass;
    activeAcceleration.y += appliedForce.y * inverseMass;
}