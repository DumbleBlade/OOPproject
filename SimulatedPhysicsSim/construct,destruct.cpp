#include "SimulatedSphere.hpp"

//constructors(user defined, parametrized)
SimulatedSphere::SimulatedSphere()
    : currentPosition(0.0f, 0.0f), currentVelocity(0.0f, 0.0f), 
      defaultAcceleration(0.0f, 0.0f), activeAcceleration(0.0f, 0.0f),
      sphereRadius(10.0f), sphereMass(1.0f), inverseMass(1.0f), 
      bounciness(0.7f), sphereColor(raylib::Color::Blue()), 
      isBeingGrabbed(false), isCurrentlySelected(false) {}

SimulatedSphere::SimulatedSphere(raylib::Vector2 startingPosition, raylib::Vector2 startingVelocity, 
                                 raylib::Vector2 startingAcceleration, float radius, float mass, 
                                 float elasticity, raylib::Color color)
    : currentPosition(startingPosition), currentVelocity(startingVelocity), 
      defaultAcceleration(startingAcceleration), activeAcceleration(startingAcceleration), 
      sphereRadius(radius), bounciness(elasticity), sphereColor(color), 
      isBeingGrabbed(false), isCurrentlySelected(false) {
    ApplyNewMass(mass);
}

//copy constructors
SimulatedSphere::SimulatedSphere(const SimulatedSphere& other)
    : currentPosition(other.currentPosition), currentVelocity(other.currentVelocity),
      defaultAcceleration(other.defaultAcceleration), activeAcceleration(other.activeAcceleration),
      sphereRadius(other.sphereRadius), sphereMass(other.sphereMass), inverseMass(other.inverseMass),
      bounciness(other.bounciness), sphereColor(other.sphereColor),
      isBeingGrabbed(other.isBeingGrabbed), isCurrentlySelected(other.isCurrentlySelected) {}

SimulatedSphere::~SimulatedSphere() {
//destructors
}