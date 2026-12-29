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
#include "s1/initialization_dc.h"
#include "s1/player_stats_dc.h"
#include "platform/dc/sdk_dc.h"

static const uint16_t kMovesGlyphIds[8] = {268, 264, 272, 0x8110, 296, 265, 269, 303};
static const uint32_t kMovesGlyphColours[8] = {0xffbfac00U, 0xffe04343U, 0xff9f9f9fU, 0xff9f9f9fU, 0xff333333U, 0xff3a6aadU, 0xff48cd1fU, 0xff333333U};
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static const int16_t kMoveBarSprites[2][3] = {{3, 4, 3}, {6, 5, 6}};
static const int16_t kTrainingBarSprites[2][3] = {{9, 10, 9}, {12, 11, 12}};
static const int16_t kMovesBarFlags[3][3] = {{0, 0, 0x100}, {0, 0, 0x100}, {0x200, 0, 0x100}};
#elif defined(SHENMUE_S1_SHC)
static const int16_t kMoveTrackSprites[3] = {5, 6, 5};
static const int16_t kMoveThumbSprites[3] = {8, 7, 8};
static const int16_t kTrainingTrackSprites[3] = {11, 12, 11};
static const int16_t kTrainingThumbSprites[3] = {14, 13, 14};
static const int16_t kMoveTrackFlags[3] = {0, 0, 0x100};
static const int16_t kMoveThumbFlags[3] = {0, 0, 0x100};
static const int16_t kMoveEndFlags[3] = {0x200, 0, 0x100};
#else
static const int16_t kMovesBarSprites[2][2][3] = {{{5, 6, 5}, {8, 7, 8}}, {{11, 12, 11}, {14, 13, 14}}};
static const int16_t kMovesBarFlags[3][3] = {{0, 0, 0x100}, {0, 0, 0x100}, {0x200, 0, 0x100}};
#endif
static const int16_t kMovesBarX[3] = {56, 320, 584};
static const int16_t kMovesBarUnused[4] = {0x80, 0x140, 0x200, 0};
static const float kMovesBarScale[3] = {1.0f, 32.0f, 1.0f};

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
#if SHENMUE_DC_HOST
    yaw = MAPCTRL_GetDirection();
#else
    yaw = navGetPlayerLocalYaw();
#endif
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
    file = UI_LoadFile("model/item", "WAZAHYOU.SPR", SHEN_NAME4('W', 'A', 'Z', '1'), 0x20000);
    if (!file)
        return false;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    LoadSpriteTextureListSized(file, bytes, g_wzogSurfaces);
#else
    LoadSpriteTextureList(file, bytes, g_wzogSurfaces);
#endif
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
        count = (int8_t)g_playerStats.moveSets[bank - 1].count;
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
            if (ordinal < first)
                continue;
            if (!WZOG_CreateListRow(bank, destination, index, mode))
                return false;
            ++visible;
            ++destination;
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
        command = entries[(int16_t)g_playerStats.moveSets[0].moveValue[index]].command;
        buttons = kMovesMenuHandCommands[command];
        sprintf(text, "%s", kMovesMenuHandCommandText[command]);
    } else if (bankId == 2) {
        set = &g_playerStats.moveSets[1];
        entries = kMovesMenuLeg;
        usage = g_wzogUsageCounts[1][index];
        command = entries[(int16_t)g_playerStats.moveSets[1].moveValue[index]].command;
        buttons = kMovesMenuLegCommands[command];
        sprintf(text, "%s", kMovesMenuLegCommandText[command]);
    } else if (bankId == 3) {
        set = &g_playerStats.moveSets[2];
        entries = kMovesMenuThrow;
        usage = g_wzogUsageCounts[2][index];
        command = entries[(int16_t)g_playerStats.moveSets[2].moveValue[index]].command;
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
    WZOG_PadText(text, 6);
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
        WZOG_PadAsciiText(text, 18);
        return WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, foreground, background, 0);
    }
    sprintf(text, "%s", entry->name);
    WZOG_PadText(text, 6);
    return WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, foreground, background);
}

uint16_t GetMovePreviewAnimation(uint8_t animationSet, uint8_t move);
int32_t SetMoveShortcut(int16_t animationSet, int16_t move);

