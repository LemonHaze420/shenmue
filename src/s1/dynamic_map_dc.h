#if !defined(__cplusplus) && !defined(SHENMUE_S1_DYNAMIC_MAP_DC_HPP)
#define SHENMUE_S1_DYNAMIC_MAP_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
#include "s1/model_loader_dc.h"

int32_t MT5_TestPrimaryClipSphere(const Vector3 *position, float radius);
#define MT5_TestMotionClipSphere MT5_TestPrimaryClipSphere
int32_t MT5_IsSphereWithinDistance(const Vector3 *position, float radius, float distance);

#define MAP_CLIP ((shen_name)(SHEN_NAME4('C', 'L', 'I', 'P')))
#define MAP_STATIC_CELLS ((shen_name)(SHEN_NAME4('A', 'C', 'P', 'H')))
#define MAP_STATIC_RECORDS ((shen_name)(SHEN_NAME4('A', 'C', 'P', 'D')))
#define MAP_DYNAMIC_CELLS ((shen_name)(SHEN_NAME4('D', 'A', 'N', 'G')))
enum { kMapClipCellEnd = 0x5fff };
enum { kMapClipAlwaysVisible = 0x4fff };

struct MapMeshPrefix {
    uint32_t flags;
    void *vertices;
    int32_t vertexCount;
    uint16_t *commands;
    Vector3 centre;
    float radius;
};
struct DynamicMapClipRecord {
    Vector3 position;
    float radius;
    int16_t cellX;
    int16_t cellZ;
    Mt5Object *node;
    int32_t category;
    float maxScale;
};
struct DynamicMapClipCellRun {
    int16_t cellX;
    int16_t cellZ;
    int32_t count;
    int32_t firstIndex;
};
struct DynamicMapEntry {
    int32_t renderEnabled;
    DynamicMapClipRecord *clipRuntime;
    int32_t sourceKind;
    PackModel *mapAsset;
    int32_t sceneObjectCount;
    DynamicMapClipCellRun *clipCellPointers;
    DynamicMapClipRecord **sceneObjectData;
    Vector3 position;
    int32_t yaw;
    int32_t staticSceneMode;
    int32_t debugDrawFlag;
    int32_t occlusionEnabled;
    int32_t clipMetrics[6];
    void *preparation;
};
struct DynamicMapClipCell {
    Vector3 position;
    float radius;
};
struct DynamicMapAuxiliary {
    DynamicMapClipCell *clipCells;
    int32_t clipCellCount;
    int32_t clipCellsReady;
};










extern DynamicMapEntry g_dynamicMapSlots[32];
extern DynamicMapAuxiliary g_dynamicMapAuxiliary[32];
extern float g_mapBlockScale;
extern DynamicMapClipRecord *g_clipRecords;
extern int32_t g_clipRecordCount;
extern int32_t g_dynamicClipRecordCount;
extern int32_t g_category4Count;
extern int32_t g_category8Count;
extern int32_t g_category12Count;
extern int32_t g_category16Count;
extern int16_t g_staticClipCells[256][2];
extern float g_activeBlockScale;
extern MapMeshPrefix *g_activeMapMesh;
extern DynamicMapClipRecord *g_activeClipRecord;
extern Matrix4x4 g_dynamicClipTransform;
extern float g_mapClipCellX;
extern float g_mapClipCellZ;
extern float g_mapClipMaxScale;
extern int16_t g_mapClipCellCoordinates[2];
extern int32_t g_objeCameraYaw;
extern float g_CurrLODDistance_0;
extern float g_CurrLODDistance_2;
extern float g_objectHorizontalCullTangent;
extern float g_objectVerticalCullTangent;
extern Vector4 g_modelClipParameters;

int32_t DYNM_AllocateMapSlot();
int32_t DYNM_FindMapSlot(PackModel *model);
void DYNM_ReleaseMapSlot(int32_t index);
void DYNM_ReleaseAuxiliary(int32_t index);
void DYNM_SetMapModel(int32_t index, PackModel *model);
Mt5Object *DYNM_GetMapModel(int16_t index);
DynamicMapClipRecord *DYNM_GetClipRecords(int16_t index);
void DYNM_SetClipRecords(DynamicMapClipRecord *records, int32_t index);
void DYNM_SetMapAsset(PackModel *model, int32_t index);
void DYNM_ResetSlot(DynamicMapEntry *slot);
void DYNM_SetRenderEnabled(int32_t value, int32_t index);
void DYNM_SetStaticSceneMode(int32_t value, int32_t index);
void DYNM_SetDebugDrawFlag(int32_t value, int32_t index);
void DYNM_SetOcclusionEnabled(int32_t value, int32_t index);
void DYNM_SetClipCellsReady(int32_t value, int32_t index);
void DYNM_SetAllClipCellsReady(int32_t value);
void DYNM_SetMapPosition(const Vector3 *position, int32_t index);
void DYNM_SetMapYaw(int32_t yaw, int32_t index);
void DYNM_UpdateCameraState();
float MT5_SetClipParameters(float primaryDistance, float secondaryDistance, float horizontalTangent, float verticalTangent);
void DYNM_CountClipRecords(Mt5Object *node);
void DYNM_AddClipCell(int16_t x, int16_t z);
void DYNM_PrioritizeAlwaysVisibleCell(int32_t count, int16_t (*cells)[2]);
void DYNM_BuildClipRecords(Mt5Object *node);
void DYNM_FinalizeClipCells(int32_t index);
void BuildMapPackClipRuntimeTables(Mt5Object *model, int32_t index);
int32_t hmdlSetCommandFlags(MapMeshPrefix *mesh, uint32_t mask, uint32_t flags);
void hmdlNormalizeNodeCommandHeaders(Mt5Object *node);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/map_prelight_dc.h"

