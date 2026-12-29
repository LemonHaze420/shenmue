#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/wzog_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/input_dc.h"
#include "s1/player_control_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/initialization_dc.h"
#include <mathf.h>
#include <stdio.h>
#include <string.h>
#include "s1/task/cycle_man_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/time_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/collision_dc.h"
#include "platform/dc/ninja_dc.h"
#if !MATCHING
int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces);
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static constexpr uint16_t kTrainingSpriteSlots[4] = {18, 15, 0, 7};
#else
static constexpr uint16_t kTrainingSpriteSlots[4] = {21, 18, 0, 9};
#endif
static constexpr int16_t kTrainingOffsetX[4] = {0, -192, 192, 0};
static constexpr int16_t kTrainingOffsetY[4] = {-128, 0, 0, 128};
static constexpr int16_t kTrainingListExtents[10] = {0, 128, 170, 192, 240, 240, 240, 240, 240, 0};
static SHEN_CONSTEXPR const char *kTrainingTitles[4] = {"Train All ", "Train Hand ", "Train Leg ", "Train Throw "};
static SHEN_CONSTEXPR const char *kTrainingSubtitles[4] = {"Moves Equally", "Moves Only", "Moves Only", "Moves Only"};
static SHEN_CONSTEXPR const char *kTrainingFocusTitles[4] = {"train moves equally", "Hand Moves Training", "Leg Moves Training", "Throw Moves Training"};

int16_t CreateMoveName(const MovesMenuEntry *entry, int16_t progress);

static void RebuildTrainingMenu();
static void DrawTrainingMenu(void *);

static void TrainingCallback(TaskData *unused0);

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define TRAINING_NO_WIDTH 128
#else
#define TRAINING_NO_WIDTH 64
#endif

void EnqueueSYGH() {
    int32_t index;
    int32_t choice;
    PadCaptureEntry *const input = AllocateClearedPADCEntry();
    g_wzogInput = input;
    HLib_EnqueueTaskWithoutParameter(TrainingCallback, 8, 0);
    HLib_EnqueueTaskWithoutParameter(WZOG_UpdateMoveHelp, 5, 0);
    g_wzogRefreshState = 0;
    g_wzogTask = nullptr;
    g_wzogPopupTask = nullptr;
    g_wzogList.listX = -304.0f;
    g_wzogList.listY = 240.0f;
    g_wzogList.listSpeed = 1.0f;
    g_wzogList.backgroundSpeedY = 0;
    g_wzogList.listQueuedScroll = 0;
    g_wzogTraining.transitionOffset = 1.0f;
    g_wzogTraining.menuState = 0;
    g_wzogTraining.category = 0;
    g_wzogTraining.menuTimer = 90;
    g_wzogTraining.confirmationChoice = 0;
    g_wzogTraining.menuVisible = 0;
    g_wzogTraining.trainingTextBank = nullptr;
    g_wzogTraining.trainingBank = nullptr;
    g_wzogTraining.trainingListVisible = 0;
    g_wzogTraining.helpPopupState = 0;
    g_wzogTraining.trainingFocusMoveSet = 0;
    g_wzogTraining.trainingFocusSelectionMode = -1;
    g_wzogTraining.shortcutSet = 1;
    g_wzogTraining.shortcutMove = 0;
    g_wzogTraining.selectedTrainingSet = 0;
    g_wzogTraining.trainingFocusMoveIndex = 0;
    WZOG_SyncTrainingFocus();
    g_wzogCategorySprite.flags14 = 0;
    g_wzogCategorySprite.scaledWidth = 128;
    g_wzogCategorySprite.scaledHeight = 128;
    g_wzogCategorySprite.positionScaleX = 1.0f;
    g_wzogCategorySprite.positionScaleY = 1.0f;
    g_wzogCategorySprite.depthOrScale = g_wzogTraining.transitionOffset + 1.0f;
    g_wzogCategorySprite.angle = 0;
    g_wzogCategorySprite.alignmentType = 5;
    for (index = 0; index < 4; ++index)
        g_wzogTraining.u.trainingSelections[index] = 0;
    g_wzogPopupTextSprite.flags14 = 0;
    g_wzogPopupTextSprite.angle = 0;
    g_wzogPopupTextSprite.depthOrScale = g_wzogTraining.transitionOffset + 7.0f;
    g_wzogPopupTextSprite.alignmentType = 5;
    for (choice = 0; choice < 2; ++choice) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
        if (!choice) {
            g_wzogChoiceSprites[0].halfScreenX = 240.0f;
            g_wzogChoiceSprites[0].scaledWidth = 64;
        } else {
            g_wzogChoiceSprites[1].halfScreenX = 400.0f;
            g_wzogChoiceSprites[1].scaledWidth = TRAINING_NO_WIDTH;
        }
        g_wzogChoiceSprites[choice].halfScreenY = g_wzogList.listY + 66.0f;
#else
        if (!choice)
            g_wzogChoiceSprites[0].halfScreenX = 240.0f;
        else
            g_wzogChoiceSprites[1].halfScreenX = 400.0f;
        g_wzogChoiceSprites[choice].scaledWidth = 64;
        g_wzogChoiceSprites[choice].halfScreenY = g_wzogList.listY + 70.0f;
#endif
        g_wzogChoiceSprites[choice].flags14 = 0;
        g_wzogChoiceSprites[choice].scaledHeight = 32;
        g_wzogChoiceSprites[choice].positionScaleX = 1.0f;
        g_wzogChoiceSprites[choice].positionScaleY = 1.0f;
        g_wzogChoiceSprites[choice].angle = 0;
        g_wzogChoiceSprites[choice].depthOrScale = g_wzogTraining.transitionOffset + 7.0f;
        g_wzogChoiceSprites[choice].alignmentType = 5;
    }
    g_wzogBackgroundSprite.flags14 = 0;
    g_wzogBackgroundSprite.scaledWidth = 256;
    g_wzogBackgroundSprite.scaledHeight = 256;
    g_wzogBackgroundSprite.positionScaleX = 1.0f;
    g_wzogBackgroundSprite.positionScaleY = 1.0f;
    g_wzogBackgroundSprite.depthOrScale = g_wzogTraining.transitionOffset;
    g_wzogBackgroundSprite.angle = 0;
    g_wzogBackgroundSprite.alignmentType = 5;
    g_wzogListText.halfScreenY = 152.0f;
    g_wzogListText.flags14 = 0;
    g_wzogListText.scaledWidth = 32;
    g_wzogListText.scaledHeight = 512;
    g_wzogListText.positionScaleX = 1.0f;
    g_wzogListText.positionScaleY = 1.0f;
    g_wzogListText.depthOrScale = g_wzogTraining.transitionOffset + 3.0f;
    g_wzogListText.angle = 0;
    g_wzogListText.alignmentType = 5;
    g_wzogListCommand.positionScaleX = 1.0f;
    g_wzogListCommand.positionScaleY = 1.0f;
    g_wzogListCommand.scaledWidth = 32;
    g_wzogListCommand.scaledHeight = 512;
    g_wzogListCommand.flags14 = 0;
    g_wzogListCommand.angle = 0;
    g_wzogListCommand.depthOrScale = g_wzogTraining.transitionOffset + 3.0f;
    g_wzogListCommand.alignmentType = 5;
    g_wzogSelectionBar.halfScreenY = 215.0f;
    g_wzogSelectionBar.scaledWidth = 48;
    g_wzogSelectionBar.scaledHeight = 379;
    g_wzogSelectionBar.colour = 0x1f0000ff;
    g_wzogSelectionBar.maxExtent = g_wzogTraining.transitionOffset + 1.0f;
    g_wzogHelpRectangle.centreX = 320.0f;
    g_wzogHelpRectangle.x = 264.0f;
    g_wzogHelpRectangle.width = 256;
    g_wzogHelpRectangle.height = 176;
    g_wzogHelpRectangle.depth = 8.0f;
    g_wzogHelpRectangle.colour = 0x7f000000;
    g_wzogUnderline.halfScreenX = 320.0f;
    g_wzogUnderline.halfScreenY = 404.0f;
    g_wzogUnderline.scaledWidth = 32;
    g_wzogUnderline.scaledHeight = 1;
    g_wzogUnderline.positionScaleX = 1.0f;
    g_wzogUnderline.positionScaleY = 1.0f;
    g_wzogUnderline.maxExtent = g_wzogTraining.transitionOffset + 1.0f;
    g_wzogUnderline.colour = 0x7f507dae;
    g_wzogUnderline.angle = 0;
    g_wzogUnderline.alignmentType = 1;
    g_wzogFooter.halfScreenX = 288.0f;
    g_wzogFooter.halfScreenY = 403.0f;
    g_wzogFooter.scaledWidth = 608;
    g_wzogFooter.scaledHeight = 1;
    g_wzogFooter.colour = 0x7f0000ff;
    g_wzogFooter.maxExtent = g_wzogTraining.transitionOffset + 2.0f;
    g_wzogMarker.flags14 = 0;
    g_wzogMarker.halfScreenX = 616.0f;
    g_wzogMarker.halfScreenY = 403.0f;
    g_wzogMarker.scaledWidth = 32;
    g_wzogMarker.scaledHeight = 64;
    g_wzogMarker.positionScaleX = 1.0f;
    g_wzogMarker.positionScaleY = 1.0f;
    g_wzogMarker.depthOrScale = g_wzogTraining.transitionOffset + 5.0f;
    g_wzogMarker.angle = 0;
    g_wzogMarker.alignmentType = 5;
    g_wzogListArrow.flags14 = 0;
    g_wzogListArrow.halfScreenY = 432.0f;
    g_wzogListArrow.scaledWidth = 16;
    g_wzogListArrow.scaledHeight = 16;
    g_wzogListArrow.positionScaleX = 1.0f;
    g_wzogListArrow.positionScaleY = 1.0f;
    g_wzogListArrow.depthOrScale = g_wzogTraining.transitionOffset + 2.0f;
    g_wzogListArrow.angle = 0;
    g_wzogListArrow.alignmentType = 1;
    g_wzogHelpTextSprite.flags14 = 0;
    g_wzogHelpTextSprite.halfScreenX = 320.0f;
    g_wzogHelpTextSprite.scaledWidth = 512;
    g_wzogHelpTextSprite.scaledHeight = 32;
    g_wzogHelpTextSprite.positionScaleX = 1.0f;
    g_wzogHelpTextSprite.positionScaleY = 1.0f;
    g_wzogHelpTextSprite.depthOrScale = 12.0f;
    g_wzogHelpTextSprite.angle = 0;
    g_wzogHelpTextSprite.alignmentType = 5;
}

