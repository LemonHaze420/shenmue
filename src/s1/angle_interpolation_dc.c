#include "shenmue_dc.h"
#include "s1/dynamic_animation_dc.h"
#include "s1/task/scen/arguments_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/task/pack_base_dc.h"
#endif
#endif

#include <string.h>
#include "common/float_bits_dc.h"

void Script_InterpolateAndScaleAngles(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const words = ((const uint32_t *)(rawParams));
    const SHEN_BYTE *entry;
    entry = ((const SHEN_BYTE *)(PACK_GetCurrentDYNAChunk()));
    entry = MAPINFO_FindNativeChunk(((shen_name *)(words[4])), ((SHEN_BYTE *)(entry + 8)));
    InterpolateDynamicAnimation(((const int32_t *)(entry + 8)), ((int32_t)(words[0])), ((int32_t)(words[1])), ((Vector3 *)(words[2])),
        ((Vector3i *)(words[3])));
#endif
}