#if defined(SHENMUE_S1_SHC)
int32_t MT5_TestMotionClipSphere(const Vector3 *position, float radius);
#else
#define MT5_TestMotionClipSphere MT5_TestPrimaryClipSphere
#endif
int32_t MT5_TestPrimaryClipSphere(const Vector3 *position, float radius);
int32_t MT5_TestSecondaryClipSphere(const Vector3 *position, float radius);
int32_t MT5_IsSphereWithinDistance(const Vector3 *position, float radius, float distance);

#define MAP_PREPARATION ((shen_name)(SHEN_NAME4('P', 'R', 'E', 'R')))
#define MAP_CLIP ((shen_name)(SHEN_NAME4('C', 'L', 'I', 'P')))
#define MAP_STATIC_CELLS ((shen_name)(SHEN_NAME4('A', 'C', 'P', 'H')))
#define MAP_STATIC_RECORDS ((shen_name)(SHEN_NAME4('A', 'C', 'P', 'D')))
#define MAP_DYNAMIC_CELLS ((shen_name)(SHEN_NAME4('D', 'A', 'N', 'G')))
#define MAP_DYNAMIC_RUNS ((shen_name)(SHEN_NAME4('D', 'A', 'P', 'H')))
#define MAP_STATIC_CELL_TEMP ((shen_name)(SHEN_NAME4('C', 'T', 'M', 'P')))
#define MAP_DYNAMIC_CELL_TEMP ((shen_name)(SHEN_NAME4('D', 'T', 'M', 'P')))
enum { kMapClipCellEnd = 0x5fff };
enum { kMapClipAlwaysVisible = 0x4fff };

struct MapMeshPrefix {
    uint32_t flags;
    void *vertices;
    int32_t vertexCount;
    uint16_t *commands;
    Vector3 centre;
    float radius;
};
struct DynamicMapClipRecord {
    Vector3 position;
    float radius;
    int16_t cellX;
    int16_t cellZ;
    Mt5Object *node;
    int32_t category;
    float maxScale;
};
struct DynamicMapClipCellRun {
    int16_t cellX;
    int16_t cellZ;
    int32_t count;
    int32_t firstIndex;
};
struct DynamicMapClipCell {
    Vector3 position;
    float radius;
};
struct DynamicMapEntry {
    int32_t renderEnabled;
    DynamicMapClipRecord *clipRuntime;
    int32_t sourceKind;
    PackModel *mapAsset;
    int32_t sceneObjectCount;
    DynamicMapClipCellRun *clipCellPointers;
    DynamicMapClipRecord **sceneObjectData;
    Vector3 position;
    int32_t yaw;
    int32_t staticSceneMode;
    int32_t debugDrawFlag;
    int32_t occlusionEnabled;
    int32_t clipMetrics[6];
    void *preparation;
    int32_t preparationReady;
    float lightingOverride01;
    int32_t drawState;
};
struct DynamicMapStaticTransform {
    int32_t enabled;
    int32_t sourceMapSlot;
    Vector3 position;
    int32_t yaw;
    int32_t retainedControl;
};
struct DynamicMapLodSnapshot {
    uint32_t renderEnabledMask;
    uint32_t occlusionEnabledMask;
    uint32_t clipCellsReadyMask;
    float primaryDistance;
    float secondaryDistance;
    float tertiaryDistance;
};

struct DynamicMapAuxiliary {
    DynamicMapClipCell *clipCells;
    int32_t clipCellCount;
    int32_t clipCellsReady;
    int32_t pathCellCount;
    void *pathData;
};




















