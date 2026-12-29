#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vf_internal_dc.h"

#define VF_CAMERA_COUNT(x) (sizeof(x) / sizeof((x)[0]))
#define VF_CAMERA_MIN(a, b) ((b) < (a) ? (b) : (a))
#define VF_CAMERA_MAX(a, b) ((a) < (b) ? (b) : (a))

uint8_t vfSelectAICommand(VFActor *actor, uint8_t phase, int16_t waitFrames);
void vfResetActorAICommandSlot(VFActor *actor);

uint8_t vfSelectRandomAICommandFromPool(VFActor *self, const uint8_t *pool, uint8_t count, int16_t waitFrames) {
    if ((int8_t)count > 0)
        return vfSelectAICommand(self, pool[(uint8_t)(int32_t)(RandomFloat() * count)], waitFrames);
}

uint8_t vfSelectAICommand(VFActor *actor, uint8_t phase, int16_t waitFrames) {
    uint32_t aiFlags;
    VFSlotRuntimeState *slot;
    const uint8_t *row;
    uint8_t index;
    size_t choice;
    uint8_t choiceCount;
    const uint8_t *selected;
    slot = actor->slot;
    aiFlags = slot->aiFlags;
    if ((aiFlags & 1U) == 0) {
        return ((uint8_t)(aiFlags));
    }

    slot->aiFlags = aiFlags & ~1U;
    slot->VFSRS_U4_U aiInputWait = 0;
    slot->VFSRS_U4_U aiCommand = phase;
    slot->VFSRS_U4_U fielda8 = ((uint16_t)(waitFrames));
    slot->VFSRS_U4_U aiInputStep = 0;
    slot->VFSRS_U4_U fieldb7 = 0;
    slot->field50 = ((uint8_t)(NextVFFrameEventRandomWord()));
    slot->VFSRS_U1 byte54 = 0x7fU;
    slot->VFSRS_U2 byte55 = 0x7fU;

    row = ((const uint8_t *)(actor->aiCommandTable));
    while (row[0] != 0x7fU && row[0] != phase)
        row += 17;
    if (row[0] == 0x7fU)
        return 0x7fU;

    choiceCount = 0;
    for (index = 0; index < 4U; ++index)
        choiceCount += row[1U + 4U * index] != 0x7fU;
    if (choiceCount == 0)
        return 0;
    choice = (NextVFFrameEventRandomWord() & 0xffU) % choiceCount;
    selected = row + 1U + 4U * choice;
    slot->VFSRS_U1 byte54 = selected[0];
    slot->VFSRS_U3 word56 = ((uint16_t)((slot->VFSRS_U3 word56 & 0x00ffU) | (((uint16_t)(selected[1])) << 8U)));
    slot->VFSRS_U2 byte55 = selected[2];

    slot->reserved58[0] = ((SHEN_BYTE)(selected[3]));
    return selected[3];
}

uint16_t vfRotateCameraSectorFlags(const VFActor *actor, uint16_t value);

uint16_t RotateVFCameraSector(const VFActor *actor, uint16_t value) {
    if ((int8_t)actor->slotIndex == g_pFightMain->playerSlot && (value & 0xf0) != 0xf0)
        return vfRotateCameraSectorFlags(actor, value);
    return value;
}

bool vfUpdateAIInput(VFActor *actor);

static void vfResetAICommandSlot(VFSlotRuntimeState *slot) {
    slot->VFSRS_U4_U aiInputWait = 0;
    slot->VFSRS_U4_U fielda8 = 0;
    slot->VFSRS_U4_U fieldb7 = 0;
    slot->VFSRS_U4_U aiCommand = 0;
    slot->VFSRS_U4_U aiInputStep = 0;
    slot->VFSRS_U1 byte54 = 0x7fU;
    slot->VFSRS_U2 byte55 = 0x7fU;
    slot->aiFlags = (slot->aiFlags & 0xffffdffeU) | 1U;
}
uint8_t NextVFScaledRandomIndex(uint8_t count) {
    uint32_t high;
    uint32_t index;
    if (count == 0)
        return 0;
    high = NextVFFrameEventRandomWord();
    index = ((uint32_t)(((float)(high)) * (1.0f / 32768.0f) * ((float)(count))));
    if (index >= count)
        index = count - 1U;
    return ((uint8_t)(index));
}

