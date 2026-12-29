#include "shenmue_dc.h"
#include "s1/map_frustum_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
static MapOcclusionColumn s_mapOcclusionColumnStorage[kMapOcclusionColumnCount] = SHEN_ZERO;
MapOcclusionColumn *g_mapOcclusionColumns = s_mapOcclusionColumnStorage;
int32_t g_mapOccluderCount = 0;

#if SHENMUE_IS_S1
void DYNM_SetMapOccluderCount(int32_t value) {
    g_mapOccluderCount = value;
}
#endif

int32_t COLS_GetMapOccluderCount() {
    return g_mapOccluderCount;
}

#if SHENMUE_IS_S1
int32_t COLS_ReturnZero_1() {
    return 0;
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_3() {
}
#endif

#if SHENMUE_IS_S1
int32_t COLS_ReturnOne_0() {
    return 1;
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_4() {
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_5() {
}
#endif

#if SHENMUE_IS_S1
void COLS_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void COLS_NoOp_9() {
}
#endif

#endif
