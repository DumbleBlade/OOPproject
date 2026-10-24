#include "Ball.hpp"

SimulatedSphere::SimulatedSphere(raylib::Vector2 startingPosition, raylib::Vector2 startingVelocity, raylib::Vector2 startingAcceleration, float radius, float mass, float elasticity, raylib::Color color)
    : currentPosition(startingPosition), currentVelocity(startingVelocity), defaultAcceleration(startingAcceleration), activeAcceleration(startingAcceleration), 
      sphereRadius(radius), bounciness(elasticity), sphereColor(color), isBeingGrabbed(false), isCurrentlySelected(false) {
    ApplyNewMass(mass);
}

void SimulatedSphere::ApplyNewMass(float newMass) {
    sphereMass = newMass;
    inverseMass = (sphereMass > 0.0f) ? 1.0f / sphereMass : 0.0f;
}

void SimulatedSphere::AddExternalForce(raylib::Vector2 appliedForce) {
    activeAcceleration.x += appliedForce.x * inverseMass;
    activeAcceleration.y += appliedForce.y * inverseMass;
}

void SimulatedSphere::UpdatePhysicsState(float deltaTime, raylib::Vector2 globalGravity, float atmosphericDrag) {
    if (isBeingGrabbed) {
        activeAcceleration = raylib::Vector2(0.0f, 0.0f);
        return; 
    }

    // Scale custom acceleration by 100 to match pixels/s^2 (same as gravity)
    float totalAccelerationX = (activeAcceleration.x * 100.0f) + globalGravity.x;
    float totalAccelerationY = (activeAcceleration.y * 100.0f) + globalGravity.y;

    currentVelocity.x += totalAccelerationX * deltaTime;
    currentVelocity.y += totalAccelerationY * deltaTime;

    currentVelocity.x -= currentVelocity.x * atmosphericDrag * deltaTime;
    currentVelocity.y -= currentVelocity.y * atmosphericDrag * deltaTime;

    currentPosition.x += currentVelocity.x * deltaTime;
    currentPosition.y += currentVelocity.y * deltaTime;

    activeAcceleration = defaultAcceleration;
}

void SimulatedSphere::RenderSphere() const {
    DrawCircleV(currentPosition, sphereRadius, sphereColor);
    if (isCurrentlySelected) {
        DrawCircleLines(currentPosition.x, currentPosition.y, sphereRadius + 2.0f, raylib::Color::Yellow());
        DrawCircleLines(currentPosition.x, currentPosition.y, sphereRadius + 3.0f, raylib::Color::Orange());
    }
}