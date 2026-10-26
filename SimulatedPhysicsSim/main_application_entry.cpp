#include <raylib-cpp.hpp>
#include "SimulatedSphere.hpp"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    raylib::Window window(screenWidth, screenHeight, "Physics Simulation");

    SetTargetFPS(60);

    // Using parameterized constructor overload
    SimulatedSphere ball({400.0f, 300.0f}, {0.0f, 0.0f}, {0.0f, 9.8f}, 20.0f, 2.0f, 0.8f, raylib::Color::Red());

    while (!window.ShouldClose()) {
        float dt = GetFrameTime();

        ball.update(dt, {0.0f, 300.0f}, 0.1f);

        BeginDrawing();
        ClearBackground(raylib::Color::RayWhite());

        ball.draw();
        DrawText("Simulated Physics Simulation", 10, 10, 20, DARKGRAY);

        EndDrawing();
    }

    return 0;
}