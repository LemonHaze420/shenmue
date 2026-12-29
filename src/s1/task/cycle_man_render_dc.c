#include "shenmue_dc.h"

#include "s1/task/cycle_man_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/mobj_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/shadow_volume_dc.h"
#include "platform/dc/matrix_dc.h"
#include "common/float_bits_dc.h"

void TransformAttachmentOffset(const Vector3 *offset, Vector3 *output, const Vector3 *position, const Vector3i *rotation) {
    PushUnitMatrix();
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    Matrix4x4_TransformPoint(&(*offset), &(*output));
    Matrix4x4_Pop(1);
}

void RenderTaggedPayloads() {
    TaggedPayload *payload;
    for (payload = g_CM_obj_list; payload; payload = payload->drawNext) {
        float depth;
        Vector3 offset;
        uint32_t depthBits;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        switch (payload->modelKind) {
        case 0:
        case 12:
        case 15:
            depthBits = kCycleAttachmentDistanceBits[0];
            break;
        case 4:
            depthBits = kCycleAttachmentDistanceBits[1];
            break;
        case 7:
            depthBits = kCycleAttachmentDistanceBits[2];
            break;
        case 8:
            depthBits = kCycleAttachmentDistanceBits[3];
            break;
        default:
            depthBits = kCycleAttachmentDistanceBits[4];
            break;
        }
        depth = SHEN_DC_BITS_FLOAT(depthBits);
        switch (payload->boneId) {
        case 5:
            offset.z = SHEN_DC_BITS_FLOAT(kCycleAttachmentHandOffsetBits);
            break;
        case 11:
        case 12:
        case 17:
        case 18:
            offset.x = depth;
            break;
        case 20:
            offset.x = -(depth * 2.0f);
            offset.y = SHEN_DC_BITS_FLOAT(kCycleAttachmentElbowOffsetBits);
            break;
        }
        if (!payload->boneId) {
            CHAR_GetPosition(payload->character, &payload->worldPosition);
            CHAR_GetWorldRotation(payload->character, &payload->worldRotation);
        } else {
            Vector3 translated;
            MOTM_GetWorldNodePosition(payload->character, payload->boneId, &payload->worldPosition);
            {
const Matrix4x4 *const transform = GetTransformForFACE_ForSpecificChara(payload->character, payload->boneId);
            if (!transform)
                return;
            Matrix4x4_ExtractEulerAngles(transform, &payload->worldRotation);

            TransformAttachmentOffset(&offset, &translated, &payload->worldPosition, &payload->worldRotation);
            payload->worldPosition = translated;
        
}
}
        Matrix4x4_Push(nullptr);
        TranslateVector(&payload->worldPosition);
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(payload->worldRotation.z)));
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(payload->worldRotation.y)));
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(payload->worldRotation.x)));
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(payload->rotation.z)));
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(payload->rotation.y)));
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(payload->rotation.x)));
        Matrix4x4_preTranslate(-payload->position.x, -payload->position.y, -payload->position.z);
        MT5_DrawLegacyOpaque(payload->model);
        Matrix4x4_Pop(1);
    }
}

