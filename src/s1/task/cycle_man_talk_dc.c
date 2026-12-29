#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/cycle_man_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/came_dc.h"
#include "s1/player_control_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_keyframes_dc.h"
#include <mathf.h>
#include <string.h>
void charaSubmitAnimationMoveRequest(Character *character, const Vector3 *position, int32_t yaw, uint16_t animation, float radius);

#if !MATCHING
uint32_t ArcTan2Fixed(float y, float x);
#endif
static constexpr float kTalkEpsilon = 1.1920929e-07f;
static bool CycleOutsideTalkRange(const MobjCycle *cycle, float px, float py, float pz) {
    const Vector3 *const pos = &cycle->pos;
    px = pos->x - px;
    py = pos->y - py;
    pz = pos->z - pz;
    if (px * px + py * py + pz * pz < cycle->workFloat4C)
        return 1;
    return 0;
}

#pragma inline(OffsetTalkMoveTarget)
static void OffsetTalkMoveTarget(Vector3 *target, int16_t yaw, float distance) {
    target->x -= CalculateFixedSine(yaw) * distance;
    target->z -= CalculateFixedCosine(yaw) * distance;
}

float SteeringDotXZ(const Vector3 *a, const Vector3 *b);
bool TalkForwardBlocked(MobjCycle *cycle, bool skipPlayer);
void ResumeTalkPartner(MobjCycle *walker);

#pragma inline(TalkLeader)
static MobjCycle *TalkLeader(MobjCycle *tracked) {
    if (tracked->u.trackedMobj)
        return tracked->u.trackedMobj;
    return tracked;
}

#pragma inline(TalkVectorHasXZ)
static bool TalkVectorHasXZ(const Vector3 *v) {
    return v->x > 1.1920929e-07f || v->x < -1.1920929e-07f || v->z > 1.1920929e-07f || v->z < -1.1920929e-07f;
}

