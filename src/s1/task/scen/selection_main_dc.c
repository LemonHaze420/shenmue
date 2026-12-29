#include "shenmue_dc.h"
#include "s1/task/scen/selection_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/input_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/vending_model_dc.h"
#include <mathf.h>
#define TRIAL_SELECTION_STAGE_VALUE(name) name

void BuildTrialSelectionCameraAnchors() {
    int32_t slotIndex;
    int32_t nodeIndex;
#if defined(SHENMUE_S1_SHC)
    PushUnitMatrix();
    Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
    Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
    Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
    Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
#else
    BeginTrialSelectionRigTransform();
#endif
#if SHENMUE_IS_S1
    g_trialSelectionRigRoot = ((Mt5Object *)(g_trialSelectionRig->model));
#else
    g_trialSelectionRigRoot = ((Mt5Object *)(g_trialSelectionRig->attachmentControl));
#endif
    for (slotIndex = 0, nodeIndex = 172; slotIndex < 6; ++slotIndex, ++nodeIndex) {
        Mt5Object *node;
        const Vector3 *point;
        node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, nodeIndex);
        Matrix4x4_Push(nullptr);
        point = &node->position;
        Matrix4x4_preTranslate(point->x, point->y + 0.125f, point->z);
        GetTranslation(&g_trialSelectionCameraTargets[slotIndex]);
        Matrix4x4_preTranslate(0.0f, 0.0f, 0.315f);
        GetTranslation(&g_trialSelectionCameraEyes[slotIndex]);
        Matrix4x4_Pop(1);
    }
    for (slotIndex = 0, nodeIndex = 182; slotIndex < 2; ++slotIndex, ++nodeIndex) {
        Mt5Object *node;
        const Vector3 *point;
        node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, nodeIndex);
        Matrix4x4_Push(nullptr);
        point = &node->position;
        Matrix4x4_preTranslate(point->x, point->y + 0.125f, point->z);
        GetTranslation(&g_trialSelectionCameraTargets[slotIndex + 10]);
        Matrix4x4_preTranslate(0.0f, 0.0f, 0.315f);
        GetTranslation(&g_trialSelectionCameraEyes[slotIndex + 10]);
        Matrix4x4_Pop(1);
    }
    Matrix4x4_Pop(1);
}

void TranslateTrialSelectionToButton(int32_t slot) {
    const Vector3 *point;
    Mt5Object *node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, slot + 152);
    point = &node->position;
    Matrix4x4_preTranslate(point->x, point->y, point->z);
    node = shenGetNodeByChildIdx(g_trialSelectionRigRoot, 243);
    point = &node->position;
    Matrix4x4_preTranslate(point->x, point->y, point->z);
}

void Script_InitMOTMGlobalState(ScenarioContext *context, void *parameters) {
    g_trialSelectionOwner = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
    g_trialSelectionMotion = MOTN_getMOTM(g_trialSelectionOwner);
    g_trialSelectionRig = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[1]);
    g_trialSelectionHand = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[2]);
    CHAR_GetLocalPosition(g_trialSelectionRig, &g_trialSelectionRigPosition);
    CHAR_GetLocalRotation(g_trialSelectionRig, &g_trialSelectionRigRotation);
    BuildTrialSelectionCameraAnchors();
    g_trialSelectionSlot = 3;
    g_trialSelectionPreviousSlot = 3;
    g_trialSelectionFrame = 0;
    g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Idle);
}

