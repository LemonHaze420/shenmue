#include "kamui.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define CLAMP_COLOR(value) ((value) >= 0 ? ((value) > 255 ? 255 : (value)) : 0)

typedef struct {
    KMINT32 red, green, blue, alpha;
} KMDITHERERROR;

// @verified - d
KMBYTE kmuQuantize3Bit(KMBYTE color) {
    KMBYTE level = (signed char)color >= 0 ? 3 : 4;
    if (color < 112) level = (color + 16) >> 5;
    if (color > 143) level = (color - 15) >> 5;
    return level;
}

// @verified - d
KMINT32 kmuGetError6Bit(KMINT32 color) {
    return color - ((color & 0xfc) | 2);
}

// @verified - d
KMINT32 kmuGetError5Bit(KMINT32 color) {
    return color - ((color & 0xf8) | 4);
}

// @verified - d
KMINT32 kmuGetError4Bit(KMINT32 color) {
    KMDWORD high = color & 0xf0;
    KMDWORD low = ((color >> 4) & 8) | 4;
    return color - (high | low);
}

// @verified - d
KMINT32 kmuGetError3Bit(KMINT32 color) {
    KMDWORD level = kmuQuantize3Bit(color) << 5;
    KMINT32 error;
    if (level & 0x80) {
        error = color - 31;
        error -= level;
        return error;
    }
    error = color;
    error -= level;
    return error;
}

// @verified - d
KMINT32 kmuGetError2Bit(KMINT32 color) {
    KMDWORD level = ((KMBYTE)(kmuQuantize3Bit(color) >> 1) << 8) >> 2;
    KMINT32 error;
    if (level & 0x80) {
        error = color - 63;
        error -= level;
        return error;
    }
    return color - level;
}

// @verified - d
void kmuDiffuseError(KMBYTE *image, KMDWORD width, KMDWORD height, KMDWORD format) {
    KMDITHERERROR right, down, line[1024];
    KMDITHERERROR *next;
    KMINT32 red, green, blue, alpha, error;
    KMDWORD x, y;
    KMBYTE *pixel;
    if (width == 1 || height == 1) return;
    next = line;
    for (x = width; x; --x) {
        next->red = 0;
        next->green = 0;
        next->blue = 0;
        next->alpha = 0;
        ++next;
    }
    right.red = 0;
    right.green = 0;
    right.blue = 0;
    right.alpha = 0;
    down.red = 0;
    down.green = 0;
    down.blue = 0;
    down.alpha = 0;
    pixel = image;
    for (y = height; y; --y) {
        next = line;
        for (x = width; x; --x) {
            red = pixel[3] + next->red + right.red;
            green = pixel[2] + next->green + right.green;
            blue = pixel[1] + next->blue + right.blue;
            alpha = pixel[0];
            red = CLAMP_COLOR(red);
            green = CLAMP_COLOR(green);
            blue = CLAMP_COLOR(blue);
            alpha = CLAMP_COLOR(alpha);
            pixel[3] = red;
            pixel[2] = green;
            pixel[1] = blue;
            pixel[0] = alpha;
            if (format == 0x08000000) {
                red = kmuGetError5Bit(red);
                green = kmuGetError6Bit(green);
                blue = kmuGetError5Bit(blue);
                alpha = 0;
            } else if (format == 0x10000000) {
                red = kmuGetError4Bit(red);
                green = kmuGetError4Bit(green);
                blue = kmuGetError4Bit(blue);
                alpha = kmuGetError4Bit(alpha);
            } else if (format == 0) {
                red = kmuGetError5Bit(red);
                green = kmuGetError5Bit(green);
                blue = kmuGetError5Bit(blue);
            }
            error = (red * 3 + 4) >> 3;
            right.red = error;
            next->red = down.red + error;
            down.red = red - (error << 1);
            error = (green * 3 + 4) >> 3;
            right.green = error;
            next->green = down.green + error;
            down.green = green - (error << 1);
            error = (blue * 3 + 4) >> 3;
            right.blue = error;
            next->blue = down.blue + error;
            down.blue = blue - (error << 1);
            error = (blue * 3 + 4) >> 3;
            right.alpha = error;
            next->alpha = down.alpha + error;
            down.alpha = alpha - (error << 1);
            pixel += 4;
            ++next;
        }
    }
}

// @verified - d
void kmuTwiddleTexture(KMWORD *output, KMBYTE *input, KMDWORD width, KMDWORD format) {
    KMBYTE *pixel;
    KMDWORD kind = format;
    KMBYTE *row = input;
    KMDWORD x, y, u, v = 0;
    KMDWORD color;
    for (y = width; y; --y) {
        u = 0;
        pixel = row;
        for (x = width; x; --x) {
            if (kind == 0x08000000) {
                color = (pixel[3] & 0xf8) << 8;
                color |= (pixel[2] & 0xfc) << 3;
                color |= pixel[1] >> 3;
            } else if (kind == 0x10000000) {
                color = (pixel[0] & 0xf0) << 8;
                color |= (pixel[3] >> 4) << 8;
                color |= pixel[2] & 0xf0;
                color |= pixel[1] >> 4;
            } else if (kind == 0) {
                color = (pixel[0] & 0x80) << 8;
                color |= ((pixel[3] & 0xf8) << 8) >> 1;
                color |= (pixel[2] & 0xf8) << 2;
                color |= pixel[1] >> 3;
            }
            output[u | v] = color;
            pixel += 4;
            u = (u + 0x55555556) & 0xaaaaaaaa;
        }
        row += width * 4;
        v = (v + 0xaaaaaaab) & 0x55555555;
    }
}

#endif
