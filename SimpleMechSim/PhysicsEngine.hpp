#pragma once
#include "Ball.hpp"
#include <vector>

class PhysicsEngine {
private:
    void ExecuteBroadPhaseSweepAndPrune(std::vector<SimulatedSphere>& activeSpheres, float deltaTime);
    void ResolveSphereToSphereImpact(SimulatedSphere& firstSphere, SimulatedSphere& secondSphere, float deltaTime);
    void ResolveBoundaryImpacts(SimulatedSphere& movingSphere, float deltaTime);

public:
    int boundaryWidth;
    int boundaryHeight; 
    unsigned long long totalCollisionCount;
    
    float gravityStrength;
    float atmosphericDrag;         
    float sphereToSphereFriction;
    float boundarySlidingFriction;

    PhysicsEngine(int width, int height);
    void AdvanceSimulation(std::vector<SimulatedSphere>& activeSpheres, float deltaTime);
};