uint32_t UpdateTalkMoveObjectState(MobjCycle *cycle, int32_t motnSteeringActive, int32_t ryoTalk) {
    uint16_t walkAnim;
    uint16_t followAnim;
    uint16_t fastFollowAnim;
    int32_t scaleByDistance;
    float distance;
    float progress;
    Vector3 directionVector;
    Vector3 path;
    Vector3 follower;
    Vector3 waypoint;
    Vector3 *const direction = &directionVector;
    const MobjData *config;
    Vector3 *target;
    Vector3 *position;
    MobjCycle *const tracked = cycle->u.trackedMobj;
    if (!tracked || tracked->currentOpcode == CycleOpcode_RemoveCharacter) {
        cycle->u.trackedMobj = nullptr;
        return false;
    }
    if (CycleOutsideTalkRange(cycle, cycle->currentWaypointPos.x, cycle->currentWaypointPos.y, cycle->currentWaypointPos.z) ||
        (int16_t)tracked->currentOpcode == 21) {
        cycle->u.trackedMobj = nullptr;
        return false;
    }
    target = &cycle->moveTargetPos;
    position = &cycle->pos;
    *target = tracked->pos;
    config = cycle->moveConfig;
    if (config) {
        walkAnim = config->motionParamIds[0];
        followAnim = config->motionParamIds[8];
        fastFollowAnim = config->motionParamIds[11];
    } else {
        walkAnim = 89;
        followAnim = 102;
        fastFollowAnim = 65;
    }

    if (!ryoTalk) {
        const float separationX = tracked->pos.x - position->x;
        const float separationZ = tracked->pos.z - position->z;
        if (separationX * separationX + separationZ * separationZ > 9.0f)
            ResumeTalkPartner(TalkLeader(tracked));
        if (motnSteeringActive) {
            if (charaHasBlockingTPMRequest(cycle->obj))
                return true;
            CHAR_GetPosition(cycle->obj, &cycle->pos);
        }
        if (SHEN_NAME_VALUE(cycle->areaID) != SHEN_NAME_VALUE(tracked->areaID)) {
            if (motnSteeringActive) {
                cycle->activeAnimId = cycle->moveConfig->motionParamIds[1];
                return true;
            }
            cycle->u.trackedMobj = nullptr;
            return false;
        }
        if (cycle->activeAnimId != cycle->moveConfig->motionParamIds[1]) {
            UpdatePathSteeringState(cycle);
            if (cycle->pathTurnRequested) {
                cycle->desiredPathYaw += 0x2000;
                cycle->activeAnimId = walkAnim;
                return true;
            }
            if (cycle->steeringState == 4 || cycle->steeringState == 7 || cycle->steeringState == 6) {
                cycle->activeAnimId = walkAnim;
                ResumeTalkPartner(TalkLeader(tracked));
                return true;
            }
        }
        if (cycle->xmResumeState) {
            if (!tracked->xmResumeState) {
                tracked->xmResumeState = 1;
                g_bGlobalFlag = 1;
            }
            if (g_cycleConversationHoldActive)
                return true;
            if (cycle->xmResumeState == 1) {
                cycle->activeAnimId = cycle->moveConfig->motionParamIds[0];
                cycle->xmResumeState = 2;
                ApplyCycleMotion(cycle, 1, 0);
                return true;
            }
            if (cycle->xmResumeState == 2) {
                MotionInformationWork *const motion = cycle->mot;
                if (!motion || motion->forcedFrameTime > 10.0f || MOTI_IsAnimationComplete(motion))
                    g_cycleConversationHoldActive = 1;
            }
            return true;
        }
        if (tracked->xmResumeState) {
            g_bGlobalFlag = 1;
            cycle->xmResumeState = 1;
            cycle->activeAnimId = cycle->moveConfig->motionParamIds[1];
            return true;
        }
    }

    if (motnSteeringActive) {
        float offset;
        float remaining;
        if ((int32_t)++cycle->u1.u.talkMoveAvoidanceFrames > 120)
            offset = 1.41421354f;
        else
            offset = ((float)((int32_t)cycle->u1.u.talkMoveAvoidanceFrames)) * 0.0117851114f;
        remaining = 1.41421354f - offset;
        switch (cycle->u1.u.talkMoveAvoidanceState) {
        case 2:
            OffsetTalkMoveTarget(target, tracked->desiredPathYaw + 0x2000, offset);
            if (SteeringLineHitsMap(position->x, position->z, target->x, target->z) || TalkForwardBlocked(cycle, ryoTalk)) {
                cycle->u1.u.talkMoveAvoidanceState = 4;
                cycle->u1.u.talkMoveAvoidanceFrames = 0;
            }
            break;
        case 3:
            OffsetTalkMoveTarget(target, tracked->desiredPathYaw - 0x2000, offset);
            if (SteeringLineHitsMap(position->x, position->z, target->x, target->z) || TalkForwardBlocked(cycle, ryoTalk)) {
                cycle->u1.u.talkMoveAvoidanceState = 5;
                cycle->u1.u.talkMoveAvoidanceFrames = 0;
            }
            break;
        case 4:
            if ((int32_t)cycle->u1.u.talkMoveAvoidanceFrames < 120)
                OffsetTalkMoveTarget(target, tracked->desiredPathYaw + 0x2000, remaining);
            else
                cycle->u1.u.talkMoveAvoidanceState = 1;
            break;
        case 5:
            if ((int32_t)cycle->u1.u.talkMoveAvoidanceFrames < 120)
                OffsetTalkMoveTarget(target, tracked->desiredPathYaw - 0x2000, remaining);
            else
                cycle->u1.u.talkMoveAvoidanceState = 1;
            break;
        case 1:
        default:
            if ((int32_t)cycle->u1.u.talkMoveAvoidanceFrames > 360 && !cycle->u1.u.talkMoveFlags) {
                int16_t yaw = tracked->desiredPathYaw + 0x2000;
                if (!SteeringLineHitsMap(position->x, position->z, target->x - CalculateFixedSine(yaw) * 1.41421354f,
                        target->z - CalculateFixedCosine(yaw) * 1.41421354f)) {
                    cycle->u1.u.talkMoveAvoidanceState = 2;
                    cycle->u1.u.talkMoveAvoidanceFrames = 0;
                } else {
                    yaw = tracked->desiredPathYaw - 0x2000;
                    if (!SteeringLineHitsMap(position->x, position->z, target->x - CalculateFixedSine(yaw) * 1.41421354f,
                            target->z - CalculateFixedCosine(yaw) * 1.41421354f)) {
                        cycle->u1.u.talkMoveAvoidanceState = 3;
                        cycle->u1.u.talkMoveAvoidanceFrames = 0;
                    }
                }
            }
            if (ryoTalk && SteeringLineHitsMap(position->x, position->z, target->x, target->z))
                return false;
            break;
        }
    }

    scaleByDistance = 1;
    if (!ryoTalk) {
        int32_t leaderOpcode;
        Vector3 delta;
        if (tracked->u.trackedMobj) {
            leaderOpcode = (int16_t)tracked->u.trackedMobj->currentOpcode;
            if (leaderOpcode != 1 && leaderOpcode != 33)
                goto steer;
            waypoint.x = tracked->u.trackedMobj->currentWaypointPos.x;
            waypoint.y = tracked->u.trackedMobj->currentWaypointPos.y;
            waypoint.z = tracked->u.trackedMobj->currentWaypointPos.z;
            path.x = tracked->u.trackedMobj->currentWaypointPos.x - tracked->u.trackedMobj->pos.x;
            path.y = 0.0f;
            path.z = tracked->u.trackedMobj->currentWaypointPos.z - tracked->u.trackedMobj->pos.z;
            follower.x = cycle->pos.x - tracked->u.trackedMobj->pos.x;
            follower.y = 0.0f;
            follower.z = cycle->pos.z - tracked->u.trackedMobj->pos.z;
        } else {
            leaderOpcode = (int16_t)tracked->currentOpcode;
            if (leaderOpcode != 1 && leaderOpcode != 33)
                goto steer;
            waypoint.x = tracked->currentWaypointPos.x;
            waypoint.y = tracked->currentWaypointPos.y;
            waypoint.z = tracked->currentWaypointPos.z;
            path.x = tracked->currentWaypointPos.x - tracked->pos.x;
            path.y = 0.0f;
            path.z = tracked->currentWaypointPos.z - tracked->pos.z;
            follower.x = cycle->pos.x - tracked->pos.x;
            follower.y = 0.0f;
            follower.z = cycle->pos.z - tracked->pos.z;
        }
        delta.x = waypoint.x - cycle->pos.x;
        delta.z = waypoint.z - cycle->pos.z;
        if (delta.x * delta.x + delta.z * delta.z >= 1.0f &&
            TalkVectorHasXZ(&path)) {
            const float pathDistance = Vector3_NormalizeInPlace(&path);
            if (TalkVectorHasXZ(&follower)) {
                const float leaderDistance = Vector3_NormalizeInPlace(&follower);
                if (leaderDistance < pathDistance && leaderDistance <= 3.0f && SteeringDotXZ(&path, &follower) >= CalculateFixedCosine(0x2000)) {
                    target->x = waypoint.x;
                    target->y = waypoint.y;
                    target->z = waypoint.z;
                    scaleByDistance = 0;
                }
            }
        }
    }

steer:
    direction->x = target->x - position->x;
    direction->y = target->y - position->y;
    direction->z = target->z - position->z;
    if (TalkVectorHasXZ(direction))
        distance = Vector3_NormalizeInPlace(direction);
    else
        distance = 0.0f;
    cycle->desiredPathYaw = ((int16_t)(ArcTan2Fixed(-direction->x, -direction->z)));

    if (tracked->currentOpcode == 1 || tracked->currentOpcode == 33 || tracked->currentOpcode == 11 || distance > 2.0f) {
        if (SHEN_FABS(tracked->animMoveSpeedScale) < 1.1920929e-07f)
            tracked->animMoveSpeedScale = CalculateCycleRootMotionSpeed(tracked);
        if (SHEN_FABS(tracked->baseMoveSpeed) < 1.1920929e-07f)
            tracked->baseMoveSpeed = 0.0f;
        if (cycle->activeAnimId == followAnim) {
            if (distance < 0.79999996f) {
                cycle->activeAnimId = walkAnim;
                return true;
            }
            if (tracked->animMoveSpeedScale * tracked->baseMoveSpeed > 0.062499997f)
                cycle->activeAnimId = fastFollowAnim;
        } else if (cycle->activeAnimId == fastFollowAnim) {
            if (distance < 1.19999993f) {
                cycle->activeAnimId = walkAnim;
                return true;
            }
            if (tracked->animMoveSpeedScale * tracked->baseMoveSpeed < 0.049999994f)
                cycle->activeAnimId = followAnim;
        } else if (cycle->activeAnimId == walkAnim) {
            if (distance <= 2.0f)
                return true;
            cycle->activeAnimId = tracked->animMoveSpeedScale * tracked->baseMoveSpeed < 0.062499997f ? followAnim : fastFollowAnim;
        } else {
            cycle->activeAnimId = followAnim;
        }
    } else if (!ryoTalk) {
        cycle->activeAnimId = cycle->moveConfig->motionParamIds[1];
        return true;
    }

    progress = cycle->animMoveSpeedScale = CalculateCycleRootMotionSpeed(cycle);
    if (tracked->currentOpcode == 1)
        progress = tracked->animMoveSpeedScale * tracked->baseMoveSpeed * 0.9f;
    if (scaleByDistance) {
        if (distance < 1.5f) {
            progress *= distance / 1.5f;
        } else if (distance > 2.0f) {
            float remaining = distance - 0.5f;
            if (remaining > 2.0f)
                remaining = 2.0f;
            progress *= remaining / 1.5f;
        }
    }
    cycle->baseMoveSpeed = progress / cycle->animMoveSpeedScale;

    if (motnSteeringActive && cycle->obj) {
        int16_t yaw;
        int16_t delta;
        AdjustDesiredYawForSteeringCollision(cycle);
        yaw = ((int16_t)(charaGetWorldYaw(cycle->obj)));
        delta = ((int16_t)(cycle->desiredPathYaw - yaw));
        if (delta > 0) {
            if (delta > 364)
                cycle->desiredPathYaw = ((int16_t)(yaw + 364));
            CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
        } else if (delta < 0) {
            if (delta < -364)
                cycle->desiredPathYaw = ((int16_t)(yaw - 364));
            CHAR_SetWorldYaw(cycle->obj, cycle->desiredPathYaw);
        }
    }

    direction->x = -CalculateFixedSine(cycle->desiredPathYaw);
    direction->y = 0.0f;
    direction->z = -CalculateFixedCosine(cycle->desiredPathYaw);
    if (cycle->steeringState == CycleSteerState_Normal || cycle->steeringState == CycleSteerState_RequestTurn) {
        position->x += progress * direction->x;
        position->z += progress * direction->z;
    }
    return true;
}

