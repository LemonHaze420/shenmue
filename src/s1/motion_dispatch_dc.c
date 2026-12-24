#include "s1/motion_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#define MOTD_VECTOR(name) Vector3_##name

#define MOTD_MATRIX(name) Matrix4x4_##name

void MoveRequest_NoOp(Character * unused, void * unused1) {
}

void charaSubmitMoveRequest(Character *character, const Vector3 *target, int32_t targetYaw, uint32_t animationFlags, const uint32_t *motionTable) {
    CharacterMoveRequestWork *work = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, COMPONENT_XMPT)));
    if (!work)
        work = ((CharacterMoveRequestWork *)(AllocateHeapMemoryMODL(character, COMPONENT_XMPT, sizeof(CharacterMoveRequestWork), MoveRequest_NoOp)));
    work->targetPosition = *target;
    work->targetYaw = targetYaw;
    work->animationFlags = animationFlags;
    work->motionTable = motionTable;
    work->state = 0;
    work->residualX = 0.0f;
    work->residualZ = 0.0f;
    ManageStateEndAnimations(
        character, &work->state, &work->targetPosition, work->targetYaw, work->animationFlags, work->motionTable, &work->residualX, &work->residualZ);
}

void MotionSequence_NoOp(Character * unused, void * unused1) {
}

void charaSetupMotionSequence(Character *character, const Vector3 *target, int32_t targetYaw, uint32_t animationFlags) {
    MotionSequenceWork *work = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, COMPONENT_ZMPT)));
    if (!work)
        work = ((MotionSequenceWork *)(AllocateHeapMemoryMODL(character, COMPONENT_ZMPT, sizeof(MotionSequenceWork), MotionSequence_NoOp)));
    work->targetPosition = *target;
    work->targetYaw = targetYaw;
    work->animationFlags = animationFlags;
    work->state = 0;
    SetupAnimationSequence(character, &work->state, &work->targetPosition, work->targetYaw, work->animationFlags, &work->direction, nullptr);
}

bool charaHasMotionSequence(Character *character) {
    const MotionSequenceWork *const work = ((const MotionSequenceWork *)(GetHeapMemoryForMODL(character, COMPONENT_ZMPT)));
    return work && work->state != 0;
}

bool charaHasMoveRequest(Character *character) {
    const CharacterMoveRequestWork *const work = ((const CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, COMPONENT_XMPT)));
    return work && work->state != 0;
}

uint32_t g_cubicSequenceDirection = 0;
int16_t g_cubicSequenceYaw = 0;

