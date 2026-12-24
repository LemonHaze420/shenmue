#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const char *shadowModelTokens[7] = {
#include "s2/shadow_model_tokens.inc"
};
#endif
