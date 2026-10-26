// Contributor: Jordan - Operator overloads & Stream IO
#include "SimulatedSphere.hpp"

SimulatedSphere& SimulatedSphere::operator+=(const raylib::Vector2& offset) {
    pos.x += offset.x;
    pos.y += offset.y;
    return *this;
}

bool SimulatedSphere::operator==(const SimulatedSphere& other) const {
    return (radius == other.radius && mass == other.mass && bounciness == other.bounciness);
}

std::ostream& operator<<(std::ostream& os, const SimulatedSphere& s) {
    os << "Sphere(Pos: [" << s.pos.x << ", " << s.pos.y << "], Mass: " << s.mass << ", Radius: " << s.radius << ")";
    return os;
}