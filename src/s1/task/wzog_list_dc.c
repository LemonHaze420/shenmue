#include "shenmue_dc.h"
#include "s1/task/wzog_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/player_control_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/ninja_dc.h"
#include <stdio.h>
#include <string.h>
#include <mathf.h>
#if !MATCHING
int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces);
#endif

int16_t CreateMoveName(const MovesMenuEntry *entry, int16_t progress);

int32_t HandleMovesScreenUi();

void WZOG_Callback(TaskData *taskData);

void EnqueueWZOG() {
    if (!g_wzogTask) {
        g_wzogTask = HLib_EnqueueTaskWithoutParameter(WZOG_Callback, 15, 0);
        g_wzogTraining.u.trainingSelections[0] = 0;
        HandleMovesScreenUi();
    }
}

#if !defined(SHENMUE_TARGET_WHATS_DC)
void shenRefreshUI() {
    if (!(g_wzogTransitionFlags & 0x10U))
        return;
    if (g_wzogTask) {
        if (((int16_t)(g_wzogRefreshState)) < 2) {
            g_wzogRefreshState = 2;
            UI_SICNClearAll();
            UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
        }
        return;
    }
    WZOG_FreeHelpSurfaces(1);
    DestroyForMovesScreen();
    SetNewAuthorGameState(g_wzogSavedCameraState);
    CAME_SetEyePosition(&g_wzogSavedEye);
    CAME_SetTargetPosition(&g_wzogSavedTarget);
    WZOG_ClosePresentation();
    UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
    g_wzogRefreshState = 0;
}
#endif

void WZOG_ClosePresentation() {
    FreeMovesListSurfaces(0);
    ApplyMoveUsageSkillProgression(CommitProgress);
    g_wzogTransitionFlags = 0;
    g_wzogPendingPopupMoveId = 0;
    g_wzogPendingPopupAnimationSet = 0;
    LoadFont("DC_KANJI.FON");
    HUD_SetDefaultPromptsSuppressed(0);
    if (!g_wzogTask) {
        SICN_SetUiStateBits(0x27, 1);
        SetLoadingEnabled(1);
        navSetLoadHold(1);
    }
}

void WZOG_Callback(TaskData *taskData) {
    if (((uint8_t)(HandleMovesScreenUi()))) {
        Task *task = g_wzogTask;
        if (task) {
            HLib_DestroyTask(task);
            g_wzogTask = nullptr;
            g_wzogRefreshState = 0;
        }
    }
}

static bool InitializeMovesList() {
    static const int16_t markerExtent[] = {0, 128, 170, 192, 240, 240, 240, 240, 240, 0};
    const MapControlData *control;
    void *file;
    int32_t yaw;
    Vector3 eye;
    uint32_t bytes;
    int16_t index;
    g_wzogSavedCameraState = CAME_GetAuthorGameState();
    CAME_GetEyePosition(&g_wzogSavedEye);
    CAME_GetTargetPosition(&g_wzogSavedTarget);
    SetNewAuthorGameState(9);
    yaw = MAPCTRL_GetDirection();
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));

    CHAR_GetPosition(control->ryo, &eye);
    eye.y += 1.6f;
    CAME_SetEyePosition(&eye);
    eye.x = SHEN_FMA(CalculateFixedSine(yaw), .17f, eye.x);
    eye.z += -(CalculateFixedCosine(yaw) * .17f);
    CAME_SetTargetPosition(&eye);
    WZOG_SyncTrainingFocus();
    FreeMovesListSurfaces(1);
    ApplyMoveUsageSkillProgression(EaseProgress);
    g_wzogAnimationSet = 1;
    WZOG_SetLanguageScale();
    g_wzogAnimationMode = 0;
    g_wzogTraining.u.trainingSelections[0] = 0;
    LoadFont("WAZA.FON");
    g_wzogTraining.trainingMoveCounts[0] = g_playerStats.moveSets[1].count + g_playerStats.moveSets[0].count + g_playerStats.moveSets[2].count + 1;
    g_wzogList.listPageCount = ((uint16_t)((((int8_t)(g_wzogTraining.trainingMoveCounts[0])) - 1) / 15));
    g_wzogList.listPage = 0;
    g_wzogList.listScrollDirection = 0;
    g_wzogList.listX = 320.0f;
    g_wzogList.listY = 224.0f;
    g_wzogList.listTargetX = 320.0f;
    g_wzogList.listSpeed = 1.0f;
    g_wzogList.listMarkerX = markerExtent[(int16_t)g_wzogList.listPageCount] + 320.0f;
    g_wzogList.listMarkerStep = g_wzogList.listMarkerX + markerExtent[(int16_t)g_wzogList.listPageCount] + -320.0f;
    g_wzogList.listMarkerStep /= (int8_t)g_wzogTraining.trainingMoveCounts[0] - 15;
    g_wzogList.listQueuedScroll = 0;
    g_wzogSavedHelpToken = UI_GetDefaultHelp(1) & 0xff;
    if (g_sceneId == 80)
        UI_SetDefaultHelp(60, 0);
    else
        UI_SetDefaultHelp(51, 0);
    bytes = ((uint32_t)(shenOpenFile("model/item", "WAZAHYOU.SPR")));
    file = ReadFile("model/item", "WAZAHYOU.SPR", SHEN_NAME4('W', 'A', 'Z', '1'));
    if (!file)
        return false;
    LoadSpriteTextureList(file, bytes, g_wzogSurfaces);
    HLib_FreeTaskDataDefault(((TaskData *)(file)));
    for (index = 0; index < 13; ++index)
        if (g_wzogSurfaces[index] == -1)
            return false;
    SetLoadingEnabled(0);
    g_skipAuxiliaryCollisionRefresh = 1;
    if (WZOG_RebuildList(0) != 1)
        return false;
    g_wzogBackgroundSprite.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[4]));
    g_wzogBackgroundSprite.flags14 = 0;
    g_wzogBackgroundSprite.halfScreenX = 320.0f;
    g_wzogBackgroundSprite.halfScreenY = 256.0f;
    g_wzogBackgroundSprite.scaledWidth = 256;
    g_wzogBackgroundSprite.scaledHeight = 256;
    g_wzogBackgroundSprite.positionScaleX = 7.2f;
    g_wzogBackgroundSprite.positionScaleY = 4.4f;
    g_wzogBackgroundSprite.angle = 0;
    g_wzogBackgroundSprite.alignmentType = 5;
    WZOG_LoadPreview(0, 0, 0);
    HUD_SetDefaultPromptsSuppressed(1);
    return true;
}

