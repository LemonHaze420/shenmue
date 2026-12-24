#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_MOTION_FILE_HPP)
#define SHENMUE_PLATFORM_DC_MOTION_FILE_HPP

#include "shenmue_dc.h"


#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define SHENMUE_MOTION_FILE_LAYOUT(condition) extern char ShenMotionFileLayoutCheck[1]
#define SHENMUE_MOTION_FILE_CONSTANT static const
#define SHENMUE_MOTION_FILE_INITIALIZER =

SHENMUE_MOTION_FILE_CONSTANT uint8_t kMarkerRecordSizes[28] SHENMUE_MOTION_FILE_INITIALIZER{
    12, 4, 8, 16, 20, 12, 8, 4, 0, 16, 8, 12, 4, 4, 16, 8, 2, 8, 4, 4, 4, 4, 4, 4, 4, 4, 8, 8};
SHENMUE_MOTION_FILE_CONSTANT SHEN_BYTE kEmptyMotionMarkerData[14] SHENMUE_MOTION_FILE_INITIALIZER{
    0
};

struct BaseMotionFile {
    uint32_t handle;
    void *data;
    uint16_t firstAnimation;
    uint16_t endAnimation;
    BaseMotionFile *previous;
    BaseMotionFile *next;
    uint32_t dataSize;
};
SHENMUE_MOTION_FILE_LAYOUT(sizeof(BaseMotionFile) == 0x18);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, data) == 4);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, firstAnimation) == 8);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, endAnimation) == 0xa);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, previous) == 0xc);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, next) == 0x10);
SHENMUE_MOTION_FILE_LAYOUT(offsetof(BaseMotionFile, dataSize) == 0x14);



#undef SHENMUE_MOTION_FILE_LAYOUT_NAME_
#undef SHENMUE_MOTION_FILE_LAYOUT_NAME
#undef SHENMUE_MOTION_FILE_LAYOUT
#undef SHENMUE_MOTION_FILE_CONSTANT
#undef SHENMUE_MOTION_FILE_INITIALIZER


#endif