uint32_t WZOG_InitMoves(int16_t index, int16_t mode, int16_t bankId) {
    register uint32_t result = 0;
    int16_t move;
    int16_t progress;
    const uint8_t *command;
    const MoveSetRuntimeState *const set0 = &g_playerStats.moveSets[0];
    const MoveSetRuntimeState *const set1 = &g_playerStats.moveSets[1];
    const MoveSetRuntimeState *const set2 = &g_playerStats.moveSets[2];
    if (!bankId) {
        if (index < (int8_t)set0->count)
            bankId = 1;
        else if (index < (int8_t)set0->count + (int8_t)set1->count) {
            index -= (int8_t)set0->count;
            bankId = 2;
        } else if (index < (int8_t)set0->count + (int8_t)set1->count + (int8_t)set2->count) {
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
        move = set2->moveValue[index];
        progress = set2->learnValue[index];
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
#if defined(SHENMUE_S1_SHC)
            lcdmRenderButtonGlyphs(command);
            g_wzogPreview.previewAnimation = GetMovePreviewAnimation(bankId, move);
#else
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
#endif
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
    int32_t category;
    if ((uint8_t)mode) {
#if defined(SHENMUE_S1_SHC)
        category = (int8_t)g_wzogTraining.category;
#else
        category = g_wzogTraining.category;
#endif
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
            if (((int8_t)g_wzogTraining.u.trainingSelections[category] & 0x3f) > 0) {
                --g_wzogTraining.u.trainingSelections[category];
                SOND_ExecuteAICACommand(0x108ab, 0, 0);
                WZOG_InitMoves((int8_t)g_wzogTraining.u.trainingSelections[category], 0, category);
                g_wzogList.listPage = (int8_t)g_wzogTraining.u.trainingSelections[category] / 15;
                if ((int8_t)g_wzogTraining.u.trainingSelections[category] < first) {
                    g_wzogList.listTargetX = g_wzogList.listX + -40.0f;
                    g_wzogList.listScrollDirection = 0;
                    if (!(uint8_t)mode)
                        BuildSlidingMoveRow();
                }
            }
        } else if (buttons & 0x4000U) {
            if (((int8_t)g_wzogTraining.u.trainingSelections[category] & 0x3f) < maximum) {
                ++g_wzogTraining.u.trainingSelections[category];
                SOND_ExecuteAICACommand(0x108ab, 0, 0);
                WZOG_InitMoves((int8_t)g_wzogTraining.u.trainingSelections[category], 0, category);
                g_wzogList.listPage = (int8_t)g_wzogTraining.u.trainingSelections[category] / 15;
                if ((int8_t)g_wzogTraining.u.trainingSelections[category] > last) {
                    g_wzogList.listTargetX = g_wzogList.listX + 40.0f;
                    g_wzogList.listScrollDirection = 1;
                    if (!(uint8_t)mode)
                        BuildSlidingMoveRow();
                }
            }
        }
    }
    if (g_wzogList.listTargetX != g_wzogList.listX) {
        if (g_wzogList.listScrollDirection) {
            g_wzogList.listScrollDirection = 0;
            g_wzogList.listX = g_wzogList.listTargetX;
            g_wzogList.listMarkerX = g_wzogList.listMarkerX - g_wzogList.listMarkerStep;
            if (g_wzogList.listQueuedScroll > 0) {
                --g_wzogList.listQueuedScroll;
                g_wzogList.listScrollDirection = 1;
                g_wzogList.listTargetX = g_wzogList.listX + 40.0f;
            }
        } else {
            g_wzogList.listQueuedScroll = 0;
            g_wzogList.listScrollDirection = 0;
            g_wzogList.listX = g_wzogList.listTargetX;
            g_wzogList.listMarkerX = g_wzogList.listMarkerX + g_wzogList.listMarkerStep;
        }
    }
}

#if !defined(SHENMUE_S1_SHC)
void DrawMovesProgress(const ScreenSpaceFillParams *packet);
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define WZOG_JAPANESE_LABELS 1
#else
#define WZOG_JAPANESE_LABELS 0
#endif

static void DrawMovesPacket(const ScreenSpaceParams *packet, uint32_t alpha, int32_t filtered);

void WZOG_DrawMovesList(void *parameter) {
    const int16_t training = ((int16_t)((uintptr_t)(parameter)));
#if !WZOG_JAPANESE_LABELS
    int16_t labels[6] = {2, 3, 0, 1, 9, 10};
    int16_t trainingLabels[6] = {4, 5, 2, 3, 15, 16};
#endif
    int32_t first;
    int32_t end;
#if !WZOG_JAPANESE_LABELS
    const int16_t *bank;
#endif
    float barWidth;
    float markerScale;
    float halfMarker;
    float footerY;
    int32_t index;
    int32_t row;
    float selectedX;
    float shortcutX;
    float focusX;
    int32_t flags;
    int8_t shortcutSet;
    int8_t shortcutMove;
    int8_t focusSet;
    int8_t focusMove;
    int8_t category;
#if defined(SHENMUE_S1_SHC)
    int32_t focusFlags;
#else
    int8_t focusFlags;
#endif
    int32_t count0;
    int32_t base;
#if !WZOG_JAPANESE_LABELS
    if (!g_framePresentationPermission)
        return;
#endif
    g_wzogBackgroundSprite.depthOrScale = g_wzogTraining.transitionOffset;
    DrawMovesPacket(&g_wzogBackgroundSprite, 0, true);
    if (!(g_wzogTransitionFlags & 0xf0U) && (int8_t)g_wzogTraining.menuState != 8)
        return;
    first = ((int32_t)((g_wzogList.listX + -320.0f) / 40.0f + ((float)(!training))));
    if (g_wzogList.listScrollDirection)
        ++first;
    end = first + 14;
    if (training) {
        if (end >= (int8_t)g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])
            end = (int8_t)g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category];
#if !WZOG_JAPANESE_LABELS
        bank = &trainingLabels[4];
#endif
    } else {
#if defined(SHENMUE_S1_SHC) && !WZOG_JAPANESE_LABELS
        bank = &labels[4];
#endif
        if (end >= (int8_t)g_wzogTraining.trainingMoveCounts[0])
            end = (int8_t)g_wzogTraining.trainingMoveCounts[0];
#if !defined(SHENMUE_S1_SHC)
        bank = &labels[4];
#endif
    }
    g_wzogFooter.maxExtent = g_wzogTraining.transitionOffset + 4.0f;
    g_wzogFooter.halfScreenY = 403.0f;
    g_wzogFooter.colour = 0x7f0000ff;
    DrawScreenSpaceFill(&g_wzogFooter);
    g_wzogFooter.halfScreenY = 365.0f;
    g_wzogFooter.colour = 0x7f0000ff;
    DrawScreenSpaceFill(&g_wzogFooter);
    g_wzogMarker.depthOrScale = g_wzogTraining.transitionOffset + 5.0f;
    g_wzogMarker.halfScreenX = 616.0f;
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
#if WZOG_JAPANESE_LABELS
    g_wzogMarker.pvrSurfaceIndex = (int16_t)(training ? g_wzogSurfaces[13] : g_wzogSurfaces[7]);
