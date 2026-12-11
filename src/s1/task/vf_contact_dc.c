#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1 || SHENMUE_IS_DEMO
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_vm_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>
typedef FightingMotionWorkPrefix VFContactActor;
typedef VFMADataPrefix VFContactGame;
typedef MotionInformationPrefix VFContactMotion;
enum { kBattleSlots = 4 };
enum { kRunOrDashMode = 0x400U };
enum { VFS_InBattle = 3 };

#else
#include "s1/task/vf_internal_dc.h"
typedef VFActor VFContactActor;
typedef VFMAData VFContactGame;
typedef MotionInformationWork VFContactMotion;
#endif
#include "platform/dc/matrix_dc.h"
float Vector3_ScaleToLength(Vector3 *out, const Vector3 *value, float length);
#define VFPARTICIPANT_VALUE(name) name
#define VFCLPHASE_VALUE(name) name

#if SHENMUE_IS_DEMO
#define g_vfAirborneAngle g_vfTerrainProbeResult
#else
int32_t g_vfAirborneAngle = 0;
#endif
static const Vector3 kVFGuardProbeLocalVectors[2] = {{0.0f, -1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}};
static const Vector3 kVFWristAngleLocalVectors[2] = {{0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}};

uint16_t *vfContactFacingAngle(VFContactActor *actor) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    return &actor->temporaryFacingAngle;
#else
    return &actor->facingYaw;
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int16_t *vfContactMoveAngle(VFContactActor *actor) {
    return &actor->facingYaw;
}
#else
uint16_t *vfContactMoveAngle(VFContactActor *actor) {
    return &actor->temporaryFacingAngle;
}
#endif

uint16_t vfContactMoveAngle_VFActor(const VFContactActor *actor) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    return ((uint16_t)(actor->facingYaw));
#else
    return actor->temporaryFacingAngle;
#endif
}

uint32_t *vfContactPairPriority(VFContactActor *actor) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    return &actor->u14.contactPairPriorityCache;
#else
    return &actor->latchedPairContactPriority;
#endif
}

uint16_t vfContactPriorityFrame(const VFContactActor *actor) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    return actor->pairActionTriggerFrame;
#else
    return actor->pairPriorityAnimationFrame;
#endif
}

void BuildFightNodeTransform(Character *character, uint8_t nodeId, Matrix4x4 *output) {
    VFContactMotion *const motion = MOTN_getMOTM(character);
    MotionNodeRuntime *node;
    Matrix4x4_Push(nullptr);
    node = MOTN_FindNode(nodeId, ((MotionNodeRuntime *)(motion->previousNodes)));
    UnitCurrentMatrix();
    Matrix4x4_Multiply(node->transform);
    GetMatrix(output);
    Matrix4x4_Pop(1);
}

#if !SHENMUE_IS_DEMO
void vfClearMatrixTranslation(Matrix4x4 *matrix) {
    matrix->rows[3].x = matrix->rows[3].y = matrix->rows[3].z = 0.0f;
}

#endif
void TransformFightPoint(const Vector3 *points, Vector3 *out);

int16_t FightFixedAtan2(float x, float z) {
    return ((int16_t)(Shenmue_Atan2Fixed(x, z)));
}

int32_t ConvertFightNodeAngle(const Vector3 *points);

float vfQueryMoveClearance(const VFContactActor *actor, int16_t direction, float maximumDistance) {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    const Vector3 *origin = &(actor->u2.contactCurrentPosition);
#else
    const Vector3 *origin = (actor->moveFlags & 0x10000000U) != 0 ? &(actor->FMWP_U2 contactCurrentPosition) : &(actor->contactProbePositions[0]);
#endif
    CollisionQuery query;
    CollisionCircleSweepQuery *circle;
    uint16_t yaw;
    float distance;
    query.mode = 10;
    circle = &(query.shape.extended10);
    circle->CCSQ_U type = 10;
    yaw = ((uint16_t)(direction + 0x4000));
    circle->direction.x = cos_fixed16(yaw) * maximumDistance;
    circle->direction.y = -sin_fixed16(((int16_t)(yaw))) * maximumDistance;
    circle->CCSQ_U1 result.flags.result = 0;
    circle->CCSQ_U1 result.flags.hitRecordRequested = 1;
    circle->CCSQ_U1 result.flags.alternate = 0;
    circle->CCSQ_U1 result.fraction = 1e+37f;
#if SHENMUE_IS_DEMO
    circle->width = vfGetTerrainContactRadius();
#else
    circle->width = (kVFRootContactVolume.radius > 0.0f ? kVFRootContactVolume.radius : 0.0f) - 0.29999998f;
#endif
    circle->position.x = origin->x;
    circle->position.y = origin->z;
    COLS_QuerySweptMap(&query, MAPCTRL_GetCollisionMask());
    distance = maximumDistance;
    if (circle->CCSQ_U1 result.flags.result == 2) {
        distance = 0.0f;
    } else if (circle->CCSQ_U1 result.flags.result == 1 && circle->CCSQ_U1 result.fraction < 1.0f) {
        if (circle->CCSQ_U1 result.fraction < 0.0f)
            distance = 0.0f;
        else {
            distance *= circle->CCSQ_U1 result.fraction;
            g_vfAirborneAngle = circle->CCSQ_U1 result.hitRecord;
        }
    }
#if SHENMUE_IS_DEMO
    return distance;
#else
    return distance > 0.0f ? distance - 0.29999998f : distance;
#endif
}

#if !SHENMUE_IS_DEMO
float vfFindLowestContactProbeY(const VFContactActor *actor) {
    float lowest = 32000.0f;
    int8_t index;
    for (index = 0; index < 10; ++index) {
        if (lowest > actor->contactProbePositions[index].y)
            lowest = actor->contactProbePositions[index].y;
    }
    return lowest;
}

#endif
static bool vfReadPreviousNodePosition(const VFContactMotion *motion, uint8_t nodeId, Vector3 *output) {
    return MOTN_GetNodePosition(nodeId, ((MotionNodeRuntime *)(motion->previousNodes)), output) != 0;
}

static void vfApplyYawFromCenter(VFContactActor *actor, const Vector3 *node0, float centerX, float centerZ, uint32_t guardMask, uint32_t airborneFlag) {
    const int16_t baseYaw = FightFixedAtan2(node0->x - centerX, node0->z - centerZ);
    uint16_t yawOffset;
    float facingDot;
    actor->field3f8 = 2;
    yawOffset = actor->guardProbeWorldPosition.y < 0.0f ? 0x8000U : 0U;
    facingDot = (centerZ - node0->z) * actor->guardProbeWorldDirection.z + (centerX - node0->x) * actor->guardProbeWorldDirection.x;
    if (facingDot >= 0.0f)
        yawOffset ^= 0x8000U;
    if ((actor->FMWP_U10 hitStateFlags2 & guardMask) != 0) {
        actor->FMWP_U10 hitStateFlags2 =
            ((int16_t)(yawOffset)) < 0 ? actor->FMWP_U10 hitStateFlags2 | airborneFlag : actor->FMWP_U10 hitStateFlags2 & ~airborneFlag;
    }
    *vfContactFacingAngle(actor) = ((uint16_t)(baseYaw + yawOffset));
}

#if SHENMUE_IS_S1

void vfg_Callback_GameInfoEntry(TaskData *data);

#else
void vfg_Callback_GameInfoEntry(TaskData *data) {
    uint8_t index;
    VFMADataPrefix *const game = ((VFMADataPrefix *)(data));
    for (index = 0; index < 4; ++index) {
        if (game->characters[index]) {
            vfUpdateHitFacingAndKnockback(game->actors[index]);
            vfUpdateContactSlotsAndGroundFlags(game->actors[index]);
        }
    }
    for (index = 0; index < 4; ++index) {
        if (game->characters[index])
            vfSelectDefaultReactionAndGuardAnims(game->actors[index]);
    }
    HLib_TransferTaskData(game->gameInfoTask, game->task);
}
#endif

static bool vfContactAngleWithin(int32_t angle) {
    return ((uint16_t)(angle + 0x1ffe)) <= 0x3ffcU;
}

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)

void vfUpdateGroundHeightAndEnemyContacts(VFContactActor *actor) {
    uint32_t nearbyMask;
    uint8_t index;
    VFEnemySlot *slot;
    Character *character;
    VFContactMotion *motion;
    int16_t animation;
    float ground;
    float target;
    ground = actor->targetGroundY + vfAccumEnemyGroundOffsetAndMask(&actor->position, &nearbyMask);
    target = actor->targetGroundY;
    if (ground != target) {
        actor->groundY = ground;
        if (actor->moveFlags & 4U)
            return;
        actor->position.y = ground;
        CHAR_SetWorldPosition(actor->character, &actor->position);
        for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
            slot = &g_pFightStage->enemySlots[index];
            character = slot->character;
            if (!character)
                continue;
            if (slot->state != 3)
                continue;
            if (!(nearbyMask & (1 << index)))
                continue;
            if (slot->triggerFlags & 4U)
                continue;
            motion = ((VFContactMotion *)(slot->motion));
            slot->triggerFlags |= 4U;
            if (slot->triggerFlags & 8U)
                continue;
            if (motion->frameTimer != motion->frameEnd)
                continue;
            if (!(slot->triggerFlags & 2U)) {
                CHAR_SetWorldYaw(character, ((int16_t)(charaGetWorldYaw(character) + slot->u1.u.facingAngle)));
                slot->triggerFlags |= 2U;
            }
            if (slot->triggerFlags & 0x10U)
                animation = 960;
            else if (slot->triggerFlags & 0x20U)
                animation = 959;
            else if (slot->triggerFlags & 1U)
                animation = 294;
            else
                animation = 293;
            vfUpdateDefaultReactionAnim_s1(slot, animation);
            if (slot->triggerFlags & 0x40U)
                ((VFContactMotion *)(slot->motion))->motionFlags |= 0x80U;
            else
                ((VFContactMotion *)(slot->motion))->motionFlags &= ~0x80U;
        }
    } else if (actor->groundY > target) {
        actor->groundY = target;
        if (!(actor->moveFlags & 4U)) {
            actor->position.y = target;
            CHAR_SetWorldPosition(actor->character, &actor->position);
        }
    }
}

#endif

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1

void vfUpdateContactEffectorHeightConstraints_Callback(VFContactMotion *motion, void *user) {
    VFEnemySlot *const group = ((VFEnemySlot *)(user));
    Vector3 position;
    size_t effector = 0;
    for (; effector < 7; ++effector) {
        float height;
        float offset;
        float top;
        float floor;
        bool changed;
        MOTN_GetNodeCachedPosition(kVFContactEffectorNodes[effector], ((MotionNodeRuntime *)(motion->activeNodes)), &position);
        memcpy(&height, &kVFContactEffectorHeightBits[effector], sizeof(height));
        offset = group->effectorGroundOffsets[effector];
        top = height + group->position.y;
        floor = height + offset;
        changed = false;
        if (top <= position.y || position.y <= floor) {
            group->VFES_U effectorHeightBlend[effector] = -10000.0f;
            if (floor > position.y) {
                changed = true;
                position.y = floor;
            }
        } else {
            float blend = group->VFES_U effectorHeightBlend[effector];
            changed = true;
            if (blend == -10000.0f) {
                blend = position.y - floor;
                group->VFES_U effectorHeightBlend[effector] = blend;
            }
            group->VFES_U effectorHeightBlend[effector] = blend * 0.5f;
            position.y = blend * 0.5f + offset;
        }
        if (!changed)
            continue;
        MOTN_SetNodeCachedPosition(kVFContactEffectorNodes[effector], ((MotionNodeRuntime *)(motion->activeNodes)), &position);
    }
}

Vector3 vfComputeNearbyFighterPush(float currentX, float currentZ, float previousX, float previousZ) {
    const float kContactDiameter = 0.79999995f;
    const float currentLengthSquared = currentX * currentX + currentZ * currentZ;
    Vector3 result;
    float previousLength;
    if (currentLengthSquared > 0.0f) {
        const float penetration = kContactDiameter - SHEN_SQRT(currentLengthSquared);
        const float dot = previousX * currentX + previousZ * currentZ;
        float scale;
        if (dot < 0.0f) {
            const float cross = previousZ * currentX - previousX * currentZ;
            const int16_t angle = ((int16_t)(Shenmue_Atan2Fixed(cross, dot)));
            const uint16_t rotation = ((uint16_t)(2 * (-0x4000 - ((int32_t)(angle)))));
            Vector3 rotated;
            Vector3 current;
            UnitCurrentMatrix();
            Matrix4x4_RotateAroundY_Wrapper(rotation);
            current.x = currentX;
            current.y = 0.0f;
            current.z = currentZ;
            Matrix4x4_Transform(&current, &rotated);
            scale = penetration / SHEN_SQRT((rotated.y * rotated.y + rotated.x * rotated.x) + rotated.z * rotated.z);
            result.x = rotated.x - currentX + scale * rotated.x;
            result.y = 0.0f;
            result.z = rotated.z - currentZ + scale * rotated.z;
            return result;
        }
        scale = penetration / SHEN_SQRT(currentLengthSquared);
        result.x = scale * currentX;
        result.y = 0.0f;
        result.z = scale * currentZ;
        return result;
    }

    previousLength = SHEN_SQRT(previousX * previousX + previousZ * previousZ);
    result.x = previousX * (kContactDiameter / previousLength);
    result.y = 0.0f;
    result.z = previousZ * (kContactDiameter / previousLength);
    return result;
}

bool vfNearbyFighterUsesDirectedContact(const VFEnemySlot *fighter) {
    return fighter->wave && fighter->wave->contactType >= 3U && fighter->wave->contactType <= 5U;
}

