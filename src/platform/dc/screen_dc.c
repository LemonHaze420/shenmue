#include "platform/dc/screen_dc.h"
#include <string.h>


static void SetSpriteBlend(KMBLENDINGMODE source, KMBLENDINGMODE destination) {
    g_ninjaCurrentContext->RenderState = 0xc0;
    g_ninjaCurrentContext->SRCBlendingMode = source;
    g_ninjaCurrentContext->DSTBlendingMode = destination;
    kmProcessVertexRenderState(g_ninjaCurrentContext);
    kmSetVertexRenderState(g_ninjaCurrentContext);
}


void SubmitScreenTextureStrip(const float *vertices, int32_t texture, uint32_t flags, int32_t blendMode) {
    NJS_TEXTUREH_VTX packet[4];
    const KMBLENDINGMODE source = g_ninjaCurrentContext->SRCBlendingMode;
    const KMBLENDINGMODE destination = g_ninjaCurrentContext->DSTBlendingMode;
    if (flags & 0x800) {
        const uint32_t modes[4] = {8, 6, 8, 10};
        SetSpriteBlend((KMBLENDINGMODE)(modes[blendMode * 2]), (KMBLENDINGMODE)(modes[blendMode * 2 + 1]));
    }
    memcpy(packet, vertices, sizeof(packet));
    njDrawTextureH(packet, 4, texture, (flags & 0x400) != 0);
    if (flags & 0x800)
        SetSpriteBlend(source, destination);
}



