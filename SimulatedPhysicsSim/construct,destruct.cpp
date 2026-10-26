#include "Simulatedsphere.hpp"

SimulatedSphere::SimulatedSphere()
    : pos{0, 0}, vel{0, 0}, default_accel{0, 0}, accel{0, 0},
      radius(18.0f), mass(1.0f), inv_mass(1.0f), bounciness(0.75f),
      color(RED), grabbed(false), selected(false) {}

SimulatedSphere::SimulatedSphere(Vector2 p, Vector2 v, Vector2 a, float r, float m, float e, Color c)
    : pos(p), vel(v), default_accel(a), accel(a), radius(r), bounciness(e), color(c), grabbed(false), selected(false) {
    setMass(m);
}

SimulatedSphere::SimulatedSphere(const SimulatedSphere& other)
    : pos(other.pos), vel(other.vel), default_accel(other.default_accel), accel(other.accel),
      radius(other.radius), mass(other.mass), inv_mass(other.inv_mass),
      bounciness(other.bounciness), color(other.color),
      grabbed(other.grabbed), selected(other.selected) {}

SimulatedSphere::~SimulatedSphere() {
    // cleanup
}