#if !defined(SHENMUE_S1_SHC)
bool vfStageCheckPointInQuadrantXZ(float x, float z, int8_t quadrant) {
    float intersections[4] = SHEN_ZERO;
    const VFAreaMask *area;
    uint8_t count;
    size_t index;
    bool outside;
    if (quadrant == -1)
        return false;
    area = &(g_pFightStage->areaMasks[quadrant]);
    if (area->active != 1)
        return false;
    if (area->shapeMode == 0) {
        const float x0 = VF_CAMERA_MIN(area->vertices[0].x, area->vertices[1].x);
        const float x1 = VF_CAMERA_MAX(area->vertices[0].x, area->vertices[1].x);
        const float z0 = VF_CAMERA_MIN(area->vertices[0].y, area->vertices[1].y);
        const float z1 = VF_CAMERA_MAX(area->vertices[0].y, area->vertices[1].y);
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

#if defined(SHENMUE_S1_SHC)
bool VFAreaCanReachQuadrant(int8_t facingQuadrant, int8_t quadrant) {
    uint8_t index;
    if (facingQuadrant == -1 || quadrant == -1)
        return false;
    if (quadrant < 32)
        index = 0;
    else {
        index = 1;
        quadrant -= 32;
    }
    if (g_pFightStage->areaMasks[facingQuadrant].quadrantMask[index] & (1U << (quadrant & 31)))
        return true;
    return false;
}

bool vfCanWarpBetweenQuadrants(int8_t first, int8_t second) {
    uint8_t index;
    if (first == -1 || second == -1)
        return false;
    if (second < 32)
        index = 0;
    else {
        index = 1;
        second -= 32;
    }
    if (g_pFightStage->areaMasks[first].retained28[index] & (1U << (second & 31)))
        return true;
    return false;
}
#else
bool VFAreaCanReachQuadrant(int8_t facingQuadrant, int8_t quadrant) {
    const VFAreaMask *area;
    uint32_t mask;
    if (facingQuadrant == -1 || quadrant == -1)
        return false;
    area = &(g_pFightStage->areaMasks[facingQuadrant]);
    mask = quadrant < 32 ? area->quadrantMaskLow : area->quadrantMaskHigh;
    return ((mask >> (quadrant & 31)) & 1U) != 0;
}
#endif

Vector2 VFAreaCenter(const VFAreaMask *area) {
    Vector2 center;
    center.x = (area->vertices[0].x + area->vertices[1].x) * 0.5f;
    center.y = (area->vertices[0].y + area->vertices[1].y) * 0.5f;
    return center;
}

int8_t g_vfFacingQuadrantScratch[256] = SHEN_ZERO;

uint8_t BuildVFFacingQuadrantPath(VFActor *actor, int8_t start, int8_t target) {
    uint8_t length;
    int8_t *path;
    int8_t compressed[184];
    int8_t rawIndex;
    int16_t candidate;
    int16_t output;
    uint8_t copied;
    Vector2 targetCenter;
    int16_t last = 0;
    int8_t current = start;
    uint8_t direction = 0;
    uint8_t selected = 0;
    bool blocked = false;
    targetCenter = VFAreaCenter(&g_pFightStage->areaMasks[target]);
    while (true) {
        Vector2 center;
        int8_t next;
        g_vfFacingQuadrantScratch[last] = current;
        g_vfFacingQuadrantScratch[last + 128] = current;
        center = VFAreaCenter(&g_pFightStage->areaMasks[current]);
        if (current == target)
            break;
        if (VFAreaCanReachQuadrant(current, target)) {
            g_vfFacingQuadrantScratch[++last] = target;
            break;
        }
        if (SHEN_FABS(targetCenter.y - center.y) <= SHEN_FABS(targetCenter.x - center.x))
            direction = targetCenter.x > center.x ? 1U : 3U;
        else
            direction = targetCenter.y > center.y ? 0U : 2U;
        next = g_pFightStage->areaMasks[current].neighbors[direction];
        if (next == -1) {
            blocked = true;
            break;
        }
        current = next;
        if (++last >= 128)
            break;
    }

    if (blocked && current != -1) {
        const int8_t blockedQuadrant = current;
        int8_t sideCurrent[2];
        uint8_t sideDirection[2];
        bool ended[2] = {false, false};
        float bestDistance[2] = {999.0f, 999.0f};
        int8_t bestQuadrant[2] = {-1, -1};
        bool reached = false;
        sideCurrent[0] = current;
        sideCurrent[1] = current;
        sideDirection[0] = ((uint8_t)((direction - 1U) & 3U));
        sideDirection[1] = ((uint8_t)((direction + 1U) & 3U));
        last = ((uint8_t)(last + 1));
        while (last < 128) {
            uint8_t side;
            for (side = 0; side < 2; ++side) {
                Vector2 center;
                float dx;
                float dz;
                float distance;
                int turn;
                uint8_t nextDirection;
                const VFAreaMask *area;
                int8_t next;
                if (ended[side])
                    continue;
                center = VFAreaCenter(&g_pFightStage->areaMasks[sideCurrent[side]]);
                dx = center.x - targetCenter.x;
                dz = center.y - targetCenter.y;
                distance = SHEN_SQRT(dx * dx + dz * dz);
                if (bestDistance[side] > distance) {
                    bestDistance[side] = distance;
                    bestQuadrant[side] = sideCurrent[side];
                }
                turn = side == 0 ? 1 : -1;
                nextDirection = sideDirection[side];
                area = &(g_pFightStage->areaMasks[sideCurrent[side]]);
                if (area->neighbors[(nextDirection + turn) & 3] != -1) {
                    nextDirection = ((uint8_t)((nextDirection + turn) & 3));
                } else if (area->neighbors[nextDirection] == -1) {
                    nextDirection = ((uint8_t)((nextDirection - turn) & 3));
                    if (area->neighbors[nextDirection] == -1)
                        nextDirection = ((uint8_t)((nextDirection - turn) & 3));
                }
                sideDirection[side] = nextDirection;
                next = area->neighbors[nextDirection];
                g_vfFacingQuadrantScratch[side * 128 + last] = next;
                if (next == target || VFAreaCanReachQuadrant(next, target)) {
                    if (next != target)
                        g_vfFacingQuadrantScratch[side * 128 + ++last] = target;
                    selected = side;
                    reached = true;
                    break;
                }
                if (next == blockedQuadrant) {
                    ended[side] = true;
                    break;
                }
                sideCurrent[side] = next;
            }
            if (reached || (ended[0] && ended[1]))
                break;
            ++last;
        }
        if (!reached) {
            int8_t best;
            selected = bestDistance[0] <= bestDistance[1] ? 0U : 1U;
            best = bestQuadrant[selected];
            for (last = 0; last < 128; ++last) {
                if (g_vfFacingQuadrantScratch[last] == best) {
                    selected = 0;
                    break;
                }
                if (g_vfFacingQuadrantScratch[last + 128] == best) {
                    selected = 1;
                    break;
                }
            }
        }
    }

    length = ((uint8_t)(last + 1));
    path = &g_vfFacingQuadrantScratch[selected * 128];
    path[length] = -1;
    compressed[0] = path[0];
    rawIndex = 0;
    for (candidate = length - 1; candidate > 0; --candidate) {
        if (path[candidate] == compressed[0])
            rawIndex = ((int8_t)(candidate));
    }
    for (output = 0; output < ((int8_t)(length)); ++output) {
        int16_t candidate = length - 1;
        while (candidate > rawIndex) {
            if (VFAreaCanReachQuadrant(compressed[output], path[candidate])) {
                --candidate;
                break;
            }
            --candidate;
        }
        rawIndex = ((int8_t)(candidate + 1));
        compressed[output + 1] = path[rawIndex];
        if (compressed[output + 1] == -1)
            break;
    }
    copied = 0;
    if (compressed[0] != -1) {
        do {
            if (copied >= 64)
                break;
            actor->facingQuadrantPath[copied] = compressed[copied];
            ++copied;
        } while (compressed[copied] != -1);
    }
    if (copied == 64)
        actor->facingQuadrantStep = -1;
    else
        actor->facingQuadrantPath[copied] = -1;
    return copied;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
uint8_t vfMoveAICommand(uint8_t move);
#else
uint8_t vfMoveAICommand(uint8_t move) {
    static constexpr SHEN_ARRAY(uint8_t, 32, kSet1) = {
        0, 1, 2, 3, 4, 5, 6, 14, 15, 16, 17, 18, 213, 1, 15, 31, 32, 33, 36, 0, 7, 8, 9, 10, 11, 12, 13, 19, 20, 214, 215, 9};
    static constexpr SHEN_ARRAY(uint8_t, 32, kSet2) = {
        7, 8, 9, 10, 11, 12, 13, 19, 20, 214, 215, 9, 30, 30, 34, 35, 37, 216, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 128, 0, 0};
    static constexpr SHEN_ARRAY(uint8_t, 16, kSet3) = {21, 22, 23, 24, 25, 26, 27, 21, 21, 28, 38, 39, 29, 40, 0, 0};
    if (move < 0x20U)
        return kSet1[move];
    if (move < 0x40U)
        return kSet2[move - 0x20U];
    if (move < 0x50U)
        return kSet3[move - 0x40U];
    return 0;
}
#endif

Vector2 VFFacingQuadrantBoundaryTarget(const VFAreaMask *current, const VFAreaMask *next, uint8_t direction) {
    float currentWidth;
    float nextWidth;
    float currentHeight;
    float nextHeight;
    const VFAreaMask *horizontal;
    const VFAreaMask *vertical;
    Vector2 point;
    if (current->shapeMode == 1) {
        switch (direction) {
        case 0:
            point.x = (next->vertices[2].x + next->vertices[3].x) * 0.5f;
            point.y = (next->vertices[2].y + next->vertices[3].y) * 0.5f;
            return point;
        case 1:
            point.x = (next->vertices[1].x + next->vertices[2].x) * 0.5f;
            point.y = (next->vertices[1].y + next->vertices[2].y) * 0.5f;
            return point;
        case 2:
            point.x = (next->vertices[0].x + next->vertices[1].x) * 0.5f;
            point.y = (next->vertices[0].y + next->vertices[1].y) * 0.5f;
            return point;
        case 3:
            point.x = (next->vertices[0].x + next->vertices[3].x) * 0.5f;
            point.y = (next->vertices[0].y + next->vertices[3].y) * 0.5f;
            return point;
        default:
            point.x = ((next->vertices[3].x + next->vertices[1].x) * 0.5f + (next->vertices[2].x + next->vertices[0].x) * 0.5f) * 0.5f;
            point.y = ((next->vertices[3].y + next->vertices[1].y) * 0.5f + (next->vertices[2].y + next->vertices[0].y) * 0.5f) * 0.5f;
            return point;
        }
    }
    currentWidth = SHEN_FABS(current->vertices[1].x - current->vertices[0].x);
    nextWidth = SHEN_FABS(next->vertices[1].x - next->vertices[0].x);
    currentHeight = SHEN_FABS(current->vertices[1].y - current->vertices[0].y);
    nextHeight = SHEN_FABS(next->vertices[1].y - next->vertices[0].y);
    horizontal = currentWidth <= nextWidth ? current : next;
    vertical = currentHeight <= nextHeight ? current : next;
    switch (direction) {
    case 0:
        point.x = (horizontal->vertices[0].x + horizontal->vertices[1].x) * 0.5f;
        point.y = current->vertices[0].y;
        return point;
    case 1:
        point.x = current->vertices[0].x;
        point.y = (vertical->vertices[0].y + vertical->vertices[1].y) * 0.5f;
        return point;
    case 2:
        point.x = (horizontal->vertices[0].x + horizontal->vertices[1].x) * 0.5f;
        point.y = current->vertices[1].y;
        return point;
    case 3:
        point.x = current->vertices[1].x;
        point.y = (vertical->vertices[0].y + vertical->vertices[1].y) * 0.5f;
        return point;
    default:
        return VFAreaCenter(next);
    }
}

static constexpr uint8_t kVFMainFallbackPhases[] = {201, 202, 201, 202};
static constexpr uint8_t kVFMainFarContactPhases[] = {204, 204, 201, 202};
static constexpr uint8_t kVFMainClearancePhases[] = {17, 20, 21, 18, 22, 23};
static constexpr uint8_t kVFMainContactPhases[] = {204, 204, 201, 202, 28, 28, 26, 27};
static constexpr uint16_t kVFMainCameraSectors[] = {32, 160, 128, 144, 16, 80, 64, 96};
static constexpr Vector2 kVFMainQuadrantOffsets[] = {{-5.0f, 0.0f}, {-3.1600001f, 3.1600001f}, {0.0f, 5.0f}, {3.1600001f, 3.1600001f}, {5.0f, 0.0f},
    {3.1600001f, -3.1600001f}, {0.0f, -5.0f}, {-3.1600001f, -3.1600001f}};

bool vfPhaseGatePasses(const VFSlotRuntimeState *slot, uint8_t value) {
    return value != 0 && value >= slot->field50;
}
void vfResetAIInputState(VFSlotRuntimeState *slot) {
    slot->VFSRS_U4_U aiInputWait = 0;
    slot->VFSRS_U4_U fielda8 = 0;
    slot->VFSRS_U4_U fieldb7 = 0;
    slot->VFSRS_U4_U aiCommand = 0;
    slot->VFSRS_U4_U aiInputStep = 0;
    slot->VFSRS_U1 byte54 = 0x7f;
    slot->VFSRS_U2 byte55 = 0x7f;
    slot->aiFlags = (slot->aiFlags & 0xffffdffeU) | 1U;
}

int8_t vfReturnState00(VFActor *unused, VFSlotRuntimeState *unused2) {
    return 0;
}

uint8_t vfCallbackNoOp(VFActor *unused, VFSlotRuntimeState *unused2) {
    return 0;
}

int8_t vfCallbackReject(VFActor *unused, VFSlotRuntimeState *unused2) {
    return -1;
}

uint8_t vfRefreshRandomPhaseRoll(VFActor *unused, VFSlotRuntimeState *slot_runtime) {
    if (!(*(uint16_t *)&slot_runtime->VFSRS_U4_U previousUpdateIndex & 0xf)) {
        slot_runtime->field50 = RandomInt();
        ++slot_runtime->VFSRS_U4_U fieldb6;
    }
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAICommand(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    if (slot_runtime->randomByte & 0x70) {
        const uint8_t (*pool)[8];
        if (self->hitStateFlags2 & 8)
            pool = style->command_pool_3c;
        else
            pool = style->command_pool_24;
        switch (self->fightStyleIndex) {
        case 6:
        case 0x14:
        case 0x1d:
            ++pool;
            break;
        case 0x1b:
            if ((int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase == 2)
                ++pool;
            else if ((int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase == 3)
                pool += 2;
            break;
        case 0x1c:
            if ((int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase == 1)
                ++pool;
            else if ((int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase > 1)
                pool += 2;
            break;
        }
        return vfSelectRandomAICommandFromPool(self, *pool, 8, 0);
    }
    return vfSelectAICommand(self, (uint8_t)(int32_t)(RandomFloat() * style->command_count), 0);
}
#endif

int8_t vfEvalRandomPhaseGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    uint8_t phase;
    if ((self->groundContactFlags & 1) || (self->hitStateFlags2 & 0xdd010) || (target->hitStateFlags2 & 0xdd010) ||
        self->FMW_U6 contactPoints[self->targetSlotIndex] > 3.0f)
        return -1;
    phase = (target->hitStateFlags2 & 8) ? slot_runtime->phaseConfig[1] : slot_runtime->phaseConfig[0];
    if (self->fightStyleIndex == 0x1d && target->FMW_U6 contactPoints[g_pFightMain->playerSlot] < 4.0f)
        phase >>= 2;
    if (!phase || phase < slot_runtime->field50)
        return -1;
    return 1;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAICommand(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = self ? ((const VFAIProfileBE *)(self->aiProfile)) : nullptr;
    if (!self || !style || !slot_runtime)
        return 0;
    if (((int8_t)slot_runtime->randomByte & 0x70) != 0) {
        uint8_t slice;
        const uint8_t(*pools)[8] = (self->hitStateFlags2 & 0x8) != 0 ? style->command_pool_3c : style->command_pool_24;
        slice = 0;
        switch (self->fightStyleIndex) {
        case 0x6:
        case 0x14:
        case 0x1D:
            slice = 1;
            break;
        case 0x1B:
            if (slot_runtime->VFSRS_U4_U currentHpRegenerationPhase == 2u)
                slice = 1;
            else if (slot_runtime->VFSRS_U4_U currentHpRegenerationPhase == 3u)
                slice = 2;
            break;
        case 0x1C: {
            const int8_t aiCommand = ((int8_t)(slot_runtime->VFSRS_U4_U currentHpRegenerationPhase));
            if (aiCommand == 1)
                slice = 1;
            else if (aiCommand > 1)
                slice = 2;
            break;
        }
        default:
            break;
        }
        return vfSelectAICommand(self, pools[slice][NextVFScaledRandomIndex(8)], 0);
    }
    return vfSelectAICommand(self, NextVFScaledRandomIndex(style->command_count), 0);
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfSetFollowupHitFor(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *target = g_pFightMain->actors[(int8_t)slot_runtime->slotIndex];
    self->inputFlags = 0x2000;
    if (self->followupState == 1 &&
        (self->FMW_U6 contactPoints[(int8_t)slot_runtime->slotIndex] > 5.0f || (target->hitStateFlags2 & 0x20000000))) {
        self->followupState = 2;
        if (self->aiProfile[0x15] & 2)
            self->followupState = 1;
        if (self->fightStyleIndex == 0xc || self->fightStyleIndex == 0x39 || self->fightStyleIndex == 0x15)
            self->followupState = 1;
    }
    self->facingQuadrantStep = -1;
    self->forcedTurnState = 0;
    self->followTargetPosition.x = target->position.x;
    self->followTargetPosition.z = target->position.z;
    return 0;
}
#else
uint8_t vfSetFollowupHitFor(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const int8_t slotIndex = ((int8_t)(slot_runtime->slotIndex));
    VFActor *const target = self->game->actors[slotIndex];
    self->inputFlags = 0x2000U;
    if (self->followupState == 1 && (self->FMW_U6 contactPoints[slotIndex] > 5.0f || (target->hitStateFlags2 & 0x20000000U) != 0)) {
        self->followupState = 2;
        if ((((const VFAIProfileBE *)(self->aiProfile))->style_flags & 2) != 0)
            self->followupState = 1;
        if (self->fightStyleIndex <= 57U &&
            ((self->fightStyleIndex < 32U ? 0x00201000UL >> self->fightStyleIndex : 0x02000000UL >> (self->fightStyleIndex - 32U)) & 1U) != 0)
            self->followupState = 1;
    }
    self->facingQuadrantStep = -1;
    self->forcedTurnState = 0;
    self->followTargetPosition.x = target->position.x;
    self->followTargetPosition.z = target->position.z;
    return 0;
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfTriggerFollowupState2OnSfxContact(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    float previous;
    float threshold;
    float distance;
    uint8_t slot = slot_runtime->slotIndex;
    previous = self->FMW_U12 fielda88;
    self->FMW_U12 fielda88 = 0.0f;
    threshold = g_pFightMain->soundContactThreshold;
    distance = self->FMW_U6 contactPoints[slot];
    if (previous == 0.0f ? threshold + 0.5f > distance : previous - 0.3f > distance)
        return -1;
    self->followupState = 2;
    self->FMW_U12 fielda88 = threshold;
    return 2;
}
#endif

int8_t vfEvalState03GroundedNoPairContact(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(self->groundContactFlags & 1) || (self->hitStateFlags2 & 0x1d010) || target->pairContactPriority)
        return -1;
    return 3;
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfResetAndSelectRandomAICommandFromMovePool54OrFallback(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] < 2.0f && slot_runtime->phaseConfig[0] &&
        slot_runtime->phaseConfig[0] >= slot_runtime->randomByte)
        return vfSelectRandomAICommandFromPool(self, style->phase_select_pool_54, 4, 0);
    return vfSelectRandomAICommandFromPool(self, kVFMainFallbackPhases, 4, 0);
}
#else
uint8_t vfResetAndSelectRandomAICommandFromMovePool54OrFallback(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const uint8_t *pool;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] < 2.0f && slot_runtime->phaseConfig[0] &&
        slot_runtime->phaseConfig[0] >= slot_runtime->randomByte)
        pool = ((const VFAIProfileBE *)(self->aiProfile))->phase_select_pool_54;
    else
        pool = kVFMainFallbackPhases;
    return vfSelectRandomAICommandFromPool(self, pool, 4, 0);
}
#endif

int8_t vfEvalState04PhaseCfg10Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *target = self->FMW_U1 targetActor;
    uint8_t phase;
    if (slot_runtime->VFSRS_U4_U byteb9 || slot_runtime->VFSRS_U4_U fielda2 > 90)
        return 4;
    if (!slot_runtime->VFSRS_U4_U fielda2 || target->pairContactPriority)
        return -1;
    phase = slot_runtime->phaseConfig[10];
    if (!phase || phase < slot_runtime->field50)
        return -1;
    return 4;
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfSetCamCtrlFlagsByFrameParity(VFActor *self, VFSlotRuntimeState *unused) {
    if (g_pFightMain->frameCount & 2)
        self->inputFlags = 0x20;
    else
        self->inputFlags = 0x10;
    return (uint8_t)self->inputFlags;
}
#else
uint8_t vfSetCamCtrlFlagsByFrameParity(VFActor *self, VFSlotRuntimeState *unused) {
    if (!self || !self->game)
        return 0;
    self->inputFlags = ((uint16_t)((self->game->frameCount & 2u) == 0 ? 0x10u : 0x20u));
    return ((uint8_t)(self->inputFlags));
}
#endif

#if !defined(SHENMUE_S1_SHC)
uint8_t vfCheckGuardStateFor(VFActor *self, VFSlotRuntimeState *slot_runtime);
#endif

int8_t vfEvalState05ContactWindowGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(target->hitStateFlags2 & 0x100) || (target->hitStateFlags2 & 4) || (self->hitStateFlags2 & 0x1000) || (slot_runtime->aiFlags & 0x2000) ||
        self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.5f)
        return -1;
    return 5;
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfCheckGuardStateFor(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t phase;
    const VFActor *target = self->FMW_U1 targetActor;
    switch ((uint8_t)target->guardState) {
    case 0:
    case 3:
        phase = slot_runtime->phaseConfig[3];
        break;
    case 1:
        phase = slot_runtime->phaseConfig[4];
        break;
    case 2:
    case 5:
    case 6:
        phase = slot_runtime->phaseConfig[5];
        break;
    default:
        phase = 0;
        break;
    }
    if (!phase || phase < slot_runtime->field50)
        return -1;
    return 5;
}
#endif

int8_t vfEvalState05GuardOrMoveParamGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (vfEvalState05ContactWindowGate(self, slot_runtime) == -1)
        return -1;
    if (!(((const VFAIProfileBE *)(self->aiProfile))->style_flags & 2) && (int8_t)vfCheckGuardStateFor(self, slot_runtime) == -1)
        return -1;
    return 5;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfCheckGuardStateFor(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t phase;
    VFActor *target = self ? self->FMW_U1 targetActor : nullptr;
    if (!target || !slot_runtime)
        return 0xffU;

    phase = 0;
    switch (((uint8_t)(target->guardState))) {
    case 0x0:
    case 0x3:
        phase = slot_runtime->phaseConfig[3];
        break;
    case 0x1:
        phase = slot_runtime->phaseConfig[4];
        break;
    case 0x2:
    case 0x5:
    case 0x6:
        phase = slot_runtime->phaseConfig[5];
        break;
    default:
        return 0xffU;
    }
    return vfPhaseGatePasses(slot_runtime, phase) ? 5 : 0xffU;
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfResetCameraStateAndSetCamCtrlByOpponentState(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = g_pFightMain->actors[self->targetSlotIndex];
    uint16_t flags;
    vfResetActorAICommandSlot(self);
    if (target->counterReactionFlags & 2)
        flags = 0x200;
    else
        flags = 0x100;
    self->inputFlags = flags;
    return (uint8_t)flags;
}
#else
uint8_t vfResetCameraStateAndSetCamCtrlByOpponentState(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *target = (self ? self->FMW_U1 targetActor : nullptr);
    if (!self || !target || !slot_runtime)
        return 0;
    vfResetAIInputState(slot_runtime);
    self->inputFlags = (target->counterReactionFlags & 2u) != 0 ? 0x200u : 0x100u;
    return ((uint8_t)(self->inputFlags));
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfResetAndSelectRandomAICommandFromMovePool58Or5C(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)(self->aiProfile);
    const uint8_t *pool = style->phase_select_pool_58;
    if (self->fightStyleIndex == 0x1b && (int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase >= 2)
        pool = style->phase_select_pool_5c;
    return vfSelectRandomAICommandFromPool(self, pool, 4, slot_runtime->phaseArgumentInitial);
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_1(void) {
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_2(void) {
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_3(void) {
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_4(void) {
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfResetAndSelectRandomAICommandFromStylePool60(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    return vfSelectRandomAICommandFromPool(self, style->phase_select_pool_60, 2, slot_runtime->phaseArgumentInitial);
}
#endif

int8_t vfEvalState06AirbornePairContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(self->contactDecisionMask & 1) || (self->hitStateFlags2 & 0x1d110) || (target->hitStateFlags2 & 0x1d118))
        return -1;
    if (*(uint16_t *)&slot_runtime->VFSRS_U4_U reserved9d[1] > 0)
        return -1;
    if (slot_runtime->VFSRS_U4_U fieldb2 > 0x80 && slot_runtime->phaseConfig[12])
        return 6;
    if (!slot_runtime->phaseConfig[12] || slot_runtime->phaseConfig[12] < slot_runtime->field50)
        return -1;
    return 6;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfResetAndSelectRandomAICommandFromMovePool58Or5C(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)(self->aiProfile);
    const uint8_t *pool = style->phase_select_pool_58;
    if (self->fightStyleIndex == 0x1b && (int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase >= 2)
        pool = style->phase_select_pool_5c;
    return vfSelectRandomAICommandFromPool(self, pool, 4, slot_runtime->phaseArgumentInitial);
}
#endif

int8_t vfEvalState11ContactDecisionBit8Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!(self->contactDecisionMask & 8))
        return -1;
    if (!slot_runtime->phaseConfig[12] || slot_runtime->phaseConfig[12] < slot_runtime->field50)
        return -1;
    return 11;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfResetAndSelectRandomAICommandFromStylePool60(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = self ? ((const VFAIProfileBE *)(self->aiProfile)) : nullptr;
    if (!self || !style)
        return 0;
    return vfSelectAICommand(self, style->phase_select_pool_60[NextVFScaledRandomIndex(2)], slot_runtime ? slot_runtime->phaseArgumentInitial : 0);
}
#endif

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAICommandFromMovePool62(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = self ? ((const VFAIProfileBE *)(self->aiProfile)) : nullptr;
    if (!self || !style)
        return 0;
    return vfSelectAICommand(self, style->phase_select_pool_62[NextVFScaledRandomIndex(2)], slot_runtime ? slot_runtime->phaseArgumentInitial : 0);
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState12LowTargetHpAirContact(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *target = self->FMW_U1 targetActor;
    if (target->currentHp > target->maximumHp / 4 || self->FMW_U6 contactPoints[self->targetSlotIndex] > 1.25f)
        return -1;
    if ((self->hitStateFlags2 & 0x1c000) || (target->hitStateFlags2 & 0x1d010))
        return -1;
    if (!(target->hitStateFlags2 & 0x100))
        return -1;
    if (!(target->hitStateFlags2 & 2) || (self->groundContactFlags & 1))
        return -1;
    return 12;
}
#else
int8_t vfEvalState12LowTargetHpAirContact(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *target = (self ? self->FMW_U1 targetActor : nullptr);
    if (!self || !target)
        return -1;
    if (target->currentHp > target->maximumHp / 4 || self->FMW_U6 contactPoints[((uint8_t)(self->targetSlotIndex)) & 7u] > 1.25f)
        return -1;
    if ((self->hitStateFlags2 & 0x1C000u) != 0 || (target->hitStateFlags2 & 0x1D010u) != 0)
        return -1;
    if ((target->hitStateFlags2 & 0x102u) != 0x102u)
        return -1;
    return (self->groundContactFlags & 1) != 0 ? -1 : 12;
}
#endif

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAttackWindowEndPhaseChoice(VFActor *self, VFSlotRuntimeState *unused) {
    if ((int16_t)g_pFightMain->actors[self->targetSlotIndex]->attackWindowEndFrame - (int16_t)g_pFightMain->actors[self->targetSlotIndex]->currentAnimationEndFrame < 5)
        return vfSelectRandomAICommandFromPool(self, &((const VFAIProfileBE *)(self->aiProfile))->phase_select_pool_6e, 1, 0);
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState13AssistAngleGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = self->FMW_U1 targetActor;
    if (!(target->motionFlags & 4)) {
        if (!(target->hitFlags & 0x100) || !(target->hitStateFlags2 & 4) || (target->hitStateFlags2 & 0x1d010))
            return -1;
    }
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.25f)
        return -1;
    if (slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] > (uint16_t)slot_runtime->assistAngleLimit)
        return -1;
    if (!slot_runtime->phaseConfig[7] || slot_runtime->phaseConfig[7] < slot_runtime->field50)
        return -1;
    return 13;
}
#else
int8_t vfEvalState13AssistAngleGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(target->motionFlags & 4) && (!(target->hitFlags & 0x100) || !(target->hitStateFlags2 & 4) || (target->hitStateFlags2 & 0x1d010)))
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.25f ||
        slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] > (uint16_t)slot_runtime->assistAngleLimit)
        return -1;
    if (!slot_runtime->phaseConfig[7] || slot_runtime->phaseConfig[7] < slot_runtime->field50)
        return -1;
    return 13;
}
#endif

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomReactState02EndPhaseChoice(VFActor *self, VFSlotRuntimeState *unused) {
    const uint8_t *pool;
    if ((int16_t)g_pFightMain->actors[self->targetSlotIndex]->reactionState02EndFrame -
            (int16_t)g_pFightMain->actors[self->targetSlotIndex]->currentAnimationEndFrame >= 4) {
        pool = ((const VFAIProfileBE *)(self->aiProfile))->react_state02_end_pool_near;
        if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.2f)
            pool = ((const VFAIProfileBE *)(self->aiProfile))->react_state02_end_pool_far;
        return vfSelectRandomAICommandFromPool(self, pool, 2, 0);
    }
}
#endif

int8_t vfEvalState01GroundedTargetAssistGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint16_t phase;
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(target->groundContactFlags & 1) || ((self->hitStateFlags2 | target->hitStateFlags2) & 0x1d010))
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.0f)
        return -1;
    if ((phase = slot_runtime->phaseConfig[0] + slot_runtime->phaseConfig[7]) > 255)
        phase = 255;
    if (!(uint8_t)phase || (uint8_t)phase < slot_runtime->field50)
        return -1;
    return 1;
}

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState15AirbornePairContactThreshold(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *source;
    if (!(self->hitStateFlags2 & 0x80000))
        return -1;
    source = self->FMWP_U hitSourceActor;
    if (!source || !source->pairContactPriority)
        return -1;
    if (((const VFAIProfileBE *)self->aiProfile)->style_flags & 2)
        return 15;
    if (slot_runtime->VFSRS_U4_U downedFrames >= 160 || slot_runtime->VFSRS_U4_U repeatedRankCount >= 3)
        return 15;
    if (!slot_runtime->phaseConfig[13])
        return -1;
    if (slot_runtime->phaseConfig[13] < slot_runtime->field50)
        return -1;
    return 15;
}
#else
int8_t vfEvalState15AirbornePairContactThreshold(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->hitStateFlags2 & 0x80000U) == 0 || !self->FMWP_U hitSourceActor || !self->FMWP_U hitSourceActor->pairContactPriority)
        return -1;
    if ((((const VFAIProfileBE *)(self->aiProfile))->style_flags & 2) != 0 || slot_runtime->VFSRS_U4_U downedFrames >= 0xa0U ||
        slot_runtime->VFSRS_U4_U repeatedRankCount >= 3U || (slot_runtime->phaseConfig[13] && slot_runtime->phaseConfig[13] >= slot_runtime->field50))
        return 15;
    return -1;
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAttackWindowEndPhaseChoice(VFActor *self, VFSlotRuntimeState *unused) {
    const VFActor *target = g_pFightMain->actors[self->targetSlotIndex];
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    if ((int16_t)target->attackWindowEndFrame - (int16_t)target->currentAnimationEndFrame < 5)
        return vfSelectRandomAICommandFromPool(self, &style->phase_select_pool_6e, 1, 0);
    return 0;
}

