#include "SimulatedSphere.hpp"

void SimulatedSphere::ApplyNewMass(float newMass) {
    sphereMass = newMass;
    inverseMass = (sphereMass > 0.0f) ? 1.0f / sphereMass : 0.0f;
}