extern DynamicMapEntry g_dynamicMapSlots[32];
extern DynamicMapStaticTransform g_dynamicMapStaticTransforms[32];
extern DynamicMapLodSnapshot g_dynamicMapLodSnapshot;
extern DynamicMapAuxiliary g_dynamicMapAuxiliary[32];
extern float g_mapBlockScale;
extern float g_configuredMapBlockScale;
extern int32_t g_mapViewYaw;
extern float g_mapPrimaryClipDistance;
extern DynamicMapClipRecord *g_clipRecords;
extern int32_t g_clipRecordCount;
extern int32_t g_dynamicClipRecordCount;
extern int32_t g_staticClipCellCount;
extern int32_t g_dynamicClipCellCount;
extern int32_t g_category4Count;
extern int32_t g_category8Count;
extern int32_t g_category12Count;
extern int32_t g_category16Count;
extern int16_t (*g_staticClipCells)[2];
extern int16_t (*g_dynamicClipCells)[2];
extern float g_activeBlockScale;
extern MapMeshPrefix *g_activeMapMesh;
extern DynamicMapClipRecord *g_activeClipRecord;
extern Matrix4x4 g_dynamicClipTransform;
extern float g_mapClipCellX;
extern float g_mapClipCellZ;
extern float g_mapClipMaxScale;
extern int16_t g_mapClipCellCoordinates[2];

int32_t DYNM_AllocateMapSlot();
int32_t DYNM_FindMapSlot(PackModel *model);
void DYNM_ReleaseMapSlot(int32_t index);
void DYNM_BindMapModel(int32_t index, PackModel *model);
void DYNM_SetMapModel(int32_t index, PackModel *model);
void DYNM_TransferRenderEnabledMask(bool apply);
void DYNM_TransferClipCellsReadyMask(bool apply);
void CAME_ExecuteLodSnapshotCommand(int32_t command);
void DYNM_ResetLodSnapshot();
void DYNM_LoadMapScene(int32_t scene, uint32_t area, void *mapInfo);
Mt5Object *DYNM_GetMapModel(int16_t index);
DynamicMapClipRecord *DYNM_GetClipRecords(int16_t index);
void DYNM_SetClipRecords(DynamicMapClipRecord *records, int32_t index);
void DYNM_SetMapAsset(PackModel *model, int32_t index);
void DYNM_ResetSlot(DynamicMapEntry *slot);
void DYNM_ResetStaticTransform(DynamicMapStaticTransform *transform);
void DYNM_InitializeAuxiliary();
void DYNM_ReleaseAuxiliary(int32_t index);
int32_t DYNM_GetRenderEnabled(int16_t index);
void DYNM_SetRenderEnabled(int32_t enabled, int32_t index);
int32_t DYNM_GetStaticSceneMode(int16_t index);
void DYNM_SetStaticSceneMode(int32_t enabled, int32_t index);
void DYNM_SetDebugDrawFlag(int32_t enabled, int32_t index);
void DYNM_SetAllClipCellsReady(int32_t enabled);
int32_t DYNM_GetClipCellsReady(int16_t index);
void DYNM_SetClipCellsReady(int32_t enabled, int16_t index);
int32_t DYNM_GetOcclusionEnabled(int16_t index);
void DYNM_SetOcclusionEnabled(int32_t enabled, int16_t index);
void DYNM_SetMapPosition(const Vector3 *position, int32_t index);
void DYNM_SetMapYaw(int32_t yaw, int16_t index);
void DYNM_ClearAllMapPreparation();
void DYNM_PrepareAllMapLighting();
void DYNM_ClearAllAllocatedMapPreparation();
void DYNM_ClearMapPreparation(int32_t index);
void DYNM_PrepareMapLighting(int32_t index);
void DYNM_ClearAllocatedMapPreparation(int32_t index);
void DYNM_EnsureMapPreparationStorage(int16_t index);
void DYNM_EnsureAllMapPreparationStorage();
int32_t DYNM_GetStaticTransformSource(int16_t index);
void DYNM_SetStaticTransformSource(int32_t source, int32_t index);
int32_t DYNM_GetStaticTransformEnabled(int16_t index);
void DYNM_SetStaticTransformEnabled(int32_t enabled, int32_t index);
void DYNM_GetStaticTransformPosition(Vector3 *position, int16_t index);
void DYNM_SetStaticTransformPosition(const Vector3 *position, int32_t index);
void DYNM_SetStaticTransformYaw(int32_t yaw, int16_t index);
void DYNM_SetMapBlockSize(float size);
float DYNM_GetMapBlockScale();
SHEN_INLINE constexpr float kDefaultMapBlockSize = 45.0f;
void DYNM_LoadMapBlockSize(SHEN_CONST MapInfoSubchunk *chunk);
void DYNM_UpdateCameraState();
void DYNM_GetMapPosition(Vector3 *position, int16_t index);
int32_t DYNM_GetMapYaw(int16_t index);
void DYNM_GetClipCellCoordinates(const Vector3 *position, Vector2s *cell);
int32_t DYNM_GetClipDistanceTier(float distance);
const Vector2s *DYNM_GetDirectionalClipOffsets(int16_t direction);
int32_t DYNM_GetDirectionalClipCount(int16_t direction, int32_t distanceTier);
void DYNM_CountClipRecords(Mt5Object *node);
int32_t DYNM_InsertUniqueClipCell(int16_t x, int16_t z, int16_t (*cells)[2]);
void DYNM_PrioritizeAlwaysVisibleCell(int32_t count, int16_t (*cells)[2]);
void DYNM_BuildClipRecords(Mt5Object *node);
void DYNM_FinalizeClipCells(int32_t index, int32_t recordCount, int32_t dynamicRecordCount);
void DYNM_SetSceneObjectCount(int32_t count, int32_t index);
void DYNM_SetClipCellPointers(DynamicMapClipCellRun *runs, int32_t index);
void DYNM_SetSceneObjectData(DynamicMapClipRecord **records, int32_t index);
DynamicMapClipCell *DYNM_GetClipCells(int16_t index);
void DYNM_SetClipCells(DynamicMapClipCell *cells, int16_t index);
void DYNM_SetClipCellCount(int32_t count, int16_t index);
int32_t DYNM_GetClipCellCount(int16_t index);
void DYNM_SetDynamicCellRuns(DynamicMapClipCellRun *runs, int16_t index);
DynamicMapClipCellRun *DYNM_GetDynamicCellRuns(int16_t index);
void DYNM_SetDynamicCellRunCount(int32_t count, int16_t index);
int32_t DYNM_GetDynamicCellRunCount(int16_t index);
void DYNM_SetStaticRecordCount(int32_t count, int16_t index);
void DYNM_SetDynamicRecordCount(int32_t count, int16_t index);
void DYNM_SetCategory16Count(int32_t count, int16_t index);
void DYNM_SetCategory8Count(int32_t count, int16_t index);
void DYNM_SetCategory12Count(int32_t count, int16_t index);
void DYNM_SetCategory4Count(int32_t count, int16_t index);
void BuildMapPackClipRuntimeTables(Mt5Object *model, int32_t index);
int32_t hmdlSetCommandFlags(MapMeshPrefix *mesh, uint32_t mask, uint32_t flags);
void hmdlNormalizeNodeCommandHeaders(Mt5Object *node);
uint32_t hmdlCountAttachmentBytes(Mt5Object *node, uint32_t bytes);
SHEN_BYTE *hmdlAssignAttachmentStorage(Mt5Object *node, SHEN_BYTE *storage);
void *hmdlAllocateAttachmentTables(void *model);
uint32_t hmdlGetAttachmentByteCount(Mt5Object *node);
void hmdlIsolateNode(Mt5Object *node);
void hmdlClearPrelitNodeFlags(Mt5Object *node);
void hmdlClearNodePrelitFlags(Mt5Object *node);