void WZOG_SyncTrainingFocus() {
    int16_t move;
    int16_t set;
    MoveSetRuntimeState *bank;
    bank = &g_playerStats.moveSets[0];
    g_wzogTraining.u.trainingSelections[1] = bank->countOrUnknown & 0x3fU;
    g_wzogTraining.trainingFocusFlags[1] = bank->countOrUnknown & 0xc0U;
    g_wzogTraining.trainingMoveCounts[1] = bank->count;
    bank = &g_playerStats.moveSets[1];
    g_wzogTraining.u.trainingSelections[2] = bank->countOrUnknown & 0x3fU;
    g_wzogTraining.trainingFocusFlags[2] = bank->countOrUnknown & 0xc0U;
    g_wzogTraining.trainingMoveCounts[2] = bank->count;
    bank = &g_playerStats.moveSets[2];
    g_wzogTraining.u.trainingSelections[3] = bank->countOrUnknown & 0x3fU;
    g_wzogTraining.trainingFocusFlags[3] = bank->countOrUnknown & 0xc0U;
    g_wzogTraining.trainingMoveCounts[3] = bank->count;
    if (g_wzogTraining.trainingFocusFlags[1] & 0xc0U)
        g_wzogTraining.trainingFocusMoveSet = 1;
    else if (g_wzogTraining.trainingFocusFlags[2] & 0xc0U)
        g_wzogTraining.trainingFocusMoveSet = 2;
    else if (g_wzogTraining.trainingFocusFlags[3] & 0xc0U)
        g_wzogTraining.trainingFocusMoveSet = 3;
    g_wzogTraining.category = g_wzogTraining.trainingFocusMoveSet;
    g_wzogTraining.selectedTrainingSet = g_wzogTraining.category;
    if (g_wzogTraining.trainingFocusFlags[(int8_t)g_wzogTraining.selectedTrainingSet] & 0x80U) {
        g_wzogTraining.trainingFocusMoveIndex = g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.selectedTrainingSet];
        if (((int8_t)g_wzogTraining.selectedTrainingSet) == 1)
            bank = &g_playerStats.moveSets[0];
        else if (((int8_t)g_wzogTraining.selectedTrainingSet) == 2)
            bank = &g_playerStats.moveSets[1];
        else
            bank = &g_playerStats.moveSets[2];
        while (g_wzogTraining.trainingFocusMoveIndex < ((int8_t)(bank->count))) {
            if (((int16_t)(bank->learnValue[g_wzogTraining.trainingFocusMoveIndex])) < 100 || ((int8_t)(bank->count)) - 1 <= g_wzogTraining.trainingFocusMoveIndex)
                break;
            ++g_wzogTraining.trainingFocusMoveIndex;
        }
        bank->countOrUnknown = (bank->countOrUnknown & 0xc0U) | ((uint8_t)(g_wzogTraining.trainingFocusMoveIndex));
    }
    g_wzogTraining.u.trainingSelections[1] = 0;
    g_wzogTraining.u.trainingSelections[2] = 0;
    g_wzogTraining.u.trainingSelections[3] = 0;
    GetMoveShortcutSelection(&set, &move);
    if (!set) {
        set = 1;
        move = 0;
    } else {
        int16_t index;
        if (set == 1)
            bank = &g_playerStats.moveSets[0];
        else if (set == 2)
            bank = &g_playerStats.moveSets[1];
        else if (set == 3)
            bank = &g_playerStats.moveSets[2];
        for (index = 0; index < ((int8_t)(bank->count)); ++index) {
            if (((int16_t)(bank->moveValue[index])) == move) {
                move = index;
                break;
            }
        }
        if (index >= ((int8_t)(bank->count)))
            move = 0;
    }
    g_wzogTraining.shortcutSet = ((uint8_t)(set));
    g_wzogTraining.shortcutMove = ((int8_t)(move));
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define TRAINING_YES "\xb2\xf9\xb0\xf7"
#define TRAINING_NO "\xb0\xf7\xb0\xf7\xb3\xac"
#define TRAINING_CHOICE_STYLE 1
#else
#define TRAINING_YES "Yes"
#define TRAINING_NO "No "
#define TRAINING_CHOICE_STYLE 0
#endif

#if defined(SHENMUE_S1_SHC)
typedef int8_t TrainingMenuState;
#else
typedef uint8_t TrainingMenuState;
#endif

static void TrainingCallback(TaskData *unused0) {
    uint16_t finished = 0;
    uint16_t pressed;
    uint16_t repeated;
    Vector3 position;
    ScreenSpaceParams *const background = &g_wzogBackgroundSprite;
    if ((g_pauseActiveState & 2) || g_wzogTraining.helpPopupState) {
        repeated = 0;
        pressed = 0;
    } else {
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_JP)
        pressed = PADC_GetInput(g_wzogInput)->pressedPriority;
        repeated = WZOG_RepeatInput(1, pressed, PADC_GetInput(g_wzogInput)->held);
#else
        PadCaptureEntry **const input = &g_wzogInput;
        pressed = PADC_GetInput(*input)->pressedPriority;
        repeated = WZOG_RepeatInput(1, pressed, PADC_GetInput(*input)->held);
#endif
    }
    g_wzogPackedStyle += g_wzogPackedLayout;
    if (g_wzogPackedStyle >= 0x3f7f7fffU) {
        g_wzogPackedStyle = 0x3f7f7fffU;
        g_wzogPackedLayout = 0xfffbfc00U;
    } else if (g_wzogPackedStyle <= 0x3f0000ffU) {
        g_wzogPackedStyle = 0x3f0000ffU;
        g_wzogPackedLayout = 0x40400U;
    }
    g_wzogPopupSelection = ((uint16_t)(g_wzogPopupSelection + g_wzogPopupItemCount));
    if (((int16_t)(g_wzogPopupSelection)) >= 255) {
        g_wzogPopupSelection = 255;
        g_wzogPopupItemCount = ((uint16_t)(-8));
    } else if (((int16_t)(g_wzogPopupSelection)) < 1) {
        g_wzogPopupSelection = 0;
        g_wzogPopupItemCount = 8;
    }
    switch (g_wzogTraining.menuState) {
    case 0:
        if (g_wzogTransitionFlags & 0x0fU) {
            uint32_t yaw;
            PadCaptureEntry **const previousInput = &g_wzogPreviousInput;
            EnqueueSICN(0x21, 1);
            SOND_ExecuteAICACommand(0x408ab, 0, 0);
            *previousInput = shenUpdateInputsInto(g_wzogInput);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            g_wzogAnimationSet = GetLanguage();
#else
            g_wzogAnimationSet = 1;
#endif
            WZOG_SetLanguageScale();
            SetNewAuthorGameState(9);
            CHAR_SetMotionFlags(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 3, 0);
#if SHENMUE_DC_HOST
            yaw = MAPCTRL_GetDirection();
#else
            yaw = navGetPlayerLocalYaw();
#endif
            CHAR_GetPosition(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &position);
            position.y += 1.6f;
            CAME_SetEyePosition(&position);
            position.x = SHEN_FMA(CalculateFixedSine(yaw), .17f, position.x);
            position.z += -(CalculateFixedCosine(yaw) * .17f);
            CAME_SetTargetPosition(&position);
            WZOG_SyncTrainingFocus();
            if ((TrainingMenuState)g_wzogTraining.category == 0) {
                UI_SetDefaultHelp(31, 0);
                g_wzogTraining.trainingTextBank = nullptr;
            } else if ((TrainingMenuState)g_wzogTraining.category == 1) {
                UI_SetDefaultHelp(32, 0);
                g_wzogTraining.trainingTextBank = kMovesMenuHand;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[0];
            } else if ((TrainingMenuState)g_wzogTraining.category == 2) {
                UI_SetDefaultHelp(33, 0);
                g_wzogTraining.trainingTextBank = kMovesMenuLeg;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[1];
            } else if ((TrainingMenuState)g_wzogTraining.category == 3) {
                UI_SetDefaultHelp(34, 0);
                g_wzogTraining.trainingTextBank = kMovesMenuThrow;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[2];
            }
            g_wzogTraining.confirmationChoice = 0;
            RebuildTrainingMenu();
            ApplyMoveUsageSkillProgression(CommitProgress | EaseProgress);
            g_wzogTraining.trainingListVisible = 0;
            g_wzogTraining.menuVisible = 1;
            g_wzogList.listX = -304.0f;
            g_wzogList.listY = 240.0f;
            g_wzogList.listScrollDirection = 0;
            g_wzogTraining.menuState = 1;
            g_wzogTraining.menuTimer = 90;
        }
        break;
    case 1: {
#if defined(SHENMUE_S1_SHC)
        if ((uint8_t)UI_IconSlideIn((IconMenuPosition *)&g_wzogList, 320.0f)) {
#else
        const float speed = SHEN_FABS(320.0f - g_wzogList.listX) / 2.0f;
        g_wzogList.listSpeed = speed > 64.0f ? g_wzogList.listSpeed * 2.0f : speed;
        g_wzogList.listSpeed = (g_wzogList.listSpeed < 1.0f ? 1.0f : (64.0f < g_wzogList.listSpeed ? 64.0f : g_wzogList.listSpeed));
        g_wzogList.listX += g_wzogList.listSpeed;
        if (!(g_wzogList.listX < 320.0f)) {
            g_wzogList.listX = 320.0f;
#endif
            g_wzogTraining.menuState = 2;
            g_wzogList.listSpeed = 1.0f;
        }
        break;
    }
    case 2:
        if (pressed & 0x200U) {
            SOND_ExecuteAICACommand(0x308ab, 0, 0);
            finished = 2;
        } else if (pressed & 0x400U) {
            if ((TrainingMenuState)g_wzogTraining.category) {
                SOND_ExecuteAICACommand(0x500ab, 0, 0);
                SICN_SetUiStateBits(0x26, 1);
            }
            PAUS_SetFreeState();
            g_wzogSavedHelpToken = UI_GetDefaultHelp(1) & 0xff;
            UI_SetDefaultHelp(13, 0);
            g_wzogTraining.menuState = 3;
            background->halfScreenX = g_wzogList.listX + kTrainingOffsetX[(int8_t)g_wzogTraining.category];
            background->halfScreenY = g_wzogList.listY + kTrainingOffsetY[(int8_t)g_wzogTraining.category];
            g_wzogList.listSpeed = (g_wzogList.listX - background->halfScreenX) / 12.8f;
            g_wzogList.backgroundSpeedY = (256.0f - background->halfScreenY) / 12.8f;
            switch ((TrainingMenuState)g_wzogTraining.category) {
            case 0: {
                SOND_ExecuteAICACommand(0x208ab, 0, 0);
                g_wzogTraining.trainingFocusMoveSet = g_wzogTraining.category;
                g_wzogTraining.trainingFocusSelectionMode = 0;
                g_wzogTraining.trainingFocusFlags[1] &= 0x3fU;
                g_wzogTraining.trainingFocusFlags[2] &= 0x3fU;
                g_wzogTraining.trainingFocusFlags[3] &= 0x3fU;
                g_wzogTraining.menuState = 5;
                g_wzogTraining.menuTimer = 90;
                UI_SetDefaultHelp(0, 0);
                UI_SICNClearAll();
                break;
            }
            case 1: {
                int32_t index;
                const MoveSetRuntimeState *const moves = &g_playerStats.moveSets[0];
#if defined(SHENMUE_S1_SHC)
                const uint8_t *const count = &moves->count;
                for (index = 0; index < (int8_t)*count; ++index) {
#else
                for (index = 0; index < (int8_t)moves->count; ++index) {
#endif
                    g_wzogMoveUsageDelta[index] = ((int16_t)(g_wzogUsageCounts[0][index]));
                    g_wzogMoveList[index] = moves->learnValue[index];
                }
                break;
            }
            case 2: {
                int32_t index;
                const MoveSetRuntimeState *const moves = &g_playerStats.moveSets[1];
#if defined(SHENMUE_S1_SHC)
                const uint8_t *const count = &moves->count;
                for (index = 0; index < (int8_t)*count; ++index) {
#else
                for (index = 0; index < (int8_t)moves->count; ++index) {
#endif
                    g_wzogMoveUsageDelta[index] = ((int16_t)(g_wzogUsageCounts[1][index]));
                    g_wzogMoveList[index] = moves->learnValue[index];
                }
                break;
            }
            case 3: {
                int32_t index;
                const MoveSetRuntimeState *const moves = &g_playerStats.moveSets[2];
#if defined(SHENMUE_S1_SHC)
                const uint8_t *const count = &moves->count;
                for (index = 0; index < (int8_t)*count; ++index) {
#else
                for (index = 0; index < (int8_t)moves->count; ++index) {
#endif
                    g_wzogMoveUsageDelta[index] = ((int16_t)(g_wzogUsageCounts[2][index]));
                    g_wzogMoveList[index] = moves->learnValue[index];
                }
                break;
            }
            }
            RebuildTrainingMenu();
        } else if (pressed & 0xf000U) {
            if ((pressed & 0x1000U) && (int8_t)g_wzogTraining.category != 0) {
                SOND_ExecuteAICACommand(0x8ab, 0, 0);
                g_wzogTraining.category = 0;
                g_wzogTraining.trainingTextBank = nullptr;
                g_wzogTraining.trainingBank = nullptr;
                UI_SetDefaultHelp(31, 0);
            }
            if ((pressed & 0x2000U) && (int8_t)g_wzogTraining.category != 3) {
                SOND_ExecuteAICACommand(0x8ab, 0, 0);
                g_wzogTraining.category = 3;
                g_wzogTraining.trainingTextBank = kMovesMenuThrow;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[2];
                UI_SetDefaultHelp(34, 0);
            }
            if ((pressed & 0x4000U) && (int8_t)g_wzogTraining.category != 1) {
                SOND_ExecuteAICACommand(0x8ab, 0, 0);
                g_wzogTraining.category = 1;
                g_wzogTraining.trainingTextBank = kMovesMenuHand;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[0];
                UI_SetDefaultHelp(32, 0);
            }
            if ((pressed & 0x8000U) && (int8_t)g_wzogTraining.category != 2) {
                SOND_ExecuteAICACommand(0x8ab, 0, 0);
                g_wzogTraining.category = 2;
                g_wzogTraining.trainingTextBank = kMovesMenuLeg;
                g_wzogTraining.trainingBank = &g_playerStats.moveSets[1];
                UI_SetDefaultHelp(33, 0);
            }
            RebuildTrainingMenu();
        }
        break;
    case 3:
        if (background->halfScreenX != g_wzogList.listX)
            background->halfScreenX += g_wzogList.listSpeed;
        if (background->halfScreenY != 256.0f)
            background->halfScreenY += g_wzogList.backgroundSpeedY;
        if (background->positionScaleX < 7.2f)
            background->positionScaleX += .5f;
        background->positionScaleY += 0.28f;
        if (background->positionScaleY > 4.4f) {
#if defined(SHENMUE_S1_SHC)
            background->positionScaleX = 7.2f;
            background->positionScaleY = 4.4f;
#else
            background->positionScaleY = 4.4f;
            background->positionScaleX = 7.2f;
#endif
            background->halfScreenX = g_wzogList.listX;
            background->halfScreenY = 256.0f;
            g_wzogTraining.menuState = 6;
            RebuildTrainingMenu();
            g_wzogList.listPageCount = ((uint16_t)(((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])) / 15));
            g_wzogList.listPage = ((uint16_t)(((int8_t)(g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.category])) / 14));
            if (g_wzogList.listPage) {
                g_wzogList.listQueuedScroll = ((int8_t)(g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.category])) - 14;
                g_wzogList.listTargetX = 360.0f;
            } else {
                g_wzogList.listTargetX = g_wzogList.listX;
                g_wzogList.listQueuedScroll = 0;
            }
            g_wzogList.listSpeed = 1.0f;
            g_wzogList.backgroundSpeedY = 1.0f;
#if defined(SHENMUE_S1_SHC)
            g_wzogList.listMarkerX = ((float)(kTrainingListExtents[(int16_t)g_wzogList.listPageCount])) + 320.0f;
            g_wzogList.listMarkerStep =
                (g_wzogList.listMarkerX + ((float)(kTrainingListExtents[(int16_t)g_wzogList.listPageCount])) - 320.0f);
            g_wzogList.listMarkerStep /= ((float)(((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])) - 14));
#else
            g_wzogList.listMarkerX = ((float)(kTrainingListExtents[g_wzogList.listPageCount])) + 320.0f;
            g_wzogList.listMarkerStep =
                (g_wzogList.listMarkerX + ((float)(kTrainingListExtents[g_wzogList.listPageCount])) - 320.0f) / ((float)(((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])) - 14));
#endif
            if (g_wzogList.listTargetX != g_wzogList.listX)
                g_wzogList.listScrollDirection = 1;
        }
        break;
    case 4:
