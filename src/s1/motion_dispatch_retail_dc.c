#include "shenmue_dc.h"
#include "s1/motion_sequence_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/collision_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/motion_dc.h"
#endif
#include "s1/motion_manager_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
void charaSubmitAnimationMoveRequest(Character *character, const Vector3 *position, int32_t yaw, uint16_t animation, float radius);
#include "s1/task/cycle_man_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/came_dc.h"
#include "s1/player_control_dc.h"

uint32_t g_initializeCubicSequence = 0;
uint32_t g_cubicSequenceDirection = 0;
int16_t g_cubicSequenceYaw = 0;
float g_cubicSequenceDistance = 0.0f;

static const uint32_t kDefaultLocomotionPayload[] = {1374};
static constexpr uint32_t moveRequestBasePoseAnimations[] = {
    594, 602, 762, 595, 596, 597, 600, 598, 599, 600, 600, 600, 601, 594, 601, 656, 814, 815, 832, 1000, 1405, 0};
#pragma inline(MoveRequestBasePoseAnimationId)
static uint32_t MoveRequestBasePoseAnimationId(int32_t basePoseTemplateIndex) {
    if (basePoseTemplateIndex < 0 || basePoseTemplateIndex > 21)
        basePoseTemplateIndex = 0;
    return moveRequestBasePoseAnimations[basePoseTemplateIndex];
}

#if !defined(SHENMUE_S1_SHC)
#pragma inline(MoveRequestLocalPoint)
static Vector3 MoveRequestLocalPoint(const Matrix4x4 *space, const Vector3 *point) {
    Vector3 result;
    const float dx = point->x - space->rows[3].x;
    const float dy = point->y - space->rows[3].y;
    const float dz = point->z - space->rows[3].z;
    result = *point;
    WorldToMatrixLocalPoint(space, &result);
    return result;
}
#endif

static void SetMoveRequestNodeYaw(Character *character, int32_t yaw) {
    CHAR_SetWorldYaw(character, yaw);
}

#pragma inline(SetMoveRequestBlendFrames)
static void SetMoveRequestBlendFrames(MotionInformationWork *motion, int32_t frames) {
    motion->blendFrameCount = ((uint16_t)(frames));
    if (((uint16_t)(frames)) < 5U)
        motion->blendFrameCount = 5;
}

#pragma inline(MoveRequestTranslateXZ)
static void MoveRequestTranslateXZ(const Vector3 *position, float y) {
    MATRIX_CALL(preTranslate)(position->x, y, position->z);
}

static void XMPT_ApplyDoorRootMotionTarget(
    const MotionInformationWork *motion, CharacterMoveRequestWork *work, const Matrix4x4 *space, Vector3 *local);

static void MoveRequestEndTransition(CharacterMoveRequestWork *work, MotionInformationWork *motion) {
    work->state = 11;
    motion->previousEntityEuler.y = motion->extractedYaw;
}

static void MOTI_ApplyMoveRequestRate(MotionInformationWork *motion, CharacterMoveRequestWork *work);

static void charaSubmitMoveRequestLook(Character *character, CharacterMoveRequestWork *work, float distance);

static void MOTI_BeginMoveRequestCubicBlend(Character *character, MotionInformationWork *motion, int32_t yaw, const Vector3 *position, uint32_t animationId, float startFrame);

void MOTM_ClearMovementRequests(Character *character) {
    CharacterMoveRequestWork *request;
    MotionPointWork *point;
    MotionSequenceWork *sequence;
    LookPointWork *look;
    request = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (request && request->state)
        request->state = 0;
    point = ((MotionPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT))));
    if (point && point->state)
        point->state = 0;
    sequence = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT))));
    if (sequence && sequence->state)
        sequence->state = 0;
    look = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (look && look->active) {
        look->active = 0;
        look->moveRequestLook = 0;
    }
}

void ManageStateEndAnimations(Character *character, CharacterMoveRequestWork *work) {
#if MATCHING
    const Vector3 *volatile rootHome;
#endif
    const Vector3 *root;
    MotionInformationWork *motion;
    const uint32_t *payload;
    int16_t targetYaw;
    Vector3 local;
    Matrix4x4 space;
#if defined(SHENMUE_S1_SHC)
    int16_t localYaw;
#else
    int32_t localYaw;
#endif
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!work)
        return;

    payload = work->locomotionPayload;
    targetYaw = ((int16_t)(work->targetYaw));
    if (!*payload)
        payload = kDefaultLocomotionPayload;
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    root = &motion->rootWorldPosition;
#if MATCHING
    rootHome = root;
