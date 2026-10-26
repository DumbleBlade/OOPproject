#include <raylib.h>
#include <vector>
#include <iostream>
#include "Simulatedsphere.hpp"
#include "PhysicsEngine.hpp"

void DrawSimulationMenu(float gravityY, float drag, float bounciness, bool paused, int sphereCount);

// Forward declarations for menu helper and physics engine collision resolver
void DrawSimulationMenu(float gravityY, float drag, float bounciness, bool paused, int sphereCount);

int main() {
    const int screenWidth = 1000;
    const int screenHeight = 700;
    InitWindow(screenWidth, screenHeight, "OOP Physics Simulation - Full Features");

    SetTargetFPS(60);

    // Dynamic Simulation Parameters (Modifiable via Keyboard Inputs)
    float gravityY = 400.0f;
    float drag = 0.04f;
    float bounciness = 0.85f;
    bool paused = false;

    // Initialize initial test objects
    std::vector<SimulatedSphere> spheres;
    spheres.emplace_back(Vector2{350, 150}, Vector2{120, 0}, Vector2{0, 0}, 24.0f, 2.0f, bounciness, RED);
    spheres.emplace_back(Vector2{650, 200}, Vector2{-90, 40}, Vector2{0, 0}, 30.0f, 3.5f, bounciness, BLUE);
    spheres.emplace_back(Vector2{500, 100}, Vector2{30, 60}, Vector2{0, 0}, 20.0f, 1.5f, bounciness, GREEN);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // --- Value Modification Controls ---
        if (IsKeyDown(KEY_W)) gravityY += 200.0f * dt;
        if (IsKeyDown(KEY_S)) gravityY -= 200.0f * dt;
        
        if (IsKeyDown(KEY_D)) drag += 0.2f * dt;
        if (IsKeyDown(KEY_A)) drag = (drag > 0.02f) ? drag - 0.2f * dt : 0.0f;
        
        if (IsKeyPressed(KEY_E)) bounciness = (bounciness < 1.0f) ? bounciness + 0.05f : 1.0f;
        if (IsKeyPressed(KEY_Q)) bounciness = (bounciness > 0.05f) ? bounciness - 0.05f : 0.0f;

        // General Simulation Toggles
        if (IsKeyPressed(KEY_SPACE)) paused = !paused;
        if (IsKeyPressed(KEY_R)) {
            spheres.clear();
            spheres.emplace_back(Vector2{350, 150}, Vector2{120, 0}, Vector2{0, 0}, 24.0f, 2.0f, bounciness, RED);
            spheres.emplace_back(Vector2{650, 200}, Vector2{-90, 40}, Vector2{0, 0}, 30.0f, 3.5f, bounciness, BLUE);
            spheres.emplace_back(Vector2{500, 100}, Vector2{30, 60}, Vector2{0, 0}, 20.0f, 1.5f, bounciness, GREEN);
        }

        // Mouse click to spawn new sphere
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mousePos = GetMousePosition();
            if (mousePos.x > 335 || mousePos.y > 245) { // Prevent spawning underneath menu box
                Color randomCol = { (unsigned char)GetRandomValue(60, 240), (unsigned char)GetRandomValue(60, 240), (unsigned char)GetRandomValue(60, 240), 255 };
                float randRadius = (float)GetRandomValue(15, 32);
                spheres.emplace_back(mousePos, Vector2{(float)GetRandomValue(-180, 180), (float)GetRandomValue(-100, 50)}, Vector2{0, 0}, randRadius, randRadius * 0.1f, bounciness, randomCol);
            }
        }

        // Physics Updates & Collisions
        if (!paused) {
            for (auto& s : spheres) {
                s.update(dt, Vector2{0.0f, gravityY}, drag, (float)screenWidth, (float)screenHeight);
            }
            // Resolve sphere-to-sphere collisions using friend PhysicsEngine
            PhysicsEngine::resolveCollisions(spheres);
        }

        // Drawing Phase
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto& s : spheres) {
            s.draw();
        }

        // Render Menu HUD Overlay
        DrawSimulationMenu(gravityY, drag, bounciness, paused, (int)spheres.size());

        EndDrawing();
    }

    CloseWindow();
    return 0;
}