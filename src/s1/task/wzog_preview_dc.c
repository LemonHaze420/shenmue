#include "shenmue_dc.h"
#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/game_display_dc.h"
#include "s1/input_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/player_control_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/time_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>
#include <stdio.h>
#include <string.h>

void FreeMovesListSurfaces(int8_t initializeOnly) {
    register int32_t index;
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
    for (index = 0; index < 23; ++index) {
        if (!initializeOnly && g_wzogSurfaces[index] != -1)
            ReleaseSpriteTexture(g_wzogSurfaces[index]);
        g_wzogSurfaces[index] = -1;
    }
}

bool WZOG_HasTextureSpace(int32_t width, int32_t height) {
    KMUINT32 total;
    KMUINT32 largest;
    kmGetFreeTextureMem(&total, &largest);
    if ((int32_t)total <= 0 || (int32_t)largest - width * height * 2 <= 0)
        return false;
    return true;
}

void WZOG_FreeHelpSurfaces(int8_t reset) {
    int32_t index;
    for (index = 0; index < 7; ++index) {
        if (g_wzogHelpSurfaces[index] != -1)
            ReleaseSpriteTexture(g_wzogHelpSurfaces[index]);
        g_wzogHelpSurfaces[index] = -1;
    }
    if (reset) {
        g_wzogTraining.helpPopupState = 0;
        g_wzogHelpRectangle.width = 2;
        g_wzogHelpRectangle.height = 2;
    }
}

void WZOG_PadAsciiText(char *text, int16_t columns) {
    int32_t index;
    int32_t padding = columns - strlen(text);
    if (padding) {
        for (index = 0; index < padding; ++index)
            strcat(text, " ");
    }
}

