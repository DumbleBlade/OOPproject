#pragma once

#include <raylib-cpp.hpp>
#include <iostream>

class PhysicsEngine; // Forward declaration for friend class

class SimulatedSphere {
private:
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

    // Friend class granting privileged access to private simulation state
    friend class PhysicsEngine;

public:
    // Constructors and Destructor
    SimulatedSphere();
    SimulatedSphere(raylib::Vector2 startingPosition, raylib::Vector2 startingVelocity, 
                    raylib::Vector2 startingAcceleration, float radius, float mass, 
                    float elasticity, raylib::Color color);
    SimulatedSphere(const SimulatedSphere& other);
    ~SimulatedSphere();

    // Encapsulated Getters & Setters
    void ApplyNewMass(float newMass);
    void AddExternalForce(raylib::Vector2 appliedForce);
    void UpdatePhysicsState(float deltaTime, raylib::Vector2 globalGravity, float atmosphericDrag);
    void RenderSphere() const;

    // Getters for least-privilege read-only access
    const raylib::Vector2& GetPosition() const;
    const raylib::Vector2& GetVelocity() const;
    float GetRadius() const;
    float GetMass() const;
    bool IsSelected() const;
    bool IsGrabbed() const;

    // Overloaded Operators
    SimulatedSphere& operator+=(const raylib::Vector2& offset);
    bool operator==(const SimulatedSphere& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const SimulatedSphere& sphere);
};