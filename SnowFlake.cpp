#include <raylib.h>

#include "main.hpp"

class SnowFlake
{
private:
    float size;
    Vector2D position;
    float speed;
    Color color;
    float angel;

public:
    SnowFlake()
    {
        size = GetRandomValue(1, 3);
        position = {static_cast<float>(GetRandomValue(0, GetScreenWidth())), -1.0f * static_cast<float>(GetRandomValue(0, GetScreenHeight()))};
        float speedFlt;
        int speedInt = GetRandomValue(0, 1000);
        if (speedInt <= 200)
            speedFlt = 0.2f;
        else
            speedFlt = static_cast<float>(speedInt) / 700.0f;
        speed = speedFlt;
        color = colors[GetRandomValue(0, sizeof(colors) / sizeof(colors[0]) - 1)];
        angel = static_cast<float>(GetRandomValue(0, 360));
    }

    void update()
    {
        position.y += speed;
        // Wrap around screen
        if (position.y > GetScreenHeight())
        {
            position.y = -10.0f;
            position.x = static_cast<float>(GetRandomValue(0, GetScreenWidth())) + GetRandomValue(-20, 20);
        }
    }

    void draw()
    {
        DrawCircle((int)position.x, (int)position.y, size, color);
    }
};
