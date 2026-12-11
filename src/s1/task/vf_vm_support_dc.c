#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_vm_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/motion_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/vf_collision_dc.h"
#include <errno.h>

const uint32_t kVfHitReactionVoices[8] = {0x1500aaU, 0x1600aaU, 0x1700aaU, 0x1800aaU, 0x1900aaU, 0x1a00aaU, 0x1b00aaU, 0x1500aaU};
const int16_t kVfFollowupYawOffsets[8] = {0, 1024, 2048, 4608, 0, -4608, -2048, -1024};

void shenmue_vf_signed_divmod(int32_t numerator, int32_t denominator, uint32_t *quotient, uint32_t *remainder) {
    *quotient = (uint32_t)SignedDivide(numerator, denominator);
    *remainder = (uint32_t)SignedModulo(numerator, denominator);
}

void shenmue_vf_unsigned_divmod(uint32_t numerator, uint32_t denominator, uint32_t *quotient, uint32_t *remainder) {
    if (!denominator) {
        errno = 0x44e;
        *quotient = 0;
        *remainder = 0;
    } else {
        *quotient = numerator / denominator;
        *remainder = numerator % denominator;
    }
}

uint8_t g_vfStagePathScratch[2][128] = {0};
uint32_t g_vfTerrainProbeResult = 0;
uint16_t g_vfFrameEventTime = 0;

MotionNodeRuntime *vfFindMotionNode(int32_t nodeId, MotionNodeRuntime *nodes) {
    return MOTN_FindNode(nodeId, nodes);
}

float vfGetTerrainContactRadius() {
    float radius = 0.0f;
    if (kVfTerrainContactVolume.radius > radius)
        radius = kVfTerrainContactVolume.radius;
    return radius;
}

int32_t vfFramesUntilKnockbackHeight(FightingMotionWorkPrefix *actor, float threshold) {
    float step;
    float height;
    float velocity;
    float frame;
    if (!(actor->moveFlags & 4U))
        return 0;
    step = actor->knockbackStrength * actor->knockbackStrength * actor->game->knockbackGravityScale - actor->knockbackSlide.y;
    height = actor->u2.cameraPosition.y;
    velocity = actor->moveVelocity.y;
    frame = 0.0f;
    for (;;) {
        velocity -= step;
        height += velocity;
        if (threshold > height && velocity < 0.0f)
            return ((int32_t)(frame));
        frame += 1.0f;
    }
}

bool vfPushCurrentMatrix() {
    return Matrix4x4_Push(nullptr);
}

bool vfHasSkillFlags(uint32_t flags) {
    const uint32_t bank = ((flags & 0x80000000U) ? 2U : 0U) | ((flags & 0x40000000U) ? 1U : 0U);
    return (((uint32_t)(g_playerStats.currentVfSkill[bank])) & flags & 0x3fffffffU) != 0;
}

int32_t vfGetBattleSoundMode() {
    Task *const task = HLib_FindTaskByOrder(9, 1);
    return task && HLib_GetTaskDataForTask(task) ? g_vfBattleSoundMode : 0;
}

void vfMarkStageObjectHit(FightingMotionWorkPrefix *actor) {
    vfSetStageObjectHit(actor->stageHitObjectIndex, actor->character);
}

void vfThrowHitStageObject(FightingMotionWorkPrefix *actor) {
    vfThrowStageObject(actor->stageHitObjectIndex, actor->facingAngle);
}

void vfBeginKnockbackRootMotion(FightingMotionWorkPrefix *actor) {
    if (!(actor->moveFlags & 4U)) {
        actor->u1.position.y = actor->u2.cameraPosition.y;
        if (!(actor->skipAlignment & 1U)) {
            actor->u1.position.x = actor->u2.cameraPosition.x;
            actor->u1.position.z = actor->u2.cameraPosition.z;
        }
    }
    actor->moveFlags |= 0xcU;
    actor->u10.cameraStateFlags |= 0x10U;
    actor->motion->motionFlags |= 0x400U;
}

#endif
