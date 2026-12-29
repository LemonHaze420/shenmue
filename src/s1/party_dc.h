#if !defined(__cplusplus) && !defined(SHENMUE_S1_PARTY_DC_HPP)
#define SHENMUE_S1_PARTY_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_navigation_dc.h"

#if SHENMUE_IS_S1
typedef MotionInformationWork PartyMotionWork;
#else
typedef MotionInformationPrefix PartyMotionWork;
#endif
#define COMPONENT_PTMV ((shen_name)(SHEN_NAME4('P', 'T', 'M', 'V')))






extern float g_partyLateralOffset;
extern float g_partyMinimumWalkDistance, g_partyMinimumRunDistance;
extern float g_partyMaximumWalkDistance, g_partyMaximumRunDistance;
extern float g_partyMinimumCameraDistance, g_partyMaximumCameraDistance;
void PTMV_Callback(Character *character, void *data);
void PTMV_RequestAnimation(PartyMotionWork *motion, uint16_t animation, PartyWork *work);
void PTMV_TracePath(PartyWork *work, CollisionQuery *query, const Vector3 *start, const Vector3 *end, float radius);
#if defined(SHENMUE_S1_SHC)
float PTMV_OffsetTrailPoint(PartyWork *work, float lateral, float forward, const Vector3 *position, int32_t yaw, Vector3 *output);
#else
float PTMV_OffsetTrailPoint(PartyWork *work, const Vector3 *position, int32_t yaw, Vector3 *output, float lateral, float forward);
#endif
void PTMV_UpdateSourceTrail(PartyWork *work, float lateral, float forward);
void PTMV_SelectReachableTrail(Character *character, PartyWork *work, int32_t mode);
void PTMV_UpdateCameraSpacing(PartyWork *work);
bool PTMV_UpdateFollowerMotion(Character *character, PartyWork *work, PartyMotionWork *motion);
void PTMV_UpdateOpacity(Character *character, PartyWork *work);
void PTMV_ResetTrail(PartyWork *work);
void Script_ptmvControlTrailFollow(ScenarioContext *context, void *parameters);
void Script_ptmvSetFollowTuning(ScenarioContext *context, void *parameters);

#endif

#endif