uint8_t vfSelectRandomReactState02EndPhaseChoice(VFActor *self, VFSlotRuntimeState *unused) {
    const VFActor *target = g_pFightMain->actors[self->targetSlotIndex];
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    const uint8_t *pool;
    if ((int16_t)target->reactionState02EndFrame - (int16_t)target->currentAnimationEndFrame >= 4) {
        pool = style->react_state02_end_pool_near;
        if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.2f)
            pool = style->react_state02_end_pool_far;
        return vfSelectRandomAICommandFromPool(self, pool, 2, 0);
    }
    return 0;
}
#endif

uint8_t vfResetCameraStateAndSetCamCtrlFlag4(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    vfResetActorAICommandSlot(self);
    switch (*(int16_t *)&slot_runtime->VFSRS_U4_U byteaa) {
    case 0:
        self->inputFlags = 0;
        break;
    case 1:
    case 2:
        self->inputFlags = 4;
        break;
    default:
        self->inputFlags = 0;
        break;
    }
}

uint8_t vfSelectAICommandFromAnimSetOrRandomFallback(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t phase;
    static constexpr uint8_t front[] = {24, 25, 26, 23};
    static constexpr uint8_t ordinary[] = {17, 18, 15, 3};
    unsigned int choice;
    uint8_t selectedMove;
    uint8_t fallbackMove;
    if (slot_runtime->VFSRS_U4_U fielda8)
        vfResetAIInputState(&(*self->slot));
    selectedMove = g_playerStats.unknownSettings2f;
    fallbackMove = g_playerStats.unknownSettings2e;
    phase = 0xffU;
    if (selectedMove != 0xffU) {
        if (((uint8_t)(selectedMove - 64)) <= 15U && ((double)(self->FMW_U6 contactPoints[self->targetSlotIndex])) > 3.7)
            return vfSelectAICommand(self, 21, 0);
        phase = vfMoveAICommand(selectedMove);
    } else if (fallbackMove != 0xffU) {
        phase = vfMoveAICommand(fallbackMove);
    }
    if (phase != 0xffU)
        return vfSelectAICommand(self, phase, 0);
    choice = NextVFFrameEventRandomWord() & 3U;
    phase = (self->contactDecisionMask & 1U) != 0 ? front[choice] : ordinary[choice];
    if ((self->contactDecisionMask & 1U) == 0 && (self->groundContactFlags & 1) != 0)
        phase = 7;
    return vfSelectAICommand(self, phase, 0);
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfHandleHpRegenPhasePostUpdate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    switch (slot_runtime->u4.runtime.currentHpRegenerationPhase) {
    case 0:
    case 2:
        return vfSelectAICommand(self, 209, 0);
    case 1:
        (void)vfAssignVoiceFor(self->game, 4);
        ++slot_runtime->u4.runtime.currentHpRegenerationPhase;
        slot_runtime->u4.runtime.hpPhaseIncrement = ((uint16_t)(self->currentHp + 150));
        return ((uint8_t)(slot_runtime->u4.runtime.hpPhaseIncrement));
    case 3:
        (void)vfAssignVoiceFor(self->game, 9);
        ++slot_runtime->u4.runtime.currentHpRegenerationPhase;
        slot_runtime->u4.runtime.hpPhaseIncrement = ((uint16_t)(self->currentHp + 150));
        g_pFightMain->extraValue |= 1;
        return 0;
    default:
        return 0;
    }
}
#else
uint8_t vfHandleHpRegenPhasePostUpdate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!self || !slot_runtime)
        return 0;
    switch (slot_runtime->VFSRS_U4_U currentHpRegenerationPhase) {
    case 0:
    case 2:
        return vfSelectAICommand(self, 209, 0);
    case 1:
        (void)vfAssignVoiceFor(&(*self->game), 4);
        ++slot_runtime->VFSRS_U4_U currentHpRegenerationPhase;
        slot_runtime->VFSRS_U4_U hpPhaseIncrement = ((uint16_t)(self->currentHp + 150));
        return ((uint8_t)(slot_runtime->VFSRS_U4_U hpPhaseIncrement));
    case 3:
        (void)vfAssignVoiceFor(&(*self->game), 9);
        ++slot_runtime->VFSRS_U4_U currentHpRegenerationPhase;
        slot_runtime->VFSRS_U4_U hpPhaseIncrement = ((uint16_t)(self->currentHp + 150));
        if (self->game)
            self->game->extraValue |= 1u;
        return 0;
    default:
        return 0;
    }
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAICommandFromMovePool62(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = (const VFAIProfileBE *)self->aiProfile;
    return vfSelectRandomAICommandFromPool(self, style->phase_select_pool_62, 2, slot_runtime->phaseArgumentInitial);
}
#endif