#endif
    MoveRequestTranslateXZ(root, 0.0f);
    MATRIX_CALL(SetViewMatrixFromEuler)(0, motion->entityEuler.y, 0);

    GetMatrix(&space);
    MATRIX_CALL(Pop)(1);
    local = work->targetPosition;
    WorldToMatrixLocalPoint(&space, &local);
    if (SHEN_FABS(local.x) >= 0.00099999995f || SHEN_FABS(local.z) >= 0.00099999995f)
        localYaw = ((int16_t)(Shenmue_Atan2NegatedFixed(local.x, local.z)));
    else
        localYaw = 0;

    switch (work->state) {
    case 0:
        if (work->mode == 2 || work->mode == 6)
            work->state = 6;
        else if (work->mode == 1 || work->mode == 3 || work->mode == 4)
            work->state = 1;
        else
            work->state = 3;
        return;
    case 1: {
        float distance;
        if (((const MotionNodeRuntime *)(motion->activeNodes))->nodeId == -1 || (motion->motionFlags & 0x10000U) != 0)
            return;
        MOTI_ApplyMoveRequestRate(motion, work);
        distance = CalculatePlanarMagnitude(local.x, local.z);
        if (work->mode == 3) {
            distance = 0.7f;
            work->yawDelta = ((int16_t)(targetYaw - ((uint16_t)(motion->entityEuler.y))));
        } else {
            work->yawDelta = ((int16_t)(localYaw));
            if (distance < 0.7f) {
                work->state = 3;
                return;
            }
        }
        if (SHEN_FABS(((float)(((int16_t)(work->yawDelta))))) > 21845.0f) {
            int32_t clamped;
            charaSubmitMoveRequestLook(character, work, distance);
            clamped = ((int16_t)(work->yawDelta)) < 0 ? -21845 : 21845;
            work->yawDelta = clamped;
            work->currentYaw = ((int16_t)(((uint16_t)(motion->entityEuler.y)) + clamped));
            work->directionBit = (clamped & 0x8000) != 0 ? 1U : 0U;
            motion->blendFrameCount = ((uint16_t)(((int32_t)((SHEN_FMA(SHEN_FABS(((float)(clamped & 0x7fff))), 0.0004866476f, 16.0f)) / work->playbackRate))));
            work->distance = 1.0f;
            work->workPosition.x = motion->rootWorldPosition.x;
            work->workPosition.y = CHAR_GetLocalY(character);
            work->workPosition.z = motion->rootWorldPosition.z;
            MOTI_BeginMoveRequestCubicBlend(
                character, motion, work->currentYaw, &work->workPosition, MoveRequestBasePoseAnimationId(motion->basePoseTemplateIndex), 0.0f);
            work->state = 2;
            return;
        }
        work->state = 3;
        return;
    }
    case 2:
        if (motion->pendingAnimId) {
            MoveRequestEndTransition(work, motion);
            return;
        }
        CHAR_SetWorldPosition(character, &work->workPosition);
        if ((motion->motionFlags & 0x10000U) != 0)
            SetMoveRequestNodeYaw(character, work->currentYaw);
        else
            work->state = 3;
        g_initializeCubicSequence = false;
        return;
    case 3: {
        float step;
        float distance;
        float nodeY;
        int32_t turnYaw;
        if (((const MotionNodeRuntime *)(motion->activeNodes))->nodeId == -1 || (motion->motionFlags & 0x10000U) != 0)
            return;
        MOTI_ApplyMoveRequestRate(motion, work);
        work->yawDelta = ((int16_t)(((uint16_t)(work->targetYaw)) - ((uint16_t)(motion->entityEuler.y))));
        if (work->mode == 5)
            XMPT_ApplyDoorRootMotionTarget(motion, work, &space, &(local));
        distance = CalculatePlanarMagnitude(local.x, local.z);
        if (distance < 0.7f && (work->mode == 0 || work->mode == 4 || work->mode == 5)) {
            Vector3 offset;
            float offsetX;
            int16_t yawDelta;
            int32_t frames;
            float turnFrames;
            Matrix4x4_Push(nullptr);
            UnitCurrentMatrix();
            MATRIX_CALL(SetViewMatrixFromEuler)(0, -work->targetYaw, 0);
            MATRIX_CALL(preTranslate)(motion->rootWorldPosition.x - work->targetPosition.x, 0.0f, motion->rootWorldPosition.z - work->targetPosition.z);

            GetTranslation(&offset);
            offsetX = offset.x;
            MATRIX_CALL(Pop)(1);
            yawDelta = ((int16_t)(work->yawDelta));
            if (yawDelta >= 0)
                work->directionBit = offsetX < 0.0f ? 1U : 0U;
            else
                work->directionBit = offsetX <= 0.0f ? 1U : 0U;

            turnFrames = SHEN_FABS(((float)(yawDelta))) * 3.0517578e-05f * 24.0f;
            if (work->mode == 4) {
                work->distance = 1.0f;
                frames = ((int32_t)(((float)(((int32_t)(SHEN_FMA(24.0f, SHEN_FABS(((float)(yawDelta))) / 32768.0f, (distance / 0.7f) * 16.0f) + 20.0f)))) /
                    work->playbackRate));
            } else {
                work->distance = 0.0f;
                if (work->mode == 5) {
                    frames = ((int32_t)((VECTOR3_MAGNITUDE(local) * 8.0f + 16.0f + SHEN_FABS(((float)(work->yawDelta & 0x7fff))) * 0.00018249285f) /
                        work->playbackRate));
                } else {
                    frames = ((int32_t)(((float)(((int32_t)(SHEN_FMA(24.0f, SHEN_FABS(((float)(yawDelta))) / 32768.0f, (distance / 0.7f) * 16.0f) + 10.0f)))) /
                        work->playbackRate));
                }
            }
            SetMoveRequestBlendFrames(motion, frames);
            work->workPosition = work->targetPosition;
            work->currentYaw = targetYaw;
            MOTI_BeginMoveRequestCubicBlend(character, motion, work->targetYaw, &work->workPosition, ((uint32_t)(work->animationId)), work->startFrame);
            work->state = 8;
            return;
        }

        step = distance >= 0.049999998f ? (distance >= 0.7f ? -0.19999999f : -0.099999995f) : 0.0f;
        nodeY = CHAR_GetLocalY(character);
        turnYaw = localYaw;
        if (work->mode == 3) {
            const int16_t yawDelta = ((int16_t)(targetYaw - ((uint16_t)(motion->entityEuler.y))));
            work->yawDelta = yawDelta;
            turnYaw = yawDelta;
            work->currentYaw = targetYaw;
        } else {
            work->yawDelta = ((int16_t)(localYaw));
            work->currentYaw = ((int16_t)(localYaw)) + ((int16_t)(motion->entityEuler.y));
        }
        charaSubmitMoveRequestLook(character, work, distance);
        Matrix4x4_Push(nullptr);
        LoadMatrix(&space);
        MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(turnYaw)));
        MATRIX_CALL(preTranslate)(0.0f, 0.0f, step);
#if defined(SHENMUE_S1_SHC)
        GetMatrix(&space);
