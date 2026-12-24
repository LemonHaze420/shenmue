#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scen/scen_dc.h"

void Script_GetHighestCollisionBelow(ScenarioContext *context, void *rawParams) {
    float height;
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)))));
    COLS_FindHighestLocalHeight(*((const Vector3 *const *)((const uint32_t *)(rawParams) + 1)), 0.099999994f, 0.099999994f, &(height));
    SCEN_WriteAccumulatorFloat(context, height);
}

#endif
