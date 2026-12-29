#include "shenmue_dc.h"
#define SYSTEM_MODULE_VALUE(name) name
#include "s1/task/save_retail_dc.h"
#include "s1/task/save_display_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/boot_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/input_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/warn_dc.h"
#include "s1/task/wind_dc.h"
#include <mathf.h>
#include <string.h>
#include "s1/task/sond_dc.h"
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#define SAVE_JP_RESUME 1
#else
#define SAVE_JP_RESUME 0
#endif

#if MATCHING
#define SAVE_PLACE_STRIP(s, l, t, r, b) ((void (*)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t))aspect_ratio_2)(s, l, t, r, b)
#else
#define SAVE_PLACE_STRIP(s, l, t, r, b) aspect_ratio_2(s, l, t, r, b, 0)
#endif

#define SAVE_INIT_STRIP(s) do { \
    (s)->flags = 0; \
    (s)->corner0 = 0xffffffffU; \
    (s)->vertexCount = 0; \
    (s)->normalizedY1 = (s)->normalizedX2 = 0.0f; \
    (s)->normalizedY2 = (s)->normalizedX3 = 1.0f; \
    (s)->normalizedY3 = 0.0f; \
} while (0)

#define SAVE_INIT_DISPLAY_QUAD(s, colour) do { \
    SAVE_INIT_STRIP(s); \
    (s)->corner0 = (colour); \
    PlaceScreenQuad((s), 0, 0, 0, 640, 480); \
} while (0)

Task *g_saveTask = nullptr;
SaveTaskData *g_saveTaskData = nullptr;
int32_t g_saveDisplayModuleState = 0;
int32_t g_temporarySaveSceneId = 0;
uint32_t g_temporarySaveAreaId = 0;
uint32_t g_temporarySaveEntryPoint = 0;
int32_t g_saveScreenFlag = 0;
float g_saveDisplayInitScale = 0.0f;
int32_t g_savePromptOriginY = 241;
int32_t g_savePromptOriginX = 2;
int32_t g_savePromptOffsetY = -195;
int32_t g_savePromptOffsetX = -193;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
static const char *kSaveMenuSuffixes[4] = {"E", "G", "F", "S"};
static const char *kSaveDiscDirectory = "sprite";
static char g_saveResumeSprite[32];
static char g_saveDiscChangeSprite[16];

#define SAVE_BUILD_SPRITE_NAME(name, prefix, language, extension) do { \
    strcpy((name), (prefix)); \
    strcat((name), kSaveMenuSuffixes[(language)]); \
    strcat((name), (extension)); \
} while (0)
#else
static char g_saveDiscChangeSprite[] = "DISCCHG?.SPR";
#endif
SHEN_BYTE g_saveReadBuffer[512] = SHEN_ZERO;

void SAVE_SetScreenFlag(int32_t flag) {
    g_saveScreenFlag = flag;
}

void SAVE_IdleDisplayTask(SaveTaskData *unused0) {
}

void Save_CompletionTaskCallback(SaveTaskData *task) {
    SaveTaskData *data = task;
    if (data->mode)
        data->inputState = &g_inputState.slots[0];
    else
        data->inputState = PADC_GetInput(data->inputCapture);
    data->displayModuleFlow(task);
    {
#if defined(SHENMUE_S1_SHC)
        const float alpha = data->fadeAlpha;
        data->fadeAlpha = SHEN_FMA(((float)data->fadeAlphaTarget - alpha), (g_saveDisplayModuleState != 7 ? 0.2f : 0.069999993f), alpha);
#else
        const float blend = g_saveDisplayModuleState == 7 ? 0.06999999f : 0.2f;
        data->fadeAlpha = SHEN_FMA(blend, ((float)(data->fadeAlphaTarget)) - data->fadeAlpha, data->fadeAlpha);
#endif
    }
    if (data->fadeAlpha < 0.0f)
        data->fadeAlpha = 0.0f;
    if (data->fadeAlpha > 255.0f)
        data->fadeAlpha = 255.0f;
    if (SAVE_JP_RESUME || g_framePresentationPermission) {
        OriginalStrip strip;
        register OriginalStrip *quad = &strip;
        SAVE_INIT_DISPLAY_QUAD(quad, (uint32_t)(int32_t)data->fadeAlpha << 24U);
        quad->flags |= 0x400U;
        DrawOriginalStrip(quad, 6.0f);
    }
    WARN_SetShowColour(0);
}

void SAVE_Callback_0(TaskData *data) {
    g_saveTaskData->completionCallback(((SaveTaskData *)(data)));
}

void SAVE_InitDisplayModuleFlow(SaveTaskData *data) {
    g_saveDisplayInitScale = 1.0f;
    data->displayInitState = 0;
    data->fadeAlphaTarget = 0;
    data->fadeAlpha = 0.0f;
    data->fadeFrame = 0;
    data->flowActive = 1;
    data->previousUiState = ((uint16_t)(UI_SICNQuery(0)));
    data->flowFrame = 0;
    data->fadeInAlpha = 0;
    if (!data->mode) {
        PAUS_SetFreeState();
        data->previousInputCapture = shenUpdateInputsInto(data->inputCapture);
    }
    switch (g_saveDisplayModuleState) {
    case 3:
        data->flowActive = 0;
        data->closeAsAccepted = 0;
        if (!SAVE_LoadDisplayModuleSprites(0))
            data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
        data->flowFrame = 0;
        data->fadeInAlpha = 0;
        data->stateIndex = 0;
        data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
        return;
    case 4:
        if (!SAVE_LoadDisplayModuleSprites(1))
            goto close;
        SAVE_SetOrEnqueueUiStateBits(4);
        data->flowFrame = 0;
        data->fadeInAlpha = 0;
        data->stateIndex = 0;
        data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
        return;
    case 7:
        if (!SAVE_LoadDisplayModuleSprites(2)) {
        close:
            data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
            return;
        }
        SAVE_SetOrEnqueueUiStateBits(4);
        data->flowFrame = 0;
        data->fadeInAlpha = 0;
        data->stateIndex = 0;
        data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
        return;
    case 8:
        data->flowFrame = 0;
        data->fadeInAlpha = 0;
        data->stateIndex = 0;
        data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
        return;
    case 6:
        if (((int32_t)(g_currentSaveProgress)) < 255)
            ++g_currentSaveProgress;
        break;
    default:
        break;
    }
    if (!SAVE_LoadDisplayModuleSprites(1)) {
        data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
        return;
    }
    data->flowFrame = 0;
    data->fadeInAlpha = 0;
    data->stateIndex = 0;
    data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
    SAVE_SetOrEnqueueUiStateBits(38);
}

void SAVE_SetOrEnqueueUiStateBits(int32_t state) {
    if (g_saveTaskData->mode)
        return;
    if (state == 0 && ((uint16_t)(UI_SICNQuery(0)))) {
        SICN_SetUiStateBits(0x800, 1);
        return;
    }
    if (((uint16_t)(UI_SICNQuery(0))) == 0) {
        EnqueueSICN(((uint16_t)(state)), 1);
        return;
    }
    if (((uint16_t)(UI_SICNQuery(0))) != ((uint32_t)(state)))
        SICN_SetUiStateBits(((uint16_t)(state)), 1);
}