int32_t vfResolveAttackOrPush(VFCLParticipantTmp *participants, int self, int other) {
    VFEnemySlot *nearby;
    VFContactActor *actor;
    size_t contactType;
    float currentX;
    float currentZ;
    Vector3 push;
    const VFContactConfig *config;
    VFCLTaskData *context;
    const float diameter = 0.79999995f;
    if (!participants || self < 0 || other < 0 || self >= 16 || other >= 16 || self == other || participants[self].type != VFPARTICIPANT_VALUE(Sub) ||
        participants[other].type != VFPARTICIPANT_VALUE(Main)) {
        return 0;
    }

    nearby = ((VFEnemySlot *)(participants[self].u.fcmg));
    actor = participants[other].u.actor;
    if (!nearby || !actor || !actor->game || (actor->hitStateFlags2 & 0x000c0000U) != 0) {
        return 0;
    }

    contactType = 0;
    if (vfNearbyFighterUsesDirectedContact(nearby)) {
        contactType = 1;
    } else if ((actor->hitStateFlags2 & 0x00010000U) != 0 || actor->collisionHitFlags != 0 || (actor->motionFlags & 0x00000c00U) != 0) {
        contactType = 2;
    }

    currentX = nearby->position.x - actor->FMWP_U2 contactCurrentPosition.x;
    currentZ = nearby->position.z - actor->FMWP_U2 contactCurrentPosition.z;
    if (currentX * currentX + currentZ * currentZ >= diameter * diameter) {
        return 0;
    }

    push = vfComputeNearbyFighterPush(currentX, currentZ, participants[self].x - participants[other].x, participants[self].z - participants[other].z);
    config = &(kVFContactConfigurations[contactType]);
    vfSetNearbyFighterXZ(nearby, push.x * config->slideScale, push.z * config->slideScale);
    context = ((VFCLTaskData *)(actor->game->collisionData));
    if (context) {
        vfclMoveEntityWithContactHistory(actor, -(push.x * config->stickScale), -(push.z * config->stickScale));
    }
    return 1;
}

void vfResolveMutualPush(VFCLParticipantTmp *participants, int entityA, int entityB) {
    VFEnemySlot *first;
    VFEnemySlot *second;
    size_t contactType;
    float currentX;
    float currentZ;
    Vector3 push;
    const VFContactConfig *config;
    const float diameter = 0.79999995f;
    if (!participants || entityA < 0 || entityB < 0 || entityA >= 16 || entityB >= 16 || entityA == entityB ||
        participants[entityA].type != VFPARTICIPANT_VALUE(Sub) || participants[entityB].type != VFPARTICIPANT_VALUE(Sub)) {
        return;
    }

    first = ((VFEnemySlot *)(participants[entityA].u.fcmg));
    second = ((VFEnemySlot *)(participants[entityB].u.fcmg));
    if (!first || !second)
        return;

    contactType = vfNearbyFighterUsesDirectedContact(first) ? 1U : 0U;
    if (vfNearbyFighterUsesDirectedContact(second)) {
        if (contactType == 1U)
            return;
        contactType = 2U;
    }

    currentX = first->position.x - second->position.x;
    currentZ = first->position.z - second->position.z;
    if (currentX * currentX + currentZ * currentZ >= diameter * diameter) {
        return;
    }

    push = vfComputeNearbyFighterPush(currentX, currentZ, participants[entityA].x - participants[entityB].x, participants[entityA].z - participants[entityB].z);
    config = &(kVFContactConfigurations[contactType]);
    vfSetNearbyFighterXZ(first, push.x * config->slideScale, push.z * config->slideScale);
    vfSetNearbyFighterXZ(second, -(push.x * config->stickScale), -(push.z * config->stickScale));
}

void vfclResolveHitVsHitOutcome(VFCLTaskData *context, uint8_t entityA, uint8_t entityB) {
    VFContactGame *const game = context->owner;
    VFContactActor *first;
    VFContactActor *second;
    if (!game || entityA >= kBattleSlots || entityB >= kBattleSlots || entityA == entityB) {
        return;
    }
    first = game->actors[entityA];
    second = game->actors[entityB];
    if (!first || !second)
        return;
    vfclResolveHitVsHitOutcome_VFActor_VFActor(first, second);
}

bool vfclCheckEnvironmentObstruction(VFCLTaskData *context, const VFContactActor *first, const VFContactActor *second);

struct VFMapCollisionResult {
    uint32_t flags;
    float fraction;
    int32_t angle;
};

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
#if SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#else
#include "s1/task/vf_contact_data_dc.h"
#endif
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1
const SHEN_ARRAY(uint32_t, 44, kVFMoveCategoryMasks) = {0, 8, 64, 16, 128, 48, 384, 2048, 16384, 6144, 49152, 6144, 49152, 432, 7168, 57344, 2, 4, 514, 6, 514,
    55296, 24, 192, 26, 194, 56, 448, 55296, 18432, 6192, 49536, 66, 66, 9730, 76, 20480, 34816, 55296, 432, 504, 0xffffffffU, 65026, 1022};

float vfAccumEnemyGroundOffsetAndMask(const Vector3 *position, uint32_t *nearbyEnemies) {
    (*nearbyEnemies) = 0;
    {
    float penalty = 0.0f;
    uint8_t index;
    for (index = 0; index < g_pFightStage->maxEnemies; ++index) {
        const VFEnemySlot *slot = &(g_pFightStage->enemySlots[index]);
        if (slot->character && slot->state == 3) {
            const float dx = position->x - slot->position.x;
            const float dz = position->z - slot->position.z;
            if (SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz)) < 0.7f) {
                penalty += 0.12f;
                if (nearbyEnemies)
                    (*nearbyEnemies) |= 1 << index;
            }
        }
    }
    return penalty;
}
}

void vfRotateRootTranslation(angle, input, output)
    int16_t angle;
    const Vector3 *input;
    Vector3 *output;
{
    output->x = CalculateFixedCosine(angle) * input->x - CalculateFixedSine(angle) * input->z;
    output->y = input->y;
    output->z = CalculateFixedSine(angle) * input->x + CalculateFixedCosine(angle) * input->z;
}

float shenCheckIntersectionWithOffset(Character *character, Vector3 *position) {
    float y[1];
    float height;
    const CharacterNode *node;
    if (SHEN_FABS(position->y) < 1.1920929e-07f)
        position->y = 0.0f;
    y[0] = position->y;
    position->y = position->y + 1.0f;
    height = MapProbe_UpdateIntersectionStateAtPoint(position);
    position->y = y[0];
    if (character)
        for (node = CHAR_GetTransformNode(character)->child; node; node = node->child)
            height += node->position.y;
    return height;
}

#endif