void DYNM_SetSceneScale(float value, int16_t index);
void DYNM_SetRenderParameter(int32_t value, int16_t index);
void DYNM_TransferLodDistances(bool apply);
void DYNM_TransferOcclusionEnabledMask(bool apply);
void LoadPackedMapModels(int32_t lastIndex, const char *directory);
PackModel *DYNM_GetMapAsset(int16_t index);
float DYNM_GetMapHeight(int16_t index);
void DYNM_SetMapHeight(float height, int32_t index);
float DYNM_GetSceneScale(int16_t index);
int32_t DYNM_GetRenderParameter(int16_t index);
int32_t MAPINFO_ReadMapType(const int32_t *chunk);
int32_t DYNM_GetSceneObjectCount(int16_t index);
DynamicMapClipCellRun *DYNM_GetClipCellPointers(int16_t index);
DynamicMapClipRecord **DYNM_GetSceneObjectData(int16_t index);
int32_t DYNM_GetDebugDrawFlag(int16_t index);
int32_t DYNM_GetStaticRecordCount(int16_t index);
int32_t DYNM_GetDynamicRecordCount(int16_t index);
int32_t DYNM_GetCategory16Count(int16_t index);
int32_t DYNM_GetCategory8Count(int16_t index);
int32_t DYNM_GetCategory12Count(int16_t index);
int32_t DYNM_GetCategory4Count(int16_t index);
int32_t DYNM_GetStaticTransformRetainedControl(int16_t index);
void DYNM_SetStaticTransformRetainedControl(int32_t value, int32_t index);
int32_t DYNM_GetStaticTransformYaw(int16_t index);
void MT5_RelocatePreparation(Mt5Object *node, int32_t delta);
void DYNM_RelocateMapPreparation(void *previous, void *current);
int32_t DYNM_GetPreparationReady(int32_t index);

#endif

#endif
