#include <raylib.h>
#include "main.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "Debug.cpp"
#include "SnowFlake.cpp"
#include "kniteWithShovel.cpp"
#include "CongratsText.cpp"
#include "FallenSnow.cpp"

int main()
{
    // Initialize window

    InitWindow(0, 0, "Sneh");
    SetTargetFPS(165);
    //WaitTime(2);
    ToggleFullscreen();

    // Load fonts
    debugFont = LoadFontEx("./Motomangucode.ttf", 24, 0, 250);
    winterFont = LoadFontEx("./WinterPath.ttf", congratFontSize, 0, 250);
    winterFontOutline = LoadFontEx("./WinterPath.ttf", congratFontSize+2, 0, 250);

    WINDOW_WIDTH = GetScreenWidth();
    WINDOW_HEIGHT = GetScreenHeight();

    // Initialize snowflakes
    std::vector<std::vector<SnowFlake>> flakes;
    for (int i = 0; i < flakesLayers; i++){
        flakes.push_back(std::vector<SnowFlake>());
    }
    for (int i = 0; i < flakeAmount; i++)
    {
        SnowFlake flake = SnowFlake();
        flakes[flake.getLayer()].push_back(flake);
    }

    // Init knite
    kniteWithShovel knite;

    // Init congrats text
    CongratsText congratsText;

    // Init fallen snow
    FallenSnow fallenSnow;

    float deltaTime = GetFrameTime();

    // Initialize background
    Color bgColorGradientTop = Color{64, 135, 177, 255};
    Color bgColorGradientBottom = Color{183, 209, 226, 255};

    // Initialize ground
    Color groundColor = Color{11, 102, 35, 255};

    // Main game loop
    while (!WindowShouldClose())
    {
        // Update
            for (int layer = 0; layer < flakes.size(); ++layer) {
                for (size_t j = 0; j < flakes[layer].size(); ++j) {
                    flakes[layer][j].update(deltaTime);
                }
            }

        // Handle debug toggle
        if (IsKeyPressed(KEY_F3))
        {
            isDebug = !isDebug;
        }

        // Speed up time
        if (IsKeyDown(KEY_SPACE))
        {
            if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT))
            {
                deltaTime = GetFrameTime() * 10.0f;
                speedUpLevel = 2;
            }
            else
            {
                deltaTime = GetFrameTime() * 5.0f;
                speedUpLevel = 1;
            }
        }
        else
        {
            deltaTime = GetFrameTime();
            speedUpLevel = 0;
        }

        // Quit
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE))
        {
            break;
        }

        // Adjust flakes amount
        // TODO: fix this part
        // if (IsKeyDown(KEY_UP))
        // {
        //     int modifier = (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) ? 50 : 10;
        //     flakeAmount += modifier;
        //     flakes.resize(flakeAmount);
        //     for (int i = flakeAmount - modifier; i < flakeAmount; i++)
        //     {
        //         flakes[i] = SnowFlake();
        //     }
        // }
        // if (IsKeyDown(KEY_DOWN))
        // {
        //     int modifier = (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) ? 50 : 10;
        //     if (flakeAmount > modifier)
        //     {
        //         flakeAmount -= modifier;
        //         flakes.resize(flakeAmount);
        //     }
        // }

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        // Draw gradient background
        DrawRectangleGradientV(0, 0, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT, bgColorGradientTop, bgColorGradientBottom);

        // Draw bg snowflakes
        for (int i = 0; i < flakes[0].size(); i++)
        {
            flakes[0][i].draw();
        }
         for (int i = 0; i < flakes[1].size(); i++)
        {
            flakes[1][i].draw();
        }

        // Draw congratulations text
        congratsText.updateCongratsText();

        // Draw knite with shovel
        // knite.draw(GetTime());

        // Draw fg snowflakes
        for (int i = 0; i < flakes[2].size(); i++)
        {
            flakes[2][i].draw();
        }
         for (int i = 0; i < flakes[3].size(); i++)
        {
            flakes[3][i].draw();
        }

        // Draw fallen snow
        fallenSnow.update();

        // Draw debug info
        if (isDebug)
        {
            DrawDebugInfo();
        }

        EndDrawing();
    }

    // Cleanup
    UnloadFont(debugFont);
    CloseWindow();
    return 0;
}
