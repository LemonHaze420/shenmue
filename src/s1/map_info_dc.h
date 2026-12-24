#if !defined(__cplusplus) && !defined(SHENMUE_S1_MAP_INFO_DC_HPP)
#define SHENMUE_S1_MAP_INFO_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include "s1/model_loader_dc.h"
SHEN_INLINE constexpr shen_name MAPINFO_BLKS = SHEN_NAME4('B', 'L', 'K', 'S');
SHEN_INLINE constexpr shen_name MAPINFO_MAPR = SHEN_NAME4('M', 'A', 'P', 'R');
SHEN_INLINE constexpr shen_name MAPINFO_MAPP = SHEN_NAME4('M', 'A', 'P', 'P');
SHEN_INLINE constexpr shen_name MAPINFO_MAPE = SHEN_NAME4('M', 'A', 'P', 'E');
SHEN_INLINE constexpr shen_name MAPINFO_MAPD = SHEN_NAME4('M', 'A', 'P', 'D');
SHEN_INLINE constexpr shen_name MAPINFO_PRER = SHEN_NAME4('P', 'R', 'E', 'R');
SHEN_INLINE constexpr shen_name MAPINFO_SCLM = SHEN_NAME4('S', 'C', 'L', 'M');
#define MAP_MODEL_DATA ((shen_name)(SHEN_NAME4('M', 'A', 'P', ' ')))
SHEN_INLINE constexpr shen_name MAPINFO_MAPT = SHEN_NAME4('M', 'A', 'P', 'T');
extern uint32_t g_mapAreaOverrideId;
extern int32_t g_alternateMapIds[32];
void DYNM_LoadLooseMap(PakChunkHeader *data, int32_t index);
void LoadMapModels(int32_t lastIndex, const char *directory);
void LoadAlternateMapModels(const char *directory);
void ReadMAPR(const char *directory, const char *filename, int32_t index);
void MAPINFO_ApplyPreparation(const int32_t *chunk);
void MAPINFO_ApplyMapDisable(const int32_t *chunk);
int32_t MAPINFO_ReadMapCount(const int32_t *chunk);
const char *MAPINFO_ReadAreaOverride(const char *chunk);
int32_t MAPINFO_ReadAlternateMaps(const int32_t *chunk);
SHEN_INLINE constexpr shen_name MAPINFO_SCRL = SHEN_NAME4('S', 'C', 'R', 'L');
SHEN_INLINE constexpr shen_name MAPINFO_SCOF = SHEN_NAME4('S', 'C', 'O', 'F');
SHEN_INLINE constexpr shen_name MAPINFO_SHOF = SHEN_NAME4('S', 'H', 'O', 'F');
SHEN_INLINE constexpr shen_name MAPINFO_SENT = SHEN_NAME4('S', 'E', 'N', 'T');
int32_t SCRL_ReadSkyNumber(const int32_t *chunk);
uint32_t SCRL_ReadVerticalOffset(const float *chunk);
uint32_t SCRL_ReadHorizontalOffset(const float *chunk);
int32_t SCRL_ReadEntryOverride(const void *chunk);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/dynamic_map_dc.h"

SHEN_INLINE constexpr shen_name MAPINFO_SCNJ = SHEN_NAME4('S', 'C', 'N', 'J');
#define MAP_PREPARATION ((shen_name)(SHEN_NAME4('P', 'R', 'E', 'R')))

struct DynamicMapStaticTransform {
    int32_t enabled;
    int32_t sourceMapSlot;
    Vector3 position;
    int32_t yaw;
    int32_t field18;
};



extern DynamicMapStaticTransform g_dynamicMapStaticTransforms[32];