uint16_t WZOG_RepeatInput(uint8_t index, uint16_t pressed, uint16_t held) {
    int8_t *counter = &(g_wzogRepeatFrames[index]);
    uint16_t result = index;
    if (pressed == 0 && held == 0) {
        (*counter) = 16;
        result = 0;
    } else if (held & 0xc000U) {
        if ((int8_t)(--(*counter)) <= 0) {
            g_wzogRepeatFrames[index] = 2;
            result = held;
        } else
            result = pressed & held;
    }
    return result;
}

int32_t HandleMovesScreenUi() {
    int32_t initialized;
    InputStateStorage *const input = &g_inputState;
    uint16_t pressed = input->slots[0].pressedPriority;
    uint16_t repeated = WZOG_RepeatInput(0, pressed, input->slots[0].held);
    if ((int16_t)g_wzogRefreshState == 1)
        g_wzogTraining.transitionOffset = -50.0f;
    if ((int16_t)g_wzogRefreshState == 3)
        WZOG_ClosePresentation();
    if ((int16_t)g_wzogRefreshState >= 3) {
        g_wzogRefreshState = 0;
        return 1;
    }
    if ((g_pauseActiveState & 2) || g_wzogTraining.helpPopupState)
        pressed = repeated = 0;
    if (g_wzogTask)
        pressed &= ~0x200U;
    initialized = 1;
    if (!(g_wzogTransitionFlags & 0xf0U)) {
        pressed = 0;
        initialized = InitializeMovesList();
        if (initialized != 1)
            pressed = 0x200;
        if (!g_wzogTask)
            SICN_SetUiStateBits(0x823, 1);
        else
            EnqueueSICN(0x823, 1);
        g_wzogTransitionFlags = 0x10;
        g_wzogRefreshState = 1;
    }
    g_skipAuxiliaryCollisionRefresh = 1;
    if (g_wzogAnimationMode) {
        g_wzogAnimationMode = 0;
        WZOG_RebuildList(2);
        PAUS_ClearFreeState();
    } else {
        if ((int16_t)g_wzogRefreshState == 2 || (pressed & 0x200U)) {
            WZOG_FreeHelpSurfaces(1);
            DestroyForMovesScreen();
            SetNewAuthorGameState(g_wzogSavedCameraState);
            CAME_SetEyePosition(&g_wzogSavedEye);
            CAME_SetTargetPosition(&g_wzogSavedTarget);
            UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
            g_wzogRefreshState = 3;
        } else {
            if ((pressed & 0x400U) && (int16_t)WZOG_InitMoves((int8_t)g_wzogTraining.u.trainingSelections[0], 1, 0) == 0)
                SOND_ExecuteAICACommand(0x208ab, 0, 0);
            if (pressed & 0x40U) {
                g_wzogAnimationSet = (g_wzogAnimationSet + 1) & 1U;
                WZOG_SetLanguageScale();
                WZOG_RebuildList(1);
                g_wzogAnimationMode = 1;
                PAUS_SetFreeState();
            }
        }
    }
    if ((int16_t)g_wzogRefreshState == 1)
        WZOG_UpdateListInput(0, repeated);
    if (initialized == 1 && g_wzogRefreshState) {
        SubmitRenderCallback(WZOG_DrawMovesList, nullptr);
        WZOG_UpdatePreview();
    }
    return 0;
}

void WZOG_SetLanguageScale() {
    if (g_wzogAnimationSet) {
        g_wzogListText.positionScaleX = 1.0f;
        g_wzogListText.positionScaleY = .75f;
    } else {
        g_wzogListText.positionScaleX = 1.19999995f;
        g_wzogListText.positionScaleY = 1.19999995f;
    }
}

static bool BuildSlidingMoveRow() {
    int32_t added;
    int32_t released;
    int32_t bank;
    int32_t ordinal;
    int32_t index;
    int32_t count;
    bool done;
    added = (int32_t)((g_wzogList.listX + -256.0f) / 40.0f) - 1;
    if (added < 0)
        added = 0;
    if (!g_wzogList.listScrollDirection) {
        --added;
        if (added < 0)
            added = 0;
        released = added + 15;
        if (released > (int8_t)g_wzogTraining.trainingMoveCounts[0])
            released = (int8_t)g_wzogTraining.trainingMoveCounts[0];
    } else {
        released = added;
        added += 15;
        if (added > (int8_t)g_wzogTraining.trainingMoveCounts[0])
            added = (int8_t)g_wzogTraining.trainingMoveCounts[0];
    }
    if (g_wzogMoveIds[released] != -1)
        ReleaseSpriteTexture(g_wzogMoveIds[released]);
    g_wzogMoveIds[released] = -1;
    if (g_wzogMoveIndices[released] != -1)
        ReleaseSpriteTexture(g_wzogMoveIndices[released]);
    g_wzogMoveIndices[released] = -1;
    g_wzogMoveState[released] = nullptr;
    done = false;
    ordinal = 1;
    bank = 1;
    do {
        if (bank == 1)
            count = (int8_t)g_playerStats.moveSets[0].count;
        else if (bank == 2)
            count = (int8_t)g_playerStats.moveSets[1].count;
        else if (bank == 3)
            count = (int8_t)g_playerStats.moveSets[2].count;
        for (index = 0; index < count; ++index, ++ordinal) {
            if (ordinal == added) {
                if (!WZOG_CreateListRow(bank, added, index, 0))
                    return false;
                done = true;
                break;
            }
        }
        if (done)
            break;
    } while (++bank < 4);
    return true;
}

