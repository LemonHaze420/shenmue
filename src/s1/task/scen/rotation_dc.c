#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/motion_dc.h"

float PickTurnAnimation(Character *character, int32_t yaw, const uint16_t *motionData, uint32_t flags);

int32_t AssignFacingMotion(Character *character, int32_t yaw, float turnRate, uint32_t flags, const uint16_t *motionData);

#endif