int8_t vfEvalState05GuardWindowGateA(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = g_pFightMain->actors[self->targetSlotIndex];
    if (vfEvalState05ContactWindowGate(self, slot_runtime) == -1)
        return -1;
    if ((!(slot_runtime->aiFlags & 0x400) || (target->currentReactionAnimation & 0xfff) != slot_runtime->VFSRS_U4_U repeatedReactionAnimation) &&
        (int8_t)vfCheckGuardStateFor(self, slot_runtime) == -1)
        return -1;
    return 5;
}

int8_t vfEvalState05GuardWindowGateB(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (vfEvalState05ContactWindowGate(self, slot_runtime) == -1)
        return -1;
    if (self->FMW_U1 targetActor->hitDamage < 0x20 && (int8_t)vfCheckGuardStateFor(self, slot_runtime) == -1)
        return -1;
    return 5;
}

#if !defined(SHENMUE_S1_SHC)
int8_t vfTriggerFollowupState2OnSfxContact(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    float previous;
    float threshold;
    float distance;
    if (!self || !slot_runtime || !self->game)
        return -1;
    previous = self->FMW_U12 fielda88;
    self->FMW_U12 fielda88 = 0.0f;
    threshold = self->game->soundContactThreshold;
    distance = self->FMW_U6 contactPoints[slot_runtime->slotIndex];
    if (previous == 0.0f ? ((double)(threshold)) + 0.5 > distance : ((double)(previous)) - 0.3 > distance)
        return -1;
    self->FMW_U12 fielda88 = threshold;
    self->followupState = 0x2U;
    return 2;
}
#endif

int8_t vfEvalState21ContactDecision6000000Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!(self->contactDecisionMask & 0x06000000))
        return -1;
    if (!slot_runtime->phaseConfig[12] || slot_runtime->phaseConfig[12] < slot_runtime->field50)
        return -1;
    return 21;
}

int8_t vfContactActionAttackWindowGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = g_pFightMain->actors[self->targetSlotIndex];
    if (target->attackWindowEndFrame > 4 && (int16_t)target->attackWindowEndFrame - (int16_t)target->currentAnimationEndFrame > 4)
        return -1;
    if (!slot_runtime->phaseConfig[8] || slot_runtime->phaseConfig[8] < slot_runtime->field50)
        return -1;
    return 22;
}

int8_t vfEvalState22ContactAction2400Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->contactActionMask & 0x2400) == 0)
        return -1;
    if (vfContactActionAttackWindowGate(self, slot_runtime) == -1)
        return -1;
    return 22;
}

int8_t vfEvalState22ContactAction400Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->contactActionMask & 0x400) == 0)
        return -1;
    if (vfContactActionAttackWindowGate(self, slot_runtime) == -1)
        return -1;
    return 22;
}

int8_t vfEvalState23ContactAction5000Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->contactActionMask & 0x5000) == 0)
        return -1;
    if (vfContactActionAttackWindowGate(self, slot_runtime) == -1)
        return -1;
    return 23;
}

int8_t vfEvalState24ContactAction8800Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->contactActionMask & 0x8800) == 0)
        return -1;
    if (vfContactActionAttackWindowGate(self, slot_runtime) == -1)
        return -1;
    return 24;
}

uint8_t vfSelectAICommand205IfMoveFlag100Clear(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->moveFlags & 0x100) == 0) {
        const uint8_t result = vfSelectAICommand(self, 205, 0);
        slot_runtime->aiFlags |= 0x2000u;
        return result;
    }
    return 0;
}

uint8_t vfSelectAICommand206IfMoveFlag100Clear(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->moveFlags & 0x100) == 0) {
        const uint8_t result = vfSelectAICommand(self, 206, 0);
        slot_runtime->aiFlags |= 0x2000u;
        return result;
    }
    return 0;
}

uint8_t vfSelectAICommand207IfMoveFlagSet(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if ((self->moveFlags & 0x100) != 0) {
        const uint8_t result = vfSelectAICommand(self, 207, 0);
        slot_runtime->aiFlags |= 0x2000u;
        return result;
    }
    return 0;
}

#if SHENMUE_IS_S1
void VF_NoOp_5(void) {
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_6(void) {
}
#endif

int8_t vfEvalState25ContactDecisionBit4Gate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!(self->contactDecisionMask & 4))
        return -1;
    if (!slot_runtime->phaseConfig[12] || slot_runtime->phaseConfig[12] < slot_runtime->field50)
        return -1;
    return 25;
}

uint8_t vfResetAndSelectRandomAICommandFromMovePool5C(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFAIProfileBE *style = self ? ((const VFAIProfileBE *)(self->aiProfile)) : nullptr;
    if (!self || !style || !slot_runtime)
        return 0;
    return vfSelectAICommand(self, style->phase_select_pool_5c[NextVFScaledRandomIndex(4)], slot_runtime->phaseArgumentInitial);
}

int8_t vfEvalState26CloseAttackContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime);

uint8_t vfResetCameraStateAndSetWallSideCamCtrl(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *target;
    uint16_t flags;
    if (!self || !self->slot)
        return 0;
    target = (self ? self->FMW_U1 targetActor : nullptr);
    vfResetAIInputState(&(*self->slot));
    if ((self->game && (self->game->frameCount & 1u) == 0) || !target) {
        self->inputFlags = 0;
        return 0;
    }
    flags = 0x88u;
    if (((int16_t)(target->hitDirectionAngle)) >= 0)
        flags = self->rightClearance > 3.0f ? 0x88u : 0x48u;
    else
        flags = self->leftClearance <= 3.0f ? 0x88u : 0x48u;
    self->inputFlags = ((uint16_t)(((int16_t)(target->reactionState02EndFrame - target->currentAnimationEndFrame)) >= 4 ? flags : 0x18u));
    return ((uint8_t)(self->inputFlags));
}

int8_t vfEvalState27FarContactNoPairGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFMAData *const game = g_pFightMain;
    VFActor *const target = self->FMW_U1 targetActor;
    if (game->battleType == 5 && (uint8_t)game->enemyRanks[(int8_t)self->slotIndex] == 1)
        return -1;
    if ((target->hitStateFlags2 & 0x100) && target->currentAnimationEndFrame < target->reactionMidFrame)
        return -1;
    if (((self->groundContactFlags | target->groundContactFlags) & 1) || (target->hitStateFlags2 & 0x1c000))
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > slot_runtime->assistWindowCurrent - 1.0f)
        return -1;
    return 27;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectAICommand204OrRandom201202(VFActor *self, VFSlotRuntimeState *unused) {
    if (!self)
        return 0;
    if (self->fightStyleIndex == 0x36)
        return vfSelectAICommand(self, 204, 0);
    return vfSelectAICommand(self, kVFMainFarContactPhases[NextVFScaledRandomIndex(4)], 0);
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState28FollowupClearanceGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = self->FMW_U1 targetActor;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.4999999f) {
        if (!(target->hitStateFlags2 & 0x4000))
            return -1;
        if (!slot_runtime->phaseConfig[6] || slot_runtime->phaseConfig[6] < slot_runtime->field50)
            return -1;
    } else {
        uint16_t anim = target->currentReactionAnimation & 0xfff;
        if (anim == 1472 || anim == 895)
            return -1;
        if (self->leftClearance < 0.5f && self->rightClearance < 0.5f)
            return -1;
        if (vfEvalState26CloseAttackContactGate(self, slot_runtime) == -1)
            return -1;
        if ((int16_t)target->attackWindowEndFrame - (int16_t)target->currentAnimationEndFrame < 4)
            return -1;
    }
    return 28;
}
#else
int8_t vfEvalState28FollowupClearanceGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *target = (self ? self->FMW_U1 targetActor : nullptr);
    if (!self || !slot_runtime || !target)
        return -1;
    if (self->FMW_U6 contactPoints[((uint8_t)(self->targetSlotIndex)) & 7u] <= 2.5f) {
        const int16_t anim = ((int16_t)(target->currentReactionAnimation & 0x0FFFu));
        if (anim == 1472 || anim == 895 || (self->leftClearance < 0.5f && self->rightClearance < 0.5f))
            return -1;
        if (vfEvalState26CloseAttackContactGate(self, slot_runtime) == -1)
            return -1;
        if (((int16_t)(target->attackWindowEndFrame)) - ((int16_t)(target->currentAnimationEndFrame)) < 4)
            return -1;
    } else {
        if ((target->hitStateFlags2 & 0x4000) == 0 || !vfPhaseGatePasses(slot_runtime, slot_runtime->phaseConfig[6]))
            return -1;
    }
    return 28;
}
#endif

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectAICommandFromContactActionAndSide(VFActor *self, VFSlotRuntimeState *unused) {
    uint8_t actIdx;
    float contactPoint;
    uint8_t idx;
    VFActor *target = (self ? self->FMW_U1 targetActor : nullptr);
    if (!self || !target)
        return 0;
    actIdx = ((uint8_t)(self->targetSlotIndex)) & 7u;
    contactPoint = self->FMW_U6 contactPoints[actIdx];
    idx = 6;
    if (contactPoint <= 2.3f) {
        if ((target->contactActionMask & 0x2400) != 0)
            idx = 4;
        else if ((target->counterReactionFlags & 2) != 0)
            idx = 6;
        else if (self->backwardClearance <= 3.0f || (NextVFFrameEventRandomWord() & 3U) != 0)
            idx = 2;
        else
            idx = 0;
    }
    if (((int16_t)(target->hitDirectionAngle)) <= 0) {
        if (self->rightClearance >= 0.5f)
            ++idx;
    } else if (self->leftClearance < 0.5f) {
        ++idx;
    }
    return vfSelectAICommand(self, kVFMainContactPhases[idx & 7u], 0);
}
#endif

