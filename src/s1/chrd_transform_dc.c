#include "shenmue_dc.h"
#include "s1/chrd_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"

void CHRD_InitializeMapChunk(const shen_name *tag, uint32_t entry) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CHRT_Parse(MAPINFO_FindNativeChunk(tag, control->mapInfo) + 8, entry, *tag);
}

#if SHENMUE_IS_S1
CharacterIdTransform *CHRD_GetLocalPosition(int32_t index) {
#else
CharacterNodePrefix *CHRD_GetLocalPosition(int16_t index) {
#endif
    MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(MapControlCharacterId)));
#if SHENMUE_IS_S1
    return ((CharacterIdTransform *)(((SHEN_BYTE *)(&control->characterIdTable[0])) + offset));
#else
    return ((CharacterNodePrefix *)(((SHEN_BYTE *)(&control->characterIdTable[0])) + offset));
#endif
}

#if SHENMUE_IS_S1
int32_t CHRD_GetTransformIndex(const CharacterNode *node) {
#else
int32_t CHRD_GetTransformIndex(const CharacterNodePrefix *node) {
#endif
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const uintptr_t begin = ((uintptr_t)(&control->characterIdTable[0]));
    if (((uintptr_t)(node)) < begin || ((uintptr_t)(node)) >= begin + sizeof(control->characterIdTable))
        return -1;
    return ((int32_t)((((uintptr_t)(node)) - begin) / sizeof(MapControlCharacterId)));
}

#endif
