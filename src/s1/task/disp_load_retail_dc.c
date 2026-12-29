#include "shenmue_dc.h"
#include "s1/task/disp_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/input_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/warn_dc.h"
#include <string.h>
#define SYSTEM_MODULE_VALUE(name) name

int16_t g_displayLoadTextures[16] = {1, 3, 4, 5, 6, 6, 10, 10, 10, 68, 69, 70, 74, -1, -1, -1};
int16_t g_displayLoadChoiceTextures[2] = {93, 92};
int16_t g_displayBattleLoadTextures[3] = {10, 4, 98};
int16_t g_displayLoadSaveStateTextures[3] = {-1, -1, -1};
int16_t g_displayLoadGlyphs[90] = SHEN_ZERO;
int16_t g_displayLoadSlotIcons[9] = SHEN_ZERO;
DisplayTitleQuad g_displayLoadSaveStateQuads[3] = DISPLAY_LOAD_SAVE_STATE_QUADS;
int8_t g_displayLoadDecorationTextures[4] = {0, 88, 89, 90};
int32_t g_displayLoadConfirmationActive = 0;
int16_t g_displayLoadSaveCount = 0;
int16_t g_displayLoadSelection = 0;
int16_t g_displayLoadCancelSelected = 0;
int16_t g_displayLoadReturnToOptions = 0;
int32_t g_displayLoadWarningDelay = 0;
uint8_t g_displayLoad70ManBattle = 0;
int32_t g_displayLoadBlocked = 0;
BookkeepingListenerNode *g_displayLoadListener = nullptr;
const BookkeepingDisplayPrefix *g_displayLoadBookkeeping = nullptr;

void FreeAllTextureResources();
void DISP_UpdateLoadMenu(TaskData *taskData);
void DISP_UpdateLoadConfirmation(TaskData *taskData);
void DISP_WaitForLoadedSystemSave(TaskData *taskData);
void DISP_CommitLoad(TaskData *taskData);

void DISP_ResetLoadFooter() {
    int32_t index;
    for (index = 12; index < 16; ++index)
        g_displayLoadTextures[index] = -1;
    g_displayLoadTextures[12] = g_loadMenuJapaneseMode ? 75 : 74;
}

void DISP_CloseLoadMenu(TaskData *taskData) {
    const int32_t delay = --g_displayInputDelay;
    if (delay > 0)
        return;
    g_displayInputDelay = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (g_framePresentationPermission >= 0) {
        if (g_framePresentationPermission != 2)
            return;
    }
#endif
    g_displayLoadChoiceTextures[0] = 93;
    g_displayLoadChoiceTextures[1] = 92;
    g_displayLoadTextures[3] = 6;
    g_displayLoadTextures[4] = 6;
    g_displayLoadTextures[5] = 6;
    WRN_SetMessage(0, 0);
    DISP_ResetLoadFooter();
    g_displayLoadCancelSelected = 1;
    if (!((int16_t)(g_is70ManBattleLoad)) && g_displayLoadConfirmationActive) {
        g_displayLoadConfirmationActive = 0;
        HLib_SetCurrentTaskMainCallback(DISP_UpdateLoadMenu);
    } else {
        HPLG_UnregisterBookkeepingListener(g_displayLoadListener);
        g_displayInputDelay = 4;
        g_displayLoadDecorationTextures[1] = 88;
        if (!g_displayLoadReturnToOptions) {
            FreeAllTextureResources();
            DISP_LoadTitleSprites(0);
            DISP_ResetMainMenu();
            HLib_SetCurrentTaskMainCallback(SetIntroSceneInfo);
        } else {
            *((uint16_t *)(&g_displayMenuState)) = 1;
            HLib_SetCurrentTaskMainCallback(DISP_UpdateOptionsMenu);
        }
    }
}

