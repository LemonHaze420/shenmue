#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(__cplusplus)
typedef struct InventoryItemDefinition {
    unsigned short icon;
    unsigned short id;
    short minimumDistance;
    short maximumDistance;
    const char *model;
    const char *label;
    unsigned long flags;
} InventoryItemDefinition;
#endif
