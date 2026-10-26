#include "SimulatedSphere.hpp"

SimulatedSphere& SimulatedSphere::operator+=(const raylib::Vector2& offset) {
    currentPosition.x += offset.x;
    currentPosition.y += offset.y;
    return *this;
}

bool SimulatedSphere::operator==(const SimulatedSphere& other) const {
    return (sphereRadius == other.sphereRadius && sphereMass == other.sphereMass && bounciness == other.bounciness);
}

std::ostream& operator<<(std::ostream& os, const SimulatedSphere& sphere) {
    os << "SimulatedSphere(Pos: [" << sphere.currentPosition.x << ", " << sphere.currentPosition.y 
       << "], Mass: " << sphere.sphereMass << ", Radius: " << sphere.sphereRadius << ")";
    return os;
}