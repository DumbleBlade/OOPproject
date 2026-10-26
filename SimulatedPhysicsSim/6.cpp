#include "SimulatedSphere.hpp"

void SimulatedSphere::RenderSphere() const {
    DrawCircleV(currentPosition, sphereRadius, sphereColor);
    if (isCurrentlySelected) {
        DrawCircleLines(currentPosition.x, currentPosition.y, sphereRadius + 2.0f, raylib::Color::Yellow());
        DrawCircleLines(currentPosition.x, currentPosition.y, sphereRadius + 3.0f, raylib::Color::Orange());
    }
}