#include "shenmue_dc.h"
#include "s1/map_info_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/ctrl_dc.h"
#include "s1/task/scrl_dc.h"

int32_t SCRL_ReadEntryOverride(const void * unused) {
    return 0;
}

void MAPINFO_InitializeSceneParameters(int32_t scene, uint32_t area, void *mapInfo) {
    int32_t alternate;
    int32_t count;
    int32_t entryOverride;
    uint32_t horizontalOffset;
    uint32_t verticalOffset;
    int32_t skyNumber;
    MAPINFO_ReadBlockSize(((const float *)(MAPINFO_FindNativeChunk(&MAPINFO_BLKS, mapInfo))));
    {
const int32_t *const mapCount = ((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPR, mapInfo)));
    const char *const mapArea = ((const char *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPP, mapInfo)));
    const int32_t *const mapEntries = ((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPE, mapInfo)));
    alternate = MAPINFO_ReadAlternateMaps(mapEntries);
    {
const char *const areaOverride = MAPINFO_ReadAreaOverride(mapArea);
    count = MAPINFO_ReadMapCount(mapCount);
    DYNM_InitializeMapModels(scene, area, count, areaOverride, alternate);
    MAPINFO_ApplyMapDisable(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_MAPD, mapInfo))));
    MAPINFO_ApplyPreparation(((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_PRER, mapInfo))));
    {
const int32_t *const sky = ((const int32_t *)(MAPINFO_FindNativeChunk(&MAPINFO_SCRL, mapInfo)));
    const float *const vertical = ((const float *)(MAPINFO_FindNativeChunk(&MAPINFO_SCOF, mapInfo)));
    const float *const horizontal = ((const float *)(MAPINFO_FindNativeChunk(&MAPINFO_SHOF, mapInfo)));
    const void *const entry = MAPINFO_FindNativeChunk(&MAPINFO_SCNJ, mapInfo);
    entryOverride = SCRL_ReadEntryOverride(entry);
    horizontalOffset = SCRL_ReadHorizontalOffset(horizontal);
    verticalOffset = SCRL_ReadVerticalOffset(vertical);
    skyNumber = SCRL_ReadSkyNumber(sky);
    ReadSCRL(skyNumber, verticalOffset, horizontalOffset, entryOverride);
    LoadSPR_0(MAPINFO_FindNativeChunk(&MAPINFO_SCLM, mapInfo));

}
}
}
}

#endif
