#include "shenmue_dc.h"
#include "s1/task/moves_state_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/game_display_dc.h"
#include "s1/input_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <stdio.h>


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
    file = ReadFile(directory, "YKB_M.MT5", SHEN_NAME4('W', 'Z', 'M', 'D'));
    if (!file)
        return;
    preview = PAKF_ReadStandalone(((PakChunkHeader *)(file)));
    if (!preview || !preview->model)
        return;
    g_wzogPreview.previewModelNode = ((Mt5Object *)(preview->model))->child->child;
    g_wzogPreview.previewModelOwner = preview;
    file = ReadFile("model/item", "WAZ0508G.MT5", SHEN_NAME4('W', 'Z', 'M', 'Z'));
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
    g_wzogPreview.previewRevealFrames = reveal ? 1 : 3;
}

void WZOG_UpdatePreview() {
    const InputSlot *pad = &g_inputState.slots[0];
    uint16_t held = pad->held;
    uint16_t frozen;
    MotionInformationWork *motion;
    float scale;
    float growth;
    Vector3 eye;
    if ((g_pauseActiveState & 2) || g_wzogTraining.helpPopupState) {
        frozen = 1;
        held = 0;
    } else {
        frozen = 0;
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
        rotation = &g_wzogPreview.previewRotation.y;
        if (stick != 128) {
            if ((((int32_t)(((float)(delta * 8192)) / 45.0f)) & 0xffff) > 0x8000) {
                *rotation -= 364;
                if (g_wzogPreview.previewRotation.y <= target)
                    g_wzogPreview.previewRotation.y = target;
            } else {
                *rotation += 364;
                if (g_wzogPreview.previewRotation.y >= target)
                    g_wzogPreview.previewRotation.y = target;
            }
        } else {
            g_wzogPreview.previewRotation.y = target;
        }
        raw = (uint8_t)g_wzogPreview.previewStickY;
        stick = raw;
        delta = raw - 128;
        target = delta << 7;
        rotation = &g_wzogPreview.previewRotation.x;
        if (stick != 128) {
            if ((((int32_t)(((float)(delta * 8192)) / 45.0f)) & 0xffff) > 0x8000) {
                *rotation -= 364;
                if (g_wzogPreview.previewRotation.x <= target)
                    g_wzogPreview.previewRotation.x = target;
            } else {
                *rotation += 364;
                if (g_wzogPreview.previewRotation.x >= target)
                    g_wzogPreview.previewRotation.x = target;
            }
        } else {
            g_wzogPreview.previewRotation.x = target;
        }
    }
    CHAR_SetWorldPosition(g_wzogPreview.previewCharacter, &g_wzogPreview.previewPosition);
    CHAR_SetLocalYaw(g_wzogPreview.previewCharacter, 0x4000);
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    njUnitMatrix(nullptr);
    njTranslate(nullptr, g_wzogPreview.previewPosition.x, g_wzogPreview.previewPosition.y + scale, g_wzogPreview.previewPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(g_wzogPreview.previewRotation.x, g_wzogPreview.previewRotation.y, g_wzogPreview.previewRotation.z);
    njGetMatrix(&g_wzogPreview.previewMatrix);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
    motion->externalTransform = &g_wzogPreview.previewMatrix;
    motion->externalTransformAnchorNodeId = -1;
    CHAR_DrawFigure(g_wzogPreview.previewCharacter);
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    njTranslate(nullptr, g_wzogPreview.previewPosition.x, g_wzogPreview.previewPosition.y + scale, g_wzogPreview.previewPosition.z);
    Matrix4x4_SetViewMatrixFromEuler(g_wzogPreview.previewRotation.x,
        g_wzogPreview.previewRotation.y + (((int32_t)((growth * 11796479.0f) / 45.0f)) & 0xffff) - 0x127d, g_wzogPreview.previewRotation.z);
    njScale(nullptr, scale, scale, scale);
    njTranslate(nullptr, 0.0f, -1.0f, 0.0f);
    MT5_DrawOrdinaryOpaque(g_wzogPreview.groundModelRoot);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
}

#if SHENMUE_IS_S1
void WZOG_NoOp_0() {
}
#endif

#endif