bool WZOG_RebuildList(uint8_t mode) {
    int32_t index;
    int32_t first;
    int32_t visible;
    int32_t ordinal;
    int32_t destination;
    int32_t bank;
    int32_t count;
    for (index = 0; index < 64; ++index) {
        if (g_wzogMoveIds[index] != -1)
            ReleaseSpriteTexture(g_wzogMoveIds[index]);
        g_wzogMoveIds[index] = -1;
        if (mode == 0) {
            if (g_wzogMoveIndices[index] != -1)
                ReleaseSpriteTexture(g_wzogMoveIndices[index]);
            g_wzogMoveIndices[index] = -1;
            g_wzogMoveState[index] = nullptr;
        }
    }
    first = (int32_t)((g_wzogList.listX + -256.0f) / 40.0f) - 1;
    if (first < 1)
        first = 1;
    visible = 0;
    destination = first;
    ordinal = 1;
    for (bank = 1; bank < 4; ++bank) {
        if (bank == 1)
            count = (int8_t)g_playerStats.moveSets[0].count;
        else if (bank == 2)
            count = (int8_t)g_playerStats.moveSets[1].count;
        else if (bank == 3)
            count = (int8_t)g_playerStats.moveSets[2].count;
        for (index = 0; index < count && visible < 15; ++index, ++ordinal) {
            if (ordinal >= first) {
                if (!WZOG_CreateListRow(bank, destination, index, mode))
                    return false;
                ++visible;
                ++destination;
            }
        }
    }
    return true;
}

bool WZOG_CreateListRow(int16_t bankId, int16_t ordinal, int16_t index, int16_t mode) {
    const MoveSetRuntimeState *set;
    const MovesMenuEntry *entries;
    int16_t usage;
    int16_t command;
    const uint8_t *buttons;
    char text[16];
    Task *task;
    int16_t *slot;
    if (bankId == 1) {
        set = &g_playerStats.moveSets[0];
        entries = kMovesMenuHand;
        usage = g_wzogUsageCounts[0][index];
        command = entries[(int16_t)set->moveValue[index]].command;
        buttons = kMovesMenuHandCommands[command];
        sprintf(text, "%s", kMovesMenuHandCommandText[command]);
    } else if (bankId == 2) {
        set = &g_playerStats.moveSets[1];
        entries = kMovesMenuLeg;
        usage = g_wzogUsageCounts[1][index];
        command = entries[(int16_t)set->moveValue[index]].command;
        buttons = kMovesMenuLegCommands[command];
        sprintf(text, "%s", kMovesMenuLegCommandText[command]);
    } else if (bankId == 3) {
        set = &g_playerStats.moveSets[2];
        entries = kMovesMenuThrow;
        usage = g_wzogUsageCounts[2][index];
        command = entries[(int16_t)set->moveValue[index]].command;
        buttons = kMovesMenuThrowCommands[command];
        sprintf(text, "%s", kMovesMenuThrowCommandText[command]);
    }
    if ((int16_t)set->moveValue[index] == -1)
        return true;
    g_wzogMoveUsageDelta[ordinal] = usage;
    if (usage < 0)
        usage = 0;
    if (mode == 0 || mode == 2) {
        if (WZOG_HasTextureSpace(256, 32) != 1)
            return false;
        if (g_wzogMoveIds[ordinal] != -1)
            ReleaseSpriteTexture(g_wzogMoveIds[ordinal]);
        slot = &g_wzogMoveIds[ordinal];
        *slot = CreateMoveName(&entries[(int16_t)set->moveValue[index]], set->learnValue[index] + usage);
        if (*slot == -1)
            return false;
    }
    g_wzogMoveList[ordinal] = set->learnValue[index];
    if ((int16_t)g_wzogMoveList[ordinal] + usage < 12) {
        if (WZOG_HasTextureSpace(256, 32) != 1)
            return false;
        if (g_wzogMoveIndices[ordinal] != -1)
            ReleaseSpriteTexture(g_wzogMoveIndices[ordinal]);
        task = g_mapControlTask;
        if (g_wzogAnimationSet)
            g_wzogMoveIndices[ordinal] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(task))->windTask, "unknown", 256, 0xf000, 0x0fff, 0);
        else
            g_wzogMoveIndices[ordinal] = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(task))->windTask,
                                                                        "°Æ°É°Ë¡¡¡¡¡¡", 256, 0xf000, 0x0fff);
        g_wzogMoveState[ordinal] = nullptr;
        if (g_wzogMoveIndices[ordinal] == -1)
            return false;
        return true;
    }
    if (mode != 0)
        return true;
    if (WZOG_HasTextureSpace(256, 32) != 1)
        return false;
    if (g_wzogMoveIndices[ordinal] != -1)
        ReleaseSpriteTexture(g_wzogMoveIndices[ordinal]);
    WZOG_PadText(text, 6, false);
    slot = &g_wzogMoveIndices[ordinal];
    *slot = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, 0xffff, 0xf000);
    g_wzogMoveState[ordinal] = buttons;
    if (*slot == -1)
        return false;
    return true;
}

