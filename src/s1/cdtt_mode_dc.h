#if !defined(__cplusplus) && !defined(SHENMUE_S1_CDTT_MODE_DC_HPP)
#define SHENMUE_S1_CDTT_MODE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS CDTTMode SHEN_ENUM_BASE(int8_t) {
    None = 0,
    SkipLoadScreenRender = 1,
    Loading = 2,
    Date = 3,
    TitleOrIntroDateSetup = 4,
    GameplayDateSetup = 5,
    SkipLoadScreenRenderAlt = 6
#if SHENMUE_IS_S1
    ,SpecialDate = 7,
    LoadingIndicator = 8
#endif
};


#endif

#endif