void Script_UpdateCharaSelectionScene(ScenarioContext *context, void *parameters) {
    Vector3 position;
    Vector3i rotation;
    Vector3i *angles;
    Vector3 eye;
    Vector3 target;
    const InputSlot *input;
    int32_t index;
    int32_t nodeIndex;
    const int32_t *rotationX;
    const int32_t *rotationY;
    const int32_t *rotationZ;
#if SHENMUE_IS_S1
    const int32_t *const arguments = ((const int32_t *)(parameters));
#else
    (void)parameters;
#endif
    switch (g_trialSelectionStage) {
    case TRIAL_SELECTION_STAGE_VALUE(Idle):
        if (g_trialSelectionFrame++ == 0) {
            for (index = 0; index < 6; ++index) {
                Mt5Object *marker = shenGetNodeByChildIdx(g_trialSelectionRigRoot, index + 172);
                marker = shenGetNodeByChildIdx(marker, 244);
                marker->position.z += 0.1f;
            }
            for (index = 0; index < 2; ++index) {
                Mt5Object *marker = shenGetNodeByChildIdx(g_trialSelectionRigRoot, index + 182);
                marker = shenGetNodeByChildIdx(marker, 244);
                marker->position.z += 0.1f;
            }
            ApplyPendingGameState(9);
            CAME_SetEyePosition(&g_trialSelectionCameraEyes[g_trialSelectionSlot]);
            CAME_SetTargetPosition(&g_trialSelectionCameraTargets[g_trialSelectionSlot]);
            PushUnitMatrix();
            Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
            Matrix4x4_RotateAroundX_Wrapper(*(rotationX = &g_trialSelectionRigRotation.x));
            Matrix4x4_RotateAroundY_Wrapper(*(rotationY = &g_trialSelectionRigRotation.y));
            Matrix4x4_RotateAroundZ_Wrapper(*(rotationZ = &g_trialSelectionRigRotation.z));
            TranslateTrialSelectionToButton(g_trialSelectionSlot);
            Matrix4x4_preTranslate(0.02f, -0.26f, 0.165f);
            GetTranslation(&position);
            Matrix4x4_Pop(1);
            angles = &rotation;
            CHAR_SetWorldPosition(g_trialSelectionHand, &position);
            angles->x = *rotationX + 38229;
            angles->y = *rotationY + 32768;
            angles->z = *rotationZ;
            CHAR_SetWorldRotation(g_trialSelectionHand, angles);
            CHAR_SetMotionFlags(g_trialSelectionHand, 0, 1);
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
        }
        input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
        if (
#if SHENMUE_IS_S1
            arguments[3] != 2 &&
#endif
            (input->pressedPriority & 0x200U)) {
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Cancel);
        }
        if (input->pressedPriority & 0x400U) {
            if (g_trialSelectionSlot < 10) {
                PushUnitMatrix();
                Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
                Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
                Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
                Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
                Matrix4x4_Push(nullptr);
                Matrix4x4_preTranslate(0.0f, 1.4f, 0.0f);
                GetTranslation(&target);
                Matrix4x4_Pop(1);
                Matrix4x4_preTranslate(0.0f, 1.5f, 0.76f);
                GetTranslation(&eye);
                Matrix4x4_Pop(1);
            } else {
                PushUnitMatrix();
                Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
                Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
                Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
                Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
                Matrix4x4_Push(nullptr);
                Matrix4x4_preTranslate(0.1f, 1.1f, 0.0f);
                GetTranslation(&target);
                Matrix4x4_Pop(1);
                Matrix4x4_preTranslate(0.1f, 1.2f, 0.625f);
                GetTranslation(&eye);
                Matrix4x4_Pop(1);
            }
            CAME_GetEyePosition(&position);
            g_trialSelectionCameraEyeStep.x = (eye.x - position.x) / 30.0f;
            g_trialSelectionCameraEyeStep.y = (eye.y - position.y) / 30.0f;
            g_trialSelectionCameraEyeStep.z = (eye.z - position.z) / 30.0f;
            CAME_GetTargetPosition(&position);
            g_trialSelectionCameraTargetStep.x = (target.x - position.x) / 30.0f;
            g_trialSelectionCameraTargetStep.y = (target.y - position.y) / 30.0f;
            g_trialSelectionCameraTargetStep.z = (target.z - position.z) / 30.0f;
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(ConfirmCameraMove);
            break;
        }
        if ((input->pressedPriority & 0x4000U) || (input->repeatedPresses & 0x4000U)) {
            if (g_trialSelectionSlot > 0 && g_trialSelectionSlot != 10 &&
                (g_trialSelectionRepeatLeft == 0 || g_trialSelectionRepeatLeft > 15)) {
                if (g_trialSelectionRepeatLeft == 0) {
                    g_trialSelectionTransitionCurve = kTrialSelectionSlowCurve;
                    g_trialSelectionTransitionFrames = 7;
                } else {
                    g_trialSelectionTransitionCurve = kTrialSelectionFastCurve;
                    g_trialSelectionTransitionFrames = 5;
                }
                g_trialSelectionPreviousSlot = g_trialSelectionSlot;
                g_trialSelectionSlot = g_trialSelectionSlot - 1;
                g_trialSelectionFrame = 0;
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(SwitchSlot);
            }
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatLeft;
        } else if ((input->pressedPriority & 0x8000U) || (input->repeatedPresses & 0x8000U)) {
            if (g_trialSelectionSlot != 5 && g_trialSelectionSlot < 11 &&
                (g_trialSelectionRepeatRight == 0 || g_trialSelectionRepeatRight > 15)) {
                if (g_trialSelectionRepeatRight == 0) {
                    g_trialSelectionTransitionCurve = kTrialSelectionSlowCurve;
                    g_trialSelectionTransitionFrames = 7;
                } else {
                    g_trialSelectionTransitionCurve = kTrialSelectionFastCurve;
                    g_trialSelectionTransitionFrames = 5;
                }
                g_trialSelectionPreviousSlot = g_trialSelectionSlot;
                g_trialSelectionSlot = g_trialSelectionSlot + 1;
                g_trialSelectionFrame = 0;
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(SwitchSlot);
            }
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatRight;
        } else if ((input->pressedPriority & 0x1000U) || (input->repeatedPresses & 0x1000U)) {
            if (g_trialSelectionSlot >= 10 && (g_trialSelectionRepeatUp == 0 || g_trialSelectionRepeatUp > 15)) {
                if (g_trialSelectionRepeatUp == 0) {
                    g_trialSelectionTransitionCurve = kTrialSelectionSlowCurve;
                    g_trialSelectionTransitionFrames = 7;
                } else {
                    g_trialSelectionTransitionCurve = kTrialSelectionFastCurve;
                    g_trialSelectionTransitionFrames = 5;
                }
                g_trialSelectionPreviousSlot = g_trialSelectionSlot;
                g_trialSelectionSlot = g_trialSelectionSlot - 6;
                g_trialSelectionFrame = 0;
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(SwitchSlot);
            }
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatUp;
        } else if ((input->pressedPriority & 0x2000U) || (input->repeatedPresses & 0x2000U)) {
            if (g_trialSelectionSlot < 10 && (g_trialSelectionRepeatDown == 0 || g_trialSelectionRepeatDown > 15)) {
                if (g_trialSelectionRepeatDown == 0) {
                    g_trialSelectionTransitionCurve = kTrialSelectionSlowCurve;
                    g_trialSelectionTransitionFrames = 7;
                } else {
                    g_trialSelectionTransitionCurve = kTrialSelectionFastCurve;
                    g_trialSelectionTransitionFrames = 5;
                }
                g_trialSelectionPreviousSlot = g_trialSelectionSlot;
                g_trialSelectionSlot = g_trialSelectionSlot + 6;
                if (g_trialSelectionSlot < 10)
                    g_trialSelectionSlot = 10;
                g_trialSelectionFrame = 0;
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(SwitchSlot);
            }
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatUp = 0;
            ++g_trialSelectionRepeatDown;
        } else {
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(SwitchSlot):
        if (g_trialSelectionFrame++ == 0) {
            PushUnitMatrix();
            Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
            Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
            Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
            Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
            TranslateTrialSelectionToButton(g_trialSelectionSlot);
            Matrix4x4_preTranslate(0.02f, -0.26f, 0.165f);
            GetTranslation(&g_trialSelectionHandStep);
            Matrix4x4_Pop(1);
            CHAR_GetPosition(g_trialSelectionHand, &g_trialSelectionPreviousHandPosition);
        }
        if (g_trialSelectionFrame >= g_trialSelectionTransitionFrames) {
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Idle);
        } else {
            position.x = g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].x +
                (g_trialSelectionCameraEyes[g_trialSelectionSlot].x - g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].x) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.y = g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].y +
                (g_trialSelectionCameraEyes[g_trialSelectionSlot].y - g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].y) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.z = g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].z +
                (g_trialSelectionCameraEyes[g_trialSelectionSlot].z - g_trialSelectionCameraEyes[(int8_t)g_trialSelectionPreviousSlot].z) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            CAME_SetEyePosition(&position);
            position.x = g_trialSelectionCameraTargets[(int8_t)g_trialSelectionPreviousSlot].x +
                (g_trialSelectionCameraTargets[g_trialSelectionSlot].x - g_trialSelectionCameraTargets[(int8_t)g_trialSelectionPreviousSlot].x) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.y = g_trialSelectionCameraTargets[g_trialSelectionPreviousSlot].y +
                (g_trialSelectionCameraTargets[g_trialSelectionSlot].y - g_trialSelectionCameraTargets[g_trialSelectionPreviousSlot].y) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.z = g_trialSelectionCameraTargets[g_trialSelectionPreviousSlot].z +
                (g_trialSelectionCameraTargets[g_trialSelectionSlot].z - g_trialSelectionCameraTargets[g_trialSelectionPreviousSlot].z) *
                    g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            CAME_SetTargetPosition(&position);
            position.x = g_trialSelectionPreviousHandPosition.x +
                (g_trialSelectionHandStep.x - g_trialSelectionPreviousHandPosition.x) * g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.y = g_trialSelectionPreviousHandPosition.y +
                (g_trialSelectionHandStep.y - g_trialSelectionPreviousHandPosition.y) * g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            position.z = g_trialSelectionPreviousHandPosition.z +
                (g_trialSelectionHandStep.z - g_trialSelectionPreviousHandPosition.z) * g_trialSelectionTransitionCurve[g_trialSelectionFrame];
            CHAR_SetWorldPosition(g_trialSelectionHand, &position);
        }
        input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
        if ((input->pressedPriority & 0x4000U) || (input->repeatedPresses & 0x4000U)) {
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatLeft;
        } else if ((input->pressedPriority & 0x8000U) || (input->repeatedPresses & 0x8000U)) {
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatRight;
        } else if ((input->pressedPriority & 0x1000U) || (input->repeatedPresses & 0x1000U)) {
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatDown = 0;
            ++g_trialSelectionRepeatUp;
        } else if ((input->pressedPriority & 0x2000U) || (input->repeatedPresses & 0x2000U)) {
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatUp = 0;
            ++g_trialSelectionRepeatDown;
        } else {
            g_trialSelectionRepeatLeft = 0;
            g_trialSelectionRepeatRight = 0;
            g_trialSelectionRepeatUp = 0;
            g_trialSelectionRepeatDown = 0;
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(ConfirmCameraMove):
        if (g_trialSelectionFrame++ >= 30) {
            PushUnitMatrix();
            Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
            Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
            Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
            Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
            TranslateTrialSelectionToButton(g_trialSelectionSlot);
            Matrix4x4_preTranslate(0.0f, -0.16f, 0.065f);
            GetTranslation(&position);
            Matrix4x4_Pop(1);
            HND_GetJointPosition(HND_GetRightWork(g_trialSelectionHand), 3, &g_trialSelectionHandStep);
            g_trialSelectionHandStep.x = (position.x - g_trialSelectionHandStep.x) / 10.0f;
            g_trialSelectionHandStep.y = (position.y - g_trialSelectionHandStep.y) / 10.0f;
            g_trialSelectionHandStep.z = (position.z - g_trialSelectionHandStep.z) / 10.0f;
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(MoveHand);
        } else {
            CAME_GetEyePosition(&position);
            position.x += g_trialSelectionCameraEyeStep.x;
            position.y += g_trialSelectionCameraEyeStep.y;
            position.z += g_trialSelectionCameraEyeStep.z;
            CAME_SetEyePosition(&position);
            CAME_GetTargetPosition(&position);
            position.x += g_trialSelectionCameraTargetStep.x;
            position.y += g_trialSelectionCameraTargetStep.y;
            position.z += g_trialSelectionCameraTargetStep.z;
            CAME_SetTargetPosition(&position);
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(MoveHand):
        if (g_trialSelectionFrame++ >= 10) {
            PushUnitMatrix();
            Matrix4x4_preTranslate(g_trialSelectionRigPosition.x, g_trialSelectionRigPosition.y, g_trialSelectionRigPosition.z);
            Matrix4x4_RotateAroundX_Wrapper(g_trialSelectionRigRotation.x);
            Matrix4x4_RotateAroundY_Wrapper(g_trialSelectionRigRotation.y);
            Matrix4x4_RotateAroundZ_Wrapper(g_trialSelectionRigRotation.z);
            TranslateTrialSelectionToButton(g_trialSelectionSlot);
            GetTranslation(&position);
            Matrix4x4_preTranslate(0.0f, 0.0f, -0.008f);
            GetTranslation(&g_trialSelectionHandStep);
            Matrix4x4_Pop(1);
            g_trialSelectionHandStep.x = (g_trialSelectionHandStep.x - position.x) / 2.0f;
            g_trialSelectionHandStep.y = (g_trialSelectionHandStep.y - position.y) / 2.0f;
            g_trialSelectionHandStep.z = (g_trialSelectionHandStep.z - position.z) / 2.0f;
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(PressButton);
        } else {
            CHAR_GetPosition(g_trialSelectionHand, &position);
            position.x += g_trialSelectionHandStep.x;
            position.y += g_trialSelectionHandStep.y;
            position.z += g_trialSelectionHandStep.z;
            CHAR_SetWorldPosition(g_trialSelectionHand, &position);
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(PressButton):
        if (g_trialSelectionFrame++ >= 2) {
            g_trialSelectionHandStep.x = 0.0f + -g_trialSelectionHandStep.x;
            g_trialSelectionHandStep.y = 0.0f + -g_trialSelectionHandStep.y;
            g_trialSelectionHandStep.z = 0.0f + -g_trialSelectionHandStep.z;
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(ReleaseButton);
        } else {
            Mt5Object *root;
            CHAR_GetPosition(g_trialSelectionHand, &position);
            position.x += g_trialSelectionHandStep.x;
            position.y += g_trialSelectionHandStep.y;
            position.z += g_trialSelectionHandStep.z;
            CHAR_SetWorldPosition(g_trialSelectionHand, &position);
            root = shenGetNodeByChildIdx(g_trialSelectionRigRoot, g_trialSelectionSlot + 172);
            root->position.x += 0.0f;
            root->position.y += 0.0f;
            root->position.z = -0.004f + root->position.z;
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(ReleaseButton):
        if (g_trialSelectionFrame++ >= 2) {
            for (index = 0, nodeIndex = 172; index < 6; ++index, ++nodeIndex) {
                if (index != g_trialSelectionSlot) {
                    Mt5Object *marker = shenGetNodeByChildIdx(g_trialSelectionRigRoot, nodeIndex);
                    marker = shenGetNodeByChildIdx(marker, 244);
                    marker->position.z -= 0.1f;
                }
            }
            for (index = 0, nodeIndex = 182; index < 2; ++index, ++nodeIndex) {
                if (index + 10 != g_trialSelectionSlot) {
                    Mt5Object *marker = shenGetNodeByChildIdx(g_trialSelectionRigRoot, nodeIndex);
                    marker = shenGetNodeByChildIdx(marker, 244);
                    marker->position.z -= 0.1f;
                }
            }
            g_trialSelectionFrame = 0;
            g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchWait);
        } else {
            Mt5Object *root;
            CHAR_GetPosition(g_trialSelectionHand, &position);
            position.x += g_trialSelectionHandStep.x;
            position.y += g_trialSelectionHandStep.y;
            position.z += g_trialSelectionHandStep.z;
            CHAR_SetWorldPosition(g_trialSelectionHand, &position);
            root = shenGetNodeByChildIdx(g_trialSelectionRigRoot, g_trialSelectionSlot + 172);
            root->position.x += 0.0f;
            root->position.y += 0.0f;
            root->position.z = 0.004f + root->position.z;
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(DispatchWait):
        if (g_trialSelectionFrame++ >= 30) {
            Mt5Object *marker = shenGetNodeByChildIdx(g_trialSelectionRigRoot, g_trialSelectionSlot + 172);
            marker = shenGetNodeByChildIdx(marker, 244);
            marker->position.z -= 0.1f;
            g_trialSelectionFrame = 0;
#if SHENMUE_IS_S1
            switch (g_trialSelectionSlot) {
            case 0:
            case 1:
            case 2:
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchFirst);
                break;
            case 3:
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchMiddle);
                break;
            case 4:
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchLast);
                break;
            case 5:
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchFifth);
                break;
            default:
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchExtra);
                break;
            }