#if SHENMUE_IS_DEMO
void vfUpdateMotionEffectors(MotionInformationPrefix *motion, void *user) {
    FightingMotionWorkPrefix *const other = ((FightingMotionWorkPrefix *)(user));
    const FightingMotionWorkPrefix *target;
#else
void vfclResolveContactPoseConstraints(VFContactMotion *motion, void *user) {
    FightingMotionWork *const other = ((FightingMotionWork *)(user));
    const FightingMotionWork *target;
#endif
    Vector3 positions[7];
    size_t effector;
    float yOffset;
    float offsets[7];
    bool airborne;
    uint8_t groundSide;
    float attackBlend;
    bool changed[7];
#if SHENMUE_IS_DEMO
    const float limit = 0.29999998f;
#else
    float limit;
    if ((other->game->gameFlags & 0x2000000U) != 0)
        return;
#endif
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(other->character));
#if SHENMUE_IS_DEMO
    target = other->target;
#else
    target = other->u1.target;
#endif
    for (effector = 0; effector < 7; ++effector)
#if SHENMUE_IS_DEMO
        MOTN_GetNodeCachedPosition(kVFContactEffectorNodes[effector], motion->cachedNodes, &positions[effector]);
#else
        MOTN_GetNodeCachedPosition(kVFContactEffectorNodes[effector], ((MotionNodeRuntime *)(motion->activeNodes)), &positions[effector]);
#endif
    yOffset = 0.0f;
    memset(offsets, 0, sizeof(offsets));
#if SHENMUE_IS_DEMO
    for (effector = 0; effector < 2; ++effector) {
        const float height = vfGetCharacterGroundHeight(other->character, &positions[effector]);
        const float penalty = vfSumDefeatedEnemyGroundOffsets(&positions[effector], &other->effectorEnemyMasks[effector]);
        offsets[effector] = height + penalty;
    }
#else
    offsets[0] =
        vfAccumEnemyGroundOffsetAndMask(&positions[0], &(other->effectorEnemyMasks[0])) + shenCheckIntersectionWithOffset(other->character, &(positions[0]));
    offsets[1] =
        vfAccumEnemyGroundOffsetAndMask(&positions[1], &(other->effectorEnemyMasks[1])) + shenCheckIntersectionWithOffset(other->character, &(positions[1]));
#endif
    airborne = (other->moveFlags & 4U) != 0;
    if (!airborne && (other->FMWP_U10 hitStateFlags2 & 0x4000U) == 0) {
#if SHENMUE_IS_DEMO
        groundSide = offsets[1] > offsets[0] ? 0 : 1;
        if ((other->hitStateFlags & 0x100U) != 0) {
            const uint32_t category = kVfActorMoveCategories[other->moveCategoryIndex];
#else
        groundSide = offsets[1] <= offsets[0] ? 1 : 0;
        if ((other->hitFlags & 0x100U) != 0) {
            const uint32_t category = kVFMoveCategoryMasks[other->moveId];
#endif
            if (!groundSide && (category & 0x1c00U) != 0)
                groundSide = 1;
            else if ((category & 0xe000U) != 0)
                groundSide = 0;
        }
        if (other->groundY > offsets[groundSide])
            yOffset = offsets[groundSide] - other->groundY;
    }
    attackBlend = 0.0f;
#if SHENMUE_IS_DEMO
    if ((other->hitStateFlags & 0x100U) != 0 && !airborne) {
        const float dx = other->u2.contactCurrentPosition.x - target->u2.contactCurrentPosition.x;
        const float dz = other->u2.contactCurrentPosition.z - target->u2.contactCurrentPosition.z;
#else
    if ((other->hitFlags & 0x100U) != 0 && !airborne) {
        const float dx = other->u2.collisionCandidatePosition.x - target->u2.collisionCandidatePosition.x;
        const float dz = other->u2.collisionCandidatePosition.z - target->u2.collisionCandidatePosition.z;
#endif
        const float distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
        float amount = 0.0f;
        uint16_t frame;
        uint16_t attackWindowEnd;
#if SHENMUE_IS_DEMO
        if (!(distance > 1.0f))
#else
        if (distance <= 1.0f)
#endif
            amount = 1.0f;
        else if (distance < 2.0f)
            amount = 2.0f - distance;
        frame = other->currentAnimationEndFrame;
        attackWindowEnd = other->attackWindowEndFrame;
        if (frame < attackWindowEnd) {
            attackBlend = ((float)(frame)) / ((float)(attackWindowEnd)) * amount;
        } else {
            float scale = 1.0f;
            const uint16_t middle = other->reactionMidFrame;
            if (frame > middle) {
                const float progress = (((float)(frame)) - ((float)(middle))) / (((float)(((uint16_t)(other->reactionAnimationEndFrame)))) - ((float)(middle)));
                scale = 1.0f - progress;
            }
            attackBlend = scale * amount;
        }
    }
    memset(changed, 0, sizeof(changed));
#if !SHENMUE_IS_DEMO
    limit = 0.0f;
#endif
    for (effector = 0; effector < 7; ++effector) {
        float offset;
        float heightBits;
        float top;
        float floor;
#if !SHENMUE_IS_DEMO
        float sideDelta;
#endif
#if SHENMUE_IS_DEMO
        if (effector > 1) {
            const float height = vfGetCharacterGroundHeight(other->character, &positions[effector]);
            const float penalty = vfSumDefeatedEnemyGroundOffsets(&positions[effector], &other->effectorEnemyMasks[effector]);
            offsets[effector] = height + penalty;
        }
#else
        if (effector > 1)
            offsets[effector] = vfAccumEnemyGroundOffsetAndMask(&positions[effector], &(other->effectorEnemyMasks[effector])) +
                shenCheckIntersectionWithOffset(other->character, &(positions[effector]));
#endif
        offset = offsets[effector];
        other->effectorGroundOffsets[effector] = offset;
        memcpy(&heightBits, &kVFContactEffectorHeightBits[effector], sizeof(heightBits));
        top = heightBits + other->FMWP_U1 position.y;
        floor = offset + heightBits;
        if (yOffset != 0.0f) {
            changed[effector] = true;
            top += yOffset;
            positions[effector].y += yOffset;
        }
#if SHENMUE_IS_DEMO
        if ((other->hitStateFlags & 0x100U) != 0 && target->fightStyleIndex != 0x15U && (target->hitFlags & 0x2000000U) == 0 && (other->moveFlags & 4U) == 0) {
            const uint32_t category = kVfActorMoveCategories[other->moveCategoryIndex];
#else
        if ((other->hitFlags & 0x100U) != 0 && target->fightStyleIndex != 0x15U && (target->hitStateFlags & 0x2000000U) == 0 && (other->moveFlags & 4U) == 0) {
            const uint32_t category = kVFMoveCategoryMasks[other->moveId];
#endif
            bool apply = false;
            if (effector == 0) {
                apply = (category & 0x1000U) != 0;
#if !SHENMUE_IS_DEMO
                if (apply)
                    limit = 0.29999998f;
#endif
            } else if (effector == 1) {
                apply = (category & 0x8000U) != 0;
#if !SHENMUE_IS_DEMO
                if (apply)
                    limit = 0.29999998f;
#endif
            } else if (effector == 5) {
                apply = (category & 0x20U) != 0;
#if !SHENMUE_IS_DEMO
                if (apply)
                    limit = 0.19999999f;
#endif
            } else if (effector == 6) {
                apply = (category & 0x100U) != 0;
#if !SHENMUE_IS_DEMO
                if (apply)
                    limit = 0.19999999f;
#endif
            }
            if (apply) {
#if SHENMUE_IS_DEMO
                const float delta = ((target->u25.headGroundDelta + target->groundY) - other->groundY - yOffset) * attackBlend;
#else
                const float delta = ((other->copiedGroundDelta + target->groundY) - other->groundY - yOffset) * attackBlend;
#endif
                const float step = delta > limit ? limit : delta < -limit ? -limit : delta;
                positions[effector].y += step;
#if !SHENMUE_IS_DEMO
                if (floor >= positions[effector].y)
                    positions[effector].y = floor;
#endif
                changed[effector] = true;
            }
        }
#if SHENMUE_IS_DEMO
        if ((other->moveFlags & 4U) != 0 || !(top > positions[effector].y) || !(positions[effector].y > floor)) {
#else
        sideDelta = SHEN_FABS(offset - offsets[groundSide]);
        if ((other->moveFlags & 4U) != 0 || sideDelta <= 0.01f || top <= positions[effector].y || positions[effector].y <= floor) {
#endif
            other->effectorHeightBlend[effector] = -10000.0f;
#if SHENMUE_IS_DEMO
            if (floor > positions[effector].y) {
#else
            if (sideDelta > 0.01f && floor > positions[effector].y) {
#endif
                changed[effector] = true;
                positions[effector].y = floor;
            }
        } else {
            float blend = other->effectorHeightBlend[effector];
            changed[effector] = true;
            if (blend == -10000.0f) {
                blend = positions[effector].y - floor;
                other->effectorHeightBlend[effector] = blend;
            }
            blend /= 2.0f;
            other->effectorHeightBlend[effector] = blend;
            positions[effector].y = offset + blend;
        }
    }
    for (effector = 0; effector < 7; ++effector) {
        if (!changed[effector])
            continue;
#if SHENMUE_IS_DEMO
        MOTN_SetNodeCachedPosition(kVFContactEffectorNodes[effector], motion->cachedNodes, &positions[effector]);
#else
        MOTN_SetNodeCachedPosition(kVFContactEffectorNodes[effector], ((MotionNodeRuntime *)(motion->activeNodes)), &positions[effector]);
#endif
    }
}

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/vfcl_dc.h"

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1

bool vfclParticipantPairWithinContactRange(const VFCLParticipantTmp *participants, uint8_t first, uint8_t second) {
    const VFCLParticipantTmp *participant;
    const Vector3 *positionA;
    const Vector3 *positionB;
    Vector3 delta;
    participant = &(participants[first]);
    if (participant->type == VFPARTICIPANT_VALUE(Main)) {
        const VFContactActor *actor = participant->u.actor;
        positionA = &(((VFCLTaskData *)(actor->game->collisionData))->previousContact[actor->slotIndex]);
    } else {
        positionA = &(((const VFEnemySlot *)(participant->u.fcmg))->position);
    }
    participant = &(participants[second]);
    if (participant->type == VFPARTICIPANT_VALUE(Main)) {
        const VFContactActor *actor = participant->u.actor;
        positionB = &(((VFCLTaskData *)(actor->game->collisionData))->previousContact[actor->slotIndex]);
    } else {
        positionB = &(((const VFEnemySlot *)(participant->u.fcmg))->position);
    }
    delta.x = positionB->x - positionA->x;
    delta.y = positionB->y - positionA->y;
    delta.z = positionB->z - positionA->z;
    if (delta.x * delta.x + delta.y * delta.y + delta.z * delta.z < 4.4099994f)
        return true;
    return false;
}

void vfBuildContactsAndResolvePushOrHit(VFCLTaskData *context, VFCLParticipantTmp *participants, int participantLen, VFCLPhase phase) {
    VFMAData *owner = context->owner;
    int first;
    int second;
    const VFCLParticipantTmp *a;
    const VFCLParticipantTmp *b;
    uint8_t slotA;
    uint8_t slotB;
    VFContactActor *actorA;
    VFContactActor *actorB;
    bool paired;
    for (first = participantLen - 2; first >= 0; --first) {
        a = &(participants[first]);
        for (second = first + 1; second < participantLen; ++second) {
            if (phase) {
                if (a->link || participants[second].link)
                    continue;
            } else if (!a->link && !participants[second].link) {
                continue;
            }
            if (vfclParticipantPairWithinContactRange(participants, first, second) != true)
                continue;
            b = &(participants[second]);
            if (a->type == VFPARTICIPANT_VALUE(Main)) {
                if (b->type == VFPARTICIPANT_VALUE(Main)) {
                    slotA = a->index;
                    slotB = b->index;
                    vfclPrepareContact(context, slotA, slotB);
                    actorA = owner->actors[slotA];
                    actorB = owner->actors[slotB];
                    if (owner->VFMAD_U1 slotTeamId[slotA] != owner->VFMAD_U1 slotTeamId[slotB] || ((actorA->motionFlags | actorB->motionFlags) & 0x80000000U) != 0)
                        paired = true;
                    else
                        paired = false;
                    if (paired == true)
                        actorA->linkFlags = actorB->linkFlags = 2;
                    else
                        actorA->linkFlags = actorB->linkFlags = 0;
                    if (actorA->fightStyleIndex == 0)
                        actorB->linkFlags |= 1U;
                    if (actorB->fightStyleIndex == 0)
                        actorA->linkFlags |= 1U;
                    if (((actorA->motionFlags | actorB->motionFlags) & 0x800U) != 0)
                        paired = false;
                    if (paired && vfclCheckEnvironmentObstruction(context, actorA, actorB))
                        paired = false;
                    if (paired == true)
                        vfclResolveHitVsHitOutcome(context, slotA, slotB);
                } else {
                    (void)vfResolveAttackOrPush(participants, second, first);
                }
            } else if (b->type == VFPARTICIPANT_VALUE(Main)) {
                (void)vfResolveAttackOrPush(participants, first, second);
            } else {
                vfResolveMutualPush(participants, first, second);
            }
        }
    }
}

void vfclApplyDeltaToContactHistory(VFContactActor *actor, float x, float z) {
    Vector3 *history = actor->contactProbePositions;
    int32_t index;
    for (index = 0; index < 10; ++index) {
        history->x += x;
        history->z += z;
        ++history;
    }
    {
    Vector3 *const contact = (Vector3 *)((SHEN_BYTE *)((VFCLTaskData *)(actor->game->collisionData))->previousContact + (int8_t)(actor->slotIndex * sizeof(Vector3)));
    contact->x += x;
    contact->z += z;
    }
}

bool vfclCheckEnvironmentObstruction(VFCLTaskData *context, const VFContactActor *first, const VFContactActor *second) {
    const Vector3 *start;
    const Vector3 *end;
    float dx;
    float dz;
    CollisionQuery query;
    start = &(context->previousContact[first->slotIndex]);
    end = &(context->previousContact[second->slotIndex]);
    dx = end->x - start->x;
    dz = end->z - start->z;
    if ((dx < 0.0f ? -dx : dx) < 1.1920929e-07f && (dz < 0.0f ? -dz : dz) < 1.1920929e-07f) {
        return false;
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(first->character));
    query.mode = 9;
    query.shape.extended9.u.type = 9;
    query.shape.extended9.u1.result.fraction = 1e+37f;
    query.shape.extended9.u1.result.flags.result = 0;
    query.shape.extended9.u1.result.flags.hitRecordRequested = 0;
    query.shape.extended9.u1.result.flags.alternate = 0;
    query.shape.extended9.direction.x = dx;
    query.shape.extended9.direction.y = dz;
    query.shape.extended9.position.x = start->x;
    query.shape.extended9.position.y = start->z;
    COLS_QuerySweptMap(&query, MAPCTRL_GetCollisionMask());
    return (query.shape.extended9.u1.result.flags.result == 1 && query.shape.extended9.u1.result.fraction < 1.0f &&
            query.shape.extended9.u1.result.fraction >= 0.0f) ||
           query.shape.extended9.u1.result.flags.result == 2;
}

void barelyUsed(VFContactGame *game) {
    VFCLTaskData *const context = ((VFCLTaskData *)(game->collisionData));
    int32_t index;
    for (index = 0; index < 6; index++) {
        const Vector2 *delta;
        MotionNodeRuntime *node;
        if (!game->characters[index])
            continue;
        delta = &(context->contactDisplacement[index]);
        if ((delta->x < 0.0f ? -delta->x : delta->x) < 1.1920929e-07f && (delta->y < 0.0f ? -delta->y : delta->y) < 1.1920929e-07f)
            continue;
        node = ((MotionNodeRuntime *)(((VFContactMotion *)(game->actors[index]->motion))->previousNodes));
        if (!node)
            return;
        while (((int8_t)(node->nodeId)) != -1) {
            node->transform->rows[3].x += delta->x;
            node->transform->rows[3].z += delta->y;
            ++node;
        }
    }
}

void vfclMoveEntityWithContactHistory(VFContactActor *actor, float x, float z) {
    if ((x < 0.0f ? -x : x) < 1.1920929e-07f && (z < 0.0f ? -z : z) < 1.1920929e-07f)
        return;
    {
    VFContactMotion *const motion = ((VFContactMotion *)(actor->motion));
    motion->rootWorldPosition.x += x;
    motion->rootWorldPosition.z += z;
    actor->FMWP_U2 contactCurrentPosition.x += x;
    actor->FMWP_U2 contactCurrentPosition.z += z;
    actor->position.x += x;
    actor->position.z += z;
    {
        Vector3 position;
        CHAR_GetPosition(actor->character, &position);
        position.x += x;
        position.z += z;
        CHAR_SetWorldPosition(actor->character, &position);
    }
    {
    Vector2 *displacement = &(((VFCLTaskData *)(actor->game->collisionData))->contactDisplacement[actor->slotIndex]);
    displacement->x += x;
    displacement->y += z;
    vfclApplyDeltaToContactHistory(&((*actor)), x, z);
}
}
}

void vfSetNearbyFighterXZ(VFEnemySlot *fighter, float x, float z) {
    VFContactMotion *motion;
    if (((double)(SHEN_FABS(x))) < 0.00001)
        x = 0.0f;
    if (((double)(SHEN_FABS(z))) < 0.00001)
        z = 0.0f;
    fighter->position.x += x;
    fighter->position.z += z;
    motion = ((VFContactMotion *)(fighter->motion));
    if (motion) {
        motion->rootWorldPosition.x += x;
        motion->rootWorldPosition.z += z;
    }
    if (fighter->character) {
        CHAR_SetWorldPosition(fighter->character, &fighter->position);
    }
}

VFContactGame *vfclResolvePairedContactDrift(VFContactGame *game) {
    VFCLTaskData *const context = ((VFCLTaskData *)(game->collisionData));
    int32_t index;
    for (index = 0; index < kBattleSlots; ++index) {
        VFContactActor *actor;
        VFContactActor *source;
        const Vector2 *actorDelta;
        const Vector2 *sourceDelta;
        if (!game->characters[index])
            continue;
        actor = game->actors[index];
        if (!(actor->hitStateFlags2 & 0x00080000U) || (actor->motionFlags & 0x80U) || !actor->FMWP_U hitSourceActor ||
            !(actor->FMWP_U hitSourceActor->hitStateFlags2 & 0x00040000U))
            continue;
        source = actor->FMWP_U hitSourceActor;
        sourceDelta = &context->contactDisplacement[(int8_t)(source->slotIndex)];
        actorDelta = &context->contactDisplacement[index];
        if (context->ringContactFlags[index] && context->ringContactFlags[(int8_t)(source->slotIndex)] && !actor->collisionHitFlags && !(actor->stateFlags & 0x20U) &&
            !source->collisionHitFlags && !(source->stateFlags & 0x20U)) {
            if ((actorDelta->x < 0.0f ? -actorDelta->x : actorDelta->x) < 1.1920929e-07f && (actorDelta->y < 0.0f ? -actorDelta->y : actorDelta->y) < 1.1920929e-07f && (sourceDelta->x < 0.0f ? -sourceDelta->x : sourceDelta->x) < 1.1920929e-07f &&
                (sourceDelta->y < 0.0f ? -sourceDelta->y : sourceDelta->y) < 1.1920929e-07f)
                continue;
            if (actorDelta->x * actorDelta->x + actorDelta->y * actorDelta->y <= sourceDelta->x * sourceDelta->x + sourceDelta->y * sourceDelta->y) {
                vfclMoveEntityWithContactHistory(actor, sourceDelta->x - actorDelta->x, sourceDelta->y - actorDelta->y);
                actor->stateFlags |= 0x40U;
            } else {
                vfclMoveEntityWithContactHistory(source, actorDelta->x - sourceDelta->x, actorDelta->y - sourceDelta->y);
                source->stateFlags |= 0x40U;
            }
        } else if (!actor->collisionHitFlags && !context->ringContactFlags[index] && !(actor->stateFlags & 0x20U)) {
            vfclMoveEntityWithContactHistory(actor, sourceDelta->x - actorDelta->x, sourceDelta->y - actorDelta->y);
            actor->stateFlags |= 0x40U;
        } else if (!source->collisionHitFlags && !context->ringContactFlags[(int8_t)(source->slotIndex)] && !(source->stateFlags & 0x20U)) {
            vfclMoveEntityWithContactHistory(source, actorDelta->x - sourceDelta->x, actorDelta->y - sourceDelta->y);
            source->stateFlags |= 0x40U;
        }
    }
    return game;
}

void vfResolveTerrainColi(VFCLTaskData *context) {
    VFContactGame *const game = context->owner;
    int32_t contactOffset;
    uint32_t mask;
    int32_t index;
    uint32_t best;
    float bestLength;
    uint32_t found;
    float bestX;
    float bestZ;
    CollisionQuery swept;
    Vector3 move;
    Vector3 rotated;
    VFContactActor *actor;
    float wallCosine;
    uint8_t volume;
    const float epsilon = 1.1920929e-07f;
    move.y = 0.0f;
    for (index = 0; index < 6; ++index) {
        if (!game->characters[index])
            continue;
        if (!game->actors[index])
            continue;
        if (game->actors[index]->fightStyleIndex == 21)
            continue;
        actor = game->actors[index];
        if (!(actor->stateFlags & 0x40U))
            continue;
        actor->stateFlags &= ~0x40U;
        found = 0;
        best = 0;
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
        bestLength = 0.0f;
        swept.mode = 10;
        contactOffset = (int8_t)(index * sizeof(Vector3));
        for (volume = 0; volume < 1; ++volume) {
            const Vector3 *const position = (const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset + (int8_t)(volume * sizeof(Vector3)));
            const Vector3 *const previous = (const Vector3 *)((const SHEN_BYTE *)context->currentContact + contactOffset + (int8_t)(volume * sizeof(Vector3)));
            float length;
            if ((position->x - previous->x < 0.0f ? previous->x - position->x : position->x - previous->x) < epsilon &&
                (position->z - previous->z < 0.0f ? -position->z + previous->z : position->z - previous->z) < epsilon)
                continue;
            mask = ((const VFContactVolumeRecord *)((const SHEN_BYTE *)&kVFRootContactVolume + (int8_t)(volume * sizeof(VFContactVolumeRecord))))->mask;
            swept.shape.extended10.u.type = 10;
            swept.shape.extended10.u1.result.fraction = 1e+37f;
            swept.shape.extended10.u1.result.flags.result = 0;
            swept.shape.extended10.u1.result.flags.hitRecordRequested = 1;
            swept.shape.extended10.direction.x = position->x - previous->x;
            swept.shape.extended10.direction.y = position->z - previous->z;
            swept.shape.extended10.position.x = previous->x;
            swept.shape.extended10.position.y = previous->z;
            swept.shape.extended10.width = ((const VFContactVolumeRecord *)((const SHEN_BYTE *)&kVFRootContactVolume + (int8_t)(volume * sizeof(VFContactVolumeRecord))))->radius;
            swept.shape.extended10.u1.result.flags.alternate = 0;
            COLS_QuerySweptMap(&swept, MAPCTRL_GetCollisionMask());
            if (swept.shape.extended10.u1.result.flags.result == 1) {
                float remaining;
                if (!(1.0f > swept.shape.extended10.u1.result.fraction))
                    continue;
                if (0.0f > swept.shape.extended10.u1.result.fraction)
                    continue;
                actor->collisionHitFlags |= mask;
                remaining = 1.0f - swept.shape.extended10.u1.result.fraction;
                move.x = previous->x - position->x;
                move.z = previous->z - position->z;
                move.x *= remaining;
                move.z *= remaining;
                actor->field9ae = ((uint16_t)(swept.shape.extended10.u1.result.hitRecord));
                actor->stateFlags |= 1U;
            } else if (swept.shape.extended10.u1.result.flags.result == 2) {
                context->terrainOverlapFlags[index] |= mask;
                actor->collisionHitFlags |= mask;
                move.x = previous->x - position->x;
                move.z = previous->z - position->z;
                actor->field9ae = 0;
                actor->stateFlags |= 1U;
            } else {
                continue;
            }
            if (SHEN_FABS(move.x) < 1e-05f)
                move.x = 0.0f;
            if (SHEN_FABS(move.z) < 1e-05f)
                move.z = 0.0f;
            length = move.x * move.x + move.z * move.z;
            if (length > bestLength) {
                bestLength = length;
                bestX = move.x;
                bestZ = move.z;
                found = 1;
                best = volume;
            }
        }
        if (!found)
            continue;
        actor->moveFlags |= 0x8000U;
        wallCosine = CalculateFixedCosine((int16_t)(actor->field9ae));
        move.x = bestX * wallCosine;
        move.z = bestZ * wallCosine;
        if ((move.x < 0.0f ? -move.x : move.x) < epsilon && (move.z < 0.0f ? -move.z : move.z) < epsilon)
            continue;
        vfRotateRootTranslation(-((int16_t)(actor->field9ae)), &move, &rotated);
        move.x = rotated.x;
        move.z = rotated.z;
        njUnitVector(&move);
        rotated.x += move.x * 0.01f;
        rotated.z += move.z * 0.01f;
        {
            const Vector3 *const position = (const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset + (int8_t)(best * sizeof(Vector3)));
            swept.mode = CQ_Circle;
            swept.shape.circle.center.x = position->x + rotated.x;
            swept.shape.circle.center.y = position->z + rotated.z;
            swept.shape.circle.radius = ((const VFContactVolumeRecord *)((const SHEN_BYTE *)&kVFRootContactVolume + (int8_t)(best * sizeof(VFContactVolumeRecord))))->radius;
        }
        if (ExecuteMathFnWrapper(((const CollisionLineQuery *)(&swept)), MAPCTRL_GetCollisionMask())) {
            const VFEnemySlot *const slot = game->battleMeta.groups[index];
            if (slot->shouldSetPosition) {
                const Vector3 *const position = (const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset);
                rotated.x = slot->boundsEnd - position->x;
                rotated.z = slot->axisDirty - position->z;
            } else {
                rotated.x = 0.0f;
                rotated.z = 0.0f;
            }
            actor->terrainCollisionLatched = 1;
        } else if (context->ringContactFlags[index]) {
            actor->terrainCollisionLatched = 1;
        }
        if ((rotated.x < 0.0f ? -rotated.x : rotated.x) < epsilon && (rotated.z < 0.0f ? -rotated.z : rotated.z) < epsilon)
            continue;
        vfclMoveEntityWithContactHistory(actor, rotated.x, rotated.z);
    }
}

void vfclEnforceRingBoundary(VFCLTaskData *context) {
    const float epsilon = 1.1920929e-07f;
    VFContactGame *const game = context->owner;
    float centerX;
    float centerZ;
    uint8_t index;
    if (epsilon > game->ringBoundary[0])
        return;
    centerX = game->ringBoundary[1];
    centerZ = game->ringBoundary[2];
    for (index = 0; index < (sizeof(game->characters) / sizeof(game->characters[0])); ++index) {
        Vector3 direction;
        Vector3 scaled;
        uint8_t best;
        VFContactActor *actor;
        float bestReach;
        float bestDistance;
        int8_t contactOffset;
        uint8_t volume;
        if (!game->characters[index])
            continue;
        actor = game->actors[index];
        context->ringContactFlags[index] = bestReach = 0.0f;
        contactOffset = (int8_t)(index * sizeof(Vector3));
        for (volume = 0; volume < 1; ++volume) {
            const Vector3 *contact = (const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset + (int8_t)(volume * sizeof(Vector3)));
            const VFContactVolumeRecord *record = (const VFContactVolumeRecord *)((const SHEN_BYTE *)&kVFRootContactVolume + (int8_t)(volume * sizeof(VFContactVolumeRecord)));
            const float offsetZ = contact->z - centerZ;
            const float offsetX = contact->x - centerX;
            float distance = offsetX * offsetX + offsetZ * offsetZ;
            const float inner = game->ringBoundary[0] - record->radius;
            float reach;
            if (inner * inner > distance)
                continue;
            distance = SHEN_SQRT(distance);
            context->ringContactFlags[index] |= record->mask;
            reach = distance + record->radius;
            if (reach > bestReach) {
                bestReach = reach;
                best = volume;
                bestDistance = distance;
            }
        }
        if (epsilon > bestReach)
            continue;
        bestDistance = bestDistance - game->ringBoundary[0] + ((const VFContactVolumeRecord *)((const SHEN_BYTE *)&kVFRootContactVolume + (int8_t)(best * sizeof(VFContactVolumeRecord))))->radius + 0.01f;
        if (epsilon > bestDistance)
            continue;
        direction.x = centerX - ((const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset + (int8_t)(best * sizeof(Vector3))))->x;
        direction.z = centerZ - ((const Vector3 *)((const SHEN_BYTE *)context->previousContact + contactOffset + (int8_t)(best * sizeof(Vector3))))->z;
        direction.y = 0.0f;
        Vector3_ScaleToLength(&scaled, &direction, bestDistance);
        vfclMoveEntityWithContactHistory(actor, scaled.x, scaled.z);
        actor->stateFlags |= 1U;
    }
}

void vfclAdjustToGroundOrSlope(VFCLTaskData *context) {
    Vector3 probe;
    Vector3 direction;
    int32_t index;
    VFContactActor *actor;
    Vector3 *position;
    Vector3 *previous;
    float first;
    float second;
    float third;
    direction.y = 0.0f;
    index = 0;
    goto test;
top:
    if (!context->owner->characters[index])
        goto next;
    actor = context->owner->actors[index];
    position = &context->previousContact[index];
    previous = &context->currentContact[index];
    direction.x = position->x - previous->x;
    direction.z = position->z - previous->z;
    if ((direction.x < 0.0f ? -direction.x : direction.x) < 1.1920929e-07f && (direction.z < 0.0f ? -direction.z : direction.z) < 1.1920929e-07f)
        goto next;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(actor->character));
    probe.x = position->x;
    probe.y = position->y + 1.5f;
    probe.z = position->z;
    njUnitVector(&direction);
    direction.x *= 0.2f;
    direction.z *= 0.2f;
    probe.x += 3.0f * direction.x;
    probe.z += 3.0f * direction.z;
    first = shenCheckIntersectionWithOffset(actor->character, &probe) - actor->groundY;
    probe.x += direction.x;
    probe.y += first;
    probe.z += direction.z;
    second = shenCheckIntersectionWithOffset(actor->character, &probe) - actor->groundY;
    if (SHEN_FABS(first - second) <= 0.5f) {
        probe.x += direction.x;
        probe.y += second;
        probe.z += direction.z;
        third = shenCheckIntersectionWithOffset(actor->character, &probe) - actor->groundY;
        if (SHEN_FABS(second - third) <= 0.5f)
            goto next;
    }
    vfclMoveEntityWithContactHistory(actor, previous->x - position->x, previous->z - position->z);
    actor->stateFlags |= 1U;
next:
    ++index;
test:
    if (index < kBattleSlots)
        goto top;
}

#endif
#if !SHENMUE_IS_DC || SHENMUE_IS_S1 || SHENMUE_IS_DEMO
#if SHENMUE_IS_S1

void vfg_Callback_GameInfoEntry(TaskData *data) {
    uint8_t index;
    VFMAData *const game = ((VFMAData *)(data));
    for (index = 0; index < 6; ++index) {
        if (game->characters[index]) {
            vfUpdateHitFacingAndKnockback(game->actors[index]);
            vfUpdateContactSlotsAndGroundFlags(game->actors[index]);
        }
    }
    for (index = 0; index < 6; ++index) {
        if (game->characters[index])
            vfSelectDefaultReactionAndGuardAnims_FightingMotionWork(game->actors[index]);
    }
    HLib_TransferTaskData(game->gameInfoTask, game->task);
}

#endif

void vfUpdateContactAndDefaultReaction(VFContactActor *actor) {
    vfUpdateHitFacingAndKnockback(actor);
    vfUpdateContactSlotsAndGroundFlags(actor);
#if SHENMUE_IS_S1
    vfSelectDefaultReactionAndGuardAnims_FightingMotionWork(actor);
#else
    vfSelectDefaultReactionAndGuardAnims(actor);
#endif
}

#if !SHENMUE_IS_DEMO
#pragma inline(vfFaceAwayFromCenter)
static void vfFaceAwayFromCenter(VFContactActor *actor, const Vector3 *node0, const Vector3 *center) {
    const int16_t baseYaw = ((int16_t)(ArcTan2Fixed(node0->x - center->x, node0->z - center->z)));
    uint16_t yawOffset;
    actor->field3f8 = 2;
    yawOffset = 0.0f > actor->guardProbeWorldPosition.y ? 0x8000U : 0U;
    if (!(0.0f > actor->guardProbeWorldDirection.x * (center->x - node0->x) + actor->guardProbeWorldDirection.z * (center->z - node0->z)))
        yawOffset ^= 0x8000U;
    if ((actor->FMWP_U10 hitStateFlags2 & 0x14000U) != 0) {
        if ((yawOffset & 0x8000U) != 0)
            actor->FMWP_U10 hitStateFlags2 |= 0x800U;
        else
            actor->FMWP_U10 hitStateFlags2 &= ~0x800U;
    }
    actor->facingYaw = ((uint16_t)(baseYaw + yawOffset));
}

void vfUpdateHitFacingAndKnockback(VFContactActor *actor) {
    Character *character = actor->character;
    const VFContactMotion *motion = ((const VFContactMotion *)(actor->motion));
    VFContactGame *game = actor->game;
    uint32_t counterReactionFlags;
    uint8_t battleType;
    uint32_t hitStateFlags2;
    uint16_t facingAngle;
    actor->previousContactPosition.x = actor->FMWP_U2 contactCurrentPosition.x;
    actor->previousContactPosition.y = actor->FMWP_U2 contactCurrentPosition.y;
    actor->previousContactPosition.z = actor->FMWP_U2 contactCurrentPosition.z;
    MOTN_GetNodePosition(0, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->FMWP_U2 contactCurrentPosition);
    MOTN_GetNodePosition(2, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->lowerSpinePosition);
    MOTN_GetNodePosition(47, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->headAttachmentPosition);
    MOTN_GetNodePosition(18, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->rightFootEndPosition);
    MOTN_GetNodePosition(12, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->leftFootEndPosition);
    MOTN_GetNodePosition(34, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->FMWP_U3 rightWristPosition);
    MOTN_GetNodePosition(27, ((MotionNodeRuntime *)(motion->previousNodes)), &actor->FMWP_U4 leftWristPosition);
    actor->headGroundDelta = (actor->headAttachmentPosition.y - actor->groundY) + -1.5f;
    if ((actor->FMWP_U10 hitStateFlags2 & 0x40U) != 0)
        actor->temporaryFacingAngle = ((uint16_t)(actor->facingAngle + actor->facingAngleStep));
    else
        actor->temporaryFacingAngle = actor->facingAngle;
    if (actor->reactionWindowPhase == 4) {
        actor->reactionWindowPhase = 0;
        if ((actor->FMWP_U10 hitStateFlags2 & 0x8000U) != 0) {
            actor->FMWP_U10 hitStateFlags2 &= ~0x8000U;
            game->hitStopFrames = ((uint8_t)(actor->animationScale * 6.0f));
        }
    }
    actor->FMW_U7 field438 = actor->FMWP_U18 field436;
    hitStateFlags2 = actor->FMWP_U10 hitStateFlags2;
    facingAngle = actor->facingAngle;
    if ((hitStateFlags2 & 0x14000U) == 0 && (hitStateFlags2 & 0x40U) == 0) {
        actor->facingYaw = facingAngle;
    } else {
        Vector3 node34;
        Vector3 node27;
        Vector3 node0;
        float boneThreshold;
        Matrix4x4_Push(nullptr);
        BuildFightNodeTransform(character, 2, &actor->lowerSpineTransform);
        vfClearMatrixTranslation(&actor->lowerSpineTransform);
        LoadMatrix(&actor->lowerSpineTransform);
        TransformFightPoint(kVFGuardProbeLocalVectors, &(actor->guardProbeWorldPosition));
        BuildFightNodeTransform(character, 27, &actor->leftWristTransform);
        vfClearMatrixTranslation(&actor->leftWristTransform);
        LoadMatrix(&actor->leftWristTransform);
        actor->angles[0] = ((int16_t)(ConvertFightNodeAngle(kVFWristAngleLocalVectors)));
        BuildFightNodeTransform(character, 34, &actor->rightWristTransform);
        vfClearMatrixTranslation(&actor->rightWristTransform);
        LoadMatrix(&actor->rightWristTransform);
        actor->angles[1] = ((int16_t)(ConvertFightNodeAngle(kVFWristAngleLocalVectors)));
        Matrix4x4_Pop(1);
        boneThreshold = 0.4f;
        if ((actor->FMWP_U10 hitStateFlags2 & 0x14000U) != 0) {
            const float tmpY = (actor->hitFlags & 0x800U) != 0 ? boneThreshold : -0.4f;
            if (actor->guardProbeWorldPosition.y > tmpY)
                actor->FMWP_U10 hitStateFlags2 &= ~0x800U;
            else
                actor->FMWP_U10 hitStateFlags2 |= 0x800U;
        }
        MOTM_GetParentNodePosition(character, 34, &node34);
        MOTM_GetParentNodePosition(character, 27, &node27);
        MOTM_GetParentNodePosition(character, 0, &node0);
        actor->field3ec = SHEN_SQRT(SHEN_FMA(node27.x - node34.x, node27.x - node34.x, (node27.z - node34.z) * (node27.z - node34.z)));
        actor->pendingAnimationId = 0;
        if (SHEN_FABS(node27.y - node0.y) <= boneThreshold)
            actor->pendingAnimationId |= 1U;
        if (SHEN_FABS(node34.y - node0.y) <= boneThreshold)
            actor->pendingAnimationId |= 2U;
        actor->field3f0 = SHEN_FABS(node27.y - node34.y);
        if (actor->pendingAnimationId != 0 && (actor->pendingAnimationId >= 3 || (actor->FMWP_U10 hitStateFlags2 & 0x14000U) != 0)) {
            if (actor->pendingAnimationId >= 3) {
                node34.x = (node34.x + node27.x) / 2.0f;
                node34.z = (node34.z + node27.z) / 2.0f;
            } else if (actor->pendingAnimationId == 1) {
                node34.x = node27.x;
                node34.z = node27.z;
            }
            vfFaceAwayFromCenter(actor, &node0, &node34);
        } else if (boneThreshold > actor->field3f0 || !(actor->field3ec > boneThreshold)) {
            node34.x = (node34.x + node27.x) / 2.0f;
            node34.z = (node34.z + node27.z) / 2.0f;
            vfFaceAwayFromCenter(actor, &node0, &node34);
        } else {
            float dx;
            float dz;
            actor->field3f8 = 0;
            if (node27.y > node34.y) {
                dz = node34.z - node27.z;
                dx = node34.x - node27.x;
            } else {
                dz = node27.z - node34.z;
                dx = node27.x - node34.x;
            }
            actor->facingYaw = ((uint16_t)(ArcTan2Fixed(dx, dz)));
        }
    }
    if ((actor->FMWP_U10 hitStateFlags2 & 0x200000U) != 0) {
        if ((actor->moveFlags & 0x40U) != 0)
            actor->moveFlags &= ~kRunOrDashMode;
        else
            actor->moveFlags |= kRunOrDashMode;
    } else if ((actor->moveFlags & 0x40U) != 0) {
        actor->moveFlags |= kRunOrDashMode;
    } else {
        actor->moveFlags &= ~kRunOrDashMode;
    }
    actor->field3f4 = vfFindLowestContactProbeY(actor);
    battleType = game->battleType;
    if (battleType == 5)
        battleType = 1;
    if (battleType != 1 || actor->slotIndex == ((uint8_t)(game->playerSlot))) {
        const int16_t facing = ((int16_t)(actor->temporaryFacingAngle));
        actor->rightClearance = vfQueryMoveClearance(actor, ((int16_t)(facing + 12288)), 5.0f);
        actor->leftClearance = vfQueryMoveClearance(actor, ((int16_t)(facing - 12288)), 5.0f);
        actor->forwardClearance = vfQueryMoveClearance(actor, facing, 10.0f);
        actor->airAngle = ((int16_t)(g_vfAirborneAngle));
        actor->backwardClearance = vfQueryMoveClearance(actor, ((int16_t)(facing + 32768)), 10.0f);
        actor->airTiltAngle = ((uint16_t)(g_vfAirborneAngle));
    }
    if (((((uint32_t)(VFReactionCameraYaw())) + ((uint32_t)(((int16_t)(actor->temporaryFacingAngle))))) & 0x8000U) != 0)
        actor->moveFlags &= ~0x2U;
    else
        actor->moveFlags |= 0x2U;
    counterReactionFlags = 0;
    if ((actor->FMWP_U10 hitStateFlags2 & 0x100U) != 0) {
        switch (actor->guardState) {
        case 0:
            counterReactionFlags = 4U;
            SHEN_ATTR(fallthrough);
        case 1:
        case 3:
        case 4:
            if ((actor->hitParameter & 0x200U) == 0)
                counterReactionFlags |= 1U;
            break;
        case 2:
        case 5:
        case 6:
            counterReactionFlags = (actor->hitParameter & 0x200U) != 0 ? 8U : 10U;
            break;
        }
        if (counterReactionFlags == 0)
            counterReactionFlags |= 0x8000U;
    }
    actor->counterReactionFlags = counterReactionFlags;
    if ((game->VFMADP_U gameFlags & 0x20U) == 0) {
        if ((actor->FMWP_U10 hitStateFlags2 & 0x20000000U) != 0 && (actor->FMWP_U10 hitStateFlags2 & 0x800U) != 0)
            actor->hitStateHoldTimer = 30;
        else if (actor->hitStateHoldTimer > 0)
            --actor->hitStateHoldTimer;
        if ((actor->FMWP_U10 hitStateFlags2 & 0x8U) == 0) {
            if (actor->reactionMotionRestartMode >= 0 || actor->currentAnimationEndFrame > ((uint16_t)(actor->reactionAnimationEndFrame / 2)))
                actor->moveFlags &= ~0x100U;
            else
                actor->moveFlags |= 0x100U;
        } else if (actor->reactionMotionRestartMode >= 0 && actor->currentAnimationEndFrame <= ((uint16_t)(actor->reactionAnimationEndFrame / 2))) {
            actor->moveFlags &= ~0x100U;
        } else {
            actor->moveFlags |= 0x100U;
        }
        actor->knockbackFramesRemaining = ((uint16_t)(vfPredictKnockbackFramesToZ(actor, actor->predictedGroundLanding + actor->knockbackReactionTime)));
        actor->FMWP_U6 previousFacingAngle = actor->facingAngle;
        actor->field39c = ((int32_t)(actor->FMWP_U10 hitStateFlags2));
    }
}
#else
void vfUpdateHitFacingAndKnockback(VFContactActor *actor) {
    VFContactGame *const game = actor->game;
    const VFContactMotion *motion;
    Vector3 node = SHEN_ZERO;
    uint32_t initialHitStateFlags2;
    uint32_t counterReactionFlags;
    uint32_t hitStateFlags2;
    uint32_t moveFlags;
    float minimumProbeY;
    size_t probeIndex;
    uint32_t accumulatedYaw;
    uint32_t currentHitStateFlags2;
    const float boneThreshold = 0.39999998f;
    enum {
        kFacingStepOnTransition = 0x40U,
        kSpecialGuardOrParry = 0x4000U,
        kSpecialThrowState = 0x8000U,
        kGuardState = 0x10000U,
        kAirborneFlag = 0x800U,
        kUnknown0x200000 = 0x200000U,
        kMirrorReactionAngle = 0x40U,
        kUnknown2Flag = 0x2U,
        kAttackActive = 0x100U,
        kHitTimeout = 0x2U,
        kUnknown8 = 0x8U
    };

    actor->previousContactPosition = actor->FMWP_U2 contactCurrentPosition;

    motion = ((const VFContactMotion *)(actor->motion));
    if (vfReadPreviousNodePosition(motion, 0, &node))
        actor->FMWP_U2 contactCurrentPosition = node;
    if (vfReadPreviousNodePosition(motion, 2, &node))
        actor->lowerSpinePosition = node;
    if (vfReadPreviousNodePosition(motion, 47, &node))
        actor->headAttachmentPosition = node;
    if (vfReadPreviousNodePosition(motion, 18, &node))
        actor->rightFootEndPosition = node;
    if (vfReadPreviousNodePosition(motion, 12, &node))
        actor->leftFootEndPosition = node;
    if (vfReadPreviousNodePosition(motion, 34, &node))
        actor->FMWP_U3 rightWristPosition = node;
    if (vfReadPreviousNodePosition(motion, 27, &node))
        actor->FMWP_U4 leftWristPosition = node;
    actor->u19.u.previousContactProfileState = actor->u18.field436;
    actor->u25.headGroundDelta = (actor->headAttachmentPosition.y - actor->groundY) + -1.5f;

    initialHitStateFlags2 = actor->FMWP_U10 hitStateFlags2;
    *vfContactMoveAngle(actor) =
        ((uint16_t)((initialHitStateFlags2 & kFacingStepOnTransition) != 0 ? actor->facingAngle + actor->facingAngleStep : actor->facingAngle));
    if (actor->reactionWindowPhase == 4) {
        actor->reactionWindowPhase = 0;
        if ((initialHitStateFlags2 & kSpecialThrowState) != 0) {
            actor->FMWP_U10 hitStateFlags2 = initialHitStateFlags2 & ~kSpecialThrowState;
            game->hitStopFrames = ((uint8_t)(actor->animationScale * 6.0f));
        }
    }

    counterReactionFlags = 0;
    actor->FMW_U7 field438 = actor->FMWP_U18 field436;
    hitStateFlags2 = actor->FMWP_U10 hitStateFlags2;
    if ((hitStateFlags2 & (kSpecialGuardOrParry | kGuardState | kFacingStepOnTransition)) == 0) {
        *vfContactFacingAngle(actor) = actor->facingAngle;
    } else {
        Matrix4x4_Push(nullptr);
        BuildFightNodeTransform(actor->character, 2, &actor->lowerSpineTransform);
        actor->lowerSpineTransform.rows[3].x = 0.0f;
        actor->lowerSpineTransform.rows[3].y = 0.0f;
        actor->lowerSpineTransform.rows[3].z = 0.0f;
        LoadMatrix(&actor->lowerSpineTransform);
        TransformFightPoint(kVFGuardProbeLocalVectors, &(actor->guardProbeWorldPosition));
        BuildFightNodeTransform(actor->character, 27, &actor->leftWristTransform);
        actor->leftWristTransform.rows[3].x = 0.0f;
        actor->leftWristTransform.rows[3].y = 0.0f;
        actor->leftWristTransform.rows[3].z = 0.0f;
        LoadMatrix(&actor->leftWristTransform);
        actor->angles[0] = ((int16_t)(ConvertFightNodeAngle(kVFWristAngleLocalVectors)));
        BuildFightNodeTransform(actor->character, 34, &actor->rightWristTransform);
        actor->rightWristTransform.rows[3].x = 0.0f;
        actor->rightWristTransform.rows[3].y = 0.0f;
        actor->rightWristTransform.rows[3].z = 0.0f;
        LoadMatrix(&actor->rightWristTransform);
        actor->angles[1] = ((int16_t)(ConvertFightNodeAngle(kVFWristAngleLocalVectors)));
        Matrix4x4_Pop(1);

        if ((actor->FMWP_U10 hitStateFlags2 & (kSpecialGuardOrParry | kGuardState)) != 0) {
            const float tmpY = (actor->hitStateFlags & 0x800U) != 0 ? boneThreshold : -boneThreshold;
            actor->FMWP_U10 hitStateFlags2 =
                tmpY < actor->guardProbeWorldPosition.y ? actor->FMWP_U10 hitStateFlags2 & ~kAirborneFlag : actor->FMWP_U10 hitStateFlags2 | kAirborneFlag;
        }
    }

    if ((hitStateFlags2 & (kSpecialGuardOrParry | kGuardState | kFacingStepOnTransition)) != 0) {
        Vector3 node34, node27, node0;
        float z;
        float x;
        float deltaZ;
        float deltaX;
        float dz;
        float dx;
        float distance;
        float y;
        float verticalDelta;
        float wristHeightDelta;
        enum { bothContacts = 3 };
        MOTM_GetWorldNodePosition(actor->character, 34, &node34);
        MOTM_GetWorldNodePosition(actor->character, 27, &node27);
        MOTM_GetWorldNodePosition(actor->character, 0, &node0);

        z = node27.z;
        x = node27.x;
        deltaZ = node34.z;
        deltaX = node34.x;
        dz = node27.z - node34.z;
        dx = node27.x - node34.x;
        distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
        y = node27.y;
        verticalDelta = node27.y - node0.y;
        actor->field3ec = distance;
        actor->pendingAnimationId = SHEN_FABS(verticalDelta) <= boneThreshold ? 1U : 0U;
        if (SHEN_FABS(node34.y - node0.y) <= boneThreshold)
            actor->pendingAnimationId |= 2U;
        wristHeightDelta = SHEN_FABS(y - node34.y);
        actor->field3f0 = wristHeightDelta;

        if (actor->pendingAnimationId &&
            (actor->pendingAnimationId >= bothContacts || (actor->FMWP_U10 hitStateFlags2 & (kSpecialGuardOrParry | kGuardState)) != 0)) {
            if (actor->pendingAnimationId >= bothContacts) {
                vfApplyYawFromCenter(actor, &node0, (deltaX + x) * 0.5f, (deltaZ + z) * 0.5f, kSpecialGuardOrParry | kGuardState, kAirborneFlag);
            } else {
                if (actor->pendingAnimationId != 1)
                    vfApplyYawFromCenter(actor, &node0, deltaX, deltaZ, kSpecialGuardOrParry | kGuardState, kAirborneFlag);
                else
                    vfApplyYawFromCenter(actor, &node0, x, z, kSpecialGuardOrParry | kGuardState, kAirborneFlag);
            }
        } else if (wristHeightDelta < boneThreshold || distance <= boneThreshold) {
            vfApplyYawFromCenter(actor, &node0, (deltaX + x) * 0.5f, (deltaZ + z) * 0.5f, kSpecialGuardOrParry | kGuardState, kAirborneFlag);
        } else {
            actor->field3f8 = 0;
            *vfContactFacingAngle(actor) = ((uint16_t)(FightFixedAtan2(y <= node34.y ? dx : deltaX - x, y <= node34.y ? dz : deltaZ - z)));
        }
    }

    moveFlags = actor->moveFlags;
    if ((actor->FMWP_U10 hitStateFlags2 & kUnknown0x200000) == 0) {
        moveFlags = (moveFlags & kMirrorReactionAngle) != 0 ? moveFlags | kRunOrDashMode : moveFlags & ~kRunOrDashMode;
    } else {
        moveFlags = (moveFlags & kMirrorReactionAngle) != 0 ? moveFlags & ~kRunOrDashMode : moveFlags | kRunOrDashMode;
    }
    actor->moveFlags = moveFlags;

    minimumProbeY = 32000.0f;
    for (probeIndex = 0; probeIndex < sizeof(actor->contactProbePositions) / sizeof(actor->contactProbePositions[0]); ++probeIndex) {
        const Vector3 *probe = &actor->contactProbePositions[probeIndex];
        if (minimumProbeY > probe->y)
            minimumProbeY = probe->y;
    }
    actor->field3f4 = minimumProbeY;
    if (game->battleType != 1 || actor->slotIndex == ((uint8_t)(game->playerSlot))) {
        const int16_t facing = ((int16_t)(*vfContactMoveAngle(actor)));
        float forward;
        float backward;
        actor->rightClearance = vfQueryMoveClearance(actor, ((int16_t)(facing + 12288)), 5.0f);
        actor->leftClearance = vfQueryMoveClearance(actor, ((int16_t)(facing - 12288)), 5.0f);
        forward = vfQueryMoveClearance(actor, facing, 10.0f);
        actor->airAngle = ((int16_t)(g_vfAirborneAngle));
        actor->forwardClearance = forward;
        backward = vfQueryMoveClearance(actor, ((int16_t)(facing + 32768)), 10.0f);
        actor->airTiltAngle = ((uint16_t)(g_vfAirborneAngle));
        actor->backwardClearance = backward;
    }

    accumulatedYaw = ((uint32_t)(ReturnCurrentFixed16Angle()));
    if (((((uint32_t)(accumulatedYaw)) + ((uint32_t)(((int16_t)(*vfContactMoveAngle(actor)))))) & 0x8000U) != 0) {
        actor->moveFlags &= ~kUnknown2Flag;
    } else {
        actor->moveFlags |= kUnknown2Flag;
    }

    currentHitStateFlags2 = actor->FMWP_U10 hitStateFlags2;
    if ((currentHitStateFlags2 & kAttackActive) != 0) {
        switch (actor->guardState) {
        case 0:
            counterReactionFlags = 4U;
            SHEN_ATTR(fallthrough);
        case 1:
        case 3:
        case 4:
            counterReactionFlags |= 1U;
            if ((actor->hitParameter & 0x200U) != 0)
                counterReactionFlags &= ~1U;
            if (counterReactionFlags == 0)
                counterReactionFlags = kSpecialThrowState;
            break;
        case 2:
        case 5:
        case 6:
            counterReactionFlags = kUnknown8;
            if ((actor->hitParameter & 0x200U) == 0)
                counterReactionFlags |= kHitTimeout;
            break;
        default:
            counterReactionFlags = kSpecialThrowState;
            break;
        }
    }
    actor->counterReactionFlags = counterReactionFlags;

    if ((game->VFMADP_U gameFlags & 0x20U) == 0) {
        if ((currentHitStateFlags2 & 0x20000800U) == 0x20000800U) {
            actor->hitStateHoldTimer = 30;
        } else if (actor->hitStateHoldTimer != 0) {
            --actor->hitStateHoldTimer;
        }
        if ((currentHitStateFlags2 & kUnknown8) != 0) {
            if (actor->reactionMotionRestartMode >= 0 && actor->currentAnimationEndFrame <= ((uint16_t)(actor->reactionAnimationEndFrame >> 1))) {
                actor->moveFlags &= ~0x100U;
            } else {
                actor->moveFlags |= 0x100U;
            }
        } else if (actor->reactionMotionRestartMode >= 0 || actor->currentAnimationEndFrame > ((uint16_t)(actor->reactionAnimationEndFrame >> 1))) {
            actor->moveFlags &= ~0x100U;
        } else {
            actor->moveFlags |= 0x100U;
        }
        actor->knockbackFramesRemaining = ((uint16_t)(vfFramesUntilKnockbackHeight(actor, actor->predictedGroundLanding + actor->knockbackReactionTime)));
        actor->FMWP_U6 previousFacingAngle = actor->facingAngle;
        actor->u11.previousHitStateFlags2 = actor->u10.hitStateFlags2;
    }
}
#endif

#if SHENMUE_IS_S1
static int vfContactAngleInFront(int16_t angle) {
    return angle >= -0x1ffe && angle <= 0x1ffe;
}

uint32_t vfUpdateContactSlotsAndGroundFlags(VFContactActor *self) {
    const int8_t targetSlot = self->targetSlotIndex;
    VFContactGame *const game = self->game;
    const uint8_t team = game->VFMAD_U1 slotTeamId[self->slotIndex];
    const int8_t pairingSlot = self->FMWP_U30 pairedFighterId;
    Vector3 position;
    Vector3 delta;
    VFContactActor *target;
    VFContactActor *pair;
    const VFContactActor *actor;
    uint32_t selfHitState2;
    uint32_t targetHitState2;
    uint32_t pairHitState2;
    uint32_t decisionMask;
    uint32_t groundFlags;
    uint8_t closeEnemy;
    uint8_t nearEnemy;
    uint8_t index;
    float distance;
    float targetDistance;
    float pairDistance;
    int32_t selfAngle;
    int32_t pairAngle;
    int16_t frontAngle;
    int16_t reversedPair;
    int32_t pairGuarded;
    int32_t contactAllowed;
    int32_t active;
    uint32_t contactActionMask;
    uint32_t runFlags;
    uint32_t mirrorDifference;
    if (targetSlot == -1)
        return 0xffffffffU;
    if (pairingSlot == -1)
        return 0xffffffffU;
    target = game->actors[targetSlot];
    pair = game->actors[pairingSlot];
    selfHitState2 = self->FMWP_U10 hitStateFlags2;
    targetHitState2 = target->FMWP_U10 hitStateFlags2;
    pairHitState2 = pair->FMWP_U10 hitStateFlags2;
    position.x = self->FMWP_U2 contactCurrentPosition.x;
    position.z = self->FMWP_U2 contactCurrentPosition.z;
    decisionMask = 0;
    groundFlags = 0;
    nearEnemy = closeEnemy = game->state != VFS_InBattle;
    for (index = 0; index < kBattleSlots; ++index) {
        if (!game->characters[index]) {
            self->FMW_U6 contactPoints[index] = 0.0f;
        } else {
            actor = game->actors[index];
            distance = SHEN_SQRT((position.z - actor->FMWP_U2 contactCurrentPosition.z) * (position.z - actor->FMWP_U2 contactCurrentPosition.z) +
                (position.x - actor->FMWP_U2 contactCurrentPosition.x) * (position.x - actor->FMWP_U2 contactCurrentPosition.x));
            self->FMW_U6 contactPoints[index] = distance;
            if (game->VFMAD_U1 slotTeamId[index] == team) {
                if (index == 0 && self->fightStyleIndex == 0x1dU && distance > 10.0f) {
                    (void)vfmaAssignVoiceReactForFrame(self->game, 19);
                    (void)vfmaAssignVoiceReactForFrame(self->game, 20);
                }
            } else {
                if (distance < 10.0f)
                    nearEnemy = 1;
                if (distance < 7.0f)
                    closeEnemy = 1;
            }
        }
    }
    if (closeEnemy == 1)
        groundFlags = 4;
    targetDistance = self->FMW_U6 contactPoints[targetSlot];
    pairDistance = self->FMW_U6 contactPoints[pairingSlot];
    if (game->reactionTypeIndex == 1 && self->fightStyleIndex == 0 && !nearEnemy) {
    }
    for (index = 0; index < kBattleSlots; ++index) {
        if (!game->characters[index]) {
            self->contactAngles[index] = 0;
        } else {
            actor = game->actors[index];
            self->contactAngles[index] = ArcTan2Fixed(position.x - actor->FMWP_U2 contactCurrentPosition.x, position.z - actor->FMWP_U2 contactCurrentPosition.z);
        }
    }
    selfAngle = ((int16_t)(self->temporaryFacingAngle)) - ((int16_t)(self->contactAngles[pairingSlot]));
    pairAngle = ((int16_t)(pair->temporaryFacingAngle)) - ((int16_t)(self->contactAngles[pairingSlot]));
    if ((pair->hitFlags & 0x100000U) && (pair->motionFlags & 0x100000U))
        pairAngle ^= 0x8000;
    delta.x = self->moveDelta.x - target->moveDelta.x;
    delta.z = self->moveDelta.z - target->moveDelta.z;
    vfRotateRootTranslation(-((int16_t)(target->facingAngle)), &delta, &self->relativeMoveDelta);
    if ((((int16_t)(self->contactAngles[targetSlot])) - ((int16_t)(self->temporaryFacingAngle)) + 0x4000) & 0x8000)
        groundFlags |= 1;
    if (!((((int16_t)(self->contactAngles[targetSlot])) - ((int16_t)(target->temporaryFacingAngle)) + 0x4000) & 0x8000))
        groundFlags |= 2;
    frontAngle = selfAngle;
    reversedPair = pairAngle ^ 0x8000;
    if ((self->moveFlags & 0x40000000U) && !(selfHitState2 & 0x10U) && !(targetHitState2 & 0xc8110U) && (targetHitState2 & 0x10000U) &&
        !(target->moveFlags & 0x20U) && frontAngle >= -0x1ffe && frontAngle <= 0x1ffe && reversedPair >= -0x1ffe && reversedPair <= 0x1ffe &&
        pairDistance <= 3.0f && (pair->hitReactionAnimSelectFlags & 1))
        decisionMask = 0x40;
    if (!(pair->FMWP_U10 hitStateFlags2 & 0x4000U) || (pair->motionFlags & 0x100000U))
        pairGuarded = 1;
    else
        pairGuarded = 0;
    if ((self->moveFlags & 0x40000000U) && !(selfHitState2 & 0xdc100U) && !(self->motionFlags & 0x800000U) && !(pairHitState2 & 0xd8110U) &&
        !(pair->motionFlags & 0x800000U) && pair->currentHp > 0 && pairGuarded && pair->fightStyleIndex != 0x15U &&
        (pair->currentReactionAnimation & 0x0fffU) != 0x049fU && (pair->currentReactionAnimation & 0x0fffU) != 0x049eU) {
        if (vfContactAngleInFront(selfAngle ^ 0x8000) && vfContactAngleInFront(pairAngle ^ 0x8000) && !(selfHitState2 & 0x10U) &&
            self->contactRangeSideMin >= pairDistance) {
            decisionMask |= 2;
        } else if (frontAngle >= -0x1ffe && frontAngle <= 0x1ffe) {
            if (vfContactAngleInFront(pairAngle) && !(selfHitState2 & 0x10U) && self->contactRangeSideMin >= pairDistance) {
                if (pair->moveFlags & 0x100U)
                    decisionMask |= 0x10;
                else
                    decisionMask |= 8;
            } else {
                const uint32_t fallLanding = selfHitState2 & 0x10U;
                if (reversedPair >= -0x1ffe && reversedPair <= 0x1ffe && self->contactRangeFrontMin >= pairDistance) {
                    if ((pair->moveFlags & 0x100U) && !(selfHitState2 & 0x10U))
                        decisionMask |= 4;
                    else if (fallLanding)
                        decisionMask |= 0x400000;
                    else
                        decisionMask |= 1;
                } else if (vfContactAngleInFront(pairAngle + 0xc000) && !fallLanding && self->contactRangeSideMax >= pairDistance) {
                    if (pair->moveFlags & 0x100U)
                        decisionMask |= 0x20000000;
                    else
                        decisionMask |= 0x4000000;
                } else if (vfContactAngleInFront(pairAngle + 0x4000) && !fallLanding && self->contactRangeSideMax >= pairDistance) {
                    if (pair->moveFlags & 0x100U)
                        decisionMask |= 0x10000000;
                    else
                        decisionMask |= 0x2000000;
                }
            }
        }
    }
    if (target->moveFlags & 0x20000000U)
        contactAllowed = 1;
    else if (targetHitState2 & 0x8100U)
        contactAllowed = 0;
    else if (targetHitState2 & 0x10000U)
        contactAllowed = 1;
    else if (!(targetHitState2 & 0x4000U))
        contactAllowed = 0;
    else if (!(targetHitState2 & 0x10U))
        contactAllowed = 1;
    else
        contactAllowed = !self->knockbackFramesRemaining;
    if (contactAllowed == 1)
        groundFlags |= 0x20;
    contactActionMask = 0;
    if ((self->moveFlags & 0x40000000U) && (pairHitState2 & 0x100U) && (pairHitState2 & 2U) && frontAngle >= -0x1554 && frontAngle <= 0x1554 &&
        reversedPair >= -0x1554 && reversedPair <= 0x1554) {
        contactActionMask = 0x7fff00;
        if (pairDistance > 2.0f)
            contactActionMask = 0x733f00;
        if (pairDistance > 1.8f)
            contactActionMask &= 0xffafd0ffU;
        if (pairDistance > 1.6f)
            contactActionMask &= 0xffffefffU;
        contactActionMask &= target->stateFlags2;
    }
    self->FMWP_U13 contactActionMask = contactActionMask;
    active = 0;
    if (!(self->latchedPairContactPriority & 1)) {
        self->latchedPairContactPriority = pair->pairContactPriority;
        if (self->latchedPairContactPriority)
            active = 1;
    } else {
        active = 1;
    }
    if (active == 1 && target->currentAnimationEndFrame > pair->pairPriorityAnimationFrame) {
        self->latchedPairContactPriority = 0;
        pair->pairContactPriority = 0;
    }
    runFlags = 0;
    if (target->stateFlags2 & 1U)
        runFlags = 0x48;
    if (self->moveFlags & kRunOrDashMode)
        runFlags ^= 8;
    if (target->moveFlags & kRunOrDashMode)
        runFlags ^= 0x40;
    groundFlags |= runFlags;
    mirrorDifference = selfHitState2 ^ targetHitState2;
    if (mirrorDifference & 0x200000U)
        mirrorDifference = 0x40;
    if ((mirrorDifference ^ (self->moveFlags ^ target->moveFlags)) & 0x40U)
        groundFlags |= 0x10;
    if (self->forwardClearance <= 2.5f)
        decisionMask |= 0x100;
    if (self->backwardClearance <= 1.5f)
        decisionMask |= 0x200;
    self->FMWP_U12 groundContactFlags = ((int32_t)(groundFlags));
    self->contactDecisionMask = decisionMask;
    if ((self->moveFlags & 0x40000000U) && ((int8_t)self->queuedAction.state) == 22 && self->currentAnimationEndFrame == self->reactionMidFrame - 1 &&
        targetDistance > 1.4f) {
    }
    return groundFlags;
}
#else
uint32_t vfUpdateContactSlotsAndGroundFlags(VFContactActor *self) {
    VFContactGame *game = self->game;
    const int8_t targetSlot = self->targetSlotIndex;
    const uint8_t pairingSlot = self->FMWP_U30 pairedFighterId;
    uint8_t team;
    bool nearEnemy;
    const bool closeEnemy = false;
    VFContactActor *pair;
    VFContactActor *target;
    uint32_t selfHitState2;
    uint32_t targetHitState2;
    uint32_t pairHitState2;
    uint8_t index;
    uint32_t closeFlag;
    float pairDistance;
    int32_t pairContactAngle;
    int32_t selfAngle;
    int32_t pairAngle;
    float moveDeltaX;
    float moveDeltaZ;
    int32_t targetContactAngle;
    uint32_t frontFlags;
    uint32_t facingFlags;
    bool contactEnabled;
    bool fallLanding;
    uint32_t decisionMask;
    bool contactAllowed;
    uint32_t groundFlags;
    uint32_t contactActionMask;
    uint32_t runFlags;
    uint32_t mirrorDifference;
    uint32_t flags;
    uint32_t result;
    uint32_t contactFlags;
    uint32_t selfRunFlag;

    team = game->VFMAD_U1 slotTeamId[self->slotIndex];
    nearEnemy = game->state != VFS_InBattle;
    pair = game->actors[pairingSlot];
    target = game->actors[((uint8_t)(targetSlot))];
    selfHitState2 = self->FMWP_U10 hitStateFlags2;
    targetHitState2 = target->FMWP_U10 hitStateFlags2;
    pairHitState2 = pair->FMWP_U10 hitStateFlags2;
    for (index = 0; index < kBattleSlots; ++index) {
        const VFContactActor *actor;
        float dz;
        float dx;
        float distance;
        if (!game->characters[index]) {
            self->FMW_U6 contactPoints[index] = 0.0f;
            continue;
        }
        actor = game->actors[index];
        dz = self->FMWP_U2 contactCurrentPosition.z - actor->FMWP_U2 contactCurrentPosition.z;
        dx = self->FMWP_U2 contactCurrentPosition.x - actor->FMWP_U2 contactCurrentPosition.x;
        distance = SHEN_SQRT(SHEN_FMA(dx, dx, dz * dz));
        self->FMW_U6 contactPoints[index] = distance;
        if (game->VFMAD_U1 slotTeamId[index] == team) {
        } else {
            if (distance < 10.0f)
                nearEnemy = true;
        }
    }
    closeFlag = closeEnemy ? 4U : 0U;
    pairDistance = self->FMW_U6 contactPoints[pairingSlot];
    if (game->reactionTypeIndex == 1 && self->fightStyleIndex == 0 && !nearEnemy) {
        vfMaybeAssignVoice(game, 7);
        vfMaybeAssignVoice(game, 8);
    }
    for (index = 0; index < kBattleSlots; ++index) {
        const VFContactActor *const actor = game->actors[index];
        self->contactAngles[index] = game->characters[index] ?
            Shenmue_Atan2Fixed(self->FMWP_U2 contactCurrentPosition.x - actor->FMWP_U2 contactCurrentPosition.x,
                self->FMWP_U2 contactCurrentPosition.z - actor->FMWP_U2 contactCurrentPosition.z) :
            0;
    }
    pairContactAngle = ((int16_t)(self->contactAngles[pairingSlot]));
    selfAngle = ((int16_t)(*vfContactMoveAngle(self))) - pairContactAngle;
    pairAngle = ((int16_t)(*vfContactMoveAngle(pair))) - pairContactAngle;

    moveDeltaX = self->moveDelta.x - target->moveDelta.x;
    moveDeltaZ = self->moveDelta.z - target->moveDelta.z;
    {
        Vector3 delta = {0};
    delta.x = moveDeltaX;
    delta.y = self->relativeMoveDelta.y;
    delta.z = moveDeltaZ;
        vfRotateRootTranslation(-((int16_t)(target->facingAngle)), &delta, &self->relativeMoveDelta);
    }

    targetContactAngle = ((int16_t)(self->contactAngles[((uint8_t)(targetSlot))]));
    frontFlags = closeFlag | 1U;
    if (((targetContactAngle - ((int16_t)(*vfContactMoveAngle(self))) + 0x4000) & 0x8000) == 0)
        frontFlags = closeFlag;
    facingFlags = frontFlags | 2U;
    if (((targetContactAngle - ((int16_t)(*vfContactMoveAngle(target))) + 0x4000) & 0x8000) != 0)
        facingFlags = frontFlags;

    contactEnabled = (self->moveFlags & 0x40000000U) != 0;
    fallLanding = (selfHitState2 & 0x10U) != 0;
    decisionMask = 0;
    if (contactEnabled && !fallLanding && (targetHitState2 & 0xd8110U) == 0x10000U && (target->moveFlags & 0x20U) == 0 && vfContactAngleWithin(selfAngle) &&
        vfContactAngleWithin(pairAngle ^ 0x8000) && pairDistance <= 3.0f && (pair->hitReactionAnimSelectFlags & 1) != 0)
        decisionMask = 0x40U;

    if (contactEnabled && (selfHitState2 & 0xdc110U) == 0 && (pairHitState2 & 0xdc110U) == 0 && pair->currentHp > 0 && pair->fightStyleIndex != 0x15U) {
        const bool pairFlag100 = (pair->moveFlags & 0x100U) != 0;
        if (vfContactAngleWithin(selfAngle ^ 0x8000) && vfContactAngleWithin(pairAngle ^ 0x8000) && !fallLanding && self->contactRangeSideMin >= pairDistance) {
            decisionMask |= 2U;
        } else if (vfContactAngleWithin(selfAngle)) {
            if (vfContactAngleWithin(pairAngle) && !fallLanding && self->contactRangeSideMin >= pairDistance)
                decisionMask |= pairFlag100 ? 0x10U : 8U;
            else if (vfContactAngleWithin(pairAngle ^ 0x8000) && self->contactRangeFrontMin >= pairDistance)
                decisionMask |= fallLanding ? 0x400000U : pairFlag100 ? 4U : 1U;
            else if (vfContactAngleWithin(pairAngle - 0x4000) && !fallLanding && self->contactRangeSideMax >= pairDistance)
                decisionMask |= pairFlag100 ? 0x20000000U : 0x4000000U;
            else if (vfContactAngleWithin(pairAngle + 0x4000) && !fallLanding && self->contactRangeSideMax >= pairDistance)
                decisionMask |= pairFlag100 ? 0x10000000U : 0x2000000U;
        }
    }

    contactAllowed = true;
    if ((target->moveFlags & 0x20000000U) == 0) {
        if ((targetHitState2 & 0x8100U) != 0) {
            contactAllowed = false;
        } else if ((targetHitState2 & 0x10000U) == 0) {
            if ((targetHitState2 & 0x4000U) == 0)
                contactAllowed = false;
            else if ((targetHitState2 & 0x10U) != 0)
                contactAllowed = self->knockbackFramesRemaining == 0;
        }
    }
    groundFlags = contactAllowed ? facingFlags | 0x20U : facingFlags;

    contactActionMask = 0;
    if (contactEnabled && (pairHitState2 & 0x102U) == 0x102U && ((uint16_t)(selfAngle + 0x1554)) <= 0x2aa8U &&
        ((uint16_t)((pairAngle ^ 0x8000) + 0x1554)) <= 0x2aa8U
        && game->battleType != 2
    ) {
        uint32_t stateMask = pairDistance > 2.0f ? 0x733f00U : 0x7fff00U;
        if (pairDistance > 1.8f)
            stateMask &= 0xffafd0ffU;
        if (pairDistance > 1.6f)
            stateMask &= ~0x1000U;
        contactActionMask = target->stateFlags2 & stateMask;
    }
    self->FMWP_U13 contactActionMask = contactActionMask;

    if ((*vfContactPairPriority(self) & 1) == 0) {
        *vfContactPairPriority(self) = pair->pairContactPriority;
        if (*vfContactPairPriority(self) != 0 && target->currentAnimationEndFrame > vfContactPriorityFrame(pair)) {
            *vfContactPairPriority(self) = 0;
            pair->pairContactPriority = 0;
        }
    } else if (target->currentAnimationEndFrame > vfContactPriorityFrame(pair)) {
        *vfContactPairPriority(self) = 0;
        pair->pairContactPriority = 0;
    }

    contactFlags = groundFlags | contactActionMask | (target->stateFlags2 & 2U);
    selfRunFlag = (self->moveFlags & kRunOrDashMode) != 0 ? 8U : 0U;
    runFlags = (contactFlags & 1U) != 0 ? selfRunFlag ^ 8U : selfRunFlag;
    mirrorDifference = selfHitState2 ^ targetHitState2;
    if ((mirrorDifference & 0x200000U) != 0)
        mirrorDifference = 0x40U;
    flags = runFlags | contactFlags;
    result = ((target->moveFlags ^ mirrorDifference ^ self->moveFlags) & 0x40U) != 0 ? flags | 0x10U : flags;
    if (self->forwardClearance <= 2.5f)
        decisionMask |= 0x100U;
    if (self->backwardClearance <= 1.5f)
        decisionMask |= 0x200U;
    self->contactDecisionMask = decisionMask;
    self->FMWP_U12 groundContactFlags = ((int32_t)(result));
    return result;
}
#endif

int32_t ConvertFightNodeAngle(const Vector3 *points) {
    Vector3 transformed[2];
    Vector3 *first = transformed;
    TransformFightPoint(points, first);
    if (first->y > 0.19999999f)
        return Shenmue_Atan2Fixed(-first[1].x, first[1].y) + 0x8000;
    if (first->y < -0.19999999f)
        return Shenmue_Atan2Fixed(-first[1].x, first[1].y);
    return Shenmue_Atan2Fixed(first->x, first->z) + 0x8000;
}

void TransformFightPoint(const Vector3 *points, Vector3 *out) {
    Matrix4x4 transform;
    GetMatrix(&transform);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&transform);
    Matrix4x4_TransformPoint(&points[0], &out[0]);
    GetMatrix(&transform);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&transform);
    Matrix4x4_TransformPoint(&points[1], &out[1]);
    GetMatrix(&transform);
    Matrix4x4_Pop(1);
}

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
void vfclAdjustForSlideAndStick(VFCLTaskData *context) {
    VFContactActor *defender = &(*context->defender);
    VFContactActor *attacker = &(*context->attacker);
    if (context->contactType == 5U || context->contactType == 6U) {
        const float shake = defender->contactShakeAverage + context->specialPenetration;
        const float ground = defender->groundY +
            0.19999999f
            ;
        defender->contactShakeHistory[0] = shake < ground ? ground : shake;
    } else {
        const Vector3 *defenderPosition = &(context->previousContact[defender->slotIndex]);
        const Vector3 *attackerPosition = &(context->previousContact[attacker->slotIndex]);
        float defenderX = context->separation.x * (-context->slideScale * context->penetration);
        float defenderZ = context->separation.z * (-context->slideScale * context->penetration);
        float attackerX = context->separation.x * (context->stickScale * context->penetration);
        float attackerZ = context->separation.z * (context->stickScale * context->penetration);
        const float dx = (attackerPosition->x + attackerX) - (defenderPosition->x + defenderX);
        const float dz = (attackerPosition->z + attackerZ) - (defenderPosition->z + defenderZ);
        const float distance = SHEN_SQRT(dx * dx + dz * dz);
        if (distance > 1.1920929e-07f) {
            const float averagedDistance = (distance + context->separationLength) * 0.5f;
            const float shiftX = averagedDistance * dx / distance - (attackerPosition->x - defenderPosition->x);
            const float shiftZ = averagedDistance * dz / distance - (attackerPosition->z - defenderPosition->z);
            defenderX = shiftX * -context->slideScale;
            defenderZ = shiftZ * -context->slideScale;
            attackerX = shiftX * context->stickScale;
            attackerZ = shiftZ * context->stickScale;
        }
        vfclMoveEntityWithContactHistory(&((*defender)), defenderX, defenderZ);
        vfclMoveEntityWithContactHistory(&((*attacker)), attackerX, attackerZ);
    }
    if (context->specialPenetration < 0.05f)
        defender->contactShakeHistory[0] = 0.0f;
}

void vfclPrepareContact(VFCLTaskData *context, uint8_t aIndex, uint8_t bIndex) {
    VFContactActor *defender = &(*context->owner->actors[aIndex]);
    VFContactActor *attacker = &(*context->owner->actors[bIndex]);
    context->defender = &(*defender);
    context->attacker = &(*attacker);
    vfclFindContactType(context);
    if ((context->flags & 1U) != 0)
        return;
    context->attackerMask =
        (defender->hitStateFlags2 & 0x100U) != 0 && defender->currentAnimationEndFrame < defender->attackWindowEndFrame && defender->moveId != 41U ?
        kVFMoveCategoryMasks[defender->moveId] :
        0U;
    context->defenderMask =
        (attacker->hitStateFlags2 & 0x100U) != 0 && attacker->currentAnimationEndFrame < attacker->attackWindowEndFrame && attacker->moveId != 41U ?
        kVFMoveCategoryMasks[attacker->moveId] :
        0U;
    vfclComputePenetrationAndOverlap(context, &(*defender), &(*attacker));
    {
    const float oldestShake = defender->contactShakeHistory[3];
    const float shakeSum = ((defender->contactShakeHistory[0] + defender->contactShakeHistory[1]) + defender->contactShakeHistory[2]) + oldestShake;
    {
    int index = 3;
    for (; index > 0; --index)
        defender->contactShakeHistory[index] = defender->contactShakeHistory[index - 1];
    }
    defender->contactShakeAverage = shakeSum * 0.25f;
    if (
        context->penetration + context->specialPenetration + oldestShake != 0.0f
    )
        vfclAdjustForSlideAndStick(context);
}
}

static bool vfForcesAttackParity(uint16_t animation) {
    return animation == 483U || animation == 479U || animation == 581U || animation == 16U || animation == 254U;
}

void vfclFindContactType(VFCLTaskData *context) {
    const VFContactActor *defender = &(*context->defender);
    const VFContactActor *attacker = &(*context->attacker);
    const uint32_t defenderFlags = defender->hitStateFlags2;
    const uint32_t attackerFlags = attacker->hitStateFlags2;
    const uint32_t sharedFlags = defenderFlags | attackerFlags;
    uint32_t flags = 0;
    if (
        (defenderFlags & attackerFlags & 0x100U) != 0 &&
        (vfForcesAttackParity(defender->currentReactionAnimation) || vfForcesAttackParity(attacker->currentReactionAnimation))) {
        flags = 2U;
    } else if ((sharedFlags & 0xc0000U) == 0xc0000U) {
        flags = 1U;
    } else if (attacker->fightStyleIndex == 21 || defender->fightStyleIndex == 21) {
        flags = 0U;
    } else if (((attackerFlags ^ defenderFlags) & 0x100U) != 0) {
        if (defender->moveId != 41U && attacker->moveId != 41U)
            flags = 2U;
    } else if ((attackerFlags & defenderFlags & 0x100U) != 0) {
        flags = 4U;
    }
    if ((sharedFlags & 0x4000U) != 0)
        flags |= 8U;
    {
    uint32_t type = 0;
    const bool specialStyle = (flags & 3U) == 0 && (attacker->fightStyleIndex == 21 || defender->fightStyleIndex == 21);
    if (specialStyle) {
        flags = 0;
        type = attacker->fightStyleIndex == 21 ? 1 : 2;
    } else
        if ((flags & 5U) == 0) {
        if ((sharedFlags & 0x10000U) != 0) {
            if ((defenderFlags & 0x10000U) != 0) {
                type = (defenderFlags & 0x8000U) == 0 && (attackerFlags & 0x400000U) != 0 && (attacker->hitFlags & 0x1010U) != 0 ? 5U : 1U;
            } else {
                type = (attackerFlags & 0x8000U) == 0 && (defenderFlags & 0x400000U) != 0 && (defender->hitFlags & 0x1010U) != 0 ? 6U : 2U;
            }
        } else if (defender->terrainCollisionLatched) {
            type = 1U;
        } else if (attacker->terrainCollisionLatched) {
            type = 2U;
        } else if (defender->collisionHitFlags) {
            type = 1U;
        } else if (attacker->collisionHitFlags) {
            type = 2U;
        } else if ((
                       defenderFlags & 0xc0000U
                       ) != 0) {
            type = 1U;
        } else if ((
                       attackerFlags & 0xc0000U
                       ) != 0) {
            type = 2U;
        } else if ((flags & 2U) != 0) {
            type = (defenderFlags & 0x100U) == 0 ? 4U : (attackerFlags & 0x10002000U) != 0x10002000U && (attacker->motionFlags & 0x200000U) == 0 ? 3U : 2U;
        }
    }
    {
    const VFContactConfig *config = &(kVFContactConfigurations[type]);
    context->flags = flags;
    context->contactType = type;
    context->maskA = config->maskA;
    context->maskB = config->maskB;
    context->slideScale = config->slideScale;
    context->stickScale = config->stickScale;
    if (defender->currentReactionAnimation == 1007U || defender->currentReactionAnimation == 1500U)
        context->maskA &= 0xffff93ffU;
    if (attacker->currentReactionAnimation == 1007U || attacker->currentReactionAnimation == 1500U)
        context->maskB &= 0xffff93ffU;
}
}
}

void vfclComputePenetrationAndOverlap(VFCLTaskData *context, VFContactActor *defender, VFContactActor *attacker) {
    const VFContactVolumeRecord *const attackVolumes = ((const VFContactVolumeRecord *)(attacker->contactVolumeRecords));
    const VFContactVolumeRecord *const defenseVolumes = ((const VFContactVolumeRecord *)(defender->contactVolumeRecords));
    const bool special = context->contactType == 5U || context->contactType == 6U;
    float penetration = 0.0f;
    size_t a;
    if (!special) {
        const Vector3 *currentA = &(context->currentContact[attacker->slotIndex]);
        const Vector3 *previousA = &(context->previousContact[attacker->slotIndex]);
        const Vector3 *currentB = &(context->currentContact[defender->slotIndex]);
        const Vector3 *previousB = &(context->previousContact[defender->slotIndex]);
        Vector3 previousPositionA;
        Vector3 previousPositionB;
        float dx;
        float dz;
        float squaredLength;
        previousPositionA.x = currentA->x;
        previousPositionA.y = previousA->y;
        previousPositionA.z = currentA->z;
        previousPositionB.x = currentB->x;
        previousPositionB.y = previousB->y;
        previousPositionB.z = currentB->z;
        dx = previousPositionA.x - previousPositionB.x;
        dz = previousPositionA.z - previousPositionB.z;
        squaredLength = dx * dx + dz * dz;
        context->separation.x = 0.0f;
        context->separation.y = 0.0f;
        context->separation.z = 0.0f;
        context->separationLength = 0.0f;
        if (squaredLength >= 1.1920929e-07f) {
            context->separationLength = SHEN_SQRT(squaredLength);
            context->separation.x = dx / context->separationLength;
            context->separation.z = dz / context->separationLength;
        }
    }
    for (a = 0; a < 10; ++a) {
        const VFContactVolumeRecord *volumeA = &(attackVolumes[a]);
        const bool suppressPush =
            context->defenderMask != context->maskB && ((volumeA->mask & context->defenderMask) != 0 || (volumeA->mask & context->maskB) == 0);
        size_t b;
        for (b = 0; b < 10; ++b) {
            const VFContactVolumeRecord *volumeB = &(defenseVolumes[b]);
            Vector3 delta;
            bool swept = false;
            float sweepLengthSquared = 0.0f;
            float sweepTime = 0.0f;
            float radius;
            float radiusSquared;
            float distanceSquared;
            float overlap;
            delta.x = attacker->contactProbePositions[a].x - defender->contactProbePositions[b].x;
            delta.y = attacker->contactProbePositions[a].y - defender->contactProbePositions[b].y;
            delta.z = attacker->contactProbePositions[a].z - defender->contactProbePositions[b].z;
            if (!special) {
                Vector3 previousDelta;
                Vector3 motionDelta;
                float approach;
                previousDelta.x = attacker->previousContactProbePositions[a].x - defender->previousContactProbePositions[b].x;
                previousDelta.y = attacker->previousContactProbePositions[a].y - defender->previousContactProbePositions[b].y;
                previousDelta.z = attacker->previousContactProbePositions[a].z - defender->previousContactProbePositions[b].z;
                motionDelta.x = delta.x - previousDelta.x;
                motionDelta.y = delta.y - previousDelta.y;
                motionDelta.z = delta.z - previousDelta.z;
                approach = -(motionDelta.x * previousDelta.x + motionDelta.y * previousDelta.y + motionDelta.z * previousDelta.z);
                if (approach > 1.1920929e-07f) {
                    sweepLengthSquared = motionDelta.x * motionDelta.x + motionDelta.y * motionDelta.y + motionDelta.z * motionDelta.z;
                    if (sweepLengthSquared > approach) {
                        swept = true;
                        sweepTime = approach / sweepLengthSquared;
                        delta.x = sweepTime * motionDelta.x + previousDelta.x;
                        delta.y = sweepTime * motionDelta.y + previousDelta.y;
                        delta.z = sweepTime * motionDelta.z + previousDelta.z;
                    }
                }
            }
            radius = volumeA->radius + volumeB->radius;
            radiusSquared = radius * radius;
            distanceSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (distanceSquared >= radiusSquared)
                continue;
            defender->contactProfileMasks[b] |= volumeA->mask;
            attacker->contactProfileMasks[a] |= volumeB->mask;
            if (special) {
                const float depth = radius - SHEN_SQRT(distanceSquared);
                penetration = depth < penetration ? penetration : depth;
                continue;
            }
            if (suppressPush ||
                (context->attackerMask != context->maskA && ((volumeB->mask & context->attackerMask) != 0 || (volumeB->mask & context->maskA) == 0)))
                continue;
            if (swept) {
                overlap = SHEN_SQRT(radiusSquared - distanceSquared) + SHEN_SQRT(sweepLengthSquared) * (1.0f - sweepTime);
            } else {
                const float along = delta.x * context->separation.x + delta.z * context->separation.z;
                overlap = SHEN_SQRT(radiusSquared - (distanceSquared - along * along)) - SHEN_FABS(along);
            }
            penetration = overlap < penetration ? penetration : overlap;
        }
    }
    context->penetration = special ? 0.0f : penetration;
    context->specialPenetration = special ? penetration : 0.0f;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const VFContactVolumeRecord kVFRootContactVolume = {{0.0f, -0.265f, 0.0f}, 0.89999998f, 0, 0, 1};
#endif

const uint8_t kVFContactEffectorNodes[7] = {0x21, 0x1a, 0x00, 0x03, 0x06, 0x11, 0x0b};

#if (SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO))
const uint32_t kVFContactEffectorHeightBits[7] = {0x3e051eb8U, 0x3e051eb8U, 0x3e2e147aU, 0x3e4cccccU, 0x3e4cccccU, 0x3e199999U, 0x3e199999U};
#endif
