#include "Simulatedsphere.hpp"

void SimulatedSphere::draw() const {
    DrawCircleV(pos, radius, color);
    if (selected) {
        DrawCircleLines(pos.x, pos.y, radius + 3.0f, YELLOW);
    }
    // Velocity direction vector indicator
    DrawLineV(pos, {pos.x + vel.x * 0.08f, pos.y + vel.y * 0.08f}, Fade(DARKGRAY, 0.4f));
}