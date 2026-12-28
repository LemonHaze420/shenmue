#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(__cplusplus)
typedef struct NativeMoveName {
    const char *name, *ruby;
    short group;
} NativeMoveName;

typedef struct NativeMoveRecord {
    unsigned long skillFlag;
    unsigned short motion, alternateMotion;
    unsigned char parameters[4];
} NativeMoveRecord;
#endif