#endif
        GetTranslation(&work->workPosition);
        MATRIX_CALL(Pop)(1);
        work->workPosition.y = nodeY;
        motion->pendingAnimId = *payload;
        motion->forcedFrameTime = 8.0f;
        work->state = 4;
        g_initializeCubicSequence = true;
        SetMoveRequestBlendFrames(motion,
            (int32_t)((float)(int32_t)SHEN_FMA(25.0f, SHEN_FABS((float)(int16_t)work->yawDelta) / 32768.0f, 10.0f) / work->playbackRate));
        SetMoveRequestNodeYaw(character, work->currentYaw);
        CHAR_SetWorldPosition(character, &work->workPosition);
        motion->blendMode = 11;
        work->distance = 0.0f;
        if (((int16_t)(work->yawDelta)) < 0) {
#if defined(SHENMUE_S1_SHC)
            if (!MOTN_HasMirrorRecord(*payload))
#else
            if (!MOTN_FindAnimationExtraRecord(*payload, 19))
#endif
                motion->motionFlags |= 0x80U;
            work->directionBit = 1;
        } else {
#if defined(SHENMUE_S1_SHC)
            if (MOTN_HasMirrorRecord(*payload))
#else
            if (MOTN_FindAnimationExtraRecord(*payload, 19))
#endif
                motion->motionFlags |= 0x80U;
            work->directionBit = 0;
        }
        return;
    }
    case 4:
        if (motion->pendingAnimId) {
            MoveRequestEndTransition(work, motion);
            return;
        }
        CHAR_SetWorldPosition(character, &work->workPosition);
        if ((motion->motionFlags & 0x10000U) != 0) {
            SetMoveRequestNodeYaw(character, work->currentYaw);
        } else if (work->mode == 1 || work->mode == 3) {
            work->state = 11;
        } else {
            work->state = 5;
            charaReleaseMoveRequestLook(character, work);
        }
        g_initializeCubicSequence = false;
        return;
    case 5: {
        int32_t turn;
        int32_t step;
        if (motion->pendingAnimId) {
            MoveRequestEndTransition(work, motion);
            return;
        }
        turn = ((int16_t)(localYaw));
        step = SHEN_FABS(((double)(turn))) <= 2730.0 ? turn : turn / 8;
        work->currentYaw = ((int16_t)(((uint16_t)(motion->entityEuler.y)) + step));
        SetMoveRequestNodeYaw(character, work->currentYaw);
        if (CalculatePlanarMagnitude(local.x, local.z) < 0.29999999f || (local.x >= 0.0f && local.z >= 0.0f))
            work->state = 7;
        return;
    }
    case 6:
        if (((const MotionNodeRuntime *)(motion->activeNodes))->nodeId != -1 && (motion->motionFlags & 0x10000U) == 0) {
            MOTI_ApplyMoveRequestRate(motion, work);
            work->state = 7;
        }
        return;
    case 7: {
        int32_t frames;
        int16_t yawDelta;
        int16_t remainingTurn;
        MotionNodeRuntime *const motionNodes = ((MotionNodeRuntime *)(motion->activeNodes));
        const MotionNodeRuntime *const rightArm = MOTN_FindNode(0x1a, motionNodes);
        const MotionNodeRuntime *const leftHandTarget = MOTN_FindNode(0x21, motionNodes);
        if (rightArm && leftHandTarget)
            work->directionBit = leftHandTarget->effectorPosition.y > rightArm->effectorPosition.y ? 1U : 0U;
        yawDelta = ((int16_t)(((uint16_t)(motion->entityEuler.y)) - targetYaw));
        work->currentYaw = targetYaw;
        work->yawDelta = yawDelta;
        work->workPosition = work->targetPosition;
        if ((work->mode == 4 || work->mode == 6) && SHEN_FABS(((float)(yawDelta))) > 21845.0f) {
            int32_t clamped;
            charaSubmitMoveRequestLook(character, work, 0.0f);
            clamped = yawDelta < 0 ? -21845 : 21845;
            work->yawDelta = clamped;
            work->currentYaw = ((int16_t)(((uint16_t)(motion->entityEuler.y)) - clamped));
        }
        work->distance = 0.0f;
        MOTI_BeginMoveRequestCubicBlend(character, motion, work->currentYaw, &work->workPosition, ((uint32_t)(work->animationId)), work->startFrame);
        work->state = 8;
        remainingTurn = ((int16_t)(motion->extractedYaw - targetYaw));
        frames = (int32_t)((float)(int32_t)SHEN_FMA(20.0f, SHEN_FABS((float)remainingTurn) * (1.0f / 32768.0f), 10.0f) / work->playbackRate);
        motion->blendFrameCount = ((uint16_t)(frames));
        if (motion->currentAnimId == 724 || ((uint16_t)(work->animationId)) == 724)
            motion->blendFrameCount = ((uint16_t)(((uint16_t)(frames)) >> 1U));
        if (motion->blendFrameCount < 5U)
            motion->blendFrameCount = 5;
        return;
    }
    case 8:
        if (motion->pendingAnimId) {
            MoveRequestEndTransition(work, motion);
            return;
        }
        CHAR_SetWorldPosition(character, &work->workPosition);
        if ((motion->motionFlags & 0x10000U) != 0)
            SetMoveRequestNodeYaw(character, work->currentYaw);
        else
            work->state = ((uint16_t)(work->currentYaw)) == ((uint16_t)(targetYaw)) ? 11 : 7;
        g_initializeCubicSequence = false;
        return;
    case 10: {
        int16_t worldYaw;
#if !defined(SHENMUE_S1_SHC)
        CharacterNode *node;
#endif
        if (motion->pendingAnimId) {
            MoveRequestEndTransition(work, motion);
            return;
        }
        if ((motion->motionFlags & 0x10000U) != 0) {
            SetMoveRequestNodeYaw(character, work->currentYaw);
            CHAR_SetWorldPosition(character, &work->workPosition);
            g_initializeCubicSequence = false;
            return;
        }
#if defined(SHENMUE_S1_SHC)
        worldYaw = (int16_t)charaGetWorldYaw(character);
#else
        worldYaw = 0;
        for (node = &character->entity.node; node; node = node->child)
            worldYaw = ((int16_t)(worldYaw + ((uint16_t)(node->rotation.y))));
#endif
        work->targetYaw = worldYaw;
        work->currentYaw = worldYaw;
        work->yawDelta = 0;
        CHAR_GetPosition(character, &work->workPosition);
        motion->blendMode = 11;
        g_initializeCubicSequence = true;
        motion->pendingAnimId = MoveRequestBasePoseAnimationId(motion->basePoseTemplateIndex);
        SetMoveRequestNodeYaw(character, work->currentYaw);
        CHAR_SetWorldPosition(character, &work->workPosition);
        motion->blendFrameCount = 10;
        work->state = 8;
        return;
    }
    case 11:
    default:
        work->state = 0;
        work->startFrame = 0.0f;
        charaReleaseMoveRequestLook(character, work);
        motion->rootAngleFlags &= ~0x800000U;
        motion->playbackRate = work->savedPlaybackRate;
        motion->blendFrameCount = 5;
        motion->blendMode = 1;
        motion->rootTransformBlend = 0.5f;
        g_initializeCubicSequence = false;
        return;
    }
}

static void MOTI_ApplyMoveRequestRate(MotionInformationWork *motion, CharacterMoveRequestWork *work) {
    motion->rootAngleFlags |= 0x800000U;
    if (0.099999995f > work->playbackRate || work->playbackRate > 10.0f)
        work->playbackRate = 1.0f;
    motion->playbackRate = work->playbackRate;
}

