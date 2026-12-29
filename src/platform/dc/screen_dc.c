#include "platform/dc/screen_dc.h"

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "common/math_dc.h"
#include "s1/texture_retail_dc.h"

extern KMVERTEXBUFFDESC _nj_vertex_buffer_;
int32_t kmStartVertexStrip(KMVERTEXBUFFDESC *buffer);
int32_t kmSetVertex(KMVERTEXBUFFDESC *buffer, const void *vertices, int32_t type, int32_t bytes);

#pragma inline(SubmitScreenPolygon)
static void SubmitScreenPolygon(int32_t count, const NJS_POLYGON_VTX *vertices, int32_t mode, KMVERTEXTYPE type) {
    int32_t i;
    KMVERTEX0 packet;
    SetScreenStripMode(mode);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    for (i = 0; i < count - 1; ++i, ++vertices) {
        packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        packet.fX = vertices->x;
        packet.fY = vertices->y;
        packet.u.fZ = vertices->z;
        packet.uBaseRGB.dwPacked = vertices->col;
        kmSetVertex(&_nj_vertex_buffer_, &packet, type, sizeof(packet));
    }
    packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    packet.fX = vertices->x;
    packet.fY = vertices->y;
    packet.u.fZ = vertices->z;
    packet.uBaseRGB.dwPacked = vertices->col;
    kmSetVertex(&_nj_vertex_buffer_, &packet, type, sizeof(packet));
}

void DrawOpaqueScreenPolygon(int32_t count, const NJS_POLYGON_VTX *vertices) {
    SubmitScreenPolygon(count, vertices, kStripPackedColour, KM_VERTEXTYPE_00);
}

void DrawTranslucentScreenPolygon(int32_t count, const NJS_POLYGON_VTX *vertices) {

    SubmitScreenPolygon(count, vertices, kStripPackedColour | kStripTranslucent | kStripAlpha, KM_VERTEXTYPE_01);
}

#pragma inline(SubmitScreenTexture)
static void SubmitScreenTexture(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture, int32_t mode, bool offset) {
    int32_t remaining;
    KMVERTEX3 packet;
    g_ninjaCurrentContext->pTextureSurfaceDesc = &g_textureCellStorage[texture].surface;
    SetScreenStripMode(mode);
    kmSetVertexRenderState(g_ninjaCurrentContext);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    packet.uOffsetRGB.dwPacked = 0;
    remaining = count;
    --remaining;
    if (remaining) {
        do {
            packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
            packet.fX = vertices->x;
            packet.fY = vertices->y;
            packet.u.fZ = vertices->z;
            packet.fU = vertices->u;
            packet.fV = vertices->v;
            packet.uBaseRGB.dwPacked = vertices->bcol;
            if (offset)
                packet.uOffsetRGB.dwPacked = vertices->ocol;
            kmSetVertex(&_nj_vertex_buffer_, &packet, KM_VERTEXTYPE_03, sizeof(packet));
            ++vertices;
        } while (--remaining);
    }
    packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    packet.fX = vertices->x;
    packet.fY = vertices->y;
    packet.u.fZ = vertices->z;
    packet.fU = vertices->u;
    packet.fV = vertices->v;
    packet.uBaseRGB.dwPacked = vertices->bcol;
    if (offset)
        packet.uOffsetRGB.dwPacked = vertices->ocol;
    kmSetVertex(&_nj_vertex_buffer_, &packet, KM_VERTEXTYPE_03, sizeof(packet));
}

void DrawOpaqueTextureStrip(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture) {
    SubmitScreenTexture(count, vertices, texture, kStripTextured | kStripPackedColour, false);
}

void DrawTranslucentTextureStrip(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture) {
    SubmitScreenTexture(count, vertices, texture, kStripTextured | kStripPackedColour | kStripTranslucent | kStripAlpha, false);
}

void DrawOpaqueTextureOffsetStrip(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture) {
    SubmitScreenTexture(count, vertices, texture, kStripTextured | kStripPackedColour, true);
}

void DrawTranslucentScreenTexture(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture) {
    SubmitScreenTexture(count, vertices, texture, kStripTextured | kStripPackedColour | kStripTranslucent | kStripAlpha | kStripSpecular, true);
}

void DrawOpaqueScreenTexture(int32_t count, const NJS_TEXTUREH_VTX *vertices, int32_t texture) {
    SubmitScreenTexture(count, vertices, texture, kStripTextured | kStripPackedColour | kStripSpecular, true);
}

void GetSpriteBlend(KMBLENDINGMODE *source, KMBLENDINGMODE *destination) {
    *source = g_ninjaCurrentContext->SRCBlendingMode;
    *destination = g_ninjaCurrentContext->DSTBlendingMode;
}