int32_t SAVE_UpdateConfirmation(int32_t showPrompt) {
    SAVE_SetOrEnqueueUiStateBits(38);
    if (showPrompt) {
        if (g_saveDisplayModuleState != 7) {
            SAVE_ShowWarning(20, g_saveTaskData->transitionByte ? 0 : 1);
        } else {
            if (SAVE_JP_RESUME || g_framePresentationPermission) {
                OriginalStrip strip;
                SAVE_INIT_STRIP(&strip);
                (&strip)->flags |= 0x400U;
                SAVE_PLACE_STRIP(&strip, ((int32_t)((((float)(320 - g_savePromptOriginX)) + ((float)(g_savePromptOffsetX))) + -89.6f)),
                    g_savePromptOriginY + g_savePromptOffsetY, g_savePromptOffsetX - g_savePromptOriginX + 320,
                    ((int32_t)((((float)(g_savePromptOriginY)) + ((float)(g_savePromptOffsetY))) + 44.8f)));
                SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[1 + (g_saveTaskData->transitionByte ? 1 : 0)], 8.0f);
                SAVE_PLACE_STRIP(&strip, g_savePromptOriginX + g_savePromptOffsetX + 320, g_savePromptOriginY + g_savePromptOffsetY,
                    ((int32_t)((((float)(g_savePromptOriginX)) + ((float)(g_savePromptOffsetX))) + 409.59998f)),
                    ((int32_t)((((float)(g_savePromptOriginY)) + ((float)(g_savePromptOffsetY))) + 44.8f)));
                SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[3 + (g_saveTaskData->transitionByte ? 0 : 1)], 8.0f);
            }
        }
    }
    if (g_saveTaskData->inputState->pressedPriority & 0x4000U) {
        if (!g_saveTaskData->transitionByte)
            sondExecuteAICACommand(0x500ab, 0, 0);
        g_saveTaskData->transitionByte = 1;
        return 0;
    }
    if (g_saveTaskData->inputState->pressedPriority & 0x8000U) {
        if (g_saveTaskData->transitionByte)
            sondExecuteAICACommand(0x500ab, 0, 0);
        g_saveTaskData->transitionByte = 0;
        return 0;
    }
    if (g_saveTaskData->inputState->pressedPriority & 0x400U) {
        const int32_t command = g_saveTaskData->transitionByte ? 0x500ab : 0x100ab;
        sondExecuteAICACommand(command, 0, 0);
        return 1;
    } else if (g_saveTaskData->inputState->pressedPriority & 0x200U) {
        g_saveTaskData->transitionByte = 0;
        sondExecuteAICACommand(0x100ab, 0, 0);
        return 1;
    }
    return 0;
}

void SAVE_CloseDisplayModuleFlow(SaveTaskData *data) {
    lcdmInit(0);
    if (!data->mode) {
        PAUS_ClearFreeState();
        shenUpdateInputsInto(data->previousInputCapture);
    }
    if (g_saveDisplayModuleState == 3) {
        if (data->surfaceSlots[0] >= 0)
            ReleaseSpriteTexture(data->surfaceSlots[0]);
    } else if (g_saveDisplayModuleState != 8) {
        int32_t slot;
        for (slot = 0; slot < 16; ++slot) {
            if (data->surfaceSlots[slot] >= 0)
                ReleaseSpriteTexture(data->surfaceSlots[slot]);
        }
    }
    if (g_saveDisplayModuleState == 2 || g_saveDisplayModuleState == 5)
        g_sleepSaveTrainingState.requested = 1;
    if (g_saveDisplayModuleState == 2)
        SAVE_SetOrEnqueueUiStateBits(3);
    else if (g_saveDisplayModuleState != 7)
        SAVE_SetOrEnqueueUiStateBits(data->previousUiState);
    if (g_saveDisplayModuleState != 7) {
        data->completionCallback = SAVE_IdleDisplayTask;
        data->displayModuleFlow = SAVE_InitDisplayModuleFlow;
    } else {
        data->displayModuleFlow = SAVE_FadeIntoDisplayModule;
        data->fadeInAlpha = 118;
        if (!data->closeAsAccepted) {
            SICN_SetUiStateBits(0, 1);
            return;
        }
        data->completionCallback = SAVE_IdleDisplayTask;
        data->displayModuleFlow = SAVE_InitDisplayModuleFlow;
    }
    g_saveDisplayModuleState = 0;
}

void SAVE_FadeIntoDisplayModule(SaveTaskData *unused0) {
    if (SAVE_JP_RESUME || g_framePresentationPermission) {
        OriginalStrip strip;
        register OriginalStrip *quad = &strip;
        SAVE_INIT_DISPLAY_QUAD(quad, ((uint32_t)(g_saveTaskData->fadeInAlpha)) << 24U);
        quad->flags |= 0x400U;
        DrawOriginalStrip(quad, 16.0f);
    }
    if (g_saveTaskData->fadeInAlpha == 255) {
        g_saveTaskData->displayModuleFlow = SAVE_EnterDisplayModule;
    } else {
        g_saveTaskData->fadeInAlpha += 4;
        if (g_saveTaskData->fadeInAlpha >= 255)
            g_saveTaskData->fadeInAlpha = 255;
    }
}

void SAVE_EnterDisplayModule(SaveTaskData *unused0) {
    g_saveTaskData->completionCallback = SAVE_IdleDisplayTask;
    g_saveTaskData->displayModuleFlow = SAVE_InitDisplayModuleFlow;
    g_saveDisplayModuleState = 0;
    if (SAVE_JP_RESUME || g_framePresentationPermission) {
        OriginalStrip strip;
        register OriginalStrip *quad = &strip;
        SAVE_INIT_DISPLAY_QUAD(quad, 0xff000000U);
        quad->flags |= 0x400U;
        DrawOriginalStrip(quad, 16.0f);
    }
    njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
    if (!g_saveTaskData->closeAsAccepted)
        HLib_UpdateTaskQueue(SYSTEM_MODULE_VALUE(Display), 0);
}

void SAVE_Callback(TaskData *unused0) {
    g_saveTaskData->inputCapture = g_saveTaskData->mode ? nullptr : AllocateClearedPADCEntry();
    HLib_SetCurrentTaskMainCallback(SAVE_Callback_0);
}

void SAVE_Init(int32_t mode) {
    g_saveTask = HLib_EnqueueTaskWithParameter(SAVE_Callback, 14, 2, sizeof(SaveTaskData));
    g_saveTaskData = ((SaveTaskData *)(HLib_GetTaskDataForTask(g_saveTask)));
    if (g_saveTaskData) {
        g_saveTaskData->mode = mode;
        if (mode) {
            LCDM_Init();
            EnqueueWNDT(2);
            WRN_CtrlWarning_Enqueue();
        }
        g_saveTaskData->completionCallback = SAVE_IdleDisplayTask;
        g_saveTaskData->displayModuleFlow = SAVE_InitDisplayModuleFlow;
        g_saveTaskData->initialState = 0;
    }
    g_saveDisplayModuleState = 0;
    SAVE_SetTemporarySceneInfo(g_sceneId, g_areaId, g_entryPoint);
    SAVE_SetScreenFlag(0);
}

#if SHENMUE_IS_S1
int32_t SAVE_DestroyTaskForSaveTask() {
    return HLib_DestroyTask(g_saveTask);
}
#endif

int32_t SAVE_OpenDisplayModule(int32_t mode) {
    if (g_saveDisplayModuleState)
        return 0;
    g_saveDisplayModuleState = mode;
    g_saveTaskData->completionCallback = Save_CompletionTaskCallback;
    return g_saveDisplayModuleState;
}

int32_t SAVE_GetScreenFlag() {
#if defined(SHENMUE_S1_SHC)
    return g_saveDisplayModuleState;
#else
    return g_saveScreenFlag;
#endif
}