#if defined(SHENMUE_S1_SHC)
        position.x = g_wzogList.listX + kTrainingOffsetX[(int8_t)g_wzogTraining.category];
        if (background->halfScreenX != position.x)
            background->halfScreenX += g_wzogList.listSpeed;
        position.y = g_wzogList.listY + kTrainingOffsetY[(int8_t)g_wzogTraining.category];
        if (background->halfScreenY != position.y)
            background->halfScreenY += g_wzogList.backgroundSpeedY;
#else
        if (background->halfScreenX != g_wzogList.listX + kTrainingOffsetX[(int8_t)g_wzogTraining.category])
            background->halfScreenX += g_wzogList.listSpeed;
        if (background->halfScreenY != g_wzogList.listY + kTrainingOffsetY[(int8_t)g_wzogTraining.category])
            background->halfScreenY += g_wzogList.backgroundSpeedY;
#endif
        if (background->positionScaleX > 0.8f)
            background->positionScaleX -= .5f;
        background->positionScaleY -= 0.28f;
        if (background->positionScaleY < 0.8f) {
            PAUS_ClearFreeState();
            SICN_SetUiStateBits(0x21, 1);
            RebuildTrainingMenu();
            g_wzogTraining.menuState = 2;
            background->positionScaleX = 0.8f;
            background->positionScaleY = 0.8f;
            g_wzogList.listSpeed = 1.0f;
            g_wzogList.backgroundSpeedY = 1.0f;
            RebuildTrainingMenu();
        }
        break;
    case 6:
        if (pressed & 0x400U) {
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            g_wzogTraining.confirmationPhase = 1;
            g_wzogTraining.menuState = 7;
        } else if (pressed & 0x200U) {
#if !defined(SHENMUE_S1_SHC)
            int8_t count;
#endif
            int32_t index;
            g_wzogTraining.menuState = 4;
            UI_SetDefaultHelp(((int8_t)(g_wzogSavedHelpToken)), 0);
            SICN_SetUiStateBits(0x21, 1);
            SOND_ExecuteAICACommand(0x308ab, 0, 0);
            g_wzogList.listX = 320.0f;
#if defined(SHENMUE_S1_SHC)
            position.x = g_wzogList.listX + kTrainingOffsetX[(int8_t)g_wzogTraining.category];
            g_wzogList.listSpeed = (position.x - background->halfScreenX) / 12.8f;
            position.y = g_wzogList.listY + kTrainingOffsetY[(int8_t)g_wzogTraining.category];
            g_wzogList.backgroundSpeedY = (position.y - background->halfScreenY) / 12.8f;
#else
            g_wzogList.listSpeed = (g_wzogList.listX + kTrainingOffsetX[(int8_t)g_wzogTraining.category] - background->halfScreenX) / 12.8f;
            g_wzogList.backgroundSpeedY = (g_wzogList.listY + kTrainingOffsetY[(int8_t)g_wzogTraining.category] - background->halfScreenY) / 12.8f;
#endif
#if defined(SHENMUE_S1_SHC)
            for (index = 0; index < (int8_t)g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category]; ++index) {
#else
            count = ((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category]));
            for (index = 0; index < count; ++index) {
#endif
                if (g_wzogMoveIds[index] != -1) {
                    ReleaseSpriteTexture(g_wzogMoveIds[index]);
                    ReleaseSpriteTexture(g_wzogMoveIndices[index]);
                }
                g_wzogMoveIds[index] = -1;
                g_wzogMoveIndices[index] = -1;
                g_wzogMoveState[index] = nullptr;
            }
        } else if ((repeated & 0x4000U) && g_wzogTraining.confirmationChoice != 0) {
            SOND_ExecuteAICACommand(0x8ab, 0, 0);
            g_wzogTraining.confirmationChoice = 0;
            if (g_wzogChoiceSprites[0].pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_wzogChoiceSprites[0].pvrSurfaceIndex);
            if (g_wzogChoiceSprites[1].pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_wzogChoiceSprites[1].pvrSurfaceIndex);
            g_wzogChoiceSprites[0].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_YES, 64, 0xff00, 0xf000, TRAINING_CHOICE_STYLE);
            g_wzogChoiceSprites[1].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_NO, TRAINING_NO_WIDTH, 0xf777, 0xf000, TRAINING_CHOICE_STYLE);
        } else if ((repeated & 0x8000U) && g_wzogTraining.confirmationChoice != 1) {
            SOND_ExecuteAICACommand(0x8ab, 0, 0);
            g_wzogTraining.confirmationChoice = 1;
            if (g_wzogChoiceSprites[0].pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_wzogChoiceSprites[0].pvrSurfaceIndex);
            if (g_wzogChoiceSprites[1].pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_wzogChoiceSprites[1].pvrSurfaceIndex);
            g_wzogChoiceSprites[0].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_YES, 64, 0xf777, 0xf000, TRAINING_CHOICE_STYLE);
            g_wzogChoiceSprites[1].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_NO, TRAINING_NO_WIDTH, 0xff00, 0xf000, TRAINING_CHOICE_STYLE);
        }
        break;
    case 7:
        if (g_wzogTraining.confirmationPhase == 1) {
            g_wzogChoiceSprites[g_wzogTraining.confirmationChoice].positionScaleX += .25f;
            g_wzogChoiceSprites[g_wzogTraining.confirmationChoice].positionScaleY += .25f;
            if (!(g_wzogChoiceSprites[g_wzogTraining.confirmationChoice].positionScaleX < 2.0f)) {
                g_wzogChoiceSprites[g_wzogTraining.confirmationChoice].positionScaleX = 1.0f;
                g_wzogChoiceSprites[g_wzogTraining.confirmationChoice].positionScaleY = 1.0f;
                g_wzogTraining.confirmationPhase = 2;
            }
        } else if (g_wzogTraining.confirmationPhase <= 8)
            ++g_wzogTraining.confirmationPhase;
        else {
            g_wzogTraining.confirmationPhase = 0;
            if (!g_wzogTraining.confirmationChoice) {
                PAUS_ClearFreeState();
                SICN_SetUiStateBits(0x821, 1);
                g_wzogTraining.menuState = 8;
                WZOG_LoadPreview(g_wzogTraining.category, ((int8_t)(g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.category])), 1);
                g_wzogTraining.transitionOffset = -50.0f;
            } else {
                SOND_ExecuteAICACommand(0x208ab, 0, 0);
                g_wzogTraining.menuState = 5;
                g_wzogTraining.trainingFocusFlags[1] &= 0x3fU;
                g_wzogTraining.trainingFocusFlags[2] &= 0x3fU;
                g_wzogTraining.trainingFocusFlags[3] &= 0x3fU;
                g_wzogTraining.trainingFocusFlags[(int8_t)g_wzogTraining.category] |= 0x40U;
                g_wzogTraining.trainingFocusMoveSet = g_wzogTraining.category;
                g_wzogTraining.trainingFocusSelectionMode = 0;
                UI_SetDefaultHelp(0, 0);
                UI_SICNClearAll();
            }
            RebuildTrainingMenu();
        }
        break;
    case 8:
        if (g_wzogAnimationMode) {
            int32_t row;
            g_wzogAnimationMode = 0;
            for (row = 0; row < ((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])); ++row) {
                g_wzogMoveIds[row] = CreateMoveName(&g_wzogTraining.trainingTextBank[(int16_t)g_wzogTraining.trainingBank->moveValue[row]], g_wzogMoveList[row]);
#if !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
                if ((int16_t)g_wzogMoveList[row] < 12) {
                    if (g_wzogAnimationSet)
                        g_wzogMoveIndices[row] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, "unknown", 256, 0xf000, 0x0fff, 0);
                    else
                        g_wzogMoveIndices[row] = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask,
                                                                                "\xb0\xc6\xb0\xc9\xb0\xcb\xa1\xa1\xa1\xa1\xa1\xa1", 256, 0xf000, 0x0fff);
                }
