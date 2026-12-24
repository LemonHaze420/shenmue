#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"

#if !MATCHING
void vfRotateRootTranslation(int32_t yaw, const Vector3 *input, Vector3 *output);
#endif

#define VF_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define VF_MOVE_USAGE(bank, slot) (*VFMoveUsage(bank, slot))
#define VF_ACTOR_REF_PARAM VFActor *actorPointer
#define VF_ACTOR_REF_ARG(x) (&(x))
#define VF_MIN_U8(a, b) VFMinU8(a, b)
static uint8_t VFMinU8(uint8_t a, uint8_t b) {
    return b < a ? b : a;
}

VFActionBitsType VFActionBits(SHEN_CREF(VFActionStorage) action) {
    return *((const VFActionBitsType *)(&action));
}
uint16_t *VFMoveUsage(size_t bank, size_t slot) {
    return &g_wzogUsageCounts[bank][slot];
}

uint16_t ReadBigEndian16(const SHEN_BYTE *bytes) {
    return ((uint16_t)((((uint16_t)(bytes[0])) << 8U) | ((uint16_t)(bytes[1]))));
}

uint32_t ReadBigEndian32(const SHEN_BYTE *bytes) {
    return (((uint32_t)(bytes[0])) << 24U) | (((uint32_t)(bytes[1])) << 16U) | (((uint32_t)(bytes[2])) << 8U) | ((uint32_t)(bytes[3]));
}

float ReadBigEndianFixed16(const SHEN_BYTE *bytes) {
    return ((float)(((int32_t)(ReadBigEndian32(bytes))))) / 65536.0f;
}

void vfActorUpdateState(VF_ACTOR_REF_PARAM, VFActor *opponent);
static void vfUpdateVisibleDistance(VFActor *actor);

void vfSelectDefaultReactionAndGuardAnims(VFActor *actor) {
    size_t index;
    size_t targetIndex;
    constexpr SHEN_ARRAY(uint16_t, 3, baseOffsets) = {0x0000U, 0x0010U, 0x0014U};
    constexpr SHEN_ARRAY(uint16_t, 3, defaultOffsets) = {0x0126U, 0x0128U, 0x012aU};
    constexpr SHEN_ARRAY(uint16_t, 3, lowHpOffsets) = {0x0142U, 0x0128U, 0x012aU};
    constexpr SHEN_ARRAY(uint16_t, 3, farOffsets) = {0x012cU, 0x012eU, 0x0130U};
    const uint16_t (*offsets)[3];
    SHEN_ARRAY(int16_t *, 3, destinations);

    if (!actor->game || !actor->animationTable)
        return;
    targetIndex = ((size_t)(((uint8_t)(actor->targetSlotIndex))));
    if (actor->game->battleType == 2U && targetIndex < VF_COUNT(actor->FMW_U6 contactPoints) && actor->FMW_U6 contactPoints[targetIndex] < 4.0f) {
        actor->defaultReactionAnimationId = 1327;
        actor->defaultGuardAnimationId = 1325;
        actor->defaultStanceAnimationId = 1326;
        return;
    }

    offsets = &baseOffsets;
    if (actor->fightStyleIndex != 0U) {
        const uint8_t aiCommand = actor->slot ? actor->slot->VFSRS_U4_U currentHpRegenerationPhase : 0U;
        if (actor->fightStyleIndex == 6U || actor->fightStyleIndex == 0x1bU) {
            offsets = aiCommand <= 1U ? &defaultOffsets : &lowHpOffsets;
        } else if (actor->fightStyleIndex == 0x1cU || actor->fightStyleIndex == 0x1dU) {
            offsets = aiCommand <= 2U ? &defaultOffsets : &lowHpOffsets;
        } else if ((actor->stateFlags & 0x0cU) != 0U) {
            offsets = &defaultOffsets;
        }
    } else if (actor->FMW_U1 targetActor && actor->guardLevel > actor->FMW_U1 targetActor->guardLevel) {
        if (actor->currentHp < actor->maximumHp / 2) {
            offsets = &lowHpOffsets;
        } else if (targetIndex < VF_COUNT(actor->FMW_U6 contactPoints) && actor->FMW_U6 contactPoints[targetIndex] >= 4.0f) {
            offsets = &farOffsets;
        } else {
            offsets = &defaultOffsets;
        }
    }

    destinations[0] = &actor->defaultReactionAnimationId;
    destinations[1] = &actor->defaultGuardAnimationId;
    destinations[2] = &actor->defaultStanceAnimationId;
    for (index = 0; index < (sizeof(destinations) / sizeof((destinations)[0])); ++index) {
        const uint16_t offset = (*offsets)[index];
        *destinations[index] = ((int16_t)((((uint16_t)(actor->animationTable[offset])) << 8U) | ((uint16_t)(actor->animationTable[offset + 1U]))));
    }
}