static void charaSubmitMoveRequestLook(Character *character, CharacterMoveRequestWork *work, float distance) {
    MotionInformationWork *motion;
    LookPointWork *lookPoint;
    float headY;
    Vector3 target;
#if defined(SHENMUE_S1_SHC)
    if (!character || !work)
        return;
#endif
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    lookPoint = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!lookPoint) {
        lookPoint = ((LookPointWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT), sizeof(LookPointWork), LKPT_Callback)));
#if defined(SHENMUE_S1_SHC)
        lookPoint->moveRequestLook = 0;
        lookPoint->active = 0;
#else
        if (!lookPoint)
            return;
        lookPoint->active = 0;
        lookPoint->moveRequestLook = 0;
#endif
    }
    if (work->mode != 4 && work->mode != 1 && work->mode != 6 && work->mode != 3)
        return;
    if (lookPoint->active || ((motion->rootAngleFlags & 0x200000U) && !(motion->rootAngleFlags & 0x40U) && lookPoint->moveRequestLook != 1))
        return;

#if defined(SHENMUE_S1_SHC)
    if (!motion->worldTargets[2])
        headY = motion->rootOffsetPosition.y;
    else
        headY = motion->worldTargets[2]->y;
#else
    headY = motion->worldTargets[2] ? motion->worldTargets[2]->y : motion->rootOffsetPosition.y;
    target.x = work->targetPosition.x;
    target.y = headY;
    target.z = work->targetPosition.z;
#endif
    if (distance < 0.7f) {
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
        MATRIX_CALL(preTranslate)(work->targetPosition.x, 0.0f, work->targetPosition.z);
        MATRIX_CALL(SetViewMatrixFromEuler)(0, work->targetYaw, 0);
        MATRIX_CALL(preTranslate)(0.0f, headY, -0.5f);
        GetTranslation(&target);
        MATRIX_CALL(Pop)(1);
#if defined(SHENMUE_S1_SHC)
    } else {
        target = work->targetPosition;
        target.y = headY;
#endif
    }
    SetCharaLookAtPosition(character, 15, &target, 0);
    lookPoint->moveRequestLook = 1;
}

void charaReleaseMoveRequestLook(Character *character, SHEN_CONST CharacterMoveRequestWork *work) {
    const MotionInformationWork *motion;
    LookPointWork *look;
    if (!character || !work)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    look = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!look || look->moveRequestLook != 1)
        return;
    if (!(motion->rootAngleFlags & 0x40U))
        SetCharaLookAtPosition(character, -15, nullptr, 0);
    look->moveRequestLook = 0;
}

static void MOTI_BeginMoveRequestCubicBlend(character, motion, yaw, position, animationId, startFrame)
    Character *character;
    MotionInformationWork *motion;
    int32_t yaw;
    const Vector3 *position;
    uint32_t animationId;
    float startFrame;
{
    CHAR_SetWorldYaw(character, (int16_t)yaw);
    CHAR_SetWorldPosition(character, position);
    motion->blendMode = 11;
    motion->pendingAnimId = ((uint16_t)(animationId));
    if (startFrame != 0.0f)
        motion->scriptStartFrame = startFrame;
    else
        motion->forcedFrameTime = ((float)((animationId & 0x7fffffffU) >> 16U));
    if ((animationId & 0x80000000U) != 0)
        motion->motionFlags |= 0x80U;
    else
        motion->motionFlags &= ~0x80U;
    g_initializeCubicSequence = true;
}

static void XMPT_ApplyDoorRootMotionTarget(
    const MotionInformationWork *motion, CharacterMoveRequestWork *work, const Matrix4x4 *space, Vector3 *local) {
    float distance;
    float frameScale;
#if defined(SHENMUE_S1_SHC)
    float approachFrame;
    Vector3 root;
    *local = work->targetPosition;
    local->y = 0.0f;
    WorldToMatrixLocalPoint(space, local);
    distance = Vector3_CalcMagnitude(local);
    frameScale = 10.0f;
    if ((uint16_t)work->animationId == 0x286)
        frameScale = 20.0f;
    if ((uint16_t)work->animationId == 0x277 || (uint16_t)work->animationId == 0x27d)
        frameScale = 20.0f;
    if ((uint16_t)work->animationId == 0x27c)
        frameScale = 20.0f;
    if ((uint16_t)work->animationId == 0x35)
        frameScale = 34.0f;
    if ((uint16_t)work->animationId == 0x33)
        frameScale = 20.0f;
    if ((uint16_t)work->animationId == 0x289)
        frameScale = 34.0f;
    distance *= 1.5f;
    approachFrame = frameScale * distance;
    if (approachFrame > ((work->animationId >> 16) & 0x7fff))
        approachFrame = (float)((work->animationId >> 16) & 0x7fff);
    approachFrame = (float)(int32_t)approachFrame;
    work->startFrame = approachFrame;
    root.x = root.y = root.z = 0.0f;
    if (approachFrame - motion->playbackRate > 0.0f)
        MOTN_ReadRootPositionAtFrame3D((uint16_t)work->animationId, 0, approachFrame - motion->playbackRate, &root);
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    MATRIX_CALL(SetViewMatrixFromEuler)(0, work->targetYaw, 0);
    if (work->animationId & 0x80000000U)
        root.x = -root.x;
    MATRIX_CALL(preTranslate)(root.x, root.y, root.z);
    GetTranslation(&root);
    MATRIX_CALL(Pop)(1);
    work->targetPosition.x += root.x;
    work->targetPosition.z += root.z;
    *local = work->targetPosition;
    local->y = 0.0f;
    WorldToMatrixLocalPoint(space, local);
#else
    float endFrame;
    float approachFrame;
    float sampleFrame;
    Vector3 root;
    Vector3 offset;
    float offsetX;
    float offsetZ;
    Vector3 point;
    point.x = work->targetPosition.x;
    point.y = 0.0f;
    point.z = work->targetPosition.z;
    (*local) = MoveRequestLocalPoint(space, &point);
    distance = VECTOR3_MAGNITUDE((*local));
    frameScale = 10.0f;
    switch (((uint16_t)(work->animationId))) {
    case 0x0286U:
    case 0x0277U:
    case 0x027dU:
    case 0x027cU:
    case 0x0033U:
        frameScale = 20.0f;
        break;
    case 0x0035U:
    case 0x0289U:
        frameScale = 34.0f;
        break;
    default:
        break;
    }
    endFrame = ((float)((work->animationId >> 16) & 0x7fff));
    approachFrame = frameScale * (distance * 1.5f);
    work->startFrame = ((float)(((int32_t)(endFrame < approachFrame ? endFrame : approachFrame))));
    sampleFrame = work->startFrame - motion->playbackRate;
    memset(&(root), 0, sizeof(root));
    if (sampleFrame > 0.0f) {
        MOTN_ReadRootPositionAtFrame3D(((uint16_t)(work->animationId)), 0, sampleFrame, &root);
    }
    PushUnitMatrix();
    MATRIX_CALL(SetViewMatrixFromEuler)(0, work->targetYaw, 0);
    MATRIX_CALL(preTranslate)(work->animationId < 0 ? -root.x : root.x, root.y, root.z);

    GetTranslation(&offset);
    offsetX = offset.x;
    offsetZ = offset.z;
    MATRIX_CALL(Pop)(1);
    work->targetPosition.x += offsetX;
    work->targetPosition.z += offsetZ;
    point.x = work->targetPosition.x;
    point.y = 0.0f;
    point.z = work->targetPosition.z;
    (*local) = MoveRequestLocalPoint(space, &point);
#endif
}

