#include "Simulatedsphere.hpp"
#include <raylib.h>

void DrawSimulationMenu(float gravityY, float drag, float bounciness, bool paused, int sphereCount) {
    DrawRectangle(15, 15, 320, 230, Fade(LIGHTGRAY, 0.9f));
    DrawRectangleLines(15, 15, 320, 230, DARKGRAY);

    DrawText("--- PHYSICS SIM CONTROLS ---", 25, 25, 13, DARKGRAY);
    DrawText(TextFormat("Gravity Y [W / S]: %.1f", gravityY), 25, 55, 12, DARKBLUE);
    DrawText(TextFormat("Air Drag [A / D]: %.2f", drag), 25, 80, 12, DARKBLUE);
    DrawText(TextFormat("Bounciness [Q / E]: %.2f", bounciness), 25, 105, 12, DARKBLUE);
    DrawText(TextFormat("Active Spheres: %d", sphereCount), 25, 130, 12, DARKBLUE);
    
    Color statusColor = paused ? RED : DARKGREEN;
    DrawText(paused ? "Status: PAUSED [SPACE]" : "Status: RUNNING [SPACE]", 25, 155, 12, statusColor);
    DrawText("[R]: Reset Simulation", 25, 185, 11, DARKGRAY);
    DrawText("Left Click: Spawn Sphere on field", 25, 205, 11, DARKGRAY);
}