bool ResolveMoveSetSlot(uint8_t fighterId, size_t *bankIndex, uint8_t *moveId) {
    if (fighterId < 0x20U) {
        (*bankIndex) = 0;
        (*moveId) = fighterId;
        return true;
    }
    if (fighterId < 0x40U) {
        (*bankIndex) = 1;
        (*moveId) = ((uint8_t)(fighterId - 0x20U));
        return true;
    }
    if (fighterId < 0x50U) {
        (*bankIndex) = 2;
        (*moveId) = ((uint8_t)(fighterId - 0x40U));
        return true;
    }
    return false;
}

void vfRegisterAnimSetMoveUsage(uint8_t fighterId) {
    size_t index;
    const MoveSetRuntimeState *moveSet;
    size_t bankIndex = 0;
    uint8_t moveId = 0;
    if (!ResolveMoveSetSlot(fighterId, &(bankIndex), &(moveId)))
        return;
    moveSet = &(g_playerStats.moveSets[bankIndex]);
    for (index = 0; index < moveSet->count; ++index) {
        if (moveSet->moveValue[index] != moveId)
            continue;
        ++VF_MOVE_USAGE(bankIndex, index);
        return;
    }
}

void vfInitAnimTypeLUT(const VFMAData *game) {
    memset(g_vfMoveAnimTypeLut, 0, sizeof(g_vfMoveAnimTypeLut));
    figpResolveAnimID(game);
}

const SHEN_BYTE *FindDynaEntry(uint32_t id) {
    uint32_t token;
    uint32_t chunkSize;
    const SHEN_BYTE *payload;
    uint32_t size;
    uint32_t cursor;
    const SHEN_BYTE *const chunk = PACK_GetCurrentDYNAChunk();
    if (!chunk)
        return nullptr;
    token = 0;
    chunkSize = 0;
    memcpy(&token, chunk, sizeof(token));
    memcpy(&chunkSize, chunk + 4, sizeof(chunkSize));
    if (token != kDynaToken || chunkSize < 8) {
        return nullptr;
    }
    payload = chunk + 8;
    size = chunkSize - 8;
    cursor = 0;
    while (cursor + 8 <= size) {
        uint32_t total;
        uint32_t entryId = 0;
        uint32_t stride = 0;
        memcpy(&entryId, payload + cursor, sizeof(entryId));
        memcpy(&stride, payload + cursor + 4, sizeof(stride));
        total = stride ? stride : size - cursor;
        if (total < 8 || total > size - cursor)
            return nullptr;
        if (entryId == id)
            return payload + cursor + 8;
        if (!stride)
            break;
        cursor += stride;
    }
    return nullptr;
}

uint16_t ReadPackedU16(const void *value) {
    uint16_t result = 0;
    memcpy(&result, value, sizeof(result));
    return result;
}

void WritePackedU16(void *destination, uint16_t value) {
    memcpy(destination, &value, sizeof(value));
}

