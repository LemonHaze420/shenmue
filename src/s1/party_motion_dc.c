#include "shenmue_dc.h"
#include "s1/party_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/party_animation_dc.inc"

#include "s1/party_follower_dc.inc"

#include "s1/party_camera_dc.inc"
#endif

#endif
