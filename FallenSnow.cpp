#include <raylib.h>
#include "main.hpp"

class FallenSnow
{
private:
    int height;
    bool isContinue = true;

    void draw()
    {
        // DrawRectangle(0, WINDOW_HEIGHT - height, (int)WINDOW_WIDTH, height, WHITE);
        float snowScale = (float)WINDOW_WIDTH / (float)stackedSnowTexture.width;
        DrawTextureEx(stackedSnowTexture, {0, (float)(WINDOW_HEIGHT - height)}, 0.0f, snowScale, WHITE);
    }
    void flush()
    {
        fallenFlakes = 0;
    }

public:
    FallenSnow()
    {
        height = 0;
    }

    void update()
    {
        if (!isContinue)
        {
            flush();
            draw();
            return;
        }

        height = fallenFlakes / 200;

        if (height > WINDOW_HEIGHT * 0.15f)
        {
            isContinue = false;
        }

        draw();
    }
};