int32_t SAVE_LoadDisplayModuleSprites(int32_t kind) {
    int32_t slotIndex;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    int32_t menuLanguage;
    memset(g_saveResumeSprite, 0, sizeof(g_saveResumeSprite));
    menuLanguage = GetMenuLanguage();
#endif
    g_saveTaskData->transitionByte = 0;
    for (slotIndex = 0; slotIndex < 16; ++slotIndex) {
        g_saveTaskData->surfaceSlots[slotIndex] = -1;
    }
    g_saveTaskData->spriteWork[0] = ((SHEN_BYTE *)(g_saveTaskData));
    g_saveTaskData->spriteWork[1] = ((SHEN_BYTE *)(g_saveTaskData)) + 0x1b0;
    g_saveTaskData->spriteWork[2] = ((SHEN_BYTE *)(g_saveTaskData)) + 0x32a;
    if (kind == 1) {
        void *sprite;
#if SAVE_JP_RESUME
        if (!g_saveTaskData->initialState)
            shenLoadFile("misc", "RESUME.DAT", g_saveTaskData, 0x575);
#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        SAVE_BUILD_SPRITE_NAME(g_saveResumeSprite, "RESUME2", menuLanguage, ".SPR");
        sprite = ReadFile("sprite", g_saveResumeSprite, SHEN_NAME_VALUE(TASK_RESUME));
#else
        sprite = ReadFile("sprite", "RESUME02.SPR", SHEN_NAME_VALUE(TASK_RESUME));
#endif
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[1] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[1] < 0)
            return 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        SAVE_BUILD_SPRITE_NAME(g_saveResumeSprite, "RESUME3", menuLanguage, ".SPR");
        sprite = ReadFile("sprite", g_saveResumeSprite, SHEN_NAME_VALUE(TASK_RESUME));
#else
        sprite = ReadFile("sprite", "RESUME03.SPR", SHEN_NAME_VALUE(TASK_RESUME));
#endif
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[2] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[2] < 0)
            return 0;
    } else if (kind == 0) {
        void *sprite;
#if SAVE_JP_RESUME
        if (!g_saveTaskData->initialState)
            shenLoadFile("misc", "RESUME.DAT", g_saveTaskData, 0x575);
#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        SAVE_BUILD_SPRITE_NAME(g_saveResumeSprite, "RESUME0", menuLanguage, ".SPR");
        sprite = ReadFile("sprite", g_saveResumeSprite, SHEN_NAME_VALUE(TASK_RESUME));
#else
        sprite = ReadFile("sprite", "RESUME00.SPR", SHEN_NAME_VALUE(TASK_RESUME));
#endif
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[0] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[0] < 0)
            return 0;
    } else {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        void *sprite;
        SAVE_BUILD_SPRITE_NAME(g_saveResumeSprite, "BATTLE_", menuLanguage, ".GZ");
        sprite = LoadGzippedSpriteIntoHeapMem("misc", g_saveResumeSprite, TASK_RESUME);
#else
        void *const sprite = LoadGzippedSpriteIntoHeapMem("misc", "BATTLE.GZ", TASK_RESUME);
#endif
        if (!sprite)
            return 0;
        LoadSpriteTextureList(sprite, g_saveTaskData->surfaceSlots);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
    }
    for (slotIndex = 0; slotIndex < 8; ++slotIndex) {
        g_saveTaskData->discSurfaceSlots[slotIndex] = -1;
    }
    if (g_saveDisplayModuleState == 4) {
        void *sprite;
        uint32_t bytes;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        SAVE_BUILD_SPRITE_NAME(g_saveDiscChangeSprite, "DISCCHG", menuLanguage, ".SPR");
        sprite = ReadFile(kSaveDiscDirectory, g_saveDiscChangeSprite, SHEN_NAME_VALUE(TASK_SAVE));
        bytes = (uint32_t)shenOpenFile(kSaveDiscDirectory, g_saveDiscChangeSprite);
#else
        g_saveDiscChangeSprite[7] = ((char)('0' + GetLanguage()));
        sprite = ReadFile("sprite", g_saveDiscChangeSprite, SHEN_NAME_VALUE(TASK_SAVE));
        bytes = ((uint32_t)(shenOpenFile("sprite", g_saveDiscChangeSprite)));
#endif
        LoadSpriteTextureListSized(sprite, bytes, g_saveTaskData->discSurfaceSlots);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
    }
    return 1;
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#undef SAVE_BUILD_SPRITE_NAME
#endif

#include "s1/startup_assets_dc.h"
#include <stdio.h>

#if !defined(SHENMUE_S1_SHC)
#define SAVE_JP_RESUME 0
#endif

#if SAVE_JP_RESUME
int32_t SAVE_MeasureEncodedText(const uint8_t *text, int32_t texture);

#pragma inline(SAVE_DrawCenteredPrompt)
static void SAVE_DrawCenteredPrompt(int32_t y, const uint8_t *text, int32_t texture) {
    SAVE_DrawEncodedText(320 - (SAVE_MeasureEncodedText(text, texture) >> 1), y, text, texture);
}
#else
void SAVE_DrawGlyph(int32_t x, int32_t y, SHEN_CONST SaveSpriteGlyph *glyph, int32_t texture) {
    OriginalStrip strip;
    int32_t bottom;
    const float textureX = ((float)(glyph->textureX));
    const float textureY = ((float)(glyph->textureY));
    const float height = ((float)(glyph->height));
    const float width = ((float)(glyph->width));
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
    (&strip)->normalizedY1 = textureX * 0.00390625f;
    (&strip)->normalizedX2 = 1.0f - (textureY + height) * 0.00390625f;
    (&strip)->normalizedY2 = (textureX + width) * 0.00390625f;
    (&strip)->normalizedX3 = 1.0f - textureY * 0.00390625f;
    bottom = ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, height, ((float)(y)))));
    SAVE_PLACE_STRIP(&strip, x, y,
        ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, width, ((float)(x))))), bottom);
    (&strip)->flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[texture], 8.0f);
}
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
static int32_t kSaveGlyph7AdvanceAdjust[4] = {0, -5, 0, 0};
static int32_t kSaveGlyph16AdvanceAdjust[4] = {0, -4, 0, 0};
#endif

void SAVE_DrawPromptArtwork(int32_t kind) {
#if SAVE_JP_RESUME
    int32_t languageZero;
    const uint8_t *text;
#else
    bool languageZero;
    float savedScale;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    const int32_t menuLanguage = GetMenuLanguage();
#endif
    if (!g_framePresentationPermission)
        return;
#endif
    languageZero = GetLanguage() == 0;
    if (kind >= 6) {
        OriginalStrip strip;
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
        *((uint32_t *)(&strip.normalizedY3)) = 0;
        (&strip)->flags |= 0x400U;
        SAVE_PLACE_STRIP(&strip, 64, 323, 576, 451);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[0], 7.0f);
        SAVE_PLACE_STRIP(&strip, 64, 371, 576, 403);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[kind == 6 ? (languageZero ? 5 : 6) : 7], 7.0f);
        return;
    }
#if SAVE_JP_RESUME
    if (kind < 3) {
        DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 623, 100);
        g_saveDisplayInitScale = 1.19999995f;
        switch (kind) {
        case 0:
            SAVE_DrawCenteredPrompt(286, g_saveTaskData->promptText + (languageZero ? 0 : 194), 0);
            SAVE_DrawCenteredPrompt(317, g_saveTaskData->promptText + (languageZero ? 25 : 227), 0);
            SAVE_DrawCenteredPrompt(345, g_saveTaskData->promptText + (languageZero ? 60 : 264), 0);
            break;
        case 1:
            SAVE_DrawCenteredPrompt(286, g_saveTaskData->promptText + 103, 0);
            SAVE_DrawCenteredPrompt(317, g_saveTaskData->promptText + (languageZero ? 122 : 317), 0);
            SAVE_DrawCenteredPrompt(345, g_saveTaskData->promptText + (languageZero ? 155 : 352), 0);
            break;
        case 2:
            SAVE_DrawCenteredPrompt(293, g_saveTaskData->promptText + 188, 0);
            SAVE_DrawCenteredPrompt(325, g_saveTaskData->promptText + (languageZero ? 191 : 391), 0);
            break;
        }
        g_saveDisplayInitScale = 1.0f;
        return;
    }
    DrawBorderedRectangle(320.0f, 380.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 422, 76);
    if (languageZero) {
        if (kind == 3) {
            SAVE_DrawCenteredPrompt(358, g_saveTaskData->promptText + 554, 1);
            SAVE_DrawCenteredPrompt(384, g_saveTaskData->promptText + 394, 1);
            return;
        } else {
            text = g_saveTaskData->promptText + (kind == 4 ? 413 : 442);
        }
    } else {
        if (kind == 3) {
            SAVE_DrawCenteredPrompt(358, g_saveTaskData->promptText + 554, 1);
            SAVE_DrawCenteredPrompt(384, g_saveTaskData->promptText + 471, 1);
            return;
        } else {
            text = g_saveTaskData->promptText + (kind == 4 ? 494 : 523);
        }
    }
    SAVE_DrawCenteredPrompt(369, text, 1);
