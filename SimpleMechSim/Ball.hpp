#pragma once
#include <raylib-cpp.hpp>

class SimulatedSphere {
public:
    raylib::Vector2 currentPosition;
    raylib::Vector2 currentVelocity;
    raylib::Vector2 defaultAcceleration;
    raylib::Vector2 activeAcceleration;
    
    float sphereRadius;
    float sphereMass;
    float inverseMass; 
    float bounciness;
    
    raylib::Color sphereColor;
    bool isBeingGrabbed;
    bool isCurrentlySelected;

    SimulatedSphere(raylib::Vector2 startingPosition, raylib::Vector2 startingVelocity, raylib::Vector2 startingAcceleration, float radius, float mass, float elasticity, raylib::Color color);

    void ApplyNewMass(float newMass);
    void AddExternalForce(raylib::Vector2 appliedForce);
    void UpdatePhysicsState(float deltaTime, raylib::Vector2 globalGravity, float atmosphericDrag);
    void RenderSphere() const;
};