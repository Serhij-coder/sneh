#include <raylib.h>
#include "main.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "Debug.cpp"
#include "SnowFlake.cpp"

int main()
{
    // Initialize window

    InitWindow(0, 0, "Sneh");
    SetTargetFPS(165);
    WaitTime(2);
    ToggleFullscreen();

    coolFont = LoadFontEx("./Motomangucode.ttf", 24, 0, 250);

    WINDOW_WIDTH = GetScreenWidth();
    WINDOW_HEIGHT = GetScreenHeight();

    // Initialize snowflakes
    SnowFlake flakes[flakeAmount];
    for (int i = 0; i < flakeAmount; ++i)
    {
        flakes[i] = SnowFlake();
    }

    // Initialize background
    Color bgColorGradientTop = Color{64, 135, 177, 255};
    Color bgColorGradientBottom = Color{183, 209, 226, 255};

    // Initialize ground
    Color groundColor = Color{11, 102, 35, 255};

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
        for (int i = 0; i < flakeAmount; ++i)
        {
            flakes[i].update();
        }

        // Handle debug toggle
        if (IsKeyPressed(KEY_F3))
        {
            isDebug = !isDebug;
        }

        // Quit
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE))
        {
            break;
        }

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        // Draw gradient background
        DrawRectangleGradientV(0, 0, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT, bgColorGradientTop, bgColorGradientBottom);

        // Draw snowflakes
        for (int i = 0; i < flakeAmount; ++i)
        {
            flakes[i].draw();
        }

         // Draw ground
        // DrawRectangle(0, WINDOW_HEIGHT - 50, WINDOW_WIDTH, 50, groundColor);

        // Draw debug info
        if (isDebug)
        {
            DrawDebugInfo();
        }
        
        
        EndDrawing();
    }

    // Cleanup
    UnloadFont(coolFont);
    CloseWindow();
    return 0;
}