#else
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
    bank -= 2;
#endif
    DrawScreenSpaceSprite(&g_wzogMarker);
    footerY = g_wzogFooter.halfScreenY;
    g_wzogFooter.halfScreenY = footerY - (footerY + -99.0f) / 2.0f;
    g_wzogFooter.colour = 0x7fff0000;
    DrawScreenSpaceFill(&g_wzogFooter);
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
#if WZOG_JAPANESE_LABELS
    g_wzogMarker.pvrSurfaceIndex = (int16_t)(training ? g_wzogSurfaces[2] : g_wzogSurfaces[0]);
#else
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
    bank -= 2;
#endif
    DrawScreenSpaceSprite(&g_wzogMarker);
    g_wzogFooter.halfScreenY = 99.0f;
    g_wzogFooter.colour = 0x7fff0000;
    DrawScreenSpaceFill(&g_wzogFooter);
    g_wzogMarker.halfScreenY = g_wzogFooter.halfScreenY;
#if WZOG_JAPANESE_LABELS
    g_wzogMarker.pvrSurfaceIndex = (int16_t)(training ? g_wzogSurfaces[3] : g_wzogSurfaces[1]);
#else
    g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[(uint16_t)(bank[g_wzogAnimationSet])]));
#endif
    DrawScreenSpaceSprite(&g_wzogMarker);
    barWidth = (float)(kMovesBarX[2] - kMovesBarX[0]) / 16.0f;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    markerScale = barWidth;
    markerScale /= (float)((int16_t)g_wzogList.listPageCount + 1);
#else
    markerScale = barWidth / (float)((int16_t)g_wzogList.listPageCount + 1);