static MobjData ryoTalkProgram = {0, SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('P', 'R', 'G', '1'), 1.0f, 0.71999997f, 0.71999997f, 176.0f, 65.0f, 0, 0, 0, 18,
    0, 0, 1, {89, 89, 89, 89}, {89, 0, 89, 0, 89, 0, 89, 0}, 0, 0,
    {89, 95, 95, 95, 95, 95, 95, 593, 102, 641, 725, 665, 63, 97, 98, 99, 100, 603, 604, 605, 606, 57, 58, 620, 621, 89, 89, 89, 89, 89, 89, 89}};

MobjCycle g_cyclTalkCycle = {
    &ryoTalkProgram, CycleOpcode_InitTimedPath, 102, 0, SHEN_NAME4('A', 'K', 'I', 'R'), 1, 0, 1.0f, 5, 0, {0}, {0}, {0}, 0, 0, 0, 0, 1.0f / 24.0f, 1.0f};

static MobjCycle *FindTalkCycle(uint32_t identifier) {
    int32_t index;
    MobjCycle *cycle;
    for (index = 0, cycle = g_MOBJ_Cycles; index < g_MOBJ_num_entries; ++cycle, ++index) {
        const MobjData *const config = cycle->moveConfig;
        if (config && SHEN_NAME_VALUE(config->obj_id) == identifier)
            return cycle;
    }
    return nullptr;
}

