#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VFCL_HPP)
#define SHENMUE_S1_TASK_VFCL_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1
typedef FightingMotionWork VFActor;
extern const SHEN_ARRAY(uint32_t, 44, kVFMoveCategoryMasks);
#else
struct VFActor;
#endif

#pragma pack(push, 1)

struct VFCLTaskData {
    uint32_t name;
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    uint32_t reserved04;
#endif
    VFMAData *owner;
    VFActor *defender;
    VFActor *attacker;
    uint32_t flags;
    uint32_t contactType;
    uint32_t maskA;
    uint32_t maskB;
    float slideScale;
    float stickScale;
    uint32_t attackerMask;
    uint32_t defenderMask;
    float penetration;
    float specialPenetration;
    float separationLength;
    Vector3 separation;
    Vector3 previousContact[6];
    Vector3 currentContact[6];
    uint32_t terrainOverlapFlags[6];
    uint32_t ringContactFlags[6];
    Vector2 contactDisplacement[6];
};
enum SHEN_ENUM_CLASS VFParticipant SHEN_ENUM_BASE(int8_t) { Main = 1, Sub = 2 };

struct VFCLParticipantTmp {
    VFParticipant type;
    int8_t index;
    uint8_t link;
    uint8_t reserved03;
#if !(SHENMUE_IS_DC && SHENMUE_IS_S1)
    int32_t cba;
#endif
    union {
        void *fcmg;
        VFActor *actor;
    } u;
    float x;
    float z;
};
#pragma pack(pop)

static constexpr float kVFContactRadius = 0.89999998f;
static constexpr Vector3 kVFContactRootOffset = {0.0f, -0.265f, 0.0f};
enum { kVFContactRootNode = 0 };

enum SHEN_ENUM_CLASS VFCLPhase SHEN_ENUM_BASE(int32_t) { BroadPhase = 0, AttackDefense = 1 };

struct VFContactConfig {
    uint32_t maskA;
    uint32_t maskB;
    float slideScale;
    float stickScale;
};

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_VF_CONTACT_OWNER)
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
SHEN_INLINE
#endif
constexpr SHEN_ARRAY(VFContactConfig, 7, kVFContactConfigurations) = {SHEN_ARRAY_BEGIN{0xffffffffU, 0xffffffffU, 0.5f, 0.5f},
    {0xffffffffU, 0xffffffffU, 0.0f, 1.0f}, {0xffffffffU, 0xffffffffU, 1.0f, 0.0f}, {0x202U, 0x202U, 0.0f, 1.0f}, {0x202U, 0x202U, 1.0f, 0.0f},
    {0xffffffffU, 0xffffffffU, 0.0f, 1.0f}, {0xffffffffU, 0xffffffffU, 1.0f, 0.0f} SHEN_ARRAY_END};
#endif

void vfclAdjustForSlideAndStick(VFCLTaskData *context);

void vfclPrepareContact(VFCLTaskData *context, uint8_t aIndex, uint8_t bIndex);
int32_t vfResolveAttackOrPush(VFCLParticipantTmp *participants, int self, int other);
void vfResolveMutualPush(VFCLParticipantTmp *participants, int entityA, int entityB);
void vfclFindContactType(VFCLTaskData *context);
void vfclComputePenetrationAndOverlap(VFCLTaskData *context, VFActor *defender, VFActor *attacker);
void vfclResolveHitVsHitOutcome(VFCLTaskData *context, uint8_t entityA, uint8_t entityB);
void vfBuildContactsAndResolvePushOrHit(VFCLTaskData *context, VFCLParticipantTmp *participants, int participantLen, VFCLPhase phase);
void vfclEnforceRingBoundary(VFCLTaskData *context);
void vfclAdjustToGroundOrSlope(VFCLTaskData *context);
void vfResolveTerrainColi(VFCLTaskData *context);

void vfUpdateStageObjects(VFMAData *game);
VFMAData *vfclResolvePairedContactDrift(VFMAData *game);
void check_radius_intersections();
void barelyUsed(VFMAData *game);

Task *EnqueueVFCL(VFMAData *game);
void GetTransformAndTransformVector3(VFActor *actor);
void VFCL_Callback(TaskData *taskData);

#endif
