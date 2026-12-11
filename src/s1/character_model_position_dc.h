#if !defined(__cplusplus) && !defined(SHENMUE_S1_CHARACTER_MODEL_POSITION_DC_HPP)
#define SHENMUE_S1_CHARACTER_MODEL_POSITION_DC_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/model_loader_dc.h"
#include "s1/task/char_dc.h"

void MT5_GetNodePosition(Mt5Object *model, int32_t nodeId, Vector3 *position);
void CHAR_GetModelNodeWorldPosition(Character *character, int32_t nodeId, Vector3 *position);

#endif

#endif
