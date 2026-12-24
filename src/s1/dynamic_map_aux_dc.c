#include "shenmue_dc.h"
#include "s1/dynamic_map_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"

void DYNM_ReleaseAuxiliary(int32_t index) {
    if (g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)
        HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapAuxiliary[(int16_t)(index)].clipCells)));
    if (g_dynamicMapAuxiliary[(int16_t)(index)].pathData)
        HLib_FreeTaskDataDefault(((TaskData *)(g_dynamicMapAuxiliary[(int16_t)(index)].pathData)));
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCells = nullptr;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellCount = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].clipCellsReady = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].pathCellCount = 0;
    g_dynamicMapAuxiliary[(int16_t)(index)].pathData = nullptr;
}

void DYNM_InitializeAuxiliary() {
    int32_t index;
    DynamicMapAuxiliary *slot = g_dynamicMapAuxiliary;
    for (index = 0; index < 32; ++index) {
        slot->clipCells = nullptr;
        slot->clipCellCount = 0;
        slot->clipCellsReady = 0;
        ++slot;
    }
}

void DYNM_SetClipCells(DynamicMapClipCell *cells, int16_t index) {
    g_dynamicMapAuxiliary[index].clipCells = cells;
}

DynamicMapClipCell *DYNM_GetClipCells(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCells;
}

void DYNM_SetClipCellCount(int32_t count, int16_t index) {
    g_dynamicMapAuxiliary[index].clipCellCount = count;
}

int32_t DYNM_GetClipCellCount(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCellCount;
}

void DYNM_SetClipCellsReady(int32_t enabled, int16_t index) {
    if (!g_dynamicMapAuxiliary[index].clipCells) {
        g_dynamicMapAuxiliary[index].clipCellsReady = 0;
        return;
    }
    g_dynamicMapAuxiliary[index].clipCellsReady = enabled;
}

int32_t DYNM_GetClipCellsReady(int16_t index) {
    return g_dynamicMapAuxiliary[index].clipCellsReady;
}

void DYNM_SetAllClipCellsReady(int32_t enabled) {
    int32_t index;
    for (index = 0; index < 32; ++index)
        DYNM_SetClipCellsReady(enabled, ((int16_t)(index)));
}

void DYNM_SetDynamicCellRuns(DynamicMapClipCellRun *runs, int16_t index) {
    g_dynamicMapAuxiliary[index].pathData = runs;
}

DynamicMapClipCellRun *DYNM_GetDynamicCellRuns(int16_t index) {
    return ((DynamicMapClipCellRun *)(g_dynamicMapAuxiliary[index].pathData));
}

void DYNM_SetDynamicCellRunCount(int32_t count, int16_t index) {
    g_dynamicMapAuxiliary[index].pathCellCount = count;
}

int32_t DYNM_GetDynamicCellRunCount(int16_t index) {
    return g_dynamicMapAuxiliary[index].pathCellCount;
}

#endif
