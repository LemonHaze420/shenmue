#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#include "s1/render_callbacks_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/task/time_dc.h"
#include "s1/input_dc.h"
#include "s1/initialization_dc.h"
#include "s1/game_display_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_retail_dc.h"

#define UMBRELLA_MATRIX(name) Matrix4x4_##name
#define UMBRELLA_REF(value) &(value)

void *g_rainStateModels[4] = SHEN_ZERO;

bool MOTI_GetBlendedEffectorPosition(const MotionInformationWork *motion, int32_t nodeId, Vector3 *position) {
    float amount;
    float inverse;
    const MotionNodeRuntime *active;
    const MotionNodeRuntime *blend;
    bool result = false;
    if (!motion->interpolationMode) {
        active = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
        if (active) {
            position->x = active->effectorPosition.x;
            position->y = active->effectorPosition.y;
            position->z = active->effectorPosition.z;
            result = true;
        }
    } else {
        if (motion->interpolationMode == 4) {
            active = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
            blend = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->transitionNodes)));
        } else {
            active = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
            blend = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->blendTargetNodes)));
        }
        if (active && blend) {
            amount = blend->interpolationAmount;
            inverse = 1.0f - amount;
            position->x = SHEN_FMA(amount, active->effectorPosition.x, blend->effectorPosition.x * inverse);
            position->y = SHEN_FMA(amount, active->effectorPosition.y, blend->effectorPosition.y * inverse);
            position->z = SHEN_FMA(amount, active->effectorPosition.z, blend->effectorPosition.z * inverse);
            result = true;
        }
    }
    return result;
}

void DrawUmbrellas(MobjEntry *entry) {
    for (; entry; entry = entry->nextDormantProgram) {
        if (entry->ctx->motnSteeringActive) {
            if (entry->ctx->mot && entry->ctx->obj) {
                if (!entry->ctx->mot->updateMode)
                    cyclDrawUmbrella(entry->ctx);
                if (mhndGetPoseStatus(entry->ctx->obj, 0) != kUmbrellaHandPose)
                    mhndApplyCharaHandPose(entry->ctx->obj, 0, kUmbrellaHandPose, 0);
            } else {
                entry->ctx->motnSteeringActive = 0;
            }
        }
    }
}

float Vector3_Magnitude(const Vector3 *value);

void cyclUmbrellaHandCallback(MotionInformationWork *motion, void *user) {
    Vector3 hand;
    float x;
    float y;
    float z;
    int16_t halfTurn;
    float depth;
    Vector3 pivot;
    Vector3 reach;
    Vector3 delta;
    float epsilon;
    Vector3 origin;
    Vector3 target;
    MobjCycle *cycle;
    Character *character;
    const MotionNodeRuntime *root;
    if (!motion)
        return;
    cycle = ((MobjCycle *)(motion->mobjCallbackUser));
    character = cycle->obj;
    if (!character)
        return;

    mtwkGetCharaBonePosition(character, 17, &hand);
    root = MOTN_FindNode(0, ((MotionNodeRuntime *)(motion->secondaryNodes)));
    if (!root)
        return;
    x = hand.x - root->effectorPosition.x;
    y = hand.y - root->effectorPosition.y;
    z = hand.z - root->effectorPosition.z;
    halfTurn = ((int16_t)(((int32_t)(((float)(motion->currentTurnAngle)) * 0.5f))));
    depth = cos_fixed16(halfTurn) * z - sin_fixed16(halfTurn) * x;

    if (cycle->animHandleActive) {
        x += 0.049999998f;
        if (!MOTI_GetBlendedEffectorPosition(motion, 0, &(pivot)) || !MOTI_GetBlendedEffectorPosition(motion, 3, &(reach)))
            return;
    } else {
        MOTM_GetLocalNodePosition(character, 0, &pivot);
        MOTM_GetLocalNodePosition(character, 4, &reach);
    }
    delta.x = reach.x - pivot.x;
    delta.y = reach.y - pivot.y;
    delta.z = reach.z - pivot.z;
    epsilon = 0.00099999994f;
    if (!(SHEN_FABS(delta.x) < epsilon && SHEN_FABS(delta.y) < epsilon && SHEN_FABS(delta.z) < epsilon)) {
        float distance;
        float lift;
        depth -= SHEN_SQRT(SHEN_FMA(delta.z, delta.z, delta.x * delta.x));
        distance = Vector3_CalcMagnitude(&delta);
        lift = (distance - reach.y) + pivot.y;
        y -= lift * 0.79999996f;
        x = SHEN_FMA(0.19999999f, lift, x);
    }

    if (!MOTI_GetBlendedEffectorPosition(motion, 0, &(origin)))
        return;
    Matrix4x4_Push(nullptr);
    TranslateVector(&origin);
    UMBRELLA_MATRIX(RotateAroundY_Wrapper)(((uint16_t)(motion->spineYaw)));
    target.x = x;
    target.y = y;
    target.z = depth;
    UMBRELLA_MATRIX(TransformPoint)(UMBRELLA_REF(target), UMBRELLA_REF(target));
    UMBRELLA_MATRIX(Pop)(1);
    MOTM_SetWorldTarget(character, 17, &target);
}

