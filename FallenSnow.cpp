#include <raylib.h>
#include "main.hpp"

class FallenSnow
{
private:
    int height;

    void draw()
    {
        DrawRectangle(0, WINDOW_HEIGHT - height, (int)WINDOW_WIDTH, height, WHITE);
    }
    void flush()
    {
        fallenFlakes = 0;
        height = 0;
    }

public:
    FallenSnow()
    {
        height = 0;
    }

    void update()
    {
        height = fallenFlakes / 200;

        if (height > WINDOW_HEIGHT * 0.4)
        {
            flush();
        }

        draw();
    }
};