void RenderDynamicObjects() {
    CycleMoveObjectRuntime *runtime;
    for (runtime = g_cycleDynamicActiveList; runtime; runtime = runtime->next) {
        Vector3 scale;
        Mt5Object *const model = runtime->model;
        if (runtime->moveObjectKind == 5) {
            Mt5Object *node = shenGetNodeByChildIdx(model, 8);
            if (node)
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
            node = shenGetNodeByChildIdx(model, 23);
            if (node) {
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                node->rotation.y = ((int32_t)(0U - ((uint32_t)(runtime->steeringAngle))));
            }
            node = shenGetNodeByChildIdx(model, 18);
            if (node) {
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
                node->rotation.y = ((int32_t)(0U - ((uint32_t)(runtime->steeringAngle))));
            }
            node = shenGetNodeByChildIdx(model, 154);
            if (node)
                node->rotation.z = runtime->steeringAngle;
        } else {
            Mt5Object *node = shenGetNodeByChildIdx(model, 14);
            if (node)
                node->rotation.y = ((int32_t)(((uint32_t)(runtime->steeringAngle)) << 1U));
            node = shenGetNodeByChildIdx(model, 23);
            if (node)
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
            node = shenGetNodeByChildIdx(model, 18);
            if (node)
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->yawVelocity))));
            node = shenGetNodeByChildIdx(model, 1);
            if (node) {
                node->rotation.x = ((int32_t)(0U - ((uint32_t)(runtime->wheelSpin))));
                node = node->child;
                if (node) {
                    node->rotation.x = runtime->wheelSpin;
                    if (node->sibling)
                        node->sibling->rotation.x = runtime->wheelSpin;
                }
            }
        }
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        DrawProjectedCharacterShadow(
            MT5_DrawLegacyTreeTransparent, &runtime->position, &runtime->rotation, &scale, model, model, nullptr, runtime->position.y, -1.0f);
        Matrix4x4_Push(nullptr);
        TranslateVector(&runtime->position);
        Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(runtime->rotation.z)));
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(runtime->rotation.y)));
        Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(runtime->rotation.x)));
        TranslateVector(&runtime->modelAttachOffset);
        if (runtime->opacity == 1.0f)
            MT5_DrawLegacyOpaque(model);
        else
            MT5_DrawLegacyTransparent(model, runtime->opacity);
        Matrix4x4_Pop(1);
    }
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/obje_dc.h"
#include "s1/shadow_volume_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void AdvanceTaggedPayloadFades(MobjCycle *cycle) {
    TaggedPayload *next;
    TaggedPayload *previous = nullptr;
    TaggedPayload *payload = cycle->taggedPayloadList;
    if (cycle->modelState && cycle->obj && cycle->mot) {
        while (payload) {
            if (payload->fadeState == 3) {
                if (!--payload->fadeFrame) {
                    if (!payload->retainAfterFade) {
                        if (previous)
                            previous->next = payload->next;
                        else
                            cycle->taggedPayloadList = payload->next;
                        next = payload->next;
                        if (payload) {
                            payload->next = g_CycleManager_Current;
                            g_CycleManager_Current = payload;
                        }
                        payload = next;
                        continue;
                    }
                    payload->fadeState = 0;
                }
            } else if (payload->fadeState == 2) {
                if (++payload->fadeFrame >= kCycleTaggedPayloadFadeFrames)
                    payload->fadeState = 1;
            }
            previous = payload;
            payload = payload->next;
        }
    } else {
        while (payload) {
            if (payload->fadeState == 3) {
                if (previous)
                    previous->next = payload->next;
                else
                    cycle->taggedPayloadList = payload->next;
                next = payload->next;
                if (payload) {
                    payload->next = g_CycleManager_Current;
                    g_CycleManager_Current = payload;
                }
                payload = next;
            } else {
                if (payload->fadeState == 2) {
                    payload->fadeState = 1;
                    payload->fadeFrame = kCycleTaggedPayloadFadeFrames;
                }
                previous = payload;
                payload = payload->next;
            }
        }
    }
}

void CollectTaggedPayloadDraws(Character *character, MobjCycle *cycle) {
    TaggedPayload *payload;
    for (payload = cycle->taggedPayloadList; payload; payload = payload->next) {
        const uint32_t *const command = payload->command;
        if (payload->model) {
            switch (payload->mode) {
            case 0:
                mhndApplyCharaHandPose(character, 1, ((int32_t)(command[5])), 10);
                break;
            case 1:
                mhndApplyCharaHandPose(character, 0, ((int32_t)(command[5])), 10);
                break;
            case 2:
            case 3:
                mhndApplyCharaHandPose(character, 2, ((int32_t)(command[5])), 10);
                break;
            }
            payload->drawNext = g_CM_obj_list;
            g_CM_obj_list = payload;
        } else {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            Character *const modelOwner = CHID_Find(control->scenarioTask, command[2]);
            if (modelOwner)
                payload->model = modelOwner->model;
        }
    }
}