void WZOG_LoadPreview(int16_t bank, int16_t move, int8_t reveal) {
    PackModel *preview;
    PackModel *ground;
    char directory[32];
    void *file;
    int32_t failed;
    Character *character;
    MotionInformationWork *motion;
    Vector4 colour;
    Vector3 eye;
    g_wzogPreview.previewModelOwner = nullptr;
    g_wzogPreview.previewModelNode = nullptr;
    g_wzogPreview.previewCharacter = nullptr;
    g_wzogPreview.groundModelOwner = nullptr;
    g_wzogPreview.groundModelRoot = nullptr;

    sprintf(directory, "scene/%02d/model/chara", g_sceneId);
    file = UI_LoadFile(directory, "YKB_M.MT5", SHEN_NAME4('W', 'Z', 'M', 'D'), 0);
    if (!file)
        return;
    preview = PAKF_ReadStandalone(((PakChunkHeader *)(file)));
    if (!preview || !preview->model)
        return;
    g_wzogPreview.previewModelNode = ((Mt5Object *)(preview->model))->child->child;
    g_wzogPreview.previewModelOwner = preview;
    file = UI_LoadFile("model/item", "WAZ0508G.MT5", SHEN_NAME4('W', 'Z', 'M', 'Z'), 0);
    if (!file)
        return;
    ground = PAKF_ReadStandalone(((PakChunkHeader *)(file)));
    failed = 0;
    if (!ground)
        failed = 1;
    if (!ground->model)
        failed = 1;
    if (failed) {
        DestroyForMovesScreen();
        return;
    }
    g_wzogPreview.groundModelOwner = ground;
    g_wzogPreview.groundModelRoot = ((Mt5Object *)(ground->model));
    character = CHAR_AddMapCharacter(3);
    if (!character) {
        DestroyForMovesScreen();
        return;
    }
    g_wzogPreview.previewCharacter = character;
    CHID_Init(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('M', 'M', 'J', 'L'), character);
    g_wzogPreview.previewCharacter->model = g_wzogPreview.previewModelNode;
    CHAR_SetRenderOpacity(g_wzogPreview.previewCharacter, 1.0f);
    MOTM_Allocate(g_wzogPreview.previewCharacter, 0);
    CHAR_SetMotionFlags(g_wzogPreview.previewCharacter, 3, 0);
    g_wzogPreview.previewCameraYaw = ReturnCurrentFixed16Angle() - 4551;
    g_wzogPreview.previewRotationActive = 0;
    g_wzogPreview.previewRotation.x = 0;
    g_wzogPreview.previewRotation.y = 0x8000 - g_wzogPreview.previewCameraYaw;
    g_wzogPreview.previewRotation.z = 0;
    g_wzogPreview.previewStickX = 0x80;
    g_wzogPreview.previewStickY = 0x80;
    g_wzogPreview.previewScale = 0.017f;
    g_wzogPreview.previewScaleStep = 0.00025f;
    motion = MOTN_getMOTM(g_wzogPreview.previewCharacter);
    motion->currentMotionScale = g_wzogPreview.previewScale;
    motion->targetMotionScale = g_wzogPreview.previewScale;
    motion->motionFlags &= ~0x4000U;
    g_motnIgnoreArmIK = 0;
    CAME_GetEyePosition(&eye);
    g_wzogPreview.previewPosition.x = SHEN_FMA(0.16999999f, CalculateFixedSine(g_wzogPreview.previewCameraYaw), eye.x);
    g_wzogPreview.previewPosition.z = eye.z - CalculateFixedCosine(g_wzogPreview.previewCameraYaw) * 0.16999999f;
    g_wzogPreview.previewPosition.y = eye.y + -0.055f;
    REFB_Allocate(g_wzogPreview.previewCharacter, 1);
    colour.x = 2;
    colour.y = 2;
    colour.z = 2;
    colour.w = 2;
    REFB_SetColour(g_wzogPreview.previewCharacter, &colour);
    CHAR_SetWorldPosition(g_wzogPreview.previewCharacter, &g_wzogPreview.previewPosition);
    CHAR_SetLocalYaw(g_wzogPreview.previewCharacter, 0x4000);
    WZOG_InitMoves(move, 0, bank);
    g_bShouldDraw = 0;
    if (reveal)
        g_wzogPreview.previewRevealFrames = 1;
    else
        g_wzogPreview.previewRevealFrames = 3;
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

void WZOG_UpdatePreview() {
    Vector3i *const angles = &g_wzogPreview.previewRotation;
    const InputSlot *pad = &g_inputState.slots[0];
    uint16_t held = pad->held;
    uint16_t frozen;
    MotionInformationWork *motion;
    float scale;
    float growth;
    Vector3 eye;
    frozen = 0;
    if ((g_pauseActiveState & 2) || g_wzogTraining.helpPopupState) {
        frozen = 1;
        held = 0;
    } else {
        g_wzogPreview.previewStickX = ((int8_t)(pad->leftStickX));
        g_wzogPreview.previewStickY = ((int8_t)(pad->leftStickY));
    }
    if (!g_wzogPreview.previewCharacter)
        return;
    if (g_wzogPreview.previewRevealFrames >= 0 && --g_wzogPreview.previewRevealFrames < 0)
        CHAR_SetMotionFlags(g_wzogPreview.previewCharacter, 3, 1);
    motion = MOTN_getMOTM(g_wzogPreview.previewCharacter);
    if (held & 0x80U) {
        g_wzogPreview.previewScale += g_wzogPreview.previewScaleStep;
        if (g_wzogPreview.previewScale >= 0.036f) {
            g_wzogPreview.previewScale = 0.036f;
            g_wzogPreview.previewScaleStep = -0.00025f;
        } else if (g_wzogPreview.previewScale <= 0.015999999f) {
            g_wzogPreview.previewScale = 0.015999999f;
            g_wzogPreview.previewScaleStep = 0.00025f;
        }
    }
    scale = g_wzogPreview.previewScale;
    if (scale >= 0.035f)
        scale = 0.035f;
    else if (scale <= 0.017f)
        scale = 0.017f;
    motion->currentMotionScale = scale;
    motion->targetMotionScale = scale;
    growth = scale - 0.017f;
    g_wzogPreview.previewCameraYaw = ReturnCurrentFixed16Angle() + (((int32_t)((growth * 9101311.0f) / 45.0f)) & 0xffff) - 4551;
    CAME_GetEyePosition(&eye);
    g_wzogPreview.previewPosition.x = SHEN_FMA(CalculateFixedSine(g_wzogPreview.previewCameraYaw), 0.16999999f - growth, eye.x);
    g_wzogPreview.previewPosition.z = SHEN_FMA(CalculateFixedCosine(g_wzogPreview.previewCameraYaw), growth - 0.16999999f, eye.z);
    g_wzogPreview.previewPosition.y = SHEN_FMA(1.0f, growth, eye.y) + -0.055f;
    if (!frozen) {
        volatile uint32_t stick;
        uint32_t raw;
        int32_t delta;
        int32_t target;
        int32_t *rotation;
        raw = (uint8_t)g_wzogPreview.previewStickX;
        stick = raw;
        delta = raw - 128;
        target = -g_wzogPreview.previewCameraYaw + (delta << 8) + 0x8000;
        rotation = &angles->y;
        if (stick != 128) {
            if ((((int32_t)(((float)(delta * 8192)) / 45.0f)) & 0xffff) > 0x8000) {
                *rotation -= 364;
                if (angles->y <= target)
                    angles->y = target;
            } else {
                *rotation += 364;
                if (angles->y >= target)
                    angles->y = target;
            }
        } else {
            *rotation = target;
        }
        raw = (uint8_t)g_wzogPreview.previewStickY;
        stick = raw;
        delta = raw - 128;
        target = delta << 7;
        rotation = &angles->x;
        if (stick != 128) {
            if ((((int32_t)(((float)(delta * 8192)) / 45.0f)) & 0xffff) > 0x8000) {
                *rotation -= 364;
                if (angles->x <= target)
                    angles->x = target;
            } else {
                *rotation += 364;
                if (angles->x >= target)
                    angles->x = target;
            }
        } else {
            *rotation = target;
        }
    }
    CHAR_SetWorldPosition(g_wzogPreview.previewCharacter, &g_wzogPreview.previewPosition);
    CHAR_SetLocalYaw(g_wzogPreview.previewCharacter, 0x4000);
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    njUnitMatrix(nullptr);
    TranslateCurrent(g_wzogPreview.previewPosition.x, g_wzogPreview.previewPosition.y + scale, g_wzogPreview.previewPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
    njGetMatrix(&g_wzogPreview.previewMatrix);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
    motion->externalTransform = &g_wzogPreview.previewMatrix;
    motion->externalTransformAnchorNodeId = -1;
    CHAR_DrawFigure(g_wzogPreview.previewCharacter);
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    TranslateCurrent(g_wzogPreview.previewPosition.x, g_wzogPreview.previewPosition.y + scale, g_wzogPreview.previewPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(angles->x,
        angles->y + (((int32_t)((growth * 11796479.0f) / 45.0f)) & 0xffff) - 0x127d, angles->z);
    ScaleCurrent(scale, scale, scale);
    TranslateCurrent(0.0f, -1.0f, 0.0f);
    MT5_DrawOrdinaryOpaque(g_wzogPreview.groundModelRoot);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
}

void WZOG_NoOp_0() {
}

#endif
