#include "shenmue_dc.h"
#include "s1/cuff_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

const Vector3 kTejoTrackedLift = {0.0f, 100.0f, 0.0f};

#endif
