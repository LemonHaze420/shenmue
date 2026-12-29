#include "shenmue_dc.h"
#include "s1/name_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include "common/float_bits_dc.h"

uint8_t g_vfInactiveByTeam[2] = SHEN_ZERO;
VFAnchor g_vfAnchors[64] = SHEN_ZERO;
uint8_t g_vfAnchorCount = SHEN_ZERO;
Vector3 g_vfBattleCenter = SHEN_ZERO;
uint8_t g_vfUseCenterBias = SHEN_ZERO;

VFMADataPrefix *VFMA_GetWork() {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    return task ? ((VFMADataPrefix *)(HLib_GetTaskDataForTask(task))) : nullptr;
}

bool vfActivateCharacter(Character *character) {
    VFFormationGroup *formation;
    VFEnemySlot *slot;
    VFMADataPrefix *const game = VFMA_GetWork();
    if (!game)
        return false;

    {
        VFFormationGroup *entry;
        for (entry = &g_vfFormationGroups[0]; entry != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++entry) {
            if ((*entry).character == character && !(*entry).state) {
                formation = &(*entry);
                slot = (*entry).slot;
                break;
            }
        }
    }
    if (g_vfActiveByTeam[0] + g_vfActiveByTeam[1] == 4) {
        const uint8_t victim = vfPickOpponentSlotByPriority(game);
        if (victim == 99) {
            vfEnemySlotResetAndRestartCycle(game, slot);
            return false;
        }
        vfEnemySlotResetAndRestartCycle(game, game->groups[victim]);
    }
    slot->shouldSetPosition = 0;
    return game->state == 3 && slot->state != 2 && vfActivateFormation(game, formation);
}

bool vfStageQuadrantsOverlap(int8_t first, int8_t second) {
    bool high;
    VFAreaMask *area;
    uint32_t flags;
    uint32_t mask;
    if (first == -1 || second == -1)
        return false;
    high = second >= 32;
    if (high)
        second = ((int8_t)(second - 32));
    area = &(g_vfAreaMasks[first]);
    flags = high ? area->quadrantMaskHigh : area->quadrantMaskLow;

    if (second < 0)
        mask = (((uint32_t)(second)) & 31U) ? 1U >> ((0U - ((uint32_t)(second))) & 31U) : 0U;
    else
        mask = 1U << (((uint32_t)(second)) & 31U);
    return (flags & mask) != 0;
}

void vfWarpEnemyFormationToAnchor(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    uint8_t quadrant;
    if (game->playerSlot == -1)
        return;
    quadrant = vfStageFindQuadrantForPointXZ(slot->position.x, slot->position.z);
    {
const FightingMotionWorkPrefix *const player = game->actors[game->playerSlot];
    if (!vfStageQuadrantsOverlap(((int8_t)(player->cachedQuadrant)), ((int8_t)(quadrant))))
        return;
    vfUpdateFormationSlotFromNearestAnchor(formation, player->u1.position.x, player->u1.position.z);
    CHAR_SetWorldPosition(formation->character, &formation->spawnPosition);
    slot->position.x = formation->spawnPosition.x;
    slot->position.z = formation->spawnPosition.z;
    CHAR_SetWorldYaw(formation->character,
        ((int16_t)(ArcTan2Fixed(formation->spawnPosition.x - player->u1.position.x, formation->spawnPosition.z - player->u1.position.z))));
    slot->shouldSetPosition = 0;

}
}

void vfUpdateStageObjectFormationIntro(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    Vector3 position;
    Vector3 player;
    int16_t yaw;
    float x;
    float z;
    float distance;
    int16_t targetYaw;
    if (!game->playerCharacter)
        return;

    position.x = slot->position.x;
    position.z = slot->position.z;

    CHAR_GetPosition(game->playerCharacter, &player);
    yaw = ((int16_t)(charaGetWorldYaw(slot->character)));
    x = position.x - player.x;
    z = position.z - player.z;
    distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    targetYaw = ((int16_t)(ArcTan2Fixed(x, z)));
    switch (formation->scriptParameter) {
    case 0:
        if (distance < 10.0f) {
            vfUpdateDefaultReactionAnim(slot, 0x469);
            ++formation->scriptParameter;
        }
        return;
    case 1:
        if (slot->motion->cameraPresetMetric > 7.0f) {
            vfSetStageObjectHit(formation->stageObjectIndex, slot->character);
            slot->motion->previousAnimationId = 0x468;
            formation->scriptParameter = 3;
        }
        return;
    case 2:
        vfSetStageObjectHit(formation->stageObjectIndex, slot->character);
        ++formation->scriptParameter;
        return;
    case 3: {
        int16_t delta;
        slot->motion->motionFlags |= 8U;
        delta = ((int16_t)(targetYaw - yaw));
        if (distance < 8.0f && delta <= 0x200 && delta >= -0x200) {
            vfUpdateDefaultReactionAnim(slot, 0x46a);
            ++formation->scriptParameter;
            return;
        }
        if (delta > 0x200)
            yaw = ((int16_t)(yaw + 0x200));
        else if (delta < -0x200)
            yaw = ((int16_t)(yaw - 0x200));
        break;
    }
    case 4:
        if (slot->motion->cameraPresetMetric > 14.0f) {
            vfThrowStageObject(formation->stageObjectIndex, yaw);
            if (position.y > 0.0f)
                ++formation->scriptParameter;
            else
                formation->scriptParameter = 6;
        }
        return;
    case 5: {
        const int16_t delta = ((int16_t)(formation->spawnYaw - yaw));
        if (delta > 0x200) {
            yaw = ((int16_t)(yaw + 0x200));
        } else if (delta < -0x200) {
            yaw = ((int16_t)(yaw - 0x200));
        } else {
            slot->motion->motionFlags &= ~8U;
            vfUpdateDefaultReactionAnim(slot, 0x28c);
            ++formation->scriptParameter;
            return;
        }
        break;
    }
    case 6:
        slot->motion->motionFlags &= ~8U;
        if (!(slot->motion->primaryEndFrame > slot->motion->cameraPresetMetric)) {
            formation->contactType = 0;
            vfActivateCharacter(slot->character);
        }
        return;
    default:
        return;
    }
    CHAR_SetWorldYaw(slot->character, yaw);
}

void vfUpdateFixedFormationIntro(VFMADataPrefix *game, VFEnemySlot *slot, VFFormationGroup *formation) {
    Vector3 player;
    float x;
    float z;
    float distance;
    if (!game->playerCharacter)
        return;

    CHAR_GetPosition(game->playerCharacter, &player);
    x = slot->position.x - player.x;
    z = slot->position.z - player.z;
    distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    if (!formation->scriptParameter) {
        if (distance < 5.0f || g_vfRemainingByTeam[slot->teamId] < 5) {
            vfUpdateDefaultReactionAnim(slot, ((uint32_t)(formation->contactType)) == 0x2000000U ? 0x8ea : 0x8f3);
            ++formation->scriptParameter;
        }
    } else if (formation->scriptParameter == 1 && !(slot->motion->primaryEndFrame > slot->motion->cameraPresetMetric)) {
        formation->contactType = 0;
        vfActivateCharacter(slot->character);
    }
}

void vfSaveEnemySlotConfig(VFEnemySlot *slot) {
    uint32_t flags;
    MotionInformationPrefix *motion = &(*slot->motion);
    Character *const character = slot->character;
    flags = motion->poseEvaluationStage & 3U;
    motion->poseEvaluationStage = 0;
    if (!(motion->motionFlags & 0x40U))
        motion->motionFlags |= 0x40U;
    else
        flags |= 0x10U;
    if (CHAR_IsComponentActive(character, COMPONENT_CCOW) == 1) {
        CHAR_SetComponentActive(character, COMPONENT_CCOW, 0);
        flags |= 4U;
    }
    if (MOTM_IsActive(character) == 1)
        flags |= 8U;
    else
        MOTM_SetActive(character, 1);
    slot->savedConfigFlags = flags;
    slot->playbackRate = motion->playbackRate;
    motion->playbackRate = 1.0f;
    slot->savedShadowVisible = CHAR_IsShadowVisible(character);
    slot->savedShadowMode = character ? character->shadowMode : -1;
    slot->savedOcclusionBypass = CHAR_IsMapOcclusionBypassed(character);
}

void vfApplyEnemySlotConfigToCharaAndMot(VFEnemySlot *slot) {
    const uint32_t saved = slot->savedConfigFlags;
    MotionInformationPrefix *motion = &(*slot->motion);
    Character *const character = slot->character;
    motion->poseEvaluationStage = ((uint8_t)(saved & 3U));
    if (!(saved & 0x10U))
        motion->motionFlags &= ~0x40U;
    if (saved & 4U)
        CHAR_SetComponentActive(character, COMPONENT_CCOW, 1);
    if (!(saved & 8U))
        MOTM_SetActive(character, 0);
    motion->playbackRate = slot->playbackRate;
    CHAR_SetShadowEnabled(character, slot->savedShadowVisible);
    if (character)
        character->shadowMode = slot->savedShadowMode;
    CHAR_SetWithinVisibleDistance(character, slot->savedOcclusionBypass);
}

bool vfBindEnemySlotToFormationEntry(VFEnemySlot *slot) {
    {
        VFFormationGroup *formation;
        for (formation = &g_vfFormationGroups[0]; formation != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++formation) {
            if ((*formation).character != slot->character || (*formation).state)
                continue;
            slot->motion = MOTN_getMOTM(slot->character);
            CHAR_GetPosition(slot->character, &slot->position);
            slot->accumulatedYaw = ((uint16_t)(charaGetWorldYaw(slot->character)));
            vfSaveEnemySlotConfig(slot);
            slot->motion->motionFlags &= ~8U;
            slot->motion->motionFlags &= ~0x10U;
            slot->wave = &(*formation);
            (*formation).slot = slot;
            return true;
        }
    }
    return false;
}

bool vfTransitionEnemySlotToCooldown(VFMADataPrefix *game, VFEnemySlot *slot) {
    const uint8_t state = slot->state;
    const uint8_t team = slot->teamId;
    MotionInformationPrefix *const motion = slot->motion;
    CHAR_GetPosition(slot->character, &slot->position);
    motion->motionCallback = nullptr;
    switch (state) {
    case 1:
        --g_vfReadyByTeam[team];
        break;
    case 2: {
        uint32_t activeMask;
        bool constrained;
        uint8_t effector;
        uint32_t flags;
        FightingMotionWorkPrefix *const actor = slot->fighter;
        activeMask = 0;
        constrained = false;
        for (effector = 0; effector < 7; ++effector) {
            slot->effectorGroundOffsets[effector] = actor->effectorGroundOffsets[effector];
            slot->effectorOffsetActive[effector] = SHEN_FABS(slot->position.y - slot->effectorGroundOffsets[effector]) > 0.0009999999f ? 1U : 0U;
            if (slot->effectorOffsetActive[effector])
                constrained = true;
            slot->effectorEnemyMasks[effector] = actor->effectorEnemyMasks[effector];
            activeMask |= actor->effectorEnemyMasks[effector];
        }
        slot->contactMask = activeMask;
        if (constrained) {
            motion->motionCallback = vfUpdateContactEffectorHeightConstraints_Callback;
            motion->motionCallbackUser = slot;
        }
        slot->facingAngle = ((int16_t)(actor->facingAngleStep));
        slot->quadrant = actor->cachedQuadrant;
        {
            float *blend;
            for (blend = &slot->effectorHeightBlend[0]; blend != &slot->effectorHeightBlend[0] + sizeof(slot->effectorHeightBlend) / sizeof(slot->effectorHeightBlend[0]); ++blend)
                (*blend) = -10000.0f;
        }
        flags = (actor->u10.cameraStateFlags & 0x800U) ? 1U : 0U;
        if (actor->hitStateFlags & 0x4000000U)
            flags |= actor->hitStateFlags & 0x800U ? 0x20U : 0x10U;
        if (actor->moveFlags & 0x40U)
            flags |= 0x40U;
        if (slot->wave->selectFlags & 0x80U)
            flags |= 0x80U;
        slot->activeMask = flags;
        vfDetachContactSlot(game, slot);
        --g_vfActiveByTeam[team];
        break;
    }
    case 3:
        return false;
    default:
        break;
    }
    slot->state = 3;
    slot->tickFrames = 0;
    slot->wave->state = 2;
    slot->cooldownDelayFrames = ((uint8_t)(g_vfRespawnByTeam[0] + g_vfRespawnByTeam[1]));
    slot->fadeAlpha = 1.0f;
    motion->motionFlags |= 8U;
    motion->previousAnimationId = 0;
    ++g_vfRespawnByTeam[team];
    return true;
}