#if !defined(SHENMUE_S1_SHC)
void TransformMatrixWithEulerAngles(MobjCycle *cycle, Matrix4x4 *matrix) {
    uint16_t heading;
    Vector3i rotation;
    Matrix4x4 orientation;
    size_t row;
    const float upX = matrix->rows[1].x;
    const float upZ = matrix->rows[1].z;
    if (SHEN_FABS(upX) < kCycleTaggedPayloadAxisThreshold && SHEN_FABS(upZ) < kCycleTaggedPayloadAxisThreshold)
        return;
    heading = ((uint16_t)(ArcTan2Fixed(upX, upZ)));
    Matrix4x4_Push(nullptr);
    LoadMatrix(matrix);

    Matrix4x4_ExtractEulerAngles(matrix, &rotation);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(0U - ((uint32_t)(rotation.x)))));
    MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(0U - ((uint32_t)(rotation.y)))));
    MATRIX_CALL(RotateAroundZ_Wrapper)(((uint16_t)(0U - ((uint32_t)(rotation.z)))));
    MATRIX_CALL(RotateAroundX_Wrapper)(0x4000);
    MATRIX_CALL(RotateAroundY_Wrapper)(0xc000);
    MATRIX_CALL(RotateAroundX_Wrapper)(((uint16_t)(0U - heading)));

    GetMatrix(&orientation);
    for (row = 0; row < 3; ++row) {
        matrix->rows[row].x = orientation.rows[row].x;
        matrix->rows[row].y = orientation.rows[row].y;
        matrix->rows[row].z = orientation.rows[row].z;
    }
    MATRIX_CALL(Pop)(1);
}
#endif

bool ProcessMatrixTransformState_TaggedPayload_uint32_t(TaggedPayload *payload, uint32_t mode) {
    Matrix4x4 frame;
    MobjCycle *const cycle = payload->owner;
    register const Matrix4x4 *attachment;
    const uint32_t *const command = payload->command;

    if (mode == 10) {
        if (cycle->mot) {
            Matrix4x4 *const local = &frame;
            PushUnitMatrix();
            {
                const Vector3 *const root = &cycle->mot->rootPreTranslate;
                MATRIX_CALL(preTranslate)(root->x, root->y, root->z);
            }
            MATRIX_CALL(RotateAroundY_Wrapper)(cycle->mot->entityEuler.y);
            MATRIX_CALL(RotateAroundX_Wrapper)(cycle->mot->entityEuler.x);
            MATRIX_CALL(RotateAroundZ_Wrapper)(cycle->mot->entityEuler.z);
            GetMatrix(local);
            MATRIX_CALL(Pop)(1);
            attachment = local;
        } else {
            attachment = nullptr;
        }
    } else if (mode == 11) {
        if (cycle->mot) {
            Matrix4x4 *const local = &frame;
            PushUnitMatrix();
            TranslateVector(&cycle->xmptResumePos);
            MATRIX_CALL(RotateAroundY_Wrapper)((int16_t)(cycle->desiredPathYaw));
            GetMatrix(local);
            MATRIX_CALL(Pop)(1);
            attachment = local;
        } else {
            attachment = nullptr;
        }
    } else {
        attachment = GetTransformForFACE_ForSpecificChara(payload->owner->obj, GetTaggedPayloadBoneId(mode));
    }
    if (attachment) {
        if (command[3] == 1) {
            frame = *attachment;
            TransformMatrixWithEulerAngles(cycle, &frame);
            attachment = &frame;
        }
        MATRIX_CALL(Multiply)(attachment);
    }
    return attachment != nullptr;
}

#if defined(SHENMUE_S1_SHC)
#define TAGGED_OPAQUE_THRESHOLD 0.99f
#define DrawTaggedOpaque(model) MT5_DrawOrdinaryOpaque(model)
#define DrawTaggedTransparent(model, alpha) MT5_DrawOrdinaryTransparent(model, alpha)
#else
#define TAGGED_OPAQUE_THRESHOLD kCycleTaggedPayloadOpaqueThreshold
#define DrawTaggedOpaque(model) MT5_DrawOpaque(model, 1.0f)
#define DrawTaggedTransparent(model, alpha) MT5_DrawTransparent(model, alpha)
#endif