int8_t vfEvalState29GroundedNoPairContact(VFActor *self, VFSlotRuntimeState *unused) {
    if (vfEvalState03GroundedNoPairContact(self, unused) == -1)
        return -1;
    return 29;
}

#if !defined(SHENMUE_S1_SHC)
uint8_t vfSelectRandomAICommandFromFallbackPool4(VFActor *self, VFSlotRuntimeState *unused) {
    return self ? vfSelectAICommand(self, kVFMainFallbackPhases[NextVFScaledRandomIndex(4)], 0) : 0;
}
#endif

int8_t vfEvalState30GroundedClearanceGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (*(uint16_t *)&slot_runtime->VFSRS_U4_U reserved9d[1] > 0)
        return -1;
    if (!(self->contactDecisionMask & 1))
        return -1;
    if (self->forwardClearance < 2.5f && self->backwardClearance < 2.5f)
        return -1;
    if (self->forwardClearance > 1.7f && self->backwardClearance > 0.2f) {
        if (vfEvalState06AirbornePairContactGate(self, slot_runtime) == -1)
            return -1;
    }
    return 30;
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfSelectAICommand204OrRandom201202(VFActor *self, VFSlotRuntimeState *unused) {
    if (self->fightStyleIndex == 0x36)
        return vfSelectAICommand(self, 204, 0);
    return vfSelectRandomAICommandFromPool(self, kVFMainFarContactPhases, 4, 0);
}

uint8_t vfSelectAICommandFromContactActionAndSide(VFActor *self, VFSlotRuntimeState *unused) {
    const VFActor *target = self->FMW_U1 targetActor;
    uint8_t index;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.3f)
        index = 6;
    else if (target->contactActionMask & 0x2400)
        index = 4;
    else if (target->counterReactionFlags & 2)
        index = 6;
    else if (self->backwardClearance > 3.0f && !(RandomInt() & 3))
        index = 0;
    else
        index = 2;
    if ((int16_t)target->hitDirectionAngle > 0) {
        if (self->leftClearance < 0.5f)
            ++index;
    } else if (self->rightClearance >= 0.5f) {
        ++index;
    }
    return vfSelectAICommand(self, kVFMainContactPhases[index], 0);
}

uint8_t vfSelectRandomAICommandFromFallbackPool4(VFActor *self, VFSlotRuntimeState *unused) {
    return vfSelectRandomAICommandFromPool(self, kVFMainFallbackPhases, 4, 0);
}

uint8_t vfSelectRandomAICommandByClearance(VFActor *self, VFSlotRuntimeState *unused) {
    uint8_t base = 0;
    if (self->backwardClearance > 2.5f) {
        if (self->forwardClearance < 1.7f || (RandomInt() & 1))
            base = 3;
    } else if (self->forwardClearance < 2.5f) {
        return vfSelectAICommand(self, 15, 0);
    }
    return vfSelectRandomAICommandFromPool(self, &kVFMainClearancePhases[base], 3, 0);
}
#else
uint8_t vfSelectRandomAICommandByClearance(VFActor *self, VFSlotRuntimeState *unused) {
    uint8_t base;
    if (!self)
        return 0;
    base = 0;
    if (self->backwardClearance <= 2.5f) {
        if (self->forwardClearance < 2.5f)
            return vfSelectAICommand(self, 15, 0);
    } else if (self->forwardClearance < 1.7f) {
        base = 3;
    } else if ((NextVFFrameEventRandomWord() & 1U) != 0) {
        base = 3;
    }
    return vfSelectAICommand(self, kVFMainClearancePhases[base + NextVFScaledRandomIndex(3)], 0);
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState31UpdateCamContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target;
    if (!(slot_runtime->aiFlags & 1))
        return -1;
    target = self->FMW_U1 targetActor;
    if (slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] < slot_runtime->VFSRS_U word16)
        return -1;
    if ((int16_t)slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] > 0x6000)
        return -1;
    if (target->pairContactPriority || (self->hitStateFlags2 & 0xdc000))
        return -1;
    if ((target->hitStateFlags2 & 0x100) && self->FMW_U6 contactPoints[self->targetSlotIndex] < 2.7f)
        return -1;
    return 31;
}
#else
int8_t vfEvalState31UpdateCamContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!(slot_runtime->aiFlags & 1) || slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] < slot_runtime->VFSRS_U word16 ||
        (int16_t)slot_runtime->VFSRS_U4_U facingAngleDifferences[self->targetSlotIndex] > 0x6000 || self->FMW_U1 targetActor->pairContactPriority ||
        (self->hitStateFlags2 & 0xdc000) ||
        ((self->FMW_U1 targetActor->hitStateFlags2 & 0x100) && self->FMW_U6 contactPoints[self->targetSlotIndex] < 2.7f))
        return -1;
    return 31;
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfResetCameraStateAndSetCamCtrlFlag20(VFActor *self, VFSlotRuntimeState *unused) {
    vfResetActorAICommandSlot(self);
    self->inputFlags = 0x20;
    return 0x20;
}
#else
uint8_t vfResetCameraStateAndSetCamCtrlFlag20(VFActor *self, VFSlotRuntimeState *unused) {
    if (!self || !self->slot)
        return 0;
    vfResetAIInputState(&(*self->slot));
    self->inputFlags = 0x20u;
    return 0x20u;
}
#endif

int8_t vfEvalState32ProbeDistanceGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!(self->hitStateFlags2 & 0x20000000))
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > self->FMW_U12 fielda88 + 0.2f)
        return -1;
    if (!slot_runtime->phaseConfig[0] || slot_runtime->phaseConfig[0] < slot_runtime->field50)
        return -1;
    return 32;
}

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_4(void) {
    return -1;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_5(void) {
    return -1;
}
#endif

uint8_t vfResetAndSelectRandomAICommandFromStylePool6A(VFActor *self, VFSlotRuntimeState *unused) {
    const VFAIProfileBE *style = self ? ((const VFAIProfileBE *)(self->aiProfile)) : nullptr;
    if (!self || !style || !self->slot)
        return 0;
    vfResetAIInputState(&(*self->slot));
    return vfSelectAICommand(self, style->phase_select_pool_6a[NextVFScaledRandomIndex(4)], 0);
}

uint8_t vfSetAICommand(VFActor *actor, uint8_t phase, int16_t waitFrames) {
    VFSlotRuntimeState *const slot = actor->slot;
    slot->VFSRS_U4_U aiCommand = phase;
    slot->VFSRS_U4_U fielda8 = ((uint16_t)(waitFrames));
    slot->VFSRS_U4_U aiInputStep = 0;
    slot->VFSRS_U4_U aiInputWait = 0;
    return slot->field50 = ((uint8_t)(NextVFFrameEventRandomWord()));
}

#if SHENMUE_IS_S1
int32_t VF_ReturnZero_0(void) {
    return 0;
}
#endif

void vfResetActorAICommandSlot(VFActor *actor);

uint8_t vfAdvanceAICommand(VFActor *actor) {
    uint8_t next;
    uint8_t wait;
    VFSlotRuntimeState *const slot = actor->slot;
    if (slot->VFSRS_U4_U fielda8 != 0) {
        --slot->VFSRS_U4_U fielda8;
        return 0;
    }
    if (vfUpdateAIInput(&((*actor))) != 1)
        return 0;
    slot->aiFlags &= ~0x2000U;
    next = (&slot->VFSRS_U1 byte54)[slot->VFSRS_U4_U fieldb7];
    if (next == 0x7fU) {
        vfResetActorAICommandSlot(actor);
        return 0;
    }
    wait = (((const uint8_t *)(&slot->VFSRS_U3 word56)) + 1)[slot->VFSRS_U4_U fieldb7];
    ++slot->VFSRS_U4_U fieldb7;
    if (((int8_t)slot->randomByte & 7) == 0) {
        vfResetActorAICommandSlot(actor);
        return vfSelectAICommand(actor, next, wait);
    }
    return vfSetAICommand(actor, next, wait);
}

bool vfUpdateAIInput(VFActor *actor) {
    static constexpr uint8_t kNativeFallback[] = {0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x48, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 2, 2,
        0, 0, 0, 0, 0, 0, 0, 0, 0x88, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0x28, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0,
        0, 0, 0, 0x18, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0x13, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x13,
        0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x13, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x07, 0x00, 0x7f, 0,
        0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x0f, 0x00, 0x7f, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x04, 0x7f, 0, 0, 0, 0, 0, 0, 0, 0,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x04, 0x7f, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x01, 0x7f, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0xf0, 0xf1, 0x7f, 0, 0, 0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xf2, 0x7f, 0, 0, 0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0xf0,
        0xf3, 0x7f, 0, 0, 0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xfa, 0x7f, 0, 0, 0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x11, 0x00, 0x02,
        0x7f, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0x2c, 0x7f, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0x2c, 0x00, 0x01, 0x7f, 0, 0, 0,
        0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0,

        0x04};
    const uint8_t *base;
    int32_t row;
    VFSlotRuntimeState *const slot = g_pFightMain->slotRuntime[((int8_t)(actor->slotIndex))];
    switch (slot->VFSRS_U4_U aiInputWait) {
    case 1:
        if (slot->VFSRS_U4_U aiInputStep++ == 10) {
            slot->VFSRS_U4_U aiInputWait = 0;
            return true;
        }
    case 0:
        if (slot->VFSRS_U4_U aiCommand < 200) {
            row = slot->VFSRS_U4_U aiCommand * 20;
            base = ((const uint8_t *)(actor->aiInputSequences));
        } else {
            row = (int16_t)((slot->VFSRS_U4_U aiCommand - 200) * 20);
            base = kNativeFallback;
        }
        row += (int32_t)base;
        if (((const uint8_t *)row)[slot->VFSRS_U4_U aiInputStep] == 0x7f)
            return true;
        actor->inputFlags = RotateVFCameraSector(actor, *(const uint8_t *)(row + slot->VFSRS_U4_U aiInputStep));
        slot->VFSRS_U4_U savedInputFlags = actor->inputFlags;
        slot->VFSRS_U4_U aiInputWait = *(const uint8_t *)(row + 10 + slot->VFSRS_U4_U aiInputStep);
        break;
    default:
        actor->inputFlags = slot->VFSRS_U4_U savedInputFlags;
        slot->VFSRS_U4_U aiInputWait--;
        break;
    }
    return false;
}

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalFollowupHitWindow(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = self->FMW_U1 targetActor;
    float previous = self->u12.field970;
    float assist;
    float distance;
    self->u12.field970 = 0.0f;
    if ((self->hitStateFlags2 & 0x1d010) || target->pairContactPriority)
        return -1;
    if ((self->hitStateFlags & 0x08000000) && (self->hitFlags & 4))
        return -1;
    assist = slot_runtime->assistWindowCurrent;
    distance = self->FMW_U6 contactPoints[self->targetSlotIndex];
    if (previous == 0.0f) {
        if (distance < assist + 0.5f)
            return -1;
    } else if (distance < assist - 0.3f) {
        return -1;
    }
    if (self->fightStyleIndex == 0x1d && target->FMW_U6 contactPoints[0] > 4.0f)
        return -1;
    if (self->followupState == 0) {
        if ((self->groundContactFlags & 1) || distance > assist + 2.0f)
            self->followupState = 2;
        else
            self->followupState = 1;
        if (self->aiProfile[0x15] & 2)
            self->followupState = 1;
        if (self->fightStyleIndex == 0xc || self->fightStyleIndex == 0x39 || self->fightStyleIndex == 0x15)
            self->followupState = 1;
    }
    self->u12.field970 = assist;
    return 2;
}
#else
int8_t vfEvalFollowupHitWindow(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint16_t uVar1;
    float fVar2;
    float fVar3;
    fVar3 = (self->u12).field970;
    (self->u12).field970 = 0.0;
    if ((((self->hitStateFlags2 & 0x1d010) == 0) &&
            (((self->u1).targetActor)->pairContactPriority == 0)) &&
          (((self->hitStateFlags & 0x8000000) == 0 || ((self->hitFlags & 4) == 0)))) {
        fVar2 = slot_runtime->assistWindowCurrent;
        if (fVar3 == 0.0) {
            fVar3 = fVar2 + 0.5;
        }
        else {
            fVar3 = fVar2 + -0.29999998211860657;
        }
        if ((fVar3 <= *(float *)(self->reserved43a + self->targetSlotIndex * 4 + -0x6e)) &&
              ((self->fightStyleIndex != 0x1d || ((((self->u1).targetActor)->u6).contactPoints[0] <= 4.0)))
              ) {
            if (self->followupState == '\0') {
                if (((self->groundContactFlags & 1U) != 0) ||
                      (fVar2 + 2.0 < *(float *)(self->reserved43a + self->targetSlotIndex * 4 + -0x6e))) {
                    self->followupState = '\x02';
                }
                else {
                    self->followupState = '\x01';
                }
                if ((self->aiProfile[0x15] & 2) != 0) {
                    self->followupState = '\x01';
                }
                uVar1 = self->fightStyleIndex;
                if (((uVar1 == 0xc) || (uVar1 == 0x39)) || (uVar1 == 0x15)) {
                    self->followupState = '\x01';
                }
            }
            (self->u12).field970 = fVar2;
            return '\x02';
        }
    }
    return -1;
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalState17Slot174FrontContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = self->FMW_U1 targetActor;
    if (slot_runtime->VFSRS_U4_U hpPhaseIncrement > 0)
        return -1;
    switch ((int8_t)slot_runtime->VFSRS_U4_U currentHpRegenerationPhase) {
    case 0:
    case 2:
        if (!(self->contactDecisionMask & 1) || (self->hitStateFlags2 & 0x1d110) || (target->hitStateFlags2 & 0x1d118))
            return -1;
        break;
    }
    return 17;
}
#else
int8_t vfEvalState17Slot174FrontContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *target = (self ? self->FMW_U1 targetActor : nullptr);
    if (!self || !slot_runtime || !target)
        return -1;
    if (slot_runtime->VFSRS_U4_U hpPhaseIncrement)
        return -1;
    if ((slot_runtime->VFSRS_U4_U currentHpRegenerationPhase & 0xFDu) == 0 &&
        (((self->contactDecisionMask & 0x1U) == 0) || (self->hitStateFlags2 & 0x1D110u) != 0 || (target->hitStateFlags2 & 0x1D118u) != 0)) {
        return -1;
    }
    return 17;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_0(void) {
    return -1;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_1(void) {
    return -1;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_2(void) {
    return -1;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_3(void) {
    return -1;
}
#endif

int8_t vfCheckConfirmInputForFrontContact(VFActor *self, VFSlotRuntimeState *unused) {
    if (!(g_inputState.slots[0].pressedPriority & g_vfConfirmButtonMask))
        return -1;
    if (self->FMW_U1 targetActor->fightStyleIndex == 21)
        return -1;
    if (!(self->contactDecisionMask & 1) && (self->hitStateFlags2 & 0x1d000))
        return -1;
    return 16;
}

int8_t vfEvalState26CloseAttackContactGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    if (!(target->hitStateFlags2 & 0x10000100) || (target->hitStateFlags2 & 4) || (self->hitStateFlags2 & 0x1000))
        return -1;
    if (!(target->hitStateFlags2 & 0x100) && !(target->motionFlags & 0x40000))
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.0f)
        return -1;
    if (!slot_runtime->phaseConfig[6] || slot_runtime->phaseConfig[6] < slot_runtime->field50)
        return -1;
    return 26;
}

int8_t vfEvalState05MoveFlag40000GuardGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    VFActor *const target = self->FMW_U1 targetActor;
    if ((self->hitStateFlags2 & 0x40000) || !(target->hitStateFlags2 & 0x100) || (self->motionFlags & 0x2000000) ||
        (slot_runtime->aiFlags & 0x2000))
        return -1;
    if ((uint16_t)(target->currentAnimationEndFrame + 2) < target->attackWindowEndFrame)
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > 2.5f)
        return -1;
    return 5;
}

