#include "shenmue_dc.h"
#include "s1/task/srch_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>

Vector3 g_searchScriptTarget;
uint32_t g_searchScriptTargetYaw;
uint32_t g_searchCameraOffsets[3];

#endif