void SetSpriteBlend(KMBLENDINGMODE source, KMBLENDINGMODE destination) {
    g_ninjaCurrentContext->RenderState = KM_SRCBLENDINGMODE | KM_DSTBLENDINGMODE;
    g_ninjaCurrentContext->SRCBlendingMode = source;
    g_ninjaCurrentContext->DSTBlendingMode = destination;
    kmProcessVertexRenderState(g_ninjaCurrentContext);
}

static KMVERTEXCONTEXT screenModifierReceiver;

static KMVERTEXCONTEXT screenVolumeContexts[3];

int32_t kmSetModifierRenderState(KMVERTEXCONTEXT *context);

#define INITIALIZE_SCREEN_CONTEXT(context, parameter, list) do { \
    context->RenderState = 0x03f3ffffU; \
    context->ParamType = parameter; \
    context->ListType = list; \
    context->ColorType = KM_PACKEDCOLOR; \
     \
    context->bUseSpecular = KM_FALSE; \
    context->UVFormat = KM_32BITUV; \
    context->DepthMode = KM_GREATER; \
    context->CullingMode = KM_NOCULLING; \
    context->reserved00 = 0; \
    context->ShadingMode = KM_NOTEXTUREGOURAUD; \
    context->SelectModifier = KM_MODIFIER_A; \
    context->bZWriteDisable = KM_FALSE; \
    context->SRCBlendingMode = KM_SRCALPHA; \
    context->DSTBlendingMode = KM_INVSRCALPHA; \
    context->bSRCSel = KM_FALSE; \
    context->bDSTSel = KM_FALSE; \
    context->FogMode = KM_NOFOG; \
    context->bUseSpecular = KM_FALSE; \
    context->bUseAlpha = KM_FALSE; \
    context->ClampUV = KM_NOCLAMP; \
    context->FilterMode = KM_POINT_SAMPLE; \
    context->bSuperSample = KM_FALSE; \
    context->MipMapAdjust = KM_MIPMAP_D_ADJUST_1_00; \
    context->TextureShadingMode = KM_MODULATE_ALPHA; \
    context->pTextureSurfaceDesc = 0; \
    context->bColorClamp = KM_FALSE; \
    context->PaletteBank = 0; \
    context->fFaceColorAlpha = 1.0f; \
    context->fFaceColorRed = 1.0f; \
    context->fFaceColorGreen = 1.0f; \
    context->fFaceColorBlue = 1.0f; \
    context->fOffsetColorAlpha = 1.0f; \
    context->fOffsetColorRed = 1.0f; \
    context->fOffsetColorGreen = 1.0f; \
    context->fOffsetColorBlue = 1.0f; \
} while (0)

#define INITIALIZE_VOLUME_BOUNDS(context, instruction) do { \
    context->ModifierInstruction = instruction; \
    context->reserved01 = 0.0f; \
    context->reserved02 = 0.0f; \
    context->reserved03 = 639.0f; \
    context->reserved04 = 479.0f; \
} while (0)

void InitializeScreenModifierReceiver(KMVERTEXCONTEXT *context) {
    INITIALIZE_SCREEN_CONTEXT(context, KM_POLYGON, KM_OPAQUE_POLYGON);
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
    kmSetModifierRenderState(context);
}

