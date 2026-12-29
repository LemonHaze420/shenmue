#ifndef SHENMUE_S1_NAME_DC_H
#define SHENMUE_S1_NAME_DC_H

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
#include "common/types_dc.h"

union ShenNameBytes {
    shen_name value;
    int32_t signedValue;
    char bytes[4];
};
#endif

#endif
