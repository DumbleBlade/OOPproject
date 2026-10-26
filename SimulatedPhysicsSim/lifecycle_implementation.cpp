// Contributor: Alex M. - Lifecycle Management
#include "SimulatedSphere.hpp"

// Default Constructor
SimulatedSphere::SimulatedSphere()
    : pos(0.0f, 0.0f), vel(0.0f, 0.0f), default_accel(0.0f, 0.0f), accel(0.0f, 0.0f),
      radius(10.0f), mass(1.0f), inv_mass(1.0f), bounciness(0.7f),
      color(raylib::Color::Blue()), grabbed(false), selected(false) {}

// Parameterized Constructor (Double constructor design)
SimulatedSphere::SimulatedSphere(raylib::Vector2 p, raylib::Vector2 v, raylib::Vector2 a, float r, float m, float e, raylib::Color c)
    : pos(p), vel(v), default_accel(a), accel(a), radius(r), bounciness(e), color(c), 
      grabbed(false), selected(false) {
    setMass(m);
}

// Copy Constructor
SimulatedSphere::SimulatedSphere(const SimulatedSphere& other)
    : pos(other.pos), vel(other.vel), default_accel(other.default_accel), accel(other.accel),
      radius(other.radius), mass(other.mass), inv_mass(other.inv_mass),
      bounciness(other.bounciness), color(other.color),
      grabbed(other.grabbed), selected(other.selected) {}

SimulatedSphere::~SimulatedSphere() {
    // Teardown / cleanup if required
}