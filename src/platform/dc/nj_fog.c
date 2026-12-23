#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

extern float floorf(float value);
extern int kmSetFogTableColor(unsigned colour);
extern int kmSetFogVertexColor(unsigned colour);
extern int kmSetFogDensity(unsigned density);
extern int kmSetFogTable(float *table);

float ceilf(float value) {
    return -floorf(-value);
}

typedef union {
    unsigned word;
    struct {
        unsigned blue : 8;
        unsigned green : 8;
        unsigned red : 8;
        unsigned alpha : 8;
    } channels;
} FogColour;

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

void njClearFogTable(void) {
    float table[128];
    int index;
    for (index = 0; index < 128; ++index)
        table[index] = 0.0f;
    njSetFogTable(table);
}

void njSetFogColor(unsigned colour) {
    kmSetFogTableColor(fogColour(colour));
}

void njSetFogVertexColor(unsigned colour) {
    kmSetFogVertexColor(fogColour(colour));
}

void njSetFogDensity(unsigned density) {
    kmSetFogDensity(density);
}

void njSetFogTable(float *table) {
    kmSetFogTable(table);
}

#endif