int16_t CreateMoveName(const MovesMenuEntry *entry, int16_t progress) {
    uint16_t foreground;
    uint16_t background = 0x0fff;
    char text[24];
    if (progress >= 100) {
        background = 0xf777;
        foreground = 0xffff;
    } else if (progress >= 12)
        foreground = 0xf731;
    else
        foreground = 0xf543;
    if (g_wzogAnimationSet) {
        sprintf(text, "%s", entry->englishName);
        WZOG_PadText(text, 18, true);
        return WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, foreground, background, 0);
    }
    sprintf(text, "%s", entry->name);
    WZOG_PadText(text, 6, false);
    return WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, foreground, background);
}

int32_t SetMoveShortcut(int16_t animationSet, int16_t move);

uint32_t WZOG_InitMoves(int16_t index, int16_t mode, int16_t bankId) {
    uint32_t result = 0;
    int16_t move;
    int16_t progress;
    const uint8_t *command;
    const MoveSetRuntimeState *const set0 = &g_playerStats.moveSets[0];
    const MoveSetRuntimeState *const set1 = &g_playerStats.moveSets[1];
    if (!bankId) {
        if (index < (int8_t)set0->count)
            bankId = 1;
        else if (index < (int8_t)set0->count + (int8_t)set1->count) {
            index -= (int8_t)set0->count;
            bankId = 2;
        } else if (index < (int8_t)set0->count + (int8_t)set1->count + (int8_t)g_playerStats.moveSets[2].count) {
            index -= (int8_t)set0->count + (int8_t)set1->count;
            bankId = 3;
        }
    }
    if (!bankId)
        return 0;
    if (bankId == 1) {
        move = set0->moveValue[index];
        progress = set0->learnValue[index];
        command = kMovesMenuHandCommands[kMovesMenuHand[move].command];
    } else if (bankId == 2) {
        move = set1->moveValue[index];
        progress = set1->learnValue[index];
        command = kMovesMenuLegCommands[kMovesMenuLeg[move].command];
    } else {
        move = g_playerStats.moveSets[2].moveValue[index];
        progress = g_playerStats.moveSets[2].learnValue[index];
        command = kMovesMenuThrowCommands[kMovesMenuThrow[move].command];
    }
    if (move == -1)
        return 0;
    switch (mode) {
    case 0:
        if (progress < 12) {
            lcdmInit(0);
            g_wzogPreview.previewAnimation = 1327;
        } else {
            const uint16_t *record;
            int32_t value;
            int16_t usage;
            lcdmRenderButtonGlyphs(command);
            record = ((const uint16_t *)(&kMoveSkillTables.banks[bankId][move]));
            value = progress;
            usage = ((int16_t)(g_wzogUsageCounts[bankId - 1][index]));
            if (usage > 0)
                value += usage;
            g_wzogPreview.previewAnimation = value > 55 && record[3] ? record[3] : record[2];
        }
        if (g_wzogPreview.previewCharacter) {
            MOTI_SetPendingAnimation(MOTN_getMOTM(g_wzogPreview.previewCharacter), g_wzogPreview.previewAnimation);
            MOTN_getMOTM(g_wzogPreview.previewCharacter)->motionFlags |= 0x10000000U;
            MOTN_getMOTM(g_wzogPreview.previewCharacter)->motionFlags |= 8U;
            MOTN_getMOTM(g_wzogPreview.previewCharacter)->motionFlags |= 4U;
        }
        break;
    case 1:
        if (progress < 12) {
            SOND_ExecuteAICACommand(0x800ab, 0, 0);
            result = 1;
        } else if ((int8_t)g_wzogTraining.shortcutSet == (int8_t)bankId && g_wzogTraining.shortcutMove == (int8_t)index)
            result = 1;
        else {
            g_wzogTraining.shortcutSet = ((uint8_t)(bankId));
            g_wzogTraining.shortcutMove = ((int8_t)(index));
            SetMoveShortcut(bankId, move);
        }
        break;
    case 2:
        result = ((uint32_t)(bankId << 8)) | ((uint32_t)(move));
        break;
    }
    return result;
}

