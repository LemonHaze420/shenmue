#include "s1/texture_loader_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO || defined(SHENMUE_S1_SHC)
uint16_t ConvertLuminanceTexel1555(uint16_t pixel) {
    int16_t luminance;
    int16_t blue;
    int16_t green;
    int16_t red;
    luminance = ((int16_t)((pixel & 31) * 5 + (((((int16_t)pixel) & 0x7c00) >> 10) * 3 + ((((int16_t)pixel) & 0x3e0) >> 5) * 8))) >> 4;
    pixel = (pixel & 0x8000) | ((luminance << 10) + (luminance << 5) + luminance);
    green = (((int16_t)pixel) >> 5) & 31;
    red = (((int16_t)pixel) >> 10) & 31;
    blue = (pixel & 31) + ((int16_t)g_skyLuminanceLow) * 2;
    if (blue > 31)
        blue = 31;
    if (blue < 0)
        blue = 0;
    green += ((int16_t)g_skyLuminanceMiddle) * 2;
    if (green > 31)
        green = 31;
    if (green < 0)
        green = 0;
    red += ((int16_t)g_skyLuminanceHigh) * 2;
    if (red > 31)
        red = 31;
    if (red < 0)
        red = 0;
    return (pixel & 0x8000) | ((red << 10) & 0x7c00) + ((green << 5) & 0x3e0) + (blue & 31);
}

uint16_t ConvertLuminanceTexel565(uint16_t pixel) {
    int16_t luminance;
    int16_t blue;
    int16_t green;
    int16_t red;
    luminance = ((int16_t)((pixel & 31) * 5 + (((((int16_t)pixel) & 0xf800) >> 11) * 3 + ((((int16_t)pixel) & 0x7e0) >> 6) * 8))) >> 4;
    pixel = (luminance << 11) + (luminance << 6) + luminance;
    green = (((int16_t)pixel) >> 5) & 63;
    red = (((int16_t)pixel) >> 11) & 31;
    blue = (pixel & 31) + ((int16_t)g_skyLuminanceLow) * 2;
    if (blue > 31)
        blue = 31;
    if (blue < 0)
        blue = 0;
    green += ((int16_t)g_skyLuminanceMiddle) * 4;
    if (green > 63)
        green = 63;
    if (green < 0)
        green = 0;
    red += ((int16_t)g_skyLuminanceHigh) * 2;
    if (red > 31)
        red = 31;
    if (red < 0)
        red = 0;
    return ((red << 11) & 0xf800) + ((green << 5) & 0x7e0) + (blue & 31);
}

uint16_t ConvertLuminanceTexel4444(uint16_t pixel) {
    int16_t luminance;
    int16_t blue;
    int16_t green;
    int16_t red;
    luminance = ((int16_t)((pixel & 15) * 5 + (((((int16_t)pixel) & 0xf00) >> 8) * 3 + ((((int16_t)pixel) & 0xf0) >> 4) * 8))) >> 4;
    pixel = (pixel & 0xf000) | ((luminance << 8) + (luminance << 4) + luminance);
    green = (((int16_t)pixel) >> 4) & 15;
    red = (((int16_t)pixel) >> 8) & 15;
    blue = (pixel & 15) + ((int16_t)g_skyLuminanceLow);
    if (blue > 15)
        blue = 15;
    if (blue < 0)
        blue = 0;
    green += ((int16_t)g_skyLuminanceMiddle);
    if (green > 15)
        green = 15;
    if (green < 0)
        green = 0;
    red += ((int16_t)g_skyLuminanceHigh);
    if (red > 15)
        red = 15;
    if (red < 0)
        red = 0;
    return (pixel & 0xf000) | ((red << 8) & 0xf00) + ((green << 4) & 0xf0) + (blue & 15);
}