void cyclDrawUmbrella(MobjCycle *cycle) {
    int32_t modelIndex;
    int32_t variants;
    float width;
    Vector3 end;
    Vector3 start;
    float span;
    uint32_t name;
    float opacity;
    Character *character;
    uint16_t tilt;
    character = cycle->obj;
    if (!cycle->moveConfig)
        return;
    variants = 2;
    if (((int32_t)(cycle->moveConfig->cycleClassCode)) >= variants)
        return;
    modelIndex = cycle->humansIdx % variants;
    if (cycle->moveConfig->cycleClassCode == 1)
        modelIndex += variants;
    width = ((int32_t)(cycle->moveConfig->configWord2C)) < 15 ? 0.85f : 0.95f;
    mtwkGetCharaBonePosition(character, 16, &start);
    mtwkGetCharaBonePosition(character, 17, &end);
    start.x = start.x - end.x;
    start.y = start.y - end.y;
    start.z = start.z - end.z;
    span = Vector3_Magnitude(&start);

    mtwkGetCharaBonePosition(character, 18, &end);
    Matrix4x4_Push(nullptr);
    UMBRELLA_MATRIX(preTranslate)(end.x, end.y, end.z);
    UMBRELLA_MATRIX(RotateAroundY_Wrapper)(cycle->mot->spineYaw);
    if (cycle->motnSteeringActive == 2) {
        UMBRELLA_MATRIX(RotateAroundX_Wrapper)(((uint16_t)(((int32_t)((((float)(cycle->mot->secondaryBlendCountdown)) / 30.0f) * 16384.0f)) - 0x4000)));
    }
    if (cycle->animHandleActive)
        UMBRELLA_MATRIX(preTranslate)(-(span * 0.14999999f), 0.0f, -(span * 0.39999998f));
    else
        UMBRELLA_MATRIX(preTranslate)(-(span * 0.19999999f), 0.0f, -(span * 0.29999999f));
    name = SHEN_NAME_VALUE(cycle->moveConfig->obj_id);
    if (name == SHEN_NAME4('R', 'K', 'K', 'I') || name == SHEN_NAME4('R', 'I', 'N', 'S')) {
        const uint16_t turn = cycle->mot->lookAtFlags;
        if (((int16_t)(turn)) > 3000)
            span = 1.0f;
        else if (((int16_t)(turn)) < 0)
            span = 0.0f;
        else
            span = ((float)(((int16_t)(turn)))) / 3000.0f;
        UMBRELLA_MATRIX(RotateAroundZ_Wrapper)(910);
        tilt = ((uint16_t)(((int32_t)(((35.0f - span * 15.0f) * 8192.0f) / 45.0f))));
    } else {
        UMBRELLA_MATRIX(RotateAroundZ_Wrapper)(910);
        tilt = 3640;
    }
    UMBRELLA_MATRIX(RotateAroundX_Wrapper)(tilt);
    UMBRELLA_MATRIX(preTranslate)(0.0f, 0.049999998f, 0.0f);
    UMBRELLA_MATRIX(Scale)(width, 1.0f, width);
    opacity = character->renderOpacity;
    if (cycle->motnSteeringActive == 2 && ((float)(cycle->mot->secondaryBlendCountdown)) < 23.999999f) {
        opacity *= (((float)(cycle->mot->secondaryBlendCountdown)) + -8.9999991f) / 15.0f;
        if (0.01f > opacity)
            opacity = 0.0f;
    }
    if (opacity > 0.98999995f)
        MT5_DrawOpaque(g_rainStateModels[modelIndex], opacity);
    else
        MT5_DrawTransparent(g_rainStateModels[modelIndex], opacity);
    UMBRELLA_MATRIX(Pop)(1);
}

