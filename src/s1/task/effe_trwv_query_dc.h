#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_TRWV_QUERY_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_TRWV_QUERY_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"

SHEN_INLINE constexpr float kWaveQueryEdgeTolerance = 0.099999994f;

extern const Vector3 *g_activeWaveVertices;
extern Vector3 g_waveQueryPoint;
extern int32_t g_waveHitVertex;

bool TRWave_IsPointInQuad(int32_t start, int32_t size);
void TRWave_FindQuadContainingPoint(int32_t start, int32_t size);
bool TRWave_IsPointOverPatch(const Vector3 *vertices, SHEN_CREF(Vector3) point);
float TRWave_GetHeightAtPoint(int16_t slot, const Vector3 *vertices, SHEN_CREF(Vector3) point);
float TRWV_QueryWaveHeight(int32_t index, const Vector3 *point);
int32_t TRWV_QueryPitch(const Vector3 *origin, const Vector3 *endpoint, const Vector3 *span);
int32_t TRWV_QueryRoll(uint32_t unused, const Vector3 *left, const Vector3 *right);

#endif

#endif
