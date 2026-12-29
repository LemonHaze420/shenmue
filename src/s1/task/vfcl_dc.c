#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vfcl_dc.h"
#include "s1/task/vf_setup_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/matrix_dc.h"
#include <string.h>

#define VFCL_ENUM(type, name) name
#define VFCL_MATRIX(name) Matrix4x4_##name
#define VFCL_REF(value) &(value)

static constexpr SHEN_ARRAY(VFContactVolumeRecord, 10, kVFContactVolumes) = {SHEN_ARRAY_BEGIN{{0.09f, 0.015f, 0.005f}, 0.33f, 0x02, 0, 0x0002},
    {{0.01f, -0.005f, 0.145f}, 0.164f, 0x2f, 0, 0x0004}, {{0.135f, 0.02f, -0.01f}, 0.208f, 0x0f, 0, 0x0008},
    {{0.23f, -0.005f, -0.04f}, 0.201f, 0x10, 0, 0x0010}, {{0.135f, 0.02f, 0.01f}, 0.208f, 0x09, 0, 0x0040}, {{0.23f, -0.005f, 0.04f}, 0.201f, 0x0a, 0, 0x0080},
    {{0.225f, 0.0f, 0.0f}, 0.264f, 0x1f, 0, 0x0400}, {{0.305f, -0.005f, -0.005f}, 0.281f, 0x20, 0, 0x0800}, {{0.225f, 0.0f, 0.0f}, 0.264f, 0x18, 0, 0x2000},
    {{0.305f, -0.005f, 0.005f}, 0.281f, 0x19, 0, 0x4000} SHEN_ARRAY_END};

static constexpr SHEN_ARRAY(VFContactVolumeRecord, 10, kVFContactVolumesMgot) = {SHEN_ARRAY_BEGIN{{0.195f, 0.005f, 0.005f}, 0.477f, 0x02, 0, 0x0002},
    {{0.025f, 0.005f, 0.055f}, 0.187f, 0x2f, 0, 0x0004}, {{0.115f, -0.025f, -0.025f}, 0.216f, 0x0f, 0, 0x0008},
    {{0.12f, -0.005f, -0.01f}, 0.188f, 0x10, 0, 0x0010}, {{0.105f, 0.0f, 0.0f}, 0.148f, 0x12, 0, 0x0020}, {{0.115f, -0.025f, 0.025f}, 0.216f, 0x09, 0, 0x0040},
    {{0.12f, -0.005f, 0.01f}, 0.188f, 0x0a, 0, 0x0080}, {{0.105f, 0.0f, 0.0f}, 0.148f, 0x0c, 0, 0x0100}, {{0.065f, 0.005f, 0.0f}, 0.477f, 0x14, 0, 0x0200},
    {{0.255f, 0.015f, 0.0f}, 0.265f, 0x1f, 0, 0x0400} SHEN_ARRAY_END};

const uint8_t *StageObjectCollisionMask();
void vfSetNearbyFighterXZ(VFEnemySlot *fighter, float x, float z);
void vfclResetContactProfileState(VFActor *actor);

Task *EnqueueVFCL(VFMAData *game) {
    Task *const task = HLib_EnqueueTaskWithParameter(VFCL_Callback, 8, 2, sizeof(VFCLTaskData));
    VFCLTaskData *const work = ((VFCLTaskData *)(HLib_GetTaskDataForTask(task)));
    work->name = SHEN_NAME4('F', 'C', 'O', 'L');
    work->owner = game;
    game->collisionData = work;
    return task;
}

void vfResetActorCombatRuntimeState(VFMAData *game, uint8_t index) {
    uint8_t slot;
    FightingMotionWork *actor = &(*game->actors[index]);
    if (IMGM_GetSelectedModelName(actor->character) == SHEN_NAME4('T', 'O', 'G', 'M'))
        actor->contactVolumeRecords = &kVFContactVolumesMgot[0];
    else
        actor->contactVolumeRecords = &kVFContactVolumes[0];
    Matrix4x4_Push(nullptr);
    GetTransformAndTransformVector3(&((*actor)));
    VFCL_MATRIX(Pop)(1);
    for (slot = 0; slot != 10; ++slot)
        actor->contactProfileMasks[slot] = 0;
    for (slot = 0; slot < 4; ++slot)
        actor->contactShakeHistory[slot] = 0.0f;
    actor->moveCategory = 0;
    actor->contactMetadataFilter = 0;
    actor->connectionMask = 0;
    actor->terrainCollisionLatched = 0;
    actor->collisionHitFlags = 0;
    ((VFCLTaskData *)(game->collisionData))->ringContactFlags[index] = 0;
}