int8_t vfValidateFacingQuadrantForContextAction(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = g_pFightMain->actors[(int8_t)slot_runtime->slotIndex];
    const int8_t saved = self->facingQuadrantStep;
    self->facingQuadrantStep = -1;
    if (target->pairContactPriority || (self->hitStateFlags2 & 0x1d010U) != 0 || (int8_t)self->cachedQuadrant == -1 || (int8_t)target->cachedQuadrant == -1 ||
        (uint8_t)VFAreaCanReachQuadrant(((int8_t)(self->cachedQuadrant)), ((int8_t)(target->cachedQuadrant))) ||
        self->FMW_U6 contactPoints[(int8_t)target->slotIndex] <= 1.5f ||
        (self->fightStyleIndex == 29U && target->FMW_U6 contactPoints[g_pFightMain->playerSlot] > 4.0f))
        return -1;
    self->facingQuadrantStep = saved;
    return 44;
}

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_6(void) {
    return -1;
}
#endif

int8_t vfFindStageHitObjectForGuardAngleResponse(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    float point;
    int8_t selected;
    const VFStageObject *object;
    VFMAData *game = &(*self->game);
    if (game->guardEffectTimer < 450U || slot_runtime->VFSRS_U4_U currentStageHitResponseFrames)
        return -1;
    point = self->FMW_U6 contactPoints[((uint8_t)(self->targetSlotIndex))];
    if (point < 4.0f || point > 12.0f)
        return -1;
    for (object = g_vfObjectRoot; object; object = object->next)
        if ((object->VFSO_U3 stateFlags & 1U) != 0 && object->VFSO_U12 character == self->character)
            return -1;
    selected = -1;
    for (object = g_vfObjectRoot; object; object = object->next) {
        bool used;
        uint8_t i;
        float dx;
        register float dz;
        float distance;
        if ((object->flags & 0xb00000U) != 0xb00000U || object->VFSO_U1 state || (object->VFSO_U3 stateFlags & 1U) != 0)
            continue;
        if (object->VFSO_U2 object->VFSAW_U state == 2) {
            const uint16_t angle =
                Shenmue_Atan2Fixed(self->FMWP_U2 contactCurrentPosition.x - object->position.x, self->FMWP_U2 contactCurrentPosition.z - object->position.z);
            const int32_t difference = object->rotation.y - angle;
            const int16_t yaw = ((int16_t)(difference >= 0 ? difference : -difference));
            if (((uint16_t)(yaw - 10241)) <= 12286U)
                continue;
        }
        used = false;
        for (i = 0; i < kBattleSlots; ++i)
            if (game->characters[i] && i != self->slotIndex && game->actors[i]->stageHitObjectIndex == object->VFSO_U objectIndex) {
                used = true;
                break;
            }
        if (used)
            continue;
        dx = self->FMWP_U2 contactCurrentPosition.x - object->position.x;
        dz = self->FMWP_U2 contactCurrentPosition.z - object->position.z;
        distance = SHEN_SQRT(dx * dx + dz * dz);
        if (distance >= 4.0f || point <= distance)
            continue;
        if (self->cachedQuadrant != 0xffU) {
#if defined(SHENMUE_S1_SHC)
            int8_t quadrant = vfStageResolveQuadrantForPointXZ(object->position.x, object->position.z, 0xff);
            if (!VFAreaCanReachQuadrant((int8_t)self->cachedQuadrant, quadrant))
#else
            uint8_t quadrant = 0;
            while (quadrant < g_pFightStage->areaMaskCount && !vfStageCheckPointInQuadrantXZ(object->position.x, object->position.z, ((int8_t)(quadrant))))
                ++quadrant;
            if (quadrant == g_pFightStage->areaMaskCount || !VFAreaCanReachQuadrant(((int8_t)(self->cachedQuadrant)), ((int8_t)(quadrant))))
#endif
                continue;
        }
        selected = ((int8_t)(object->VFSO_U objectIndex));
    }
    if (selected == -1)
        return -1;
    if ((self->motionFlags & 0x800000U) == 0)
        self->stageHitObjectIndex = selected;
    return 50;
}

uint8_t vfUpdateFollowupHitTargetPosition(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    int8_t step;
    int8_t current;
    float dx;
    float dz;
    uint8_t nextStep;
    int8_t next;
    const VFAreaMask *currentArea;
    uint8_t edge;
    uint8_t i;
    Vector2 point;
    const VFAIProfileBE *const style = ((const VFAIProfileBE *)(self->aiProfile));
    const VFActor *const target = self->game->actors[slot_runtime->slotIndex];
    self->followupState = ((int8_t)style->style_flags & 2) != 0 ? 1U : 2U;
    self->inputFlags = 0x2000U;
    if (self->facingQuadrantStep == -1) {
        (void)BuildVFFacingQuadrantPath(self, ((int8_t)(self->cachedQuadrant)), ((int8_t)(target->cachedQuadrant)));
        self->facingQuadrantStep = 0;
    }
    step = self->facingQuadrantStep;
    current = self->facingQuadrantPath[((uint8_t)(step))];
    dx = self->FMWP_U2 contactCurrentPosition.x - self->followTargetPosition.x;
    dz = self->FMWP_U2 contactCurrentPosition.z - self->followTargetPosition.z;
    if (current != ((int8_t)(self->cachedQuadrant)) && SHEN_SQRT(dx * dx + dz * dz) >= 0.8f)
        return ((uint8_t)(step));
    nextStep = ((uint8_t)(step + 1));
    if (nextStep >= VF_CAMERA_COUNT(self->facingQuadrantPath) || self->facingQuadrantPath[nextStep] == -1) {
        self->facingQuadrantStep = -1;
        return nextStep;
    }
    self->forcedTurnState = 0;
    self->facingQuadrantStep = ((int8_t)(nextStep));
    next = self->facingQuadrantPath[nextStep];
    if (current < 0 || next < 0 || current >= g_pFightStage->areaMaskCount || next >= g_pFightStage->areaMaskCount) {
        self->facingQuadrantStep = -1;
        self->inputFlags = 0;
        return 0;
    }
    currentArea = &(g_pFightStage->areaMasks[((uint8_t)(current))]);
    edge = 4;
    for (i = 0; i < 4; ++i)
        if (currentArea->neighbors[i] == next) {
            edge = i;
            break;
        }
    point = VFFacingQuadrantBoundaryTarget(currentArea, &g_pFightStage->areaMasks[((uint8_t)(next))], edge);
    self->followTargetPosition.x = point.x;
    self->followTargetPosition.z = point.y;
    return 0;
}

int8_t vfEvalState47SfxFollowupGate(VFActor *self, VFSlotRuntimeState *unused) {
    const VFFightStage *stage;
#if defined(SHENMUE_S1_SHC)
    VFMAData *game = g_pFightMain;
#else
    VFMAData *game = &(*self->game);
#endif
    const int8_t playerSlot = game->playerSlot;
    const uint8_t primaryTargetSlot = game->primaryTargetSlot;
    if (game->soundFlag != 0) {
        if (game->soundFlag != 1 || (game->soundSlots[self->slotIndex] & 1) == 0)
            return -1;
        if (playerSlot == -1 || primaryTargetSlot != 0xffU || (self->motionFlags & 0x800000U) != 0)
            vfResetSfxTimers(&((*game)));
        return 47;
    }
    stage = g_pFightStage;
    if (playerSlot == -1 || primaryTargetSlot != 0xffU || stage->aliveByTeam[1] < 3 || 5.0f > self->FMW_U6 contactPoints[playerSlot] ||
        (self->motionFlags & 0x800000U) != 0)
        return -1;
    if (stage->useCenterBias) {
        const VFActor *player = game->actors[playerSlot];
        const float cx = stage->battleCenter.x, cz = stage->battleCenter.z;
        const float selfDistance = (self->position.x - cx) * (self->position.x - cx) + (self->position.z - cz) * (self->position.z - cz);
        const float playerDistance = (player->position.x - cx) * (player->position.x - cx) + (player->position.z - cz) * (player->position.z - cz);
        if (selfDistance > playerDistance)
            return -1;
    }
    game->soundFlag = 1;
    game->soundFrames = 0;
    return 47;
}

uint8_t vfUpdateFollowupProbePointAndCheckQuadrant(VFActor *self, VFSlotRuntimeState *slot_runtime);

