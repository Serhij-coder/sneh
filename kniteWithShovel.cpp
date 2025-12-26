#include <raylib.h>

#include "main.hpp"

class kniteWithShovel
{
private:
    Texture2D kniteWithShowel[2] = {LoadTexture("./shovelknight_attack_down04.png"), LoadTexture("./shovelknight_attack_down07.png")};
    float animationSpeed = 0.5f;

    Vector2D position;

public:
    kniteWithShovel()
    {
        position = {500.0f, 500.0f};
    }

    void draw(float time)
    {
        int frame = static_cast<int>(time / animationSpeed) % 2;
        DrawTextureEx(kniteWithShowel[frame], (Vector2){position.x, position.y}, 0.0f, 3.0f, WHITE);
    }
};