#include "shenmue_dc.h"
#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_stats_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include <string.h>

uint16_t g_wzogTransitionFlags = 0;
MovesListState g_wzogList = SHEN_ZERO;
PadCaptureEntry *g_wzogPreviousInput = nullptr;
PadCaptureEntry *g_wzogInput = nullptr;
ScreenSpaceParams g_wzogListText = SHEN_ZERO;
ScreenSpaceParams g_wzogListCommand = SHEN_ZERO;
ScreenSpaceParams g_wzogListArrow = SHEN_ZERO;
Task *g_wzogTask = nullptr;
Task *g_wzogPopupTask = nullptr;
int16_t g_wzogMoveIds[64] = SHEN_ZERO;
int16_t g_wzogMoveIndices[64] = SHEN_ZERO;
const uint8_t *g_wzogMoveState[64] = SHEN_ZERO;
int32_t g_wzogSurfaces[23] = SHEN_ZERO;
MovesTrainingState g_wzogTraining = SHEN_ZERO;
ScreenSpaceParams g_wzogCategorySprite = SHEN_ZERO;
ScreenSpaceParams g_wzogChoiceSprites[2] = SHEN_ZERO;
ScreenSpaceParams g_wzogPopupTextSprite = SHEN_ZERO;
ScreenSpaceParams g_wzogBackgroundSprite = SHEN_ZERO;
ScreenSpaceFillParams g_wzogSelectionBar = SHEN_ZERO;
MovesHelpRectangle g_wzogHelpRectangle = SHEN_ZERO;
ScreenSpaceFillParams g_wzogUnderline = SHEN_ZERO;
ScreenSpaceFillParams g_wzogFooter = SHEN_ZERO;
ScreenSpaceParams g_wzogMarker = SHEN_ZERO;
int16_t g_wzogPopupSurfaces[3] = SHEN_ZERO;
int16_t g_wzogTrainingExtraSurface = 0;
int16_t g_wzogTrainingCaptions[2] = SHEN_ZERO;
int16_t g_wzogCategorySurfaces[4] = SHEN_ZERO;
int16_t g_wzogSavedHelpToken = 0;
uint16_t g_wzogRefreshState = 0;
uint16_t g_wzogPopupSavedSicnState = 0;
uint16_t g_wzogPendingPopupMoveId = 0;
uint16_t g_wzogPendingPopupAnimationSet = 0;
uint16_t g_wzogMoveList[64] = SHEN_ZERO;
int16_t g_wzogMoveUsageDelta[64] = SHEN_ZERO;
uint16_t g_wzogUsageCounts[3][20] = SHEN_ZERO;
uint32_t g_wzogPackedStyle = 0;
uint32_t g_wzogPackedLayout = 0;
uint16_t g_wzogPopupSelection = 0;
uint16_t g_wzogPopupItemCount = 0;
MovesPreviewState g_wzogPreview = SHEN_ZERO;
uint8_t g_wzogAnimationSet = 0;
uint8_t g_wzogAnimationMode = 0;
int8_t g_wzogPopupSoundFrames = 0;
int8_t g_wzogRepeatFrames[2] = SHEN_ZERO;
int16_t g_wzogHelpSurfaces[7] = SHEN_ZERO;
ScreenSpaceParams g_wzogHelpTextSprite = SHEN_ZERO;
int32_t g_wzogSavedCameraState = 0;
Vector3 g_wzogSavedEye = SHEN_ZERO;
Vector3 g_wzogSavedTarget = SHEN_ZERO;

static const int8_t kDefaultMoveSetCounts[4] = {0, 13, 11, 9};
static const int8_t kDefaultMoveProgress0[13] = {28, 22, 23, 36, 20, 8, 5, 21, 20, 18, 19, 20, 19};
static const int8_t kDefaultMoveProgress1[11] = {19, 21, 23, 18, 17, 3, 7, 6, 1, 18, 15};
static const int8_t kDefaultMoveProgress2[9] = {26, 27, 27, 22, 17, 2, 4, 24, 17};