void DISP_LoadSceneFromID(SystemModule module, int32_t scene, uint32_t area, uint32_t entry, int32_t slot) {
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    if (!LoadScene(slot)) {
        SOND_ExecuteAICACommand(0x800ab, 0, 0);
        WRN_SetMessage(12, 0);
        g_displayLoadBlocked = 1;
        g_displayLoadCancelSelected = 1;
        g_displayLoadChoiceTextures[0] = -1;
        g_displayLoadChoiceTextures[1] = -1;
        HLib_SetCurrentTaskMainCallback(DISP_UpdateLoadConfirmation);
        return;
    }
    g_sceneId = scene;
    g_areaId = area;
    g_entryPoint = entry;
    g_isOnMainMenu = 0;
    if (!slot) {
        g_activeSaveFile->slots[0].saveCount = 0;
        SAVE_OpenDisplayModule(8);
        HLib_SetCurrentTaskMainCallback(DISP_WaitForLoadedSystemSave);
    } else {
        FreeAllTextureResources();
        SOND_ExecuteAICACommand(0x1200a0, 2, 0);
        DISP_ApplySettings(0);
        HLib_UpdateTaskQueue(module, 0);
    }
}

void DISP_UpdateLoadConfirmation(TaskData *taskData) {
    const uint16_t input = g_inputState.slots[0].pressedPriority;
    if (!((int16_t)(g_is70ManBattleLoad))) {
        if (g_framePresentationPermission) {
            OriginalStrip strip;
            (&strip)->flags = 0;
            (&strip)->corner0 = 0xffffffff;
            (&strip)->vertexCount = 0;
            (&strip)->normalizedX2 = 0.0f;
            (&strip)->normalizedY1 = 0.0f;
            (&strip)->normalizedX3 = 1.0f;
            (&strip)->normalizedY2 = 1.0f;
            (&strip)->normalizedY3 = 0.0f;
            (&strip)->corner0 = 0x7f000000;
            PlaceScreenQuad(&strip, 0, 0, 0, 640, 480);
            (&strip)->flags |= 0x400;
            DrawOriginalStrip(&strip, -3.0f);
        }
    } else {
        if (--g_displayInputDelay > 0)
            return;
        g_displayInputDelay = 0;
    }
    if (!g_displayLoadBookkeeping->storageConnected) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        DISP_CloseLoadMenu(nullptr);
#else
        WRN_SetMessage(0, 0);
        if (--g_displayLoadWarningDelay < 0) {
            g_displayLoadWarningDelay = 0;
            WRN_SetMessage(9, 0);
        }
        if (!((int16_t)(g_is70ManBattleLoad)) && g_displayLoadConfirmationActive)
            DISP_CloseLoadMenu(nullptr);
#endif
    }
    if (g_displayLoadBookkeeping->storageConnected && !g_displayLoadBlocked) {
        if ((input & 0x8000U) && !g_displayLoadCancelSelected) {
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
            g_displayLoadCancelSelected = 1;
        } else if ((input & 0x4000U) && g_displayLoadCancelSelected) {
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
            g_displayLoadCancelSelected = 0;
        }
    }
    if (!g_displayLoadBlocked) {
        g_displayLoadChoiceTextures[0] = g_displayLoadCancelSelected ? 93 : 91;
        g_displayLoadChoiceTextures[1] = g_displayLoadCancelSelected ? 92 : 94;
    }
    if ((input & 0x200U) || ((input & 0x400U) && g_displayLoadCancelSelected)) {
        SOND_ExecuteAICACommand(g_displayLoadBlocked ? 0x100ab : 0x900ab, 0, 0);
        g_displayInputDelay = 4;
        WRN_SetMessage(0, 0);
        HLib_SetCurrentTaskMainCallback(DISP_CloseLoadMenu);
    } else if ((input & 0x400U) && !g_displayLoadCancelSelected && g_displayLoadBookkeeping->storageConnected) {
        const BookkeepingDisplaySlot *slot = &(g_displayLoadBookkeeping->slots[g_displayLoadSelection + 1]);
        if (!g_displayLoadReturnToOptions) {
            if (g_actNumber == slot->actNumber) {
                g_displayLoad70ManBattle = 0;
            } else {
                SOND_ExecuteAICACommand(0x800ab, 0, 0);
                WRN_SetMessage(17, slot->actNumber);
                g_displayLoadBlocked = 1;
                g_displayLoadCancelSelected = 1;
                g_displayLoadWarningDelay = 1;
                return;
            }
        } else {
            g_displayLoad70ManBattle = 1;
        }
        g_displayInputDelay = 2;
        HLib_SetCurrentTaskMainCallback(DISP_CommitLoad);
    }
}