void DYNM_ResetStaticTransform(DynamicMapStaticTransform *transform);
void DYNM_SetStaticTransformSource(int32_t source, int32_t index);
void DYNM_SetStaticTransformEnabled(int32_t enabled, int32_t index);
void DYNM_SetStaticTransformPosition(const Vector3 *position, int32_t index);
void DYNM_SetStaticTransformYaw(int32_t yaw, int32_t index);
void DYNM_ResetAuxiliary();
void DYNM_InitializeMapModels(int32_t scene, uint32_t area, int32_t lastIndex, const char *areaOverride, int32_t alternate);
uint32_t MT5_CountPreparationBytes(Mt5Object *node, uint32_t bytes);
SHEN_BYTE *MT5_BindPreparation(Mt5Object *node, SHEN_BYTE *data);
void *MT5_AllocatePreparation(Mt5Object *node);
void PACK_EnsureMapPreparationStorage(int16_t index);
void PACK_EnsureAllMapPreparationStorage();
void MT5_ClearPreparation(Mt5Object *node);
void MT5_PrelightNodeTree(Mt5Object *node);
void MT5_PrelightModel(Mt5Object *node);
void DYNM_GetStaticTransformPosition(Vector3 *position, int16_t index);
void DYNM_PrepareMapLighting(int32_t index);
void DYNM_PrepareAllMapLighting();
void DYNM_ClearMapPreparation(int32_t index);
void DYNM_ClearAllMapPreparation();
void DYNM_ClearAllocatedMapPreparation(int32_t index);
void DYNM_ClearAllAllocatedMapPreparation();
void MAPINFO_ReadBlockSize(const float *chunk);
void ReadSCRL(int32_t sky, uint32_t vertical, uint32_t horizontal, int32_t entryOverride);
PackModel *DYNM_GetMapAsset(int16_t index);
int32_t DYNM_GetOcclusionEnabled(int16_t index);
int32_t DYNM_GetRenderEnabled(int16_t index);
float DYNM_GetMapHeight(int16_t index);
void DYNM_SetMapHeight(float height, int32_t index);
void DYNM_GetMapPosition(Vector3 *position, int16_t index);
int32_t DYNM_GetMapYaw(int16_t index);
int32_t DYNM_GetSceneObjectCount(int16_t index);
void DYNM_SetSceneObjectCount(int32_t count, int32_t index);
DynamicMapClipCellRun *DYNM_GetClipCellPointers(int16_t index);
void DYNM_SetClipCellPointers(DynamicMapClipCellRun *runs, int32_t index);
DynamicMapClipRecord **DYNM_GetSceneObjectData(int16_t index);
void DYNM_SetSceneObjectData(DynamicMapClipRecord **records, int32_t index);
int32_t DYNM_GetStaticSceneMode(int16_t index);
int32_t DYNM_GetDebugDrawFlag(int16_t index);
int32_t DYNM_GetStaticRecordCount(int16_t index);
void DYNM_SetStaticRecordCount(int32_t count, int16_t index);
int32_t DYNM_GetDynamicRecordCount(int16_t index);
void DYNM_SetDynamicRecordCount(int32_t count, int16_t index);
int32_t DYNM_GetCategory16Count(int16_t index);
void DYNM_SetCategory16Count(int32_t count, int16_t index);
int32_t DYNM_GetCategory8Count(int16_t index);
void DYNM_SetCategory8Count(int32_t count, int16_t index);
int32_t DYNM_GetCategory12Count(int16_t index);
void DYNM_SetCategory12Count(int32_t count, int16_t index);
int32_t DYNM_GetCategory4Count(int16_t index);
void DYNM_SetCategory4Count(int32_t count, int16_t index);
int32_t DYNM_GetStaticTransformRetainedControl(int16_t index);
void DYNM_SetStaticTransformRetainedControl(int32_t value, int32_t index);
int32_t DYNM_GetStaticTransformEnabled(int16_t index);
int32_t DYNM_GetStaticTransformYaw(int16_t index);
int32_t DYNM_GetStaticTransformSource(int16_t index);
void DYNM_SetMapBlockSize(float size);
float DYNM_GetMapBlockScale();

#endif

#endif
