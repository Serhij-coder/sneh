#include <raylib.h>
#include "main.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "Debug.cpp"
#include "SnowFlake.cpp"
#include "CongratsText.cpp"
#include "FallenSnow.cpp"

int main()
{
    // Initialize window
    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "Sneh");
    SetTargetFPS(165);

    // Initialize audio
    InitAudioDevice();

    // Load fonts
    debugFont = LoadFontEx("./Motomangucode.ttf", 24, 0, 250);
    winterFont = LoadFontEx("./WinterPath.ttf", congratFontSize, 0, 250);
    winterFontOutline = LoadFontEx("./WinterPath.ttf", congratFontSize + 2, 0, 250);

    // Load textures
    background = LoadTexture("./bg.jpg");
    SnowFlakeTexture = LoadTexture("./flake.png");
    stackedSnowTexture = LoadTexture("./stackedSnow.png");

    // Load music
    Music bgMusic = LoadMusicStream("./music1.mp3");
    PlayMusicStream(bgMusic);
    SetMusicVolume(bgMusic, 1.0f);

    WINDOW_WIDTH = GetScreenWidth();
    WINDOW_HEIGHT = GetScreenHeight();

    // Initialize snowflakes
    std::vector<std::vector<SnowFlake>> flakes;
    for (int i = 0; i < flakesLayers; i++)
    {
        flakes.push_back(std::vector<SnowFlake>());
    }
    for (int i = 0; i < flakeAmount; i++)
    {
        SnowFlake flake = SnowFlake();
        flakes[flake.getLayer()].push_back(flake);
    }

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
    {        // Update music stream
        UpdateMusicStream(bgMusic);
        // Update
        for (int layer = 0; layer < flakes.size(); ++layer)
        {
            for (size_t j = 0; j < flakes[layer].size(); ++j)
            {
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
                SetMusicPitch(bgMusic, 10.0f);
            }
            else
            {
                deltaTime = GetFrameTime() * 5.0f;
                speedUpLevel = 1;
                SetMusicPitch(bgMusic, 5.0f);
            }
        }
        else
        {
            deltaTime = GetFrameTime();
            speedUpLevel = 0;
            SetMusicPitch(bgMusic, 1.0f);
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
        // DrawRectangleGradientV(0, 0, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT, bgColorGradientTop, bgColorGradientBottom);
        // Drow textured background
        float bgScale = (float)WINDOW_HEIGHT / (float)background.height;
        DrawTextureEx(background, {0, 0}, 0.0f, bgScale, WHITE);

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
    UnloadMusicStream(bgMusic);
    UnloadFont(debugFont);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