void DISP_CommitLoad(TaskData *taskData) {
    int32_t selected;
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
    selected = g_displayLoadSelection;
    if (!g_displayLoad70ManBattle) {
        const BookkeepingDisplaySlot *slot = &(g_displayLoadBookkeeping->slots[selected + 1]);
        DISP_LoadSceneFromID(SYSTEM_MODULE_VALUE(Map), slot->scene, slot->area, slot->entry, selected + 1);
    } else {
        DISP_LoadSceneFromID(SYSTEM_MODULE_VALUE(Map), 3, SHEN_NAME_VALUE(AREA_MFBT), 99, selected + 1);
    }
}

void DISP_BuildLoadSlotGlyphs(int32_t first, SHEN_CONST BookkeepingDisplaySlot *slot) {
#if defined(SHENMUE_S1_SHC)
    int32_t tens;
#endif

    g_displayLoadGlyphs[first] = 77;
    g_displayLoadGlyphs[first + 1] = 85;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    g_displayLoadGlyphs[first + 4] = 87;
    g_displayLoadGlyphs[first + 7] = 87;
    g_displayLoadGlyphs[first + 12] = 86;
    g_displayLoadGlyphs[first + 19] = 87;
    g_displayLoadGlyphs[first + 22] = 87;
#else
    g_displayLoadGlyphs[first + 4] = 106;
    g_displayLoadGlyphs[first + 7] = 105;
    g_displayLoadGlyphs[first + 12] = 86;
    g_displayLoadGlyphs[first + 19] = 106;
    g_displayLoadGlyphs[first + 22] = 105;
#endif
    g_displayLoadGlyphs[first + 27] = 86;
    g_displayLoadGlyphs[first + 2] = ((int16_t)(slot->gameTime.year / 10 + 76));
    g_displayLoadGlyphs[first + 3] = ((int16_t)(slot->gameTime.year % 10 + 76));
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    g_displayLoadGlyphs[first + 5] = ((int16_t)(slot->gameTime.month / 10 + 76));
    g_displayLoadGlyphs[first + 6] = ((int16_t)(slot->gameTime.month % 10 + 76));
    g_displayLoadGlyphs[first + 8] = ((int16_t)(slot->gameTime.day / 10 + 76));
#elif defined(SHENMUE_S1_SHC)
    g_displayLoadGlyphs[first + 5] = ((int16_t)(slot->gameTime.month + 106));
    g_displayLoadGlyphs[first + 6] = -1;
    if ((tens = slot->gameTime.day / 10) > 0)
        g_displayLoadGlyphs[first + 8] = ((int16_t)(tens + 76));
#else
    g_displayLoadGlyphs[first + 5] = ((int16_t)(slot->gameTime.month + 106));
    g_displayLoadGlyphs[first + 6] = -1;
    if (slot->gameTime.day / 10 > 0)
        g_displayLoadGlyphs[first + 8] = ((int16_t)(slot->gameTime.day / 10 + 76));
#endif
    g_displayLoadGlyphs[first + 9] = ((int16_t)(slot->gameTime.day % 10 + 76));
#if defined(SHENMUE_S1_SHC)
    if ((tens = slot->gameTime.hours / 10) > 0)
        g_displayLoadGlyphs[first + 10] = ((int16_t)(tens + 76));
#else
    if (slot->gameTime.hours / 10 > 0)
        g_displayLoadGlyphs[first + 10] = ((int16_t)(slot->gameTime.hours / 10 + 76));
#endif
    g_displayLoadGlyphs[first + 11] = ((int16_t)(slot->gameTime.hours % 10 + 76));
    g_displayLoadGlyphs[first + 13] = ((int16_t)(slot->gameTime.minutes / 10 + 76));
    g_displayLoadGlyphs[first + 14] = ((int16_t)(slot->gameTime.minutes % 10 + 76));
    g_displayLoadGlyphs[first + 15] = ((int16_t)(slot->systemTime.year / 1000 + 76));
    g_displayLoadGlyphs[first + 16] = ((int16_t)(slot->systemTime.year / 100 % 10 + 76));
    g_displayLoadGlyphs[first + 17] = ((int16_t)(slot->systemTime.year / 10 % 10 + 76));
    g_displayLoadGlyphs[first + 18] = ((int16_t)(slot->systemTime.year % 10 + 76));
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    g_displayLoadGlyphs[first + 20] = ((int16_t)(slot->systemTime.month / 10 + 76));
    g_displayLoadGlyphs[first + 21] = ((int16_t)(slot->systemTime.month % 10 + 76));
    g_displayLoadGlyphs[first + 23] = ((int16_t)(slot->systemTime.day / 10 + 76));
#elif defined(SHENMUE_S1_SHC)
    g_displayLoadGlyphs[first + 20] = ((int16_t)(slot->systemTime.month + 106));
    g_displayLoadGlyphs[first + 21] = -1;
    if ((tens = slot->systemTime.day / 10) > 0)
        g_displayLoadGlyphs[first + 23] = ((int16_t)(tens + 76));
#else
    g_displayLoadGlyphs[first + 20] = ((int16_t)(slot->systemTime.month + 106));
    g_displayLoadGlyphs[first + 21] = -1;
    if (slot->systemTime.day / 10 > 0)
        g_displayLoadGlyphs[first + 23] = ((int16_t)(slot->systemTime.day / 10 + 76));
#endif
    g_displayLoadGlyphs[first + 24] = ((int16_t)(slot->systemTime.day % 10 + 76));
#if defined(SHENMUE_S1_SHC)
    if ((tens = slot->systemTime.hours / 10) > 0)
        g_displayLoadGlyphs[first + 25] = ((int16_t)(tens + 76));
#else
    if (slot->systemTime.hours / 10 > 0)
        g_displayLoadGlyphs[first + 25] = ((int16_t)(slot->systemTime.hours / 10 + 76));
#endif
    g_displayLoadGlyphs[first + 26] = ((int16_t)(slot->systemTime.hours % 10 + 76));
    g_displayLoadGlyphs[first + 28] = ((int16_t)(slot->systemTime.minutes / 10 + 76));
    g_displayLoadGlyphs[first + 29] = ((int16_t)(slot->systemTime.minutes % 10 + 76));
}

