#include <raylib.h>
#include "main.hpp"
#include <string>
#include <vector>

class CongratsText
{
private:
    std::vector<std::string> congratMassages = {
        "Happy Holidays!",
        "Season's Greetings!",
        "Warm Wishes for the Holidays!",
        "Joyful Winter Celebrations!",
        "Merry Christmas and Happy New Year!",
        "Wishing You a Wonderful Holiday Season!",
        "Celebrate the Magic of Winter!",
        "Cheers to a Festive Season!",
        "May Your Holidays Be Bright!",
        "Sending Holiday Cheer Your Way!"};
    std::string lastText = "";
    std::string newText = "";
    int ctr = 0;
    float speed = 0.05f; // seconds per char
    float lastTime = 0.0f;
    Color congratTextColor = Color{204, 36, 29, 255};
    bool wipeWrightFlag = false;
    bool isPausing = true;
    float lastPauseTime = 0.0f;
    float pauseDuration = 5.0f; // seconds

    void genNewText()
    {
        newText = congratMassages[GetRandomValue(0, congratMassages.size() - 1)];
    }

    void drawText()
    {
        float congratsFontSizeF = (float)congratFontSize;
        float congratsSpacing = 1.0f;
        Vector2 congratsTextSize = MeasureTextEx(winterFont, lastText.c_str(), congratsFontSizeF, congratsSpacing);
        Vector2 congratsTextPos = {(float)WINDOW_WIDTH / 2.0f - congratsTextSize.x / 2.0f, 500.0f};
        DrawTextEx(winterFont, lastText.c_str(), congratsTextPos, congratsFontSizeF, congratsSpacing, congratTextColor);
    }

public:
    CongratsText()
    {
        // Initialize with a random message
        newText = congratMassages[GetRandomValue(0, congratMassages.size() - 1)];
        lastText = newText;
    }
    void updateCongratsText()
    {
        if (speedUpLevel == 1) {
            pauseDuration = 2.0f; // shorter pause when speeding up
            speed = 0.02f; // faster speed when speeding up
        }
        else if (speedUpLevel >= 2) {
            pauseDuration = 0.5f; // very short pause when speeding up more
            speed = 0.005f; // very fast speed when speeding up more
        }
        else {
            pauseDuration = 5.0f; // normal pause duration
            speed = 0.05f; // normal speed
        }
        drawText();
        if (isPausing) {
            if (GetTime() - lastPauseTime < pauseDuration) {
                return;
            } else {
                isPausing = false;
            }
        }

        if (GetTime() - lastTime < speed)
            return;
        lastTime = GetTime();

        if (!wipeWrightFlag) {
            if (!lastText.empty()) {
                lastText.pop_back();
                drawText();
            } else {
                wipeWrightFlag = true;
                genNewText();
            }
        } else {
            lastText.push_back(newText[ctr]);
            ctr++;
            drawText();
            if (ctr >= newText.length()) {
                ctr = 0;
                wipeWrightFlag = false;
                isPausing = true;
                lastPauseTime = GetTime(); // Start pause after text is fully written
            }
        }
    }
};