void vfUpdateRyoFacing(VFActor *actor) {
    Vector3 offset;
    Vector3 rotated;
    if (actor->game->battleType != 4U || actor->fightStyleIndex != 0U)
        return;
    if ((actor->currentAnimationEndFrame != 1U || (actor->hitStateFlags & 0x08000000U) == 0) && (actor->hitFlags & 0x00001010U) == 0)
        return;
    offset.x = 0.0f;
    offset.z = -3.0f;
    vfRotateRootTranslation(-((int16_t)(actor->facingAngle)), &offset, &rotated);
    actor->FMW_U1 targetActor->position.x = actor->position.x + rotated.x;
    actor->FMW_U1 targetActor->position.z = actor->position.z + rotated.z;
}

void vfSelectCombatShadowLights(VFActor *actor);

void vfMoveToNearestPointFor70MB(VFActor *actor) {
    size_t boundaryIndex;
    const Vector3 *boundary;
    uint8_t index;
    uint8_t enemyCount;
    bool inBoundary;
    const VFAnchor *nearest;
    float nearestDistance;
    uint8_t anchorCount;
    constexpr SHEN_ARRAY(Vector3, 4, kSpawnBoundaries) = {SHEN_ARRAY_BEGIN{6.7378998f, 66.300499f, 3.9200001f}, {16.335501f, 56.970299f, 3.0699999f},
        {44.741699f, 35.4002f, 1.49f}, {57.3997f, 35.758499f, 2.73f} SHEN_ARRAY_END};
    if (!actor->game || g_areaId != SHEN_NAME4('M', 'F', 'B', 'T') || actor->game->battleType == 3U) {
        return;
    }
    inBoundary = false;
    for (boundaryIndex = 0; boundaryIndex < sizeof(kSpawnBoundaries) / sizeof((kSpawnBoundaries)[0]); ++boundaryIndex) {
        float dx;
        float dz;
        boundary = &(kSpawnBoundaries)[boundaryIndex];
        dx = actor->position.x - boundary->x;
        dz = actor->position.z - boundary->y;
        if (SHEN_SQRT(dx * dx + dz * dz) < boundary->z) {
            inBoundary = true;
            break;
        }
    }
    if (!inBoundary)
        return;

    nearest = nullptr;
    nearestDistance = 999.0f;
    anchorCount = VF_MIN_U8(g_vfAnchorCount, ((uint8_t)(kAnchorCapacity)));
    enemyCount = VF_MIN_U8(g_pFightStage->maxEnemies, ((uint8_t)(kEnemyCapacity)));
    for (index = 0; index < anchorCount; ++index) {
        uint8_t enemyIndex;
        bool occupied;
        float dx;
        float dz;
        float distance;
        const VFAnchor *anchor = &(g_pFightStage->anchors[index]);
        if (anchor->enabled != 1U || anchor->excludeFromSelection != 0U)
            continue;
        occupied = false;
        for (enemyIndex = 0; enemyIndex < enemyCount; ++enemyIndex) {
            Vector3 enemyPosition;
            float enemyDx;
            float enemyDz;
            Character *const enemy = g_pFightStage->enemySlots[enemyIndex].character;
            if (!enemy)
                continue;
            enemyPosition = GetPositionForEntity(&enemy->entity.node);
            enemyDx = anchor->position.x - enemyPosition.x;
            enemyDz = anchor->position.z - enemyPosition.z;
            if (enemyDx * enemyDx + enemyDz * enemyDz < 4.0f) {
                occupied = true;
                break;
            }
        }
        if (occupied)
            continue;
        dx = actor->position.x - anchor->position.x;
        dz = actor->position.z - anchor->position.z;
        distance = SHEN_SQRT(dx * dx + dz * dz);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearest = &(*anchor);
        }
    }
    actor->position.x = nearest ? nearest->position.x : 32.080002f;
    actor->position.z = nearest ? nearest->position.z : 100.12f;
}
void vfUpdateHPRegeneration(VFActor *actor);

