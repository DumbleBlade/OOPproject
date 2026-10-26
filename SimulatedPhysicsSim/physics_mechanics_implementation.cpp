// Contributor: DevTeam_Physics (Euler Integration & Mass handling)
#include "SimulatedSphere.hpp"

void SimulatedSphere::setMass(float m) {
    mass = m;
    inv_mass = (mass > 0.0f) ? (1.0f / mass) : 0.0f;
}

void SimulatedSphere::applyForce(raylib::Vector2 f) {
    accel.x += f.x * inv_mass;
    accel.y += f.y * inv_mass;
}

void SimulatedSphere::update(float dt, raylib::Vector2 gravity, float drag) {
    if (grabbed) {
        accel = raylib::Vector2(0.0f, 0.0f);
        return; 
    }

    float ax = (accel.x * 100.0f) + gravity.x;
    float ay = (accel.y * 100.0f) + gravity.y;

    vel.x += ax * dt;
    vel.y += ay * dt;

    vel.x -= vel.x * drag * dt;
    vel.y -= vel.y * drag * dt;

    pos.x += vel.x * dt;
    pos.y += vel.y * dt;

    accel = default_accel;
}