void HandleMapControlTaskStateTransition(Character *character, MotionPointWork *point) {
    Matrix4x4 frame;
    Vector3 position;
    int32_t yaw;
    Vector3 delta;
    MotionInformationWork *motion;
    const Vector3 *source;
    if (!(motion = MOTN_getMOTM(character))) {
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
        return;
    }

    CHAR_GetPosition(character, &position);
    yaw = ((int16_t)(charaGetWorldYaw(character)));
    Matrix4x4_Push(nullptr);
    UnitCurrentMatrix();
    source = &motion->rootWorldPosition;
    MoveRequestTranslateXZ(source, 0.0f);
    MATRIX_CALL(SetViewMatrixFromEuler)(0, yaw, 0);

    GetMatrix(&frame);
    MATRIX_CALL(Pop)(1);
    source = &point->targetPosition;
    delta = *source;
    WorldToMatrixLocalPoint(&frame, &delta);
    switch (point->state) {
    case 0:
        motion->queuedBlendAnimId = 0x352;
        motion->blendMode = 4;
        point->residualPosition.y = 0.0f;
        point->state = 1;
        break;
    case 1: {
        Vector3 root;
        float rate;
        const int32_t integerFrames =
            (int32_t)SHEN_FLOOR(((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(point->animationId))))) / motion->playbackRate);

        MOTN_ReadRootPositionAtFrame_Vector3Ptr(
            ((uint16_t)(point->animationId)), motion->basePoseTemplateIndex, ((float)(integerFrames)) * motion->playbackRate, &root);
        if (SHEN_FABS(delta.x) > SHEN_FABS(delta.z)) {
            motion->remainingTargetMotionCycles = (int32_t)ceil_float(SHEN_FABS(delta.x) / SHEN_FABS(root.x));
            motion->interpolationAmount = 1.0f - SHEN_FABS(delta.x) / SHEN_FABS(root.x) / ceil_float(SHEN_FABS(delta.x) / SHEN_FABS(root.x));
            point->residualPosition.x = 0.0f;
            point->residualPosition.z = delta.z - ((root.z * ((float)(motion->remainingTargetMotionCycles))) * (1.0f - motion->interpolationAmount));
        } else {
            motion->remainingTargetMotionCycles = (int32_t)ceil_float(SHEN_FABS(delta.z) / SHEN_FABS(root.z));
            motion->interpolationAmount = 1.0f - SHEN_FABS(delta.z) / SHEN_FABS(root.z) / ceil_float(SHEN_FABS(delta.z) / SHEN_FABS(root.z));
            point->residualPosition.x = delta.x - ((root.x * ((float)(motion->remainingTargetMotionCycles))) * (1.0f - motion->interpolationAmount));
            point->residualPosition.z = 0.0f;
        }
        point->transitionFrames =
            ((float)(MOTN_GetFrameCountFromAnimId(((uint16_t)(point->animationId))) - motnGetRootMotionEndMarker(((uint16_t)(point->animationId)))));
        rate = SHEN_FMA(motion->interpolationAmount,
            (float)MOTN_GetFrameCountFromAnimId((uint16_t)point->animationId) / (float)MOTN_GetFrameCountFromAnimId(0x352) - 1.0f,
            motion->playbackRate);
        point->transitionFrames = (point->transitionFrames / rate) * ((float)(motion->remainingTargetMotionCycles));
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
#if defined(SHENMUE_S1_SHC)
        MATRIX_CALL(RotateAroundY_Wrapper)(yaw);
        MATRIX_TRANSFORM_POINT(point->residualPosition, point->residualPosition);
#else
        MATRIX_CALL(RotateAroundY_Wrapper)(((uint16_t)(yaw)));
        Matrix4x4_Transform(&point->residualPosition, &point->residualPosition);
#endif
        MATRIX_CALL(Pop)(1);
        point->state = 2;
        break;
    }
    case 2:
        if (motion->motionFlags & 2U)
            motion->remainingTargetMotionCycles = ((int32_t)(((uint32_t)(motion->remainingTargetMotionCycles)) - 1U));
        position.x += point->residualPosition.x / point->transitionFrames;
        position.z += point->residualPosition.z / point->transitionFrames;
        CHAR_SetWorldPosition(character, &position);
        if (!motion->remainingTargetMotionCycles) {
            point->state = 0;
            motion->interpolationAmount = 0.0f;
            motion->blendMode = 1;
        }
        break;
    }
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(MoveRequestTranslateSequenceRoot)
static void MoveRequestTranslateSequenceRoot(const Vector3 *position, const Vector3 *root) {
    const float x = root->x;
    const float z = root->z;
    MATRIX_CALL(preTranslate)(x, position->y, z);
}
#endif

