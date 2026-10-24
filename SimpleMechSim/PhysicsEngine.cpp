#include "PhysicsEngine.hpp"
#include <algorithm>
#include <cmath>

PhysicsEngine::PhysicsEngine(int width, int height) 
    : boundaryWidth(width), boundaryHeight(height), totalCollisionCount(0), gravityStrength(9.8f), 
      atmosphericDrag(0.01f), sphereToSphereFriction(0.99f), boundarySlidingFriction(0.95f) {}

void PhysicsEngine::AdvanceSimulation(std::vector<SimulatedSphere>& activeSpheres, float deltaTime) {
    const int simulationMicroSteps = 8;
    float fractionalDeltaTime = deltaTime / (float)simulationMicroSteps;
    raylib::Vector2 activeGravityForce(0.0f, gravityStrength * 100.0f);

    for (int currentStep = 0; currentStep < simulationMicroSteps; ++currentStep) {
        for (auto& singleSphere : activeSpheres) {
            singleSphere.UpdatePhysicsState(fractionalDeltaTime, activeGravityForce, atmosphericDrag);
        }

        for (auto& singleSphere : activeSpheres) {
            ResolveBoundaryImpacts(singleSphere, fractionalDeltaTime);
        }

        ExecuteBroadPhaseSweepAndPrune(activeSpheres, fractionalDeltaTime);
    }
}

void PhysicsEngine::ExecuteBroadPhaseSweepAndPrune(std::vector<SimulatedSphere>& activeSpheres, float deltaTime) {
    if (activeSpheres.size() < 2) return;

    struct ProjectionInterval {
        float minimumX;
        float maximumX;
        size_t originalIndex;
    };

    std::vector<ProjectionInterval> sortedIntervals;
    sortedIntervals.reserve(activeSpheres.size());

    for (size_t index = 0; index < activeSpheres.size(); ++index) {
        float projectedMinX = std::min(activeSpheres[index].currentPosition.x, activeSpheres[index].currentPosition.x + activeSpheres[index].currentVelocity.x * deltaTime) - activeSpheres[index].sphereRadius;
        float projectedMaxX = std::max(activeSpheres[index].currentPosition.x, activeSpheres[index].currentPosition.x + activeSpheres[index].currentVelocity.x * deltaTime) + activeSpheres[index].sphereRadius;
        sortedIntervals.push_back({projectedMinX, projectedMaxX, index});
    }

    std::sort(sortedIntervals.begin(), sortedIntervals.end(), [](const ProjectionInterval& a, const ProjectionInterval& b) {
        return a.minimumX < b.minimumX;
    });

    for (size_t outerIndex = 0; outerIndex < sortedIntervals.size(); ++outerIndex) {
        for (size_t innerIndex = outerIndex + 1; innerIndex < sortedIntervals.size(); ++innerIndex) {
            if (sortedIntervals[innerIndex].minimumX > sortedIntervals[outerIndex].maximumX) break;
            ResolveSphereToSphereImpact(activeSpheres[sortedIntervals[outerIndex].originalIndex], activeSpheres[sortedIntervals[innerIndex].originalIndex], deltaTime);
        }
    }
}