void UpdateSlotRuntimeMetricsAndTimers(VFActor *actor) {
    VFSlotRuntimeState *slot = actor->slot;
    VFActor *target = actor->FMW_U1 targetActor;
    uint8_t index;
    for (index = 0; index < kBattleSlots; ++index) {
        if (g_pFightMain->characters[index]) {
            target = g_pFightMain->actors[index];
            slot->healthDifferences[index] = (int16_t)(actor->currentHp - target->currentHp);
            slot->VFSRS_U4_U facingAngleDifferences[index] = (int16_t)SHEN_FABS((float)((int16_t)actor->facingAngle - (int16_t)actor->contactAngles[index]));
        }
    }
    slot->field50 = (uint8_t)NextVFFrameEventRandomWord();
    slot->reserved51[0] = (SHEN_BYTE)NextVFFrameEventRandomWord();
    *(uint16_t *)&slot->reserved51[1] = NextVFFrameEventRandomWord();
    if (*(uint16_t *)&slot->VFSRS_U4_U previousUpdateIndex < 0xffff)
        ++*(uint16_t *)&slot->VFSRS_U4_U previousUpdateIndex;
    if (*(uint16_t *)&slot->VFSRS_U4_U byteaa < 60000)
        ++*(uint16_t *)&slot->VFSRS_U4_U byteaa;
    if ((actor->hitStateFlags2 & 0x40000U) == 0) {
        if (*(uint16_t *)&slot->VFSRS_U4_U reserved9d[1] > 0)
            --*(uint16_t *)&slot->VFSRS_U4_U reserved9d[1];
    } else {
        *(uint16_t *)&slot->VFSRS_U4_U reserved9d[1] = slot->specialTimerInitial;
    }
    if ((actor->hitStateFlags2 & 0x1c000U) != 0)
        ++slot->VFSRS_U4_U fielda2;
    else
        slot->VFSRS_U4_U fielda2 = slot->VFSRS_U4_U byteb9 = 0;
    if ((target->hitStateFlags2 & 0x1c000U) != 0)
        ++*(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[0];
    else
        *(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[0] = 0;
    if ((target->hitStateFlags2 & 0x1000U) != 0) {
        if (*(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[2] < 0xff)
            ++*(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[2];
    } else if (*(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[2] > 0) {
        --*(uint16_t *)&((SHEN_BYTE *)&slot->VFSRS_U4_U fielda4)[2];
    }
    if ((actor->hitStateFlags2 & 0x80000U) != 0) {
        if (slot->VFSRS_U4_U downedFrames < 240)
            slot->VFSRS_U4_U downedFrames += 3;
    } else if (slot->VFSRS_U4_U downedFrames > 0) {
        --slot->VFSRS_U4_U downedFrames;
    }
    if (slot->VFSRS_U4_U framesRemaining > 0)
        --slot->VFSRS_U4_U framesRemaining;
    if ((target->hitStateFlags2 & 0x10000000U) != 0) {
        if (slot->VFSRS_U4_U fieldb2 < 240)
            slot->VFSRS_U4_U fieldb2 += 8;
    } else if (slot->VFSRS_U4_U fieldb2 > 0) {
        --slot->VFSRS_U4_U fieldb2;
    }
    if ((actor->motionFlags & 0x10000000U) != 0) {
        if (slot->VFSRS_U4_U currentForcedReactionFrames < 0xff)
            ++slot->VFSRS_U4_U currentForcedReactionFrames;
    } else {
        slot->VFSRS_U4_U currentForcedReactionFrames = 0;
    }
    if ((actor->motionFlags & 0x800000U) != 0 && (uint16_t)slot->VFSRS_U4_U currentStageHitResponseFrames < 60000)
        ++slot->VFSRS_U4_U currentStageHitResponseFrames;
    if (slot->VFSRS_U4_U hpPhaseIncrement > 0)
        --slot->VFSRS_U4_U hpPhaseIncrement;
}

static const uint8_t kChai2[56] = {0x20, 0x20, 0x40, 0x00, 0x00, 0x00, 0xff, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xc0, 0x60, 0x20, 0x20,
    0x20, 0x40, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x50, 0x40, 0x40, 0x60, 0xa0, 0xa0, 0x80, 0x80, 0xc0, 0x60, 0x00, 0x00, 0x00, 0x80, 0x60, 0x30, 0x30,
    0x30, 0x20, 0x20, 0x20, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x20};
static const uint8_t kKisy2[70] = {0x08, 0x08, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x30, 0x30, 0x00, 0xa0, 0xa0,
    0xa0, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x80, 0x80, 0x00, 0x80, 0x80, 0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x60, 0x60,
    0x00, 0x40, 0x40, 0x40, 0xc0, 0x50, 0x40, 0x00, 0x00, 0x00, 0x30, 0xa0, 0x30, 0x30, 0x00, 0x80, 0x80, 0x80, 0xc0, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xff};
static const uint8_t kKisy3[56] = {0x60, 0x60, 0x00, 0x20, 0x20, 0x20, 0x10, 0x00, 0x10, 0x00, 0x00, 0x00, 0x60, 0xff, 0x40, 0x40, 0x00, 0x30, 0x30,
    0x30, 0x20, 0x00, 0x10, 0x00, 0x00, 0x00, 0x30, 0x80, 0x20, 0x20, 0x00, 0x40, 0x40, 0x40, 0x20, 0x00, 0x30, 0x00, 0x00, 0x00, 0x20, 0x40, 0x08, 0x08,
    0x00, 0x80, 0x80, 0x80, 0x50, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00};

void UpdateScenarioHpPhaseConfig(VFActor *actor) {
    VFSlotRuntimeState *slot = g_pFightMain->slotRuntime[(int8_t)actor->slotIndex];
    const uint8_t *profile = (const uint8_t *)actor->aiProfile;
    const int8_t player = g_pFightMain->playerSlot;
    const float hpFraction = (float)actor->currentHp / (float)actor->maximumHp;
    const uint8_t *config;
    int8_t phase;
    uint8_t *dst;
    uint8_t i;
    switch (actor->fightStyleIndex) {
    case 0x1b:
        if (hpFraction < 0.2f)
            phase = 3;
        else if (hpFraction < 0.5f)
            phase = 2;
        else if (hpFraction < 0.8f)
            phase = 1;
        else
            phase = 0;
        slot->VFSRS_U4_U currentHpRegenerationPhase = phase;
        config = kChai2 + (int8_t)(phase * 14);
        break;
    case 0x1d:
        if (hpFraction < 0.6f) {
            phase = 3;
            if (((g_pFightMain->actors[player]->groundContactFlags | actor->groundContactFlags) & 4U) == 0) {
                vfAssignVoiceFor(g_pFightMain, 4U);
                vfAssignVoiceFor(g_pFightMain, 6U);
                vfAssignVoiceFor(g_pFightMain, 5U);
            }
        } else if (hpFraction < 0.75f)
            phase = 2;
        else if (hpFraction < 0.9f)
            phase = 1;
        else
            phase = 0;
        slot->VFSRS_U4_U currentHpRegenerationPhase = phase;
        config = kKisy3 + (int8_t)(phase * 14);
        break;
    case 0x1c:
        config = kKisy2 + (int8_t)(slot->VFSRS_U4_U currentHpRegenerationPhase * 14);
        break;
    default:
        config = profile + 0x16;
        break;
    }
    dst = slot->phaseConfig;
    for (i = 0; i < 14; ++i)
        *dst++ = *config++;
    if ((uint8_t)slot->VFSRS_U4_U fieldb6 > 20U) {
        if (slot->phaseConfig[0] != 0)
            slot->phaseConfig[0] = 0xffU;
        if (slot->phaseConfig[1] != 0)
            slot->phaseConfig[1] = 0xffU;
        if (slot->phaseConfig[9] != 0)
            slot->phaseConfig[9] = 0xffU;
        slot->VFSRS_U4_U fieldb6 = 0;
    }
    if (g_pFightMain->battleType == 1) {
        if (actor->fightStyleIndex == 0x1dU) {
            if (actor->FMW_U6 contactPoints[player] < 5.0f)
                slot->phaseConfig[12] = 0;
        } else if ((g_pFightMain->battleMeta.waves[(int8_t)actor->slotIndex]->selectFlags & 0x80U) != 0) {
            slot->phaseConfig[9] = 0;
            slot->phaseConfig[3] = 0;
            slot->phaseConfig[4] = 0;
            slot->phaseConfig[5] = 0;
        }
    }
}

void UpdateCurrentAssistWindow(VFActor *actor) {
    static const float kRankAssist[8] = {2.5f, 2.5f, 1.0f, 0.0f, 1.5f, 0.5f, 2.0f, 0.7f};
    VFActor *const target = actor->FMW_U1 targetActor;
    VFMAData *const game = g_pFightMain;
    VFSlotRuntimeState *const slot = actor->slot;
    float assist;
    if ((target->hitStateFlags2 & 0x1c000) != 0)
        assist = slot->assistWindowGuard;
    else if ((target->groundContactFlags & 1) != 0)
        assist = game->battleType == 2 || game->battleType == 4 ? 1.5f : 1.2f;
    else if ((target->hitStateFlags2 & 0x104) == 0)
        assist = slot->assistWindowDefault;
    else
        assist = 2.5f;
    if (game->battleType == 5 && (int8_t)actor->slotIndex != game->playerSlot && game->remainingEnemies > 25) {
        const int8_t rank = game->enemyRanks[(int8_t)actor->slotIndex];
        const int32_t index = rank * 2;
        assist += kRankAssist[(uint8_t)((uint8_t)game->engagedEnemies >= (uint8_t)rank ? index + 1 : index)];
    }
    slot->assistWindowCurrent = assist;
}

void vfUpdatePoseWithSfx(VFActor *actor) {
    VFMAData *game;
    enum { kHpPeriodicDamage = 0x00040000U };
    enum { kPlayerAssist = 0x00010000U };
    (void)COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
    vfActorUpdateState(VF_ACTOR_REF_ARG(*actor)
                           ,
        actor->u1.targetActor
    );
    if ((actor->triggerMask & kHpPeriodicDamage) != 0) {
        const uint8_t period = ((uint8_t)(actor->hpTickPeriodFrames));
        if (period >= 2 && actor->game->frameCount % period)
            return;
        vfHandleImpactSfxAndDefeat(&((*actor)), 1, 2);
        return;
    }

    vfUpdateHPRegeneration(&((*actor)));
    game = actor->game;
    if (((int8_t)(actor->slotIndex)) != ((int8_t)(game->playerSlot)) || game->battleType == 4U || (actor->triggerMask & 0x00030000U) || game->hpDerivedTimer)
        return;
    actor->triggerMask |= kHpPeriodicDamage;
    actor->triggerMask &= ~0x04000000U;
    actor->hpTickPeriodFrames = 5;
}

void vfLatchNextAction(VFActor *actor) {
    actor->previousAction = actor->nextAction;
    if (*((const uint32_t *)(&actor->previousAction)))
        vfPreUpdateAction(actor);
}

void vfLatchQueuedAction(VFActor *actor) {
    actor->previousQueuedAction = actor->queuedAction;
    if (*((const uint32_t *)(&actor->previousQueuedAction)))
        UpdateVFQueuedActionLifecycle(actor);
}

int32_t vfGetMoveCategory(const VFActor *actor) {
    if (actor->hitStateFlags2 & 0x00000100U)
        return ((int32_t)(kVFMoveCategoryMasks[actor->moveId]));
    return 0;
}

void vfActorUpdateState(VF_ACTOR_REF_PARAM
    ,
    VFActor *opponent
) {
#define actor (*actorPointer)
    int8_t quadrant;
    uint32_t moveFlags;
    float ground;
    if ((actor.hitStateFlags2 & 0x10000002U) != 0 && (opponent->hitStateFlags2 & 0x100U) != 0) {
        actor.hitTimeout = 5;
    }
    if ((opponent->hitStateFlags2 & 0x2U) != 0 || (opponent->hitStateFlags2 & 0x100U) == 0) {
        if (actor.hitTimeout > 0)
            --actor.hitTimeout;
    }
    actor.previousHitStateFlags2 = actor.hitStateFlags2;
    actor.previousMotionFlags = actor.motionFlags;
    actor.previousAnimationId = actor.currentReactionAnimation;
    quadrant =
        vfStageResolveQuadrantForPointXZ(actor.FMWP_U2 contactCurrentPosition.x, actor.FMWP_U2 contactCurrentPosition.z, actor.cachedQuadrant);
    if (quadrant != actor.cachedQuadrant) {
        actor.previousQuadrant = ((int8_t)(actor.cachedQuadrant));
        actor.cachedQuadrant = quadrant;
    }

    moveFlags = actor.moveFlags & ~0x801U;
    if (actor.currentReactionAnimation == 0) {
        moveFlags |= 1U;
    } else if ((actor.moveFlags & 0x80U) != 0) {
        actor.temporaryAnimationParameter = actor.currentAnimationEndFrame;
        ++actor.currentAnimationEndFrame;
        ++actor.actionPhaseFrameCounter;
        if (actor.currentAnimationEndFrame > ((uint16_t)(actor.reactionAnimationEndFrame)))
            moveFlags |= 1U;
    }
    actor.moveFlags = moveFlags;
    vfUpdateAirborneAnimationTiming(&(actor));
    vfLatchNextAction(&(actor));
    *((uint32_t *)(&(actor.nextAction))) = 0;
    vfLatchQueuedAction(&(actor));
    vfDispatchQueuedReactionEvent(&(actor));
    vfUpdateAnimFlagsAndEvents(&(actor));
    actor.moveCategory = vfGetMoveCategory(&(actor));
    vfclUpdatePairingFacing(&(actor));
    UpdateVFKnockbackPhysics(&(actor));
    ground = shenCheckIntersectionWithOffset(actor.character, &(actor.u2.contactCurrentPosition));
    actor.targetGroundY = ground;
    actor.groundY = ground;
    vfUpdateGroundHeightAndEnemyContacts(&(actor));
    UpdateVFAutoAdvanceLanding(&(actor));
    vfUpdateMotionTargetPointAndParams(&(actor));
    vfSelectCombatShadowLights(&(actor));
    vfUpdateVisibleDistance(&(actor));
    actor.forwardX = -CalculateFixedSine(actor.facingYaw);
    actor.forwardZ = -CalculateFixedCosine(actor.facingYaw);
    vfUpdateRyoFacing(&(actor));
    vfMoveToNearestPointFor70MB(&(actor));
}
#undef actor

void vfSelectCombatShadowLights(VFActor *actor) {
    Character *const character = actor->character;

    CHAR_SetShadowMode(character, 0);
    switch (LGHT_GetMode()) {
    case 2: {
        int32_t index;
        int32_t nearest = -1;
        float nearestDistance = 1000.0f;
        Vector3 position;
        for (index = 0; index < 32; ++index) {
            float distance;
            lightDisableMaskBit(character, index);
            if (!GetLightEnabled(index))
                continue;
            GetLightPosition(index, &position);
            distance = CalculateDistanceSquaredBetweenPoints(&position, &actor->u2.contactCurrentPosition);
            if (nearestDistance > distance) {
                nearest = index;
                nearestDistance = distance;
            }
        }
        if (nearest != -1)
            lightEnableMaskBit(character, nearest);
        break;
    }
    case 3:
    default: {
        int32_t index;
        for (index = 0; index < 32; ++index) {
            if (index == 0 || index == 2)
                lightEnableMaskBit(character, index);
            else
                lightDisableMaskBit(character, index);
        }
        break;
    }
    }
}

static void vfUpdateVisibleDistance(VFActor *actor) {
    const uint8_t playerSlot = actor->game->playerSlot;
    int32_t visible = 0;
    if (actor->slotIndex == playerSlot || actor->slotIndex == actor->game->actors[playerSlot]->targetSlotIndex || actor->FMW_U6 contactPoints[playerSlot] < 5.0f)
        visible = 1;
    CHAR_SetWithinVisibleDistance(actor->character, visible);
}

uint8_t VF_GetAnimSetValue(uint8_t animSetIndex) {
    const SHEN_BYTE *moveSet;
    size_t bankIndex = 0;
    size_t localIndex = animSetIndex;
    if (animSetIndex < 0x20U) {
        bankIndex = 0;
    } else if (animSetIndex < 0x40U) {
        bankIndex = 1;
        localIndex -= 0x20U;
    } else if (animSetIndex < 0x50U) {
        bankIndex = 2;
        localIndex -= 0x40U;
    } else {
        return 0;
    }
    moveSet = ((const SHEN_BYTE *)(&g_playerStats.moveSets[bankIndex]));
    return ((uint8_t)(moveSet[localIndex * sizeof(uint16_t)]));
}

float VF_GetAnimSetImpactScale(uint8_t animSetIndex) {
    if (animSetIndex >= 0x50U)
        return 1.0f;
    return ((float)(((double)(VF_GetAnimSetValue(animSetIndex))) * 0.002 + 1.0));
}

float VF_GetLocalActorAnimScale(const VFActor *actor) {
    uint8_t animSetIndex;
    if (!actor->game || actor->slotIndex != ((uint8_t)(actor->game->playerSlot))) {
        return 1.0f;
    }
    if ((actor->hitFlags & 0x00040000U) != 0)
        return VF_GetAnimSetImpactScale(actor->fighterIdAlt2);
    animSetIndex = actor->fighterRankId;
    if (animSetIndex == 80U)
        animSetIndex = actor->fighterIdAlt;
    return VF_GetAnimSetImpactScale(animSetIndex);
}

void vfActorUpdateState_FightingMotionWork_FightingMotionWork(FightingMotionWork *actor, FightingMotionWork *target) {
    vfActorUpdateState(VF_ACTOR_REF_ARG(*actor), target);
}

bool vfFrameSkip36(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip37(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 12;
    return false;
}

bool vfFrameSkip38(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip39(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 12;
    return false;
}

bool vfFrameSkip40(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip41(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip42(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    return false;
}

bool vfFrameSkip43(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

bool vfFrameSkip44(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 8;
    return false;
}

void vfStageObjectResetHit(VFActor *actor);
bool vfFrameDisableStageObject(VFActor *actor, SHEN_CREF(SHEN_BYTE *) cursor) {
    actor->reactionProgramCounter = ((SHEN_BYTE *)(actor->reactionProgramCounter)) + 4;
    vfStageObjectResetHit(actor);
    return false;
}

void VF_NoOp_11(void) {
}

void VF_NoOp_12(void) {
}

void VF_NoOp_13(void) {
}

void VF_NoOp_14(void) {
}

void VF_NoOp_15(void) {
}

void VF_NoOp_16(void) {
}

void VF_NoOp_17(void) {
}

void VF_NoOp_18(void) {
}

void VF_NoOp_19(void) {
}

void VF_NoOp_20(void) {
}

void VF_NoOp_21(void) {
}

void VF_NoOp_22(void) {
}

void VF_NoOp_23(void) {
}

void VF_NoOp_24(void) {
}

void VF_NoOp_25(void) {
}

void VF_NoOp_26(void) {
}

#endif