void SetupAnimationSequence(Character *character, MotionSequenceWork *sequence) {
    MotionInformationWork *motion;
    float minimumRate;
    Vector3 local;
    Vector3 position;
    Matrix4x4 space;
    float startFrame;
    uint16_t blendRequest;
#if !defined(SHENMUE_S1_SHC)
    const Vector3 *root;
#if MATCHING
    const Vector3 *volatile rootHome;
#endif
#endif
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    switch (sequence->state) {
    case 0:
        sequence->state = 3;
        return;
    case 3:
        if (((const MotionNodeRuntime *)(motion->activeNodes))->nodeId == -1 || (motion->motionFlags & 0x10000U))
            return;
        motion->playbackRate = sequence->playbackRate;
        minimumRate = 0.099999995f;
        if (sequence->playbackRate < minimumRate || sequence->playbackRate > 6.0f)
            sequence->playbackRate = sequence->playbackRate < minimumRate ? minimumRate : 6.0f;

        CHAR_GetPosition(character, &position);
        Matrix4x4_Push(nullptr);
        UnitCurrentMatrix();
#if defined(SHENMUE_S1_SHC)
        MoveRequestTranslateSequenceRoot(&position, &motion->rootWorldPosition);
#else
        root = &motion->rootWorldPosition;
#if MATCHING
        rootHome = root;
#endif
        MoveRequestTranslateXZ(root, position.y);
#endif
        MATRIX_CALL(SetViewMatrixFromEuler)(0, motion->entityEuler.y, 0);

        GetMatrix(&space);
        MATRIX_CALL(Pop)(1);
#if defined(SHENMUE_S1_SHC)
        sequence->yawDelta = (uint16_t)((uint16_t)sequence->targetYaw - (uint16_t)motion->entityEuler.y);
#else
        sequence->yawDelta = ((uint16_t)(sequence->targetYaw - ((uint32_t)(((int16_t)(motion->entityEuler.y))))));
#endif
        local = sequence->targetPosition;
        WorldToMatrixLocalPoint(&space, &local);
        startFrame = 0.0f;
        if (sequence->startFrame > 0.0f)
            startFrame = sequence->startFrame;
        motion->blendMode = 11;
        if (sequence->yawDelta & 0x8000U) {
            if (((int32_t)(0x8000U - (sequence->yawDelta & 0x7fffU))) < 0x2000) {
                if (local.x > 0.0f)
                    sequence->directionBit = 1;
                else
                    sequence->directionBit = 0;
            } else {
                if (local.z < 0.0f)
                    sequence->directionBit = 0;
                else
                    sequence->directionBit = 1;
            }
        } else if (sequence->yawDelta < 0x2000) {
            if (local.x > 0.0f)
                sequence->directionBit = 1;
            else
                sequence->directionBit = 0;
        } else {
            if (local.z < 0.0f)
                sequence->directionBit = 1;
            else
                sequence->directionBit = 0;
        }
        blendRequest = (uint16_t)((sequence->animationFlags >> 16) & 0x7fff);
        if (blendRequest) {
            motion->blendFrameCount = blendRequest > 1 ? blendRequest : 2;
        } else {
            const float dist = VECTOR3_MAGNITUDE(local);
            motion->blendFrameCount =
                (uint16_t)(int32_t)((SHEN_FMA(8.0f, dist, SHEN_FABS((float)(sequence->yawDelta & 0xffff)) * 0.00018249285f) + 20.0f) / sequence->playbackRate);
        }
        CHAR_SetWorldPosition(character, &sequence->targetPosition);
        CHAR_SetWorldYaw(character, sequence->targetYaw);
        g_initializeCubicSequence = 1;
        motion->pendingAnimId = ((uint16_t)(sequence->animationFlags));
        if (0.0f != startFrame)
            motion->scriptStartFrame = startFrame;
        if (sequence->animationFlags & 0x80000000U)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
        sequence->state = 9;
        return;
    case 9:
        if (motion->pendingAnimId) {
            motion->previousEntityEuler.y = motion->extractedYaw;
            motion->blendFrameCount = 5;
            sequence->state = 0;
            sequence->directionBit = 0;
            break;
        }
        CHAR_SetWorldPosition(character, &sequence->targetPosition);
        if (motion->motionFlags & 0x10000U)
            CHAR_SetWorldYaw(character, sequence->targetYaw);
        else
            sequence->state = 11;
        g_initializeCubicSequence = 0;
        return;
    case 11:
    default:
        MOTM_SetActive(character, 1);
        motion->blendFrameCount = 5;
        motion->blendMode = 1;
        sequence->state = 0;
        sequence->directionBit = 0;
        motion->frameStart = 0.0f;
        break;
    }
    motion->rootTransformBlend = 0.5f;
}

#if defined(SHENMUE_S1_SHC)
#include "s1/motion_decode_dc.h"
#include "s1/motion_head_dc.h"
#include "s1/motion_registry_dc.h"
#include "common/matrix_stack_dc.h"
#include "s1/motion_look_point_animation_dc.inc"
#endif

#if SHENMUE_IS_S1
void MOTN_RequestSecondaryMotionStop_Wrapper(MotionInformationPrefix *motion) {
    MOTN_RequestSecondaryMotionStop(motion);
}
#endif

void ManageMotionAnimations(Character *character) {
    MotionSequenceWork *sequence;
    CharacterMoveRequestWork *work;
    g_initializeCubicSequence = 0;
    sequence = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT))));
    if (sequence && sequence->state) {
        SetupAnimationSequence(character, sequence);
        g_cubicSequenceDirection = sequence->directionBit;
        g_cubicSequenceYaw = ((int16_t)(sequence->yawDelta));
        g_cubicSequenceDistance = sequence->distance;
        if (sequence->state)
            g_motnCubicScratch = ((MotionCubicSequenceScratch *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT))));
    }
    work = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if ((!sequence || (sequence && !sequence->state)) && work && work->state) {
        ManageStateEndAnimations(character, work);
        g_cubicSequenceDirection = work->directionBit;
        g_cubicSequenceYaw = ((int16_t)(work->yawDelta));
        g_cubicSequenceDistance = work->distance;
        if (work->state)
            g_motnCubicScratch = ((MotionCubicSequenceScratch *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT))));
    } else {
        MotionPointWork *const point = ((MotionPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT))));
        if (point && point->state)
            HandleMapControlTaskStateTransition(character, point);
    }
}

void CubicScratch_NoOp(Character *unused0, void *unused1) {
}

#if defined(SHENMUE_S1_SHC)
void MotionPoint_NoOp(Character *unused0, void *unused1) {
}
#endif

void MoveRequest_NoOp(Character *unused0, void *unused1) {
}

#if defined(SHENMUE_S1_SHC)
#define MOTION_REQUEST_MAP ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))
#define PROMOTE_MOTION_CHARACTER(map, actor) \
    do { \
        SCEN_PromoteCharacterIndexNode((map)->scenarioTask, (actor)); \
    } while (0)
#endif

