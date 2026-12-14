#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
typedef struct ElevatorModelSource {
    void *modelRoot;
    const char *filename;
    float translation[3];
    short yaw;
    unsigned short retained16;
    unsigned long prefixToken;
    float lockonAngle, yawLimit;
} ElevatorModelSource;

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/elevator_sources_dc_gamejam.inl"
#else
#include "s2/elevator_sources_dc_retail.inl"
#endif
#endif
