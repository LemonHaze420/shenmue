#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef struct ExtraTelopDefinition {
    const char *text, *spriteName;
    short glyphSize;
} ExtraTelopDefinition;

#include "s2/extra_telop_data_dc_retail.inl"
#endif