int32_t vfEnemySlotResetAndRestartCycle(VFMADataPrefix *game, VFEnemySlot *slot) {
    const uint8_t team = slot->teamId;
    switch (slot->state) {
    case 0:
    case 4:
        if (!vfBindEnemySlotToFormationEntry(slot))
            return 0;
        break;
    case 1:
        return 0;
    case 2: {
        if (slot->tickFrames < 32)
            return 0;
        {
FightingMotionWorkPrefix *const actor = slot->fighter;
        CHAR_GetPosition(slot->character, &slot->position);
        slot->accumulatedYaw = ((uint16_t)(charaGetWorldYaw(slot->character)));
        vfSelectDefaultReactionAndGuardAnims(actor);
        vfUpdateDefaultReactionAnim(slot, actor->defaultReactionAnimationId);
        slot->motion->motionCallback = nullptr;
        vfDetachContactSlot(game, slot);
        slot->wave->state = 0;
        --g_vfActiveByTeam[team];
        break;

}
}
    case 3:
        if (!vfRestoreInactiveFormation(game, slot))
            return 0;
        --g_vfRespawnByTeam[team];
        break;
    default:
        break;
    }
    slot->quadrant = vfStageFindQuadrantForPointXZ(slot->position.x, slot->position.z);
    slot->state = 1;
    slot->tickFrames = 0;
    ++g_vfReadyByTeam[team];
    return 1;
}

uint8_t vfStageFindQuadrantForActor(FightingMotionWorkPrefix *actor) {
    return vfStageFindQuadrantForPointXZ(actor->u2.cameraPosition.x, actor->u2.cameraPosition.z);
}

uint8_t vfStageFindQuadrantForPointXZ(float x, float z) {
    uint8_t index;
    for (index = 0; index < 64; ++index) {
        uint8_t count;
        uint8_t edge;
        float intersections[2];
        bool outside;
        const VFAreaMask *area = &(g_vfAreaMasks[index]);
        if (area->active != 1)
            continue;
        if (!area->shapeMode) {
            float x0 = area->vertices[0].x;
            float x1 = area->vertices[1].x;
            float z0 = area->vertices[0].y;
            float z1 = area->vertices[1].y;
            if (x0 > x1) {
                const float value = x0;
                x0 = x1;
                x1 = value;
            }
            if (z0 > z1) {
                const float value = z0;
                z0 = z1;
                z1 = value;
            }
            if (!(x0 > x) && !(x > x1) && !(z0 > z) && !(z > z1))
                return index;
            continue;
        }
        {
Vector2 edges[4][2];
        count = 0;
        for (edge = 0; edge < 4; ++edge) {
            const Vector2 *start = &(area->vertices[edge]);
            const Vector2 *end = &(area->vertices[(edge + 1U) & 3U]);
            bool select = start->y == z || end->y == z;
            if (!select) {
                bool skip = start->y > z;
                if (z > end->y)
                    skip = !skip;
                select = !skip;
            }
            if (select) {
                edges[count][0] = (*start);
                edges[count][1] = (*end);
                ++count;
            }
        }
        if (count != 2)
            continue;

        { uint8_t edge = 0;
for (; edge < 2; ++edge) {
            const Vector2 *start = &(edges[edge][0]);
            const Vector2 *end = &(edges[edge][1]);
            intersections[edge] = start->x + ((end->x - start->x) * (z - start->y)) / (end->y - start->y);
        }
}
        outside = intersections[0] > x;
        if (x > intersections[1])
            outside = !outside;
        if (!outside)
            return index;

}
}
    return 0xff;
}

void vfDetachContactSlot(VFMADataPrefix *game, VFEnemySlot *slot) {
    if (GetHeapMemoryForMODL(slot->character, COMPONENT_FENE))
        CHAR_SetComponentActive(slot->character, COMPONENT_FENE, 0);
    CHAR_SetComponentActive(slot->character, COMPONENT_FGTM, 0);
    CHAR_SetShadowEnabled(slot->character, 0);
    CHAR_SetWithinVisibleDistance(slot->character, 0);
    slot->fighter = nullptr;
    game->characters[((uint8_t)(slot->slotIndex))] = nullptr;
    slot->slotIndex = 0;
}

bool vfTransitionEnemySlotToInactive(VFMADataPrefix *game, VFEnemySlot *slot) {
    const uint8_t team = slot->teamId;
    switch (slot->state) {
    case 0:
    case 4:
        return false;
    case 1:
        --g_vfReadyByTeam[team];
        break;
    case 2:
        vfDetachContactSlot(game, slot);
        --g_vfActiveByTeam[team];
        break;
    case 3:
        --g_vfRespawnByTeam[team];
        break;
    default:
        break;
    }
    vfApplyEnemySlotConfigToCharaAndMot(slot);
    slot->motion->motionCallback = nullptr;
    slot->motion->previousAnimationId = 0;
    slot->motion->motionFlags &= ~8U;
    slot->motion->motionFlags &= ~0x400U;
    slot->state = 4;
    slot->tickFrames = 0;
    ++g_vfInactiveByTeam[team];
    return true;
}

void vfRestoreFightCharacters(VFMADataPrefix *game) {
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if ((*slot).character && (*slot).state != 4) {
                SetCharacterRenderOpacity((*slot).character, 1.0f);
                vfTransitionEnemySlotToInactive(game, &(*slot));
            }
        }
    }
}

bool vfStageCheckPosNoEnemies(float x, float z) {
    {
        const VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if ((*slot).character && (x - (*slot).position.x) * (x - (*slot).position.x) + (z - (*slot).position.z) * (z - (*slot).position.z) < 4.0f)
                return false;
        }
    }
    return true;
}

void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z) {
    uint8_t index;
    float biasedBest = 999.0f;
    float anchorBest = 999.0f;
    uint8_t biasedIndex = 99;
    uint8_t anchorIndex = 99;
    const uint8_t useCenterBias = g_vfUseCenterBias;
    const float battleRadius = SHEN_SQRT((z - g_vfBattleCenter.z) * (z - g_vfBattleCenter.z) + (x - g_vfBattleCenter.x) * (x - g_vfBattleCenter.x));
    for (index = 0; index < g_vfAnchorCount; ++index) {
        float anchorX;
        float anchorZ;
        float distance;
        float error;
        const VFAnchor *anchor = &(g_vfAnchors[index]);
        if (anchor->enabled != 1 || anchor->excludeFromSelection)
            continue;
        anchorX = anchor->position.x;
        anchorZ = anchor->position.z;
        distance = SHEN_SQRT((z - anchorZ) * (z - anchorZ) + (x - anchorX) * (x - anchorX));
        if (!(distance > 10.0f))
            continue;
        error = SHEN_FABS(distance - 10.0f);
        if (useCenterBias &&
            SHEN_SQRT((anchorX - g_vfBattleCenter.x) * (anchorX - g_vfBattleCenter.x) + (anchorZ - g_vfBattleCenter.z) * (anchorZ - g_vfBattleCenter.z)) >
                battleRadius) {
            if (biasedBest > error && vfStageCheckPosNoEnemies(anchorX, anchorZ)) {
                biasedBest = error;
                biasedIndex = index;
            }
        } else if (anchorBest > error && vfStageCheckPosNoEnemies(anchorX, anchorZ)) {
            anchorBest = error;
            anchorIndex = index;
        }
    }
    if (anchorIndex == 99)
        anchorIndex = biasedIndex;
    if (anchorIndex != 99)
        formation->spawnPosition = g_vfAnchors[anchorIndex].position;
}

void vfUpdateDefaultReactionAnim(VFEnemySlot *slot, uint16_t animation) {
    slot->motion->pendingAnimationId = animation;
    if (slot->fighter) {
        if (slot->fighter->moveFlags & 0x40U)
            slot->motion->motionFlags |= 0x80U;
        else
            slot->motion->motionFlags &= ~0x80U;
    }
    slot->updateFlags |= 1U;
}

bool vfRestoreInactiveFormation(VFMADataPrefix *game, VFEnemySlot *slot) {
    int16_t yaw;
    VFFormationGroup *formation = nullptr;
    {
        VFFormationGroup *candidate;
        for (candidate = &g_vfFormationGroups[0]; candidate != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++candidate) {
            if ((*candidate).character == ((Character *)(-1)) && !(*candidate).state && (*candidate).teamId == slot->teamId) {
                formation = &(*candidate);
                break;
            }
        }
    }
    if (!formation)
        return false;
    slot->motion->motionCallback = nullptr;
    slot->motion->motionFlags &= ~8U;
    slot->motion->motionFlags &= ~0x400U;
    formation->character = slot->character;
    yaw = formation->spawnYaw;
    if (game->playerSlot != -1 && !formation->contactType) {
        Vector3 player;
    player = game->actors[game->playerSlot]->u1.position;
        if (formation->selectFlags & 1U) {
            const float dx = formation->spawnPosition.x - player.x;
            const float dz = formation->spawnPosition.z - player.z;
            if (SHEN_SQRT(dx * dx + dz * dz) < 10.0f)
                vfUpdateFormationSlotFromNearestAnchor(formation, player.x, player.z);
        }
        yaw = ((int16_t)(ArcTan2Fixed(formation->spawnPosition.x - player.x, formation->spawnPosition.z - player.z)));
    }
    CHAR_SetWorldPosition(formation->character, &formation->spawnPosition);
    CHAR_SetWorldYaw(formation->character, yaw);
    vfUpdateDefaultReactionAnim(slot, formation->animationId);
    slot->quadrant = vfStageFindQuadrantForPointXZ(slot->position.x, slot->position.z);
    slot->wave = formation;
    formation->slot = slot;
    slot->shouldSetPosition = 0;
    return true;
}

uint8_t vfPickOpponentSlotByPriority(VFMADataPrefix *game) {
    uint8_t index;
    uint8_t selected = 99;
    uint8_t priority = 0;
    for (index = 0; index < 4; ++index) {
        uint8_t rank;
        FightingMotionWorkPrefix *const actor = game->actors[index];
        if (!game->characters[index] || index == game->playerSlot || game->slotTeamId[index] == game->slotTeamId[game->playerSlot] ||
            game->groups[index]->tickFrames < 32 || (actor->moveFlags & 0x20U) || ((actor->u10.cameraStateFlags | actor->hitStateFlags) & 0xc5010U) ||
            ((actor->motionFlags | actor->hitFlags) & 0x800c00U))
            continue;
        rank = ((uint8_t)(actor->u26.priorityRank));
        if (selected == 99 || rank > priority ||
            (rank == priority && actor->contactPoints[game->playerSlot] > game->actors[selected]->contactPoints[game->playerSlot])) {
            selected = index;
            priority = rank;
        }
    }
    return selected;
}

void vfApplyEnemySlotAxisOffsetDecay(uint8_t releasedSlot) {
    const uint32_t mask = 1U << (releasedSlot & 31U);
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            uint8_t effector;
            if (!(*slot).character || (*slot).state != 3 || !((*slot).contactMask & mask))
                continue;
            for (effector = 0; effector < 7; ++effector) {
                if (!((*slot).effectorEnemyMasks[effector] & mask))
                    continue;
                (*slot).effectorEnemyMasks[effector] &= ~mask;
                (*slot).effectorGroundOffsets[effector] -= 0.12f;
                if (effector == 2) {
                    (*slot).position.y -= 0.12f;
                    CHAR_SetWorldPosition((*slot).character, &(*slot).position);
                }
            }
            (*slot).contactMask &= ~mask;
        }
    }
}

void vfmaRecycleDefeatedEnemySlots(VFMADataPrefix *game) {
    uint8_t index;
    for (index = 0; index < 16; ++index) {
        VFEnemySlot *slot = &(g_vfEnemySlots[index]);
        if (slot->state != 3)
            continue;
        if (slot->cooldownDelayFrames) {
            --slot->cooldownDelayFrames;
            continue;
        }
        SetCharacterRenderOpacity(slot->character, 1.0f);
        CPAM_SetEnabled(slot->character, 1);
        if (slot->activeMask & 0x80U)
            vfEnemySlotResetAndRestartCycle(game, &(*slot));
        else
            vfTransitionEnemySlotToInactive(game, &(*slot));
        vfApplyEnemySlotAxisOffsetDecay(index);
    }
}

void vfUpdateRenderOpacityForAll(VFMADataPrefix *game) {
    if (((uint8_t)(g_vfRespawnByTeam[0] + g_vfRespawnByTeam[1])) != game->maxActiveEnemies)
        return;
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if (!(*slot).character || (*slot).state != 3 || (*slot).cooldownDelayFrames)
                continue;
            CPAM_SetEnabled((*slot).character, 0);
            if (!g_vfRemainingByTeam[(*slot).teamId] || !((*slot).activeMask & 0x80U))
                return;
            (*slot).fadeAlpha -= 0.03f;
            if ((*slot).fadeAlpha > 0.0f)
                SetCharacterRenderOpacity((*slot).character, (*slot).fadeAlpha);
            else
                vfmaRecycleDefeatedEnemySlots(game);
        }
    }
}

