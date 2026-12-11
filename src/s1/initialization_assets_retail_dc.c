#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"

int32_t g_loadingSprite = -1;

void CreateDDSorPVR(const void *file);
void EFFE_CreateHamonTexture(const void *file);
extern int32_t g_commonIconTextures[15];
extern int32_t g_commonIconSpriteCount;

void COMICONSPRLoad(PackSlot *pack);

void LoadLoadingSprite(PackSlot *pack);

void LoadLoadingSprite(PackSlot *pack) {
    void *const data = LoadFileIntoHeapMem(pack, "LD_nl.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    SetSpriteTextureBank(2);
    g_loadingSprite = LoadTEXN(data);
}

void DrawLoadingGraphics(uint32_t colour) {
    uint32_t tint;
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;
    tint = colour | 0x00ffffff;

    strip.flags = 0;
    strip.corner0 = 0xffffffff;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.875f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    strip.corner0 = tint;
    strip.flags |= 0x400;
    AdjustAspectRatioMatrix(&strip, 4, 230, 424, 160, 21, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_loadingSprite, 6.0f);
    strip.flags = 0;
    strip.corner0 = 0xffffffff;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.75f;
    strip.normalizedY2 = 0.125f;
    strip.normalizedX3 = 0.875f;
    strip.normalizedY3 = 0.0f;
    strip.corner0 = tint;
    strip.flags |= 0x400;
    AdjustAspectRatioMatrix(&strip, 4, 390, 424, 20, 21, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_loadingSprite, 6.0f);
}

void COMICONSPRLoad(PackSlot *pack) {
    const uint32_t bytes = PACK_FindFileSize(pack, "COMICON.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    void *const data = LoadFileIntoHeapMem(pack, "COMICON.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    SetSpriteTextureBank(2);
    g_commonIconSpriteCount = LoadSpriteTextureListSized(data, bytes, g_commonIconTextures);
}

#endif