void InitializeMovesScreenRuntimeData() {
    int32_t index;
    g_wzogTask = nullptr;
    g_wzogPopupTask = nullptr;
    g_wzogAnimationSet = 1;
    g_wzogAnimationMode = 0;
    g_wzogPendingPopupMoveId = 0;
    g_wzogPendingPopupAnimationSet = 0;
    g_wzogRefreshState = 0;
    g_wzogTransitionFlags = 0;
    g_wzogSavedCameraState = 0;
    g_wzogPackedStyle = 0x3f0000ff;
    g_wzogPackedLayout = 0x00040400;
    g_wzogPopupSelection = 0;
    g_wzogPopupItemCount = 8;
    for (index = 0; index < 7; ++index)
        g_wzogHelpSurfaces[index] = -1;
    for (index = 0; index < 64; ++index) {
        g_wzogMoveIds[index] = -1;
        g_wzogMoveIndices[index] = -1;
        g_wzogMoveState[index] = 0;
        g_wzogMoveList[index] = 1;
    }
    for (index = 0; index < 23; ++index)
        g_wzogSurfaces[index] = -1;
    for (index = 0; index < 20; ++index) {
        g_playerStats.moveSets[0].moveValue[index] = 0xffff;
        g_playerStats.moveSets[0].learnValue[index] = 1;
        g_playerStats.moveSets[1].moveValue[index] = 0xffff;
        g_playerStats.moveSets[1].learnValue[index] = 1;
        g_playerStats.moveSets[2].moveValue[index] = 0xffff;
        g_playerStats.moveSets[2].learnValue[index] = 1;
    }
    ResetMoveUsageCounts();
    g_playerStats.moveSets[0].count = kDefaultMoveSetCounts[1];
    g_playerStats.moveSets[0].countOrUnknown = 0;
    for (index = 0; index < ((int8_t)(g_playerStats.moveSets[0].count)); ++index) {
        g_playerStats.moveSets[0].moveValue[index] = ((uint16_t)(index));
        g_playerStats.moveSets[0].learnValue[index] = kDefaultMoveProgress0[index];
    }
    g_playerStats.moveSets[1].count = kDefaultMoveSetCounts[2];
    g_playerStats.moveSets[1].countOrUnknown = 0;
    for (index = 0; index < ((int8_t)(g_playerStats.moveSets[1].count)); ++index) {
        g_playerStats.moveSets[1].moveValue[index] = ((uint16_t)(index));
        g_playerStats.moveSets[1].learnValue[index] = kDefaultMoveProgress1[index];
    }
    g_playerStats.moveSets[2].count = kDefaultMoveSetCounts[3];
    g_playerStats.moveSets[2].countOrUnknown = 0;
    for (index = 0; index < ((int8_t)(g_playerStats.moveSets[2].count)); ++index) {
        g_playerStats.moveSets[2].moveValue[index] = ((uint16_t)(index));
        g_playerStats.moveSets[2].learnValue[index] = kDefaultMoveProgress2[index];
    }
    g_wzogPreview.previewModelOwner = nullptr;
    g_wzogPreview.previewModelNode = nullptr;
    g_wzogPreview.previewCharacter = nullptr;
    g_wzogPreview.groundModelOwner = nullptr;
    g_wzogPreview.groundModelRoot = nullptr;
    g_wzogPreview.previewRevealFrames = -1;
}

void ResetMoveUsageCounts() {
    int32_t index;
    for (index = 0; index < 20; ++index) {
        g_wzogUsageCounts[0][index] = 0;
        g_wzogUsageCounts[1][index] = 0;
        g_wzogUsageCounts[2][index] = 0;
    }
}

int32_t UpdateMoveSkill(uint8_t operation, uint8_t animationSet, int16_t move, int16_t value) {
    MoveSetRuntimeState *moves;
    const int16_t *groups;
    int32_t exact;
    int32_t group;
    int32_t previous;
    int32_t index;
    int32_t replaceExact;
    int32_t moveGroup;
    int32_t next;
    moves = nullptr;
    if (animationSet == 1) {
        moves = &g_playerStats.moveSets[0];
        groups = kHandMoveSkillGroups;
    } else if (animationSet == 2) {
        moves = &g_playerStats.moveSets[1];
        groups = kLegMoveSkillGroups;
    } else if (animationSet == 3) {
        moves = &g_playerStats.moveSets[2];
        groups = kThrowMoveSkillGroups;
    }
    if (!moves || *(&move) >= kMoveSkillBankCounts[animationSet])
        return 1;
    exact = -1;
    group = -1;
    previous = 0;
    index = 0;
    replaceExact = 0;
    moveGroup = groups[move];
    for (; index < (int8_t)moves->count; ++index) {
        if ((int16_t)moves->moveValue[index] == move) {
            previous = (int16_t)moves->learnValue[index];
            exact = index;
        }
        if (value >= 12) {
            if (moveGroup == groups[(int16_t)moves->moveValue[index]] && group == -1) {
                group = index;
                if (exact != index)
                    replaceExact = 1;
            }
            if (animationSet == 2 && groups[(int16_t)moves->moveValue[index]] == 3 && moveGroup == 11) {
                group = index;
                if (exact != index)
                    replaceExact = 1;
            }
        }
    }
    if (operation == 0) {
        if (group == -1 && exact == -1) {
            group = index;
            if (group >= 19)
                group = 19;
            if ((int8_t)++moves->count >= 20)
                moves->count = 20;
        } else if (group == -1 && exact != -1) {
            group = exact;
        }
        moves->moveValue[group] = move;
        moves->learnValue[group] = value;
        g_wzogPendingPopupMoveId = move;
        g_wzogPendingPopupAnimationSet = animationSet;
        ApplyMoveSkillBits(0, animationSet, move);
    }
    if ((operation == 1 || group != -1) && (operation == 1 || (previous != 0 && value >= 12)) && (operation == 1 || replaceExact)) {
        for (index = exact, next = exact + 1; index < (int8_t)moves->count; ++index, ++next) {
            moves->moveValue[index] = moves->moveValue[next];
            moves->learnValue[index] = moves->learnValue[next];
        }
        if (operation == 1 || replaceExact)
            moves->count--;
    }
    return previous;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kMoveSkillBankCounts[4] = {0, 19, 18, 14};
#endif