void charaSubmitMoveRequest(
    Character *character, const Vector3 *target, int32_t targetYaw, int32_t animationId, const uint32_t *locomotionPayload, float playbackRate, uint32_t mode) {
#if defined(SHENMUE_S1_SHC)
    void *scratch;
#endif
    MotionInformationWork *motion;
    CharacterMoveRequestWork *work = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (!work) {
        work = ((CharacterMoveRequestWork *)(AllocateHeapMemoryMODL(
            character, SHEN_NAME_VALUE(COMPONENT_XMPT), sizeof(CharacterMoveRequestWork), MoveRequest_NoOp)));
        if (!work)
            return;
    }
#if defined(SHENMUE_S1_SHC)
    scratch = GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT));
    if (!scratch)
#else
    if (!GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT)))
#endif
        AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT), 0x168, CubicScratch_NoOp);
#if defined(SHENMUE_S1_SHC)
    if (!(motion = MOTN_getMOTM(character))) {
        PROMOTE_MOTION_CHARACTER(MOTION_REQUEST_MAP, character);
#else
    motion = MOTN_getMOTM(character);
    if (!motion) {
        MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
#endif
        return;
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    if (target) {
        work->targetPosition.x = target->x;
        work->targetPosition.y = MapProbe_UpdateIntersectionStateAtPoint(target);
        work->targetPosition.z = target->z;
    } else {
#if defined(SHENMUE_S1_SHC)
        work->targetPosition.x = motion->rootWorldPosition.x;
        work->targetPosition.y = motion->rootWorldPosition.y;
        work->targetPosition.z = motion->rootWorldPosition.z;
#else
        work->targetPosition = motion->rootWorldPosition;
#endif
    }
    work->targetYaw = targetYaw;
    work->animationId = animationId;
    if (((int32_t)(mode)) < 0 || ((int32_t)(mode)) >= 7)
        return;
    work->state = 0;
    work->mode = mode;
    work->yawDelta = 0;
    work->savedPlaybackRate = motion->playbackRate;
    work->startFrame = 0.0f;
#if defined(SHENMUE_S1_SHC)
    if (playbackRate != -1.0f)
        work->playbackRate = playbackRate;
    else
        work->playbackRate = work->savedPlaybackRate;
#else
    work->playbackRate = playbackRate == -1.0f ? motion->playbackRate : playbackRate;
#endif
    if (locomotionPayload) {
        int32_t i;
        for (i = 0; i < 24; ++i)
            work->locomotionPayload[i] = locomotionPayload[i];
    } else
        work->locomotionPayload[0] = 0;
    charaReleaseMoveRequestLook(character, work);
    ManageStateEndAnimations(character, work);
}

void charaSubmitAnimationMoveRequest(Character *character, const Vector3 *position, int32_t yaw, uint16_t animation, float radius) {
    uint32_t animations[24];
    animations[0] = animation;
    charaSubmitMoveRequest(character, position, yaw, 0, animations, radius, 3);
}

#if !defined(SHENMUE_S1_SHC)
int32_t charaHasMoveRequest(Character *character) {
    const CharacterMoveRequestWork *const work = ((const CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    return work && work->state && !work->mode;
}
#endif

bool charaIsActiveMode(Character *character, int32_t mode) {
    const CharacterMoveRequestWork *const work = ((const CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (!work || !work->state || ((uint32_t)(mode)) != work->mode)
        return 0;
    return 1;
}

#if SHENMUE_IS_S1
bool charaIsActiveModeDefault(Character *character) {
    return charaIsActiveMode(character, 0);
}
#endif

#if !defined(SHENMUE_S1_SHC)
void MotionSequence_NoOp(Character *unused0, void *unused1) {
}
#endif

void charaCancelMoveRequest(Character *character, int32_t keepPosition) {
    CharacterMoveRequestWork *const work = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (!work)
        return;
    if (!keepPosition) {
        work->state = 11;
    } else {
        if (work->state != 4) {
            work->currentYaw = charaGetWorldYaw(character);
            CHAR_GetPosition(character, &work->workPosition);
        }
        work->state = 10;
    }
}

#if !defined(SHENMUE_S1_SHC)
void MotionPoint_NoOp(Character *unused0, void *unused1) {
}
#endif

void WMPT_Request(Character *character, const Vector3 *target, uint32_t animationId, float rate) {
    MotionInformationWork *motion;
    MotionPointWork *point = ((MotionPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT))));
    if (!point)
        point = ((MotionPointWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT), sizeof(MotionPointWork), MotionPoint_NoOp)));
#if defined(SHENMUE_S1_SHC)
    if (!(motion = MOTN_getMOTM(character))) {
        PROMOTE_MOTION_CHARACTER(MOTION_REQUEST_MAP, character);
        return;
#else
    motion = MOTN_getMOTM(character);
    if (!motion) {
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
    } else {
        point->state = 0;
        if (motion->pendingAnimId == animationId) {
            point->animationId = animationId;
            point->targetPosition.x = target->x;
            point->targetPosition.y = target->y;
            point->targetPosition.z = target->z;
            point->originalPlaybackRate = motion->playbackRate;
#if defined(SHENMUE_S1_SHC)
            if (rate != -1.0f)
                point->playbackRate = rate;
            else
                point->playbackRate = point->originalPlaybackRate;
#else
            point->playbackRate = rate != -1.0f ? rate : point->originalPlaybackRate;
#endif
            HandleMapControlTaskStateTransition(character, point);
        }
    }
}

bool WMPT_IsActive(Character *character) {
    bool active = true;
    const MotionPointWork *const point = ((const MotionPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_WMPT))));
    if (!point)
        return false;
    if (!point->state)
        active = false;
    return active;
}

#if defined(SHENMUE_S1_SHC)
void WMPT_NoOp_0(Character *unused0, void *unused1) {
}
#elif SHENMUE_IS_S1
void WMPT_NoOp_0(void) {
}
#endif

void freeTalkConv_SetMoveAndFacingConstraint(Character *character, const Vector3 *target, int32_t yaw, int32_t animationFlags, float startFrame,
    float playbackRate, float distance, int32_t forceAnimation) {
    const CharacterMoveRequestWork *request;
    MotionSequenceWork *sequence;
#if defined(SHENMUE_S1_SHC)
    void *scratch;
#endif
    Vector3 current;
    if (!character)
        return;
    sequence = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT))));
    if (!sequence)
        sequence =
#if defined(SHENMUE_S1_SHC)
            ((MotionSequenceWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT), sizeof(MotionSequenceWork), WMPT_NoOp_0)));
#else
            ((MotionSequenceWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT), sizeof(MotionSequenceWork), MotionSequence_NoOp)));