void RenderTaggedPayloads() {
    int32_t index;
    float alpha;
    TaggedPayload *payload;
    MobjEntry *entry = g_SimSetHead;
    MobjCycle *cycle = g_MOBJ_Cycles;
    for (index = 0; index < g_MOBJ_num_entries; ++index, ++cycle) {
        if (cycle->taggedPayloadList)
            AdvanceTaggedPayloadFades(cycle);
    }
    g_CM_obj_list = nullptr;
    for (; entry; entry = entry->nextDormantProgram) {
        cycle = entry->ctx;
        if (cycle->modelState && cycle->mot && cycle->obj && !cycle->mot->updateMode)
            CollectTaggedPayloadDraws(cycle->obj, cycle);
    }

    for (payload = g_CM_obj_list; payload; payload = payload->drawNext) {
        if (payload->fadeState) {
            Matrix4x4_Push(nullptr);
            if (ProcessMatrixTransformState_TaggedPayload_uint32_t(payload, payload->mode)) {
                TranslateVector(&payload->position);
                MATRIX_CALL(RotateAroundZ_Wrapper)(payload->rotation.z);
                MATRIX_CALL(RotateAroundY_Wrapper)(payload->rotation.y);
                MATRIX_CALL(RotateAroundX_Wrapper)(payload->rotation.x);
                alpha = payload->owner->obj->renderOpacity;
                if (payload->fadeState >= 2)
                    alpha *= ((float)(payload->fadeFrame)) / ((float)(kCycleTaggedPayloadFadeFrames));
                if (alpha > TAGGED_OPAQUE_THRESHOLD)
                    DrawTaggedOpaque(payload->model);
                else
                    DrawTaggedTransparent(payload->model, alpha);
            }
            MATRIX_CALL(Pop)(1);
            if (OBJE_ShouldReflectCharacter(payload->owner->obj)) {
                Matrix4x4_Push(nullptr);
                MATRIX_CALL(Multiply)(OBJE_GetReflectionMatrix());
                if (ProcessMatrixTransformState_TaggedPayload_uint32_t(payload, payload->mode)) {
                    TranslateVector(&payload->position);
                    MATRIX_CALL(RotateAroundZ_Wrapper)(payload->rotation.z);
                    MATRIX_CALL(RotateAroundY_Wrapper)(payload->rotation.y);
                    MATRIX_CALL(RotateAroundX_Wrapper)(payload->rotation.x);
                    if (alpha > TAGGED_OPAQUE_THRESHOLD)
                        DrawTaggedOpaque(payload->model);
                    else
                        DrawTaggedTransparent(payload->model, alpha);
                }
                MATRIX_CALL(Pop)(1);
            }
        }
    }
}

#undef TAGGED_OPAQUE_THRESHOLD
#undef DrawTaggedOpaque
#undef DrawTaggedTransparent

#if defined(SHENMUE_S1_SHC)
void TransformMatrixWithEulerAngles(MobjCycle *cycle, Matrix4x4 *matrix) {
    int16_t heading;
    Vector3 axis;
    Vector3i rotation;
    const Vector3 *const projected = &axis;
    axis.x = matrix->rows[1].x;
    axis.y = 0.0f;
    axis.z = matrix->rows[1].z;
    if (SHEN_FABS(projected->x) < 0.001f && SHEN_FABS(projected->y) < 0.001f &&
        SHEN_FABS(projected->z) < 0.001f)
        return;
    heading = (int16_t)ArcTan2Fixed(axis.x, axis.z);
    Matrix4x4_Push(nullptr);
    LoadMatrix(matrix);
    {
        Vector3i *const euler = &rotation;
        Matrix4x4_ExtractEulerAngles(matrix, euler);
        MATRIX_CALL(RotateAroundX_Wrapper)((int32_t)(0U - (uint32_t)euler->x));
        MATRIX_CALL(RotateAroundY_Wrapper)((int32_t)(0U - (uint32_t)euler->y));
        MATRIX_CALL(RotateAroundZ_Wrapper)((int32_t)(0U - (uint32_t)euler->z));
        MATRIX_CALL(RotateAroundX_Wrapper)(0x4000);
        MATRIX_CALL(RotateAroundY_Wrapper)(-0x4000);
        MATRIX_CALL(RotateAroundX_Wrapper)(-heading);
    }
    Matrix4x4_GetRotationMatrix(matrix);
    MATRIX_CALL(Pop)(1);
}
#endif
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint32_t kCycleAttachmentDistanceBits[5] = {0x3db851eb, 0x3da3d70a, 0x3d8f5c28, 0x3d4ccccc, 0x3dcccccc};
#endif
