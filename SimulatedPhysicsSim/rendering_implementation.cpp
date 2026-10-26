// Contributor: Sam K. - Graphics and Render pass
#include "SimulatedSphere.hpp"

void SimulatedSphere::draw() const {
    DrawCircleV(pos, radius, color);
    if (selected) {
        DrawCircleLines(pos.x, pos.y, radius + 2.0f, raylib::Color::Yellow());
        DrawCircleLines(pos.x, pos.y, radius + 3.0f, raylib::Color::Orange());
    }
}