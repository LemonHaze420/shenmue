#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/font_dc.h"
#include "s1/game_display_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"

void WZOG_FreeHelpSurfaces(int8_t reset) {
    uint32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < sizeof(g_wzogHelpSurfaces) / sizeof((g_wzogHelpSurfaces)[0]); ++rangeIndex) {
        if ((g_wzogHelpSurfaces)[rangeIndex] != -1)
            ReleaseSpriteTexture((g_wzogHelpSurfaces)[rangeIndex]);
        (g_wzogHelpSurfaces)[rangeIndex] = -1;
    }
    if (reset) {
        g_wzogTraining.helpPopupState = 0;
        g_wzogHelpRectangle.width = 2;
        g_wzogHelpRectangle.height = 2;
    }
}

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

void FreeMovesListSurfaces(int8_t initializeOnly) {
    int32_t index;
    uint32_t rangeIndex;
    for (index = 0; index < 64; ++index) {
        if (!initializeOnly) {
            if (g_wzogMoveIds[index] != -1)
                ReleaseSpriteTexture(g_wzogMoveIds[index]);
            if (g_wzogMoveIndices[index] != -1)
                ReleaseSpriteTexture(g_wzogMoveIndices[index]);
        }
        g_wzogMoveIds[index] = -1;
        g_wzogMoveIndices[index] = -1;
        g_wzogMoveState[index] = 0;
    }
    for (rangeIndex = 0; rangeIndex < sizeof(g_wzogSurfaces) / sizeof((g_wzogSurfaces)[0]); ++rangeIndex) {
        if (!initializeOnly && (g_wzogSurfaces)[rangeIndex] != -1)
            ReleaseSpriteTexture((g_wzogSurfaces)[rangeIndex]);
        (g_wzogSurfaces)[rangeIndex] = -1;
    }
}

void DestroyForMovesScreen() {
    lcdmInit(0);
    g_wzogTraining.transitionOffset = 1.0f;
    g_bShouldDraw = 1;
    if (g_wzogPreview.previewCharacter) {
        CHAR_SetMotionFlags(g_wzogPreview.previewCharacter, 3, 0);
        CHAR_RequestRetirement(g_wzogPreview.previewCharacter, 1);
    }
    g_wzogPreview.previewCharacter = nullptr;
    if (g_wzogPreview.previewModelOwner)
        PAKF_ReleaseCharacterModel(g_wzogPreview.previewModelOwner);
    if (g_wzogPreview.groundModelOwner)
        PAKF_ReleaseCharacterModel(g_wzogPreview.groundModelOwner);
    g_wzogPreview.previewModelOwner = nullptr;
    g_wzogPreview.previewModelNode = nullptr;
    g_wzogPreview.groundModelOwner = nullptr;
    g_wzogPreview.groundModelRoot = nullptr;
    g_wzogPreview.previewRevealFrames = -1;
    g_motnIgnoreArmIK = 1;
}

#endif