uint32_t BeginTalkMoveObjectState(MobjCycle *cycle, uint32_t identifier, float x, float y, float z) {
    MobjCycle *const target = FindTalkCycle(identifier);
    if (!target || SHEN_NAME_VALUE(cycle->areaID) != SHEN_NAME_VALUE(target->areaID) ||
        !ArePointsWithinSquareRange(&cycle->pos, &target->pos, 25.0f))
        return 0;
    cycle->u.trackedMobj = target;
    cycle->currentWaypointPos.x = x;
    cycle->currentWaypointPos.y = y;
    cycle->currentWaypointPos.z = z;
    cycle->workFloat4C = 9.0f;
    ResetPathSteeringState(cycle);
    return UpdateTalkMoveObjectState(cycle, 0, 0);
}

uint32_t BeginTaggedWait(MobjCycle *cycle, uint32_t identifier, float radius) {
    MobjCycle *const target = FindTalkCycle(identifier);
    if (!target)
        return 0;
    cycle->u.trackedMobj = target;
    {
        const float range = radius + 1.0f;
        cycle->workFloat4C = range * range;
    }
    return 1;
}

uint32_t TickTaggedCycleWait(MobjCycle *cycle) {
    uint32_t result = 0;
    MobjCycle *const target = cycle->u.trackedMobj;
    if (target) {
        const Vector3 *const pos = &target->pos;
        if (!CycleOutsideTalkRange(cycle, pos->x, pos->y, pos->z))
            return 1;
    }
    cycle->u.trackedMobj = nullptr;
    return result;
}