#else
    if (kind < 3) {
        DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 548, 104);
        g_saveDisplayInitScale = 1.3f;
        switch (kind) {
        case 0:
            SAVE_DrawGlyph(125, 287, &kSaveSpriteGlyphs[0], 0);
            SAVE_DrawGlyph(449, 287, &kSaveSpriteGlyphs[1], 0);
            SAVE_DrawGlyph(125, 315, &kSaveSpriteGlyphs[2], 0);
            SAVE_DrawGlyph(366, 315, &kSaveSpriteGlyphs[3], 0);
            SAVE_DrawGlyph(125, 344, &kSaveSpriteGlyphs[4], 0);
            SAVE_DrawGlyph(297, 344, &kSaveSpriteGlyphs[5], 0);
            break;
        case 1:
            SAVE_DrawGlyph(117, 287, &kSaveSpriteGlyphs[6], 0);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            SAVE_DrawGlyph((int32_t)SHEN_FMA((float)(111 + kSaveGlyph7AdvanceAdjust[menuLanguage]), 1.3f, 117.00001f),
                287, &kSaveSpriteGlyphs[7], 0);
#else
            SAVE_DrawGlyph(261, 287, &kSaveSpriteGlyphs[7], 0);
#endif
            SAVE_DrawGlyph(117, 315, &kSaveSpriteGlyphs[8], 0);
            SAVE_DrawGlyph(243, 315, &kSaveSpriteGlyphs[9], 0);
            SAVE_DrawGlyph(117, 344, &kSaveSpriteGlyphs[10], 0);
            break;
        case 2:
            SAVE_DrawGlyph(154, 300, &kSaveSpriteGlyphs[11], 0);
            SAVE_DrawGlyph(154, 328, &kSaveSpriteGlyphs[13], 0);
            break;
        }
        g_saveDisplayInitScale = 1.0f;
        return;
    }
#if defined(SHENMUE_S1_SHC)
#define SAVE_DRAW_RESUME_GLYPH(index, x, y) SAVE_DrawGlyph((x), (y), &kSaveSpriteGlyphs[index], 1)
#else
#define SAVE_DRAW_RESUME_GLYPH(index, x, y) do { \
    const int32_t glyphY = (y); \
    const int32_t glyphX = (x); \
    SAVE_DrawGlyph(glyphX, glyphY, &kSaveSpriteGlyphs[index], 1); \
} while (0)
#endif
    DrawBorderedRectangle(320.0f, 380.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 437, 76);
    if (kind == 3) {
        float firstScaleDifference;
        float secondScaleDifference;
        savedScale = g_saveDisplayInitScale;
        g_saveDisplayInitScale = 1.19999995f;
        SAVE_DrawGlyph(139, 348, &kSaveSpriteGlyphs[15], 1);
        firstScaleDifference = 1.0f - g_saveDisplayInitScale;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        SAVE_DRAW_RESUME_GLYPH(16,
            (int32_t)(SHEN_FMA((float)(253 + kSaveGlyph16AdvanceAdjust[menuLanguage]), g_saveDisplayInitScale, (firstScaleDifference * 300.0f) / 2.0f) + 169.0f),
            (int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (firstScaleDifference * 50.0f) / 2.0f) + 353.0f));
#else
        SAVE_DRAW_RESUME_GLYPH(16,
            (int32_t)(SHEN_FMA(253.0f, g_saveDisplayInitScale, (firstScaleDifference * 300.0f) / 2.0f) + 169.0f),
            (int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (firstScaleDifference * 50.0f) / 2.0f) + 353.0f));
#endif
        secondScaleDifference = 1.0f - g_saveDisplayInitScale;
        SAVE_DRAW_RESUME_GLYPH(17,
            (int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (secondScaleDifference * 300.0f) / 2.0f) + 169.0f),
            (int32_t)(SHEN_FMA(25.0f, g_saveDisplayInitScale, (secondScaleDifference * 50.0f) / 2.0f) + 353.0f));
    } else {
        float scaleDifference;
        savedScale = g_saveDisplayInitScale;
        g_saveDisplayInitScale = 1.19999995f;
        SAVE_DrawGlyph(112, 365, &kSaveSpriteGlyphs[18], 1);
        scaleDifference = 1.0f - g_saveDisplayInitScale;
        SAVE_DRAW_RESUME_GLYPH(19,
            (int32_t)(SHEN_FMA(232.0f, g_saveDisplayInitScale, (scaleDifference * 375.0f) / 2.0f) + 150.0f),
            (int32_t)(SHEN_FMA(0.0f, g_saveDisplayInitScale, (scaleDifference * 25.0f) / 2.0f) + 368.0f));
    }
#undef SAVE_DRAW_RESUME_GLYPH
    g_saveDisplayInitScale = savedScale;
#endif
}

#if SAVE_JP_RESUME
int32_t SAVE_MeasureEncodedText(const uint8_t *text, int32_t texture) {
    int32_t x = 0;
    uint8_t first;
    while ((first = *text++) != 0) {
        const SaveSpriteGlyph *glyph = (const SaveSpriteGlyph *)g_saveTaskData->spriteWork[texture];
        uint8_t second;
        int32_t code = first << 8;
        int32_t advance = 14;
        second = *text++;
        code += second;
        for (; glyph->code; ++glyph) {
            if (glyph->code == code) {
                advance = ((int32_t)(((float)(glyph->width)) * g_saveDisplayInitScale));
                break;
            }
        }
        x += advance;
    }
    return x;
}
#endif

void SAVE_DrawEncodedText(int32_t x, int32_t y, const uint8_t *text, int32_t texture) {
    uint8_t first;
    while ((first = *text++) != 0) {
#if SAVE_JP_RESUME
        const SaveSpriteGlyph *glyph = (const SaveSpriteGlyph *)g_saveTaskData->spriteWork[texture];
#else
        const SaveSpriteGlyph *glyph;
#endif
        uint8_t second;
        int32_t code = first << 8;
        int32_t advance = 14;
        second = *text++;
        code += second;
#if SAVE_JP_RESUME
        for (; glyph->code; ++glyph) {
#else
        for (glyph = kSaveSpriteGlyphs; glyph->code; ++glyph) {
#endif
            if (glyph->code == code) {
#if SAVE_JP_RESUME
                OriginalStrip strip;
                int32_t bottom;
                const float height = ((float)(glyph->height));
                const float width = ((float)(glyph->width));

                strip.flags = 0;
                strip.corner0 = 0xffffffffU;
                strip.vertexCount = 0;
                strip.normalizedX2 = 0.0f;
                strip.normalizedY1 = 0.0f;
                strip.normalizedX3 = 1.0f;
                strip.normalizedY2 = 1.0f;
                *((uint32_t *)&strip.normalizedY3) = 0;
                strip.normalizedY1 = ((float)(glyph->textureX)) * 0.00390625f;
                strip.normalizedX2 = 1.0f - (((float)(glyph->textureY)) + height) * 0.00390625f;
                strip.normalizedY2 = (((float)(glyph->textureX)) + width) * 0.00390625f;
                strip.normalizedX3 = 1.0f - ((float)(glyph->textureY)) * 0.00390625f;
                bottom = ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, height, ((float)(y)))));
                SAVE_PLACE_STRIP(&strip, x, y,
                    ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, width, ((float)(x))))), bottom);
                strip.flags |= 0x400U;
                SetRenderFlags_UnmapAndDraw_0(&strip, g_saveTaskData->surfaceSlots[texture], 8.0f);
#else
                SAVE_DrawGlyph(x, y, glyph, first == 'M' || second == 0x60 || second == ',' || second == '.' || second == '-' ? texture + 1 : texture);
#endif
                advance = ((int32_t)(((float)(glyph->width)) * g_saveDisplayInitScale));
                break;
            }
        }
        x += advance;
    }
}

extern const SaveDisplayRow *const kSaveDisplayRowTables[7];

void SAVE_ShowWarning(int32_t message, int32_t choice) {
    if (g_saveDisplayModuleState != 7)
        g_saveTaskData->fadeAlphaTarget = 118;
    else
        g_saveTaskData->fadeAlphaTarget = 190;
    if (g_saveTaskData->flowFrame != message) {
        WRN_SetMessage(0, 0);
        g_saveTaskData->flowFrame = message;
    } else {
        WRN_SetMessage(message, choice);
        switch (message) {
        case 2:
        case 3:
        case 5:
        case 8:
        case 14:
            g_saveTaskData->fadeAlphaTarget += 15;
            break;
        }
    }
    g_saveTaskData->fadeFrame = message;
}

#pragma inline(SetFileAvailable)
static void SetFileAvailable(int32_t value) {
    g_saveDataAvailable = value;
}