void cyclUmbrellaReleaseCallback(MotionInformationWork *motion, void *user) {
    MobjCycle *cycle;
    SHEN_CONSTEXPR const int32_t nodeIds[3] = {7, 8, 12};
    uint32_t nodeIndex;
    if (!motion)
        return;
    cycle = ((MobjCycle *)(motion->mobjCallbackUser));
    if (!cycle)
        return;
    if (cycle->animHandleActive) {
        MOTM_SetWorldTarget(cycle->obj, 11, &cycle->u3.u1.umbrellaReleaseAnkle);
        for (nodeIndex = 0; nodeIndex < 3; ++nodeIndex) {
            const int32_t nodeId = nodeIds[nodeIndex];
            MotionNodeRuntime *const source = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(cycle->mot->secondaryNodes)));
            MotionNodeRuntime *const target = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(cycle->mot->activeNodes)));
            if (source && target)
                target->bindEuler = source->bindEuler;
        }
    }
    if (cycle->mot->secondaryBlendCountdown < 2) {
        cycle->motnSteeringActive = 0;
        if (cycle->mot->mobjCallback == ((void *)(cyclUmbrellaReleaseCallback))) {
            cycle->mot->mobjCallback = nullptr;
            cycle->mot->mobjCallbackUser = nullptr;
        }
    }
}



void BeginUmbrellaRelease(MobjCycle *cycle) {
    float previous;
    Vector3 ankle;
    if (cycle->motnSteeringActive == 1 && cycle->moveConfig && ((int32_t)(cycle->moveConfig->cycleClassCode)) < 2) {
        if (cycle->mot) {
            previous = cycle->mot->secondaryBlendFrames;
            cycle->mot->secondaryBlendFrames = 30;
            MOTN_RequestSecondaryMotionStop(cycle->mot);
            cycle->mot->secondaryBlendFrames = previous;
            if (cycle->mot->mobjCallback == ((void *)(cyclUmbrellaHandCallback))) {
                cycle->motnSteeringActive = 2;
                cycle->mot->mobjCallback = ((void *)(cyclUmbrellaReleaseCallback));
                if (cycle->currentAnimToken && cycle->obj) {
                    MOTM_GetWorldNodePosition(cycle->obj, 11, &ankle);
                    cycle->u3.u1.umbrellaReleaseAnkle.x = ankle.x;
                    cycle->u3.u1.umbrellaReleaseAnkle.y = ankle.y;
                    cycle->u3.u1.umbrellaReleaseAnkle.z = ankle.z;
                }
            } else {
                cycle->motnSteeringActive = 0;
            }
        } else {
            cycle->motnSteeringActive = 0;
        }
    }
}

void StartDoorFacingHandoff_MobjCycle(MobjCycle *cycle) {
    if (cycle->motnSteeringActive != 1 || !cycle->moveConfig)
        return;
    if (cycle->mot && cycle->obj) {
        cycle->u2.savedTransitionOpcode = ((int16_t)(cycle->currentOpcode));
        cycle->currentOpcode = CycleOpcode_AuxiliaryAnimationTransition;
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
        freeTalkConv_SetMoveAndFacingConstraint(cycle->obj, &cycle->pos, cycle->desiredPathYaw, cycle->activeAnimId, 0, 1.0f, 0, 0);
    } else {
        FreeIfDoorOpeningAnim_MobjCycle(cycle);
    }
}

void UpdateAuxiliaryMotionTransition(MobjCycle *cycle, int32_t active) {
    if (cycle->mot && active) {
        if (((int8_t)(cycle->motnSteeringActive)) == 1) {
            if (!(cycle->mot->motionFlags & 0x10000U)) {
                if (cycle->animHandleActive)
                    MOTI_SetPlaybackRate(cycle->mot, 0);
                BeginUmbrellaRelease(cycle);
            }
            return;
        }
        if (cycle->motnSteeringActive)
            return;
        cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
        if (cycle->animHandleActive) {
            const float previous = cycle->mot->secondaryBlendFrames;
            cycle->mot->secondaryBlendFrames = 0;
            MOTN_TryPlaySecondaryMotion(cycle->mot, ((uint16_t)(cycle->currentAnimToken)), 7, 0, 0);
            cycle->mot->secondaryBlendFrames = previous;
            MOTI_SetPlaybackRate(cycle->mot, 1.0f);
        }
        RecomputeSteeringExtents(cycle);
        return;
    }
    cycle->motnSteeringActive = 0;
    cycle->currentOpcode = ((CycleOpcode)(cycle->u2.savedTransitionOpcode));
    RecomputeSteeringExtents(cycle);
}

#endif