uint32_t TickTaggedTalkMoveWait(MobjCycle *cycle) {
    uint32_t result = 0;
    MobjCycle *const target = cycle->u.trackedMobj;
    if (target) {
        const Vector3 *pos;
        if (((int16_t)(target->currentOpcode)) != CycleOpcode_BeginTalkMoveToTaggedPosition)
            return 1;
        pos = &target->pos;
        if (!CycleOutsideTalkRange(cycle, pos->x, pos->y, pos->z))
            return 1;
    }
    cycle->u.trackedMobj = ((MobjCycle *)(result));
    return result;
}

static uint32_t GetTalkPartnerName() {
    int32_t n;
    const uint32_t *references = SCEN_GetCharacterReferenceList(SHEN_NAME4('A', 'K', 'I', 'R'));
    if (references) {
        for (n = 0; *references && n < 4; ++n) {
            const uint32_t name = *references++;
            if (name != SHEN_NAME4('A', 'K', 'I', 'R'))
                return name;
        }
    }
    return 0;
}

int32_t BeginRyoTalkWalk(Character *ryo) {
    MobjCycle *talk;
    int16_t difference;
    int16_t bearing;
    MobjCycle *const partner = FindTalkCycle(GetTalkPartnerName());
    if (!partner || partner->areaID != g_areaIdCopy || UpdateFlags(0xffffffffU, -1) ||
        !CheckIsPointIntersectWith(&partner->pos, nullptr, SHEN_NAME4('T', 'A', 'L', 'K')) ||
        (((int16_t)(partner->currentOpcode)) != CycleOpcode_InitTimedPath && ((int16_t)(partner->currentOpcode)) != CycleOpcode_RideVehiclePath2D) ||
        ((uint8_t)(ryoGetControlMode())) == 3)
        return false;
    talk = &(g_cyclTalkCycle);
    CHAR_GetPosition(ryo, &talk->pos);
    talk->desiredPathYaw = ((int16_t)(charaGetWorldYaw(ryo)));
    difference = ((int16_t)(partner->desiredPathYaw - talk->desiredPathYaw));
    if (difference > 0x4000 || difference < -0x4000) {
        g_bGlobalFlag = 1;
        return false;
    }
    MOTM_SetActive(ryo, 1);
    talk->obj = ryo;
    talk->mot = MOTN_getMOTM(ryo);
    talk->mot->motionFlags &= ~8U;
    talk->u1.u.talkMoveAvoidanceFrames = 0;
    talk->u.trackedMobj = partner;
    talk->currentWaypointPos.x = 1000;
    talk->currentWaypointPos.y = 1000;
    talk->currentWaypointPos.z = 1000;
    talk->workFloat4C = 1.0f;
    bearing = ((int16_t)(ArcTan2Fixed(talk->pos.x - partner->pos.x, talk->pos.z - partner->pos.z)));
    if (((int16_t)(bearing - talk->desiredPathYaw)) > 0)
        talk->u1.u.talkMoveAvoidanceState = 3;
    else
        talk->u1.u.talkMoveAvoidanceState = 2;
    return true;
}

