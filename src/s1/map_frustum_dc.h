#if !defined(__cplusplus) && !defined(SHENMUE_S1_MAP_FRUSTUM_DC_HPP)
#define SHENMUE_S1_MAP_FRUSTUM_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/dynamic_map_dc.h"

struct MapOcclusionColumn {
    int32_t owner;
    float depth;
};

#if SHENMUE_IS_DEMO
extern MapOcclusionColumn g_mapOcclusionColumns[257];
extern int32_t g_mapOccluderCount;
extern float g_mapOcclusionDistance;
extern float g_mapOcclusionHorizontalTangent;
extern float g_mapOcclusionVerticalTangent;
extern float g_mapOcclusionEyeY;
void COLS_UpdateMapFrustum();
void COLS_ProjectMapOccluder(const DynamicMapClipCell *cell, int32_t owner);
#else
enum { kMapOcclusionHalfWidth = 96 };
enum { kMapOcclusionColumnCount = 193 };
SHEN_INLINE constexpr float kMapOcclusionClearDepth = 20000.0f;
enum { kMapOcclusionClearOwner = 0x10000 };
extern MapOcclusionColumn *g_mapOcclusionColumns;
extern int32_t g_mapOccluderCount;
void COLS_UpdateMapFrustum();
void COLS_ProjectMapOccluder(const DynamicMapClipCell *cell, float eyeHeight, int32_t owner);
#endif

void COLS_WriteMapOccluder(float x, float depth, float radius, int32_t owner);
int32_t COLS_GetMapOccluderCount();
int32_t COLS_TestWorldOcclusionSphere(const Vector3 *position, float radius);
int32_t COLS_TestViewOcclusionSphere(const Vector3 *position, float radius);

#endif

#endif
