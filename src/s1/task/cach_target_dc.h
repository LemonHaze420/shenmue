#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CACH_TARGET_DC_HPP)
#define SHENMUE_S1_TASK_CACH_TARGET_DC_HPP
#include "s1/task/cach_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void InitializeTargetModeHands();
#if SHENMUE_IS_DEMO
void UpdateEntityPositionRotation();
#endif
int32_t AdjustCameraPositionAndOrientationBasedOnDistance();
int32_t AdvanceCameraRailCurveForFieldOfView();
void SetHelpTokenID();
void GetTargetFingerMidpoint(HandModelWork *hand, Vector3 *position);
#if SHENMUE_IS_DEMO
void ConfigureTargetModeCamera(const Vector3 *eye, const Vector3 *target);
#endif

#endif

#endif