void SAVE_UpdateDisplayModuleStateMachine(SaveTaskData *task) {
    SaveTaskData *data = task;
    const SaveDisplayRow *row;
    SaveFileData *file;
    int32_t status;
    int32_t skip;
    int32_t next = data->stateIndex;
    switch (g_saveDisplayModuleState) {
    case 3:
        row = kSaveDisplayRowTables[0];
        break;
    case 7:
        row = kSaveDisplayRowTables[1];
        break;
    case 4:
        row = kSaveDisplayRowTables[3];
        break;
    case 6:
        row = kSaveDisplayRowTables[4];
        break;
    case 8:
        row = kSaveDisplayRowTables[5];
        break;
    case 9:
        row = kSaveDisplayRowTables[6];
        break;
    default:
        row = kSaveDisplayRowTables[2];
        break;
    }
    row += data->stateIndex;
    if (!data->stateFrame && (*row)[kRowEntrySound])
        sondExecuteAICACommand(0x1100ab, 0, 0);
    skip = (*row)[kRowSkipCycles];
    SetDiscTrayProcessing(skip);
    SetSoftResetProcessing(skip);
#if defined(SHENMUE_S1_SHC)
    switch (((const int8_t *)row)[kRowLcdm]) {
#else
    switch ((*row)[kRowLcdm]) {
#endif
    case 0:
        lcdmInit(0);
        break;
    case 1:
        lcdmInit(GetLanguage() ? 2 : 3);
        break;
    case 2:
        lcdmInit(GetLanguage() ? 4 : 5);
        break;
    case 3:
        if (data->stateFrame <= 45)
            lcdmInit(GetLanguage() ? 6 : 7);
        else
            lcdmInit(0);
        break;
    case 4:
        lcdmInit(GetLanguage() ? 8 : 9);
        break;
    case 5:
        lcdmInit(GetLanguage() ? 10 : 11);
        break;
    case 6:
        if (data->stateFrame <= 45)
            lcdmInit(GetLanguage() ? 12 : 7);
        else
            lcdmInit(0);
        break;
    case 7:
        lcdmInit(GetLanguage() ? 13 : 9);
        break;
    default:
        break;
    }

    SAVE_SetOrEnqueueUiStateBits(*((const int32_t *)(row)));
    SAVE_DrawDisplayModule(task, (*row)[4]);
#if defined(SHENMUE_S1_SHC)
    switch (((const int8_t *)row)[kRowAction]) {
#else
    switch ((*row)[kRowAction]) {
#endif
    case 0:
        break;
    case 2:
        if (SAVE_UpdateConfirmation(1)) {
            if (data->transitionByte) {
                data->transitionByte = 0;
                next = (*row)[kRowAccept];
            } else {
                next = (*row)[kRowCancel];
            }
        }
        break;
    case 3:
        if (SAVE_UpdateConfirmation(0)) {
            if (data->transitionByte) {
                data->transitionByte = 0;
                next = (*row)[kRowAccept];
            } else {
                next = (*row)[kRowCancel];
            }
        }
        break;
    case 4:
        if (data->inputState->pressedPriority & 0x200U) {
            sondExecuteAICACommand(0x100ab, 0, 0);
            next = (*row)[kRowCancel];
        }
        break;
    case 5:
        if (data->inputState->pressedPriority & 0x400U) {
            sondExecuteAICACommand(0x500ab, 0, 0);
            next = (*row)[kRowAccept];
        }
        break;
    case 1:
        if (data->inputState->pressedPriority & 0x1000U) {
            sondExecuteAICACommand(0x200ab, 0, 0);
            if (--data->flowActive < 1)
                data->flowActive = 3;
        } else if (data->inputState->pressedPriority & 0x2000U) {
            sondExecuteAICACommand(0x200ab, 0, 0);
            if (++data->flowActive > 3)
                data->flowActive = 1;
        }
        if (data->inputState->pressedPriority & 0x400U) {
            sondExecuteAICACommand(0x500ab, 0, 0);
            if (g_activeSaveFile->slots[data->flowActive].saveCount)
                next = (*row)[kRowAccept];
            else
                next = (*row)[kRowAccept] + 1;
        } else if (data->inputState->pressedPriority & 0x200U) {
            sondExecuteAICACommand(0x100ab, 0, 0);
            next = (*row)[kRowCancel];
        }
        break;
    case 6:
        if (data->stateFrame < 45) {
            ++data->stateFrame;
            return;
        }
        break;
    default:
        break;
    }
    file = g_activeSaveFile;

    switch ((*row)[7]) {
    case 2:
        if (file->slots[0].saveCount) {
            if ((*row)[kRowAccept] >= 0)
                next = (*row)[kRowAccept];
        } else if ((*row)[kRowCancel] >= 0) {
            next = (*row)[kRowCancel];
        }
        status = SAVE_GetStorageStatus();
        break;
    case 3:
        SetFileAvailable(1);
        SAVE_InitializeFile(g_activeSaveFile);
        SAVE_WriteSystemFile(g_activeSaveFile);
        status = 0;
        break;
    case 5: {
        const int32_t slotIndex = data->flowActive;
        SHEN_BYTE *const bookkeeping = (SHEN_BYTE *)file + sizeof(file->backupHeader);
        SaveSlotHeader *const slots = (SaveSlotHeader *)(bookkeeping + sizeof(file->storedStats));
        SaveSlotHeader *const header = &slots[slotIndex];
        SHEN_BYTE *const slotData = (SHEN_BYTE *)file->slotData + (int16_t)(slotIndex * (int32_t)sizeof(SaveSlotPayload));
        SAVE_UpdateBookkeeping(file);
        SAVE_CaptureSlot(header, slotData, data->mode);
        SAVE_SelectSlot(data->flowActive);
        SAVE_WriteSystemFile(g_activeSaveFile);
        status = 0;
        SetFileAvailable(1);
        break;
    }
    case 6:
    case 10:
        SAVE_WriteSystemFile(file);
        status = 0;
        SetFileAvailable(1);
        break;
    case 7:
        SAVE_Capture70ManBattleStats(&file->accumulatedStats);
        SAVE_WriteSystemFile(g_activeSaveFile);
        status = 0;
        SetFileAvailable(1);
        break;
    case 4:
        memset(g_saveReadBuffer, 0, sizeof(g_saveReadBuffer));
        do {
            status = SAVE_GetStorageStatus();
        } while (status == -2);
        if (!status) {
            status = SAVE_ReadBookkeeping(g_saveReadBuffer, 3, 1);
            if (!status) {
                do {
                    status = SAVE_GetStorageStatus();
                } while (status == -2);
            }
        }
        break;
    case 9:
        memset(g_saveReadBuffer, 0, sizeof(g_saveReadBuffer));
        do {
            status = SAVE_GetStorageStatus();
        } while (status == -2);
        if (!status) {
            status = SAVE_ReadBookkeeping(g_saveReadBuffer, 3, 1);
            if (!status) {
                do {
                    status = SAVE_GetStorageStatus();
                } while (status == -2);
            }
        }
        if (g_saveDataAvailable) {
            if (!status && memcmp(((const SHEN_BYTE *)(g_activeSaveFile)) + 0x680, g_saveReadBuffer + 0x80, 0x180)) {
                status = 100;
                memcpy(g_saveReadBuffer + 0x80, ((const SHEN_BYTE *)(g_activeSaveFile)) + 0x680, 0x180);
            } else if (status == -4 && SAVE_GetFreeBlocks() >= 80) {
                status = 100;
            }
        } else if (!status) {
            status = 100;
        }
        break;
    case 11:
        SAVE_InitializeFile(file);
        SAVE_WriteSystemFile(g_activeSaveFile);
        status = 0;
        SetFileAvailable(1);
        break;
    default:
        status = SAVE_GetStorageStatus();
        break;
    }
    switch (status) {
    case -3:
        if ((*row)[11] >= 0)
            next = (*row)[11];
        break;
    case -1:
        if ((*row)[10] >= 0)
            next = (*row)[10];
        break;
    case -4:
        if (SAVE_GetFreeBlocks() < 80) {
            if ((*row)[12] >= 0)
                next = (*row)[12];
        } else if ((*row)[13] >= 0) {
            next = (*row)[13];
        }
        break;
    case -6:
        if ((*row)[14] >= 0)
            next = (*row)[14];
        break;
    case 0:
        if ((*row)[15] >= 0)
            next = (*row)[15];
        break;
    case 100:
        if ((*row)[16] >= 0)
            next = (*row)[16];
        break;
    default:
        break;
    }
    ++data->stateFrame;
    if (data->stateIndex != next) {
        data->transitionByte = 0;
        data->stateIndex = next;
        data->stateFrame = 0;
        if (next == 99 || next == 98) {
            data->displayModuleFlow = SAVE_FadeOutDisplayModule;
            if (next == 99)
                data->closeAsAccepted = 0;
            else
                data->closeAsAccepted = 1;
            SetDiscTrayProcessing(1);
            SetSoftResetProcessing(1);
        }
    }
}

void SAVE_FadeOutDisplayModule(SaveTaskData *data) {
    SAVE_ShowWarning(0, 0);
    if (g_saveDisplayModuleState == 7) {
        data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
        return;
    }
    ++data->stateFrame;
    if (!(data->fadeAlpha > 15.0f) || data->stateFrame >= 45) {
        data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
        data->stateFrame = 0;
    }
    data->fadeAlphaTarget = 0;
}

void SAVE_DrawDisplayModule(SaveTaskData *data, int32_t message) {
    OriginalStrip strip;
    char text[80];
    const float *coordinates;
    const SaveSlotHeader *slot = g_activeSaveFile->slots;
#if !SAVE_JP_RESUME
    if (!g_framePresentationPermission)
        return;
#endif
    coordinates = &kSaveDiscTextureCoordinates[g_actNumber];
    switch (message) {
    case 0:
        SAVE_DrawPromptArtwork(0);
        break;
    case 1:
        SAVE_ShowWarning(1, 0);
        break;
    case 2:
#if SAVE_JP_RESUME
        {
            const uint8_t *textLine;
            g_saveDisplayInitScale = 1.19999995f;
            DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 623, 100);
            textLine = data->promptText + (GetLanguage() ? 523 : 442);
            SAVE_DrawEncodedText(320 - (SAVE_MeasureEncodedText(textLine, 0) >> 1), 318, textLine, 0);
        }
#else
        g_saveDisplayInitScale = 1.3f;
        DrawBorderedRectangle(320.0f, 330.0f, 6.9f, 0x3b00008cU, 0xff4040c0U, 548, 104);
        SAVE_DrawGlyph(115, 316, &kSaveSpriteGlyphs[14], 0);
        SAVE_DrawGlyph(452, 316, &kSaveSpriteGlyphs[12], 0);
#endif
        g_saveDisplayInitScale = 1.0f;
        break;
    case 3:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(1);
        break;
    case 10:
        SAVE_ShowWarning(6, 0);
        break;
    case 4:
        SAVE_ShowWarning(18, 0);
        break;
    case 5:
        SAVE_ShowWarning(15, 0);
        break;
    case 6:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(2);
        break;
    case 7:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(6);
        break;
    case 8:
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(7);
        break;
    case 9: {
        int32_t y;
        int32_t index;
        SAVE_ShowWarning(0, 0);
        SAVE_DrawPromptArtwork(3);
        y = 48;
        ++slot;
        for (index = 1; index < 4; ++index, ++slot) {
#if !SAVE_JP_RESUME
            int32_t iconY;
#endif
#if defined(SHENMUE_S1_SHC)
            uint32_t fill, border;

            if (index != data->flowActive) {
                fill = 0x3b00008cU;
                border = 0xff4040c0U;
            } else {
                fill = 0x3b8c0000U;
                border = 0xffc04040U;
            }
#else
            const uint32_t fill = index == data->flowActive ? 0x3b8c0000U : 0x3b00008cU;
            const uint32_t border = index == data->flowActive ? 0xffc04040U : 0xff4040c0U;
#endif
#if SAVE_JP_RESUME
            DrawBorderedRectangle(320.0f, (float)(y + 43), 6.9f, fill, border, 480, 86);
            sprintf(text, "bfb%1d", (int)index);
            SAVE_DrawEncodedText(107, (int32_t)((float)y + 3.199997f), (const uint8_t *)"IC", 2);
            SAVE_DrawEncodedText(94, (int32_t)((float)y + 21.199997f), (const uint8_t *)text, 1);
            if (slot->saveCount) {
                const SaveSlotDateTime *game = &slot->gameTime;
                const SaveSlotDateTime *system = &slot->systemTime;
                int year;
                sprintf(text, "DK%2d", (int)slot->actNumber);
                SAVE_DrawEncodedText(220, (int32_t)((float)y + 8.199997f), (const uint8_t *)text, 1);
                sprintf(text, "GA%s   1 9%2d%2d /%2d%2d /%2d%2d   %c%2d :%2d%2d", GetLanguage() ? "  D1" : "D0",
                    game->year / 10, game->year % 10, game->month / 10, game->month % 10, game->day / 10, game->day % 10,
                    game->hours / 10 ? game->hours / 10 + '0' : 'a', game->hours % 10, game->minutes / 10, game->minutes % 10);
                SAVE_DrawEncodedText(220, (int32_t)((float)(y + 22) + 10.199997f), (const uint8_t *)text, 1);
                year = system->year;
                sprintf(text, "SA%s  %2d%2d%2d%2d /%2d%2d /%2d%2d   %c%2d :%2d%2d", GetLanguage() ? "  D1" : "D0",
                    year / 1000, (year / 100) % 10, (year / 10) % 10, year % 10, system->month / 10, system->month % 10,
                    system->day / 10, system->day % 10, system->hours / 10 ? system->hours / 10 + '0' : 'a',
                    system->hours % 10, system->minutes / 10, system->minutes % 10);
                SAVE_DrawEncodedText(220, (int32_t)((float)(y + 44) + 10.199997f), (const uint8_t *)text, 1);
                if (slot->saveState == 6) {
                    SAVE_DrawEncodedText(418, (int32_t)((float)y + 10.199997f), (const uint8_t *)"CL", 1);
                    SAVE_DrawEncodedText(474, (int32_t)((float)y + 10.199997f), (const uint8_t *)"DT", 1);
                } else if (slot->saveState == 4) {
                    SAVE_DrawEncodedText(413, (int32_t)((float)y + 10.199997f), (const uint8_t *)"ST", 1);
                    SAVE_DrawEncodedText(474, (int32_t)((float)y + 10.199997f), (const uint8_t *)"DT", 1);
                }
            } else {
                SAVE_DrawEncodedText(252, (int32_t)((float)y + 21.199997f), (const uint8_t *)"EY", 1);
            }
#else
            DrawBorderedRectangle(320.0f, ((float)(y + 43)), 6.9f, fill, border, 484, 86);

            sprintf(text, "bfb%1d", ((int)(index)));
            SAVE_DrawEncodedText(107, ((int32_t)((float)y + 3.199997f)), ((const uint8_t *)("IC")), 2);
            iconY = ((int32_t)((float)y + 21.199997f));
            SAVE_DrawEncodedText(94, iconY, ((const uint8_t *)("bf")), 1);
            SAVE_DrawEncodedText(168, iconY, ((const uint8_t *)(text + 2)), 1);
            if (slot->saveCount) {
                const SaveSlotDateTime *system;
                int year;
                SAVE_DrawGlyph(220, ((int32_t)((float)y + 7.199997f)), &kSaveSpriteGlyphs[20], 1);
                SAVE_DrawGlyph(292, ((int32_t)((float)y + 8.199997f)), &kSaveSpriteGlyphs[26 + slot->actNumber], 1);
                sprintf(text, "  M%X . %c%2d , 1 9%2d%2d   %c%2d :%2d%2d", (unsigned)slot->gameTime.month,
#if defined(SHENMUE_S1_SHC)
                    slot->gameTime.day >= 10 ? slot->gameTime.day / 10 + '0' : 'a',
#else
                    slot->gameTime.day < 10 ? 'a' : slot->gameTime.day / 10 + '0',
#endif
                    slot->gameTime.day % 10, slot->gameTime.year / 10, slot->gameTime.year % 10, slot->gameTime.hours / 10 ? slot->gameTime.hours / 10 + '0' : 'a',
                    slot->gameTime.hours % 10, slot->gameTime.minutes / 10, slot->gameTime.minutes % 10);
                SAVE_DrawEncodedText(320, ((int32_t)(((float)(y + 24)) + 10.199997f)), ((const uint8_t *)(text)), 1);
                system = &(slot->systemTime);
                year = system->year;
                sprintf(text, "  M%X . %c%2d ,%2d%2d%2d%2d   %c%2d :%2d%2d", ((unsigned)(system->month)), system->day >= 10 ? system->day / 10 + '0' : 'a',
                    system->day % 10, year / 1000, (year - (year / 1000) * 1000) / 100, (year - (year / 100) * 100) / 10, year % 10,
                    system->hours / 10 ? system->hours / 10 + '0' : 'a', system->hours % 10, system->minutes / 10, system->minutes % 10);
                SAVE_DrawEncodedText(320, ((int32_t)(((float)(y + 48)) + 10.199997f)), ((const uint8_t *)(text)), 1);
                if (slot->saveState == 6) {
                    SAVE_DrawEncodedText(440, ((int32_t)((float)y + 7.199997f)), ((const uint8_t *)("CL")), 1);
                } else if (slot->saveState == 4) {
                    SAVE_DrawEncodedText(439, ((int32_t)((float)y + 7.199997f)), ((const uint8_t *)("ST")), 1);
                }
            } else {
                int32_t emptyY;
                const float savedScale = g_saveDisplayInitScale;
                g_saveDisplayInitScale = 1.19999995f;
                emptyY = ((int32_t)(SHEN_FMA(g_saveDisplayInitScale, ((float)y - (float)y) + 0.0f, (float)y) + 29.199997f));
                SAVE_DrawEncodedText(227, emptyY, ((const uint8_t *)("EY")), 1);
                g_saveDisplayInitScale = savedScale;
            }
#endif
            y = ((int32_t)(((float)(y)) + 94.399994f));
        }
        break;
    }
    case 12:
        SAVE_DrawPromptArtwork(5);
        break;
    case 11:
        SAVE_DrawPromptArtwork(4);
        break;
    case 13:
        SAVE_ShowWarning(23, data->transitionByte ? 0 : 1);
        break;
    case 15:
        SAVE_ShowWarning(2, 0);
        break;
    case 16:
        SAVE_ShowWarning(9, 0);
        break;
    case 17:
        SAVE_ShowWarning(14, 0);
        break;
    case 18:
        SAVE_ShowWarning(3, 0);
        break;
    case 19:
        SAVE_ShowWarning(13, data->transitionByte ? 0 : 1);
        break;
    case 21:
        SAVE_ShowWarning(8, 0);
        break;
    case 20:
        break;
    case 22:
        SAVE_ShowWarning(27, 0);
        break;
    case 14:
        SAVE_ShowWarning(7, 0);
        break;
    case 23:
        SAVE_ShowWarning(19, data->transitionByte ? 0 : 1);
        break;
    case 26:
        SAVE_ShowWarning(25, 0);
        break;
    case 27:
        SAVE_ShowWarning(26, 0);
        break;
    case 28:
        SAVE_ShowWarning(28, 0);
        break;
    case 24: {
        const float *discCoordinates = coordinates;
        const uint32_t language = GetLanguage();
        SAVE_ShowWarning(0, 0);

        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        UILayout_BuildQuad(&strip, 5, 320, 240, 512, 512, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[0], 7.95f);
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->normalizedY1 = discCoordinates[0];
        (&strip)->normalizedX2 = 0.0f;
        ++discCoordinates;
        (&strip)->normalizedY2 = discCoordinates[0];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, kSaveDiscFirstX[language], kSaveDiscFirstY[language], 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        (&strip)->normalizedY1 = discCoordinates[0];
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = discCoordinates[1];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, kSaveDiscSecondX[language], kSaveDiscSecondY[language], 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        break;
    }
    case 25: {
        const float *discCoordinates = coordinates + 1;
        SAVE_ShowWarning(0, 0);

        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        UILayout_BuildQuad(&strip, 5, 320, 240, 512, 512, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[1], 7.95f);
        (&strip)->flags = 0;
        (&strip)->corner0 = 0xffffffffU;
        (&strip)->vertexCount = 0;
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY1 = 0.0f;
        (&strip)->normalizedX3 = 1.0f;
        (&strip)->normalizedY2 = 1.0f;
        *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
        (&strip)->normalizedY1 = discCoordinates[0];
        (&strip)->normalizedX2 = 0.0f;
        (&strip)->normalizedY2 = discCoordinates[1];
        (&strip)->normalizedX3 = 1.0f;
        UILayout_BuildQuad(&strip, 0, 517, 153, 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        UILayout_BuildQuad(&strip, 0, 358, 326, 21, 32, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, data->discSurfaceSlots[2], 21.0f);
        break;
    }
    }
}

#if SHENMUE_IS_S1
void SAVE_SetDataAvailable2(int32_t value) {
    SetFileAvailable(value);
}
#endif

#if SHENMUE_IS_S1
int32_t SAVE_GetDataAvailable() {
    return g_saveDataAvailable;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SAVE_SetDataAvailable3(int32_t value) {
    g_saveDataAvailable = value;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SAVE_GetDataAvailable2() {
    return g_saveDataAvailable;
}
#endif

int32_t SAVE_GetDisplayModuleState() {
    return g_saveDisplayModuleState;
}

#endif

const SHEN_ARRAY(SaveDisplayRow, 25, kSaveGridRows) = {SHEN_ARRAY_BEGIN{38, 0, 0, 0, 1, 0, 0, 9, -1, -1, 1, 9, 10, 1, 1, 1, 1, 0, 0, 0},
    {38, 0, 0, 0, 0, 0, 2, 0, 2, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 1, 0, 0, 9, -1, -1, 8, 9, 10, 11, 14, 3, 13, 0, 0, 0},
    {38, 0, 0, 0, 1, 0, 0, 2, 4, 5, 8, -1, -1, -1, -1, -1, -1, 0, 0, 0}, {38, 0, 0, 0, 2, 0, 2, 0, 5, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 3, 2, 0, 5, -1, -1, 22, 14, 14, 14, 14, 6, -1, 0, 0, 0}, {0, 8, 0, 0, 3, 2, 0, 0, -1, -1, 22, 14, 14, 14, 14, 7, -1, 0, 0, 0},
    {0, 8, 0, 0, 6, 3, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, 1, 1, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 12, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 3, 2, 0, 5, -1, -1, 14, 14, 14, 14, 14, 6, -1, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 5, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 15, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 18, 19, 20, 21, 14, 16, 16, 0, 0, 0}, {0, 8, 0, 0, 3, 2, 0, 6, -1, -1, 18, 19, 20, 21, 14, 17, -1, 0, 0, 0},
    {0, 8, 0, 0, 3, 2, 0, 0, -1, -1, 18, 19, 20, 21, 14, 7, -1, 0, 0, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 22, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 16, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 23, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 18, 19, 20, 21, 14, 24, 24, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 15, 22, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 29, kScriptedRows) = {SHEN_ARRAY_BEGIN{4, 0, 0, 0, 24, 0, 5, 0, 1, 0, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 1, 0, 0, 9, -1, -1, 10, 11, 12, 26, 2, 2, 22, 0, 0, 0}, {38, 0, 0, 0, 9, 0, 1, 0, 3, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 12, 0, 2, 0, 5, 2, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 11, 0, 2, 0, 5, 2, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 10, 11, 12, 13, 14, 6, 6, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 5, -1, -1, 23, 14, 14, 14, 14, 7, -1, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 23, 14, 14, 14, 14, 8, -1, 0, 0, 0}, {0, 8, 0, 0, 14, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 9, -1, 1, 1, 0},
    {0, 8, 0, 0, 25, 0, 0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 0, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 6, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 15, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 18, 19, 20, 21, 14, 16, 16, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, 18, 19, 20, 21, 14, 17, -1, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 18, 19, 20, 21, 14, 8, -1, 0, 0, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 23, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 16, 14, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 23, 0, 3, 0, 2, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 22, 4, 5, 0, 24, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 18, 19, 20, 21, 23, 25, 25, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 15, 23, 18, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 9, 0, 1, 0, 27, 0, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 10, 11, 12, 13, 14, 6, 6, 0, 0, 0}, {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 10, 11, 12, 13, 14, 6, 6, 0, 0, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 32, kDefaultRows) = {SHEN_ARRAY_BEGIN{38, 0, 0, 0, 1, 0, 0, 9, -1, -1, 8, 9, 10, 29, 1, 1, 25, 0, 0, 0},
    {38, 0, 0, 0, 9, 0, 1, 0, 2, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 12, 0, 2, 0, 4, 1, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 11, 0, 2, 0, 4, 1, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 8, 9, 10, 11, 12, 5, 5, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 5, -1, -1, 26, 12, 12, 12, 12, 6, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 26, 12, 12, 12, 12, 7, -1, 0, 0, 0},
    {0, 8, 0, 0, 14, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 99, -1, 1, 1, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 23, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 13, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 1, 2, 0, 4, -1, -1, 17, 18, 19, 20, 12, 14, 14, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, 17, 18, 19, 20, 12, 15, -1, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 17, 18, 19, 20, 12, 16, -1, 0, 0, 0}, {0, 8, 0, 0, 14, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 99, -1, 1, 1, 0},
    {2, 0, 0, 0, 15, 0, 4, 0, -1, 26, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 24, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 5, 99, 8, 9, 10, 11, 12, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 23, 0, 3, 0, 14, 12, 17, 18, 19, 20, 12, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 10, 2, 0, 5, -1, -1, 12, 12, 12, 12, 12, 6, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, 17, 18, 19, 20, 12, 15, -1, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 1, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 27, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 17, 18, 19, 20, 26, 28, 28, 0, 0, 0}, {38, 0, 0, 0, 23, 0, 3, 0, 13, 26, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 9, 0, 1, 0, 30, 99, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 8, 9, 10, 11, 12, 5, 5, 0, 0, 0},
    {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 8, 9, 10, 11, 12, 5, 5, 0, 0, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 30, kSaveProgressRows) = {SHEN_ARRAY_BEGIN{38, 0, 0, 0, 1, 0, 0, 9, -1, -1, 8, 9, 10, 1, 1, 1, 25, 0, 0, 0},
    {38, 0, 0, 0, 9, 0, 1, 0, 2, 26, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 12, 0, 2, 0, 4, 1, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 11, 0, 2, 0, 4, 1, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 8, 9, 10, 11, 12, 5, 5, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 5, -1, -1, 27, 12, 12, 12, 12, 6, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 27, 12, 12, 12, 12, 7, -1, 0, 0, 0},
    {0, 8, 0, 0, 14, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 99, -1, 1, 1, 0}, {2, 0, 0, 0, 15, 0, 4, 0, -1, 26, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 17, 0, 4, 0, -1, 26, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 18, 0, 4, 0, -1, 26, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 19, 0, 3, 0, 23, 26, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 13, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 1, 2, 0, 4, -1, -1, 17, 18, 19, 20, 12, 14, 14, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, 17, 18, 19, 20, 12, 15, -1, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 17, 18, 19, 20, 12, 16, -1, 0, 0, 0}, {0, 8, 0, 0, 14, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 99, -1, 1, 1, 0},
    {2, 0, 0, 0, 15, 0, 4, 0, -1, 27, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 24, 12, 17, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 5, 0, 8, 9, 10, 11, 12, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 23, 0, 3, 0, 14, 12, 17, 18, 19, 20, 12, -1, -1, 0, 1, 0},
    {0, 8, 0, 0, 10, 2, 0, 5, -1, -1, 12, 12, 12, 12, 12, 6, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, -1, -1, -1, -1, -1, 15, -1, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 1, 26, 8, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 13, 0, 3, 0, 99, 0, -1, -1, -1, -1, -1, -1, 0, 0, 1, 0},
    {4, 0, 0, 0, 22, 4, 5, 0, 28, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 17, 18, 19, 20, 27, 29, 29, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 13, 27, 17, 18, 19, 20, 27, -1, -1, 0, 1, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 21, kTitleLoadRows) = {SHEN_ARRAY_BEGIN{38, 0, 0, 0, 7, 0, 2, 0, 98, 1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 8, 0, 2, 0, 2, 99, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 5, 6, 7, 8, 9, 3, 17, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 7, -1, -1, 18, -1, -1, -1, -1, 4, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 18, 9, 9, 9, 9, 99, -1, 0, 0, 0},
    {2, 0, 0, 0, 15, 0, 4, 0, -1, 1, -1, -1, -1, -1, -1, -1, 0, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 1, 5, -1, -1, -1, -1, -1, 0, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 1, 5, -1, -1, -1, -1, -1, 0, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 3, 1, 5, -1, -1, -1, -1, -1, 0, 0, 1, 0},
    {4, 0, 0, 0, 22, 4, 5, 0, 10, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 2, 0, 4, -1, -1, 13, 14, 15, 16, 9, 11, 11, 0, 0, 0},
    {0, 8, 0, 0, 10, 2, 0, 6, -1, -1, 13, 14, 15, 16, 9, 12, -1, 0, 0, 0}, {0, 8, 0, 0, 10, 2, 0, 0, -1, -1, 13, 14, 15, 16, 9, 99, -1, 0, 0, 0},
    {2, 0, 0, 0, 15, 0, 4, 0, -1, 18, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 9, 13, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 9, 13, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 11, 9, 13, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 3, 1, 10, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 22, 4, 5, 0, 19, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 1, 2, 0, 4, -1, -1, 13, 14, 15, 16, 18, 20, 20, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 10, 18, 13, -1, -1, -1, -1, -1, -1, 0, 1, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 12, kVariant8Rows) = {SHEN_ARRAY_BEGIN{0, 8, 0, 0, 1, 5, 0, 4, -1, -1, 3, 4, 5, 6, 7, 1, 1, 0, 0, 0},
    {0, 8, 0, 0, 26, 5, 0, 6, -1, -1, 3, 4, 5, 6, 7, 2, -1, 0, 0, 0}, {0, 8, 0, 0, 26, 5, 0, 0, -1, -1, 3, 4, 5, 6, 7, 99, -1, 0, 0, 0},
    {2, 0, 0, 0, 16, 0, 4, 0, -1, 9, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 8, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 8, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 1, 8, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 21, 7, 4, 0, -1, 8, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {4, 0, 0, 0, 27, 7, 5, 0, 0, -1, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {4, 0, 0, 0, 27, 7, 5, 0, 10, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 5, 0, 4, -1, -1, 3, 4, 5, 6, 7, 11, 11, 0, 0, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 1, 9, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0} SHEN_ARRAY_END};

const SHEN_ARRAY(SaveDisplayRow, 12, kVariant9Rows) = {SHEN_ARRAY_BEGIN{0, 8, 0, 0, 1, 2, 0, 9, -1, -1, 3, 4, 5, 1, 7, 1, 1, 0, 0, 0},
    {0, 8, 0, 0, 4, 2, 0, 11, -1, -1, 3, 4, 5, 6, 7, 2, -1, 0, 0, 0}, {0, 8, 0, 0, 4, 2, 0, 0, -1, -1, 3, 4, 5, 6, 7, 9, -1, 0, 0, 0},
    {2, 0, 0, 0, 15, 0, 4, 0, -1, 10, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {2, 0, 0, 0, 17, 0, 4, 0, -1, 10, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 18, 0, 4, 0, -1, 10, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {38, 0, 0, 0, 19, 0, 3, 0, 1, 10, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {2, 0, 0, 0, 21, 4, 4, 0, -1, 10, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0}, {0, 8, 0, 0, 1, 1, 0, 4, -1, -1, 3, 4, 5, 1, 7, 11, 11, 0, 0, 0},
    {0, 8, 0, 0, 5, 3, 6, 0, -1, -1, -1, -1, -1, -1, -1, 99, -1, 0, 1, 0}, {4, 0, 0, 0, 28, 4, 5, 0, 8, -1, -1, -1, -1, -1, -1, -1, -1, 0, 1, 0},
    {38, 0, 0, 0, 23, 0, 3, 0, 1, 10, 3, -1, -1, -1, -1, -1, -1, 0, 1, 0} SHEN_ARRAY_END};
const SaveDisplayRow *const kSaveDisplayRowTables[7] = {
    &kSaveGridRows[0], &kTitleLoadRows[0], &kDefaultRows[0], &kScriptedRows[0], &kSaveProgressRows[0], &kVariant8Rows[0], &kVariant9Rows[0]};
