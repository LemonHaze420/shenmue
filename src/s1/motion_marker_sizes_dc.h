#ifndef SHENMUE_S1_MOTION_MARKER_SIZES_DC_H
#define SHENMUE_S1_MOTION_MARKER_SIZES_DC_H

#include <stdint.h>

#if !defined(SHENMUE_S1_SHC)
static
#endif
const uint8_t kMarkerRecordSizes[] = {
    12, 4, 8, 16, 20, 12, 8, 4, 0, 16, 8, 12, 4, 4, 16, 8, 2, 8, 4, 4, 4, 4, 4, 4, 4, 4, 8, 8,
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    4,
#endif
};

#endif