#else
            if (g_trialSelectionSlot < 2)
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchFirst);
            else if (g_trialSelectionSlot < 4)
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchMiddle);
            else if (g_trialSelectionSlot < 6)
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchLast);
            else
                g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(DispatchExtra);
#endif
        }
        break;
    case TRIAL_SELECTION_STAGE_VALUE(DispatchFirst):
    case TRIAL_SELECTION_STAGE_VALUE(DispatchMiddle):
    case TRIAL_SELECTION_STAGE_VALUE(DispatchLast):
#if SHENMUE_IS_S1
    case TRIAL_SELECTION_STAGE_VALUE(DispatchFifth):
#endif
    case TRIAL_SELECTION_STAGE_VALUE(DispatchExtra):
        g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Cleanup);
        break;
    case TRIAL_SELECTION_STAGE_VALUE(Cleanup):
#if SHENMUE_IS_S1
    case TRIAL_SELECTION_STAGE_VALUE(Exit15):
#else
    case TRIAL_SELECTION_STAGE_VALUE(Exit13):
#endif
    case TRIAL_SELECTION_STAGE_VALUE(Exit14):
    case TRIAL_SELECTION_STAGE_VALUE(Cancel):
        CHAR_SetMotionFlags(g_trialSelectionHand, 0, 0);
        for (index = 0; index < 12; ++index) {
            if (g_vendingModelNodes[index]) {
                PAKF_ReleaseModelInstance(g_vendingModelNodes[index]);
                g_vendingModelNodes[index] = nullptr;
            }
        }
        break;
    default:
        break;
    }
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_trialSelectionStage)));
}

void Script_ExitCharaSelector(ScenarioContext *context, void *param) {
    g_trialSelectionFrame = 0;
#if SHENMUE_IS_S1
    g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Exit15);
#else
    g_trialSelectionStage = TRIAL_SELECTION_STAGE_VALUE(Exit14);
#endif
}

void Script_LineWalkUtils(ScenarioContext *context, void *parameters);
void Script_LineWalkUtils_Wrapper(ScenarioContext *context, void *parameters) {
    Script_LineWalkUtils(context, parameters);
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kTrialSelectionSlots[8] = {0, 1, 2, 3, 4, 5, 10, 11};
#endif