void SetupAnimationSequence(
    Character *character, int32_t *state, Vector3 *target, int32_t targetYaw, uint32_t animationFlags, uint32_t *direction, int32_t *yawDelta) {
    if (!character)
        return;
    {
MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    if (!*state) {
        *state = 1;
    } else if (*state == 1) {
        Matrix4x4 space;
        Vector3 local;
        float rate;
        uint16_t animationId;
        float frame;
        float requestedFrames;
        Vector3 rootOffset;
        float sine;
        float frames;
        float distance;
        float scale;
        if (motion->motionFlags & 0x10000U)
            return;
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        MOTD_MATRIX(preTranslate)(motion->currentRootPosition.x, 0.0f, motion->currentRootPosition.z);
        CHAR_RotateHierarchyXYZ(0, motion->rootRotation.y, 0);

        GetMatrix(&space);
        MOTD_MATRIX(Pop)(1);
        *yawDelta = ((int32_t)(((uint32_t)(motion->rootRotation.y)) - targetYaw));
        local = *target;
        WorldToMatrixLocalPoint(&space, &local);
        rate = 10.0f;
        animationId = ((uint16_t)(animationFlags));
        if (animationId == 646 || animationId == 631 || animationId == 637 || animationId == 636 || animationId == 51)
            rate = 20.0f;
        if (animationId == 53 || animationId == 649)
            rate = 34.0f;
        frame = MOTD_VECTOR(CalcMagnitude)(&local) * 1.5f;
        frame = rate * frame;
        requestedFrames = ((float)((animationFlags >> 16U) & 0x7fffU));
        if (frame > requestedFrames)
            frame = requestedFrames;
        {
    rootOffset.x = 0.0f;
    rootOffset.y = 0.0f;
    rootOffset.z = 0.0f;
}
        if (frame - motion->playbackRate > 0.0f)
            MOTN_ReadRootPositionAtFrame_Vector3Ptr(animationId, 0, frame - motion->playbackRate, &rootOffset);
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        CHAR_RotateHierarchyXYZ(0, targetYaw, 0);
        if (animationFlags & 0x80000000U)
            rootOffset.x = -rootOffset.x;
        MOTD_MATRIX(preTranslate)(rootOffset.x, rootOffset.y, rootOffset.z);
        GetTranslation(&rootOffset);
        MOTD_MATRIX(Pop)(1);
        target->x += rootOffset.x;
        target->z += rootOffset.z;
        local = *target;
        WorldToMatrixLocalPoint(&space, &local);
        motion->blendMode = 7;
        Matrix4x4_Push(nullptr);
        njUnitMatrix(nullptr);
        CHAR_RotateHierarchyXYZ(0, ((int32_t)(0U - ((uint32_t)(targetYaw)))), 0);
        MOTD_MATRIX(preTranslate)(motion->currentRootPosition.x - target->x, 0.0f, motion->currentRootPosition.z - target->z);
        GetMatrix(&space);
        MOTD_MATRIX(Pop)(1);
        if (((uint32_t)(*yawDelta)) & 0x8000U) {
            *direction = 1;
            if (space.rows[3].x > 0.0f)
                *direction = 0;
        } else {
            *direction = 0;
            if (space.rows[3].x < 0.0f)
                *direction = 1;
        }
        sine = space.rows[0].z;
        sine = SHEN_FABS(sine);
        frames = sine * 8.0f;
        distance = MOTD_VECTOR(CalcMagnitude)(&local);
        scale = 8.0f;
        frames = scale * distance + frames;
        motion->blendFrameCount = ((uint16_t)(((int32_t)(frames + 16.0f))));
        target->y = CHAR_GetLocalY(character);
        CHAR_SetWorldPosition(character, target);
        CHAR_SetWorldYaw(character, targetYaw);
        motion->pendingAnimationId = animationId;
        if (frame != 0.0f)
            motion->frameAccumulator = frame;
        if (animationFlags & 0x80000000U)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
        *state = 11;
    } else if (*state == 11) {
        if (motion->motionFlags & 0x10000U) {
            target->y = CHAR_GetLocalY(character);
            CHAR_SetWorldPosition(character, target);
            CHAR_SetWorldYaw(character, targetYaw);
        } else {
            *state = 13;
        }
    } else {
        MOTM_SetActive(character, 1);
        motion->blendFrameCount = 5;
        motion->blendMode = 1;
        *state = 0;
        *direction = 0;
    }

}
}

void ManageMotionAnimations(Character *character) {
    CharacterMoveRequestWork *const move = ((CharacterMoveRequestWork *)(GetHeapMemoryForMODL(character, COMPONENT_XMPT)));
    if (move && move->state)
        ManageStateEndAnimations(
            character, &move->state, &move->targetPosition, move->targetYaw, move->animationFlags, move->motionTable, &move->residualX, &move->residualZ);
    {
MotionSequenceWork *const sequence = ((MotionSequenceWork *)(GetHeapMemoryForMODL(character, COMPONENT_ZMPT)));
    if (sequence && sequence->state) {
        SetupAnimationSequence(
            character, &sequence->state, &sequence->targetPosition, sequence->targetYaw, sequence->animationFlags, &sequence->direction, &sequence->yawDelta);
        g_cubicSequenceDirection = sequence->direction;
        g_cubicSequenceYaw = ((int16_t)(sequence->yawDelta));
    }

}
}

void ApplyMoveRequestRootPosition(Character *character, MotionInformationPrefix *motion) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    position.x = motion->currentRootPosition.x;
    position.z = motion->currentRootPosition.z;
    CHAR_SetWorldPosition(character, &position);
}