#endif
            }
            PAUS_ClearFreeState();
        } else {
            if (pressed & 0x400U) {
                if (((int16_t)(g_wzogMoveList[((int8_t)(g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.category]))])) >= 100)
                    SOND_ExecuteAICACommand(0x800ab, 0, 0);
                else {
                    PAUS_SetFreeState();
                    SOND_ExecuteAICACommand(0x208ab, 0, 0);
                    g_wzogTraining.trainingFocusMoveSet = g_wzogTraining.category;
                    g_wzogTraining.trainingFocusSelectionMode = 1;
                    g_wzogTraining.trainingFocusMoveIndex = ((int8_t)(g_wzogTraining.u.trainingSelections[g_wzogTraining.trainingFocusMoveSet]));
                    g_wzogTraining.trainingFocusFlags[1] &= 0x3fU;
                    g_wzogTraining.trainingFocusFlags[2] &= 0x3fU;
                    g_wzogTraining.trainingFocusFlags[3] &= 0x3fU;
                    g_wzogTraining.trainingFocusFlags[(int8_t)g_wzogTraining.category] |= 0x40U;
                    g_wzogTraining.trainingFocusFlags[(int8_t)g_wzogTraining.category] |= 0x80U;
                    g_wzogTraining.menuTimer = 90;
                    g_wzogTraining.menuState = 9;
                    UI_SetDefaultHelp(0, 0);
                    UI_SICNClearAll();
                    RebuildTrainingMenu();
                    DestroyForMovesScreen();
                }
            } else if (pressed & 0x40U) {
                int32_t row;
                g_wzogAnimationSet = (g_wzogAnimationSet + 1) & 1U;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
                WZOG_SetLanguageScale();
#endif
                g_wzogAnimationMode = 1;
                for (row = 0; row < ((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])); ++row) {
                    ReleaseSpriteTexture(g_wzogMoveIds[row]);
                    g_wzogMoveIds[row] = -1;
#if !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
                    if (((int16_t)(g_wzogMoveList[row])) < 12)
                        if (g_wzogMoveIndices[row] != -1) {
                            ReleaseSpriteTexture(g_wzogMoveIndices[row]);
                            g_wzogMoveIndices[row] = -1;
                        }
#endif
                }
#if !(defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP))
                WZOG_SetLanguageScale();
#endif
                PAUS_SetFreeState();
            } else if (pressed & 0x200U) {
                PAUS_SetFreeState();
                SOND_ExecuteAICACommand(0x308ab, 0, 0);
                g_wzogTraining.menuState = 6;
                RebuildTrainingMenu();
                DestroyForMovesScreen();
                SICN_SetUiStateBits(0x26, 1);
            }
        }
        WZOG_UpdateListInput(1, repeated);
        WZOG_UpdatePreview();
        break;
    case 5:
    case 9:
        if (--g_wzogTraining.menuTimer < 0) {
            PAUS_ClearFreeState();
            if ((TrainingMenuState)g_wzogTraining.menuState == 9 || !g_wzogTraining.trainingFocusSelectionMode)
                finished = 3;
            else
                finished = 1;
        }
        break;
    }
    if (finished) {
        int32_t index;
        if (((int8_t)g_wzogTraining.menuState) == 5 || ((int8_t)g_wzogTraining.menuState) == 9) {
            int32_t rangeIndex;
            for (rangeIndex = 0; rangeIndex < ((int32_t)(sizeof(g_wzogPopupSurfaces) / sizeof(g_wzogPopupSurfaces[0]))); ++rangeIndex) {
                if (g_wzogPopupSurfaces[rangeIndex] != -1)
                    ReleaseSpriteTexture(g_wzogPopupSurfaces[rangeIndex]);
                g_wzogPopupSurfaces[rangeIndex] = -1;
            }
            if (((int8_t)g_wzogTraining.menuState) == 9) {
                WzogSurfaceId *const extra = &g_wzogTrainingExtraSurface;
                if (*extra != -1)
                    ReleaseSpriteTexture(*extra);
                g_wzogTrainingExtraSurface = -1;
            }
        }
        for (index = 0; index < 2; ++index) {
            if (g_wzogTrainingCaptions[index] != -1)
                ReleaseSpriteTexture(g_wzogTrainingCaptions[index]);
            g_wzogTrainingCaptions[index] = -1;
            if (g_wzogChoiceSprites[index].pvrSurfaceIndex != -1)
                ReleaseSpriteTexture(g_wzogChoiceSprites[index].pvrSurfaceIndex);
            g_wzogChoiceSprites[index].pvrSurfaceIndex = -1;
        }
        FreeMovesListSurfaces(0);
        g_wzogTraining.menuVisible = 0;
        g_wzogTraining.menuState = 0;
        if (finished == 3) {
            g_playerStats.moveSets[0].countOrUnknown = g_wzogTraining.u.trainingSelections[1] | g_wzogTraining.trainingFocusFlags[1];
            g_playerStats.moveSets[1].countOrUnknown = g_wzogTraining.u.trainingSelections[2] | g_wzogTraining.trainingFocusFlags[2];
            g_playerStats.moveSets[2].countOrUnknown = g_wzogTraining.u.trainingSelections[3] | g_wzogTraining.trainingFocusFlags[3];
        }
        CHAR_SetMotionFlags(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 3, 1);
        CAME_SetConversationInactive(0);
        SetNewAuthorGameState(0);
        shenUpdateInputsInto(g_wzogPreviousInput);
        g_wzogTransitionFlags = 0;
        UI_SetDefaultHelp(0, 0);
        UI_SICNClearAll();
#if defined(SHENMUE_S1_SHC)
        UI_ICSVRequest(0xff);
#else
        UI_ICSVRequest(-1);
#endif
    }
    if (g_wzogTraining.menuVisible)
        SubmitRenderCallback(DrawTrainingMenu, nullptr);
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define WZOG_JP_TRAINING 1
#include "s1/task/wzog_training_dc.h"
#define TRAINING_TITLE kTrainingDescriptions[(int8_t)g_wzogTraining.category]
#define TRAINING_SUBTITLE kTrainingDescriptionFirst
#define TRAINING_CHOOSE_MOVE kTrainingChooseMove
#define TRAINING_CHOOSE_DETAIL kTrainingChooseMoveDetail
#else
#define WZOG_JP_TRAINING 0
#define TRAINING_TITLE kTrainingTitles[(int8_t)g_wzogTraining.category]
#define TRAINING_SUBTITLE kTrainingSubtitles[(int8_t)g_wzogTraining.category]
#define TRAINING_CHOOSE_MOVE "Wish to train"
#define TRAINING_CHOOSE_DETAIL "specific moves?"
#endif

static void RebuildTrainingMenu() {
    int32_t index;
    char text[128];
#if defined(SHENMUE_S1_SHC)
    switch ((int8_t)g_wzogTraining.menuState) {
#else
    switch (g_wzogTraining.menuState) {
#endif
    case 0: {
        const uint32_t bytes = ((uint32_t)(shenOpenFile("sprite", "SYUGYOU.SPR")));
        void *const file = HLib_AllocHeapMemBlock(bytes, SHEN_NAME4('W', 'A', 'Z', '2'));
        shenLoadFile("sprite", "SYUGYOU.SPR", file, bytes);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        LoadSpriteTextureListSized(file, bytes, g_wzogSurfaces);
#else
        LoadSpriteTextureList(file, bytes, g_wzogSurfaces);
#endif
        HLib_FreeTaskDataDefault(((TaskData *)(file)));
#if WZOG_JP_TRAINING
        g_wzogBackgroundSprite.pvrSurfaceIndex = g_wzogSurfaces[6];
#else
        g_wzogBackgroundSprite.pvrSurfaceIndex = g_wzogSurfaces[8];
#endif
        g_wzogBackgroundSprite.positionScaleX = 0.8f;
        g_wzogBackgroundSprite.positionScaleY = 0.8f;
        g_wzogChoiceSprites[0].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_YES, 64, 0xff00, 0xf000, TRAINING_CHOICE_STYLE);
        g_wzogChoiceSprites[1].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_NO, TRAINING_NO_WIDTH, 0xf777, 0xf000, TRAINING_CHOICE_STYLE);
        for (index = 0; index < 4; ++index) {
            int32_t slot = kTrainingSpriteSlots[index];
            if ((int8_t)g_wzogTraining.category == index)
                ++slot;
            g_wzogCategorySurfaces[index] = ((int16_t)(g_wzogSurfaces[slot]));
        }
        g_wzogTrainingCaptions[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_TITLE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
        g_wzogTrainingCaptions[1] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_SUBTITLE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
        break;
    }
    case 2:
        for (index = 0; index < 4; ++index) {
            int32_t slot = kTrainingSpriteSlots[index];
            if ((int8_t)g_wzogTraining.category == index)
                ++slot;
            g_wzogCategorySurfaces[index] = ((int16_t)(g_wzogSurfaces[slot]));
        }
        g_wzogBackgroundSprite.positionScaleX = 0.8f;
        g_wzogBackgroundSprite.positionScaleY = 0.8f;
        if ((uint16_t)g_wzogTrainingCaptions[0] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[0]);
        g_wzogTrainingCaptions[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_TITLE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
#if !WZOG_JP_TRAINING
        if ((uint16_t)g_wzogTrainingCaptions[1] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[1]);
        g_wzogTrainingCaptions[1] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_SUBTITLE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
#endif
        break;
    case 5: {
#if WZOG_JP_TRAINING
        g_wzogPopupSurfaces[0] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_ALL_TEXT, 256, 0xffff, 0xf000);
        g_wzogPopupSurfaces[1] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, kTrainingDescriptions[(int8_t)g_wzogTraining.category], 256, 0xffff, 0xf000);
        g_wzogPopupSurfaces[2] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, kTrainingAllDetail, 256, 0xffff, 0xf000);
#else
        strcpy(text, kTrainingTitles[(int8_t)g_wzogTraining.category]);
        strcat(text, g_wzogTraining.category ? "Moves Only" : "Moves Equally");
        g_wzogPopupSurfaces[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 512, 0xffff, 0xf000, 0);
        g_wzogPopupSurfaces[1] = -1;
        g_wzogPopupSurfaces[2] = -1;
#endif
        break;
    }
    case 3:
        if (g_wzogTraining.trainingTextBank) {
            int32_t row;
            for (row = 0; row < ((int8_t)(g_wzogTraining.trainingMoveCounts[(int8_t)g_wzogTraining.category])); ++row) {
                g_wzogMoveIds[row] = CreateMoveName(&g_wzogTraining.trainingTextBank[(int16_t)g_wzogTraining.trainingBank->moveValue[row]], g_wzogMoveList[row]);
                if ((int16_t)g_wzogMoveList[row] < 12) {
#if WZOG_JP_TRAINING
                    g_wzogMoveIndices[row] = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask,
                        "\xb0\xc6\xb0\xc9\xb0\xcb\xa1\xa1\xa1\xa1\xa1\xa1", 256, 0xf000, 0xf777);
#else
                    if (g_wzogAnimationSet)
                        g_wzogMoveIndices[row] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, "unknown", 256, 0xf000, 0x0fff, 0);
                    else
                        g_wzogMoveIndices[row] = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask,
                                                                                "\xb0\xc6\xb0\xc9\xb0\xcb\xa1\xa1\xa1\xa1\xa1\xa1", 256, 0xf000, 0x0fff);
#endif
                    g_wzogMoveState[row] = nullptr;
                } else {
                    const int16_t command = ((int16_t)(g_wzogTraining.trainingTextBank[(int16_t)g_wzogTraining.trainingBank->moveValue[row]].command));
                    if (g_wzogTraining.category == 1) {
                        sprintf(text, "%s", kMovesMenuHandCommandText[command]);
                        g_wzogMoveState[row] = kMovesMenuHandCommands[command];
                    } else if (g_wzogTraining.category == 2) {
                        sprintf(text, "%s", kMovesMenuLegCommandText[command]);
                        g_wzogMoveState[row] = kMovesMenuLegCommands[command];
                    } else if (g_wzogTraining.category == 3) {
                        sprintf(text, "%s", kMovesMenuThrowCommandText[command]);
                        g_wzogMoveState[row] = kMovesMenuThrowCommands[command];
                    }
                    WZOG_PadText(text, 6);
                    g_wzogMoveIndices[row] = WIND_CreateVerticalTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, 0xffff, 0xf000);
                }
            }
        }
        if ((uint16_t)g_wzogTrainingCaptions[0] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[0]);
        if ((uint16_t)g_wzogTrainingCaptions[1] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[1]);
        g_wzogTrainingCaptions[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_CHOOSE_MOVE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
        g_wzogTrainingCaptions[1] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_CHOOSE_DETAIL, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
        if (g_wzogChoiceSprites[0].pvrSurfaceIndex != -1)
            ReleaseSpriteTexture(g_wzogChoiceSprites[0].pvrSurfaceIndex);
        if (g_wzogChoiceSprites[1].pvrSurfaceIndex != -1)
            ReleaseSpriteTexture(g_wzogChoiceSprites[1].pvrSurfaceIndex);
        g_wzogChoiceSprites[0].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_YES, 64, g_wzogTraining.confirmationChoice == 0 ? 0xff00 : 0xf777, 0xf000, TRAINING_CHOICE_STYLE);
        g_wzogChoiceSprites[1].pvrSurfaceIndex = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_NO, TRAINING_NO_WIDTH, g_wzogTraining.confirmationChoice == 1 ? 0xff00 : 0xf777, 0xf000, TRAINING_CHOICE_STYLE);
        break;
    case 4:
        if ((uint16_t)g_wzogTrainingCaptions[0] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[0]);
        if ((uint16_t)g_wzogTrainingCaptions[1] != -1)
            ReleaseSpriteTexture((uint16_t)g_wzogTrainingCaptions[1]);
        g_wzogTrainingCaptions[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_TITLE, 256, 0xffff, 0xf000, TRAINING_CHOICE_STYLE);
        g_wzogTrainingCaptions[1] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_SUBTITLE, 256, 0xffff, 0xf000, 1);
        break;
    case 9: {
        int8_t selection;
        int16_t move;
#if WZOG_JP_TRAINING
        g_wzogPopupSurfaces[0] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, TRAINING_ALL_TEXT, 256, 0xffff, 0xf000);
