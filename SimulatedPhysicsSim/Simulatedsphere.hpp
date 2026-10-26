#pragma once

#include <raylib.h>
#include <iostream>

class PhysicsEngine;

class SimulatedSphere {
private:
    Vector2 pos;
    Vector2 vel;
    Vector2 default_accel;
    Vector2 accel;
    
    float radius;
    float mass;
    float inv_mass; 
    float bounciness;
    
    Color color;
    bool grabbed;
    bool selected;

    friend class PhysicsEngine;

public:
    SimulatedSphere();
    SimulatedSphere(Vector2 p, Vector2 v, Vector2 a, float r, float m, float e, Color c);
    SimulatedSphere(const SimulatedSphere& other);
    ~SimulatedSphere();

    void setMass(float m);
    void setRadius(float r);
    void setBounciness(float e);
    void setColor(Color c);
    void applyForce(float fx, float fy);
    
    void update(float dt, Vector2 gravity, float drag, float screenWidth, float screenHeight);
    void draw() const;

    Vector2 getPos() const { return pos; }
    Vector2 getVel() const { return vel; }
    float getRadius() const { return radius; }
    float getMass() const { return mass; }
    float getBounciness() const { return bounciness; }
    bool isSelected() const { return selected; }
    bool isGrabbed() const { return grabbed; }

    SimulatedSphere& operator+=(const Vector2& offset);
    bool operator==(const SimulatedSphere& other) const;
    
    friend std::ostream& operator<<(std::ostream& os, const SimulatedSphere& s);
};