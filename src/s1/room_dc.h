#if !defined(__cplusplus) && !defined(SHENMUE_S1_ROOM_DC_HPP)
#define SHENMUE_S1_ROOM_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "common/math_dc.h"
#include "s1/file_state_dc.h"
#include "s1/model_loader_dc.h"

#define ROOM_ALLOCATION ((shen_name)(SHEN_NAME4('R', 'O', 'O', 'M')))
SHEN_INLINE constexpr float kRoomTileLength = 0.9f;
SHEN_INLINE constexpr float kRoomHalfTileLength = 0.45f;
SHEN_INLINE constexpr float kRoomWallHeight = 1.3499999f;
SHEN_INLINE constexpr float kRoomCeilingHeight = 2.6999998f;
struct RoomModel {
    Mt5Object *model;
    Vector3 halfSize;
    float radius;
};
struct RoomModelHeader {
    uint32_t compressedSize;
    uint32_t size;
};
struct RoomModelGroup {
    int32_t count;
    RoomModel *models;
};
struct RoomLightParameters {
    Vector4 colour;
    float intensity;
    float range;
    float falloff;
};
struct RoomLight {
    RoomLightParameters *parameters;
    Vector3 position;
};
struct RoomInstance {
    RoomModel *model;
    Vector3 position;
    Vector3 rotation;
    Vector2 halfSize;
    Matrix4x4 transform;
    uint32_t flags;
};
struct RoomBuffer {
    uint32_t retained00;
    SHEN_BYTE collision[0x8000];
    MapQuerySet *query;
    RoomLight lights[4];
    RoomLight *lightEnd;
    RoomInstance instances[256];
    RoomInstance *instanceEnd;
};
struct RoomExclusion {
    Vector2 position;
    Vector2 halfSize;
    uint32_t retained10[3];
};
struct RoomPlacement {
    Vector2 position;
    Vector2 size;
    uint32_t flags;
    RoomModelGroup *const *groups;
    int32_t groupCount;
};















SHEN_INLINE constexpr float kRoomHeight = 2.4299996f;
extern const shen_name kRoomQueryTags[6];
extern uint32_t g_roomRandomState;
extern Vector3 g_roomOrigin;
extern Vector3 g_roomSize;
extern RoomModelGroup g_roomModelGroups[7];
extern RoomExclusion *g_roomExclusions;
extern RoomExclusion *g_roomExclusionEnd;
extern RoomBuffer *g_roomBuffers;
extern RoomBuffer *g_roomCurrent;
extern RoomBuffer *g_roomRetained;
extern RoomLightParameters g_roomLight;
extern RoomModelGroup *const kRoomPlacementGroups[1];
extern uint8_t g_roomLzssWindow[0x1000];
void ROOM_Reset();
void ROOM_Decompress(SHEN_BYTE *output, const uint8_t *input, int32_t bytes);
void ROOM_ParseModel(RoomModel *model, void *data, uint32_t size);
void ROOM_ReadModelGroup(FileState *file, int32_t count, RoomModel *models);
void ROOM_Load();
void ROOM_CopyVector(Vector3 *destination, const Vector3 *source);
void ROOM_SubtractVector(const Vector3 *first, const Vector3 *second, Vector3 *result);
void ROOM_RotateVector(float degrees, Vector3 *vector);
void ROOM_MirrorX(RoomInstance *begin, RoomInstance *end, float width);
void ROOM_MirrorZ(RoomInstance *begin, RoomInstance *end, float depth);
void ROOM_ExchangeAxes(RoomInstance *begin, RoomInstance *end);
void ROOM_Translate(RoomInstance *begin, RoomInstance *end, float x, float z);
void ROOM_AddRandomModel(RoomModelGroup *group, float *width, float *depth);
float ROOM_TryPlaceModel(float x, float width, float depth, RoomModelGroup *group, float *modelDepth);
float ROOM_PlaceRow(RoomPlacement *placement);
RoomExclusion *ROOM_FindExclusion(RoomInstance *instance);
void ROOM_GenerateFloor(int32_t leftTiles, int32_t rightTiles, int32_t width, int32_t depth);
void ROOM_BuildCollision();
void ROOM_DrawModels(const Matrix4x4 *matrix);
void ROOM_InitializeTransforms(const Matrix4x4 *matrix);
void ROOM_Initialize(uint32_t seed, int32_t width, int32_t depth);
void ROOM_Finish();
void ROOM_Generate(uint32_t seed, int32_t width, int32_t depth);
void ROOM_GenerateWithExclusion(uint32_t seed, int32_t width, int32_t depth, const Vector2 *first, const Vector2 *second);
MapQuerySet *ROOM_GetQuery();

#endif

#endif
