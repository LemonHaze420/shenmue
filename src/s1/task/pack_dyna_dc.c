#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#else
#include "s1/task/pack_base_dc.h"
#endif

const SHEN_BYTE *PACK_GetCurrentDYNAChunk() {
    PackSlot *const pack = PACK_GetReadyPack();
    if (pack && PACK_IsCacheEnabled())
        return ((const SHEN_BYTE *)(PACK_GetDynamicMapData(pack)));
    return MAPINFO_FindNativeChunk(&PACK_DYNA, MAPCTRL_GetMapInfo());
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void PACK_NoOp_0() {
}
#endif

#endif
