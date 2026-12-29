#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#define EDTK_MODE_RENAMED(name) EdtkUtilityMode_##name

#include "s1/task/edtk_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/arguments_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

SHEN_ARRAY(int32_t, 10, g_pEDTK_PVRs) = SHEN_ZERO;
EdtkMessageState g_edtkMessageState = SHEN_ZERO;

void EnqueueEDTK() {
    const uint32_t size = ((uint32_t)(shenOpenFile(kEndingMessageDirectory, kEndingMessageFilename)));
    void *const data = HLib_AllocHeapMemBlock(size, ENDING_MESSAGE_TEXTURES);
    shenLoadFile(kEndingMessageDirectory, kEndingMessageFilename, data, ((int32_t)(size)));
    LoadSpriteTextureList(data, size, (&g_pEDTK_PVRs[0]));
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    HLib_EnqueueTaskWithoutParameter(EDTK_Callback, 6, 0);
    g_edtkMessageState.state = 0;
    g_edtkMessageState.index = 0;
    g_edtkMessageState.remaining = 0;
    g_edtkMessageState.opacity = 0;
    g_edtkMessageState.fadeStep = 0;
}

void EDTK_StartMessage(int16_t index, int16_t duration) {
    if (index < 10) {
        g_edtkMessageState.state = 1;
        g_edtkMessageState.opacity = 0;
        g_edtkMessageState.index = index;
        g_edtkMessageState.duration = duration;
        g_edtkMessageState.remaining = g_edtkMessageState.duration;
        g_edtkMessageState.fadeStep = ((int16_t)(SignedDivide(256, g_edtkMessageState.duration / 4)));
    }
}

void EDTK_Callback(TaskData * unused) {
    EdtkMessageState *work = &(g_edtkMessageState);
    if (work->state == 1) {
        work->opacity = ((int16_t)(work->opacity + work->fadeStep));
        if (work->opacity > 255) {
            work->opacity = 255;
            work->state = 2;
        }
        work->remaining = ((int16_t)(work->remaining - 1));
    } else if (work->state == 2) {
        work->remaining = ((int16_t)(work->remaining - 1));
        if (work->remaining <= work->duration / 4)
            work->state = 3;
    } else if (work->state == 3) {
        work->remaining = ((int16_t)(work->remaining - 1));
        work->opacity = ((int16_t)(work->opacity - work->fadeStep));
        if (work->opacity < 0) {
            work->opacity = 0;
            work->state = 0;
        }
    }
    if (work->state != 0)
        SubmitRenderCallback(EDTK_DrawMessage, nullptr);
}

void EDTK_DrawMessage(void * unused) {
    EdtkMessageSprite *sprite;
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    strip.corner0 = (((uint32_t)(g_edtkMessageState.opacity)) << 24U) | 0x00ffffffU;
    sprite = &(kEndingMessageSprites[g_edtkMessageState.index]);
    PlaceScreenQuad(&strip, 5, 320, 224, 512, sprite->height);
    strip.flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_pEDTK_PVRs[sprite->surface], 6.0f);
}

void Script_EDTKUtils(ScenarioContext * unused, void *rawParams) {
    if (*((const uint32_t *)(rawParams)) == 0)
        EnqueueEDTK();
    else if (*((const uint32_t *)(rawParams)) == 1)
        EDTK_StartMessage(((int16_t)(((const uint32_t *)(rawParams))[1])), ((int16_t)(((const uint32_t *)(rawParams))[2])));
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/initialization_dc.h"
#include <mathf.h>

#if !MATCHING
int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces);
#endif

Task *g_pEDTK_Task = nullptr;
SHEN_ARRAY(int32_t, 3, g_pEDTK_PVRs) = SHEN_ZERO;
float g_endingBackdropScrollX = 0.0f;
float g_endingBackdropScrollY = 0.0f;

void EDTK_Reset() {
    g_pEDTK_Task = nullptr;
    g_endingBackdropScrollY = 0.0f;
    g_endingBackdropScrollX = -256.0f;
}

