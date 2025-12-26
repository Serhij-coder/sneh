#include <raylib.h>

#include "main.hpp"

class SnowFlake
{
private:
    float size;
    Vector2D position;
    float speed;
    Color color;
    int layer;
    int parallaxOffset = 0;

    void parallaxMove(float deltaTime)
    {
        // Set parallax strength based on layer (background layers move less)
        float parallaxStrength = 0.0f;
        if (layer == 0)
        {
            parallaxStrength = 0.02f;
        }
        else if (layer == 1)
        {
            parallaxStrength = 0.04f;
        }
        else if (layer == 2)
        {
            parallaxStrength = 0.06f;
        }
        else if (layer == 3)
        {
            parallaxStrength = 0.08f;
        }

        // Calculate mouse offset from screen center
        float mouseOffsetX = GetMouseX() - (WINDOW_WIDTH / 2.0f);
        
        // Apply parallax effect (further layers move more with mouse)
        position.x += mouseOffsetX * parallaxStrength * deltaTime;
    }

public:
    SnowFlake()
    {
        size = GetRandomValue(1, 3);
        position = {static_cast<float>(GetRandomValue(0, GetScreenWidth())), -1.0f * static_cast<float>(GetRandomValue(0, GetScreenHeight()))};
        speed = static_cast<float>(GetRandomValue(50, 250)); // Speed
        color = colors[GetRandomValue(0, sizeof(colors) / sizeof(colors[0]) - 1)];
        layer = GetRandomValue(0, flakesLayers - 1); // Text between layers and mabe parallax effect
    }

    void update(float deltaTime)
    {
        position.y += speed * deltaTime;
        // Wrap around screen
        if (position.y > GetScreenHeight())
        {
            position.y = -10.0f;
            position.x = static_cast<float>(GetRandomValue(0, GetScreenWidth())) + GetRandomValue(-20, 20);
            fallenFlakes++;
        }
        parallaxMove(deltaTime);
    }

    void draw()
    {
        DrawCircle((int)position.x, (int)position.y, size, color);
    }

    int getLayer()
    {
        return layer;
    }
};