#endif
    halfMarker = markerScale * 16.0f / 2.0f;
    for (index = 0; index < 3; ++index) {
#if WZOG_JAPANESE_LABELS
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kTrainingBarSprites[0][index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMoveBarSprites[0][index]]));
        g_wzogListArrow.flags14 = kMovesBarFlags[0][index];
#elif defined(SHENMUE_S1_SHC)
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kTrainingTrackSprites[index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMoveTrackSprites[index]]));
        g_wzogListArrow.flags14 = kMoveTrackFlags[index];
#else
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[1][0][index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[0][0][index]]));
        g_wzogListArrow.flags14 = kMovesBarFlags[0][index];
#endif
        g_wzogListArrow.halfScreenX = kMovesBarX[index];
        if (index == 1)
            g_wzogListArrow.positionScaleX = barWidth;
        else
            g_wzogListArrow.positionScaleX = 1.0f;
        g_wzogListArrow.positionScaleX = kMovesBarScale[index];
        g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 2.0f;
        DrawScreenSpaceSprite(&g_wzogListArrow);
#if WZOG_JAPANESE_LABELS
        g_wzogListArrow.pvrSurfaceIndex = (int16_t)g_wzogSurfaces[(training ? kTrainingBarSprites[1] : kMoveBarSprites[1])[index]];
        g_wzogListArrow.flags14 = kMovesBarFlags[1][index];
#elif defined(SHENMUE_S1_SHC)
        g_wzogListArrow.pvrSurfaceIndex = (int16_t)g_wzogSurfaces[training ? kTrainingThumbSprites[index] : kMoveThumbSprites[index]];
        g_wzogListArrow.flags14 = kMoveThumbFlags[index];
#else
        if (training)
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[1][1][index]]));
        else
            g_wzogListArrow.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[kMovesBarSprites[0][1][index]]));
        g_wzogListArrow.flags14 = kMovesBarFlags[1][index];