int32_t TALK(Character *ryo) {
    MobjCycle *talk = &(g_cyclTalkCycle);
    MobjCycle *const partner = talk->u.trackedMobj;
    if (partner && partner->obj && CheckIsPointIntersectWith(&partner->pos, nullptr, SHEN_NAME4('T', 'A', 'L', 'K'))) {
        CHAR_GetPosition(ryo, &talk->pos);
        if (UpdateTalkMoveObjectState(&(*talk), 1, 1)) {
            talk->pos.y = MapProbe_UpdateIntersectionStateAtPoint(&talk->pos);
            CHAR_SetWorldYaw(ryo, talk->desiredPathYaw);
            if (MOTI_GetCurrentAnimationId(talk->mot) != talk->activeAnimId)
                MOTI_SetPendingAnimation(talk->mot, talk->activeAnimId);
            MOTI_SetPlaybackRate(talk->mot, talk->baseMoveSpeed);
            if (g_bGlobalFlag)
                CONV_SetCameraEnabled(0);
            return true;
        }
    }
    talk->activeAnimId = talk->moveConfig->motionParamIds[0];
    if (MOTI_GetCurrentAnimationId(talk->mot) != talk->activeAnimId) {
        MOTI_SetPendingAnimation(talk->mot, talk->activeAnimId);
        MOTI_SetPlaybackRate(talk->mot, 1.0f);
    }
    return false;
}

bool SteeringLineHitsMap(float x, float z, float tx, float tz) {
    Vector2 start;
    Vector2 end;
    Vector3 probe;
    float height;
    Vector2 *const a = &start;
    Vector2 *const b = &end;
    bool result = false;
    a->x = x;
    a->y = z;
    b->x = tx;
    b->y = tz;
    if (COLS_TestMapSegment(a, b, MAPCTRL_GetCollisionMask()))
        result = true;
    else {
        probe.x = x;
        probe.z = z;
        probe.y = 1000.0f;
        height = MapProbe_UpdateIntersectionStateAtPoint(&probe);
        probe.x = SHEN_FMA(tx - x, 0.29999999f, x);
        probe.z = SHEN_FMA(tz - z, 0.29999999f, z);
        probe.y = 1000.0f;
        height -= MapProbe_UpdateIntersectionStateAtPoint(&probe);
        height *= height;
        if (height > 0.08999999f)
            result = true;
    }
    return result;
}
void UpdateTalkMoveAnimation(MobjCycle *cycle, int32_t rootMotion) {
    Vector3 position;
    int32_t animation;
    const uint16_t *motionIds;
    Character *const character = cycle->obj;
    MotionInformationWork *const motion = cycle->mot;
    if (!character || !motion || charaHasBlockingTPMRequest(character))
        return;
    MOTM_SetActive(character, rootMotion);
    CHAR_GetPosition(character, &position);
    MOTI_SetPlaybackRate(motion, cycle->baseMoveSpeed);
    animation = cycle->activeAnimId;
    if (MOTI_GetCurrentAnimationId(motion) == animation)
        return;
    motion->activeBasePoseAnimIndex = 7;
    motionIds = cycle->moveConfig->motionParamIds;
    if (animation == motionIds[8] || animation == motionIds[11]) {
        Vector3 delta;
        delta.x = cycle->moveTargetPos.x - position.x;
        delta.z = cycle->moveTargetPos.z - position.z;
        if (SHEN_FMA(delta.x, delta.x, delta.z * delta.z) < 0.03999999f) {
            position.x = cycle->moveTargetPos.x;
            position.z = cycle->moveTargetPos.z;
        } else {
            position.x -= CalculateFixedSine(cycle->desiredPathYaw) * 0.19999999f;
            position.z -= CalculateFixedCosine(cycle->desiredPathYaw) * 0.19999999f;
        }
        charaSubmitAnimationMoveRequest(character, &position, cycle->desiredPathYaw, animation, 1.19999993f);
    } else if (animation == motionIds[0]) {
        charaSubmitMoveRequest(character, &position, cycle->desiredPathYaw, animation, nullptr, 1.19999993f, 6);
    } else {
        freeTalkConv_SetMoveAndFacingConstraint(
            character, &position, cycle->desiredPathYaw, animation, 0, cycle->moveConfig->motionRadiusTimingScalar, 0, cycle->facingConstraintFlag);
    }
}