void vfUpdateContactEffectorHeightConstraints_Callback(MotionInformationPrefix *motion, void *user) {
    Vector3 position;
    uint8_t effector;
    VFEnemySlot *const slot = ((VFEnemySlot *)(user));

    for (effector = 0; effector < 7; ++effector) {
        float height;
        float offset;
        float top;
        float floor;
        bool changed;
        if (!slot->effectorOffsetActive[effector])
            continue;
        MOTN_GetNodeCachedPosition(kVfContactEffectorNodes[effector], motion->previousNodes, &position);
        height = SHEN_DC_BITS_FLOAT(kVfContactEffectorHeightBits[effector]);
        offset = slot->effectorGroundOffsets[effector];
        top = height + slot->position.y;
        floor = height + offset;
        changed = false;
        if (top > position.y && position.y > floor) {
            changed = true;
            if (slot->effectorHeightBlend[effector] == -10000.0f)
                slot->effectorHeightBlend[effector] = position.y - floor;
            slot->effectorHeightBlend[effector] /= 2.0f;
            position.y = offset + slot->effectorHeightBlend[effector];
        } else {
            slot->effectorHeightBlend[effector] = -10000.0f;
            if (floor > position.y) {
                changed = true;
                position.y = floor;
            }
        }
        if (changed)
            MOTN_SetNodeCachedPosition(kVfContactEffectorNodes[effector], motion->previousNodes, &position);
    }
}

void vfRecycleExcessDefeatedEnemySlots(VFMADataPrefix *game) {
    if (((uint8_t)(g_vfRespawnByTeam[0] + g_vfRespawnByTeam[1])) > game->maxActiveEnemies)
        vfmaRecycleDefeatedEnemySlots(game);
}

void vfActivateBlockedFormations(VFMADataPrefix *game, VFEnemySlot *slot) {
    if (g_vfActiveByTeam[0] + g_vfActiveByTeam[1] == 4)
        return;
    {
        VFFormationGroup *formation;
        for (formation = &g_vfFormationGroups[0]; formation != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++formation) {
            if (!(*formation).state && (*formation).character && (*formation).character != ((Character *)(-1)) && (*formation).slot->state == 1 &&
                (*formation).blockedBy == slot->character && (*formation).teamId == slot->teamId &&
                (g_vfActiveByTeam[(*formation).teamId ^ 1U] || g_vfRemainingByTeam[(*formation).teamId ^ 1U]))
                vfActivateFormation(game, &(*formation));
        }
    }
}

void vfUpdateDefeatAndRecycleSlotsOnDownedActors(VFMADataPrefix *game) {
    uint8_t index;
    for (index = 0; index < 4; ++index) {
        if (!game->characters[index])
            continue;
        {
FightingMotionWorkPrefix *const actor = game->actors[index];
        if (!actor->currentHp && !(actor->moveFlags & 0x20U)) {
            actor->moveFlags |= 0x20U;
            if (actor->triggerMask & 0x100000U)
                vfSetBattleSoundMode(1, 60);
        }
        if (!(actor->moveFlags & 0x20U) || (actor->moveFlags & 4U) || (actor->u10.cameraStateFlags & 0x81010U) || !(actor->u10.cameraStateFlags & 0x10000U) ||
            g_vfBattleSoundParameter)
            continue;
        vfSetBattleSoundMode(0, 0);
        {
VFEnemySlot *const slot = game->groups[index];
        --g_vfRemainingByTeam[slot->teamId];
        vfTransitionEnemySlotToCooldown(game, slot);
        vfRecycleExcessDefeatedEnemySlots(game);
        vfActivateBlockedFormations(game, slot);

}

}
}
}

void vfUpdateReadyFormations(VFMADataPrefix *game) {
    uint8_t index;
    uint8_t alive[2] = {0, 0};
    uint8_t grounded[2] = {0, 0};
    for (index = 0; index < 4; ++index) {
        if (game->characters[index] && !(game->actors[index]->moveFlags & 0x20U)) {
            ++alive[game->slotTeamId[index]];
            if (!(game->actors[index]->motionFlags & 0x800U))
                ++grounded[game->slotTeamId[index]];
        }
    }
    {
        VFFormationGroup *formation;
        for (formation = &g_vfFormationGroups[0]; formation != &g_vfFormationGroups[0] + sizeof(g_vfFormationGroups) / sizeof(g_vfFormationGroups[0]); ++formation) {
            bool force;
            bool activate;
            const uint8_t opposing = (*formation).teamId ^ 1U;
            if ((!g_vfActiveByTeam[opposing] && !g_vfRemainingByTeam[opposing]) || (*formation).state || !(*formation).character ||
                (*formation).character == ((Character *)(-1)) || (*formation).blockedBy || (*formation).slot->state != 1 || (*formation).contactType)
                continue;
            force = false;
            activate = ((*formation).waveFlags & 1U) && ((uint8_t)(alive[0] + alive[1])) < 4;
            if (!activate) {
                Vector3 position;
                float range;
                if ((*formation).waveFlags & 8U)
                    range = 10.0f;
                else if ((*formation).waveFlags & 4U)
                    range = 7.0f;
                else if ((*formation).waveFlags & 2U)
                    range = 5.0f;
                else
                    range = 2.5f;

                CHAR_GetPosition((*formation).character, &position);
                { uint8_t index = 0;
for (; index < 4; ++index) {
                    Vector3 other;
                    float dx;
                    float dz;
                    float distance;
                    if (!game->characters[index] || game->slotTeamId[index] == (*formation).teamId)
                        continue;
                    other = game->actors[index]->u1.position;
                    dx = position.x - other.x;
                    dz = position.z - other.z;
                    distance = SHEN_SQRT(dx * dx + dz * dz);
                    if (distance < range) {
                        activate = true;
                        if (distance < 3.0f)
                            force = true;
                        break;
                    }
                }
}
            }
            if (((*formation).waveFlags & 0x800U) && !grounded[(*formation).teamId])
                activate = true;
            if (!activate)
                continue;
            if (g_vfActiveByTeam[0] + g_vfActiveByTeam[1] == 4) {
                uint8_t replace;
                if (!force)
                    continue;
                replace = vfPickOpponentSlotByPriority(game);
                if (replace == 99)
                    continue;
                vfEnemySlotResetAndRestartCycle(game, game->groups[replace]);
            }
            if (vfActivateFormation(game, &(*formation)))
                ++alive[(*formation).teamId];
        }
    }
    g_vfAliveByTeam[0] = alive[0];
    g_vfAliveByTeam[1] = alive[1];
}

void vfAssignSecondaryTarget(VFMADataPrefix *game, uint8_t index, uint8_t target) {
    FightingMotionWorkPrefix *const actor = game->actors[index];
    actor->u30.secondaryTargetSlot = ((int8_t)(target));
    actor->u32.secondaryTarget = game->actors[target];
    {
Character *const previous = actor->u31.secondaryTargetCharacter;
    actor->u31.secondaryTargetCharacter = game->characters[target];
    if (previous != actor->u31.secondaryTargetCharacter)
        actor->contactDecisionMask = 0;

}
}

void vfAssignPrimaryTarget(VFMADataPrefix *game, uint8_t index, uint8_t target) {
    FightingMotionWorkPrefix *const actor = game->actors[index];
    actor->targetSlotIndex = ((int8_t)(target));
    actor->target = game->actors[target];
    {
Character *const previous = actor->targetingCharacter;
    actor->targetingCharacter = game->characters[target];
    if (game->battleType == 1 && game->playerSlot == index)
        CAME_SetCombatCameraAvailability(((uintptr_t)(actor->targetingCharacter)));
    if (previous != actor->targetingCharacter)
        actor->facingQuadrantStep = -1;

}
}

void vfUpdateActorAnimation(VFMADataPrefix *game, uint8_t index) {
    int8_t team;
    float x;
    float z;
    int16_t yaw;
    int8_t secondary;
    int8_t primary;
    int8_t ally;
    int8_t secondAlly;
    float secondaryBest;
    float primaryBest;
    bool hasFrontTarget;
    FightingMotionWorkPrefix *const actor = game->actors[index];
    team = ((int8_t)(game->slotTeamId[index]));
    x = actor->u1.position.x;
    z = actor->u1.position.z;
    yaw = actor->facingYaw;
    secondary = -1;
    primary = -1;
    ally = -1;
    secondAlly = -1;
    secondaryBest = 9999.0f;
    primaryBest = 9999.0f;
    hasFrontTarget = false;
    if (actor->fightStyleIndex) {
        int8_t candidate;
        for (candidate = 0; candidate < 4; ++candidate) {
            if (candidate != actor->slotIndex && game->characters[candidate] && game->slotTeamId[candidate] == team) {
                ally = candidate;
                break;
            }
        }
    }
    { int8_t candidate = 0;
for (; candidate < 4; ++candidate) {
        int16_t angle;
        float dx;
        float dz;
        float distance;
        float score;
        if (!game->characters[candidate] || game->slotTeamId[candidate] == team)
            continue;
        {
const FightingMotionWorkPrefix *const other = game->actors[candidate];
        angle = ((int16_t)(yaw - ArcTan2Fixed(x - other->u1.position.x, z - other->u1.position.z)));
        dx = x - other->u1.position.x;
        dz = z - other->u1.position.z;
        distance = SHEN_SQRT(dx * dx + dz * dz);
        if (!(other->moveFlags & 0x20U)) {
            if (angle >= -8190 && angle <= 8190 && distance < 2.0f) {
                if (!hasFrontTarget || secondaryBest > distance) {
                    secondaryBest = distance;
                    secondary = candidate;
                }
                hasFrontTarget = true;
            } else if (!hasFrontTarget && secondaryBest > distance) {
                secondaryBest = distance;
                secondary = candidate;
            }
        }
        score = other->fightStyleIndex ? distance : -0.099999994f;
        if ((!team && actor->fightStyleIndex) || (game->formations[index]->selectFlags & 0x80U)) {
            if ((ally != -1 && game->actors[ally]->targetSlotIndex == candidate) ||
                (secondAlly != -1 && game->actors[secondAlly]->targetSlotIndex == candidate))
                score = 9998.899f;
        }
        if (primaryBest > score) {
            primaryBest = score;
            primary = candidate;
        }

}
}
}
    if (!actor->targetingCharacter || !(actor->target->moveFlags & 0x20U) || !(actor->hitStateFlags & 0x100U) ||
        actor->targetingCharacter != game->characters[actor->targetSlotIndex]) {
        if (primary == -1)
            primary = actor->u30.secondaryTargetSlot;
        if (actor->targetingCharacter && !actor->fightStyleIndex)
            primary = actor->u30.secondaryTargetSlot;
        vfAssignPrimaryTarget(game, index, ((uint8_t)(primary)));
    }
    if ((actor->u30.secondaryTargetSlot == -1 ||
            (!vfActionBits(actor->deferredPairAction) && !((actor->u10.cameraStateFlags | actor->hitStateFlags) & 0xc0000U) &&
                !((actor->motionFlags | actor->hitFlags) & 0xc00U))) &&
        secondary != -1)
        vfAssignSecondaryTarget(game, index, ((uint8_t)(secondary)));
}

bool vfActivateFormation(VFMADataPrefix *game, VFFormationGroup *formation) {
    uint8_t actor;
    const uint8_t index = ((uint8_t)(vfRegisterContactSlot(game, formation->slot)));
    if (index == 99)
        return false;
    for (actor = 0; actor < 4; ++actor) {
        if (game->characters[actor])
            vfUpdateActorAnimation(game, actor);
    }
    vfResetActorReactionStateForContact(game, index);
    vfUpdateGuardLevel(game, index);
    return true;
}

uint8_t vfFindCharacterSlot(VFMADataPrefix *game, Character *character) {
    uint8_t index;
    for (index = 0; index < 4; ++index) {
        if (game->characters[index] == character)
            return index;
    }
    return 99;
}

void vfUpdateEnemySlotFormationAndYaw(VFMADataPrefix *game) {
    {
        VFEnemySlot *slot;
        for (slot = &g_vfEnemySlots[0]; slot != &g_vfEnemySlots[0] + sizeof(g_vfEnemySlots) / sizeof(g_vfEnemySlots[0]); ++slot) {
            if (!(*slot).character || !(*slot).wave || (*slot).state != 1)
                continue;
            CHAR_GetPosition((*slot).character, &(*slot).position);
            {
VFFormationGroup *const formation = (*slot).wave;
            switch (formation->contactType) {
            case 0:
                vfWarpEnemyFormationToAnchor(game, &(*slot), formation);
                break;
            case 1:
            case 2:
                vfUpdateStageObjectFormationIntro(game, &(*slot), formation);
                break;
            case 3:
            case 4:
                vfUpdateFixedFormationIntro(game, &(*slot), formation);
                break;
            default:
                break;
            }
            (*slot).accumulatedYaw = ((uint16_t)(charaGetWorldYaw((*slot).character)));

}
}
    }
}