void PhysicsEngine::ResolveSphereToSphereImpact(SimulatedSphere& firstSphere, SimulatedSphere& secondSphere, float deltaTime) {
    float temporaryInverseMassOne = firstSphere.isBeingGrabbed ? 0.0f : firstSphere.inverseMass;
    float temporaryInverseMassTwo = secondSphere.isBeingGrabbed ? 0.0f : secondSphere.inverseMass;
    float combinedInverseMass = temporaryInverseMassOne + temporaryInverseMassTwo;

    if (combinedInverseMass <= 0.0f) return; 

    raylib::Vector2 relativePosition = { secondSphere.currentPosition.x - firstSphere.currentPosition.x, secondSphere.currentPosition.y - firstSphere.currentPosition.y };
    float distanceSquared = (relativePosition.x * relativePosition.x) + (relativePosition.y * relativePosition.y);
    float combinedRadii = firstSphere.sphereRadius + secondSphere.sphereRadius;

    if (distanceSquared < combinedRadii * combinedRadii && distanceSquared > 0.0f) {
        float actualDistance = std::sqrt(distanceSquared);
        float intersectionDepth = combinedRadii - actualDistance;
        raylib::Vector2 collisionNormal = { relativePosition.x / actualDistance, relativePosition.y / actualDistance };
        
        firstSphere.currentPosition.x -= collisionNormal.x * (intersectionDepth * (temporaryInverseMassOne / combinedInverseMass));
        firstSphere.currentPosition.y -= collisionNormal.y * (intersectionDepth * (temporaryInverseMassOne / combinedInverseMass));
        secondSphere.currentPosition.x += collisionNormal.x * (intersectionDepth * (temporaryInverseMassTwo / combinedInverseMass));
        secondSphere.currentPosition.y += collisionNormal.y * (intersectionDepth * (temporaryInverseMassTwo / combinedInverseMass));

        raylib::Vector2 relativeVelocity = { secondSphere.currentVelocity.x - firstSphere.currentVelocity.x, secondSphere.currentVelocity.y - firstSphere.currentVelocity.y };
        float velocityAlongNormal = (relativeVelocity.x * collisionNormal.x) + (relativeVelocity.y * collisionNormal.y);
        
        if (velocityAlongNormal < 0.0f) {
            float activeBounciness = std::min(firstSphere.bounciness, secondSphere.bounciness);
            float impactMagnitude = -(1.0f + activeBounciness) * velocityAlongNormal / combinedInverseMass;

            firstSphere.currentVelocity.x -= impactMagnitude * temporaryInverseMassOne * collisionNormal.x;
            firstSphere.currentVelocity.y -= impactMagnitude * temporaryInverseMassOne * collisionNormal.y;
            secondSphere.currentVelocity.x += impactMagnitude * temporaryInverseMassTwo * collisionNormal.x;
            secondSphere.currentVelocity.y += impactMagnitude * temporaryInverseMassTwo * collisionNormal.y;

            float scaledFriction = std::pow(sphereToSphereFriction, deltaTime * 120.0f);
            raylib::Vector2 collisionTangent = { -collisionNormal.y, collisionNormal.x };
            float velocityAlongTangent = (relativeVelocity.x * collisionTangent.x) + (relativeVelocity.y * collisionTangent.y);
            
            firstSphere.currentVelocity.x -= collisionTangent.x * velocityAlongTangent * temporaryInverseMassOne / combinedInverseMass * (1.0f - scaledFriction);
            firstSphere.currentVelocity.y -= collisionTangent.y * velocityAlongTangent * temporaryInverseMassOne / combinedInverseMass * (1.0f - scaledFriction);
            secondSphere.currentVelocity.x += collisionTangent.x * velocityAlongTangent * temporaryInverseMassTwo / combinedInverseMass * (1.0f - scaledFriction);
            secondSphere.currentVelocity.y += collisionTangent.y * velocityAlongTangent * temporaryInverseMassTwo / combinedInverseMass * (1.0f - scaledFriction);

            totalCollisionCount++;
        }
    }
}

void PhysicsEngine::ResolveBoundaryImpacts(SimulatedSphere& movingSphere, float deltaTime) {
    if (movingSphere.isBeingGrabbed) return;

    float scaledFriction = std::pow(boundarySlidingFriction, deltaTime * 120.0f);

    if (movingSphere.currentPosition.x - movingSphere.sphereRadius < 0) { 
        movingSphere.currentPosition.x = movingSphere.sphereRadius; 
        if (movingSphere.currentVelocity.x < 0.0f) {
            movingSphere.currentVelocity.x *= -movingSphere.bounciness; 
            movingSphere.currentVelocity.y *= scaledFriction;
            totalCollisionCount++;
        }
    }
    if (movingSphere.currentPosition.x + movingSphere.sphereRadius > boundaryWidth) { 
        movingSphere.currentPosition.x = boundaryWidth - movingSphere.sphereRadius; 
        if (movingSphere.currentVelocity.x > 0.0f) {
            movingSphere.currentVelocity.x *= -movingSphere.bounciness; 
            movingSphere.currentVelocity.y *= scaledFriction;
            totalCollisionCount++;
        }
    }
    if (movingSphere.currentPosition.y - movingSphere.sphereRadius < 0) { 
        movingSphere.currentPosition.y = movingSphere.sphereRadius; 
        if (movingSphere.currentVelocity.y < 0.0f) {
            movingSphere.currentVelocity.y *= -movingSphere.bounciness; 
            movingSphere.currentVelocity.x *= scaledFriction;
            totalCollisionCount++;
        }
    }
    if (movingSphere.currentPosition.y + movingSphere.sphereRadius > boundaryHeight) { 
        movingSphere.currentPosition.y = boundaryHeight - movingSphere.sphereRadius; 
        if (movingSphere.currentVelocity.y > 0.0f) {
            movingSphere.currentVelocity.y *= -movingSphere.bounciness; 
            movingSphere.currentVelocity.x *= scaledFriction;
            totalCollisionCount++;
        }
    }
}