void EnqueueEDTK() {
    uint32_t bytes;
    if (g_pEDTK_Task)
        return;
    g_pEDTK_Task = HLib_EnqueueTaskWithoutParameter(EDTK_Callback, 6, 0);
    bytes = ((uint32_t)(shenOpenFile(kEndingMessageDirectory, kEndingMessageFilename)));
    {
    void *const data = HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(ENDING_MESSAGE_TEXTURES));
    shenLoadFile(kEndingMessageDirectory, kEndingMessageFilename, data, ((int32_t)(bytes)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    LoadSpriteTextureListSized(data, bytes, (&g_pEDTK_PVRs[0]));
#else
    LoadSpriteTextureList(data, bytes, (&g_pEDTK_PVRs[0]));
#endif
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}
}

void EDTK_DrawBackdrop(void *unused) {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;

#if defined(SHENMUE_S1_SHC)
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->flags |= 0x400;
#else
    strip.flags = 0x400;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
#endif
    PlaceScreenQuad(&strip, 6, ((int32_t)(g_endingBackdropScrollX)), ((int32_t)(g_endingBackdropScrollY)), 512, 512);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_pEDTK_PVRs[0], 6.0f);
    PlaceScreenQuad(&strip, 6, ((int32_t)(g_endingBackdropScrollX - 512.0f)), ((int32_t)(g_endingBackdropScrollY)), 512, 512);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_pEDTK_PVRs[1], 6.0f);
    PlaceScreenQuad(&strip, 6, ((int32_t)(g_endingBackdropScrollX - 1024.0f)), ((int32_t)(g_endingBackdropScrollY - 42.0f)), 128, 128);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_pEDTK_PVRs[2], 6.0f);
}

void Script_EDTKUtils(ScenarioContext *unused, void *params) {
    const EdtkUtilityParameters *const arguments = ((const EdtkUtilityParameters *)(params));
    switch (arguments->mode) {
    case ENUM_VALUE(EdtkUtilityMode, ResetState):
        EDTK_Reset();
        break;
    case ENUM_VALUE(EdtkUtilityMode, Enqueue):
        EnqueueEDTK();
        break;
    case EDTK_MODE_RENAMED(Destroy):
        EDTK_Destroy();
        break;
    case ENUM_VALUE(EdtkUtilityMode, SetBackdropPosition):
        EDTK_SetBackdropPosition(arguments->width, arguments->height);
        break;
    }
}

void EDTK_Destroy() {
    if (!g_pEDTK_Task)
        return;
    {
        uint32_t surfaceIndex;
        for (surfaceIndex = 0; surfaceIndex < sizeof(g_pEDTK_PVRs) / sizeof((g_pEDTK_PVRs)[0]); ++surfaceIndex) {
            const int32_t surface = (g_pEDTK_PVRs)[surfaceIndex];
            ReleaseSpriteTexture(surface);
        }
    }
    HLib_DestroyTask(g_pEDTK_Task);
    g_pEDTK_Task = nullptr;
}

void EDTK_SetBackdropPosition(float x, float y) {
    g_endingBackdropScrollX = x;
    g_endingBackdropScrollY = y;
    if (g_framePresentationPermission > 0)
        g_endingBackdropScrollX = SHEN_FMA(0.1875f, ((float)(g_framePresentationPermission)), g_endingBackdropScrollX);
}

void EDTK_Callback(TaskData *unused) {
    SubmitRenderCallback(EDTK_DrawBackdrop, nullptr);
}

int32_t SCEN_ReservedStatusQuery(uint32_t unused) {
    return 0;
}

int32_t SCEN_ReservedPairRequest(uint32_t unused, float unused2, float unused3, uint32_t unused4) {
    return 1;
}

int32_t SCEN_ReservedIdRequest(uint32_t unused) {
    return 1;
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const SHEN_ARRAY(EdtkMessageSprite, 10, kEndingMessageSprites) = {SHEN_ARRAY_BEGIN{ 0,  128}, { 1,  64},
    { 2,  128}, { 3,  128}, { 4,  64}, { 5,  64}, { 6,  128},
    { 7,  128}, { 8,  64}, { 9,  256} SHEN_ARRAY_END};
#endif