FightingMotionWorkPrefix *vfAllocateActor(Character *character) {
    FightingMotionWorkPrefix *actor = FGTM_GetWork(character);
    if (!actor)
        actor = ((FightingMotionWorkPrefix *)(AllocateHeapMemoryMODL(character, COMPONENT_FGTM, sizeof(FightingMotionWorkPrefix), nullptr)));
    else
        CHAR_SetComponentActive(character, COMPONENT_FGTM, 1);
    return actor;
}

VFSlotRuntimeState *vfAllocateSlotRuntime(Character *character) {
    VFSlotRuntimeState *slot = ((VFSlotRuntimeState *)(GetHeapMemoryForMODL(character, COMPONENT_FENE)));
    if (!slot)
        slot = ((VFSlotRuntimeState *)(AllocateHeapMemoryMODL(character, COMPONENT_FENE, sizeof(VFSlotRuntimeState), nullptr)));
    else
        CHAR_SetComponentActive(character, COMPONENT_FENE, 1);
    return slot;
}

#if SHENMUE_IS_DEMO
int32_t VF_ReturnZero_2() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_32() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_33() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_34() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_35() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_36() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t VF_ReturnZero_3() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
int32_t VF_ReturnZero_4() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_37() {
}
#endif

#if SHENMUE_IS_DEMO
int32_t VF_ReturnZero_5() {
    return 0;
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_38() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_39() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_40() {
}
#endif

#if SHENMUE_IS_DEMO
void VF_NoOp_41() {
}
#endif

uint32_t vfRegisterContactSlot(VFMADataPrefix *game, VFEnemySlot *slot) {
    uint8_t index;
    uint8_t team;
    Character *const character = slot->character;
    index = vfFindCharacterSlot(game, nullptr);
    if (index == 99)
        return 99;
    team = slot->teamId;
    switch (slot->state) {
    case 0:
    case 4:
        if (!vfBindEnemySlotToFormationEntry(slot))
            return 99;
        break;
    case 1:
        if (slot->wave && slot->wave->contactType)
            return 99;
        --g_vfReadyByTeam[team];
        break;
    case 2:
        return 99;
    case 3:
        if (!vfRestoreInactiveFormation(game, slot))
            return 99;
        --g_vfRespawnByTeam[team];
        break;
    default:
        break;
    }
    {
VFFormationGroup *const formation = slot->wave;
    game->characters[index] = character;
    game->formations[index] = formation;
    game->groups[index] = slot;
    slot->state = 2;
    slot->tickFrames = 0;
    formation->state = 1;
    {
FightingMotionWorkPrefix *const actor = vfAllocateActor(character);
    game->actors[index] = actor;
    slot->fighter = actor;
    slot->slotIndex = ((int8_t)(index));
    {
VFSlotRuntimeState *const runtime = vfAllocateSlotRuntime(character);
    actor->slot = runtime;
    game->slotRuntime[index] = runtime;
    CHAR_SetShadowEnabled(character, slot->savedShadowVisible);
    actor->u31.secondaryTargetCharacter = nullptr;
    actor->targetingCharacter = nullptr;
    actor->u32.secondaryTarget = nullptr;
    actor->target = nullptr;
    actor->u30.secondaryTargetSlot = -1;
    actor->targetSlotIndex = -1;
    CHAR_GetPosition(character, &slot->position);
    actor->u1.position = slot->position;
    actor->fightStyleIndex = formation->fightStyle;
    actor->motionFlags = 0;
    actor->u10.cameraStateFlags = 0;
    actor->moveFlags = 0;
    actor->hitFlags = 0;
    actor->hitStateFlags = 0;
    slot->motion->motionCallback = vfUpdateMotionEffectors;
    slot->motion->motionCallbackUser = actor;
    game->slotTeamId[index] = formation->teamId;
    game->slotHpPoolMode[index] = ((uint8_t)(formation->hpPoolMode));
    if (!game->slotHpPoolMode[index])
        game->playerSlot = ((int8_t)(index));
    ++g_vfActiveByTeam[team];
    return index;

}

}

}
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>
#include <stdio.h>
#include "s1/task/btpk_dc.h"
#include "common/math_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/input_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/player_control_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/effe_instances_dc.h"
#include "s1/task/effe_particle_instance_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/vfcl_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_help_dc.h"
#include "s1/ui_state_retail_dc.h"

#if !MATCHING
int32_t vfGetGuardLevelDifference(FightingMotionWorkPrefix *actor);
#endif

extern uint8_t g_prevHelpIconFlag;
extern uint32_t g_mfbtCurrentDefeatedEnemies;
Task *EnqueueFightGameInfo(VFMAData *game);
void vfInitReactTable(VFMAData *game);
void vfInitAnimTypeLUTForGame(VFMAData *game);
void MFBT_ResetSurfaceIds();
void MFBT_Init();
void LCDM_ClearFightText();
#if defined(SHENMUE_S1_SHC)
Matrix4x4 *IMGM_SetSelectedModelTransform(Character *character, Matrix4x4 *transform);
void CLMD_RequestRebind(Character *character);
#else
void vfReplacePlayerModelForBattle(VFMAData *game);
#endif
VFMAData *vfQueueStartGameMain();
void vfMonitorDrawMode(VFMAData *game);
void vfResetFightSound(VFMAData *game);

#if defined(SHENMUE_S1_SHC)
int8_t vfStageCheckPointInQuadrantXZ(float x, float z, int8_t quadrant);
#else
static int8_t vfStageCheckPointInQuadrantXZ(float x, float z, int8_t quadrant) {
    float intersections[4] = SHEN_ZERO;
    VFAreaMask *area;
    uint8_t count;
    size_t index;
    bool outside;
    if (quadrant == -1)
        return false;
    area = &(g_pFightStage->areaMasks[quadrant]);
    if (area->active != 1)
        return false;
    if (area->shapeMode == 0) {
        const float x0 = ((area->vertices[1].x) < (area->vertices[0].x) ? (area->vertices[1].x) : (area->vertices[0].x));
        const float x1 = ((area->vertices[0].x) < (area->vertices[1].x) ? (area->vertices[1].x) : (area->vertices[0].x));
        const float z0 = ((area->vertices[1].y) < (area->vertices[0].y) ? (area->vertices[1].y) : (area->vertices[0].y));
        const float z1 = ((area->vertices[0].y) < (area->vertices[1].y) ? (area->vertices[1].y) : (area->vertices[0].y));
        return x >= x0 && x <= x1 && z >= z0 && z <= z1;
    }
    count = 0;
    for (index = 0; index < 4; ++index) {
        const Vector2 *current = &(area->vertices[index]);
        const Vector2 *next = &(area->vertices[(index + 1U) & 3U]);
        bool addEdge = current->y == z || next->y == z;
        if (!addEdge) {
            bool skipEdge = current->y > z;
            if (z > next->y)
                skipEdge = current->y <= z;
            addEdge = !skipEdge;
        }
        if (addEdge) {
            intersections[count++] = ((next->x - current->x) * (z - current->y)) / (next->y - current->y) + current->x;
        }
    }
    if (count != 2)
        return false;
    outside = intersections[0] > x;
    if (x > intersections[1]) {
        outside = intersections[0] <= x;
    }
    return !outside;
}
#endif

bool vfStageCheckPosNoEnemies(float x, float z);

void vfUpdateFormationSlotFromNearestAnchor(VFFormationGroup *formation, float x, float z);

void vfApplyEnemySlotAxisOffsetDecay(uint8_t releasedSlot);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

void vfmaRecycleDefeatedEnemySlots(VFMAData *game);

void vfRecycleExcessDefeatedEnemySlots(VFMAData *game);

#if defined(SHENMUE_S1_SHC)
VFSlotRuntimeState *vfAllocateSlotRuntime() {
    const uint32_t slotSize = sizeof(VFSlotRuntimeState);
    VFSlotRuntimeState *slot = (VFSlotRuntimeState *)HLib_AllocHeapMemBlock(slotSize, SHEN_NAME4('F', 'E', 'N', 'E'));
    HLib_EnableTokenCheck((TaskData *)slot);
    memset(slot, 0, slotSize);
    return slot;
}
#else
VFSlotRuntimeState *vfAllocateSlotRuntime() {
    VFSlotRuntimeState *const slot = ((VFSlotRuntimeState *)(HLib_AllocHeapMemBlock(sizeof(VFSlotRuntimeState), SHEN_NAME4('F', 'E', 'N', 'E'))));
    HLib_EnableTokenCheck(((TaskData *)(slot)));
    memset(slot, 0, 0xb4);
    return slot;
}
#endif

void vfFreeFighterSlotData(void *data) {
    HLib_DisableTokenCheck(data);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

void vfUpdateGuardLevel_s1(VFMAData *game, uint8_t index) {
    VFSlotRuntimeState *slot;
    const SHEN_BYTE *style;
    uint8_t *random;
    int32_t low;
    int32_t high;
    FightingMotionWork *const actor = game->actors[index];
    if (!actor)
        return;
    slot = game->slotRuntime[index];
    if (!slot)
        return;
    slot->actor = actor;
    slot->slotIndex = 0xff;
    memset(&slot->u4.runtime, 0, sizeof(slot->u4.runtime));
    random = ((uint8_t *)(&slot->u1.random0));
    random[2] = 127;
    random[1] = 127;
    random[0] = 127;
    slot->u4.runtime.hpPhaseIncrement = 240;
    slot->aiFlags = 1;
    style = actor->aiProfile;
#define VF_READ16(offset) ((uint16_t)(((uint8_t)((style + (offset))[1])) | (((int8_t)((style + (offset))[0])) << 8)))
    low = ((uint8_t)((style + 4)[3]));
    low |= ((int8_t)((style + 4)[2])) << 8;
    high = ((uint8_t)((style + 4)[1]));
    high |= ((int8_t)((style + 4)[0])) << 8;
    slot->assistWindowDefault = slot->assistWindowCurrent = ((float)((int32_t)(((uint16_t)(low)) | (((int16_t)(high)) << 16)))) / 65536.0f;
    low = ((uint8_t)((style + 8)[3]));
    low |= ((int8_t)((style + 8)[2])) << 8;
    high = ((uint8_t)((style + 8)[1]));
    high |= ((int8_t)((style + 8)[0])) << 8;
    slot->assistWindowGuard = ((float)((int32_t)(((uint16_t)(low)) | (((int16_t)(high)) << 16)))) / 65536.0f;
    low = ((uint8_t)((style + 12)[1]));
    slot->assistAngleLimit = ((uint16_t)((((int8_t)(style[12])) << 8) | low));
    low = ((uint8_t)((style + 14)[1]));
    slot->u.word16 = ((uint16_t)((((int8_t)(style[14])) << 8) | low));
    slot->specialTimerInitial = VF_READ16(16);
    slot->phaseArgumentInitial = ((int8_t)(style[18]));
    actor->guardLevel = ((int8_t)(style[19]));
    switch (game->battleType) {
    case 1:
    case 5:
        if (index == game->playerSlot || actor->fightStyleIndex == 0x1d)
            actor->guardLevel = 50;
        break;
    case 2:
        actor->guardLevel = 1;
        break;
    }
    if (((uint8_t)(style[21])) & 1U)
        actor->moveFlags |= 0x40000U;
#undef VF_READ16
}

int8_t vfStageResolveQuadrantForPointXZ(float x, float z, uint8_t quadrant) {
    int8_t candidates[5];
    uint16_t index;
    if (((int8_t)(quadrant)) != -1) {
        const VFAreaMask *area;
        candidates[0] = ((int8_t)(quadrant));
        area = &(g_pFightStage->areaMasks[((int8_t)(quadrant))]);
        for (index = 0; index < 4; ++index)
            candidates[index + 1] = area->neighbors[index];
        for (index = 0; index < 5; ++index) {
            if (vfStageCheckPointInQuadrantXZ(x, z, candidates[index]) == 1)
                return candidates[index];
        }
    }
    for (index = 0; index < g_pFightStage->areaMaskCount; ++index) {
        if (vfStageCheckPointInQuadrantXZ(x, z, ((int8_t)(index))) == 1)
            return index;
    }
    return -1;
}

#if defined(SHENMUE_S1_SHC)
int8_t vfStageCheckPointInQuadrantXZ(float x, float z, int8_t quadrant) {
    Vector2 vertices[4];
    struct VFQuadrantEdge edges[4];
    float intersections[2];
    register VFAreaMask *area;
    register uint16_t index;
    register uint8_t count;
    uint8_t outside;
    if (quadrant == -1)
        return false;
    area = &g_pFightStage->areaMasks[quadrant];
    if (area->active != 1)
        return false;
    vertices[0].x = area->vertices[0].x;
    vertices[0].y = area->vertices[0].y;
    vertices[1].x = area->vertices[1].x;
    vertices[1].y = area->vertices[1].y;
    if (area->shapeMode == 0) {
        float temp;
        if (vertices[1].x < vertices[0].x) {
            temp = vertices[0].x;
            vertices[0].x = vertices[1].x;
            vertices[1].x = temp;
        }
        if (vertices[1].y < vertices[0].y) {
            temp = vertices[0].y;
            vertices[0].y = vertices[1].y;
            vertices[1].y = temp;
        }
        if (vertices[0].x > x || x > vertices[1].x || vertices[0].y > z || z > vertices[1].y)
            return false;
        return true;
    }
    vertices[2].x = area->vertices[2].x;
    vertices[2].y = area->vertices[2].y;
    vertices[3].x = area->vertices[3].x;
    vertices[3].y = area->vertices[3].y;
    count = 0;
    for (index = 0; index < 4; ++index) {
        uint16_t next = (index + 1) & 3;
        if (vertices[index].y != z && vertices[(index + 1) & 3].y != z) {
            uint8_t skip;
            if (vertices[index].y > z)
                skip = 1;
            else
                skip = 0;
            if (z > vertices[next].y)
                skip ^= 1;
            if (skip == 1)
                continue;
        }
        edges[count].x0 = vertices[index].x;
        edges[count].y0 = vertices[index].y;
        edges[count].x1 = vertices[next].x;
        edges[count].y1 = vertices[next].y;
        ++count;
    }
    if (count != 2)
        return false;
    for (index = 0; index < 2; ++index) {
        intersections[index] = edges[index].x0 + ((edges[index].x1 - edges[index].x0) * (z - edges[index].y0)) /
                                  (edges[index].y1 - edges[index].y0);
    }
    outside = 0;
    if (intersections[0] > x)
        outside ^= 1;
    if (x > intersections[1])
        outside ^= 1;
    if (!outside)
        return true;
    return false;
}
#endif

void vfSetupAreaMaskTable() {
    uint8_t count;
    uint8_t index;
    uint8_t first;
    uint8_t ids[64];
    count = 0;
    for (index = 0; index < g_pFightStage->areaMaskCount; ++index) {
        VFAreaMask *area = &(g_pFightStage->areaMasks[index]);
        if (area->active == 1 && area->shapeMode == 1) {
            ids[count] = index;
            ++count;
            area->neighbors[0] = -1;
            area->neighbors[1] = -1;
            area->neighbors[2] = -1;
            area->neighbors[3] = -1;
        }
    }
    for (first = 0; first < count; ++first) {
        int32_t second;
        VFAreaMask *area = &(g_pFightStage->areaMasks[first]);
        const float ax0 = ((const float *)(area))[2];
        const float ay0 = ((const float *)(area))[3];
        const float ax1 = ((const float *)(area))[4];
        const float ay1 = ((const float *)(area))[5];
        const float ax2 = ((const float *)(area))[6];
        const float ay2 = ((const float *)(area))[7];
        const float ax3 = ((const float *)(area))[8];
        const float ay3 = ((const float *)(area))[9];
        for (second = ((uint8_t)(first + 1)); second < count; ++second) {
            VFAreaMask *other = &(g_pFightStage->areaMasks[second]);
            const float bx0 = ((const float *)(other))[2];
            const float by0 = ((const float *)(other))[3];
            const float bx1 = ((const float *)(other))[4];
            const float by1 = ((const float *)(other))[5];
            const float bx2 = ((const float *)(other))[6];
            const float by2 = ((const float *)(other))[7];
            const float bx3 = ((const float *)(other))[8];
            const float by3 = ((const float *)(other))[9];
            if (bx0 == ax3 && by0 == ay3 && bx1 == ax2 && by1 == ay2) {
                other->neighbors[0] = ((int8_t)(first));
                area->neighbors[2] = ((int8_t)(second));
            } else if (bx3 == ax0 && by3 == ay0 && bx2 == ax1 && by2 == ay1) {
                other->neighbors[2] = ((int8_t)(first));
                area->neighbors[0] = ((int8_t)(second));
            } else if (bx1 == ax0 && by1 == ay0 && bx2 == ax3 && by2 == ay3) {
                other->neighbors[3] = ((int8_t)(first));
                area->neighbors[1] = ((int8_t)(second));
            } else if (bx0 == ax1 && by0 == ay1 && bx3 == ax2 && by3 == ay2) {
                other->neighbors[1] = ((int8_t)(first));
                area->neighbors[3] = ((int8_t)(second));
            }
        }
    }
}

void vfFreeAreaMasks() {
    HLib_DisableTokenCheck(g_pFightStage->areaMasks);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pFightStage->areaMasks)));
    g_pFightStage->areaMasks = nullptr;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void VF_NoOp_30() {
}
#endif

void vfSelectDefaultReactionAndGuardAnims_FightingMotionWork(FightingMotionWork *actor) {
    static const uint16_t kGuardNear[3] = {0x126, 0x128, 0x12a};
    static const uint16_t kGuardFar[3] = {0x12c, 0x12e, 0x130};
    static const uint16_t kGuardLow[3] = {0x142, 0x128, 0x12a};
    static const uint16_t kDefault[3] = {0, 0x10, 0x14};
    static const uint16_t kCloseAnimations[3] = {1327, 1325, 1326};
    const uint16_t *row;
    uint8_t index;
    if (actor->game->battleType == 2 && actor->u6.contactDistances[actor->targetSlotIndex] < 4.0f) {
        for (index = 0; index < 3; ++index)
            (&actor->defaultReactionAnimationId)[index] = ((int16_t)(kCloseAnimations[index]));
        return;
    }
    row = kDefault;
    switch (actor->fightStyleIndex) {
    case 0:
        if (((int8_t)(vfGetGuardLevelDifference(((FightingMotionWorkPrefix *)(actor))))) > 0) {
            if (actor->currentHp < actor->maximumHp / 2)
                row = kGuardLow;
            else if (actor->u6.contactDistances[actor->targetSlotIndex] < 4.0f)
                row = kGuardNear;
            else
                row = kGuardFar;
        }
        break;
    case 6:
    case 0x1b:
        if (actor->slot->u4.runtime.currentHpRegenerationPhase > 1)
            row = kGuardLow;
        else
            row = kGuardNear;
        break;
    case 0x1c:
    case 0x1d:
        if (actor->slot->u4.runtime.currentHpRegenerationPhase > 2)
            row = kGuardLow;
        else
            row = kGuardNear;
        break;
    default:
        if (actor->stateFlags & 0xcU)
            row = kGuardNear;
        break;
    }
    for (index = 0; index < 3; ++index)
        (&actor->defaultReactionAnimationId)[index] =
            ((int16_t)((((uint8_t)(actor->animationTable[row[index]])) << 8) | ((uint8_t)(actor->animationTable[row[index] + 1]))));
}

void vfSetRingBoundary(const Vector3 *position, float radius) {
    g_pFightStage->ringBoundary.y = position->x;
    g_pFightStage->ringBoundary.z = position->z;
    g_pFightStage->ringBoundary.x = radius;
}

uint32_t EnqueueVFGI(uint8_t startSlot, uint8_t maximumEnemies, float knockbackAmount, uint8_t battleType, uint32_t guardEffectSeconds) {
    VFMAData *game;
#if defined(SHENMUE_S1_SHC)
    uint8_t index;
    uint8_t registered;
#else
    int32_t index;
    int32_t registered;
#endif
    g_prevHelpIconFlag = 0;
    if (battleType == 99) {
#if defined(SHENMUE_S1_SHC)
        VFMAData *const game = ((VFMAData *)(VFMA_GetActiveTaskData()));
#else
        VFMAData *const game = VFMA_GetWork();
#endif
        if (!game || game->battleType != 4)
            return 0;
        ryoBlockControl();
        game->inputBuffer = shenUpdateInputsInto(game->u.padCapture);
        game->flags &= ~2U;
#if defined(SHENMUE_S1_SHC)
        game->activeBattleFrames = 0;
#else
        game->runtimeTicks = 0;
#endif
        return 1;
    }
    game = vfQueueStartGameMain();
    g_bIsFighting = 1;
    game->name = SHEN_NAME4('F', 'G', 'H', 'T');
    game->playerSlot = -1;
    game->primaryTargetSlot = 0xff;
    game->playerCharacter = nullptr;
    game->field160 = 0;
    game->state = 0;
    game->knockbackSlideDragScale = 10.0f;
    game->field6c = -0.5f;
    game->field70 = 0.59999998f;
    game->knockbackGravityScale = 0.010888887f;
    game->guardEffectSeconds = guardEffectSeconds;
    if (maximumEnemies > g_pFightStage->maxEnemies)
        maximumEnemies = g_pFightStage->maxEnemies;
    game->maxActiveEnemies = maximumEnemies;
    game->battleType = battleType;
    game->packData = nullptr;
    {
        const PlayerStatsRuntimeState *stats = &g_playerStats;
        game->playerReactionCameraScale = (float)(int16_t)stats->cameraShakeAmount / 100.0f;
        game->playerAssistScale = game->battleType == 5 ? 0.39999998f : (float)(int16_t)stats->fightAssistScale / 100.0f;
    }
    {
        float amount = knockbackAmount;
        if (amount < 0.19999999f)
            amount = 0.19999999f;
        else if (amount > 1.0f)
            amount = 1.0f;
        game->knockbackAmount = amount;
    }
    game->knockbackDragScale = 0.5f;
    game->gameFlags = 0;
    game->flags = 0;
    game->extraValue = 0;
    game->cameraTargetToggled = 0;
    game->secondaryCameraTarget = nullptr;
    game->primaryCameraTarget = nullptr;
    game->ringBoundary[1] = g_pFightStage->ringBoundary.y;
    game->ringBoundary[2] = g_pFightStage->ringBoundary.z;
    game->ringBoundary[0] = g_pFightStage->ringBoundary.x;
    for (index = 0; index < 6; ++index)
        game->characters[index] = nullptr;
    game->hpDerivedTimer = g_pFightStage->accumulatedHp * 13 + 12600;
    if (battleType == 7)
        game->hpDerivedTimer = 5400;
    game->frameCount = 0;
    game->activeBattleFrames = 0;
    game->runtimeTicks = 0;
    game->gameFlags = 0;
    game->timer6 = 0;
    game->runningCooldownFrames = 0;
    game->runningFrames = 0;
    game->comboTimer = 0;
    game->partyFacingFrames = 0;
    if (game->guardEffectSeconds == 0xffffffffU)
        game->guardEffectTimer = 0xffffffffU;
    else
        game->guardEffectTimer = game->guardEffectSeconds * 30;
    game->remainingEnemies = g_pFightStage->activeFightersByTeam[1] + g_pFightStage->readyEnemySlots[1] + g_pFightStage->teamRespawnTimer[1];
    vfMonitorDrawMode(game);
    vfResetFightSound(game);
    vfSetupAreaMaskTable();
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character) {
            slot->fighter = vfAllocateActor();
            slot->fighter->slot = vfAllocateSlotRuntime();
            vfEnemySlotResetAndRestartCycle_s1(game, &(*slot));
            slot->shouldSetPosition = 0;
        }
    }
    if (startSlot < 1)
        startSlot = 1;
    if (startSlot > 4)
        startSlot = 4;
    g_pFightStage->aliveByTeam[1] = 0;
    g_pFightStage->aliveByTeam[0] = 0;
    registered = 0;
    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        VFFormationGroup *formation = &(g_pFightStage->formations[index]);
        if (formation->character && ((uintptr_t)(formation->character)) != 0xffffffffU && !formation->blockedBy &&
            ((uint8_t)(vfRegisterContactSlot_s1(game, formation->slot))) != 99) {
            ++g_pFightStage->aliveByTeam[formation->slot->teamId];
            ++registered;
        }
        if (registered == startSlot)
            break;
    }
    vfInitReactTable(game);
    game->otherOne = 0;
    vfInitAnimTypeLUTForGame(game);
    for (index = 0; index < 128; ++index) {
        game->skillTable[index] = 0;
        game->runtimeSkills[index] = 0;
    }
    game->timer2 = 0;
    game->defeatedEnemies = 0;
    game->previousDefeatedEnemies = 0;
    g_mfbtCurrentDefeatedEnemies = 0;
