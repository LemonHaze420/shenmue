#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_KDAN_HPP)
#define SHENMUE_S1_TASK_KDAN_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct CameraStairGuideEntry {
    float x;
    float y;
    float z;
    uint32_t yawAngle16;
    uint32_t flags;
    int32_t stepCount;
};

struct CameraStairEventEntry {
    uint32_t kind;
    uint32_t guideIndex;
    float probeHalfWidth;
};

struct CameraStairDynamicGuide {
    CameraStairGuideEntry entry;
    uint32_t collisionValue10;
};





#define STAIR_GUIDE_REGION ((shen_name)(SHEN_NAME4('S', 'T', 'I', 'R')))
SHEN_INLINE constexpr float kStairGuideHeightTolerance = 0.39999998f;
SHEN_INLINE constexpr float kStairGuideForwardTolerance = 0.59999996f;
SHEN_INLINE constexpr float kStairGuideStepDistance = 0.29999998f;
SHEN_INLINE constexpr float kStairGuideAngleUnitsPerDegree = 182.04443f;

float CameraStair_GetProbeHalfWidth(uint32_t guideIndex, const CameraStairEventEntry *events);
bool CameraStair_IsPointNearGuide(const Vector3 *position, const Vector3 *guide, int32_t yaw, float halfWidth);
bool Angle16_IsWithinMaxDelta(int32_t angle, int32_t otherAngle, int32_t maxAngle);
int32_t CameraStair_QueryGuideCollision(ScenarioContext *context, uint32_t charaId, uint32_t guideCount, const CameraStairGuideEntry *guides,
    const CameraStairEventEntry *events, uint32_t maxYawDelta);
uint32_t CameraStair_BuildDynamicGuideFromSTIR(ScenarioContext *context, uint32_t charaId, CameraStairDynamicGuide *guide, int32_t maxAngle);
float CameraStair_ApplyGuideFacingCorrection(ScenarioContext *context, uint32_t charaId, uint32_t guideIndex, const CameraStairGuideEntry *guides);

#if SHENMUE_IS_S1
#define STAIR_PRIVATE_REGION ((shen_name)(SHEN_NAME4('P', 'R', 'I', 'V')))
extern int32_t g_playerRawStairGuideEntryId;
extern int32_t g_playerLatchedStairGuideEntryId;
extern int32_t g_playerInStairPrivateVolume;
extern int32_t g_playerStairGuidePairConflict;
int32_t CheckSTIR_case(SHEN_CREF(Vector3) position, uint16_t yaw);
void KDAN_PruneStaleOccupancyEntries();

struct KaidanOccupancyEntry {
    int32_t stairGuideEntryId;
    shen_name charaId;
    MobjCycle *cycle;
    KaidanOccupancyEntry *activeNext;
    KaidanOccupancyEntry *freeNext;
};




extern int32_t g_temporaryKaidanId;
extern int32_t g_playerKaidanGuideActive;
#define TASK_KDAN ((shen_name)(SHEN_NAME4('K', 'D', 'A', 'N')))
#define KAIDAN_EMPTY_CHARACTER ((shen_name)(SHEN_NAME4('N', 'U', 'L', 'L')))
enum { kKaidanOccupancyCapacity = 100 };
extern KaidanOccupancyEntry *g_kaidanOccupancyHead;
extern KaidanOccupancyEntry *g_kaidanFreeListHead;
extern KaidanOccupancyEntry *g_kaidanData;
extern KaidanOccupancyEntry *g_kaidanIterator;
void KDAN_Init();
void KDAN_ResetOccupancy();
void KDAN_AddOccupancy(int32_t guideEntryId, MobjCycle *cycle);
void KDAN_RemoveOccupancy(int32_t guideEntryId, shen_name characterId);
KaidanOccupancyEntry *KDAN_BeginOccupancy();
KaidanOccupancyEntry *KDAN_NextOccupancy();
#endif

#endif

#endif
