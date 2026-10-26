#include "Simulatedsphere.hpp"

void SimulatedSphere::setMass(float m) {
    mass = (m > 0.0f) ? m : 0.001f;
    inv_mass = 1.0f / mass;
}

void SimulatedSphere::setRadius(float r) {
    radius = (r > 5.0f) ? r : 5.0f;
}

void SimulatedSphere::setBounciness(float e) {
    bounciness = (e >= 0.0f && e <= 1.0f) ? e : 0.8f;
}

void SimulatedSphere::setColor(Color c) {
    color = c;
}