void WZOG_UpdateListInput(int8_t mode, uint16_t buttons) {
    int32_t first;
    int32_t maximum;
    int32_t last;
    uint8_t category;
    if (mode) {
        category = g_wzogTraining.category;
        maximum = (int8_t)g_wzogTraining.trainingMoveCounts[category] - 1;
        first = (int32_t)((g_wzogList.listX + -320.0f) / 40.0f);
    } else {
        category = 0;
        maximum = (int8_t)g_wzogTraining.trainingMoveCounts[0] - 2;
        first = (int32_t)((g_wzogList.listX + -256.0f) / 40.0f + -1.0f);
    }
    last = first + 13;
    if (last >= maximum)
        last = maximum;
    if (g_wzogList.listTargetX == g_wzogList.listX) {
        if (buttons & 0x8000U) {
            if ((g_wzogTraining.u.trainingSelections[category] & 0x3f) > 0) {
                --g_wzogTraining.u.trainingSelections[category];
                SOND_ExecuteAICACommand(0x108ab, 0, 0);
                WZOG_InitMoves((int8_t)g_wzogTraining.u.trainingSelections[category], 0, category);
                g_wzogList.listPage = (int8_t)g_wzogTraining.u.trainingSelections[category] / 15;
                if ((int8_t)g_wzogTraining.u.trainingSelections[category] < first) {
                    g_wzogList.listTargetX = g_wzogList.listX + -40.0f;
                    g_wzogList.listScrollDirection = 0;
                    if (!mode)
                        BuildSlidingMoveRow();
                }
            }
        } else if (buttons & 0x4000U) {
            if ((g_wzogTraining.u.trainingSelections[category] & 0x3f) < maximum) {
                ++g_wzogTraining.u.trainingSelections[category];
                SOND_ExecuteAICACommand(0x108ab, 0, 0);
                WZOG_InitMoves((int8_t)g_wzogTraining.u.trainingSelections[category], 0, category);
                g_wzogList.listPage = (int8_t)g_wzogTraining.u.trainingSelections[category] / 15;
                if ((int8_t)g_wzogTraining.u.trainingSelections[category] > last) {
                    g_wzogList.listTargetX = g_wzogList.listX + 40.0f;
                    g_wzogList.listScrollDirection = 1;
                    if (!mode)
                        BuildSlidingMoveRow();
                }
            }
        }
    }
    if (g_wzogList.listTargetX != g_wzogList.listX) {
        if (g_wzogList.listScrollDirection) {
            g_wzogList.listScrollDirection = 0;
            g_wzogList.listX = g_wzogList.listTargetX;
            g_wzogList.listMarkerX -= g_wzogList.listMarkerStep;
            if (g_wzogList.listQueuedScroll > 0) {
                --g_wzogList.listQueuedScroll;
                g_wzogList.listScrollDirection = 1;
                g_wzogList.listTargetX = g_wzogList.listX + 40.0f;
            }
        } else {
            g_wzogList.listQueuedScroll = 0;
            g_wzogList.listScrollDirection = 0;
            g_wzogList.listX = g_wzogList.listTargetX;
            g_wzogList.listMarkerX += g_wzogList.listMarkerStep;
        }
    }
}

bool WZOG_HasTextureSpace(int32_t width, int32_t height) {
    KMUINT32 total;
    KMUINT32 largest;
    kmGetFreeTextureMem(&total, &largest);
    return ((int32_t)(total)) > 0 && ((int32_t)(largest)) - width * height * 2 > 0;
}