#else
        strcpy(text, "Focus ");
        strcat(text, kTrainingFocusTitles[(int8_t)g_wzogTraining.category]);
        g_wzogPopupSurfaces[0] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 512, 0xffff, 0xf000, 0);
#endif
        selection = ((int8_t)(g_wzogTraining.u.trainingSelections[(int8_t)g_wzogTraining.category]));
        move = ((int16_t)(g_wzogTraining.trainingBank->moveValue[selection]));
#if WZOG_JP_TRAINING
        sprintf(text, "%s", g_wzogTraining.trainingTextBank[move].name);
        WZOG_PadText(text, 6);
        g_wzogPopupSurfaces[1] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, 0xffff, 0xf000);
        g_wzogPopupSurfaces[2] = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, kTrainingFocus, 256, 0xffff, 0xf000);
        strcpy(text, kTrainingShortCategories[(int8_t)g_wzogTraining.category]);
        strcat(text, kTrainingFocusSuffix);
        g_wzogTrainingExtraSurface = WIND_CreateVerticalTextSurface(
            ((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 256, 0xffff, 0xf000);
#else
        strcpy(text, "On the ");
        strcat(text, g_wzogTraining.trainingTextBank[move].englishName);
        strcat(text, " Move");
        g_wzogPopupSurfaces[1] = WIND_CreateCenteredTextSurface(((MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, text, 512, 0xffff, 0xf000, 0);
        g_wzogPopupSurfaces[2] = -1;
        g_wzogTrainingExtraSurface = -1;
#endif
        break;
    }
    }
}

#undef TRAINING_TITLE
#undef TRAINING_SUBTITLE
#undef TRAINING_CHOOSE_MOVE
#undef TRAINING_CHOOSE_DETAIL
#undef TRAINING_YES
#undef TRAINING_NO
#undef TRAINING_NO_WIDTH
#undef TRAINING_CHOICE_STYLE

#if WZOG_JP_TRAINING
#pragma inline(DrawVerticalTrainingText)
static void DrawVerticalTrainingText(int16_t surface, float x, float y) {
    g_wzogPopupTextSprite.pvrSurfaceIndex = surface;
    g_wzogPopupTextSprite.halfScreenX = x;
    g_wzogPopupTextSprite.halfScreenY = y;
    if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
        DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
}
#endif

static void DrawTrainingMenu(void *unused0) {
    int32_t index;
#if !WZOG_JP_TRAINING
    if (!g_framePresentationPermission)
        return;
#endif
    if ((TrainingMenuState)g_wzogTraining.menuState != 8)
        DrawMiddleOfScreenStretchedAdjusted(0x7f000000, 0.0f);
    if ((TrainingMenuState)g_wzogTraining.menuState < 3) {
        for (index = 0; index < 4; ++index) {
            g_wzogCategorySprite.pvrSurfaceIndex = g_wzogCategorySurfaces[index];
#if WZOG_JP_TRAINING
            g_wzogCategorySprite.halfScreenX = g_wzogList.listX + kTrainingOffsetX[index];
#else
            g_wzogCategorySprite.halfScreenX = g_wzogList.listX + kTrainingOffsetX[index] + 8.0f;
#endif
            g_wzogCategorySprite.halfScreenY = g_wzogList.listY + kTrainingOffsetY[index];
            DrawScreenSpaceSprite(&g_wzogCategorySprite);
#if WZOG_JP_TRAINING
            g_wzogBackgroundSprite.halfScreenX = g_wzogCategorySprite.halfScreenX;
#else
            g_wzogBackgroundSprite.halfScreenX = g_wzogList.listX + kTrainingOffsetX[index];
#endif
            g_wzogBackgroundSprite.halfScreenY = g_wzogCategorySprite.halfScreenY;
            g_wzogBackgroundSprite.depthOrScale = g_wzogTraining.transitionOffset;
            DrawScreenSpaceSprite(&g_wzogBackgroundSprite);
        }
    } else if ((TrainingMenuState)g_wzogTraining.menuState != 5 && (TrainingMenuState)g_wzogTraining.menuState != 9) {
        if ((TrainingMenuState)g_wzogTraining.menuState == 6 || (TrainingMenuState)g_wzogTraining.menuState == 7) {
            if (g_wzogChoiceSprites[0].pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogChoiceSprites[0]);
            if (g_wzogChoiceSprites[1].pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogChoiceSprites[1]);
            DrawMiddleOfScreenStretchedAdjusted(0x7f000000, 7.0f);
            g_wzogHelpRectangle.x = 264.0f;
            g_wzogHelpRectangle.width = 256;
            g_wzogHelpRectangle.height = 176;
            g_wzogHelpRectangle.colour = 0x7f000000;
            g_wzogHelpRectangle.depth = 8.0f;
            DrawBorderedRectangle(g_wzogHelpRectangle.centreX, g_wzogHelpRectangle.x, 8.0f, g_wzogHelpRectangle.colour, 0x7fffffff,
                g_wzogHelpRectangle.width, g_wzogHelpRectangle.height);
        }
        WZOG_DrawMovesList(((void *)(1)));
    }
    switch ((TrainingMenuState)g_wzogTraining.menuState) {
    case 3:
    case 4:
    case 8:
        return;
    case 5:
    case 9:
#if WZOG_JP_TRAINING
        g_wzogPopupTextSprite.scaledWidth = 32;
        g_wzogPopupTextSprite.scaledHeight = 512;
        g_wzogPopupTextSprite.positionScaleX = 1.2f;
        g_wzogPopupTextSprite.positionScaleY = 1.2f;
        if ((TrainingMenuState)g_wzogTraining.menuState == 9) {
            DrawVerticalTrainingText(g_wzogPopupSurfaces[0], 416.0f, 136.0f);
            DrawVerticalTrainingText(g_wzogPopupSurfaces[1], 352.0f, 200.0f);
            DrawVerticalTrainingText(g_wzogPopupSurfaces[2], 288.0f, 162.0f);
            DrawVerticalTrainingText(g_wzogTrainingExtraSurface, 224.0f, 238.0f);
        } else {
            static const int16_t categoryOffset[4] = {16, 0, 0, 0};
            DrawVerticalTrainingText(g_wzogPopupSurfaces[0], 384.0f, g_wzogList.listY + -64.0f);
            DrawVerticalTrainingText(g_wzogPopupSurfaces[1], 320.0f,
                g_wzogList.listY - categoryOffset[(int8_t)g_wzogTraining.category] + -16.0f);
            DrawVerticalTrainingText(g_wzogPopupSurfaces[2], 256.0f, g_wzogList.listY + -16.0f);
        }
#else
        g_wzogPopupTextSprite.scaledWidth = 256;
        g_wzogPopupTextSprite.scaledHeight = 32;
        g_wzogPopupTextSprite.positionScaleX = 1.0f;
        g_wzogPopupTextSprite.positionScaleY = 1.0f;
        if ((TrainingMenuState)g_wzogTraining.menuState == 9) {
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[0];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = 224.0f;
            g_wzogPopupTextSprite.scaledWidth = 512;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[1];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = 264.0f;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[2];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = 304.0f;
            g_wzogPopupTextSprite.scaledWidth = 256;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogTrainingExtraSurface;
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = 344.0f;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
        } else {
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[0];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = g_wzogList.listY + -40.0f;
            g_wzogPopupTextSprite.scaledWidth = 512;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[1];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = g_wzogList.listY;
            g_wzogPopupTextSprite.scaledWidth = 256;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
            g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogPopupSurfaces[2];
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
            g_wzogPopupTextSprite.halfScreenY = g_wzogList.listY + 40.0f;
            if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
        }
#endif
        break;
    default:
        g_wzogPopupTextSprite.scaledWidth = 256;
        g_wzogPopupTextSprite.scaledHeight = 32;
        g_wzogPopupTextSprite.positionScaleX = 1.0f;
        g_wzogPopupTextSprite.positionScaleY = 1.0f;
        if ((TrainingMenuState)g_wzogTraining.menuState < 2)
            g_wzogPopupTextSprite.halfScreenX = g_wzogList.listX;
        else
            g_wzogPopupTextSprite.halfScreenX = 320.0f;
        g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogTrainingCaptions[0];
        g_wzogPopupTextSprite.halfScreenY = g_wzogList.listY + -16.0f;
        if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
            DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
        g_wzogPopupTextSprite.pvrSurfaceIndex = g_wzogTrainingCaptions[1];
        g_wzogPopupTextSprite.halfScreenY += 40.0f;
        if (g_wzogPopupTextSprite.pvrSurfaceIndex != -1)
            DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
        break;
    }
}

#undef WZOG_JP_TRAINING
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wzog_training_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/font_dc.h"
#include "s1/texture_loader_dc.h"
#include <string.h>

TrainingMenuWork g_trainingMenuWork = SHEN_ZERO;
PadCaptureEntry *g_trainingMenuInput = nullptr;
PadCaptureEntry *g_trainingMenuPreviousInput = nullptr;
ScreenSpaceParams g_trainingCategorySprites[4] = SHEN_ZERO;
ScreenSpaceParams g_trainingChoiceLabels[2] = SHEN_ZERO;
ScreenSpaceParams g_trainingDescriptionText = SHEN_ZERO;
ScreenSpaceParams g_trainingMenuText = SHEN_ZERO;
ScreenSpaceParams g_trainingMoveText = SHEN_ZERO;
ScreenSpaceFillParams g_trainingMenuCursor = SHEN_ZERO;
ScreenSpaceFillParams g_trainingMenuShade = SHEN_ZERO;
int16_t g_trainingMoveNames[16] = SHEN_ZERO;
int16_t g_trainingMoveCommands[16] = SHEN_ZERO;
int16_t g_trainingTextSurfaces[6] = SHEN_ZERO;
uint16_t g_trainingPreviousHelp = 0;

void WZOG_Initialize() {
    TrainingMenuControl *control;
    ScreenSpaceParams *description;
    ScreenSpaceParams *menu;
    int8_t index;
    ScreenSpaceParams *background;
    ScreenSpaceParams *move;
    ScreenSpaceFillParams *cursor;
    ScreenSpaceFillParams *shade;
    ScreenSpaceFillParams *progress;
    ScreenSpaceFillParams *rule;
    ScreenSpaceParams *category;
    ScreenSpaceParams *arrow;
    uint32_t rangeIndex;
    int8_t slot;
    g_trainingMenuInput = AllocateClearedPADCEntry();
    g_trainingFocusRequest = 0;
    HLib_EnqueueTaskWithoutParameter(WZOG_Callback, 8, 0);
    control = &(g_trainingMenuWork.control);
    control->x = -304.0f;
    control->y = 240.0f;
    control->speed = 1.0f;
    control->verticalSpeed = 0.0f;
    control->depth = 1.0f;
    control->state = 0;
    control->category = 0;
    control->timer = 90;
    control->selection = 0;
    control->active = 0;
    control->inputLatched = 0;
    control->entries = nullptr;
    control->blinkFrames = 0;
    control->retained29 = 0;
    for (slot = 0; slot < 4; ++slot) {
        g_trainingCategorySprites[slot].flags14 = 0;
        g_trainingCategorySprites[slot].scaledWidth = 128;
        g_trainingCategorySprites[slot].scaledHeight = 128;
        g_trainingCategorySprites[slot].positionScaleX = 1.0f;
        g_trainingCategorySprites[slot].positionScaleY = 1.0f;
        g_trainingCategorySprites[slot].angle = 0;
        g_trainingCategorySprites[slot].depthOrScale = control->depth + 1.0f;
        g_trainingCategorySprites[slot].alignmentType = 5;
    }
    description = &(g_trainingDescriptionText);
    description->flags14 = 0;
    description->scaledWidth = 32;
    description->scaledHeight = 512;
    description->positionScaleX = 1.19999995f;
    description->positionScaleY = 1.19999995f;
    description->angle = 0;
    description->depthOrScale = control->depth + 7.0f;
    description->alignmentType = 5;
    menu = &(g_trainingMenuText);
    menu->flags14 = 0;
    menu->scaledWidth = 256;
    menu->scaledHeight = 32;
    menu->positionScaleX = 1.0f;
    menu->positionScaleY = 1.0f;
    menu->angle = 0;
    menu->depthOrScale = control->depth + 7.0f;
    menu->alignmentType = 5;
    for (index = 0; index < 2; ++index) {
        ScreenSpaceParams *choice;
        if (!index)
            g_trainingChoiceLabels[0].halfScreenX = 240.0f;
        else
            g_trainingChoiceLabels[1].halfScreenX = 400.0f;
        choice = &(g_trainingChoiceLabels[index]);
        choice->halfScreenY = control->y + 66.0f;
        choice->flags14 = 0;
        choice->scaledWidth = 128;
        choice->scaledHeight = 32;
        choice->positionScaleX = 1.0f;
        choice->positionScaleY = 1.0f;
        choice->angle = 0;
        choice->depthOrScale = control->depth + 7.0f;
        choice->alignmentType = 5;
    }
    background = &(g_movesMenuBackground);
    background->flags14 = 0;
    background->scaledWidth = 256;
    background->scaledHeight = 256;
    background->positionScaleX = 1.0f;
    background->positionScaleY = 1.0f;
    background->angle = 0;
    background->depthOrScale = control->depth;
    background->alignmentType = 5;
    move = &(g_trainingMoveText);
    move->flags14 = 0;
    move->scaledWidth = 32;
    move->scaledHeight = 512;
    move->positionScaleX = 1.0f;
    move->positionScaleY = 1.0f;
    move->angle = 0;
    move->depthOrScale = control->depth + 3.0f;
    move->alignmentType = 5;
    cursor = &(g_trainingMenuCursor);
    cursor->halfScreenY = 241.0f;
    cursor->scaledWidth = 48;
    cursor->scaledHeight = 430;
    cursor->colour = 0x1f0000ffU;
    cursor->maxExtent = 1.0f;
    shade = &(g_trainingMenuShade);
    shade->halfScreenX = 320.0f;
    shade->halfScreenY = 264.0f;
    shade->scaledWidth = 256;
    shade->scaledHeight = 176;
    shade->colour = 0x7f000000U;
    shade->maxExtent = 8.0f;
    for (index = 0; index < 16; ++index) {
        g_trainingMoveNames[index] = 0;
        g_trainingMoveCommands[index] = 0;
    }
    progress = &(g_movesListProgressBar);
    progress->halfScreenX = 320.0f;
    progress->halfScreenY = 396.0f;
    progress->scaledWidth = 32;
    progress->scaledHeight = 1;
    progress->positionScaleX = 1.0f;
    progress->positionScaleY = 1.0f;
    progress->colour = 0x7f507daeU;
    progress->maxExtent = control->depth + 1.0f;
    progress->angle = 0;
    progress->alignmentType = 1;
    rule = &(g_movesListRule);
    rule->halfScreenX = 288.0f;
    rule->halfScreenY = 395.0f;
    rule->scaledWidth = 608;
    rule->scaledHeight = 1;
    rule->colour = 0x7f0000ffU;
    rule->maxExtent = control->depth + 2.0f;
    category = &(g_movesListCategory);
    category->flags14 = 0;
    category->halfScreenX = 616.0f;
    category->halfScreenY = 395.0f;
    category->scaledWidth = 32;
    category->scaledHeight = 64;
    category->positionScaleX = 1.0f;
    category->positionScaleY = 1.0f;
    category->depthOrScale = control->depth + 5.0f;
    category->angle = 0;
    category->alignmentType = 5;
    arrow = &(g_movesListArrow);
    arrow->flags14 = 0;
    arrow->halfScreenX = 32.0f;
    arrow->halfScreenY = 240.0f;
    arrow->scaledWidth = 32;
    arrow->scaledHeight = 32;
    arrow->positionScaleX = 1.19999995f;
    arrow->positionScaleY = 1.19999995f;
    arrow->depthOrScale = control->depth + 5.0f;
    arrow->angle = 0;
    arrow->alignmentType = 5;
}

void WZOG_RebuildTrainingMenu() {
    TrainingMenuControl *control = &(g_trainingMenuWork.control);
    if (!control->state) {
        int32_t index;
        const uint32_t size = ((uint32_t)(shenOpenFile("sprite", "SYUGYOU.SPR")));
        void *const data = HLib_AllocHeapMemBlock(size, TRAINING_MENU_SPRITES);
        shenLoadFile("sprite", "SYUGYOU.SPR", data, size);
        LoadSpriteTextureList(data, size, g_movesMenuSprites);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
        g_movesListArrow.pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[13]));
        g_movesMenuBackground.pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[8]));
        g_movesMenuBackground.positionScaleX = 0.8f;
        g_movesMenuBackground.positionScaleY = 0.8f;
        g_trainingChoiceLabels[0].pvrSurfaceIndex = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionFirst, 128,
                0xff00, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_trainingChoiceLabels[1].pvrSurfaceIndex = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionSecond, 128,
                0xf777, ((int16_t)(((uint16_t)(0xf000)))), 1)));
        for (index = 0; index < 4; ++index) {
            const uint16_t sprite = ((int8_t)(control->category)) == index ? kTrainingSelectedSprites[index] : kTrainingUnselectedSprites[index];
            g_trainingCategorySprites[index].pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[sprite]));
        }
        for (index = 0; index < 16; ++index) {
            g_trainingMoveNames[index] = 0;
            g_trainingMoveCommands[index] = 0;
        }
        g_trainingTextSurfaces[4] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kTrainingCategories[((int8_t)(control->category))], 256, 0xffff, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_trainingTextSurfaces[5] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingDescriptionFirst, 256,
                0xffff, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_movesListArrow.angle = 0;
    } else if (control->state == 2) {
        int32_t index;
        for (index = 0; index < 4; ++index) {
            const uint16_t sprite = ((int8_t)(control->category)) == index ? kTrainingSelectedSprites[index] : kTrainingUnselectedSprites[index];
            g_trainingCategorySprites[index].pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[sprite]));
        }
        g_movesMenuBackground.positionScaleX = 0.8f;
        g_movesMenuBackground.positionScaleY = 0.8f;
        ReleaseSpriteTexture(g_trainingTextSurfaces[4]);
        ReleaseSpriteTexture(g_trainingTextSurfaces[5]);
        g_trainingTextSurfaces[4] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kTrainingCategories[((int8_t)(control->category))], 256, 0xffff, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_trainingTextSurfaces[5] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingDescriptionFirst, 256,
                0xffff, ((int16_t)(((uint16_t)(0xf000)))), 1)));

    } else if (control->state == 3) {
        if (control->entries) {
            int16_t index;
            for (index = 0; index < ((int8_t)(control->counts[((int8_t)(control->category))])); ++index) {
                const MovesMenuEntry *entry = &(control->entries[index]);
                if (!(0.25f > g_movesListProgress[index])) {
                    g_trainingMoveNames[index] = ((int16_t)(
                        WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, entry->name, 256,
                            0xf000, ((int16_t)(((uint16_t)(0xf777)))))));

                    if (control->category == 1 || control->category == 2 || control->category == 3) {
                        const char *const *const commands = control->category == 1 ? kMovesMenuHandCommands :
                            control->category == 2                                 ? kMovesMenuLegCommands :
                                                                                     kMovesMenuThrowCommands;
                        g_trainingMoveCommands[index] = ((int16_t)(
                            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                                commands[entry->commandIndex], 256, 0xffff, ((int16_t)(((uint16_t)(0xf000)))))));
                    }
                } else {
                    g_trainingMoveNames[index] = ((int16_t)(
                        WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, entry->name, 256,
                            0xf000, ((int16_t)(((uint16_t)(0xf777)))))));

                    g_trainingMoveCommands[index] = ((int16_t)(
                        WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                            kMovesMenuUnknownCommand, 256, 0xf000, ((int16_t)(((uint16_t)(0xf777)))))));
                }
            }
        }
        ReleaseSpriteTexture(g_trainingTextSurfaces[4]);
        ReleaseSpriteTexture(g_trainingTextSurfaces[5]);
        g_trainingTextSurfaces[4] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingChooseMove, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_trainingTextSurfaces[5] = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingChooseMoveDetail, 256,
                0xffff, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        ReleaseSpriteTexture(g_trainingChoiceLabels[0].pvrSurfaceIndex);
        ReleaseSpriteTexture(g_trainingChoiceLabels[1].pvrSurfaceIndex);
        g_trainingChoiceLabels[0].pvrSurfaceIndex = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionFirst, 128,
                control->selection ? 0xf777 : 0xff00, ((int16_t)(((uint16_t)(0xf000)))), 1)));

        g_trainingChoiceLabels[1].pvrSurfaceIndex = ((int16_t)(
            WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionSecond, 128,
                control->selection == 1 ? 0xff00 : 0xf777, ((int16_t)(((uint16_t)(0xf000)))), 1)));

    } else if (control->state == 5) {
        g_trainingTextSurfaces[0] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingAll, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));

        g_trainingTextSurfaces[1] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask,
                kTrainingDescriptions[((int8_t)(control->category))], 256, 0xffff, ((int16_t)(((uint16_t)(0xf000)))))));

        g_trainingTextSurfaces[2] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingAllDetail, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));

    } else if (control->state == 9) {
        char text[128];
        g_trainingTextSurfaces[0] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingAll, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));

        strcpy(text, control->entries[((int8_t)(control->selections[((int8_t)(control->category))]))].name);
        g_trainingTextSurfaces[1] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, text, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));

        strcpy(text, kTrainingFocus);
        g_trainingTextSurfaces[2] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, text, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));

        strcpy(text, kTrainingShortCategories[((int8_t)(control->category))]);
        strcat(text, kTrainingFocusSuffix);
        g_trainingTextSurfaces[3] = ((int16_t)(
            WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, text, 256, 0xffff,
                ((int16_t)(((uint16_t)(0xf000)))))));
    }
}