int16_t SelectMoveRequestTurnAnimation(int16_t yaw, const uint32_t *table, uint32_t *selection) {
    int32_t turn;
    int32_t sign = 1;
    uint32_t mirror = 0;
    if (yaw < 0) {
        yaw = ((int16_t)(-yaw));
        sign = -1;
        mirror = 0x80000000U;
    }

    if (yaw < 0) {
        *selection = 9;
        turn = sign * 0x7fff;
    } else if (yaw < 0x800) {
        *selection = 0;
        turn = 0;
    } else if (yaw < 0x1800 && table[5]) {
        *selection = 5;
        turn = sign * 0x1000;
    } else if (yaw < 0x3000 && table[6]) {
        *selection = 6;
        turn = sign * 0x2000;
    } else if (yaw < 0x5000 && table[7]) {
        *selection = 7;
        turn = sign * 0x4000;
    } else if (yaw <= 0x6fff && table[8]) {
        *selection = 8;
        turn = sign * 0x6000;
    } else {
        *selection = 9;
        turn = sign * 0x7fff;
    }
    *selection |= mirror;
    return ((int16_t)(turn));
}

void SelectMoveRequestStartAnimation(int16_t yaw, const uint32_t * unused, uint32_t *selection) {
    uint32_t mirror = 0;
    if (yaw < 0) {
        yaw = ((int16_t)(-yaw));
        mirror = 0x80000000U;
    }
    if (yaw < 0)
        *selection = 4;
    else if (yaw < 0x1000)
        *selection = 0;
    else if (yaw < 0x3000)
        *selection = 1;
    else if (yaw < 0x5000)
        *selection = 2;
    else if (yaw < 0x7000)
        *selection = 3;
    else
        *selection = 4;
    *selection |= mirror;
}

int32_t PlanMoveRequestStep(MotionInformationPrefix * unused, int16_t yaw, const uint32_t * unused1, uint32_t *selection, float *blend, Vector3 *residual, float distance) {
    int32_t result;
    const float base = 0.099999994f;
    const float maximum = 0.29999998f;
    float xStep = base;
    float zStep = base;
    const float x = -(CalculateFixedSine(((uint16_t)(yaw))) * distance);
    const float z = -(CalculateFixedCosine(((uint16_t)(yaw))) * distance);
    uint32_t mirror = 0;
    if (yaw < 0) {
        yaw = ((int16_t)(-yaw));
        mirror = 0x80000000U;
    }
    result = 0;
    *selection = 18;
    if (!yaw || ((uint16_t)(yaw)) == 0x8000U || yaw == 0x4000) {
        if (!yaw)
            *selection = 17;
        else if (((uint16_t)(yaw)) == 0x8000U)
            *selection = 19;
        if (yaw == 0x4000 || distance > base) {
            *blend = 1.0f - (maximum - distance) / 0.19999999f;
            result = ((int32_t)(*selection)) + 3;
        } else {
            *blend = 0.0f;
        }
    } else {
        const float slope = 3.0f;
        const float wideX = x * slope;
        if (yaw < 0x4000) {
            result = 17;
            if (distance > base) {
                if (x > z + base || x < base - z) {
                    if (x / slope + -base > z || -x / slope + -base > z) {
                        *selection += 3;
                        xStep = maximum;
                    }
                }
                if (-wideX + -maximum > z || wideX + -maximum > z) {
                    zStep = maximum;
                    result = 20;
                }
            }
            *blend = 1.0f - ((float)(yaw)) / 16384.0f;
        } else {
            result = 19;
            if (distance > base) {
                if (x > base - z || z + -base > x) {
                    if (z > -x / slope + base || z > x / slope + base) {
                        *selection += 3;
                        xStep = maximum;
                    }
                }
                if (z > -wideX + maximum || z > wideX + maximum) {
                    zStep = maximum;
                    result = 22;
                }
            }
            *blend = 1.0f - ((float)(((int32_t)(yaw)) - 0x4000)) / 16384.0f;
        }
        if (x < 0.0f)
            xStep = -xStep;
        if (z < 0.0f)
            zStep = -zStep;
        residual->x = x - (1.0f - *blend) * xStep;
        residual->z = z - *blend * zStep;
    }
    *selection |= mirror;
    return result;
}