uint16_t ConvertLuminanceTexel(uint16_t pixel, uint8_t format) {
#if defined(SHENMUE_S1_SHC)
    uint16_t result = format;
#else
    uint16_t result;
#endif
    switch (format) {
    case 0:
        result = ConvertLuminanceTexel1555(pixel);
        break;
    case 1:
        result = ConvertLuminanceTexel565(pixel);
        break;
    case 2:
        result = ConvertLuminanceTexel4444(pixel);
        break;
    }
    return result;
}
#else
uint16_t ConvertLuminanceTexel(uint16_t pixel, uint8_t format) {
    int32_t bits;
    int32_t mask;
    int32_t greenMask;
    int32_t blue;
    int32_t red;
    uint16_t alpha;
    uint16_t luminance;
    int32_t greenBits;
    int32_t redShift;
    int32_t green;
    if (format == 0) {
        alpha = pixel & 0x8000U;
        luminance = ((uint16_t)(1057U * ((5U * (pixel & 31U) + 3U * ((pixel >> 10) & 31U) + 8U * ((pixel >> 5) & 31U)) >> 4)));
        greenBits = 5;
        redShift = 10;
    } else if (format == 1) {
        alpha = 0;
        luminance = ((uint16_t)(2113U * ((5U * (pixel & 31U) + 3U * ((pixel >> 11) & 31U) + 8U * ((pixel >> 6) & 31U)) >> 4)));
        greenBits = 6;
        redShift = 11;
    } else {
        alpha = pixel & 0xf000U;
        luminance = ((uint16_t)(273U * ((5U * (pixel & 15U) + 3U * ((pixel >> 8) & 15U) + 8U * ((pixel >> 4) & 15U)) >> 4)));
        greenBits = 4;
        redShift = 8;
    }
    bits = format == 2 ? 4 : 5;
    mask = (1 << bits) - 1;
    greenMask = (1 << greenBits) - 1;
    blue = ((int16_t)((luminance & mask) + (1 << (bits - 4)) * ((int16_t)(g_skyLuminanceLow))));
    green = ((int16_t)(((luminance >> bits) & greenMask) + (1 << (greenBits - 4)) * ((int16_t)(g_skyLuminanceMiddle))));
    red = ((int16_t)(((luminance >> redShift) & mask) + (1 << (bits - 4)) * ((int16_t)(g_skyLuminanceHigh))));
    if (blue > mask)
        blue = mask;
    if (blue < 0)
        blue = 0;
    if (green > greenMask)
        green = greenMask;
    if (green < 0)
        green = 0;
    if (red > mask)
        red = mask;
    if (red < 0)
        red = 0;
    return ((uint16_t)(alpha | (red << redShift) | (green << bits) | blue));
}
#endif

void SCRL_SetLuminanceEnabled(uint32_t enabled) {
    g_skyLuminanceEnabled = enabled;
}

#if SHENMUE_IS_S1

uint32_t SCRL_GetLuminanceEnabled() {
    return g_skyLuminanceEnabled;
}
#endif

void SCRL_InitializeMapLuminance(void *chunk, uint32_t entry) {
    if (chunk) {
        const int32_t *cursor = ((const int32_t *)(chunk)) + 2;
        if (*cursor == -1) {
            g_skyLuminanceEnabled = 1;
            return;
        }
        do {
            if (((uint32_t)(*cursor)) == entry) {
                g_skyLuminanceEnabled = 1;
                return;
            }
        } while (*++cursor != -1);
    }
    g_skyLuminanceEnabled = 0;
}

void SCRL_SetLuminanceChannels(uint16_t high, uint16_t middle, uint16_t low) {
    g_skyLuminanceHigh = high;
    g_skyLuminanceMiddle = middle;
    g_skyLuminanceLow = low;
}

#if defined(SHENMUE_S1_SHC)
void SCRL_GetLuminanceChannels(uint16_t *channels) {
    channels[0] = g_skyLuminanceHigh;
    channels[1] = g_skyLuminanceMiddle;
    channels[2] = g_skyLuminanceLow;
}
#endif

#endif