void WZOG_DrawTrainingMenu(void *unused0) {
    TrainingMenuControl *control = &(g_trainingMenuWork.control);
    DrawMiddleOfScreenStretchedAdjusted(0x7f000000U, 0.0f);
    if (((int8_t)(control->state)) < 3) {
        int32_t index;
        for (index = 0; index < 4; ++index) {
            ScreenSpaceParams *sprite = &(g_trainingCategorySprites[index]);
            sprite->halfScreenX = control->x + kTrainingCategoryX[index];
            sprite->halfScreenY = control->y + kTrainingCategoryY[index];
            DrawScreenSpaceSprite(&(*sprite));
            g_movesMenuBackground.halfScreenX = sprite->halfScreenX;
            g_movesMenuBackground.halfScreenY = sprite->halfScreenY;
            DrawScreenSpaceSprite(&g_movesMenuBackground);
        }
    } else {
        if (control->state == 6 || control->state == 7) {
            DrawScreenSpaceSprite(&g_trainingChoiceLabels[0]);
            DrawScreenSpaceSprite(&g_trainingChoiceLabels[1]);
            DrawMiddleOfScreenStretchedAdjusted(0x7f000000U, 7.0f);
            DrawScreenSpaceFill(&g_trainingMenuShade);
        }
        if (control->state == 8) {
            control->blinkFrames = (control->blinkFrames + 1) & 0x1f;
            if (!(control->blinkFrames & 0x10U)) {
                const int32_t selection = ((int8_t)(control->selections[((int8_t)(control->category))]));
                const int32_t page = selection / 14;
                if (((int8_t)(control->counts[((int8_t)(control->category))])) > (page + 1) * 14) {
                    g_movesListArrow.halfScreenX = 32.0f;
                    g_movesListArrow.flags14 = 0x100;
                    DrawScreenSpaceSprite(&g_movesListArrow);
                }
                if (selection >= 14) {
                    g_movesListArrow.halfScreenX = 608.0f;
                    g_movesListArrow.flags14 = 0;
                    DrawScreenSpaceSprite(&g_movesListArrow);
                }
            }
        }
        if (control->state != 5 && control->state != 9)
            DrawScreenSpaceSprite(&g_movesMenuBackground);
        if (control->state == 8) {
            int16_t first;
            int16_t count;
            int16_t end;
            int16_t index;
            const int16_t selection = ((int8_t)(control->selections[((int8_t)(control->category))]));
            const float progress = g_movesListProgress[selection];
            ScreenSpaceFillParams *rule = &(g_movesListRule);
            ScreenSpaceParams *category = &(g_movesListCategory);
            rule->halfScreenY = 395.0f;
            rule->colour = 0x7f0000ffU;
            DrawScreenSpaceFill(&(*rule));
            rule->halfScreenY = 319.0f;
            rule->colour = 0x7f0000ffU;
            DrawScreenSpaceFill(&(*rule));
            category->halfScreenY = rule->halfScreenY;
            category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[0.25f > progress ? 12 : 11]));
            DrawScreenSpaceSprite(&(*category));
            rule->halfScreenY -= (rule->halfScreenY - 91.0f) / 2.0f;
            rule->colour = 0x7fff0000U;
            DrawScreenSpaceFill(&(*rule));
            category->halfScreenY = rule->halfScreenY;
            category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[0.625f > progress ? 3 : 2]));
            DrawScreenSpaceSprite(&(*category));
            rule->halfScreenY = 91.0f;
            rule->colour = 0x7fff0000U;
            DrawScreenSpaceFill(&(*rule));
            category->halfScreenY = rule->halfScreenY;
            category->pvrSurfaceIndex = ((int16_t)(g_movesMenuSprites[1.0f > progress ? 5 : 4]));
            DrawScreenSpaceSprite(&(*category));
            first = ((int16_t)(((int32_t)((control->x - 320.0f) / 40.0f))));
            if (control->scrollDirection)
                ++first;
            count = ((int8_t)(control->counts[((int8_t)(control->category))]));
            end = first + 14 >= count ? count : ((int16_t)(first + 14));
            for (index = first; index < end; ++index) {
                ScreenSpaceFillParams *bar;
                ScreenSpaceParams *text = &(g_trainingMoveText);
                const float offset = ((float)(index)) * 40.0f;
                text->pvrSurfaceIndex = g_trainingMoveNames[index];
                text->halfScreenX = (control->x - offset) + 256.0f;
                text->halfScreenY = control->y - 96.0f;
                text->positionScaleX = 1.19999995f;
                text->positionScaleY = 1.19999995f;
                DrawScreenSpaceSprite(&(*text));
                text->pvrSurfaceIndex = g_trainingMoveCommands[index];
                text->halfScreenY = control->y + 112.0f;
                text->positionScaleX = 1.0f;
                text->positionScaleY = 1.0f;
                DrawScreenSpaceSprite(&(*text));
                bar = &(g_movesListProgressBar);
                bar->halfScreenX = (control->x - offset) + 252.0f;
                bar->positionScaleY = -(g_movesListProgress[index] * 304.0f);
                bar->colour = g_movesListProgress[index] == 1.0f ? 0x4ff03122U : 0.25f > g_movesListProgress[index] ? 0x7f507daeU : 0x7fffaa54U;
                AdjustScaledScreenSpaceWithRenderFlags(&(*bar));
            }
            if (selection || control->state == 8) {
                g_trainingMenuCursor.halfScreenX = (control->x - ((float)(selection)) * 40.0f) + 252.0f;
                DrawScreenSpaceFill(&g_trainingMenuCursor);
            }
        }
    }
    if (control->state == 3 || control->state == 4 || control->state == 8 || control->inputLatched)
        return;
    if (control->state == 9) {
        ScreenSpaceParams *text = &(g_trainingDescriptionText);
        text->pvrSurfaceIndex = g_trainingTextSurfaces[0];
        text->halfScreenX = 416.0f;
        text->halfScreenY = 136.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[1];
        text->halfScreenX = 352.0f;
        text->halfScreenY = 200.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[2];
        text->halfScreenX = 288.0f;
        text->halfScreenY = 162.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[3];
        text->halfScreenX = 224.0f;
        text->halfScreenY = 238.0f;
        DrawScreenSpaceSprite(&(*text));
    } else if (control->state == 5) {
        ScreenSpaceParams *text = &(g_trainingDescriptionText);
        text->pvrSurfaceIndex = g_trainingTextSurfaces[0];
        text->halfScreenX = 384.0f;
        text->halfScreenY = control->y - 64.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[1];
        text->halfScreenX = 320.0f;
        text->halfScreenY = (control->y - kTrainingDescriptionOffsets[((int8_t)(control->category))]) - 16.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[2];
        text->halfScreenX = 256.0f;
        text->halfScreenY = control->y - 16.0f;
        DrawScreenSpaceSprite(&(*text));
    } else {
        ScreenSpaceParams *text = &(g_trainingMenuText);
        text->halfScreenX = ((int8_t)(control->state)) < 2 ? control->x : 320.0f;
        text->pvrSurfaceIndex = g_trainingTextSurfaces[4];
        text->halfScreenY = control->y - 16.0f;
        DrawScreenSpaceSprite(&(*text));
        text->pvrSurfaceIndex = g_trainingTextSurfaces[5];
        text->halfScreenY += 40.0f;
        DrawScreenSpaceSprite(&(*text));
    }
}