void DISP_RefreshLoadMenu() {
    int16_t index;
    g_displayLoadSaveCount = 0;
    g_displayLoadCancelSelected = 1;
    g_displayLoadChoiceTextures[0] = 93;
    g_displayLoadChoiceTextures[1] = 92;
    for (index = 0; index < 9; ++index)
        g_displayLoadSlotIcons[index] = -1;
    for (index = 0; index < 90; ++index)
        g_displayLoadGlyphs[index] = -1;
    for (index = 0; index < 3; ++index) {
        g_displayLoadTextures[index + 3] = 6;
        g_displayLoadSlotIcons[index] = 73;
        g_displayLoadSaveStateTextures[index] = -1;
    }
    if (!g_displayLoadBookkeeping->storageConnected) {
        g_displayLoadChoiceTextures[0] = -1;
        g_displayLoadChoiceTextures[1] = -1;
        g_displayLoadDecorationTextures[1] = -1;
    } else if (!((int16_t)(g_is70ManBattleLoad))) {
        int16_t index;
        g_displayLoadSelection = 0;
        DISP_ResetLoadFooter();
        for (index = 0; index < 3; ++index) {
            const BookkeepingDisplaySlot *slot = &(g_displayLoadBookkeeping->slots[index + 1]);
            if (!slot->savePresent)
                continue;
            g_displayLoadDecorationTextures[1] = 88;
            DISP_BuildLoadSlotGlyphs(index * 30, &(*slot));
            g_displayLoadSlotIcons[index + 3] = g_loadMenuJapaneseMode ? 72 : 71;
            g_displayLoadSlotIcons[index + 6] = ((int16_t)(slot->actNumber + 76));
            if (slot->saveState == 6) {
                g_displayLoadSaveStateTextures[index] = 96;
                g_displayLoadSaveStateQuads[index].x = 545;
            } else if (slot->saveState == 4) {
                g_displayLoadSaveStateTextures[index] = 104;
                g_displayLoadSaveStateQuads[index].x = 540;
            }
            g_displayLoadSlotIcons[index] = -1;
            if (!g_displayLoadSaveCount) {
                g_displayLoadSelection = ((int16_t)(index));
                g_displayLoadTextures[index + 3] = 5;
            }
            ++g_displayLoadSaveCount;
        }
        if (!g_displayLoadSaveCount)
            g_displayLoadDecorationTextures[1] = -1;
    } else {
        const BookkeepingDisplaySlot *slot;
        g_displayLoadSelection = -1;
        slot = &(g_displayLoadBookkeeping->slots[0]);
        if (!slot->savePresent) {
            g_displayLoadChoiceTextures[0] = -1;
            g_displayLoadChoiceTextures[1] = -1;
            g_displayLoadDecorationTextures[1] = -1;
            g_displayLoadBlocked = 1;
        } else {
            g_displayLoadDecorationTextures[1] = 88;
            g_displayLoadBlocked = 0;
            DISP_BuildLoadSlotGlyphs(0, &(*slot));
            g_displayLoadSlotIcons[3] = g_loadMenuJapaneseMode ? 72 : 71;
            g_displayBattleLoadTextures[2] = g_loadMenuJapaneseMode ? 99 : 98;
            g_displayLoadSlotIcons[6] = ((int16_t)(slot->actNumber + 76));
            g_displayLoadSlotIcons[0] = -1;
            g_displayLoadSlotIcons[1] = -1;
            g_displayLoadSlotIcons[2] = -1;
        }
    }
}

