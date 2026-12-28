#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(__cplusplus)
typedef struct TempTextureDefinition {
    const char *file;
    long textureCount;
} TempTextureDefinition;
#endif
