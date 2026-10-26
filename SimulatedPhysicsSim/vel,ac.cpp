#include "SimulatedSphere.hpp"

void SimulatedSphere::UpdatePhysicsState(float deltaTime, raylib::Vector2 globalGravity, float atmosphericDrag) {
    if (isBeingGrabbed) {
        activeAcceleration = raylib::Vector2(0.0f, 0.0f);
        return; 
    }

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