void DISP_BeginLoadConfirmation() {
    int32_t index;
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    g_displayLoadConfirmationActive = 1;
    g_displayLoadBlocked = 0;
    for (index = 12; index < 16; ++index)
        g_displayLoadTextures[index] = -1;
    g_displayLoadTextures[13] = 95;
    g_displayLoadWarningDelay = 0;
    HLib_SetCurrentTaskMainCallback(DISP_UpdateLoadConfirmation);
}

void DISP_UpdateLoadUnavailableSlot(TaskData *taskData) {
    uint16_t input;
    WRN_SetMessage(24, 0);
    input = g_inputState.slots[0].pressedPriority;
    if ((input & 0x600U) || !g_displayLoadBookkeeping->storageConnected) {
        if (input & 0x600U)
            SOND_ExecuteAICACommand(0x100ab, 0, 0);
        WRN_SetMessage(0, 0);
        HLib_SetCurrentTaskMainCallback(DISP_UpdateLoadMenu);
    }
}

void DISP_UpdateLoadMenu(TaskData *taskData) {
    const uint16_t input = g_inputState.slots[0].pressedPriority;
    if (g_displayLoadSelection < 0)
        g_displayLoadSelection = 0;
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
    g_displayLoadTextures[3] = 6;
    g_displayLoadTextures[4] = 6;
    g_displayLoadTextures[5] = 6;
    if (!g_displayLoadBookkeeping->storageConnected) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        g_displayInputDelay = 4;
        HLib_SetCurrentTaskMainCallback(DISP_CloseLoadMenu);
#else
        WRN_SetMessage(9, 0);
        DISP_ResetLoadFooter();
#endif
    }
    if ((input & 0x200U) || (!g_displayLoadSaveCount && (input & 0x400U))) {
        SOND_ExecuteAICACommand(0x900ab, 0, 0);
        g_displayInputDelay = 4;
        WRN_SetMessage(0, 0);
        HLib_SetCurrentTaskMainCallback(DISP_CloseLoadMenu);
    } else if (g_displayLoadBookkeeping->storageConnected && g_displayLoadSaveCount) {
        const int32_t previous = g_displayLoadSelection;
        if (input & 0x2000U) {
            do {
                g_displayLoadSelection = g_displayLoadSelection < 2 ? g_displayLoadSelection + 1 : 0;
            } while (!g_displayLoadBookkeeping->slots[g_displayLoadSelection + 1].savePresent);
        } else if (input & 0x1000U) {
            do {
                g_displayLoadSelection = g_displayLoadSelection > 0 ? g_displayLoadSelection - 1 : 2;
            } while (!g_displayLoadBookkeeping->slots[g_displayLoadSelection + 1].savePresent);
        }
        if (g_displayLoadSelection != previous)
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
        if (input & 0x400U) {
            if (g_displayLoadReturnToOptions || g_displayLoadBookkeeping->slots[g_displayLoadSelection + 1].saveState != 6) {
                DISP_BeginLoadConfirmation();
            } else {
                SOND_ExecuteAICACommand(0x800ab, 0, 0);
                HLib_SetCurrentTaskMainCallback(DISP_UpdateLoadUnavailableSlot);
            }
        }
    }
    g_displayLoadTextures[g_displayLoadSelection + 3] = 5;
}