void WZOG_PadText(char *text, int16_t columns, bool ascii) {
    int32_t index;
    const int32_t count = ((int32_t)(strlen(text))) / (ascii ? 1 : 2);
    for (index = count; index < columns; ++index)
        strcat(text, ascii ? " " : "\xa1\xa1");
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wzog_training_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_help_dc.h"

MovesListPosition g_movesListPosition = SHEN_ZERO;
int16_t g_movesListNames[64] = SHEN_ZERO;
int16_t g_movesListCommands[64] = SHEN_ZERO;
float g_movesListProgress[64] = SHEN_ZERO;
int32_t g_movesMenuSprites[18] = SHEN_ZERO;
ScreenSpaceParams g_movesMenuBackground = SHEN_ZERO;
ScreenSpaceParams g_movesListText = SHEN_ZERO;
ScreenSpaceFillParams g_movesListProgressBar = SHEN_ZERO;
ScreenSpaceFillParams g_movesListRule = SHEN_ZERO;
ScreenSpaceParams g_movesListCategory = SHEN_ZERO;
ScreenSpaceParams g_movesListArrow = SHEN_ZERO;
uint16_t g_trainingFocusRequest = 0;

void AdjustScaledScreenSpaceWithRenderFlags(const ScreenSpaceFillParams *params) {
    OriginalStrip strip;
    strip.flags = 0;
    strip.corner0 = params->colour;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    UILayout_BuildQuad(&strip, params->alignmentType, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth,
        params->scaledHeight, params->positionScaleX, params->positionScaleY, params->angle);
    strip.flags |= 0x400U;
    DrawOriginalStrip(&strip, params->maxExtent);
}

void WZOG_InitializeList() {
    ScreenSpaceParams *background;
    int16_t output;
    int16_t index;
    int16_t command;
    const MovesMenuEntry *entry;
    int16_t pages;
    ScreenSpaceParams *text;
    ScreenSpaceFillParams *rule;
    ScreenSpaceParams *caption;
    ScreenSpaceFillParams *progress;
    ScreenSpaceParams *arrow;
    const uint32_t size = ((uint32_t)(shenOpenFile("model/item", "WAZAHYOU.SPR")));
    void *const data = HLib_AllocHeapMemBlock(size, MOVES_MENU_SPRITES);
    shenLoadFile("model/item", "WAZAHYOU.SPR", data, size);
    LoadSpriteTextureList(data, size, g_movesMenuSprites);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    background = &(g_movesMenuBackground);
    background->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[6]));
    background->flags14 = 0;
    background->halfScreenX = 320.0f;
    background->halfScreenY = 256.0f;
    background->scaledWidth = 256;
    background->scaledHeight = 256;
    background->positionScaleX = 7.2f;
    background->positionScaleY = 4.4f;
    background->angle = 0;
    background->depthOrScale = g_movesMenuDepth;
    background->alignmentType = 5;
    g_movesListPosition.x = 320.0f;
    g_movesListPosition.y = 224.0f;
    g_movesListPosition.page = 0;
    g_movesListPosition.targetX = 320.0f;
    g_movesListPosition.speed = 1.0f;
    output = 1;
    for (index = 0; index < ((int8_t)(g_playerStats.trialMoveSets[0].count)); ++index) {
        entry = &(kMovesMenuHand[g_playerStats.trialMoveSets[0].moveId[index]]);
        command = entry->commandIndex;
        g_movesListNames[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
            entry->name, 256, 0xf000, ((int16_t)(((uint16_t)(0xf777)))))));
        g_movesListProgress[output] = g_playerStats.trialMoveSets[0].learnValue[index];
        if (g_movesListProgress[output] < 0.25f)
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuUnknownCommand, 256, 0xf000, ((int16_t)(0xf777U)))));
        else
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuHandCommands[command], 256, 0xffff, ((int16_t)(0xf000U)))));
        ++output;
    }
    for (index = 0; index < ((int8_t)(g_playerStats.trialMoveSets[1].count)); ++index) {
        entry = &(kMovesMenuLeg[g_playerStats.trialMoveSets[1].moveId[index]]);
        command = entry->commandIndex;
        g_movesListNames[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
            entry->name, 256, 0xf000, ((int16_t)(((uint16_t)(0xf777)))))));
        g_movesListProgress[output] = g_playerStats.trialMoveSets[1].learnValue[index];
        if (g_movesListProgress[output] < 0.25f)
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuUnknownCommand, 256, 0xf000, ((int16_t)(0xf777U)))));
        else
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuLegCommands[command], 256, 0xffff, ((int16_t)(0xf000U)))));
        ++output;
    }
    for (index = 0; index < ((int8_t)(g_playerStats.trialMoveSets[2].count)); ++index) {
        entry = &(kMovesMenuThrow[g_playerStats.trialMoveSets[2].moveId[index]]);
        command = entry->commandIndex;
        g_movesListNames[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
            entry->name, 256, 0xf000, ((int16_t)(((uint16_t)(0xf777)))))));
        g_movesListProgress[output] = g_playerStats.trialMoveSets[2].learnValue[index];
        if (g_movesListProgress[output] < 0.25f)
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuUnknownCommand, 256, 0xf000, ((int16_t)(0xf777U)))));
        else
            g_movesListCommands[output] = ((int16_t)(WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kMovesMenuThrowCommands[command], 256, 0xffff, ((int16_t)(0xf000U)))));
        ++output;
    }
    g_movesListPosition.itemCount = output;
    pages = 1;
    while ((output = ((int16_t)(output - 14))) > 0)
        ++pages;
    g_movesListPosition.pageCount = pages;
    text = &(g_movesListText);
    text->halfScreenY = 152.0f;
    text->positionScaleX = 1.0f;
    text->positionScaleY = 1.0f;
    text->scaledWidth = 32;
    text->scaledHeight = 512;
    text->flags14 = 0;
    text->angle = 0;
    text->depthOrScale = 4.0f;
    text->alignmentType = 5;
    rule = &(g_movesListRule);
    rule->halfScreenX = 288.0f;
    rule->halfScreenY = 395.0f;
    rule->scaledWidth = 608;
    rule->scaledHeight = 1;
    rule->colour = 0x7f0000ffU;
    rule->maxExtent = 3.0f;
    caption = &(g_movesListCategory);
    caption->flags14 = 0;
    caption->halfScreenX = 616.0f;
    caption->halfScreenY = 395.0f;
    caption->scaledWidth = 32;
    caption->scaledHeight = 64;
    caption->positionScaleX = 1.0f;
    caption->positionScaleY = 1.0f;
    caption->depthOrScale = 6.0f;
    caption->angle = 0;
    caption->alignmentType = 5;
    progress = &(g_movesListProgressBar);
    progress->halfScreenX = 320.0f;
    progress->halfScreenY = 396.0f;
    progress->scaledWidth = 32;
    progress->scaledHeight = 1;
    progress->positionScaleX = 1.0f;
    progress->positionScaleY = 1.0f;
    progress->colour = 0x7f507daeU;
    progress->maxExtent = g_movesMenuDepth + 1.0f;
    progress->angle = 0;
    progress->alignmentType = 1;
    arrow = &(g_movesListArrow);
    arrow->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[9]));
    arrow->flags14 = 0;
    arrow->halfScreenX = 32.0f;
    arrow->halfScreenY = 240.0f;
    arrow->scaledWidth = 32;
    arrow->scaledHeight = 32;
    arrow->positionScaleX = 1.19999995f;
    arrow->positionScaleY = 1.19999995f;
    arrow->depthOrScale = g_movesMenuDepth + 5.0f;
    arrow->angle = 0;
    arrow->alignmentType = 5;
}

int32_t WZOG_Update() {
    MovesListPosition *position;
    float x;
    float targetX;
    uint16_t input = g_inputState.slots[0].pressedPriority;
    if (g_pauseActiveState & 2U)
        input = 0;
    if (!g_moveListFontLoaded) {
        LoadFont("WAZA.FON");
        WZOG_InitializeList();
        LoadFont("DC_KANJI.FON");
        g_moveListFontLoaded = 1;
    }
    position = &(g_movesListPosition);
    if (input & 0x200U) {
        int16_t index;
        g_moveListFontLoaded = 0;
        for (index = 1; index < position->itemCount; ++index) {
            ReleaseSpriteTexture(((uint16_t)(g_movesListNames[index])));
            ReleaseSpriteTexture(((uint16_t)(g_movesListCommands[index])));
        }
        for (index = 0; index < 10; ++index)
            ReleaseSpriteTexture(g_movesMenuSprites[index]);
        return 1;
    }
    if (position->pageCount > 0) {
        if ((input & 0x8000U) && g_movesListPosition.page) {
            if (--position->page < 1)
                position->page = 0;
            position->targetX = 560.0f * ((float)(position->page)) + 320.0f;
            position->direction = 0;
        }
        if ((input & 0x4000U) && g_movesListPosition.page != g_movesListPosition.pageCount - 1) {
            if (++position->page >= position->pageCount)
                position->page = position->pageCount - 1;
            position->targetX = 560.0f * ((float)(position->page)) + 320.0f;
            position->direction = 1;
        }
    }
    x = position->x;
    targetX = position->targetX;
    if (targetX != x) {
        if (position->direction) {
            if (!(targetX - 280.0f > x)) {
                position->speed = (targetX - x) / 4.0f;
                if (position->speed < 1.0f)
                    position->speed = 1.0f;
            } else {
                position->speed *= 2.0f;
                if (!(120.0f > position->speed))
                    position->speed = 120.0f;
            }
            position->x += position->speed;
            if (!(position->targetX > position->x)) {
                position->x = position->targetX;
                position->direction = 0;
            }
        } else {
            if (!(x > targetX + 280.0f)) {
                position->speed = (x - targetX) / 4.0f;
                if (position->speed < 1.0f)
                    position->speed = 1.0f;
            } else {
                position->speed *= 2.0f;
                if (!(120.0f > position->speed))
                    position->speed = 120.0f;
            }
            position->x -= position->speed;
            if (!(position->x > position->targetX)) {
                position->x = position->targetX;
                position->direction = 0;
            }
        }
    }
    if (g_moveListFontLoaded)
        SubmitRenderCallback(WZOG_DrawList, nullptr);
    return 0;
}