void VFCL_Callback(TaskData *taskData) {
    uint8_t index;
    VFCLParticipantTmp participants[16];
    int32_t count;
    VFCLTaskData *const context = ((VFCLTaskData *)(taskData));
    VFMAData *game;
    Matrix4x4_Push(nullptr);
    game = context->owner;
    index = 0;
    while (index < 6) {
        context->contactDisplacement[index].x = 0.0f;
        context->contactDisplacement[index].y = 0.0f;
        if (game->characters[index]) {
            VFActor *const actor = game->actors[index];
            const int8_t offset = ((int8_t)(index * sizeof(Vector3)));
            uint8_t mask;
            if (actor->moveFlags & 0x10000000U) {
                actor->moveFlags &= ~0x10000000U;
                GetTransformAndTransformVector3(actor);
                memcpy(actor->previousContactProbePositions, actor->contactProbePositions, sizeof(actor->contactProbePositions));
                memcpy(((SHEN_BYTE *)(context->currentContact)) + offset, ((SHEN_BYTE *)(context->previousContact)) + offset, sizeof(Vector3));
            } else {
                memcpy(actor->previousContactProbePositions, actor->contactProbePositions, sizeof(actor->contactProbePositions));
                memcpy(((SHEN_BYTE *)(context->currentContact)) + offset, ((SHEN_BYTE *)(context->previousContact)) + offset, sizeof(Vector3));
                GetTransformAndTransformVector3(actor);
            }
            vfclResetContactProfileState(actor);
            for (mask = 0; mask < 10; ++mask)
                actor->contactProfileMasks[mask] = 0;
            actor->stateFlags = (actor->stateFlags & ~0x20U) | 0x40U;
        }
        ++index;
    }

    count = 0;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *const slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character) {
            if (slot->state == 1) {
                participants[count].type = VFCL_ENUM(VFParticipant, Sub);
                participants[count].index = index;
                participants[count].link = 0;
                participants[count].u.fcmg = &(*slot);
                participants[count].x = slot->position.x;
                participants[count].z = slot->position.z;
                ++count;
            } else if (slot->state == 2) {
                VFActor *const actor = slot->fighter;
                participants[count].type = VFCL_ENUM(VFParticipant, Main);
                participants[count].index = actor->slotIndex;
                participants[count].link = actor->collisionHitFlags ? 1 : 0;
                participants[count].u.actor = actor;
                participants[count].x = actor->u2.collisionCandidatePosition.x;
                participants[count].z = actor->u2.collisionCandidatePosition.z;
                ++count;
            }
        }
    }
    vfBuildContactsAndResolvePushOrHit(context, participants, count, VFCL_ENUM(VFCLPhase, BroadPhase));
    vfBuildContactsAndResolvePushOrHit(context, participants, count, VFCL_ENUM(VFCLPhase, AttackDefense));
    vfclEnforceRingBoundary(context);
    vfclAdjustToGroundOrSlope(context);
    index = 0;
    while (index < 6) {
        context->terrainOverlapFlags[index] = 0;
        if (game->characters[index]) {
            VFActor *const actor = game->actors[index];
            actor->terrainCollisionLatched = 0;
            actor->collisionHitFlags = 0;
            actor->moveFlags &= ~0x8000U;
        }
        ++index;
    }
    vfResolveTerrainColi(context);
    vfUpdateStageObjects(game);
    vfclResolvePairedContactDrift(game);
    vfResolveTerrainColi(context);
    check_radius_intersections();
    barelyUsed(game);
    VFCL_MATRIX(Pop)(1);
}