#if defined(SHENMUE_S1_SHC)
    if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (game->battleType == 1 || game->battleType == 5)) {
        LCDM_ClearFightText();
        for (index = 0; index < sizeof(g_lcdmBlankBitmap); ++index)
            g_lcdmBlankBitmap[index] = 0;
    }
#else
    if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (battleType == 1 || battleType == 5))
        LCDM_ClearFightText();
#endif
    if (g_vfStageControlFlags) {
        MFBT_ResetSurfaceIds();
        MFBT_Init();
    }
    game->collisionTask = EnqueueVFCL(game);
    game->gameInfoTask = EnqueueFightGameInfo(game);
    vfAssignNearestOpponents_s1(game);
    game->packTask = EnqueueBTPK(game);
    game->playerCharacter = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    for (index = 0; index < 6; ++index) {
        HandModelWork *right;
        HandModelWork *left;
        if (game->characters[index]) {
            vfResetActorReactionStateForContact_s1(game, index);
            if ((right = HND_GetRightWork(game->characters[index])) != nullptr)
                HND_ResetMotion(right, 0, 0, 1);
            if ((left = HND_GetLeftWork(game->characters[index])) != nullptr)
                HND_ResetMotion(left, 0, 0, 1);
        }
    }
    if (ShouldRun()) {
        game->inputLockOnStart = 1;
        ryoBlockControl();
    } else {
        game->inputLockOnStart = 0;
    }
    game->u.padCapture = AllocateClearedPADCEntry();
    game->inputBuffer = shenUpdateInputsInto(game->u.padCapture);
    if (g_defaultHpRegenProfile == 0)
        g_activeHpRegenProfile = 0;
    ++g_defaultHpRegenProfile;
