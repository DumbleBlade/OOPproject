// Contributor: Taylor P. - Text field processing utility
#include <cstring>
#include <raylib-cpp.hpp>

void ProcessUserTextEntry(int activeInputArea, int targetInputArea, char* targetStringBuffer, size_t maximumLength) {
    if (activeInputArea == targetInputArea) {
        int pressedKey = GetCharPressed();
        while (pressedKey > 0) {
            size_t currentLength = strlen(targetStringBuffer);
            if (((pressedKey >= '0' && pressedKey <= '9') || pressedKey == '.' || pressedKey == '-') && currentLength < maximumLength) {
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