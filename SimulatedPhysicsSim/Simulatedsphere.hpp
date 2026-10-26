#pragma once

#include <raylib-cpp.hpp>
#include <iostream>

// Forward declaration for class priviliges
class PhysicsEngine;

class SimulatedSphere {
private:
    raylib::Vector2 pos;
    raylib::Vector2 vel;
    raylib::Vector2 default_accel;
    raylib::Vector2 accel;
    
    float radius;
    float mass;
    float inv_mass; 
    float bounciness;
    
    raylib::Color color;
    bool grabbed;
    bool selected;

    // Grant access privileges to PhysicsEngine
    friend class PhysicsEngine;

public:
    // Double constructors (Default & Parameterized)
    SimulatedSphere();
    SimulatedSphere(raylib::Vector2 p, raylib::Vector2 v, raylib::Vector2 a, float r, float m, float e, raylib::Color c);
    SimulatedSphere(const SimulatedSphere& other);
    ~SimulatedSphere();

    // Mutators & Core Physics
    void setMass(float m);
    void applyForce(raylib::Vector2 f);
    void update(float dt, raylib::Vector2 gravity, float drag);
    void draw() const;

    // Inline Accessors
    const raylib::Vector2& getPos() const { return pos; }
    const raylib::Vector2& getVel() const { return vel; }
    float getRadius() const { return radius; }
    float getMass() const { return mass; }
    bool isSelected() const { return selected; }
    bool isGrabbed() const { return grabbed; }

    // Operator Overloads
    SimulatedSphere& operator+=(const raylib::Vector2& offset);
    bool operator==(const SimulatedSphere& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const SimulatedSphere& s);
};