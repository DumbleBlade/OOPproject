#include "SimulatedSphere.hpp"

const raylib::Vector2& SimulatedSphere::GetPosition() const { return currentPosition; }
const raylib::Vector2& SimulatedSphere::GetVelocity() const { return currentVelocity; }
float SimulatedSphere::GetRadius() const { return sphereRadius; }
float SimulatedSphere::GetMass() const { return sphereMass; }
bool SimulatedSphere::IsSelected() const { return isCurrentlySelected; }
bool SimulatedSphere::IsGrabbed() const { return isBeingGrabbed; }