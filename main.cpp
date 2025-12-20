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
    WaitTime(1); // Allow time for window to initialize properly
    ToggleFullscreen();

    LoadFont("Motomangucode.ttf");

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

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);
        // Draw gradient background
        DrawRectangleGradientV(0, 0, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT, bgColorGradientTop, bgColorGradientBottom);
        for (int i = 0; i < flakeAmount; ++i)
        {
            flakes[i].draw();
        }

        // Draw debug info
        if (isDebug)
        {
            DrawDebugInfo();
        }
        
        
        EndDrawing();
    }

    // Cleanup
    CloseWindow();
    return 0;
}