#if defined(SHENMUE_S1_SHC)
    if (game->battleType != 5) {
#else
    if (battleType != 5) {
#endif
        if (g_activeHpRegenProfile < 4) {
            game->playerAssistScale += ((float)(((int8_t)(g_activeHpRegenProfile)))) * 8.0f / 100.0f;
            if (game->playerAssistScale > 1.0f)
                game->playerAssistScale = 1.0f;
        } else {
            game->actors[game->playerSlot]->triggerMask |= 0x4000000;
        }
    }
    {
#if defined(SHENMUE_S1_SHC)
        const uint32_t activeType = game->battleType;
#else
        const uint32_t activeType = battleType;
#endif
        if (g_sceneId == 3 && (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') || g_areaId == SHEN_NAME4('M', 'F', 'S', 'Y')) &&
            (activeType == 1 || activeType == 5 || activeType == 6) && g_vfBattlePlayerHierarchy) {
#if defined(SHENMUE_S1_SHC)
            MHND_Disable(game->playerCharacter);
            CLMD_RestoreVertexBindings(game->playerCharacter);
            game->playerCharacter->model = g_vfBattlePlayerHierarchy;
            g_vfPlayerModelRestoreState = ((intptr_t)(IMGM_SetSelectedModelTransform(game->playerCharacter, ((Matrix4x4 *)(SHEN_NAME4('B', 'Y', 'R', 'L'))))));
            CLMD_RequestRebind(game->playerCharacter);
#else
            vfReplacePlayerModelForBattle(game);
#endif
        }
    }
    if (g_areaId == SHEN_NAME4('J', 'H', 'D', '0'))
        CAME_SetLookAroundEnabled(0);
    return 1;
}

void vfUpdateWorldTransformAndFacingAngle(FightingMotionWork *actor);
void vfUpdateMain(FightingMotionWork *actor);
#if defined(SHENMUE_S1_SHC)
void vfmaUpdateNextReactionCallback(FightingMotionWork *actor);
#else
void vfmaUpdateNextReaction(FightingMotionWork *actor);
#endif
void vfResolvePairInteraction(FightingMotionWork *actor);
void vfUpdatePoseWithSfx(FightingMotionWork *actor);
void vfApplyYawRecursive(FightingMotionWork *actor);

extern int16_t g_lcdmScoreBlinkTimer;
extern uint8_t g_lcdmScoreBlinkPhase;
extern int32_t g_vfLcdmEndShown;
extern uint8_t g_b70MBState;

void MFBT_ReleaseResources();
void MFBT_DrawFightResultTransition(void *parameter);
void vfUpdateInputTimers(VFMAData *game);
void vfUpdateRenderOpacityForAll(VFMAData *game);
void vfUpdateDefeatAndRecycleSlotsOnDownedActors(VFMAData *game);
void vfUpdateEnemySlotFormationAndYaw(VFMAData *game);
void vfUpdateAliveCounters(VFMAData *game);
void vfSetupRefb(VFMAData *game);
void vfmaUpdateActorTriggerFlags(VFMAData *game);
void vfmaUpdateEnemyPriority(VFMAData *game);
void vfmaAccumulatePlayerCombatStats(VFMAData *game);
void UpdateFightDrawMode(void *unused0);
void SetFightResultHelp(uint8_t visible, uint8_t frames, int16_t x, int16_t y);
void vfFreeStageObjects();
void vfUpdateUI(VFMAData *game);
void vfTransitionUnteamedEnemySlotsToInactive(VFMAData *game);
void MFBT_ReleaseTextSurfaces();
void EnablePalPresentationOverride();
void ClearPalPresentationOverride();
void vfRequestBattlePackActivation(VFMAData *game);
void vfDeactivateEnemySlots(VFMAData *game);
void vfReleaseFightGroundEffects();
void vfFreeAreaMasks();
Matrix4x4 *IMGM_SetSelectedModelTransform(Character *character, Matrix4x4 *transform);
void CLMD_RequestRebind(Character *character);
void vfFreeFightStage();
void vfFreeEnemySlots();
void vfFreeFormations();
void vfFreeAnchors();
void vfFreeFighterStyles();

void vfm_Callback_FightTaskEntry_Callback(VFMAData *game) {
    uint8_t index;
    uint8_t subIndex;
    uint8_t rank;
    uint8_t results[2];
    int8_t playerSlot;
    uint16_t animation;
    int32_t result;
    FightingMotionWork *actor;
    Task *film;
    VFFormationGroup *formation;
    VFEnemySlot *slot;
    Vector3 scratch;
    MotionInformationWork *motion;
    int32_t stat;
    float health;
    FightingMotionWork *fighter;
    static void (*const callbacks[7])(FightingMotionWork *) = {
        vfUpdateWorldTransformAndFacingAngle, vfUpdateMain,
#if defined(SHENMUE_S1_SHC)
        vfmaUpdateNextReactionCallback,
#else
        vfmaUpdateNextReaction,
#endif
        vfResolvePairInteraction, vfUpdatePoseWithSfx, vfApplyYawRecursive, nullptr};
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    index = 0;
    goto CheckEnemySlot;
    for (;;) {
        slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character)
            slot->isRunning &= ~1U;
        ++index;
    CheckEnemySlot:
        if (index >= g_pFightStage->maxEnemies)
            break;
    }
#else
    for (index = 0; ; ++index) {
        if (index >= g_pFightStage->maxEnemies)
            break;
        slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character)
            slot->isRunning &= ~1U;
    }
#endif
    for (index = 0; index < 6; ++index) {
        if (game->characters[index])
            game->actors[index]->triggerState &= ~0xf00U;
    }
    game->extraValue = 0;
    if (game->state < 4) {
        for (subIndex = 0; callbacks[subIndex]; ++subIndex) {
            for (index = 0; index < 6; ++index) {
                if (game->characters[index])
                    callbacks[subIndex](game->actors[index]);
            }
        }
    }
    vfUpdateInputTimers(game);
    film = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask;
    switch (game->state) {
    case 0:
        if ((game->u2.savedFilmExtent = FILM_GetExtent(film)) != 0.0f)
            FILM_SetExtent(film, 0, ((int32_t)(game->u2.savedFilmExtent)));
        game->state = 1;
        game->helpIconId = ((uint8_t)(UI_GetDefaultHelp(1)));
        if (game->battleType == 2)
            UI_SetDefaultHelp(55, 0);
        else if (game->helpIconId != 15)
            UI_SetDefaultHelp(20, 0);
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && game->battleType != 3 && (g_inputState.slots[3].held & 0xc0U) == 0xc0U) {
            game->gameFlags |= 0x400000U;
            game->flags |= 0x200U;
        }
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        if (((int8_t)(GetVideoMode())) == 'P')
            EnablePalPresentationOverride();
#endif
        SHEN_ATTR(fallthrough);
    case 1:
        game->state = 2;
        vfRequestBattlePackActivation(game);
        SHEN_ATTR(fallthrough);
    case 2:
        InitVFGW_s1();
        if (FILM_GetExtent(film) != 0.0f)
            break;
        for (index = 0; index < 6; ++index) {
            if (game->characters[index])
                vfUpdateGuardLevel_s1(game, index);
        }
        game->state = 3;
        SHEN_ATTR(fallthrough);
    case 3:
        vfUpdateRenderOpacityForAll(game);
        vfUpdateDefeatAndRecycleSlotsOnDownedActors(game);
        vfUpdateEnemySlotFormationAndYaw(game);
        vfTransitionUnteamedEnemySlotsToInactive(game);
        vfUpdateAliveCounters(game);
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        if ((!g_pFightStage->activeFightersByTeam[0] && !g_pFightStage->teamRespawnTimer[0]) ||
            (!g_pFightStage->activeFightersByTeam[1] && !g_pFightStage->teamRespawnTimer[1])) {
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character && formation->state == 1) {
                    formation->state = 3;
                    g_vfFightRegistry[formation->slot->registryIndex].slot = 3;
                }
            }
            game->state = 4;
        } else if (!game->guardEffectTimer) {
            if (!g_pFightStage->aliveByTeam[1]) {
                if (!g_pFightStage->aliveByTeam[0]) {
                    results[0] = 4;
                    results[1] = 4;
                } else {
                    results[0] = 3;
                    results[1] = 2;
                }
            } else if (!g_pFightStage->aliveByTeam[0]) {
                results[0] = 2;
                results[1] = 3;
            } else if (g_pFightStage->activeFightersByTeam[0] > g_pFightStage->activeFightersByTeam[1]) {
                results[0] = 6;
                results[1] = 5;
            } else if (g_pFightStage->activeFightersByTeam[0] < g_pFightStage->activeFightersByTeam[1]) {
                results[0] = 5;
                results[1] = 6;
            } else {
                results[0] = results[1] = 7;
            }
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character && formation->state == 1) {
                    formation->state = results[formation->teamId];
                    g_vfFightRegistry[formation->slot->registryIndex].slot = results[formation->teamId];
                }
            }
            game->state = 4;
        } else {
            vfAssignNearestOpponents_s1(game);
            vfUpdateBattleCamTargets(game);
        }
        vfmaUpdateActorTriggerFlags(game);
        vfmaUpdateEnemyPriority(game);
        for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
            slot = &(g_pFightStage->enemySlots[index]);
            if (slot->character && slot->state == 3) {
                slot->triggerFlags &= ~8U;
                if (slot->triggerFlags & 4U)
                    slot->triggerFlags |= 8U;
                slot->triggerFlags &= ~4U;
            }
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && game->defeatedEnemies != g_mfbtCurrentDefeatedEnemies) {
            if (game->battleType == 1)
                lcdmSetValues(((int8_t)(g_defaultHpRegenProfile)), game->defeatedEnemies);
            else if (game->battleType == 5)
                lcdmSetValues(0, game->defeatedEnemies);
        }
        if (g_vfStageControlFlags && !(game->flags & 1U))
            MFBT_DrawElapsedTime(game->runtimeTicks);
        for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
            slot = &(g_pFightStage->enemySlots[index]);
            if (slot->character) {
                fighter = slot->fighter;
                switch (slot->state) {
                case 2:
                    if (fighter->maximumHp) {
                        health = ((float)(fighter->currentHp)) / ((float)(fighter->maximumHp));
                        if (SHEN_FABS(health) < 1.1920929e-07f)
                            health = 0.0f;
                    } else {
                        health = 0.0f;
                    }
                    break;
                case 3:
                case 4:
                    health = 0.0f;
                    break;
                default:
                    health = 1.0f;
                    break;
                }
                g_vfFightRegistry[index].health = health;
            }
        }
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        if (game->battleType == 4 && !(game->flags & 2U)) {
            SubmitRenderCallback(UpdateFightDrawMode, game);
            stat = GetScenarioFlagOrStat(11, 800);
            if ((!PAUS_GetMenuPauseState() && g_prevHelpIconFlag == 1) || (game->activeBattleFrames && game->activeBattleFrames % 1920U == 0) ||
                game->actors[game->playerSlot]->cameraIdleCounterFrames > 320 || stat) {
                if (!(game->flags & 0x18U)) {
                    game->flags |= 2U;
                    shenUpdateInputsInto(((PadCaptureEntry *)(game->inputBuffer)));
                    ryoBlockControl();
                    game->actors[game->playerSlot]->cameraActiveCounterFrames = 0;
                    game->actors[game->playerSlot]->cameraIdleCounterFrames = 0;
                }
                g_prevHelpIconFlag = 0;
            }
        }
        if (!(game->flags & 1U))
            ++game->runtimeTicks;
        break;
    case 4:
        PAUS_SetFreeState();
        if (shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            rank = 99;
            if (g_vfStageControlFlags) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (game->flags & 0x200U)
                    rank = 99;
                else
                    rank = MFBT_InsertTime(game->runtimeTicks);
            }
            playerSlot = game->playerSlot;
            if (playerSlot != -1 && !(game->actors[playerSlot]->hitStateFlags2 & 0x1d010U) && game->actors[playerSlot]->previousHitStateFlags != 4) {
                slot = game->battleMeta.groups[playerSlot];
                motion = ((MotionInformationWork *)(slot->motion));
                motion->motionFlags &= ~8U;
                motion->mobjCallback = nullptr;
                if (rank == 0) {
                    animation = 0x4eb;
                } else {
                    switch (game->frameCount % 3U) {
                    case 0:
                        animation = 0x4ac;
                        break;
                    case 1:
                        animation = 0x4ae;
                        break;
                    case 2:
                        animation = 0x482;
                        break;
                    }
                }
                vfUpdateDefaultReactionAnim_s1(slot, animation);
                FIGP_SetMode(slot->character, 0);
            }
        }
        g_vfPostBtlWaitFrms = 0;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3 && rank < 5)
                g_b70MBState = 5;
            else
                g_b70MBState = 6;
        } else {
            g_b70MBState = 0;
        }
