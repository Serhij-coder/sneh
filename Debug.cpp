#include <raylib.h>
#include <string>
#include <vector>

#include "main.hpp"

// Debug info
void DrawDebugInfo()
{
    // Settings
    static int fontSize = 24;
    static int padding = 10;
    static int lineSpacing = 5;

    // Prepare debug info
    static std::vector<std::string> massages;
    massages.push_back("FPS: " + std::to_string(GetFPS()));
    massages.push_back("Window Size: " + std::to_string(WINDOW_WIDTH) + "x" + std::to_string(WINDOW_HEIGHT));
    massages.push_back("Flakes amount: " + std::to_string(flakeAmount));
    massages.push_back("Fallen flakes: " + std::to_string(fallenFlakes));
    massages.push_back("Fallen snow height: " + std::to_string(fallenSnowHeight));
    massages.push_back("Speed up level: " + std::to_string(speedUpLevel));
    massages.push_back("Mouse Position: " + std::to_string(GetMouseX()) + "," + std::to_string(GetMouseY()));
    // Background size definition
    static int bgWidth = 0;
    static int bgHeight = 0;

    static int longestString = 0;
    for (int i = 0; i < massages.size(); i++)
    {
        if (massages[i].length() > longestString)
        {
            longestString = massages[i].length();
        }
    }

    // Background size initialization
    bgWidth = padding + (longestString * fontSize) + padding;
    bgHeight = padding + (massages.size() * (fontSize + lineSpacing * 2)) + padding;

    // Draw debug info
    DrawRectangle(5, 5, bgWidth, bgHeight, Color{0, 0, 0, 150}); // semi-transparent background
    for (int i = 0; i < massages.size(); i++)
    {
        if (i == 0)
            DrawTextEx(debugFont, massages[i].c_str(), (Vector2){5 + padding, 5 + padding}, fontSize, 1, RAYWHITE);
        else
            DrawTextEx(debugFont, massages[i].c_str(), (Vector2){5 + padding, 5 + padding + (i * (fontSize + lineSpacing * 2))}, fontSize, 1, RAYWHITE);
    }
    massages.clear();
}