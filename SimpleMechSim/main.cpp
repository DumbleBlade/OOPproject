#include <raylib-cpp.hpp>
#include "Ball.hpp"
#include "PhysicsEngine.hpp"
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>
#include <algorithm>

void ProcessUserTextEntry(int activeInputArea, int targetInputArea, char* targetStringBuffer, size_t maximumLength) {
    if (activeInputArea == targetInputArea) {
        int pressedKey = GetCharPressed();
        while (pressedKey > 0) {
            size_t currentLength = strlen(targetStringBuffer);
            if ((pressedKey >= '0' && pressedKey <= '9' || pressedKey == '.' || pressedKey == '-') && currentLength < maximumLength) {
                targetStringBuffer[currentLength] = (char)pressedKey;
                targetStringBuffer[currentLength + 1] = '\0';
            }
            pressedKey = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            size_t currentLength = strlen(targetStringBuffer);
            if (currentLength > 0) targetStringBuffer[currentLength - 1] = '\0';
        }
    }
}

int main() {
    int applicationStartWidth = 1200;
    int applicationStartHeight = 800;
    const int interfacePanelWidth = 350;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    raylib::Window applicationWindow(applicationStartWidth, applicationStartHeight, "Mechanics Engine");
    applicationWindow.SetTargetFPS(0);

    PhysicsEngine physicsSimulation(applicationStartWidth - interfacePanelWidth, applicationStartHeight);
    std::vector<SimulatedSphere> simulationEntities;

    char inputPositionX[16] = "400";
    char inputPositionY[16] = "100";
    char inputVelocityX[16] = "200";
    char inputVelocityY[16] = "150";
    char inputAccelerationX[16] = "0";
    char inputAccelerationY[16] = "0";
    char inputMass[16] = "50";
    char inputRadius[16] = "25";
    char inputElasticity[16] = "0.8";

    char inputGravity[16] = "9.8";
    char inputAirDrag[16] = "0.01";
    char inputSphereFriction[16] = "0.99";
    char inputBoundaryFriction[16] = "0.95";

    int currentlyFocusedInputArea = -1;
    const float simulationDeltaTime = 1.0f / 120.0f;
    float timeAccumulator = 0.0f;
    int currentlyGrabbedEntityIndex = -1;
    int currentlySelectedEntityIndex = -1;
    bool isSimulationPaused = false;
    bool renderBounceStatistics = true;
    int interfaceActiveTab = 0;
    int entityListScrollOffset = 0;
    raylib::Vector2 previousMousePosition = raylib::Mouse::GetPosition();

    while (!applicationWindow.ShouldClose()) {
        float elapsedFrameTime = applicationWindow.GetFrameTime();
        if (elapsedFrameTime > 0.25f) elapsedFrameTime = 0.25f;

        int windowCurrentWidth = applicationWindow.GetWidth();
        int windowCurrentHeight = applicationWindow.GetHeight();
        int dynamicSimulationWidth = windowCurrentWidth - interfacePanelWidth;
        
        physicsSimulation.boundaryWidth = dynamicSimulationWidth;
        physicsSimulation.boundaryHeight = windowCurrentHeight;

        raylib::Vector2 currentMousePosition = raylib::Mouse::GetPosition();
        raylib::Vector2 mouseMovementDelta = currentMousePosition - previousMousePosition;
        bool hasLeftMouseClick = raylib::Mouse::IsButtonPressed(MOUSE_BUTTON_LEFT);
        bool isLeftMouseDown = raylib::Mouse::IsButtonDown(MOUSE_BUTTON_LEFT);

        if (hasLeftMouseClick) {
            currentlyFocusedInputArea = -1; 
        }

        if (hasLeftMouseClick && currentMousePosition.x < dynamicSimulationWidth) {
            bool clickedAnyEntity = false;
            for (size_t index = 0; index < simulationEntities.size(); ++index) {
                if (CheckCollisionPointCircle(currentMousePosition, simulationEntities[index].currentPosition, simulationEntities[index].sphereRadius)) {
                    currentlyGrabbedEntityIndex = (int)index;
                    simulationEntities[index].isBeingGrabbed = true;
                    if (currentlySelectedEntityIndex >= 0 && currentlySelectedEntityIndex < (int)simulationEntities.size()) {
                        simulationEntities[currentlySelectedEntityIndex].isCurrentlySelected = false;
                    }
                    currentlySelectedEntityIndex = (int)index;
                    simulationEntities[index].isCurrentlySelected = true;
                    interfaceActiveTab = 1;
                    clickedAnyEntity = true;
                    break;
                }
            }
            if (!clickedAnyEntity) {
                if (currentlySelectedEntityIndex >= 0 && currentlySelectedEntityIndex < (int)simulationEntities.size()) {
                    simulationEntities[currentlySelectedEntityIndex].isCurrentlySelected = false;
                }
                currentlySelectedEntityIndex = -1;
            }
        }

        if (currentlyGrabbedEntityIndex >= 0 && currentlyGrabbedEntityIndex < (int)simulationEntities.size()) {
            if (isLeftMouseDown) {
                simulationEntities[currentlyGrabbedEntityIndex].currentPosition = currentMousePosition;
                if (!isSimulationPaused && elapsedFrameTime > 0.0f) {
                    simulationEntities[currentlyGrabbedEntityIndex].currentVelocity = mouseMovementDelta / elapsedFrameTime;
                }
            } else {
                simulationEntities[currentlyGrabbedEntityIndex].isBeingGrabbed = false;
                currentlyGrabbedEntityIndex = -1;
            }
        } else {
            currentlyGrabbedEntityIndex = -1; 
        }
        
        previousMousePosition = currentMousePosition;

        raylib::Rectangle togglePauseButton(dynamicSimulationWidth + 20, 20, 100, 30);
        raylib::Rectangle toggleFullscreenButton(dynamicSimulationWidth + 130, 20, 100, 30);
        raylib::Rectangle toggleBounceDisplayButton(dynamicSimulationWidth + 240, 20, 90, 30);
        raylib::Rectangle clearAllEntitiesButton(dynamicSimulationWidth + 20, windowCurrentHeight - 80, 310, 35);

        if (hasLeftMouseClick && togglePauseButton.CheckCollision(currentMousePosition)) isSimulationPaused = !isSimulationPaused;
        if (hasLeftMouseClick && toggleFullscreenButton.CheckCollision(currentMousePosition)) applicationWindow.ToggleFullscreen();
        if (hasLeftMouseClick && toggleBounceDisplayButton.CheckCollision(currentMousePosition)) renderBounceStatistics = !renderBounceStatistics;
        if (hasLeftMouseClick && clearAllEntitiesButton.CheckCollision(currentMousePosition)) {
            simulationEntities.clear();
            currentlySelectedEntityIndex = -1;
            currentlyGrabbedEntityIndex = -1;
        }

        raylib::Rectangle globalParameterBoxes[4] = {
            raylib::Rectangle(dynamicSimulationWidth + 210, 70, 120, 25), 
            raylib::Rectangle(dynamicSimulationWidth + 210, 100, 120, 25), 
            raylib::Rectangle(dynamicSimulationWidth + 210, 130, 120, 25), 
            raylib::Rectangle(dynamicSimulationWidth + 210, 160, 120, 25)  
        };

        for (int index = 0; index < 4; ++index) {
            if (hasLeftMouseClick && globalParameterBoxes[index].CheckCollision(currentMousePosition)) currentlyFocusedInputArea = 100 + index;
        }

        ProcessUserTextEntry(currentlyFocusedInputArea, 100, inputGravity, 15);
        ProcessUserTextEntry(currentlyFocusedInputArea, 101, inputAirDrag, 15);
        ProcessUserTextEntry(currentlyFocusedInputArea, 102, inputSphereFriction, 15);
        ProcessUserTextEntry(currentlyFocusedInputArea, 103, inputBoundaryFriction, 15);

        physicsSimulation.gravityStrength = std::atof(inputGravity);
        physicsSimulation.atmosphericDrag = std::atof(inputAirDrag);
        physicsSimulation.sphereToSphereFriction = std::atof(inputSphereFriction);
        physicsSimulation.boundarySlidingFriction = std::atof(inputBoundaryFriction);

        raylib::Rectangle spawnTabArea(dynamicSimulationWidth + 20, 200, 150, 25);
        raylib::Rectangle entityListTabArea(dynamicSimulationWidth + 180, 200, 150, 25);
        if (hasLeftMouseClick && spawnTabArea.CheckCollision(currentMousePosition)) interfaceActiveTab = 0;
        if (hasLeftMouseClick && entityListTabArea.CheckCollision(currentMousePosition)) interfaceActiveTab = 1;

        if (interfaceActiveTab == 0) {
            raylib::Rectangle spawnParameterBoxes[9];
            for(int index = 0; index < 9; ++index) spawnParameterBoxes[index] = raylib::Rectangle(dynamicSimulationWidth + 210, 240 + index * 30, 120, 25);

            for (int index = 0; index < 9; ++index) {
                if (hasLeftMouseClick && spawnParameterBoxes[index].CheckCollision(currentMousePosition)) currentlyFocusedInputArea = 200 + index;
            }

            ProcessUserTextEntry(currentlyFocusedInputArea, 200, inputPositionX, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 201, inputPositionY, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 202, inputVelocityX, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 203, inputVelocityY, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 204, inputAccelerationX, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 205, inputAccelerationY, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 206, inputMass, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 207, inputRadius, 15);
            ProcessUserTextEntry(currentlyFocusedInputArea, 208, inputElasticity, 15);

            raylib::Rectangle spawnEntityButton(dynamicSimulationWidth + 20, 520, 310, 30);
            if (hasLeftMouseClick && spawnEntityButton.CheckCollision(currentMousePosition)) {
                raylib::Color randomAssignedColor(GetRandomValue(50, 240), GetRandomValue(50, 240), GetRandomValue(50, 240));
                simulationEntities.emplace_back(
                    raylib::Vector2(std::atof(inputPositionX), std::atof(inputPositionY)),
                    raylib::Vector2(std::atof(inputVelocityX), std::atof(inputVelocityY)),
                    raylib::Vector2(std::atof(inputAccelerationX), std::atof(inputAccelerationY)),
                    std::max(1.0f, (float)std::atof(inputRadius)),
                    std::atof(inputMass),
                    std::atof(inputElasticity),
                    randomAssignedColor
                );
            }
        } else {
            if (currentlySelectedEntityIndex >= 0 && currentlySelectedEntityIndex < (int)simulationEntities.size()) {
                SimulatedSphere& selectedEntity = simulationEntities[currentlySelectedEntityIndex];
                
                raylib::Rectangle copyEntityButton(dynamicSimulationWidth + 20, 240, 150, 30);
                raylib::Rectangle deleteEntityButton(dynamicSimulationWidth + 180, 240, 150, 30);

                if (hasLeftMouseClick && copyEntityButton.CheckCollision(currentMousePosition)) {
                    simulationEntities.push_back(selectedEntity);
                    simulationEntities.back().currentPosition.x += selectedEntity.sphereRadius * 2.0f;
                    simulationEntities.back().isCurrentlySelected = false;
                }

                if (hasLeftMouseClick && deleteEntityButton.CheckCollision(currentMousePosition)) {
                    simulationEntities.erase(simulationEntities.begin() + currentlySelectedEntityIndex);
                    currentlySelectedEntityIndex = -1;
                    currentlyGrabbedEntityIndex = -1;
                }

                if (currentlySelectedEntityIndex != -1) {
                    raylib::Rectangle editParameterBoxes[9];
                    for(int index = 0; index < 9; ++index) editParameterBoxes[index] = raylib::Rectangle(dynamicSimulationWidth + 210, 290 + index * 30, 120, 25);
                    
                    for (int index = 0; index < 9; ++index) {
                        if (hasLeftMouseClick && editParameterBoxes[index].CheckCollision(currentMousePosition)) {
                            currentlyFocusedInputArea = 300 + index;
                            if (index == 0) sprintf(inputPositionX, "%.2f", selectedEntity.currentPosition.x);
                            if (index == 1) sprintf(inputPositionY, "%.2f", selectedEntity.currentPosition.y);
                            if (index == 2) sprintf(inputVelocityX, "%.2f", selectedEntity.currentVelocity.x);
                            if (index == 3) sprintf(inputVelocityY, "%.2f", selectedEntity.currentVelocity.y);
                            if (index == 4) sprintf(inputAccelerationX, "%.2f", selectedEntity.defaultAcceleration.x);
                            if (index == 5) sprintf(inputAccelerationY, "%.2f", selectedEntity.defaultAcceleration.y);
                            if (index == 6) sprintf(inputMass, "%.2f", selectedEntity.sphereMass);
                            if (index == 7) sprintf(inputRadius, "%.2f", selectedEntity.sphereRadius);
                            if (index == 8) sprintf(inputElasticity, "%.2f", selectedEntity.bounciness);
                        }
                    }

                    ProcessUserTextEntry(currentlyFocusedInputArea, 300, inputPositionX, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 301, inputPositionY, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 302, inputVelocityX, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 303, inputVelocityY, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 304, inputAccelerationX, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 305, inputAccelerationY, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 306, inputMass, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 307, inputRadius, 15);
                    ProcessUserTextEntry(currentlyFocusedInputArea, 308, inputElasticity, 15);

                    if (currentlyFocusedInputArea == 300) selectedEntity.currentPosition.x = std::atof(inputPositionX);
                    if (currentlyFocusedInputArea == 301) selectedEntity.currentPosition.y = std::atof(inputPositionY);
                    if (currentlyFocusedInputArea == 302) selectedEntity.currentVelocity.x = std::atof(inputVelocityX);
                    if (currentlyFocusedInputArea == 303) selectedEntity.currentVelocity.y = std::atof(inputVelocityY);
                    if (currentlyFocusedInputArea == 304) selectedEntity.defaultAcceleration.x = std::atof(inputAccelerationX);
                    if (currentlyFocusedInputArea == 305) selectedEntity.defaultAcceleration.y = std::atof(inputAccelerationY);
                    if (currentlyFocusedInputArea == 306) selectedEntity.ApplyNewMass(std::atof(inputMass));
                    if (currentlyFocusedInputArea == 307) selectedEntity.sphereRadius = std::max(1.0f, (float)std::atof(inputRadius));
                    if (currentlyFocusedInputArea == 308) selectedEntity.bounciness = std::atof(inputElasticity);
                }
            } else {
                float scrollWheelMovement = GetMouseWheelMove();
                if (scrollWheelMovement > 0.0f) entityListScrollOffset--;
                if (scrollWheelMovement < 0.0f) entityListScrollOffset++;
                if (entityListScrollOffset > std::max(0, (int)simulationEntities.size() - 10)) entityListScrollOffset = std::max(0, (int)simulationEntities.size() - 10);
                if (entityListScrollOffset < 0) entityListScrollOffset = 0;

                for (int viewIndex = 0; viewIndex < 10; viewIndex++) {
                    int entityDatabaseIndex = entityListScrollOffset + viewIndex;
                    if (entityDatabaseIndex >= (int)simulationEntities.size()) break;
                    raylib::Rectangle listItemRect(dynamicSimulationWidth + 20, 240 + viewIndex * 35, 310, 30);
                    if (hasLeftMouseClick && listItemRect.CheckCollision(currentMousePosition)) {
                        currentlySelectedEntityIndex = entityDatabaseIndex;
                        simulationEntities[entityDatabaseIndex].isCurrentlySelected = true;
                    }
                }
            }
        }

        if (!isSimulationPaused) {
            timeAccumulator += elapsedFrameTime;
            while (timeAccumulator >= simulationDeltaTime) {
                physicsSimulation.AdvanceSimulation(simulationEntities, simulationDeltaTime);
                timeAccumulator -= simulationDeltaTime;
            }
        }

        applicationWindow.BeginDrawing();
        applicationWindow.ClearBackground(raylib::Color::RayWhite());

        DrawLine(dynamicSimulationWidth, 0, dynamicSimulationWidth, windowCurrentHeight, LIGHTGRAY);
        for (const auto& singleSphere : simulationEntities) singleSphere.RenderSphere();

        raylib::Rectangle interfaceBackground(dynamicSimulationWidth, 0, interfacePanelWidth, windowCurrentHeight);
        interfaceBackground.Draw(raylib::Color::LightGray().Fade(0.3f));

        togglePauseButton.Draw(isSimulationPaused ? raylib::Color::Orange() : raylib::Color::DarkBlue());
        DrawText(isSimulationPaused ? "RESUME" : "PAUSE", togglePauseButton.x + 20, togglePauseButton.y + 8, 14, WHITE);
        
        toggleFullscreenButton.Draw(raylib::Color::DarkGray());
        DrawText("FULLSCR", toggleFullscreenButton.x + 15, toggleFullscreenButton.y + 8, 14, WHITE);
        
        toggleBounceDisplayButton.Draw(renderBounceStatistics ? raylib::Color::DarkGreen() : raylib::Color::Gray());
        DrawText("BOUNCES", toggleBounceDisplayButton.x + 10, toggleBounceDisplayButton.y + 8, 14, WHITE);

        const char* globalParameterLabels[4] = { "Gravity (m/s^2):", "Air Drag:", "Entity Friction:", "Border Friction:" };
        const char* globalParameterValues[4] = { inputGravity, inputAirDrag, inputSphereFriction, inputBoundaryFriction };
        for (int index = 0; index < 4; ++index) {
            DrawText(globalParameterLabels[index], dynamicSimulationWidth + 20, globalParameterBoxes[index].y + 5, 14, DARKGRAY);
            globalParameterBoxes[index].Draw((currentlyFocusedInputArea == 100 + index) ? raylib::Color::White() : raylib::Color::LightGray());
            globalParameterBoxes[index].DrawLines(raylib::Color::DarkGray());
            DrawText(globalParameterValues[index], globalParameterBoxes[index].x + 8, globalParameterBoxes[index].y + 5, 14, BLACK);
        }

        spawnTabArea.Draw(interfaceActiveTab == 0 ? raylib::Color::DarkGray() : raylib::Color::LightGray());
        DrawText("ADD SPHERE", spawnTabArea.x + 35, spawnTabArea.y + 6, 12, interfaceActiveTab == 0 ? WHITE : BLACK);

        entityListTabArea.Draw(interfaceActiveTab == 1 ? raylib::Color::DarkGray() : raylib::Color::LightGray());
        DrawText("OBJECT MENU", entityListTabArea.x + 35, entityListTabArea.y + 6, 12, interfaceActiveTab == 1 ? WHITE : BLACK);

        if (interfaceActiveTab == 0) {
            const char* spawnParameterLabels[9] = { "Pos X:", "Pos Y:", "Vel X:", "Vel Y:", "Acc X:", "Acc Y:", "Mass:", "Radius:", "Elasticity:" };
            const char* spawnParameterValues[9] = { inputPositionX, inputPositionY, inputVelocityX, inputVelocityY, inputAccelerationX, inputAccelerationY, inputMass, inputRadius, inputElasticity };
            for (int index = 0; index < 9; ++index) {
                raylib::Rectangle fieldRect(dynamicSimulationWidth + 210, 240 + index * 30, 120, 25);
                DrawText(spawnParameterLabels[index], dynamicSimulationWidth + 20, fieldRect.y + 5, 14, DARKGRAY);
                fieldRect.Draw((currentlyFocusedInputArea == 200 + index) ? raylib::Color::White() : raylib::Color::LightGray());
                fieldRect.DrawLines(raylib::Color::DarkGray());
                DrawText(spawnParameterValues[index], fieldRect.x + 8, fieldRect.y + 5, 14, BLACK);
            }
            raylib::Rectangle executeSpawnButton(dynamicSimulationWidth + 20, 520, 310, 30);
            executeSpawnButton.Draw(raylib::Color::Maroon());
            DrawText("ADD NEW SPHERE", executeSpawnButton.x + 95, executeSpawnButton.y + 8, 14, WHITE);
        } else {
            if (currentlySelectedEntityIndex >= 0 && currentlySelectedEntityIndex < (int)simulationEntities.size()) {
                raylib::Rectangle copyEntityButton(dynamicSimulationWidth + 20, 240, 150, 30);
                raylib::Rectangle deleteEntityButton(dynamicSimulationWidth + 180, 240, 150, 30);
                copyEntityButton.Draw(raylib::Color::DarkBlue());
                DrawText("COPY OBJ", copyEntityButton.x + 40, copyEntityButton.y + 8, 14, WHITE);
                deleteEntityButton.Draw(raylib::Color::Red());
                DrawText("DELETE OBJ", deleteEntityButton.x + 35, deleteEntityButton.y + 8, 14, WHITE);

                const char* editParameterLabels[9] = { "Pos X:", "Pos Y:", "Vel X:", "Vel Y:", "Acc X:", "Acc Y:", "Mass:", "Radius:", "Elasticity:" };
                const char* editParameterValues[9] = { inputPositionX, inputPositionY, inputVelocityX, inputVelocityY, inputAccelerationX, inputAccelerationY, inputMass, inputRadius, inputElasticity };
                for (int index = 0; index < 9; ++index) {
                    raylib::Rectangle fieldRect(dynamicSimulationWidth + 210, 290 + index * 30, 120, 25);
                    DrawText(editParameterLabels[index], dynamicSimulationWidth + 20, fieldRect.y + 5, 14, DARKGRAY);
                    fieldRect.Draw((currentlyFocusedInputArea == 300 + index) ? raylib::Color::White() : raylib::Color::LightGray());
                    fieldRect.DrawLines(raylib::Color::DarkGray());
                    if (currentlyFocusedInputArea == 300 + index) DrawText(editParameterValues[index], fieldRect.x + 8, fieldRect.y + 5, 14, BLACK);
                    else {
                        char parameterStringFormat[32];
                        if (index == 0) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].currentPosition.x);
                        if (index == 1) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].currentPosition.y);
                        if (index == 2) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].currentVelocity.x);
                        if (index == 3) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].currentVelocity.y);
                        if (index == 4) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].defaultAcceleration.x);
                        if (index == 5) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].defaultAcceleration.y);
                        if (index == 6) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].sphereMass);
                        if (index == 7) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].sphereRadius);
                        if (index == 8) sprintf(parameterStringFormat, "%.2f", simulationEntities[currentlySelectedEntityIndex].bounciness);
                        DrawText(parameterStringFormat, fieldRect.x + 8, fieldRect.y + 5, 14, BLACK);
                    }
                }
            } else {
                for (int viewIndex = 0; viewIndex < 10; viewIndex++) {
                    int entityDatabaseIndex = entityListScrollOffset + viewIndex;
                    if (entityDatabaseIndex >= (int)simulationEntities.size()) break;
                    raylib::Rectangle listItemRect(dynamicSimulationWidth + 20, 240 + viewIndex * 35, 310, 30);
                    listItemRect.Draw(raylib::Color::White());
                    listItemRect.DrawLines(raylib::Color::DarkGray());
                    DrawRectangle(listItemRect.x + 5, listItemRect.y + 5, 20, 20, simulationEntities[entityDatabaseIndex].sphereColor);
                    DrawText(TextFormat("Sphere #%d", entityDatabaseIndex), listItemRect.x + 35, listItemRect.y + 8, 14, DARKGRAY);
                }
            }
        }

        clearAllEntitiesButton.Draw(raylib::Color::Red());
        DrawText("CLEAR ALL SPHERES", clearAllEntitiesButton.x + 80, clearAllEntitiesButton.y + 10, 16, WHITE);

        DrawFPS(10, 10);
        if (renderBounceStatistics) DrawText(TextFormat("Total Bounces: %llu", physicsSimulation.totalCollisionCount), 10, 35, 20, DARKGRAY);

        applicationWindow.EndDrawing();
    }
    return 0;
}