void GetTransformAndTransformVector3(VFActor *actor) {
    Vector3 offset;
    const Matrix4x4 *transform;
    int32_t index;
    MotionNodeRuntime *const nodes = ((MotionNodeRuntime *)(actor->motion->previousNodes));
    Vector3 *position = actor->contactProbePositions;
    for (index = 0; index < 10; ++index) {
        bool handled = false;
        switch (actor->motion->poseEvaluationSucceeded ? 0 : actor->motion->poseEvaluationStage) {
        case 0:
            transform = MOTN_GetNodeTransform(actor->contactVolumeRecords[index].node, nodes);
            break;
        case 1:
            if (actor->contactVolumeRecords[index].node == 2) {
                transform = MOTN_GetNodeTransform(2, nodes);
            } else {
                handled = true;
                position->x = actor->contactProbePositions[0].x;
                position->y = actor->contactProbePositions[0].y;
                position->z = actor->contactProbePositions[0].z;
            }
            break;
        case 2:
            handled = true;
            MOTN_GetNodePosition(0, ((MotionNodeRuntime *)(actor->motion->previousNodes)), position);
            break;
        }
        if (!handled) {
            LoadMatrix(transform);
            offset.x = actor->contactVolumeRecords[index].offset.x;
            offset.y = actor->contactVolumeRecords[index].offset.y;
            offset.z = actor->contactVolumeRecords[index].offset.z;
            VFCL_MATRIX(TransformPoint)(&offset, position);
        }
        ++position;
    }
    {
        const int8_t slot = ((int8_t)(actor->slotIndex * sizeof(Vector3)));
        VFCLTaskData *const context = ((VFCLTaskData *)(actor->game->collisionData));
        LoadMatrix(MOTN_GetNodeTransform(kVFRootContactVolume.node, nodes));
        offset.x = kVFRootContactVolume.offset.x;
        offset.y = kVFRootContactVolume.offset.y;
        offset.z = kVFRootContactVolume.offset.z;
        VFCL_MATRIX(TransformPoint)(&offset, ((Vector3 *)(((SHEN_BYTE *)(context->previousContact)) + slot)));
    }
}

void vfclResetContactProfileState(VFActor *actor) {
    if (actor->hitStateFlags2 & 0x1000U) {
        actor->u18.contactProfileState = 0;
    } else {
        actor->u18.contactProfileState = 0x9000;
    }
}

void check_radius_intersections() {
    Vector3 offset;
    Vector3 point;
    CollisionQuery query;
    int32_t index;
    const VFContactVolumeRecord *const root = &kVFRootContactVolume;
    offset = root->offset;
    query.mode = CQ_Circle;
    query.shape.circle.radius = root->radius;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (!slot->character)
            continue;
        if (slot->state == 2) {
            const VFCLTaskData *context = ((const VFCLTaskData *)(slot->fighter->game->collisionData));
            const int8_t offset = ((int8_t)(slot->battleIndex * sizeof(Vector3)));
            const Vector3 *contact = ((const Vector3 *)(((const SHEN_BYTE *)(context->previousContact)) + offset));
            query.shape.circle.center.x = contact->x;
            query.shape.circle.center.y = contact->z;
            COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(slot->character));
            if (!COLS_QueryMapShape(&query, StageObjectCollisionMask())) {
                slot->boundsEnd = contact->x;
                slot->axisDirty = contact->z;
                slot->shouldSetPosition = 1;
            }
        } else if (slot->state == 1 && (!slot->wave || slot->wave->contactType != 3)) {
            MotionInformationWork *const motion = ((MotionInformationWork *)(slot->motion));
            LoadMatrix(MOTN_GetNodeTransform(root->node, ((MotionNodeRuntime *)(motion->previousNodes))));
            VFCL_MATRIX(TransformPoint)(VFCL_REF(offset), VFCL_REF(point));
            query.shape.circle.center.x = point.x;
            query.shape.circle.center.y = point.z;
            COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(slot->character));
            if (!COLS_QueryMapShape(&query, StageObjectCollisionMask())) {
                slot->boundsEnd = point.x;
                slot->axisDirty = point.z;
                slot->shouldSetPosition = 1;
            } else if (slot->shouldSetPosition) {
                vfSetNearbyFighterXZ(&((*slot)), slot->boundsEnd - point.x, slot->axisDirty - point.z);
            }
        }
    }
}

#if defined(SHENMUE_S1_SHC)
#include "s1/task/vf_internal_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/vf_actor_sound_dc.inc"

float VF_GetAnimSetImpactScale(uint8_t animSetIndex);

float VF_GetLocalActorAnimScale(const VFActor *actor) {
    uint8_t animSetIndex;
    float scale;
    if (actor->slotIndex != (uint8_t)actor->game->playerSlot)
        scale = 1.0f;
    else {
        if (actor->hitFlags & 0x40000U)
            animSetIndex = actor->fighterIdAlt2;
        else if (actor->fighterRankId != 80)
            animSetIndex = actor->fighterRankId;
        else
            animSetIndex = actor->fighterIdAlt;
        scale = VF_GetAnimSetImpactScale(animSetIndex);
    }
    return scale;
}
#endif

#endif