static void BuildTalkForwardQuad(Vector3 *quad, const Vector3 *pos, int32_t yaw, float length) {
    float cosine;
    float x;
    float z;
    float sine;
    z = pos->z;
    x = pos->x;
    cosine = CalculateFixedCosine(yaw);
    sine = CalculateFixedSine(yaw);
    quad->x = x - cosine;
    quad->y = 0;
    quad->z = z + sine;
    quad++;
    quad->x = x + cosine;
    quad->y = 0;
    quad->z = z - sine;
    quad++;
    x -= length * sine;
    z -= length * cosine;
    quad->x = x + cosine;
    quad->y = 0;
    quad->z = z - sine;
    quad++;
    x -= cosine;
    z += sine;
    quad->x = x;
    quad->y = 0;
    quad->z = z;
}

bool TalkForwardBlocked(MobjCycle *cycle, bool skipPlayer) {
    MobjEntry *entry;
    uint32_t objId;
    Vector3 quad[4];
    Vector3 *const corners = quad;
    BuildTalkForwardQuad(corners, &cycle->pos, cycle->desiredPathYaw, 3.0f);
    if (!skipPlayer && CAME_IsPointInTerrainQuad(&corners[0], &corners[1], &corners[2], &corners[3], &g_cyclePlayerPosition))
        return true;
    objId = cycle->moveConfig->obj_id;
    for (entry = g_SimSetHead; entry; entry = entry->nextDormantProgram) {
        MobjCycle *other = entry->ctx;
        if (other->moveConfig->obj_id == objId || other == cycle->u.trackedMobj)
            continue;
        if (CAME_IsPointInTerrainQuad(&corners[0], &corners[1], &corners[2], &corners[3], &other->pos))
            return true;
    }
    return false;
}

float CalculateCycleRootMotionSpeed(MobjCycle *cycle) {
    const uint16_t animation = cycle->activeAnimId;
    const float frames = ((float)(MOTN_GetFrameCountFromAnimId(animation) - motnGetRootMotionEndMarker(animation)));
    Vector3 end;
    if (frames < 1)
        return 1.0f / 24.0f;
    MOTN_ReadRootPositionAtFrame3D(animation, cycle->moveConfig->anchorGroupCode, frames, &end);
    if (SHEN_FABS(end.z) < 1.1920929e-07f)
        return 1.0f / 24.0f;
    return -(end.z / frames);
}

void ResumeTalkPartner(MobjCycle *walker) {
    int32_t opcode;
    if (walker) {
        opcode = (int16_t)walker->currentOpcode;
        if (opcode == 1 || opcode == 33)
            walker->steeringCommand = CycleSteerCmd_Resume;
    }
}

#endif
