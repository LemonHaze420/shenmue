#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/lighting_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif

#if SHENMUE_IS_DEMO
void TELM_NoOp_5(void) {
}
#endif

void TELM_DrawCord(Character *character, TelephoneWork *work) {
    Vector3 receiver;
    Vector3 position;
    Mt5Object *const handset = shenGetNodeByChildIdx(work->hmdl, 3);
    if (handset->transform) {
        Matrix4x4_Push(nullptr);
        LoadMatrix(handset->transform);
        Matrix4x4_preTranslate(work->customReceiverOffset.x, work->customReceiverOffset.y, work->customReceiverOffset.z);
        if (work->customReceiverRotation.z)
            Matrix4x4_RotateAroundZ_Wrapper(work->customReceiverRotation.z);
        if (work->customReceiverRotation.y)
            Matrix4x4_RotateAroundY_Wrapper(work->customReceiverRotation.y);
        if (work->customReceiverRotation.x)
            Matrix4x4_RotateAroundX_Wrapper(work->customReceiverRotation.x);
        GetMatrix(handset->transform);
        Matrix4x4_Pop(1);
    }
    PushUnitMatrix();
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    Matrix4x4_Push(nullptr);
    if (work->receiverCordNode) {
        const Vector3 *position = &(work->receiverCordNode->position);
        Matrix4x4_preTranslate(position->x, position->y, position->z);
    } else {
        Matrix4x4_preTranslate(-0.07f, 0.07f, -0.07f);
    }

    GetTranslation(&receiver);
    GetPreviousMatrix(nullptr);
    if (handset->transform) {
        Matrix4x4_Multiply(handset->transform);
        Matrix4x4_preTranslate(-0.08f, -0.01f, 0.0f);
    } else if (work->handsetCordNode) {
        const Vector3 *position = &(work->handsetCordNode->position);
        Matrix4x4_preTranslate(position->x, position->y, position->z);
    } else {
        const Vector3 *position = &(handset->position);
        Matrix4x4_preTranslate(position->x + -0.1f, position->y + -0.02f, position->z + -0.16f);
    }
    GetTranslation(&position);
    Matrix4x4_Pop(1);
    Matrix4x4_Pop(1);
    TELM_UpdateCord(&work->phoneUi, &receiver, &position);
    TELM_DrawCordSegments(&work->phoneUi);
}

void TELM_Draw(Character *character) {
    TelephoneWork *work;
    Mt5Object *receiver;
    Mt5Object *handset;
    void *savedMesh;
    Matrix4x4 receiverTransform;
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    work = ((TelephoneWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_TELM))));
    receiver = nullptr;
    handset = nullptr;

    if (work) {
        receiver = shenGetNodeByChildIdx(work->hmdl, 0);
        handset = shenGetNodeByChildIdx(work->hmdl, 3);
        if (!work->internalFlag8) {
            savedMesh = handset->mesh;
            handset->mesh = nullptr;
        }
        if (work->currentPeerNode) {
            if (work->currentPeerMode >= 0) {
                Mt5Object *hand;
                Matrix4x4 *transform;
                Mt5Object *const peer = ((Mt5Object *)(
#if SHENMUE_IS_S1
                    work->currentPeerNode->model
#else
                    work->currentPeerNode->attachmentControl
#endif
                    ));
                hand = shenGetNodeByChildIdx(peer, work->currentPeerMode == 3 ? -66 : -65);
                transform = hand->transform;
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
                njInvertMatrix(nullptr);
                Matrix4x4_Multiply(transform);
                njTranslate(nullptr, 0.074999996f, 0.024999999f, 0.0f);
                Matrix4x4_RotateAroundZ_Wrapper(0x4000);
                GetMatrix(&receiverTransform);
            } else {
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                TransformCharacterHierarchyZYX(CHAR_GetTransformNode(work->currentPeerNode));
                if (work->phoneVariant == 2) {
                    njTranslate(nullptr, 0.034999996f, -0.099999994f, 0.0268f);
                    Matrix4x4_RotateAroundZ_Wrapper(0xe71c);
                    Matrix4x4_RotateAroundY_Wrapper(0);
                    Matrix4x4_RotateAroundZ_Wrapper(0);
                } else {
                    njTranslate(nullptr, 0.0f, -0.099999994f, 0.0268f);
                    Matrix4x4_RotateAroundZ_Wrapper(0xf4a1);
                    Matrix4x4_RotateAroundY_Wrapper(0x443);
                    Matrix4x4_RotateAroundX_Wrapper(0xc2dd);
                }
                GetMatrix(&receiverTransform);
                Matrix4x4_Pop(1);
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
                njInvertMatrix(nullptr);
                Matrix4x4_Multiply(&receiverTransform);
                GetMatrix(&receiverTransform);
            }
            Matrix4x4_Pop(1);
            if (receiver->position.y < work->receiverLiftedY) {
                float difference;
                receiver->position.y += 0.0019999999f;
                difference = receiver->position.y - work->receiverLiftedY;
                if (difference < 0.0f)
                    difference = work->receiverLiftedY - receiver->position.y;
                if (difference < 0.00049999997f)
                    receiver->position.y = work->receiverLiftedY;
            } else {
                receiver->position.y = work->receiverLiftedY;
            }
            handset->transform = &receiverTransform;
        } else {
            handset->transform = nullptr;
            if (receiver->position.y > work->receiverBaseY) {
                float difference;
                receiver->position.y -= 0.0019999999f;
                difference = receiver->position.y - work->receiverBaseY;
                if (difference < 0.0f)
                    difference = work->receiverBaseY - receiver->position.y;
                if (difference < 0.00049999997f)
                    receiver->position.y = work->receiverBaseY;
            } else {
                receiver->position.y = work->receiverBaseY;
            }
        }
        shenGetNodeByChildIdx(work->hmdl, 1)->rotation.y = -work->dialTargetYaw;
    }
#if SHENMUE_IS_S1
    SetModelScale(10.0f);
#endif
    TELM_DrawCord(character, work);
#if SHENMUE_IS_S1
    SetModelScale(1.0f);
#endif
    Matrix4x4_Push(nullptr);
#if SHENMUE_IS_DEMO
    SetLightProcessingMode(0);
#endif
    TransformCharacterHierarchyZYX(CHAR_GetTransformNode(character));
    MT5_DrawOrdinaryHierarchyOpaque(work->hmdl);
    Matrix4x4_Pop(1);
    if (work) {
        if (!work->internalFlag8)
            handset->mesh = savedMesh;
        work->hmdl->rotation.y = 0;
    }
    if (SCNT_SubtitlePageIsActive(work->scenarioTask)) {
        SCNT_AdvanceSubtitlePage(work->scenarioTask);
    }
#if SHENMUE_IS_DEMO
    else if (work->dialedDigitsDirty) {
        TELM_UpdateDialDisplay(work);
        work->dialedDigitsDirty = 0;
    }
#endif
}

#endif