#endif
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        game->state = 5;
        break;
    case 5:
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
        } else {
            game->state = 6;
        }
#else
        switch (g_b70MBState) {
        case 1:
            if (!(game->flags & 0x200U))
                MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(1, 30, 6);
            if (++g_vfPostBtlWaitFrms > 105) {
                g_b70MBState = 2;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 2:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(0, 30, 6);
            if (++g_vfPostBtlWaitFrms > 30) {
                g_b70MBState = game->runtimeTicks < 5400 ? 5 : 6;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 3:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(1, 30, 1);
            if (++g_vfPostBtlWaitFrms > 105) {
                g_b70MBState = 4;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 4:
            if (!g_vfPostBtlWaitFrms)
                shenLoadSprite(0, 30, 1);
            if (++g_vfPostBtlWaitFrms > 30) {
                g_b70MBState = 6;
                g_vfPostBtlWaitFrms = 0;
            }
            break;
        case 5:
            MFBT_DrawRankResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
            break;
        case 6:
            MFBT_DrawResult();
            if (++g_vfPostBtlWaitFrms > 90)
                game->state = 6;
            break;
        default:
            game->state = 6;
            break;
        }
#endif
        break;
    case 6:
        PAUS_SetFreeState();
        game->state = 7;
        g_vfPostBtlWaitFrms = 0;
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
        }
#else
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (!(game->flags & 0x200U))
                    MFBT_DrawRankResult();
            } else {
                MFBT_DrawResult();
            }
        }
#endif
        break;
    case 7:
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
            MFBT_DrawElapsedTime(game->runtimeTicks);
            if (!(game->flags & 0x200U))
                MFBT_DrawRankResult();
        }
#else
        if (game->battleType == 5) {
            if (g_vfStageControlFlags && shenQueryFightTaskOrRegistryValue(game->playerCharacter) == 3) {
                MFBT_DrawElapsedTime(game->runtimeTicks);
                if (!(game->flags & 0x200U))
                    MFBT_DrawRankResult();
            } else {
                MFBT_DrawResult();
            }
        }
#endif
        for (index = subIndex = 0; index < 6; ++index) {
            if (!game->characters[index]) {
                ++subIndex;
            } else {
                actor = game->actors[index];
                if (!(MOTN_getMOTM(game->characters[index])->motionFlags & 0x400U)) {
                    if (!(actor->hitStateFlags2 & 0x40000U) ||
                        !(((MotionInformationWork *)(actor->motion))->frameEnd > ((MotionInformationWork *)(actor->motion))->frameTimer))
                        ++subIndex;
                }
            }
        }
        if (subIndex == 6 || ++g_vfPostBtlWaitFrms > 90) {
            game->state = 8;
            g_vfPostBtlWaitFrms = 60;
            if (g_vfStageControlFlags)
                SetFightResultHelp(1, 0, 342, 128);
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (game->battleType == 1 || game->battleType == 5)) {
            LCDM_SetVibrationPattern(1);
            g_vfPostBtlWaitFrms = 90;
            g_lcdmScoreBlinkTimer = 15;
            g_vfLcdmEndShown = 0;
            g_lcdmScoreBlinkPhase = 0;
            for (index = 0; index < g_pFightStage->enemyCount; ++index) {
                formation = &(g_pFightStage->formations[index]);
                if (formation->character == game->playerCharacter) {
                    if (formation->state == 3) {
                        g_vfLcdmEndShown = 1;
                        LCDM_ShowFightEndText();
                    }
                    break;
                }
            }
        }
        SubmitRenderCallback(((RenderCallback)(vfSetupRefb)), game);
        SubmitRenderCallback(((RenderCallback)(vfgwUpdateGauge_FightingMotionWork)), game->actors[game->playerSlot]);
        break;
    case 8:
        PAUS_SetFreeState();
        if (--g_vfPostBtlWaitFrms == 0) {
            vfmaAccumulatePlayerCombatStats(game);
            if (game->battleType == 5)
                SAVE_OpenDisplayModule(7);
            game->state = 9;
            LCDM_SetVibrationPattern(0);
            result = shenQueryFightTaskOrRegistryValue(game->playerCharacter);
            g_playerStats.vfHpRegenerationProfile = g_defaultHpRegenProfile;
            switch (game->battleType) {
            case 2:
            case 4:
            case 5:
                g_defaultHpRegenProfile = 0;
                break;
            default:
                if (result == 2 || result == 5)
                    ++g_activeHpRegenProfile;
                else
                    g_defaultHpRegenProfile = 0;
                break;
            }
        }
        if (g_areaId == SHEN_NAME4('M', 'F', 'B', 'T') && (game->battleType == 1 || game->battleType == 5) && !g_vfLcdmEndShown) {
            if (--g_lcdmScoreBlinkTimer < 0) {
                g_lcdmScoreBlinkTimer = 15;
                if (++g_lcdmScoreBlinkPhase > 3)
                    g_lcdmScoreBlinkPhase = 0;
            }
            switch (g_lcdmScoreBlinkPhase) {
            case 0:
                lcdmInit(((uintptr_t)(g_lcdmBlankBitmap)));
                ++g_lcdmScoreBlinkPhase;
                break;
            case 2:
                if (game->battleType == 5)
                    lcdmSetValues(0, game->defeatedEnemies);
                else
                    lcdmSetValues(g_defaultHpRegenProfile, game->defeatedEnemies);
                ++g_lcdmScoreBlinkPhase;
                break;
            }
        }
        if (g_vfStageControlFlags)
            SubmitRenderCallback(MFBT_DrawFightResultTransition, nullptr);
        shenRefreshUI();
        break;
    case 9:
        if (g_vfStageControlFlags) {
            MFBT_ReleaseResources();
            MFBT_ReleaseTextSurfaces();
            SetFightResultHelp(1, 0, 0, 0);
        }
        g_vfStageControlFlags = 0;
        CAME_SetCombatCameraActive(0);
        SetNewAuthorGameState(9);
        SetNewAuthorGameState(0);
        shenUpdateInputsInto(((PadCaptureEntry *)(game->inputBuffer)));
        PADC_ReleaseEntry(game->u.padCapture);
        if (game->inputLockOnStart == 1)
            ryoReleaseControlBlock();
        vfDeactivateEnemySlots(game);
        vfReleaseFightGroundEffects();
        vfFreeStageObjects();
        vfFreeFighterStyles();
        vfReleaseGauge();
        vfFreeBattlePack(game);
        if (g_vfBattlePlayerModel) {
            PAKF_ReleaseCharacterModel(g_vfBattlePlayerModel);
            g_vfBattlePlayerModel = nullptr;
        }
        if (g_vfBattlePlayerHierarchy) {
            PAKF_ReleaseModelInstance(g_vfBattlePlayerHierarchy);
            g_vfBattlePlayerHierarchy = nullptr;
        }
        if (g_vfSavedPlayerHierarchy) {
            MHND_Disable(game->playerCharacter);
            CLMD_RestoreVertexBindings(game->playerCharacter);
            game->playerCharacter->model = g_vfSavedPlayerHierarchy;
            if (g_vfPlayerModelRestoreState) {
                IMGM_SetSelectedModelTransform(game->playerCharacter, ((Matrix4x4 *)(g_vfPlayerModelRestoreState)));
                g_vfPlayerModelRestoreState = 0;
            }
            CLMD_RequestRebind(game->playerCharacter);
            g_vfSavedPlayerHierarchy = nullptr;
        }
        CAME_SetLookAroundEnabled(1);
        vfUpdateUI(game);
        if (game->battleType == 5)
            UI_SICNClearAll();
        g_motionSoundEnabled = 1;
        g_bIsFighting = 0;
        UI_SetDefaultHelp(((int8_t)(game->helpIconId)), 0);
        lcdmInit(0);
        if (game->u2.savedFilmExtent != 0.0f)
            FILM_SetExtent(film, 1, ((int32_t)(game->u2.savedFilmExtent)));
#if !defined(SHENMUE_TARGET_S1_DC_JP)
        if (((int8_t)(GetVideoMode())) == 'P')
            ClearPalPresentationOverride();
#endif
        HLib_DestroyTask(game->gameInfoTask);
        HLib_DestroyTask(game->collisionTask);
        HLib_DestroyCurrentTask();
        vfFreeEnemySlots();
        vfFreeFormations();
        vfFreeAreaMasks();
        vfFreeAnchors();
        vfFreeFightStage();
        return;
    default:
        break;
    }
    ++game->frameCount;
    if (!(game->flags & 0x18U))
        ++game->activeBattleFrames;
    g_mfbtCurrentDefeatedEnemies = ((int32_t)(game->defeatedEnemies));
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character) {
            if (((uint16_t)(slot->tickFrames)) < 65500)
                ++slot->tickFrames;
            if (slot->isRunning & 1U) {
                if (slot->fighter && slot->state == 2)
                    motCalcDeltaXZFromAnimTime(((MotionInformationWork *)(slot->motion)), slot->fighter->knockbackStrength * 1.0f, &slot->fighter->moveDelta);
                else
                    motCalcDeltaXZFromAnimTime(((MotionInformationWork *)(slot->motion)), 1.0f, &scratch);
            }
        }
    }
    vfQueueVoiceReaction_VFMADataPtr(game);
    HLib_TransferTaskData(game->task, game->gameInfoTask);
}

bool vfActivateCharacter(Character *character) {
    VFFormationGroup *formation;
    VFEnemySlot *slot;
    uint8_t index;
#if defined(SHENMUE_S1_SHC)
    VFMAData *const game = ((VFMAData *)(VFMA_GetActiveTaskData()));
#else
    VFMAData *const game = VFMA_GetWork();
#endif
    if (!game)
        return false;

    for (index = 0; index < g_pFightStage->enemyCount; ++index) {
        VFFormationGroup *candidate = &(g_pFightStage->formations[index]);
        if (candidate->character == character && !candidate->state) {
            formation = &(*candidate);
            slot = candidate->slot;
            break;
        }
    }
    slot->shouldSetPosition = 0;
    if (!slot->fighter) {
        slot->fighter = vfAllocateActor();
        slot->fighter->slot = vfAllocateSlotRuntime();
    }
    if (g_pFightStage->activeFightersByTeam[0] + g_pFightStage->activeFightersByTeam[1] == 6) {
        const uint8_t victim = vfPickOpponentSlotByPriority(game, ((uint8_t)(formation->selectFlags)));
        if (victim == 99) {
            vfEnemySlotResetAndRestartCycle_s1(game, slot);
            return false;
        }
        vfEnemySlotResetAndRestartCycle_s1(game, game->battleMeta.groups[victim]);
    }
    return game->state == 3 && slot->state != 2 && vfActivateFormation(game, formation);
}

