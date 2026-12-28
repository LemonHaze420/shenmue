#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct TitleSaveSprite {
    signed char sheet, rectangle;
    Vector3 position;
} TitleSaveSprite;

void DrawTitleSaveElement(const TitleSaveSprite *sprite);

static const short titleSaveDigitDivisors[4] = {1000, 100, 10, 1};

void DrawTitleSaveDigits(long value, long digits, long leading, float x, float y) {
    TitleSaveSprite sprite = {1, 0, {96.0f, 0.0f, -1.5999999046325684f}};
    Vector3 *position = &sprite.position;
    long i, draw;
    position->y = y;
    position->x = x;
    draw = leading;
    for (i = 4 - digits; i < 4; ++i) {
        sprite.rectangle = value / titleSaveDigitDivisors[i];
        value %= titleSaveDigitDivisors[i];
        if (sprite.rectangle > 0)
            draw = 1;
        if (draw || i == 3)
            DrawTitleSaveElement(&sprite);
        position->x += 16.0f;
    }
}

void DrawTitleSaveDate(long x, long y, const unsigned char *date) {
    TitleSaveSprite sprite = {1, 0, {96.0f, 0.0f, -1.5999999046325684f}};
    Vector3 *position = &sprite.position;
    TitleSaveSprite *item = &sprite;
    long year;
    position->y = (float)y;
    position->x = (float)(x - 40);
    item->rectangle = date[2] + 16;
    DrawTitleSaveElement(item);
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    if (item->rectangle != 21)
#endif
    {
        position->x = (float)(x - 10);
        item->rectangle = 10;
        DrawTitleSaveElement(item);
    }
    DrawTitleSaveDigits(date[3], 2, 0, (float)(x + 2), (float)y);
    position->x = (float)(x + 32);
    item->rectangle = 11;
    DrawTitleSaveElement(item);
    year = *(const unsigned short *)date;
    if (year < 100)
        year += 1900;
    DrawTitleSaveDigits(year, 4, 0, (float)(x + 44), (float)y);
    DrawTitleSaveDigits(date[4], 2, 1, (float)(x + 118), (float)y);
    position->x = (float)(x + 146);
    item->rectangle = 12;
    DrawTitleSaveElement(item);
    DrawTitleSaveDigits(date[5], 2, 1, (float)(x + 160), (float)y);
}

#endif