#endif
        g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
        if (index == 0) {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX - halfMarker;
        } else if (index == 2) {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX + halfMarker;
        } else {
            g_wzogListArrow.halfScreenX = g_wzogList.listMarkerX;
            g_wzogListArrow.positionScaleX = markerScale;
            g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 3.0f;
        }
        DrawScreenSpaceSprite(&g_wzogListArrow);
    }
    for (row = first; row < end; ++row) {
        const float step = ((float)(row)) * 40.0f;
        float underlineX;
        if (training) {
            g_wzogListText.halfScreenX = (g_wzogList.listX - step) + 256.0f;
            underlineX = 252.0f;
        } else {
            g_wzogListText.halfScreenX = (g_wzogList.listX - step) + 296.0f;
            underlineX = 292.0f;
        }
        g_wzogUnderline.halfScreenX = (g_wzogList.listX - step) + underlineX;
        if (g_wzogMoveIds[row] != -1) {
            g_wzogListText.pvrSurfaceIndex = g_wzogMoveIds[row];
            g_wzogListText.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
#if !WZOG_JAPANESE_LABELS
            if (g_wzogAnimationSet) {
                g_wzogListText.angle = 0x4000;
                g_wzogListText.scaledWidth = 256;
                g_wzogListText.scaledHeight = 32;
                g_wzogListText.halfScreenY = 162.0f;
            }
#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            if (!g_wzogAnimationMode)
#endif
                DrawScreenSpaceSprite(&g_wzogListText);
#if !WZOG_JAPANESE_LABELS
            if (g_wzogAnimationSet) {
                g_wzogListText.angle = 0;
                g_wzogListText.scaledWidth = 32;
                g_wzogListText.scaledHeight = 512;
                g_wzogListText.halfScreenY = 152.0f;
            }
#endif
        }
        if (g_wzogMoveIndices[row] != -1) {
            g_wzogListCommand.depthOrScale = g_wzogTraining.transitionOffset + 4.0f;
#if !WZOG_JAPANESE_LABELS
            g_wzogListCommand.angle = 0;
#endif
            if (g_wzogAnimationSet && g_wzogMoveState[row]) {
                float y = 0.0f;
                int32_t glyph;
                g_wzogListCommand.halfScreenX = g_wzogListText.halfScreenX + -4.0f;
                for (glyph = 0; glyph < ((int8_t)(g_wzogMoveState[row][0])); ++glyph) {
                    const uint8_t code = g_wzogMoveState[row][glyph + 1];
                    g_wzogListCommand.pvrSurfaceIndex = kMovesGlyphIds[code] & 0x7fffU;
                    g_wzogListCommand.halfScreenY = y + 280.0f;
                    if (code == 2)
                        g_wzogListCommand.angle = 0x4000;
                    else if (code == 3)
                        g_wzogListCommand.angle = 0xc000;
                    g_wzogListCommand.scaledWidth = 32;
                    g_wzogListCommand.scaledHeight = 32;
                    if (code == 4) {
                        g_wzogListCommand.positionScaleX = 1.0f;
                        g_wzogListCommand.positionScaleY = 1.0f;
                    } else {
                        g_wzogListCommand.positionScaleX = 0.8f;
                        g_wzogListCommand.positionScaleY = 0.8f;
                    }
                    AdjustScreenSpaceWithParams(&g_wzogListCommand, kMovesGlyphColours[code], 0);
                    g_wzogListCommand.flags14 = 0;
                    g_wzogListCommand.angle = 0;
                    if (kMovesGlyphIds[code] == 303)
                        y += 26.0f;
                    else if (glyph + 1 < ((int8_t)(g_wzogMoveState[row][0])))
                        y += kMovesGlyphIds[g_wzogMoveState[row][glyph + 2]] == 303 ? 25.0f : 32.0f;
                    else
                        y += 32.0f;
                }
            } else {
                g_wzogListCommand.pvrSurfaceIndex = g_wzogMoveIndices[row];
                g_wzogListCommand.halfScreenX = g_wzogListText.halfScreenX;
                g_wzogListCommand.halfScreenY = 360.0f;
                g_wzogListCommand.scaledWidth = 32;
                g_wzogListCommand.scaledHeight = 512;
#if WZOG_JAPANESE_LABELS
                g_wzogListCommand.positionScaleX = 1.0f;
                g_wzogListCommand.positionScaleY = 1.0f;
                DrawScreenSpaceSprite(&g_wzogListCommand);
#elif defined(SHENMUE_S1_SHC)
                g_wzogListCommand.positionScaleX = 1.0f;
                g_wzogListCommand.positionScaleY = 1.0f;
                g_wzogListCommand.angle = 0;
                if (!g_wzogMoveState[row] && g_wzogAnimationSet) {
                    g_wzogListCommand.angle = 0x4000;
                    g_wzogListCommand.scaledWidth = 256;
                    g_wzogListCommand.scaledHeight = 32;
                    g_wzogListCommand.halfScreenY = 320.0f;
                }
#if defined(SHENMUE_TARGET_S1_DC_EU)
                if (((uint16_t)(g_wzogListCommand.pvrSurfaceIndex)) != 0xffff && !g_wzogAnimationMode)
#else
                if (((uint16_t)(g_wzogListCommand.pvrSurfaceIndex)) != 0xffff)
#endif
                    DrawScreenSpaceSprite(&g_wzogListCommand);
#else
                g_wzogListCommand.angle = 0;
                if (!g_wzogMoveState[row] && g_wzogAnimationSet) {
                    g_wzogListCommand.angle = 0x4000;
                    g_wzogListCommand.scaledWidth = 256;
                    g_wzogListCommand.scaledHeight = 32;
                    g_wzogListCommand.halfScreenY = 320.0f;
                }
                g_wzogListCommand.positionScaleX = 1.0f;
                g_wzogListCommand.positionScaleY = 1.0f;
                if (((uint16_t)(g_wzogListCommand.pvrSurfaceIndex)) != 0xffff)
                    DrawScreenSpaceSprite(&g_wzogListCommand);
#endif
            }
            if (g_wzogMoveIndices[row] != -1) {
                g_wzogUnderline.maxExtent = g_wzogTraining.transitionOffset + 2.0f;
                g_wzogUnderline.scaledHeight = 1;
                g_wzogUnderline.halfScreenY = 404.0f;
                g_wzogUnderline.positionScaleY = -(((float)(((int16_t)(g_wzogMoveList[row])))) / 100.0f * 304.0f);
                if (((int16_t)(g_wzogMoveList[row])) >= 12)
                    g_wzogUnderline.colour = 0x7fffaa54U;
                else
                    g_wzogUnderline.colour = 0x7f507daeU;
#if defined(SHENMUE_S1_SHC)
                DrawScaledScreenSpaceFill(&g_wzogUnderline);
#else
                DrawMovesProgress(&g_wzogUnderline);
#endif
                g_wzogUnderline.maxExtent = g_wzogTraining.transitionOffset + 3.0f;
                g_wzogUnderline.halfScreenY += g_wzogUnderline.positionScaleY;
                g_wzogUnderline.positionScaleY = -(((float)(g_wzogMoveUsageDelta[row])) / 100.0f * 304.0f);
                g_wzogUnderline.colour = 0x7f7777ffU;
                if (g_wzogMoveUsageDelta[row] < 0)
                    g_wzogUnderline.colour = 0x7f333377U;
#if defined(SHENMUE_S1_SHC)
                DrawScaledScreenSpaceFill(&g_wzogUnderline);
#else
                DrawMovesProgress(&g_wzogUnderline);
#endif
            }
        }
    }
    selectedX = (g_wzogList.listX - ((float)(((int8_t)(g_wzogTraining.u.trainingSelections[training ? g_wzogTraining.category : 0])))) * 40.0f) +
                252.0f;
    shortcutX = selectedX;
    focusX = selectedX;
    g_wzogSelectionBar.maxExtent = g_wzogTraining.transitionOffset + 1.0f;
    g_wzogSelectionBar.halfScreenX = shortcutX;
    g_wzogSelectionBar.scaledWidth = 48;
    g_wzogSelectionBar.colour = g_wzogPackedStyle;
    DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent, g_wzogSelectionBar.colour,
        0xbf0000ffU, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
    shortcutSet = (int8_t)g_wzogTraining.shortcutSet;
    flags = 0;
    shortcutMove = (int8_t)g_wzogTraining.shortcutMove;
    focusSet = (int8_t)g_wzogTraining.selectedTrainingSet;
    focusMove = (int8_t)g_wzogTraining.trainingFocusMoveIndex;
    if (training) {
        category = (int8_t)g_wzogTraining.category;
        if (shortcutSet == category && first <= shortcutMove && shortcutMove < end) {
            flags = 1;
            shortcutX = (g_wzogList.listX - ((float)(shortcutMove)) * 40.0f) + 252.0f;
        }
        if (focusSet == category) {
            focusFlags = (int8_t)g_wzogTraining.trainingFocusFlags[focusSet];
            if ((focusFlags & 0x80) && first <= focusMove && focusMove < end) {
                focusX = (g_wzogList.listX - ((float)(focusMove)) * 40.0f) + 252.0f;
                flags |= 2;
            }
        }
    } else {
        count0 = (int8_t)g_playerStats.moveSets[0].count;
        base = 0;
        if (shortcutSet == 2)
            base = count0;
        else if (shortcutSet == 3)
            base = (int8_t)g_playerStats.moveSets[1].count + count0;
        if (first <= shortcutMove + base + 1 && shortcutMove + base + 1 < end) {
            flags = 1;
            shortcutX = (g_wzogList.listX - ((float)(shortcutMove + base)) * 40.0f) + 252.0f;
        }
        focusFlags = (int8_t)g_wzogTraining.trainingFocusFlags[focusSet];
        if (focusFlags & 0x80) {
            base = 0;
            if (focusSet == 2)
                base = count0;
            else if (focusSet == 3)
                base = (int8_t)g_playerStats.moveSets[1].count + count0;
            if (first <= focusMove + base + 1 && focusMove + base + 1 < end) {
                flags |= 2;
                focusX = (g_wzogList.listX - ((float)(focusMove + base)) * 40.0f) + 252.0f;
            }
        }
    }
    if (flags & 1) {
        if (selectedX != shortcutX) {
            g_wzogSelectionBar.halfScreenX = shortcutX;
            g_wzogSelectionBar.scaledWidth = 32;
            g_wzogSelectionBar.colour = 0x1f00ff00U;
            DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent,
                g_wzogSelectionBar.colour, 0xbf00ff00U, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
        }
        g_wzogMarker.halfScreenX = shortcutX;
        g_wzogMarker.halfScreenY = g_wzogSelectionBar.halfScreenY + 18.0f;
        g_wzogMarker.scaledHeight = 32;
#if WZOG_JAPANESE_LABELS
        if (training)
            g_wzogMarker.pvrSurfaceIndex = (int16_t)g_wzogSurfaces[17];
        else
            g_wzogMarker.pvrSurfaceIndex = (int16_t)g_wzogSurfaces[9];
#else
        if (training)
            g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[20]));
        else
            g_wzogMarker.pvrSurfaceIndex = ((int16_t)(g_wzogSurfaces[12]));
