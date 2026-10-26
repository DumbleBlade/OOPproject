#include "PhysicsEngine.hpp"
#include <cmath>

void PhysicsEngine::resolveCollisions(std::vector<SimulatedSphere>& spheres) {
    size_t n = spheres.size();
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = i + 1; j < n; ++j) {
            SimulatedSphere& s1 = spheres[i];
            SimulatedSphere& s2 = spheres[j];

            Vector2 delta = { s2.pos.x - s1.pos.x, s2.pos.y - s1.pos.y };
            float distSq = delta.x * delta.x + delta.y * delta.y;
            float minDist = s1.radius + s2.radius;

            if (distSq < minDist * minDist && distSq > 0.0f) {
                float dist = std::sqrt(distSq);
                Vector2 normal = { delta.x / dist, delta.y / dist };

                // Positional correction to eliminate sinking/sticking overlap
                float overlap = minDist - dist;
                float totalInvMass = s1.inv_mass + s2.inv_mass;
                if (totalInvMass > 0.0f) {
                    s1.pos.x -= normal.x * overlap * (s1.inv_mass / totalInvMass);
                    s1.pos.y -= normal.y * overlap * (s1.inv_mass / totalInvMass);
                    s2.pos.x += normal.x * overlap * (s2.inv_mass / totalInvMass);
                    s2.pos.y += normal.y * overlap * (s2.inv_mass / totalInvMass);
                }

                // Elastic collision impulse response with restitution (bounciness)
                Vector2 relVel = { s2.vel.x - s1.vel.x, s2.vel.y - s1.vel.y };
                float velAlongNormal = relVel.x * normal.x + relVel.y * normal.y;

                if (velAlongNormal < 0.0f) {
                    float e = (s1.bounciness < s2.bounciness) ? s1.bounciness : s2.bounciness;
                    float impulseScalar = -(1.0f + e) * velAlongNormal / totalInvMass;

                    s1.vel.x -= normal.x * impulseScalar * s1.inv_mass;
                    s1.vel.y -= normal.y * impulseScalar * s1.inv_mass;
                    s2.vel.x += normal.x * impulseScalar * s2.inv_mass;
                    s2.vel.y += normal.y * impulseScalar * s2.inv_mass;
                }
            }
        }
    }
}