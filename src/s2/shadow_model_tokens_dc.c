#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char *shadowModelTokens[7] = {
#include "s2/shadow_model_tokens.inc"
};
#endif