#endif
        DrawMovesPacket(&g_wzogMarker, ((uint32_t)(g_wzogPopupSelection)) << 24, false);
        g_wzogMarker.scaledHeight = 64;
    }
    if ((flags & 2) && selectedX != focusX && focusFlags) {
        g_wzogSelectionBar.halfScreenX = focusX;
        g_wzogSelectionBar.scaledWidth = 32;
        g_wzogSelectionBar.colour = 0x1fff0000U;
        DrawBorderedRectangle(g_wzogSelectionBar.halfScreenX, g_wzogSelectionBar.halfScreenY, g_wzogSelectionBar.maxExtent,
            g_wzogSelectionBar.colour, 0xbfff0000U, g_wzogSelectionBar.scaledWidth, g_wzogSelectionBar.scaledHeight);
    }
}

static void DrawMovesPacket(const ScreenSpaceParams *packet, uint32_t alpha, int32_t mode) {
    OriginalStrip strip;
    uint32_t filtered;
#if !WZOG_JAPANESE_LABELS
    if (!g_framePresentationPermission)
        return;
#endif
    filtered = ((uint16_t)(mode));
    if (filtered == 1)
        njTextureFilterMode(1);
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    if (!filtered)
        (&strip)->corner0 = alpha | 0xffffffU;
    UILayout_BuildQuad(&strip, packet->alignmentType, ((int32_t)(packet->halfScreenX)), ((int32_t)(packet->halfScreenY)), packet->scaledWidth, packet->scaledHeight,
        packet->positionScaleX, packet->positionScaleY, packet->angle);
    (&strip)->flags |= packet->flags14 | 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, packet->pvrSurfaceIndex, packet->depthOrScale);
    if (filtered == 1)
        njTextureFilterMode(0);
}

