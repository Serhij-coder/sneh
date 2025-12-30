#ifndef MAIN_HPP
#define MAIN_HPP

#include <raylib.h>
#include <string>

bool isDebug = false;

// Fonts
Font debugFont;
Font winterFont;
Font winterFontOutline;

constexpr int congratFontSize = 96;

constexpr int flakesLayers = 4;

// Texturees
Texture2D background;
Texture2D SnowFlakeTexture;
Texture2D stackedSnowTexture;

struct Vector2D {
    float x;
    float y;
};

int flakeAmount = 2000;
int fallenFlakes = 0;
int fallenSnowHeight = 0;

int speedUpLevel = 0;

int WINDOW_WIDTH;
int WINDOW_HEIGHT;

Color colors[] = {
    Color{255, 255, 255, 255}, // pure white
    Color{235, 245, 255, 230}, // very light cool blue
    Color{245, 250, 255, 220}, // pale icy blue
    Color{240, 240, 255, 200}, // soft lavender-blue
    Color{250, 250, 250, 200}, // slightly off-white
    Color{230, 235, 240, 210}, // light gray-blue
};

#endif // MAIN_HPP