#endif
    else if (sequence->state)
        return;
    request = ((const CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
    if (request && request->state)
        return;
#if defined(SHENMUE_S1_SHC)
    if (!(scratch = GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT))))
#else
    if (!GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT)))
#endif
        AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_VMPT), 0x168, CubicScratch_NoOp);
    if (!MOTN_getMOTM(character)) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#if defined(SHENMUE_S1_SHC)
        PROMOTE_MOTION_CHARACTER(map, character);
#else
        SCEN_PromoteCharacterIndexNode(map->scenarioTask, character);
#endif
        return;
    }

    CHAR_GetPosition(character, &current);
    current.x -= target->x;
    current.y -= target->y;
    current.z -= target->z;
    if (VECTOR3_MAGNITUDE(current) > 3.0f)
        return;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    sequence->targetPosition.x = target->x;
    sequence->targetPosition.y = MapProbe_UpdateIntersectionStateAtPoint(target);
    sequence->targetPosition.z = target->z;
    sequence->targetYaw = yaw;
    sequence->animationFlags = animationFlags;
    sequence->startFrame = startFrame;
    sequence->distance = distance;
    sequence->directionBit = 0;
    sequence->yawDelta = 0;
    sequence->playbackRate = playbackRate;
    if (forceAnimation)
        sequence->animationFlags = ((int32_t)(((uint32_t)(sequence->animationFlags)) | 0x80000000U));
    SetupAnimationSequence(character, sequence);
}

bool charaHasBlockingTPMRequest(Character *character) {
    const MotionSequenceWork *sequence = ((const MotionSequenceWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_YMPT))));
    const CharacterMoveRequestWork *request = ((const CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_XMPT))));
#if defined(SHENMUE_S1_SHC)
    if (!request) {
        if (sequence && sequence->state)
            return true;
    } else if (!request->state) {
        if (sequence && sequence->state)
            return true;
    } else if (request->state != 5)
        return true;
    return false;
#else
    if (request && request->state)
        return request->state != 5;
    return sequence && sequence->state;
#endif
}

void LKPT_Callback(Character *character, void *payload) {
    MotionInformationWork *motion;
    LookPointWork *const work = ((LookPointWork *)(payload));
    if (!work->active)
        return;
    if (!(motion = MOTN_getMOTM(character))) {
#if defined(SHENMUE_S1_SHC)
        PROMOTE_MOTION_CHARACTER(MOTION_REQUEST_MAP, character);
#else
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
        return;
    }
    if (!(motion->motionFlags & 0x4000U)) {
        work->active = 0;
        return;
    }
    MOTM_SetWorldTarget(character, 6, &work->target);
    motion->motionFlags &= ~0x08000000U;
}

void SetCharaLookAtPosition(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    LookPointWork *work;
    MotionInformationWork *motion;
    if (!(motion = MOTN_getMOTM(character))) {
#if defined(SHENMUE_S1_SHC)
        PROMOTE_MOTION_CHARACTER(MOTION_REQUEST_MAP, character);
#else
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
    } else {
    if (motion->motionControlLock == 1)
        return;
    motion->motionFlags &= ~0x08000000U;
    work = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!work) {
        work = ((LookPointWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT), sizeof(LookPointWork), LKPT_Callback)));
        work->active = 0;
    }
    work->moveRequestLook = 0;
    if (!work->active)
        motion->headLookTimer = 0;
    if (angle >= 0 || (!(motion->rootAngleFlags & 0x40U) && work->active == 1)) {
        int32_t magnitude;
        if (target) {
            work->target.x = target->x;
            work->target.y = target->y;
            work->target.z = target->z;
        } else {
            work->target.x = motion->rootOffsetPosition.x;
            work->target.y = motion->rootOffsetPosition.y;
            work->target.z = motion->rootOffsetPosition.z;
        }
        MOTI_ResetHeadLookTransition(motion);
        MOTM_SetWorldTarget(character, 6, &work->target);
        if (angle >= 0) {
            if (angle >= 0x10000)
                motion->headLookAngleCommand = ((uint16_t)(angle));
            else
                motion->headLookAngleCommand = ((uint16_t)(kHeadLookCommands[angle]));
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 1;
            motion->rootAngleFlags |= 0x200000U;
            MOTI_SetHeadLookMode(motion, mode);
        } else {
            magnitude = ((int32_t)(SHEN_FABS(((float)(angle)))));
            if (angle == -1)
                magnitude = 12;
            if (magnitude >= 0x10000)
                motion->headLookAngleCommand = ((uint16_t)(magnitude));
            else
                motion->headLookAngleCommand = ((uint16_t)(kHeadLookCommands[magnitude]));
            MOTI_NormalizeHeadLookCommand(motion);
            work->active = 0;
            motion->headLookTimer = 0;
            motion->rootAngleFlags |= 0x40U;
        }
    }
    }
}

void SetLookPointDetails(Character *character, int32_t angle, const Vector3 *target, int32_t mode) {
    LookPointWork *work;
    MotionInformationWork *motion;
    if (!(motion = MOTN_getMOTM(character))) {
#if defined(SHENMUE_S1_SHC)
        PROMOTE_MOTION_CHARACTER(MOTION_REQUEST_MAP, character);
#else
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
        return;
    }
    if (motion->motionControlLock == 1)
        return;
    work = ((LookPointWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LKPT))));
    if (!work || !work->active || (motion->rootAngleFlags & 0x40U)) {
        SetCharaLookAtPosition(character, angle, target, mode);
        return;
    }
#if defined(SHENMUE_S1_SHC)
    if (target) {
#else
    if (!target) {
        work->target = motion->rootOffsetPosition;
    } else {
#endif
        if (work->currentCommand == 0x8065)
            motion->headLookAngleCommand = work->savedCommand;
        if (motion->headLookAngleCommand != 0x8065)
            work->savedCommand = motion->headLookAngleCommand;
        work->currentCommand = motion->headLookAngleCommand;
#if defined(SHENMUE_S1_SHC)
        work->target.x = target->x;
        work->target.y = target->y;
        work->target.z = target->z;
    } else {
        work->target.x = motion->rootOffsetPosition.x;
        work->target.y = motion->rootOffsetPosition.y;
        work->target.z = motion->rootOffsetPosition.z;
    }
#else
        work->target = *target;
    }
#endif
    work->moveRequestLook = 0;
}

#if defined(SHENMUE_S1_SHC)
#undef PROMOTE_MOTION_CHARACTER
#undef MOTION_REQUEST_MAP
#endif

#endif