#undef WZOG_JAPANESE_LABELS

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
    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->corner0 = params->colour;
    UILayout_BuildQuad(&strip, params->alignmentType, ((int32_t)(params->halfScreenX)), ((int32_t)(params->halfScreenY)), params->scaledWidth,
        params->scaledHeight, params->positionScaleX, params->positionScaleY, params->angle);
    (&strip)->flags |= 0x400U;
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
    DrawScreenSpaceSprite(&g_movesMenuBackground);
    rule->halfScreenY = 395.0f;
    rule->colour = 0x7f0000ffU;
    DrawScreenSpaceFill(&(*rule));
    rule->halfScreenY = 319.0f;
    rule->colour = 0x7f0000ffU;
    DrawScreenSpaceFill(&(*rule));
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[7]));
    DrawScreenSpaceSprite(&(*category));
    rule->halfScreenY -= (rule->halfScreenY - 91.0f) / 2.0f;
    rule->colour = 0x7fff0000U;
    DrawScreenSpaceFill(&(*rule));
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[0]));
    DrawScreenSpaceSprite(&(*category));
    rule->halfScreenY = 91.0f;
    rule->colour = 0x7fff0000U;
    DrawScreenSpaceFill(&(*rule));
    category->halfScreenY = rule->halfScreenY;
    category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[2]));
    DrawScreenSpaceSprite(&(*category));
    position->blinkFrames = (position->blinkFrames + 1) & 0x1f;
    if (!(position->blinkFrames & 0x10)) {
        if (position->page > 0) {
            arrow->halfScreenX = 608.0f;
            arrow->flags14 = 0x100;
            DrawScreenSpaceSprite(&(*arrow));
        }
        if (position->page < position->pageCount - 1) {
            arrow->halfScreenX = 32.0f;
            arrow->flags14 = 0;
            DrawScreenSpaceSprite(&(*arrow));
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
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_movesListCommands[index];
        text->halfScreenX = (position->x - offset) + 296.0f;
        text->halfScreenY = 352.0f;
        text->positionScaleX = 1.0f;
        text->positionScaleY = 1.0f;
        DrawScreenSpaceSprite(&(*text));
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

#define SHENMUE_WZOG_LIST_OWNER
#include "s1/task/wzog_menu_tables_dc.inc"
#undef SHENMUE_WZOG_LIST_OWNER
#endif