void WZOG_Callback(TaskData *unused0) {
    const uint16_t repeated = PADC_GetInput(g_trainingMenuInput)->repeatedPresses;
    const uint16_t pressed = PADC_GetInput(g_trainingMenuInput)->pressedPriority;
    const uint16_t held = PADC_GetInput(g_trainingMenuInput)->held;
    TrainingMenuControl *control = &(g_trainingMenuWork.control);
    ScreenSpaceParams *background = &(g_movesMenuBackground);
    const int32_t category = ((int8_t)(control->category));
    const float transitionFrames = 12.8f;
    const float scaleStep = 0.28f;
    const float minimumScale = 0.8f;
    const float expandedX = 7.2f;
    const float expandedY = 4.4f;
    const float adjust = 0.099999995f;
    const float fineAdjust = 0.01f;
    int16_t finished = 0;
    switch (control->state) {
    case 0:
        if (g_trainingFocusRequest) {
            int32_t index;
            UI_SetDefaultHelp(33, 0);
            sondExecuteAICACommand(0x1976abU, 0, 0);
            g_trainingMenuPreviousInput = shenUpdateInputsInto(g_trainingMenuInput);
            navSetControlMode(2);
            SetNewAuthorGameState(17);
            control->category = 0;
            control->selection = 0;
            WZOG_RebuildTrainingMenu();
            control->blinkFrames = 0;
            control->inputLatched = 0;
            control->active = 1;
            control->x = -304.0f;
            control->state = 1;
            control->timer = 90;
            for (index = 0; index < 3; ++index) {
                const TrialMoveSetState *set = &(g_playerStats.trialMoveSets[index]);
                control->selections[index + 1] = set->selection & 0x3fU;
                control->focusFlags[index + 1] = set->selection & 0x40U;
                control->counts[index + 1] = set->count;
            }
        }
        break;
    case 1:
        if (UI_IconSlideIn(&g_trainingMenuWork.position, 320.0f)) {
            control->state = 2;
            control->speed = 1.0f;
        }

        break;
    case 2:
        if (pressed & 0x200U) {
            sondExecuteAICACommand(0x2776abU, 0, 0);
            finished = 2;
        } else if (pressed & 0x400U) {
            g_trainingPreviousHelp = ((uint8_t)(UI_GetDefaultHelp(1)));
            UI_SetDefaultHelp(14, 0);
            sondExecuteAICACommand(kTrainingCategorySounds[category], 0, 0);
            control->state = 3;
            background->halfScreenX = g_trainingCategorySprites[category].halfScreenX;
            background->halfScreenY = g_trainingCategorySprites[category].halfScreenY;
            control->speed = (control->x - background->halfScreenX) / transitionFrames;
            control->verticalSpeed = (-background->halfScreenY + 256.0f) / transitionFrames;
            if (!category) {
                control->state = 5;
                control->timer = 90;
                UI_SetDefaultHelp(0, 0);
            } else if (category <= 3) {
                int16_t index;
                const TrialMoveSetState *set = &(g_playerStats.trialMoveSets[category - 1]);
                for (index = 0; index < ((int8_t)(set->count)); ++index)
                    g_movesListProgress[index] = set->learnValue[index];
            }
            WZOG_RebuildTrainingMenu();
            control->inputLatched = 0;
        } else if (repeated & 0xf000U) {
            if (control->inputLatched) {
                control->inputLatched = 0;
                break;
            }
            if ((repeated & 0x1000U) && control->category) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->category = 0;
                control->entries = nullptr;
                control->inputLatched = 1;
                UI_SetDefaultHelp(33, 0);
            }
            if ((repeated & 0x2000U) && control->category != 3) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->category = 3;
                control->entries = kMovesMenuThrow;
                control->inputLatched = 1;
                UI_SetDefaultHelp(36, 0);
            }
            if ((repeated & 0x4000U) && control->category != 1) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->category = 1;
                control->entries = kMovesMenuHand;
                control->inputLatched = 1;
                UI_SetDefaultHelp(34, 0);
            }
            if ((repeated & 0x8000U) && control->category != 2) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->category = 2;
                control->entries = kMovesMenuLeg;
                control->inputLatched = 1;
                UI_SetDefaultHelp(35, 0);
            }
            if (control->inputLatched)
                WZOG_RebuildTrainingMenu();
        } else {
            control->inputLatched = 0;
        }
        break;
    case 3:
        if (background->halfScreenX != control->x)
            background->halfScreenX += control->speed;
        if (background->halfScreenY != 256.0f)
            background->halfScreenY += control->verticalSpeed;
        if (expandedX > background->positionScaleX)
            background->positionScaleX += 0.5f;
        background->positionScaleY += scaleStep;
        if (background->positionScaleY > expandedY) {
            int16_t page;
            background->positionScaleX = expandedX;
            background->positionScaleY = expandedY;
            background->halfScreenX = control->x;
            background->halfScreenY = 256.0f;
            control->state = 6;
            WZOG_RebuildTrainingMenu();
            page = ((int16_t)(((int8_t)(control->selections[category])) / 14));
            control->x = 560.0f * ((float)(page)) + 320.0f;
            control->speed = 1.0f;
            control->verticalSpeed = 1.0f;
        }
        break;
    case 4:
        if (background->halfScreenX != control->x + kTrainingCategoryX[category])
            background->halfScreenX += control->speed;
        if (background->halfScreenY != control->y + kTrainingCategoryY[((int8_t)(control->category))])
            background->halfScreenY += control->verticalSpeed;
        if (background->positionScaleX > minimumScale)
            background->positionScaleX -= 0.5f;
        background->positionScaleY -= scaleStep;
        if (minimumScale > background->positionScaleY) {
            background->positionScaleX = minimumScale;
            background->positionScaleY = minimumScale;
            control->state = 2;
            control->speed = 1.0f;
            control->verticalSpeed = 1.0f;
            WZOG_RebuildTrainingMenu();
        }
        break;
    case 5:
    case 9:
        --control->timer;
        if (control->timer < 0)
            finished = 1;
        break;
    case 6:
        if (pressed & 0x400U) {
            sondExecuteAICACommand(kTrainingCategorySounds[category], 0, 0);
            control->state = 7;
            control->pulseFrames = 1;
        } else if (pressed & 0x200U) {
            int16_t index;
            UI_SetDefaultHelp(((int8_t)(g_trainingPreviousHelp)), 0);
            sondExecuteAICACommand(0x2776abU, 0, 0);
            control->x = 320.0f;
            control->state = 4;
            control->speed = (control->x + kTrainingCategoryX[((int8_t)(control->category))] - background->halfScreenX) / transitionFrames;
            control->verticalSpeed = (control->y + kTrainingCategoryY[((int8_t)(control->category))] - background->halfScreenY) / transitionFrames;
            for (index = 0; index < ((int8_t)(control->counts[((int8_t)(control->category))])); ++index) {
                if (g_trainingMoveNames[index]) {
                    ReleaseSpriteTexture(g_trainingMoveNames[index]);
                    ReleaseSpriteTexture(g_trainingMoveCommands[index]);
                    g_trainingMoveNames[index] = 0;
                    g_trainingMoveCommands[index] = 0;
                }
            }
            WZOG_RebuildTrainingMenu();
        } else {
            bool changed = false;
            if ((repeated & 0x4000U) && control->selection) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->selection = 0;
                changed = true;
            } else if ((repeated & 0x8000U) && control->selection != 1) {
                sondExecuteAICACommand(0x1a76abU, 0, 0);
                control->selection = 1;
                changed = true;
            }
            if (changed) {
                ReleaseSpriteTexture(g_trainingChoiceLabels[0].pvrSurfaceIndex);
                ReleaseSpriteTexture(g_trainingChoiceLabels[1].pvrSurfaceIndex);
                g_trainingChoiceLabels[0].pvrSurfaceIndex = ((int16_t)(
                    WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionFirst,
                        128, control->selection ? 0xf777 : 0xff00, ((int16_t)(((uint16_t)(0xf000)))), 1)));

                g_trainingChoiceLabels[1].pvrSurfaceIndex = ((int16_t)(
                    WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTrainingSelectionSecond,
                        128, control->selection == 1 ? 0xff00 : 0xf777, ((int16_t)(((uint16_t)(0xf000)))), 1)));
            }
        }
        break;
    case 7:
        if (control->pulseFrames == 1) {
            ScreenSpaceParams *choice = &(g_trainingChoiceLabels[((int8_t)(control->selection))]);
            choice->positionScaleX += 0.25f;
            choice->positionScaleY += 0.25f;
            if (!(2.0f > choice->positionScaleX)) {
                choice->positionScaleX = 1.0f;
                choice->positionScaleY = 1.0f;
                control->pulseFrames = 2;
            }
        } else if (control->pulseFrames <= 8) {
            ++control->pulseFrames;
        } else {
            control->pulseFrames = 0;
            if (!control->selection) {
                control->state = 8;
            } else {
                int16_t index;
                for (index = 0; index < ((int8_t)(control->counts[((int8_t)(control->category))])); ++index) {
                    g_movesListProgress[index] += adjust;
                    if (!(1.0f > g_movesListProgress[index]))
                        g_movesListProgress[index] = 1.0f;
                }
                control->state = 5;
                UI_SetDefaultHelp(0, 0);
            }
            WZOG_RebuildTrainingMenu();
        }
        break;
    case 8:
        if (pressed & 0x400U) {
            const int32_t selected = ((int8_t)(control->selections[category]));
            if (1.0f > g_movesListProgress[selected]) {
                int8_t index;
                sondExecuteAICACommand(0x1876abU, 0, 0);
                control->focusFlags[((int8_t)(control->category))] |= 0x40U;
                control->timer = 90;
                control->state = 9;
                UI_SetDefaultHelp(0, 0);
                WZOG_RebuildTrainingMenu();
                for (index = 0; index < ((int8_t)(control->counts[((int8_t)(control->category))])); ++index) {
                    if (1.0f > g_movesListProgress[index])
                        g_movesListProgress[index] += index == ((int8_t)(control->selections[((int8_t)(control->category))])) ? 0.19999999f : 0.088f;
                }
            }
        } else if (pressed & 0x200U) {
            sondExecuteAICACommand(0x2776abU, 0, 0);
            control->state = 6;
            WZOG_RebuildTrainingMenu();
        } else if (repeated & 0x3000U) {
            const int16_t selected = ((int8_t)(control->selections[category]));
            const bool known = !(0.25f > g_movesListProgress[selected]);
            const bool fast = (held & 4U) != 0;
            if (repeated & 0x1000U) {
                g_movesListProgress[selected] += fast ? adjust : fineAdjust;
                if (!(1.0f > g_movesListProgress[selected]))
                    g_movesListProgress[selected] = 1.0f;
            }
            if ((repeated & 0x2000U) && !(0.25f > g_movesListProgress[selected])) {
                g_movesListProgress[selected] -= fast ? adjust : fineAdjust;
                if (!(g_movesListProgress[selected] > 0.25f))
                    g_movesListProgress[selected] = 0.25f;
            }
            if (!known && !(0.25f > g_movesListProgress[selected])) {
                int16_t command;
                Task *mapTask;
                ReleaseSpriteTexture(g_trainingMoveCommands[selected]);
                command = control->entries[selected].commandIndex;
                mapTask = g_mapControlTask;
                if (control->category == 1 || control->category == 2 || control->category == 3) {
                    const char *const *const commands = control->category == 1 ? kMovesMenuHandCommands :
                        control->category == 2                                 ? kMovesMenuLegCommands :
                                                                                 kMovesMenuThrowCommands;
                    g_trainingMoveCommands[selected] = ((int16_t)(
                        WIND_CreateVerticalTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(mapTask)))->windTask, commands[command], 256, 0xffff,
                            ((int16_t)(((uint16_t)(0xf000)))))));
                }
            }
        } else if (repeated & 0x4000U) {
            int16_t selected = control->selections[category] & 0x3fU;
            if (((int8_t)(selected)) < ((int8_t)(control->counts[category])) - 1) {
                sondExecuteAICACommand(0x1b76abU, 0, 0);
                ++selected;
            }
            control->selections[((int8_t)(control->category))] = ((uint8_t)(selected));
        } else if (repeated & 0x8000U) {
            int16_t selected = control->selections[category] & 0x3fU;
            if (((int8_t)(selected)) > 0) {
                sondExecuteAICACommand(0x1b76abU, 0, 0);
                --selected;
            }
            control->selections[((int8_t)(control->category))] = ((uint8_t)(selected));
        }
        break;
    }
    if (finished) {
        int16_t index;
        const int32_t selectedCategory = ((int8_t)(control->category));
        const int16_t count = selectedCategory ? ((int8_t)(g_playerStats.trialMoveSets[selectedCategory - 1].count)) : 16;
        int32_t spriteIndex;
        int32_t setIndex;
        for (index = 0; index < count; ++index) {
            if (g_trainingMoveNames[index]) {
                ReleaseSpriteTexture(g_trainingMoveNames[index]);
                ReleaseSpriteTexture(g_trainingMoveCommands[index]);
            }
            g_trainingMoveNames[index] = 0;
            g_trainingMoveCommands[index] = 0;
            if (!(1.0f > g_movesListProgress[index]))
                g_movesListProgress[index] = 1.0f;
            if (selectedCategory == 1 || selectedCategory == 2 || selectedCategory == 3) {
                g_playerStats.trialMoveSets[selectedCategory - 1].learnValue[index] = g_movesListProgress[index];
            } else {
                int32_t set;
                for (set = 0; set < 3; ++set)
                    g_playerStats.trialMoveSets[set].learnValue[index] += fineAdjust;
                for (set = 0; set < 3; ++set) {
                    if (!(1.0f > g_playerStats.trialMoveSets[set].learnValue[index]))
                        g_playerStats.trialMoveSets[set].learnValue[index] = 1.0f;
                }
            }
        }
        if (control->state == 5 || control->state == 9) {
            ReleaseSpriteTexture(g_trainingTextSurfaces[0]);
            ReleaseSpriteTexture(g_trainingTextSurfaces[1]);
            ReleaseSpriteTexture(g_trainingTextSurfaces[2]);
            if (control->state == 9)
                ReleaseSpriteTexture(g_trainingTextSurfaces[3]);
        }
        ReleaseSpriteTexture(g_trainingTextSurfaces[4]);
        ReleaseSpriteTexture(g_trainingTextSurfaces[5]);
        ReleaseSpriteTexture(g_trainingChoiceLabels[0].pvrSurfaceIndex);
        ReleaseSpriteTexture(g_trainingChoiceLabels[1].pvrSurfaceIndex);
        for (spriteIndex = 0; spriteIndex < 18; ++spriteIndex)
            ReleaseSpriteTexture(g_movesMenuSprites[spriteIndex]);
        control->active = 0;
        control->state = 0;
        for (setIndex = 0; setIndex < 3; ++setIndex) {
            g_playerStats.trialMoveSets[setIndex].selection = control->selections[setIndex + 1] | control->focusFlags[setIndex + 1];
            g_playerStats.trialMoveSets[setIndex].count = control->counts[setIndex + 1];
        }
        navSetControlMode(0);
        CAME_SetOverrideActive(0);
        SetNewAuthorGameState(0);
        shenUpdateInputsInto(g_trainingMenuPreviousInput);
        g_trainingFocusRequest = 0;
        UI_SetDefaultHelp(0, 0);
        if (finished == 1) {
            LoadFont("DC_KANJI.FON");
            UI_ICSVSetScriptResult(2);
        } else {
            UI_ICSVRequest(-1);
        }
    }
    if (control->active)
        SubmitRenderCallback(WZOG_DrawTrainingMenu, nullptr);
}

