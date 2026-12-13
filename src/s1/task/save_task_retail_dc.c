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
#if MATCHING
#define SAVE_PLACE_STRIP(s, l, t, r, b) ((void (*)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t))aspect_ratio_2)(s, l, t, r, b)
#else
#define SAVE_PLACE_STRIP(s, l, t, r, b) aspect_ratio_2(s, l, t, r, b, 0)
#endif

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
SHEN_BYTE g_saveReadBuffer[512] = SHEN_ZERO;

void SAVE_SetScreenFlag(int32_t flag) {
    g_saveScreenFlag = flag;
}

void SAVE_IdleDisplayTask(SaveTaskData *unused0) {
}

void SAVE_Callback(TaskData *unused0) {
    g_saveTaskData->inputCapture = g_saveTaskData->mode ? nullptr : AllocateClearedPADCEntry();
    HLib_SetCurrentTaskMainCallback(SAVE_Callback_0);
}

void SAVE_Callback_0(TaskData *data) {
    g_saveTaskData->completionCallback(((SaveTaskData *)(data)));
}

void Save_CompletionTaskCallback(SaveTaskData *data) {
    float blend;
    data->inputState = data->mode ? &g_inputState.slots[0] : PADC_GetInput(data->inputCapture);
    data->displayModuleFlow(data);
    blend = g_saveDisplayModuleState == 7 ? 0.06999999f : 0.2f;
    data->fadeAlpha = SHEN_FMA(blend, ((float)(data->fadeAlphaTarget)) - data->fadeAlpha, data->fadeAlpha);
    if (data->fadeAlpha < 0.0f)
        data->fadeAlpha = 0.0f;
    if (data->fadeAlpha > 255.0f)
        data->fadeAlpha = 255.0f;
    if (g_framePresentationPermission) {
        OriginalStrip strip;
        strip.flags = 0;
        strip.corner0 = 0xffffffffU;
        strip.vertexCount = 0;
        strip.normalizedX2 = 0.0f;
        strip.normalizedY1 = 0.0f;
        strip.normalizedX3 = 1.0f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedY3 = 0.0f;
        strip.corner0 = ((uint32_t)(((int32_t)(data->fadeAlpha)))) << 24U;
        AdjustAspectRatioMatrix(&strip, 0, 0, 0, 640, 480, 0);
        strip.flags |= 0x400U;
        DrawOriginalStrip(&strip, 6.0f);
    }
    WARN_SetShowColour(0);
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
        if (!SAVE_LoadDisplayModuleSprites(1)) {
            data->displayModuleFlow = SAVE_CloseDisplayModuleFlow;
            return;
        }
        SAVE_SetOrEnqueueUiStateBits(4);
        data->flowFrame = 0;
        data->fadeInAlpha = 0;
        data->stateIndex = 0;
        data->displayModuleFlow = SAVE_UpdateDisplayModuleStateMachine;
        return;
    case 7:
        if (!SAVE_LoadDisplayModuleSprites(2)) {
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
    if (g_framePresentationPermission) {
        OriginalStrip strip;
        strip.flags = 0;
        strip.corner0 = 0xffffffffU;
        strip.vertexCount = 0;
        strip.normalizedX2 = 0.0f;
        strip.normalizedY1 = 0.0f;
        strip.normalizedX3 = 1.0f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedY3 = 0.0f;
        strip.corner0 = ((uint32_t)(g_saveTaskData->fadeInAlpha)) << 24U;
        AdjustAspectRatioMatrix(&strip, 0, 0, 0, 640, 480, 0);
        strip.flags |= 0x400U;
        DrawOriginalStrip(&strip, 16.0f);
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
    if (g_framePresentationPermission) {
        OriginalStrip strip;
        strip.flags = 0;
        strip.corner0 = 0xffffffffU;
        strip.vertexCount = 0;
        strip.normalizedX2 = 0.0f;
        strip.normalizedY1 = 0.0f;
        strip.normalizedX3 = 1.0f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedY3 = 0.0f;
        strip.corner0 = 0xff000000U;
        AdjustAspectRatioMatrix(&strip, 0, 0, 0, 640, 480, 0);
        strip.flags |= 0x400U;
        DrawOriginalStrip(&strip, 16.0f);
    }
    njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
    if (!g_saveTaskData->closeAsAccepted)
        HLib_UpdateTaskQueue(SYSTEM_MODULE_VALUE(Display), 0);
}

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

#if SHENMUE_IS_S1
void SAVE_SetDataAvailable2(int32_t value) {
    g_saveDataAvailable = value;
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

int32_t SAVE_UpdateConfirmation(int32_t showPrompt) {
    SAVE_SetOrEnqueueUiStateBits(38);
    if (showPrompt) {
        if (g_saveDisplayModuleState != 7) {
            SAVE_ShowWarning(20, g_saveTaskData->transitionByte ? 0 : 1);
        } else {
            if (g_framePresentationPermission) {
                OriginalStrip strip;
                (&strip)->flags = 0;
                (&strip)->corner0 = 0xffffffffU;
                (&strip)->vertexCount = 0;
                (&strip)->normalizedX2 = 0.0f;
                (&strip)->normalizedY1 = 0.0f;
                (&strip)->normalizedX3 = 1.0f;
                (&strip)->normalizedY2 = 1.0f;
                *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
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
            shenExecuteAICACommand(0x500ab, 0, 0);
        g_saveTaskData->transitionByte = 1;
    } else if (g_saveTaskData->inputState->pressedPriority & 0x8000U) {
        if (g_saveTaskData->transitionByte)
            shenExecuteAICACommand(0x500ab, 0, 0);
        g_saveTaskData->transitionByte = 0;
    } else if (g_saveTaskData->inputState->pressedPriority & 0x400U) {
        shenExecuteAICACommand(g_saveTaskData->transitionByte ? 0x500ab : 0x100ab, 0, 0);
        return 1;
    } else if (g_saveTaskData->inputState->pressedPriority & 0x200U) {
        g_saveTaskData->transitionByte = 0;
        shenExecuteAICACommand(0x100ab, 0, 0);
        return 1;
    }
    return 0;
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
    return g_saveScreenFlag;
}

int32_t SAVE_LoadDisplayModuleSprites(int32_t kind) {
    size_t slotIndex;
    int32_t *slot;
    g_saveTaskData->transitionByte = 0;
    for (slotIndex = 0; slotIndex < sizeof(g_saveTaskData->surfaceSlots) / sizeof((g_saveTaskData->surfaceSlots)[0]); ++slotIndex) {
        slot = &(g_saveTaskData->surfaceSlots)[slotIndex];
        *slot = -1;
    }
    g_saveTaskData->spriteWork[0] = ((SHEN_BYTE *)(g_saveTaskData));
    g_saveTaskData->spriteWork[1] = ((SHEN_BYTE *)(g_saveTaskData)) + 0x1b0;
    g_saveTaskData->spriteWork[2] = ((SHEN_BYTE *)(g_saveTaskData)) + 0x32a;
    if (kind == 1) {
        void *sprite = ReadFile("sprite", "RESUME02.SPR", SHEN_NAME_VALUE(TASK_RESUME));
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[1] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[1] < 0)
            return 0;
        sprite = ReadFile("sprite", "RESUME03.SPR", SHEN_NAME_VALUE(TASK_RESUME));
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[2] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[2] < 0)
            return 0;
    } else if (kind == 0) {
        void *const sprite = ReadFile("sprite", "RESUME00.SPR", SHEN_NAME_VALUE(TASK_RESUME));
        if (!sprite)
            return 0;
        g_saveTaskData->surfaceSlots[0] = LoadTEXN(sprite);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
        if (g_saveTaskData->surfaceSlots[0] < 0)
            return 0;
    } else {
        void *const sprite = LoadGzippedSpriteIntoHeapMem("misc", "BATTLE.GZ", TASK_RESUME);
        if (!sprite)
            return 0;
        LoadSpriteTextureList(sprite, g_saveTaskData->surfaceSlots);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
    }
    for (slotIndex = 0; slotIndex < sizeof(g_saveTaskData->discSurfaceSlots) / sizeof((g_saveTaskData->discSurfaceSlots)[0]); ++slotIndex) {
        slot = &(g_saveTaskData->discSurfaceSlots)[slotIndex];
        *slot = -1;
    }
    if (g_saveDisplayModuleState == 4) {
        void *sprite;
        uint32_t bytes;
        g_saveDiscChangeSprite[7] = ((char)('0' + GetLanguage()));
        sprite = ReadFile("sprite", g_saveDiscChangeSprite, SHEN_NAME_VALUE(TASK_SAVE));
        bytes = ((uint32_t)(shenOpenFile("sprite", g_saveDiscChangeSprite)));
        LoadSpriteTextureListSized(sprite, bytes, g_saveTaskData->discSurfaceSlots);
        HLib_FreeTaskDataDefault(((TaskData *)(sprite)));
    }
    return 1;
}

extern const SaveDisplayRow *const kSaveDisplayRowTables[7];

void SAVE_UpdateDisplayModuleStateMachine(SaveTaskData *data) {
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
        shenExecuteAICACommand(0x1100ab, 0, 0);
    skip = (*row)[kRowSkipCycles];
    SetDiscTrayProcessing(skip);
    SetSoftResetProcessing(skip);
    switch ((*row)[kRowLcdm]) {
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
        lcdmInit(data->stateFrame < 46 ? (GetLanguage() ? 6 : 7) : 0);
        break;
    case 4:
        lcdmInit(GetLanguage() ? 8 : 9);
        break;
    case 5:
        lcdmInit(GetLanguage() ? 10 : 11);
        break;
    case 6:
        lcdmInit(data->stateFrame < 46 ? (GetLanguage() ? 12 : 7) : 0);
        break;
    case 7:
        lcdmInit(GetLanguage() ? 13 : 9);
        break;
    default:
        break;
    }

    SAVE_SetOrEnqueueUiStateBits(*((const int32_t *)(row)));
    SAVE_DrawDisplayModule(data, (*row)[4]);
    switch ((*row)[kRowAction]) {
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
            shenExecuteAICACommand(0x100ab, 0, 0);
            next = (*row)[kRowCancel];
        }
        break;
    case 5:
        if (data->inputState->pressedPriority & 0x400U) {
            shenExecuteAICACommand(0x500ab, 0, 0);
            next = (*row)[kRowAccept];
        }
        break;
    case 1:
        if (data->inputState->pressedPriority & 0x1000U) {
            shenExecuteAICACommand(0x200ab, 0, 0);
            if (--data->flowActive < 1)
                data->flowActive = 3;
        } else if (data->inputState->pressedPriority & 0x2000U) {
            shenExecuteAICACommand(0x200ab, 0, 0);
            if (++data->flowActive > 3)
                data->flowActive = 1;
        }
        if (data->inputState->pressedPriority & 0x400U) {
            shenExecuteAICACommand(0x500ab, 0, 0);
            next = g_activeSaveFile->slots[data->flowActive].saveCount ? (*row)[kRowAccept] : (*row)[kRowAccept] + 1;
        } else if (data->inputState->pressedPriority & 0x200U) {
            shenExecuteAICACommand(0x100ab, 0, 0);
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
        g_saveDataAvailable = 1;
        SAVE_InitializeFile(g_activeSaveFile);
        SAVE_WriteSystemFile(g_activeSaveFile);
        status = 0;
        break;
    case 5: {
        SaveSlotHeader *const header = &file->slots[data->flowActive];
        SHEN_BYTE *const slotData = ((SHEN_BYTE *)(file)) + 0x800 + ((int16_t)(data->flowActive * 0x1800));
        SAVE_UpdateBookkeeping(file);
        SAVE_CaptureSlot(header, slotData, data->mode);
        SAVE_SelectSlot(data->flowActive);
        SAVE_WriteSystemFile(g_activeSaveFile);
        g_saveDataAvailable = 1;
        status = 0;
        break;
    }
    case 6:
    case 10:
        SAVE_WriteSystemFile(file);
        g_saveDataAvailable = 1;
        status = 0;
        break;
    case 7:
        SAVE_Capture70ManBattleStats(&file->accumulatedStats);
        SAVE_WriteSystemFile(g_activeSaveFile);
        g_saveDataAvailable = 1;
        status = 0;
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
        if (!g_saveDataAvailable) {
            if (!status)
                status = 100;
        } else if (!status && memcmp(((const SHEN_BYTE *)(g_activeSaveFile)) + 0x680, g_saveReadBuffer + 0x80, 0x180)) {
            status = 100;
            memcpy(g_saveReadBuffer + 0x80, ((const SHEN_BYTE *)(g_activeSaveFile)) + 0x680, 0x180);
        } else if (status == -4 && SAVE_GetFreeBlocks() >= 80) {
            status = 100;
        }
        break;
    case 11:
        SAVE_InitializeFile(file);
        SAVE_WriteSystemFile(g_activeSaveFile);
        g_saveDataAvailable = 1;
        status = 0;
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