void DISP_OnLoadBookkeepingRefreshed(const SHEN_BYTE *cache) {
    g_displayLoadBookkeeping = ((const BookkeepingDisplayPrefix *)(cache));
    if (((int16_t)(g_displayMenuState)) != 2)
        return;
    if (g_displayLoadBookkeeping->storageConnected) {
        WRN_SetMessage(0, 0);
        DISP_RefreshLoadMenu();
    } else {
        SOND_ExecuteAICACommand(0x800ab, 0, 0);
        DISP_RefreshLoadMenu();
        g_displayLoadBlocked = 1;
    }
}

void DISP_WaitForLoadedSystemSave(TaskData *taskData) {
    if (SAVE_GetDisplayModuleState())
        return;
    FreeAllTextureResources();
    SOND_ExecuteAICACommand(0x1200a0, 2, 0);
    DISP_ApplySettings(0);
    HLib_UpdateTaskQueue(SYSTEM_MODULE_VALUE(Map), 0);
}

void DISP_InitializeLoadMenu(TaskData *taskData) {
    uint16_t state;
    g_displayLoadListener = HPLG_RegisterBookkeepingListener(DISP_OnLoadBookkeepingRefreshed);
    g_displayLoadConfirmationActive = 0;
    g_displayLoadReturnToOptions = 0;
    g_displayLoadBlocked = 0;
    if (((int16_t)(g_is70ManBattleLoad)) == 2) {
        uint16_t mode;
        g_displayLoadReturnToOptions = 1;
        mode = 0;
        memcpy(&g_is70ManBattleLoad, &mode, sizeof(mode));
    } else {
        FreeAllTextureResources();
        DISP_LoadTitleSprites(1);
    }
    DISP_RefreshLoadMenu();
    state = 2;
    memcpy(&g_displayMenuState, &state, sizeof(state));
    g_displayLoadWarningDelay = 0;
    g_displayLoad70ManBattle = 0;
    HLib_SetCurrentTaskMainCallback(((int16_t)(g_is70ManBattleLoad)) ? DISP_UpdateLoadConfirmation : DISP_UpdateLoadMenu);
}

#endif