int32_t shenQueryFightTaskOrRegistryValue(Character *character) {
    uint8_t i;
    const VFMAData *game;
    switch ((intptr_t)character) {
    case -1:
        if ((game = (const VFMAData *)VFMA_GetActiveTaskData()) && (game->flags & 2U))
            return 1;
        return 0;
    case -2:
        if ((game = (const VFMAData *)VFMA_GetActiveTaskData()) != nullptr)
            return (int32_t)game->extraValue;
        return 0;
    case -3:
        if ((game = (const VFMAData *)VFMA_GetActiveTaskData()) && (game->flags & 8U))
            return 1;
        return 0;
    case -4:
        if ((game = (const VFMAData *)VFMA_GetActiveTaskData()) && (game->flags & 0x10U))
            return 1;
        return 0;
    }
    for (i = 0; i < 16; ++i)
        if (g_vfFightRegistry[i].character == character)
            return ((uint8_t)(g_vfFightRegistry[i].slot));
    return -1;
}

float vfGetCharacterHealthRatio(Character *character) {
    uint8_t i;
    for (i = 0; i < 16; ++i)
        if (g_vfFightRegistry[i].character == character)
            return g_vfFightRegistry[i].health;
    return -1.0f;
}

int32_t VFMA_GetFightState() {
    if (!g_bIsFighting)
        return 2;
    return 1;
}

void VFMA_ToggleBattleState(int8_t mode) {
    VFMAData *const game = VFMA_GetWork();
    if (!game || game->state != 3)
        return;
    if (mode == 0)
        game->state = 6;
    else if (mode == 1) {
        game->state = 8;
        g_vfPostBtlWaitFrms = 1;
    } else if (mode == 2)
        game->flags |= 0x80U;
}

uint32_t VFMA_GetRemainingFrames() {
    Task *task;
    if ((task = HLib_FindTaskByOrder(9, 1)) != nullptr) {
        const VFMAData *const game = ((const VFMAData *)(HLib_GetTaskDataForTask(task)));
        if (game->guardEffectTimer != 0xffffffffU)
            return game->guardEffectTimer / 30U;
    }
    return 0xffffffffU;
}

uint32_t VFMA_GetCharacterFightFlags(Character *character) {
    uint8_t index;
    VFMAData *game;
#if defined(SHENMUE_S1_SHC)
    Task *task;
    if ((task = HLib_FindTaskByOrder(9, 1)) == nullptr)
        return 0;
    if ((game = (VFMAData *)HLib_GetTaskDataForTask(task)) == nullptr)
        return 0;
#else
    Task *const task = HLib_FindTaskByOrder(9, 1);
    if (!task)
        return 0;
    game = ((VFMAData *)(HLib_GetTaskDataForTask(task)));
    if (!game)
        return 0;
#endif
    index = vfFindCharacterSlot(game, character);
    if (index == 99)
        return 0;
    if (!game->characters[index])
        return 0;
    return game->actors[index]->triggerState;
}

bool vfTransitionToInactive(Character *character) {
    uint8_t i;
#if defined(SHENMUE_S1_SHC)
    Task *task;
    VFMAData *game;
    if ((task = HLib_FindTaskByOrder(9, 1)) == nullptr)
        return false;
    if ((game = (VFMAData *)HLib_GetTaskDataForTask(task)) == nullptr)
        return false;
#else
    VFMAData *const game = VFMA_GetWork();
    if (!game)
        return false;
#endif
    for (i = 0; i < g_pFightStage->maxEnemies; ++i) {
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[i]);
        if (slot->character != character)
            continue;
        if (slot->state != 3)
            return false;
        vfTransitionEnemySlotToInactive_s1(game, &(*slot));
        vfApplyEnemySlotAxisOffsetDecay(i);
        return true;
    }
    return false;
}

void VFMA_SetFieldOfViewForSearchOrClear(uint8_t mode) {
    Task *task;
    VFMAData *game;
    if ((task = HLib_FindTaskByOrder(9, 1)) == nullptr)
        return;
    game = ((VFMAData *)(HLib_GetTaskDataForTask(task)));
    game->battleType = mode;
    CAME_SetCombatCameraActive(1);
    if (game->battleType == 1 || game->battleType == 5) {
        CAME_SetCombatCameraAvailability(((int32_t)(game->actors[game->playerSlot]->targetingCharacter)));
        SetNewAuthorGameState(0);
    } else {
        SetNewAuthorGameState(10);
    }
}

void vfLoadFighterStyle(uint8_t style) {
    union ShenNameBytes area;
    char directory[32];
    char filename[32];
    void *data;
    static SHEN_CONSTEXPR const char *names[] = {"RYOU", "ZAKO1", "ZAKO2", "ZAKO3", "ZAKO4", "ENOKI", "CHAI", "ZAKO5", "NAGAS", "TSUKA", "MARU", "SERA", "FUKU",
        "MURA", "HATA", "HAMA", "HOGAN", "SATOS", "TERRY", "MBOS1", "KISYO", "DEKU", "TONY", "JONES", "DICK", "HARRY", "SMITH", "CHAI2", "KISY2", "KISY3",
        "COMM1", "GORO", "ZAKO6", "PEDRO", "WARU1", "WARU2", "CHALY", "TAKO1", "TAKO2", "TAKO3", "TAKO4", "TAKO5", "RBERT", "BOB", "PAURO", "OKA", "CHARY",
        "MURA2", "SATS2", "PEDR2", "TIME1", "TIME2", "TIME3", "TIME4", "TIME5", "COMM4", "COMM5", "FUKU2"};
    if (g_pFightStage->styles[style])
        return;

    area.value = g_areaId;
    sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, area.bytes[0], area.bytes[1], area.bytes[2], area.bytes[3]);
    sprintf(filename, "EN_%s.BIN", names[style]);
    data = ReadFile(directory, filename, SHEN_NAME4('F', 'I', 'G', 'H'));
    g_pFightStage->styles[style] = data;
}

void vfUpdateRenderOpacityForAll(VFMAData *game);

void vfDeactivateEnemySlots(VFMAData *game) {
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        VFEnemySlot *const slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character && slot->state != 4) {
            CHAR_SetRenderOpacity(slot->character, 1.0f);
            vfTransitionEnemySlotToInactive_s1(game, slot);
        }
    }
}

#if SHENMUE_IS_S1
void VF_NoOp_9() {
}
#endif

uint8_t vfFindCharacterSlot(VFMAData *game, Character *character) {
    uint8_t index;
    for (index = 0; index < 6; ++index) {
        if (game->characters[index] == character)
            return index;
    }
    return 99;
}

void UpdateFightDrawMode(void *unused0) {
#if defined(SHENMUE_TARGET_S1_DC_JP)
    if (PAUS_GetMenuPauseState())
#else
    if (g_framePresentationPermission && PAUS_GetMenuPauseState())
#endif
        g_prevHelpIconFlag = 1;
}

int8_t g_vfRefbFadeFrames = 10;
Vector4 g_vfRefbColourLimit = {1.0f, 0.2f, 0.2f, 0.33f};

void vfSetupRefb(VFMAData *game) {
    int32_t index;
    if (!g_framePresentationPermission)
        return;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        bool active;
        uint8_t state;
        VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (!slot)
            continue;
        if (!slot->character)
            continue;
        if (game->flags & 1U)
            return;
        if (((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == slot->character)
            continue;
        if (slot->wave->fightStyle == 20)
            continue;
        if (slot->wave->fightStyle == 28)
            continue;
        if (slot->wave->fightStyle == 29)
            continue;
        if (game->gameFlags & 0x4000000U) {
            active = 0;
        } else {
            state = slot->state;
            active = state == 2 || state == 3;
        }
        if (active) {
            slot->unknown0b4 += g_vfRefbColourLimit.x / g_vfRefbFadeFrames;
            slot->unknown0b8 += g_vfRefbColourLimit.y / g_vfRefbFadeFrames;
            slot->unknown0bc += g_vfRefbColourLimit.z / g_vfRefbFadeFrames;
            slot->unknown0c0 += g_vfRefbColourLimit.w / g_vfRefbFadeFrames;
            if (slot->unknown0b4 > g_vfRefbColourLimit.x)
                slot->unknown0b4 = g_vfRefbColourLimit.x;
            if (slot->unknown0b8 > g_vfRefbColourLimit.y)
                slot->unknown0b8 = g_vfRefbColourLimit.y;
            if (slot->unknown0bc > g_vfRefbColourLimit.z)
                slot->unknown0bc = g_vfRefbColourLimit.z;
            if (slot->unknown0c0 > g_vfRefbColourLimit.w)
                slot->unknown0c0 = g_vfRefbColourLimit.w;
            REFB_SetMode(slot->character, 1);
            REFB_SetColour(slot->character, ((const Vector4 *)(&slot->unknown0b4)));
        } else {
            slot->unknown0b4 -= g_vfRefbColourLimit.x / g_vfRefbFadeFrames;
            slot->unknown0b8 -= g_vfRefbColourLimit.y / g_vfRefbFadeFrames;
            slot->unknown0bc -= g_vfRefbColourLimit.z / g_vfRefbFadeFrames;
            slot->unknown0c0 -= g_vfRefbColourLimit.w / g_vfRefbFadeFrames;
            if (slot->unknown0b8 < 0.0f)
                slot->unknown0b8 = 0.0f;
            if (slot->unknown0bc < 0.0f)
                slot->unknown0bc = 0.0f;
            if (slot->unknown0c0 < 0.0f)
                slot->unknown0c0 = 0.0f;
            if (slot->unknown0b4 < 0.0f) {
                slot->unknown0b4 = 0.0f;
                REFB_SetMode(slot->character, 0);
            } else {
                REFB_SetMode(slot->character, 1);
                REFB_SetColour(slot->character, ((const Vector4 *)(&slot->unknown0b4)));
            }
        }
    }
}

void vfReleaseFightGroundEffects() {
    uint8_t index;
    for (index = 0; index < 5; ++index) {
        EFFE_StopInstance(0, ((uint8_t)(g_vfFightGroundTaskSlots[index])));
        EFFE_ReleaseInstance(0, ((uint8_t)(g_vfFightGroundTaskSlots[index])));
    }
}

void CLMD_RequestRebind(Character *character) {
    ClothModelWork *work;
    if ((work = (ClothModelWork *)GetHeapMemoryForMODL(character, COMPONENT_CLMD)) != nullptr) {
        if (work->flags & 0x40U)
            work->flags &= ~0x40U;
        work->flags |= 0x20U;
        work->setupCountdown = 2;
    }
}

#if !defined(SHENMUE_S1_SHC)
Matrix4x4 *IMGM_SetSelectedModelTransform(Character *character, Matrix4x4 *transform) {
    PackModel *const model = IMGM_GetSelectedModel(character);
    if (model && model->model) {
        Matrix4x4 *const previous = ((Mt5Object *)(model->model))->transform;
        ((Mt5Object *)(model->model))->transform = transform;
        return previous;
    }
    return nullptr;
}
#endif

#if SHENMUE_IS_S1
void IMGM_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void IMGM_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t IMGM_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t IMGM_ReturnOne_0() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void IMGM_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void IMGM_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void IMGM_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_EU)
void RequestPalPresentationReset(void) {
    if (!g_palPresentationOverride)
        g_palPresentationOverride = -1;
}
#endif

void EnablePalPresentationOverride() {
#if !defined(SHENMUE_TARGET_S1_DC_EU)
    if (!g_palPresentationOverride)
#endif
        g_palPresentationOverride = 1;
}

void ClearPalPresentationOverride() {
    g_palPresentationOverride = 0;
}

void vfmaAssignHmdlReferences(VFMAData *game, VFEnemySlot *slot) {
    int32_t lowestIndex;
    int32_t index;
    BTPKTaskData *const pack = game->packData;
    if (!pack)
        return;
    if (slot->modelSlotIndex == -1)
        slot->model = slot->character->model;
    else
        pack->packModels->slots[slot->modelSlotIndex].state = PKMLS_PendingFree;
    lowestIndex = 1000;
    for (index = 0; index < 12; ++index) {
        if (pack->packModels->slots[index].state != PKMLS_Loaded)
            continue;
        if (((int8_t)(pack->packModels->slots[index].battle70Index)) < lowestIndex) {
            lowestIndex = ((int8_t)(pack->packModels->slots[index].battle70Index));
            pack->modelIndex = index;
        }
    }
    if (lowestIndex == 1000) {
        slot->character->model = slot->model;
    } else {
        slot->character->model = pack->packModels->slots[pack->modelIndex].model;
        slot->modelSlotIndex = ((int8_t)(pack->modelIndex));
        pack->packModels->slots[pack->modelIndex].state = PKMLS_Used;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int32_t kVfContactEffectorNodes[7] = {33, 26, 0, 3, 6, 17, 11};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint32_t kVfContactEffectorHeightBits[7] = {0x3e051eb8U, 0x3e051eb8U, 0x3e2e147aU, 0x3e4cccccU, 0x3e4cccccU, 0x3e199999U, 0x3e199999U};
#endif