#if defined(SHENMUE_S1_SHC)
#define VF_SOUND_GAME g_pFightMain
#define VF_SET_SOUND_SLOTS(game, state) vfSetAllSfxSlotsTo(state)
void vfSetAllSfxSlotsTo(uint8_t state) {
    uint8_t i;
    for (i = 0; i < kBattleSlots; ++i) {
#else
#define VF_SOUND_GAME game
#define VF_SET_SOUND_SLOTS(game, state) vfSetAllSfxSlotsTo(game, state)
void vfSetAllSfxSlotsTo(VFMAData *game, uint8_t state) {
    size_t i;
    for (i = 0; i < VF_CAMERA_COUNT(game->soundSlots); ++i) {
#endif
        if ((VF_SOUND_GAME->soundSlots[i] & 2) != 0)
            VF_SOUND_GAME->soundSlotState[i] = state;
    }
}

#if SHENMUE_IS_S1
void VF_NoOp_7(void) {
}
#endif

#if !defined(SHENMUE_S1_SHC)
void vfResetSfxTimers(VFMAData *game) {
    size_t i;
    game->soundResetTimer = 0;
    game->soundFlag = 0;
    game->soundFrames = 0;
    game->soundTimer = 0;
    for (i = 0; i < VF_CAMERA_COUNT(game->soundSlots); ++i) {
        game->soundSlotOrder[i] = 0;
        game->soundSlots[i] = 0;
        game->soundSlotState[i] = 0;
        if (game->characters[i] && game->actors[i] && game->actors[i]->slot)
            game->actors[i]->slot->slotIndex = 0xFFu;
    }
}
#endif

uint8_t vfUpdateSfxFollowupSequence(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t groupIdx;
    uint8_t playerSlot;
#if !defined(SHENMUE_S1_SHC)
    VFMAData *game;
    if (!self || !self->game || !slot_runtime)
        return 0;
    game = self->game;
#endif
    groupIdx = self->slotIndex;
    playerSlot = (uint8_t)VF_SOUND_GAME->playerSlot;
    self->inputFlags = 0;

    switch ((uint8_t)VF_SOUND_GAME->soundFrames) {
    case 0: {
        uint8_t order;
        uint8_t i;
#if !defined(SHENMUE_S1_SHC)
        if (groupIdx >= VF_CAMERA_COUNT(game->soundSlots))
            return 0;
#endif
        VF_SOUND_GAME->actorIndex = groupIdx;
        VF_SOUND_GAME->soundContactThreshold = 6.0f;
        VF_SOUND_GAME->soundSlots[groupIdx] |= 1;
        order = 0;
        VF_SOUND_GAME->soundSlotOrder[groupIdx] = order++;
        for (i = 0; i < kBattleSlots; ++i) {
            if (i != groupIdx && VF_SOUND_GAME->characters[i] && VF_SOUND_GAME->VFMAD_U1 slotTeamId[i] == 1) {
                VF_SOUND_GAME->soundSlotOrder[i] = order++;
                VF_SOUND_GAME->soundSlots[i] |= 2;
                VF_SOUND_GAME->soundSlotState[i] = 2;
            }
        }
        ++VF_SOUND_GAME->soundFrames;
#if defined(SHENMUE_S1_SHC)
        break;
#else
        return groupIdx;
#endif
    }

    case 1: {
        uint8_t i;
        uint8_t actorsOutsideThreshold = 0;
        for (i = 0; i < kBattleSlots; ++i) {
#if defined(SHENMUE_S1_SHC)
            if (VF_SOUND_GAME->characters[i] && (VF_SOUND_GAME->soundSlots[i] & 2) != 0) {
                if (VF_SOUND_GAME->soundContactThreshold > VF_SOUND_GAME->actors[i]->FMW_U6 contactPoints[groupIdx])
                    VF_SOUND_GAME->soundSlotState[i] = 1;
                else
                    ++actorsOutsideThreshold;
            }
#else
            VFActor *actor = game->actors[i];
            if (!game->characters[i] || !actor || (game->soundSlots[i] & 2) == 0)
                continue;
            if (game->soundContactThreshold <= actor->FMW_U6 contactPoints[groupIdx])
                ++actorsOutsideThreshold;
            else
                game->soundSlotState[i] = 1;
#endif
        }
        if (actorsOutsideThreshold == 0) {
            VF_SET_SOUND_SLOTS(VF_SOUND_GAME, 2);
            VF_SOUND_GAME->actorIndex = groupIdx;
            VF_SOUND_GAME->soundContactThreshold = 2.0f;
            ++VF_SOUND_GAME->soundFrames;
        }
        return 0;
    }

    case 2: {
        VFActor *player;
#if !defined(SHENMUE_S1_SHC)
        if (game->playerSlot < 0 || playerSlot >= VF_CAMERA_COUNT(game->actors)) {
            vfResetSfxTimers(game);
            return 0;
        }
#endif
        slot_runtime->slotIndex = playerSlot;
        if (vfValidateFacingQuadrantForContextAction(self, slot_runtime) != -1)
            return vfUpdateFollowupHitTargetPosition(self, slot_runtime);
        if (vfEvalFollowupHitWindow(self, slot_runtime) != -1)
            return vfSetFollowupHitFor(self, slot_runtime);

        player = VF_SOUND_GAME->actors[playerSlot];
        if (
#if !defined(SHENMUE_S1_SHC)
            !player ||
#endif
            player->forwardClearance < 3.0f || player->backwardClearance < 3.0f || player->leftClearance < 3.0f ||
            player->rightClearance < 3.0f) {
            vfResetSfxTimers(VF_SOUND_GAME);
            return 0;
        }

        VF_SET_SOUND_SLOTS(VF_SOUND_GAME, 3);
        VF_SOUND_GAME->actorIndex = playerSlot;
        VF_SOUND_GAME->soundContactThreshold = 3.5f;
        VF_SOUND_GAME->soundTimer = 120;
        VF_SOUND_GAME->soundResetTimer = 90;
        ++VF_SOUND_GAME->soundFrames;
        return 0;
    }

    case 3: {
        (void)vfUpdateFollowupProbePointAndCheckQuadrant(self, slot_runtime);
        if (
#if !defined(SHENMUE_S1_SHC)
            groupIdx < VF_CAMERA_COUNT(game->soundSlots) &&
#endif
            (VF_SOUND_GAME->soundSlots[groupIdx] & 0x10) == 0 && VF_SOUND_GAME->soundTimer) {
            if (VF_SOUND_GAME->soundResetTimer) {
                if (VF_SOUND_GAME->soundResetTimer == 1)
                    VF_SET_SOUND_SLOTS(VF_SOUND_GAME, 4);
            } else {
                VF_SET_SOUND_SLOTS(VF_SOUND_GAME, 3);
                VF_SOUND_GAME->soundResetTimer = 90;
            }
            return groupIdx;
        }
        vfResetSfxTimers(VF_SOUND_GAME);
    }
    }
    return 0;
}

#undef VF_SOUND_GAME
#undef VF_SET_SOUND_SLOTS

int8_t vfEvalState48CloseContactPointGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    return self->FMW_U6 contactPoints[(int8_t)slot_runtime->slotIndex] > 5.0f ? -1 : 48;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !defined(SHENMUE_S1_SHC)
int32_t VF_ReturnConst_3(void) {
    return 49;
}
#endif

uint8_t vfUpdateFollowupProbePointAndCheckQuadrant(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *const cameraActor = g_pFightMain->actors[g_pFightMain->actorIndex];
    int32_t angleIndex = (((int16_t)cameraActor->contactAngles[self->slotIndex] >> 13) + 1 & 7);
    self->followTargetPosition.x = cameraActor->FMWP_U2 contactCurrentPosition.x + kVFMainQuadrantOffsets[angleIndex].x;
    self->followTargetPosition.z = cameraActor->FMWP_U2 contactCurrentPosition.z + kVFMainQuadrantOffsets[angleIndex].y;
    if ((uint8_t)vfStageResolveQuadrantForPointXZ(self->followTargetPosition.x, self->followTargetPosition.z, 0xff) == 0xff) {
        g_pFightMain->soundSlots[self->slotIndex] |= 0x10;
    } else {
        self->inputFlags = 0x2000;
        self->followupState = 2;
    }
}

int8_t vfReturnState49(VFActor *unused, VFSlotRuntimeState *unused2) {
    return 49;
}

uint8_t VFActor_UpdateCameraAndContactPosition(VFActor *self, VFSlotRuntimeState *unused) {
    VFActor *const target = g_pFightMain->actors[g_pFightMain->actorIndex];
    self->inputFlags = 0x2002;
    self->followTargetPosition.x = target->FMWP_U2 contactCurrentPosition.x;
    self->followTargetPosition.z = target->FMWP_U2 contactCurrentPosition.z;
}

#if defined(SHENMUE_S1_SHC)
uint8_t vfAssignFollowTargetPosForFollowup(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFStageObject *object = g_vfStageObjs[(int8_t)self->stageHitObjectIndex];
    int16_t angle = Shenmue_Atan2Fixed(self->FMWP_U2 contactCurrentPosition.x - object->position.x,
                                      self->FMWP_U2 contactCurrentPosition.z - object->position.z);
    int16_t relative = angle - self->temporaryFacingAngle + 0x4000;
    if (*(const uint16_t *)&slot_runtime->VFSRS_U4_U byteaa > 300) {
        slot_runtime->VFSRS_U4_U currentStageHitResponseFrames = 300;
        return 44;
    } else if ((object->VFSO_U5 environmentFlags & (1U << (int8_t)self->slotIndex)) && !(relative & 0x8000)) {
        return vfSelectAICommand(self, 210, 0);
    } else {
        self->followTargetPosition.x = object->position.x;
        self->followTargetPosition.z = object->position.z;
        self->inputFlags = 0x2000;
        self->followupState = 2;
    }
    return 0;
}
#else
uint8_t vfAssignFollowTargetPosForFollowup(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFStageObject *const object = g_vfStageObjs[((uint8_t)(self->stageHitObjectIndex))];
    const uint16_t yaw =
        Shenmue_Atan2Fixed(self->FMWP_U2 contactCurrentPosition.x - object->position.x, self->FMWP_U2 contactCurrentPosition.z - object->position.z);
    const int16_t relative = ((int16_t)(0x4000 - self->temporaryFacingAngle + yaw));
    const uint16_t frames = slot_runtime->VFSRS_U4_U byteaa | (((uint16_t)(slot_runtime->VFSRS_U4_U unknownab)) << 8);
    if (frames <= 300U) {
        if (((object->VFSO_U5 environmentFlags >> self->slotIndex) & 1) == 0 || relative < 0) {
            self->followTargetPosition.x = object->position.x;
            self->followTargetPosition.z = object->position.z;
            self->inputFlags = 0x2000U;
            self->followupState = 2;
            return 0;
        }
        return vfSelectAICommand(self, 210, 0);
    }
    slot_runtime->VFSRS_U4_U currentStageHitResponseFrames = 300;
    return 44;
}
#endif

int8_t vfEvalState51HitState800000Gate(VFActor *self, VFSlotRuntimeState *unused) {
    if (!(self->motionFlags & 0x800000))
        return -1;
    return 51;
}

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_7(void) {
    return -1;
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfUpdateCameraRelatedBasedOnContactAngles(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    int16_t relativeAngle = self->temporaryFacingAngle - self->contactAngles[self->targetSlotIndex];
    float distance = self->FMW_U6 contactPoints[self->targetSlotIndex];
    if (distance < 4.0f || distance > 15.0f || g_pFightMain->guardEffectTimer < 300U) {
        return vfSelectAICommand(self, 211, 0);
    } else if (distance < 7.0f || (uint16_t)slot_runtime->VFSRS_U4_U currentStageHitResponseFrames > 150) {
        (void)vfSelectAICommand(self, 212, 0);
        self->inputFlags = 0;
    } else if (relativeAngle < -1024) {
        self->inputFlags = 0x80;
        return 0x80;
    } else if (relativeAngle > 1024) {
        self->inputFlags = 0x40;
        return 0x40;
    }
    return 0;
}
#else
uint8_t vfUpdateCameraRelatedBasedOnContactAngles(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    int8_t targetSlot;
    size_t targetIndex;
    int16_t relativeAngle;
    float distance;
    if (!self || !slot_runtime)
        return 0;
    targetSlot = self->targetSlotIndex;
    if (targetSlot < 0 || ((size_t)(targetSlot)) >= VF_CAMERA_COUNT(self->FMW_U6 contactPoints))
        return 0;

    targetIndex = ((size_t)(targetSlot));
    relativeAngle = ((int16_t)(self->temporaryFacingAngle - ((uint16_t)(self->contactAngles[targetIndex]))));
    distance = self->FMW_U6 contactPoints[targetIndex];
    if (distance < 4.0f || distance > 15.0f || !self->game || self->game->guardEffectTimer < 300u) {
        return vfSelectAICommand(self, 211, 0);
    }

    if (distance < 7.0f || ((uint16_t)(slot_runtime->VFSRS_U4_U currentStageHitResponseFrames)) > 150u) {
        (void)vfSelectAICommand(self, 212, 0);
        self->inputFlags = 0;
        return 0;
    }
    if (relativeAngle < -1024) {
        self->inputFlags = 0x80;
        return ((uint8_t)(0x80));
    }
    if (relativeAngle > 1024) {
        self->inputFlags = 0x40;
        return ((uint8_t)(0x40));
    }
    return 0;
}
#endif

#if SHENMUE_IS_S1
void VF_NoOp_8(void) {
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfEvalMultiEnemyAirAssistWindow(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const VFActor *target = self->FMW_U1 targetActor;
    VFMAData *game = g_pFightMain;
    uint8_t team;
    if (game->battleType == 5U && (uint8_t)game->enemyRanks[(int8_t)self->slotIndex] == 1)
        return -1;
    if ((self->groundContactFlags & 1) != 0 || target->pairContactPriority || (self->hitStateFlags2 & 0x2001d010U) != 0 ||
        (self->motionFlags & 0x08000000U) != 0)
        return -1;
    team = game->battleMeta.groups[(int8_t)self->slotIndex]->teamId;
    if (g_pFightStage->aliveByTeam[team] < 2)
        return -1;
    if ((target->hitStateFlags2 & 0x20000000U) != 0)
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] > slot_runtime->assistWindowCurrent - 0.2f)
        return -1;
    if (self->FMW_U6 contactPoints[self->targetSlotIndex] < slot_runtime->assistWindowCurrent - 0.8f)
        return -1;
    return 53;
}
#else
int8_t vfEvalMultiEnemyAirAssistWindow(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    double distance;
    double assist;
    const VFActor *target = self->FMW_U1 targetActor;
    VFMAData *game = &(*self->game);
    if (game->battleType == 5U && game->enemyRanks[self->slotIndex] == 1)
        return -1;
    if ((self->groundContactFlags & 1) != 0 || target->pairContactPriority || (self->hitStateFlags2 & 0x2001d010U) != 0 ||
        (self->motionFlags & 0x08000000U) != 0 || g_pFightStage->aliveByTeam[game->battleMeta.groups[self->slotIndex]->teamId] < 2U ||
        (target->hitStateFlags2 & 0x20000000U) != 0)
        return -1;
    distance = self->FMW_U6 contactPoints[self->targetSlotIndex];
    assist = slot_runtime->assistWindowCurrent;
    if (distance > assist - 0.2)
        return -1;
    return assist - 0.8 > distance ? -1 : 53;
}
#endif

#if SHENMUE_IS_S1
int32_t VF_ReturnMinusOne_8(void) {
    return -1;
}
#endif

#if defined(SHENMUE_S1_SHC)
uint8_t vfSetCamCtrlFlagsFromSfxSlotOrder(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t order = g_pFightMain->soundSlotOrder[(int8_t)self->slotIndex];
    VFActor *target = self->FMW_U1 targetActor;
    if ((*(const uint16_t *)&slot_runtime->VFSRS_U4_U byteaa & 0x1f) == 0) {
        if (RandomInt() & 1)
            g_pFightMain->reserved2a1[order + 2] = 1;
        else
            g_pFightMain->reserved2a1[order + 2] = 2;
        if (target->motionFlags & 0x800) {
            if ((int16_t)target->facingAngle - (int16_t)target->contactAngles[order] < 0)
                g_pFightMain->reserved2a1[order + 2] = 1;
            else
                g_pFightMain->reserved2a1[order + 2] = 2;
        }
    }
    if (g_pFightMain->reserved2a1[order + 2] == 2)
        self->inputFlags = 0x1040;
    else
        self->inputFlags = 0x1080;
    return (uint8_t)self->inputFlags;
}
#else
uint8_t vfSetCamCtrlFlagsFromSfxSlotOrder(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const uint8_t order = self->game->soundSlotOrder[self->slotIndex];

    uint8_t *side = &(((uint8_t *)(self->game))[0x2a3U + order]);
    const VFActor *target = self->FMW_U1 targetActor;
    if ((slot_runtime->VFSRS_U4_U byteaa & 0x1fU) == 0) {
        (*side) = (NextVFFrameEventRandomWord() & 1U) != 0 ? 1U : 2U;
        if ((target->motionFlags & 0x800U) != 0)
            (*side) = ((uint8_t)((((int16_t)(target->facingAngle)) - ((int16_t)(target->contactAngles[order])) >= 0) + 1));
    }
    self->inputFlags = (*side) == 2U ? 0x1040U : 0x1080U;
    return ((uint8_t)(self->inputFlags));
}
#endif

#if defined(SHENMUE_S1_SHC)
int8_t vfCheckEnemyAttackPressureGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t i;
    uint8_t team;
    VFMAData *game = g_pFightMain;
    if (game->battleType == 5U) {
        if (game->remainingEnemies < 20)
            return -1;
        if ((int8_t)game->primaryTargetSlot != -1 && (game->battleMeta.waves[(int8_t)self->slotIndex]->selectFlags & 0x80U) != 0)
            return 0;
        if ((uint8_t)game->enemyRanks[(int8_t)self->slotIndex] == 1)
            return -1;
    }
    team = game->VFMAD_U1 slotTeamId[(int8_t)self->slotIndex];
    for (i = 0; i < kBattleSlots; ++i)
        if (game->characters[i] && game->VFMAD_U1 slotTeamId[i] == team && i != (int8_t)self->slotIndex &&
            (game->actors[i]->hitFlags & 0x100U) != 0)
            return 0;
    if (game->playerSlot != -1 && (int8_t)self->slotIndex != (int8_t)game->actors[game->playerSlot]->pairedFighterId)
        slot_runtime->phaseConfig[0] >>= 2;
    return -1;
}
#else
int8_t vfCheckEnemyAttackPressureGate(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t i;
    VFMAData *game = &(*self->game);
    if (game->battleType == 5U) {
        if (game->remainingEnemies < 20U)
            return -1;
        if (game->primaryTargetSlot != 0xffU && (game->battleMeta.waves[self->slotIndex]->selectFlags & 0x80U) != 0)
            return 0;
        if (game->enemyRanks[self->slotIndex] == 1)
            return -1;
    }
    for (i = 0; i < kBattleSlots; ++i)
        if (game->characters[i] && game->VFMAD_U1 slotTeamId[i] == game->VFMAD_U1 slotTeamId[self->slotIndex] && i != self->slotIndex &&
            (game->actors[i]->hitFlags & 0x100U) != 0)
            return 0;
    if (game->playerSlot != -1 && self->slotIndex != game->actors[((uint8_t)(game->playerSlot))]->pairedFighterId)
        slot_runtime->phaseConfig[0] >>= 2;
    return -1;
}
#endif

int8_t vfEvalState56PlayerContactPointGate(VFActor *self, VFSlotRuntimeState *unused) {
    int8_t slot = g_pFightMain->playerSlot;
    if (slot == -1 || self->FMW_U6 contactPoints[slot] < 6.0f)
        return -1;
    return 56;
}

uint8_t VFActor_SetActorTableIndexTemporarily(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    uint8_t saved = slot_runtime->slotIndex;
    slot_runtime->slotIndex = g_pFightMain->playerSlot;
    vfUpdateFollowupHitTargetPosition(self, slot_runtime);
    slot_runtime->slotIndex = saved;
}

int8_t vfEvalState57ContactVsSlotThreshold(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    const float distance = self->FMW_U6 contactPoints[self->targetSlotIndex];
    if (distance > 4.0f || slot_runtime->assistWindowCurrent - 1.0f > distance)
        return -1;
    return 57;
}

uint8_t Script_vfUpdateCameraCtrlFlags(VFActor *self, VFSlotRuntimeState *slot_runtime) {
    if (!self || !slot_runtime)
        return 0;
    if ((slot_runtime->VFSRS_U4_U previousUpdateIndex & 0x20u) != 0) {
        self->inputFlags = 0;
        return 0;
    }
    if ((slot_runtime->VFSRS_U4_U previousUpdateIndex & 0x3Fu) == 0) {
        uint8_t randomSector = 0;
        const float contactPoint = self->FMW_U6 contactPoints[((uint8_t)(self->targetSlotIndex)) & 7u];
        if (contactPoint <= 3.0f)
            randomSector =
                !(((double)(slot_runtime->assistWindowCurrent)) - 0.7 > ((double)(contactPoint))) ? ((uint8_t)(NextVFFrameEventRandomWord() & 7U)) : 4;
        slot_runtime->VFSRS_U4_U byteb8 = randomSector;
    }
    self->inputFlags = kVFMainCameraSectors[slot_runtime->VFSRS_U4_U byteb8 & 7u];
    return ((uint8_t)(self->inputFlags));
}
constexpr VFAIBehaviour kVFAIBehaviours[] = {{vfReturnState00, vfRefreshRandomPhaseRoll}, {vfEvalRandomPhaseGate, vfSelectRandomAICommand},
    {vfEvalFollowupHitWindow, vfSetFollowupHitFor}, {vfEvalState03GroundedNoPairContact, vfResetAndSelectRandomAICommandFromMovePool54OrFallback},
    {vfEvalState04PhaseCfg10Gate, vfSetCamCtrlFlagsByFrameParity}, {vfEvalState05GuardOrMoveParamGate, vfResetCameraStateAndSetCamCtrlByOpponentState},
    {vfEvalState06AirbornePairContactGate, vfResetAndSelectRandomAICommandFromMovePool58Or5C}, {vfCallbackReject, vfCallbackNoOp},
    {vfCallbackReject, vfCallbackNoOp}, {vfCallbackReject, vfCallbackNoOp}, {vfCallbackReject, vfCallbackNoOp},
    {vfEvalState11ContactDecisionBit8Gate, vfResetAndSelectRandomAICommandFromStylePool60},
    {vfEvalState12LowTargetHpAirContact, vfSelectRandomAttackWindowEndPhaseChoice}, {vfEvalState13AssistAngleGate, vfSelectRandomReactState02EndPhaseChoice},
    {vfEvalState01GroundedTargetAssistGate, nullptr}, {vfEvalState15AirbornePairContactThreshold, vfResetCameraStateAndSetCamCtrlFlag4},
    {vfCheckConfirmInputForFrontContact, vfSelectAICommandFromAnimSetOrRandomFallback}, {vfEvalState17Slot174FrontContactGate, vfHandleHpRegenPhasePostUpdate},
    {vfEvalState05GuardWindowGateA, nullptr}, {vfEvalState05GuardWindowGateB, nullptr}, {vfTriggerFollowupState2OnSfxContact, nullptr},
    {vfEvalState21ContactDecision6000000Gate, vfSelectRandomAICommandFromMovePool62},
    {vfEvalState22ContactAction2400Gate, vfSelectAICommand205IfMoveFlag100Clear}, {vfEvalState23ContactAction5000Gate, vfSelectAICommand206IfMoveFlag100Clear},
    {vfEvalState24ContactAction8800Gate, vfSelectAICommand207IfMoveFlagSet},
    {vfEvalState25ContactDecisionBit4Gate, vfResetAndSelectRandomAICommandFromMovePool5C},
    {vfEvalState26CloseAttackContactGate, vfResetCameraStateAndSetWallSideCamCtrl}, {vfEvalState27FarContactNoPairGate, vfSelectAICommand204OrRandom201202},
    {vfEvalState28FollowupClearanceGate, vfSelectAICommandFromContactActionAndSide},
    {vfEvalState29GroundedNoPairContact, vfSelectRandomAICommandFromFallbackPool4}, {vfEvalState30GroundedClearanceGate, vfSelectRandomAICommandByClearance},
    {vfEvalState31UpdateCamContactGate, vfResetCameraStateAndSetCamCtrlFlag20},
    {vfEvalState32ProbeDistanceGate, vfResetAndSelectRandomAICommandFromStylePool6A}, {nullptr, nullptr}, {nullptr, nullptr},
    {vfEvalState22ContactAction400Gate, nullptr}, {nullptr, nullptr}, {nullptr, nullptr}, {nullptr, nullptr}, {nullptr, nullptr},
    {vfCallbackReject, vfCallbackNoOp}, {vfCallbackReject, vfCallbackNoOp}, {vfEvalState05MoveFlag40000GuardGate, nullptr}, {nullptr, nullptr},
    {vfValidateFacingQuadrantForContextAction, vfUpdateFollowupHitTargetPosition}, {nullptr, nullptr}, {vfCallbackReject, vfCallbackNoOp},
    {vfEvalState47SfxFollowupGate, vfUpdateSfxFollowupSequence}, {vfEvalState48CloseContactPointGate, vfUpdateFollowupProbePointAndCheckQuadrant},
    {vfReturnState49, VFActor_UpdateCameraAndContactPosition}, {vfFindStageHitObjectForGuardAngleResponse, vfAssignFollowTargetPosForFollowup},
    {vfEvalState51HitState800000Gate, vfUpdateCameraRelatedBasedOnContactAngles}, {vfCallbackReject, vfCallbackNoOp},
    {vfEvalMultiEnemyAirAssistWindow, vfSetCamCtrlFlagsFromSfxSlotOrder}, {vfCallbackReject, nullptr}, {vfCheckEnemyAttackPressureGate, nullptr},
    {vfEvalState56PlayerContactPointGate, VFActor_SetActorTableIndexTemporarily}, {vfEvalState57ContactVsSlotThreshold, Script_vfUpdateCameraCtrlFlags}};

#endif
