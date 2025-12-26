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
