#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern int kmSetFogTableColor(unsigned colour);
extern int kmSetFogVertexColor(unsigned colour);
extern int kmSetFogDensity(unsigned density);
extern int kmSetFogTable(float *table);

typedef union {
    unsigned word;
    struct {
        unsigned blue : 8;
        unsigned green : 8;
        unsigned red : 8;
        unsigned alpha : 8;
    } channels;
} FogColour;

typedef union {
    float density;
    int word;
} FogDensity;

static __inline__ unsigned fogColour(unsigned colour) {
    FogColour result;
    const int red = (int)colour >> 16;
    result.channels.alpha = colour >> 24;
    result.channels.red = red;
    result.channels.green = colour >> 8;
    result.channels.blue = colour;
    return result.word;
}

void njSetFogTable(float *table);

// @verified - d
void njClearFogTable(void) {
    float table[128];
    int index;
    for (index = 0; index < 128; ++index)
        table[index] = 0.0f;
    njSetFogTable(table);
}

// @verified - d
void njSetFogColor(unsigned colour) {
    kmSetFogTableColor(fogColour(colour));
}

// @verified - d
void njSetFogVertexColor(unsigned colour) {
    kmSetFogVertexColor(fogColour(colour));
}

// @verified - d
void njSetFogDensity(unsigned density) {
    kmSetFogDensity(density);
}

// @verified - d
void njSetFogTable(float *table) {
    kmSetFogTable(table);
}

// @verified - d
unsigned njSetFogDensityF(float density) {
    FogDensity value;
    int exponent, mantissa;

    value.density = density;
    exponent = value.word >> 23;
    exponent -= 127;
    mantissa = (value.word >> 16) | 128;
    mantissa &= 255;
    if (exponent < 0) {
        mantissa >>= -exponent;
        exponent = 0;
    }
    exponent = (unsigned char)exponent;
    value.word = mantissa << 8;
    value.word |= exponent;
    kmSetFogDensity(value.word);
    return value.word;
}

#endif