#endif

const float kTrainingDescriptionOffsets[4] = {16.0f, 0.0f, 0.0f, 0.0f};

const uint32_t kTrainingCategorySounds[4] = {0x76ab, 0x176ab, 0x276ab, 0x376ab};

const uint16_t kTrainingSelectedSprites[4] = {17, 15, 1, 10};

const uint16_t kTrainingUnselectedSprites[4] = {16, 14, 0, 9};

const float kTrainingCategoryX[4] = {0.0f, -192.0f, 192.0f, 0.0f};

const float kTrainingCategoryY[4] = {-128.0f, 0.0f, 0.0f, 128.0f};

const char *const kTrainingCategories[4] = {"\xb1\xd8\xb2\xb1\xb2\xb2\xb2\xb1\xb2\xb6\xb2\xb8",
    "\xcf\xab\xb1\xe7\xcd\xdf\xce\xf0\xb2\xbe\xb1\xbd\xb2\xbf", "\xcd\xfc\xb1\xe7\xcd\xdf\xce\xf0\xb2\xbe\xb1\xbd\xb2\xbf",
    "\xcd\xc0\xb1\xa1\xd7\xa4\xb3\xba\xcb\xf4\xcb\xe7\xb2\xb6"};

const char *const kTrainingDescriptions[4] = {"\xb1\xd8\xb2\xb1\xb2\xb2\xb2\xb1\xb2\xb6\xb2\xb8",
    "\xcf\xab\xb1\xe7\xcd\xdf\xce\xf0\xb2\xbe\xb1\xbd\xb2\xbf", "\xcd\xfc\xb1\xe7\xcd\xdf\xce\xf0\xb2\xbe\xb1\xbd\xb2\xbf",
    "\xcd\xc0\xb1\xa1\xd7\xa4\xb3\xb9\xcb\xf4\xcb\xe7\xb2\xb6"};

const char *const kTrainingShortCategories[4] = {
    "\xc1\xb4\xd7\xa4", "\xcf\xab\xd7\xa4", "\xcd\xfc\xd7\xa4", "\xcd\xc0\xd7\xa4"};
