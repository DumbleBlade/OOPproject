#include "Simulatedsphere.hpp"

void SimulatedSphere::applyForce(float fx, float fy) {
    accel.x += fx * inv_mass;
    accel.y += fy * inv_mass;
}

void SimulatedSphere::update(float dt, Vector2 gravity, float drag, float screenWidth, float screenHeight) {
    if (grabbed) {
        accel = {0, 0};
        return;
    }

    // Euler integration with gravity and drag
    float ax = accel.x + gravity.x;
    float ay = accel.y + gravity.y;

    vel.x += ax * dt;
    vel.y += ay * dt;

    vel.x -= vel.x * drag * dt;
    vel.y -= vel.y * drag * dt;

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;

    // Window boundary collision checks with bounciness
    if (pos.y + radius >= screenHeight) {
        pos.y = screenHeight - radius;
        vel.y = -vel.y * bounciness;
        vel.x *= 0.98f; // Ground friction
    }
    if (pos.y - radius <= 0.0f) {
        pos.y = radius;
        vel.y = -vel.y * bounciness;
    }
    if (pos.x - radius <= 0.0f) {
        pos.x = radius;
        vel.x = -vel.x * bounciness;
    }
    if (pos.x + radius >= screenWidth) {
        pos.x = screenWidth - radius;
        vel.x = -vel.x * bounciness;
    }

    accel = default_accel;
}