void InitializeLeadingScreenVolume(KMVERTEXCONTEXT *context) {
    INITIALIZE_SCREEN_CONTEXT(context, KM_MODIFIERVOLUME, KM_OPAQUE_MODIFIER);
    INITIALIZE_VOLUME_BOUNDS(context, KM_MODIFIER_INCLUDE_LAST_POLY);
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

void InitializeTrailingScreenVolume(KMVERTEXCONTEXT *context) {
    INITIALIZE_SCREEN_CONTEXT(context, KM_MODIFIERVOLUME, KM_OPAQUE_MODIFIER);
    INITIALIZE_VOLUME_BOUNDS(context, KM_MODIFIER_NORMAL_POLY);
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

void InitializeInteriorScreenVolume(KMVERTEXCONTEXT *context) {
    INITIALIZE_SCREEN_CONTEXT(context, KM_MODIFIERVOLUME, KM_OPAQUE_MODIFIER);
    INITIALIZE_VOLUME_BOUNDS(context, KM_MODIFIER_NORMAL_POLY);
    kmProcessVertexRenderState(context);
    kmSetVertexRenderState(context);
}

#undef INITIALIZE_SCREEN_CONTEXT
#undef INITIALIZE_VOLUME_BOUNDS

#define BIND_VOLUME_TEXTURE(context, texture, instruction) do { \
    context->RenderState = KM_PARAMTYPE | KM_LISTTYPE | KM_SHADINGMODE; \
    context->ParamType = KM_MODIFIERVOLUME; \
    context->ListType = KM_OPAQUE_MODIFIER; \
    context->ShadingMode = KM_TEXTUREGOURAUD; \
    context->pTextureSurfaceDesc = &g_textureCellStorage[texture].surface; \
    context->ModifierInstruction = instruction; \
    kmProcessVertexRenderState(context); \
    kmSetVertexRenderState(context); \
} while (0)

void BindLeadingScreenVolumeTexture(KMVERTEXCONTEXT *context, int32_t texture) {
    BIND_VOLUME_TEXTURE(context, texture, KM_MODIFIER_INCLUDE_LAST_POLY);
}

void BindTrailingScreenVolumeTexture(KMVERTEXCONTEXT *context, int32_t texture) {
    BIND_VOLUME_TEXTURE(context, texture, KM_MODIFIER_NORMAL_POLY);
}

void BindInteriorScreenVolumeTexture(KMVERTEXCONTEXT *context, int32_t texture) {
    BIND_VOLUME_TEXTURE(context, texture, KM_MODIFIER_NORMAL_POLY);
}

#undef BIND_VOLUME_TEXTURE

void InitializeScreenModifiers(void) {
    InitializeScreenModifierReceiver(&screenModifierReceiver);
    BindLeadingScreenVolumeTexture(&screenVolumeContexts[kLeadingTriangle], 0);
    BindTrailingScreenVolumeTexture(&screenVolumeContexts[kTrailingTriangle], 0);
    BindInteriorScreenVolumeTexture(&screenVolumeContexts[kInteriorTriangle], 0);
}

#pragma inline(SubmitScreenModifierTriangle)
static void SubmitScreenModifierTriangle(KMVERTEX17 *packet, const ScreenModifierTriangle *triangle) {
    packet->ParamControlWord = KM_VERTEXPARAM_NORMAL;
    packet->fAX = triangle->a.x;
    packet->fAY = triangle->a.y;
    packet->uA.fAZ = triangle->a.z;
    packet->fBX = triangle->b.x;
    packet->fBY = triangle->b.y;
    packet->uB.fBZ = triangle->b.z;
    packet->fCX = triangle->c.x;
    packet->fCY = triangle->c.y;
    packet->uC.fCZ = triangle->c.z;
    kmSetVertex(&_nj_vertex_buffer_, packet, KM_VERTEXTYPE_17, sizeof(*packet));
}

void DrawScreenModifierVolume(const ScreenModifierTriangle *triangles, int32_t count) {
    KMVERTEX17 packet;
    kmSetVertexRenderState(&screenVolumeContexts[kLeadingTriangle]);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    SubmitScreenModifierTriangle(&packet, triangles);
    kmSetVertexRenderState(&screenVolumeContexts[kInteriorTriangle]);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    while (--count >= 2) {
        ++triangles;
        SubmitScreenModifierTriangle(&packet, triangles);
    }
    kmSetVertexRenderState(&screenVolumeContexts[kTrailingTriangle]);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    ++triangles;
    SubmitScreenModifierTriangle(&packet, triangles);
}

void DrawScreenModifierPolygon(int32_t count, const ScreenModifierVertex *vertices) {
    KMVERTEX9 packet;
    int32_t i;
    kmSetVertexRenderState(&screenModifierReceiver);
    kmSetModifierRenderState(&screenModifierReceiver);
    kmStartVertexStrip(&_nj_vertex_buffer_);
    for (i = 0; i < count - 1; ++i, ++vertices) {
        packet.ParamControlWord = KM_VERTEXPARAM_NORMAL;
        packet.fX = vertices->x;
        packet.fY = vertices->y;
        packet.u.fZ = vertices->z;
        packet.uBaseRGB0m.dwPacked = vertices->baseColour;
        packet.uBaseRGB1m.dwPacked = vertices->modifiedColour;
        kmSetVertex(&_nj_vertex_buffer_, &packet, KM_VERTEXTYPE_09, sizeof(packet));
    }
    packet.ParamControlWord = KM_VERTEXPARAM_ENDOFSTRIP;
    packet.fX = vertices->x;
    packet.fY = vertices->y;
    packet.u.fZ = vertices->z;
    packet.uBaseRGB0m.dwPacked = vertices->baseColour;
    packet.uBaseRGB1m.dwPacked = vertices->modifiedColour;
    kmSetVertex(&_nj_vertex_buffer_, &packet, KM_VERTEXTYPE_09, sizeof(packet));
}
#else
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
#endif
