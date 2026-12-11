#if !defined(__cplusplus) && !defined(SHENMUE_S1_VENDING_MODEL_DC_HPP)
#define SHENMUE_S1_VENDING_MODEL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/task/char_dc.h"

extern Mt5Object *g_vendingModelNodes[12];
void VEND_Initialize(Character *character, int32_t variant);

#endif

#endif