void WZOG_DrawList(void *unused) {
    int16_t first;
    int16_t end;
    int16_t index;
    ScreenSpaceFillParams *rule = &(g_movesListRule);
    ScreenSpaceParams *category = &(g_movesListCategory);
    ScreenSpaceParams *arrow = &(g_movesListArrow);
    MovesListPosition *position = &(g_movesListPosition);
    AdjustScreenSpaceWithParams_0(&g_movesMenuBackground, 0);
    rule->halfScreenY = 395.0f;
    rule->colour = 0x7f0000ffU;
    AdjustScreenSpaceWithRenderFlags(&(*rule), 0);
    rule->halfScreenY = 319.0f;
    rule->colour = 0x7f0000ffU;
    AdjustScreenSpaceWithRenderFlags(&(*rule), 0);
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[7]));
    AdjustScreenSpaceWithParams_0(&(*category), 0);
    rule->halfScreenY -= (rule->halfScreenY - 91.0f) / 2.0f;
    rule->colour = 0x7fff0000U;
    AdjustScreenSpaceWithRenderFlags(&(*rule), 0);
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[0]));
    AdjustScreenSpaceWithParams_0(&(*category), 0);
    rule->halfScreenY = 91.0f;
    rule->colour = 0x7fff0000U;
    AdjustScreenSpaceWithRenderFlags(&(*rule), 0);
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[2]));
    AdjustScreenSpaceWithParams_0(&(*category), 0);
    position->blinkFrames = (position->blinkFrames + 1) & 0x1f;
    if (!(position->blinkFrames & 0x10)) {
        if (position->page > 0) {
            arrow->halfScreenX = 608.0f;
            arrow->flags14 = 0x100;
            AdjustScreenSpaceWithParams_0(&(*arrow), 0);
        }
        if (position->page < position->pageCount - 1) {
            arrow->halfScreenX = 32.0f;
            arrow->flags14 = 0;
            AdjustScreenSpaceWithParams_0(&(*arrow), 0);
        }
    }
    first = ((int16_t)(((int32_t)((position->x - 256.0f) / 40.0f))));
    end = first + 14 >= position->itemCount ? position->itemCount : ((int16_t)(first + 14));
    for (index = first; index < end; ++index) {
        ScreenSpaceFillParams *progress;
        ScreenSpaceParams *text = &(g_movesListText);
        const float offset = ((float)(index)) * 40.0f;
        text->pvrSurfaceIndex = g_movesListNames[index];
        text->halfScreenX = (position->x - offset) + 296.0f;
        text->halfScreenY = 144.0f;
        text->positionScaleX = 1.19999995f;
        text->positionScaleY = 1.19999995f;
        AdjustScreenSpaceWithParams_0(&(*text), 0);
        text->pvrSurfaceIndex = g_movesListCommands[index];
        text->halfScreenX = (position->x - offset) + 296.0f;
        text->halfScreenY = 352.0f;
        text->positionScaleX = 1.0f;
        text->positionScaleY = 1.0f;
        AdjustScreenSpaceWithParams_0(&(*text), 0);
        progress = &(g_movesListProgressBar);
        progress->halfScreenX = (position->x - offset) + 292.0f;
        progress->positionScaleY = -(g_movesListProgress[index] * 304.0f);
        if (!(1.0f > g_movesListProgress[index]))
            progress->colour = 0x4ff03122U;
        else if (!(0.25f > g_movesListProgress[index]))
            progress->colour = 0x7fffaa54U;
        else
            progress->colour = 0x7f507daeU;
        AdjustScaledScreenSpaceWithRenderFlags(&(*progress));
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const MoveSkillTables kMoveSkillTables = {
    {{0x00000000U, 0x00000318U, 0x00000000U}, {0x00000000U, 0x0000034fU, 0x00000101U}, {0x00000000U, 0x0000031aU, 0x00000102U},
        {0x00000000U, 0x000003efU, 0x00000103U}, {0x00000000U, 0x00000345U, 0x00000104U}, {0x00000000U, 0x00000363U, 0x00000105U},
        {0x00000000U, 0x00000319U, 0x00000106U}, {0x00000000U, 0x0593046dU, 0x0000020eU}, {0x00000000U, 0x0000058eU, 0x0000010fU},
        {0x00000000U, 0x00000382U, 0x00000110U}, {0x00000000U, 0x050a026bU, 0x00000211U}, {0x00000000U, 0x00000509U, 0x00000112U},
        {0x00000000U, 0x000004b3U, 0x000001d5U}, {0x00800000U, 0x048402c9U, 0x00000201U}, {0x04000000U, 0x023b0532U, 0x0000020fU},
        {0x40400000U, 0x00000249U, 0x0000021fU}, {0x00000040U, 0x04790478U, 0x00000220U}, {0x00000002U, 0x024b02ccU, 0x00000221U},
        {0x00000020U, 0x05940574U, 0x00000224U}},
    {{0x00000000U, 0x00000366U, 0x00000107U}, {0x00000000U, 0x00000351U, 0x00000108U}, {0x00000000U, 0x00000314U, 0x00000209U},
        {0x00000000U, 0x059e0405U, 0x0000020aU}, {0x00000000U, 0x00000530U, 0x0000000bU}, {0x00000000U, 0x038e04b2U, 0x0000000cU},
        {0x00000000U, 0x00000315U, 0x0000010dU}, {0x00000000U, 0x05980470U, 0x00000213U}, {0x00000000U, 0x0597037eU, 0x00000214U},
        {0x00000000U, 0x04760364U, 0x000002d6U}, {0x00000000U, 0x00000531U, 0x000001d7U}, {0x40200000U, 0x05990508U, 0x00000009U},
        {0x01000000U, 0x0000038dU, 0x0000021eU}, {0x00000004U, 0x000005cbU, 0x0000021eU}, {0x00000010U, 0x04530452U, 0x00000222U},
        {0x00000008U, 0x047d047cU, 0x00000223U}, {0x00001000U, 0x024d02e0U, 0x00000025U}, {0x00000200U, 0x05a30575U, 0x000002d8U}},
    {{0x00000000U, 0x000003a3U, 0x00000015U}, {0x00000000U, 0x000005c4U, 0x00000016U}, {0x00000000U, 0x000004b5U, 0x00000017U},
        {0x00000000U, 0x000004b4U, 0x00000018U}, {0x00000000U, 0x0000050cU, 0x00000019U}, {0x00000000U, 0x000005f6U, 0x0000001aU},
        {0x00000000U, 0x0000047eU, 0x0000001bU}, {0x00000000U, 0x00000418U, 0x00000015U}, {0x00000000U, 0x00000416U, 0x00000015U},
        {0x00000100U, 0x00000603U, 0x0000001cU}, {0x00002000U, 0x00000396U, 0x00000026U}, {0x00000080U, 0x03710390U, 0x00000027U},
        {0x00004000U, 0x00000372U, 0x0000001dU}, {0x00008000U, 0x000003a1U, 0x00000028U}},
    {nullptr, kMoveSkillTables.hand, kMoveSkillTables.leg, kMoveSkillTables.throws}, {0, 0, 0x20, 0x40},
    {80, 0, 0, 0, 80, 30, 0, 50, 20, 0, 0, 0, 0, 0, 0, 0, 2, 4, 4, 4, 8, 8, 8, 8, 8, 16, 16, 16, 16, 16, 16, 16, 16, 16, 32, 32, 32, 32, 32, 32, 32, 32, 32,
        32}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kMovesMenuHandCommands[17][7] = {{1, 0, 0, 0, 0, 0, 0}, {2, 2, 0, 0, 0, 0, 0}, {2, 3, 0, 0, 0, 0, 0}, {3, 2, 2, 0, 0, 0, 0},
    {3, 3, 3, 0, 0, 0, 0}, {3, 2, 3, 0, 0, 0, 0}, {3, 3, 2, 0, 0, 0, 0}, {3, 0, 7, 1, 0, 0, 0}, {4, 2, 0, 7, 1, 0, 0}, {4, 3, 0, 7, 1, 0, 0},
    {5, 2, 2, 0, 7, 1, 0}, {5, 3, 3, 0, 7, 1, 0}, {2, 4, 0, 0, 0, 0, 0}, {3, 3, 0, 1, 0, 0, 0}, {4, 2, 3, 3, 0, 0, 0}, {4, 3, 2, 2, 0, 0, 0},
    {6, 2, 3, 3, 0, 7, 1}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kMovesMenuLegCommands[16][7] = {{1, 1, 0, 0, 0, 0, 0}, {2, 2, 1, 0, 0, 0, 0}, {2, 3, 1, 0, 0, 0, 0}, {3, 2, 2, 1, 0, 0, 0},
    {3, 3, 3, 1, 0, 0, 0}, {3, 2, 3, 1, 0, 0, 0}, {3, 3, 2, 1, 0, 0, 0}, {5, 2, 3, 0, 7, 1, 0}, {5, 3, 2, 0, 7, 1, 0}, {2, 4, 1, 0, 0, 0, 0},
    {4, 4, 0, 7, 1, 0, 0}, {4, 2, 2, 1, 1, 0, 0}, {4, 2, 3, 3, 1, 0, 0}, {4, 3, 2, 2, 1, 0, 0}, {6, 3, 2, 2, 0, 7, 1}, {4, 4, 6, 7, 1, 0, 0}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kMovesMenuThrowCommands[14][7] = {{1, 5, 0, 0, 0, 0, 0}, {2, 2, 5, 0, 0, 0, 0}, {2, 3, 5, 0, 0, 0, 0}, {3, 2, 2, 5, 0, 0, 0},
    {3, 3, 3, 5, 0, 0, 0}, {3, 2, 3, 5, 0, 0, 0}, {3, 3, 2, 5, 0, 0, 0}, {1, 5, 0, 0, 0, 0, 0}, {1, 5, 0, 0, 0, 0, 0}, {4, 2, 6, 7, 5, 0, 0},
    {4, 2, 3, 3, 5, 0, 0}, {5, 3, 2, 2, 5, 5, 0}, {5, 2, 6, 7, 5, 0, 0}, {5, 2, 2, 6, 7, 5, 0}};
#endif
