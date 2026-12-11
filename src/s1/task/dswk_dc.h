#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DSWK_DC_HPP)
#define SHENMUE_S1_TASK_DSWK_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/dswk_base_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

SHEN_INLINE constexpr float kDoorEmptyMetric = 9999999.0f;
void DSWK_ResetEntries(DSWK_t *work);
void DSWK_ResetCandidates(DSWK_t *work);

#if SHENMUE_IS_S1
void DSWK_PublishCandidates(DSWK_t *work);
int32_t DSWK_ResolveNearestApproach(Vector3 *position, int32_t *yaw);
int32_t DSWK_QueryDoorLine(const Vector3 *start, const Vector3 *end);
extern DSWKDoorEntry *g_doorSelectedEntry;
extern DSWK_t *g_doorSelectedWork;
extern const Vector3 *g_doorSelectedPosition;
extern float g_doorSelectedMetric;
int32_t DSWK_ComputeApproachPoint(const MapObjectRecord *record, const DoorResourceDescriptor *resource, Vector3 *output);
float DSWK_ResolveApproachPointAndSide(const MapObjectRecord *record, const DoorResourceDescriptor *resource, const Vector3 *source, Vector3 *output);
void DSWK_ComputeApproachForMetric(const MapObjectRecord *record, const DoorResourceDescriptor *resource, const Vector3 *source, Vector3 *output);
void DSWK_UpdateEntryMetrics(DSWK_t *work, const Vector3 *actor, const Vector3 *eye, int32_t cameraYaw, int32_t actorYaw, int32_t initialize);
void DSWK_InsertCandidates(DSWK_t *work);
int32_t DSWK_FindBestCandidate(DSWK_t *work, float threshold);
int32_t DSWK_ComputeCandidateApproachPose(DSWK_t *work, int32_t candidate, Vector3 *position, int32_t *yaw);
int32_t DSWK_ComputeDoorApproachPose(int32_t candidate, Vector3 *position, int32_t *yaw);
int32_t DSWK_FindFreeRequest(const DSWK_t *work);
int32_t DSWK_BeginDoorRequest(uint32_t actorId, int32_t door);
int32_t DSWK_BeginNearestDoorRequest(uint32_t actorId, const Vector3 *position, int32_t motionId);
int32_t DSWK_RequestDoor(DSWK_t *work, uint32_t actorId, int32_t door, int32_t variant, int32_t *candidate);
void DSWK_ProcessRequests(DSWK_t *work);
int32_t DSWK_GetRequestState(int32_t index);
int32_t DSWK_FindMapObject(const DSWK_t *work, int32_t doorIndex, int32_t kind);
int32_t DSWK_FindNearestCandidate(const DSWK_t *work, const Vector3 *position);
#endif

#if SHENMUE_IS_DEMO
void DSWK_UpdateEntryMetrics(DSWK_t *work, const Vector3 *actor, int32_t cameraYaw, int32_t actorYaw, int32_t initialize);
int32_t DSWK_ResolveNearestApproach(Vector3 *position, int32_t *yaw);
int32_t DSWK_FindNearestCandidate(const DSWK_t *work, const Vector3 *position);
int32_t DSWK_FindMapObject(const DSWK_t *work, int32_t doorIndex, int32_t kind);
void DSWK_RefreshCandidates(DSWK_t *work);
void DSWK_InsertCandidates(DSWK_t *work);
void DSWK_PublishCandidates(DSWK_t *work);
void DSWK_ProcessRequests(DSWK_t *work);
int32_t DSWK_GetRequestState(int32_t index);
int32_t DSWK_BeginNearestDoorRequest(uint32_t actorId, const Vector3 *position);
int32_t DSWK_QueryDoorLine(const Vector3 *start, const Vector3 *end);

#endif

#endif

#endif