void ScaleMoveRequestStep(MotionInformationPrefix *motion, Vector3 *step, uint32_t animation) {
    float count;
    const int32_t currentFrames = MOTN_GetFrameCountFromAnimId(((int16_t)(animation)));
    const int32_t blendFrames = MOTN_GetFrameCountFromAnimId(((int16_t)(motion->queuedBlendAnimationId)));
    const float blend = motion->interpolationAmount;
    float frames = ((float)(blendFrames)) * blend;
    const float remainder = -blend + 1.0f;
    const float current = ((float)(currentFrames));
    frames = __builtin_fmaf(remainder, current, frames);
    count = ((float)(((int32_t)(frames))));
    step->x /= count;
    step->z /= count;
}

void ApplyMoveRequestStep(Character *character, const Vector3 *step) {
    Vector3 position;
    CHAR_GetLocalPosition(character, &position);
    position.x += step->x;
    position.z += step->z;
    CHAR_SetWorldPosition(character, &position);
}

void ManageStateEndAnimations(Character *character, int32_t *state, Vector3 *target, int32_t targetYaw, uint32_t animationFlags, const uint32_t *motionTable,
    float *residualX, float *residualZ) {
    bool custom;
    Matrix4x4 space;
    Vector3 local;
    int16_t localYaw;
    float margin;
    int16_t requestedYaw;
    float requestedFrame;
    uint32_t selection;
    MotionInformationPrefix * motion;
    const uint32_t * table;

    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    custom = motionTable != nullptr;
    table = motionTable ? motionTable : kMoveRequestAnimations;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MOTD_MATRIX(preTranslate)(motion->currentRootPosition.x, 0.0f, motion->currentRootPosition.z);
    CHAR_RotateHierarchyXYZ(0, motion->rootRotation.y, 0);

    GetMatrix(&space);
    MOTD_MATRIX(Pop)(1);
    local = *target;
    WorldToMatrixLocalPoint(&space, &local);
    localYaw = ((int16_t)(Shenmue_Atan2Fixed(local.x, local.z)));
    motion->blendFrameCount = 8;
    margin = -0.049999997f;
    requestedYaw = ((int16_t)(targetYaw));
    requestedFrame = ((float)((animationFlags & 0x7fffffffU) >> 16U));

    switch (*state) {
    case 0:
        *state = 1;
        return;
    case 1: {
        float distance;
        if (motion->motionFlags & 0x10000U)
            return;
        motion->blendMode = 1;
        distance = CalculatePlanarMagnitude(local.x, local.z);
        if (distance > 0.29999998f || !table[17]) {
            SelectMoveRequestStartAnimation(localYaw, table, &selection);
            if (selection & 0x80000000U)
                motion->motionFlags |= 0x80U;
            selection &= 0x7fffffffU;
            if (!selection) {
                motion->pendingAnimationId = ((uint16_t)(table[0]));
                motion->startFrame = ((float)(((int32_t)(table[10]))));
                *state = 5;
            } else if (table[selection]) {
                motion->pendingAnimationId = ((uint16_t)(table[selection]));
                *state = 2;
            } else {
                const int16_t turn = SelectMoveRequestTurnAnimation(localYaw, table, &selection);
                motion->pendingTurnYaw = ((int32_t)(localYaw)) - turn;
                if (selection & 0x80000000U)
                    motion->motionFlags |= 0x80U;
                selection &= 0x7fffffffU;
                if (selection) {
                    motion->pendingAnimationId = ((uint16_t)(table[selection]));
                    *state = 3;
                } else {
                    motion->pendingTurnYaw = 0;
                    motion->pendingAnimationId = ((uint16_t)(table[0]));
                    motion->startFrame = ((float)(((int32_t)(table[10]))));
                    *state = 5;
                }
            }
        } else {
            int32_t blendAnimation;
            float blend;
            Vector3 residual;
            blendAnimation = PlanMoveRequestStep(motion, localYaw, table, &selection, &blend, &residual, distance);
            if (blendAnimation) {
                motion->queuedBlendAnimationId = ((uint16_t)(table[blendAnimation]));
                motion->interpolationAmount = blend;
                if (residual.x != 0.0f && residual.z != 0.0f) {
                    Vector3 worldStep;
                    Matrix4x4_Push(nullptr);
                    njUnitMatrix(nullptr);
                    MOTD_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(motion->rootRotation.y)));

                    njCalcVector(nullptr, &residual, &worldStep);
                    MOTD_MATRIX(Pop)(1);
                    ScaleMoveRequestStep(motion, &worldStep, table[selection & 0x3fffffffU]);
                    *residualX = worldStep.x;
                    *residualZ = worldStep.z;
                }
            }
            if (selection & 0x80000000U)
                motion->motionFlags |= 0x80U;
            selection &= 0x7fffffffU;
            *state = 12;
            motion->pendingAnimationId = ((uint16_t)(table[selection]));
        }
        return;
    }
    case 2:
        if (motion->cameraPresetMetric < ((float)(((int32_t)(table[14])))))
            return;
        motion->blendMode = 3;
        CHAR_SetWorldYaw(character, motion->extractedYaw);
        if (motion->motionFlags & 0x20000U)
            motion->motionFlags |= 0x80U;
        motion->pendingAnimationId = ((uint16_t)(table[0]));
        motion->startFrame = ((float)(((int32_t)(table[15]))));
        *state = 5;
        return;
    case 3:
        if (!(motion->motionFlags & 2U))
            return;
        CHAR_SetWorldYaw(character, motion->extractedYaw);
        motion->pendingAnimationId = ((uint16_t)(table[0]));
        motion->startFrame = ((float)(((int32_t)(table[10]))));
        motion->trackedNodeIndex = 6;
        *state = 4;
        return;
    case 4: {
        if (motion->cameraPresetMetric < ((float)(((int32_t)(table[16]))))) {
            Vector3 point;
            if (!custom) {
                motion->trackedNodeIndex = 7;
                point = MOTN_FindNode(26, motion->cachedNodes)->effectorPosition;
            } else {
                motion->trackedNodeIndex = 6;
                point = MOTN_FindNode(33, motion->cachedNodes)->effectorPosition;
            }
            WorldToMatrixLocalPoint(&space, &point);
            if (!(local.z > point.z + margin))
                return;
        }
        ApplyMoveRequestRootPosition(character, motion);
        *state = 5;
        return;
    }
    case 5: {
        Vector3 first;
        Vector3 second;
        float frames;
        int16_t delta;
        int16_t turn;
        CHAR_SetWorldYaw(character, ((int16_t)(motion->rootRotation.y)) + ((int32_t)(localYaw)) / 8);
        first = MOTN_FindNode(26, motion->cachedNodes)->effectorPosition;
        second = MOTN_FindNode(33, motion->cachedNodes)->effectorPosition;
        WorldToMatrixLocalPoint(&space, &first);
        WorldToMatrixLocalPoint(&space, &second);
        if (local.z > first.z + margin) {
            motion->trackedNodeIndex = 6;
            *state = 6;
        } else if (local.z > second.z + margin) {
            motion->trackedNodeIndex = 7;
            *state = 7;
        } else {
            return;
        }
        motion->blendMode = 6;

        if (!(motion->cameraPresetMetric > ((float)(((int32_t)(table[10])))))) {
            frames = ((float)(((int32_t)(table[10])))) - motion->cameraPresetMetric;
        } else if (!(motion->cameraPresetMetric > ((float)(((int32_t)(table[11])))))) {
            motion->blendMode = 1;
            frames = 12.0f;
        } else if (!(motion->cameraPresetMetric > ((float)(((int32_t)(table[12])))))) {
            frames = ((float)(((int32_t)(table[12])))) - motion->cameraPresetMetric;
        } else if (!(motion->cameraPresetMetric > ((float)(((int32_t)(table[13])))))) {
            motion->blendMode = 1;
            frames = 12.0f;
        } else {
            frames = motion->primaryEndFrame - motion->cameraPresetMetric + ((float)(((int32_t)(table[10]))));
        }
        motion->blendFrameCount = ((uint16_t)(((int32_t)(frames))));
        if (motion->blendFrameCount < 2U)
            motion->blendFrameCount = 2;
        delta = ((int16_t)(requestedYaw - ((int16_t)(motion->rootRotation.y))));
        turn = SelectMoveRequestTurnAnimation(delta, table, &selection);
        motion->pendingTurnYaw = ((int32_t)(delta)) - turn;
        if (selection & 0x80000000U)
            motion->motionFlags |= 0x80U;
        selection &= 0x7fffffffU;
        if (!selection)
            goto beginRequestedMotion;
        motion->pendingAnimationId = ((uint16_t)(table[selection]));
        return;
    }
    case 6:
    case 7:
        if (motion->motionFlags & 0x10000U) {
            motion->trackedNodeIndex = *state;
        } else {
            ApplyMoveRequestRootPosition(character, motion);
            *state = 10;
        }
        return;
    case 8:
        if (!(motion->motionFlags & 0x10000U)) {
            *state = 10;
            return;
        }
        CHAR_SetWorldPosition(character, target);
        return;
    case 9:
    case 11:
        if (!(motion->motionFlags & 0x10000U)) {
            *state = 13;
            return;
        }
        CHAR_SetWorldPosition(character, target);
        return;
    case 10:
        CHAR_SetWorldYaw(character, targetYaw);
        CHAR_SetWorldPosition(character, target);
        motion->pendingAnimationId = ((uint16_t)(animationFlags));
        motion->frameAccumulator = requestedFrame;
        if (animationFlags & 0x80000000U)
            motion->motionFlags |= 0x80U;
        else
            motion->motionFlags &= ~0x80U;
        motion->blendMode = 6;
        motion->blendFrameCount = ((uint16_t)(((int32_t)(motion->primaryEndFrame - motion->cameraPresetMetric))));
        *state = 11;
        return;
    case 12: {
        int16_t delta;
        int16_t turn;
        if (!(motion->motionFlags & 2U)) {
            Vector3 step;
            step.x = *residualX;
            step.z = *residualZ;
            if (step.x != 0.0f && step.z != 0.0f)
                ApplyMoveRequestStep(character, &step);
            return;
        }
        motion->interpolationAmount = 0.0f;
        delta = ((int16_t)(requestedYaw - ((int16_t)(motion->rootRotation.y))));
        turn = SelectMoveRequestTurnAnimation(delta, table, &selection);
        motion->pendingTurnYaw = ((int32_t)(delta)) - turn;
        if (selection & 0x80000000U)
            motion->motionFlags |= 0x80U;
        selection &= 0x7fffffffU;
        if (!selection)
            goto beginRequestedMotion;
        motion->blendMode = 1;
        motion->pendingAnimationId = ((uint16_t)(table[selection]));
        *state = 8;
        return;
    }
    default:
        motion->blendFrameCount = 5;
        motion->blendMode = 1;
        *state = 0;
        return;
    }
beginRequestedMotion:
    motion->pendingTurnYaw = 0;
    motion->trackedNodeIndex = 10;
    CHAR_SetWorldPosition(character, target);
    motion->pendingAnimationId = ((uint16_t)(animationFlags));
    motion->frameAccumulator = requestedFrame;
    if (animationFlags & 0x80000000U)
        motion->motionFlags |= 0x80U;
    else
        motion->motionFlags &= ~0x80U;
    motion->blendMode = 6;
    *state = 9;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint32_t kMoveRequestAnimations[23] = {
    1374, 603, 604, 605, 606, 1070, 1068, 1043, 1069, 1071, 8, 17, 26, 35, 14, 19, 16, 1200, 1201, 1199, 1313, 1314, 1312};
#endif
