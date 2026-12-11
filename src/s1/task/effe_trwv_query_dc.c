#include "shenmue_dc.h"
#include "s1/task/effe_trwv_query_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/particle_effects_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/effe_trwv_dc.h"
#include "s1/motion_dc.h"

#include <mathf.h>

#define TRWV_VECTOR(name) Vector3_##name

#define TRWV_MATRIX(name) Matrix4x4_##name
#define TRWV_OUT(value) &(value)
#define TRWV_IN(value) &(value)

const Vector3 *g_activeWaveVertices;
Vector3 g_waveQueryPoint;
int32_t g_waveHitVertex;

void Vector3_Difference(Vector3 *out, const Vector3 *first, const Vector3 *second);
float Vector3_Distance(const Vector3 *first, const Vector3 *second);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);

bool TRWave_IsPointInQuad(int32_t start, int32_t size) {
    Vector3 a;
    Vector3 b;
    Vector3 c;
    Vector3 d;
    Vector3 edge;
    Vector3 delta;
    float side[4];
    if (g_waveHitVertex != -1)
        return false;
    a = g_activeWaveVertices[start];
    b = g_activeWaveVertices[start + size];
    Vector3_Difference(&edge, &b, &a);
    Vector3_Difference(&delta, &g_waveQueryPoint, &a);
    side[0] = delta.x * edge.z - delta.z * edge.x;
    if (!(SHEN_FABS(side[0]) > kWaveQueryEdgeTolerance))
        side[0] = 0.0f;
    c = g_activeWaveVertices[start + 18 * size];
    Vector3_Difference(&edge, &c, &b);
    Vector3_Difference(&delta, &g_waveQueryPoint, &b);
    side[1] = delta.x * edge.z - delta.z * edge.x;
    if (!(SHEN_FABS(side[1]) > kWaveQueryEdgeTolerance))
        side[1] = 0.0f;
    d = g_activeWaveVertices[start + 17 * size];
    Vector3_Difference(&edge, &d, &c);
    Vector3_Difference(&delta, &g_waveQueryPoint, &c);
    side[2] = delta.x * edge.z - delta.z * edge.x;
    if (!(SHEN_FABS(side[2]) > kWaveQueryEdgeTolerance))
        side[2] = 0.0f;
    Vector3_Difference(&edge, &a, &d);
    Vector3_Difference(&delta, &g_waveQueryPoint, &d);
    side[3] = delta.x * edge.z - delta.z * edge.x;
    if (!(SHEN_FABS(side[3]) > kWaveQueryEdgeTolerance))
        side[3] = 0.0f;
    if ((side[0] >= 0.0f && side[1] >= 0.0f && side[2] >= 0.0f && side[3] >= 0.0f) || (side[0] <= 0.0f && side[1] <= 0.0f && side[2] <= 0.0f && side[3] <= 0.0f))
        return true;
    return false;
}

void TRWave_FindQuadContainingPoint(int32_t start, int32_t size) {
    if (g_waveHitVertex != -1)
        return;
    if (size == 1) {
        g_waveHitVertex = start;
        return;
    }
    size >>= 1;
    if (TRWave_IsPointInQuad(start, size))
        TRWave_FindQuadContainingPoint(start, size);
    if (TRWave_IsPointInQuad(start + size, size))
        TRWave_FindQuadContainingPoint(start + size, size);
    if (TRWave_IsPointInQuad(start + size * 17 + size, size))
        TRWave_FindQuadContainingPoint(start + size * 17 + size, size);
    if (TRWave_IsPointInQuad(start + size * 17, size))
        TRWave_FindQuadContainingPoint(start + size * 17, size);
}

float TRWave_GetHeightAtPoint(int16_t slot, const Vector3 *vertices, SHEN_CREF(Vector3) point) {
    Vector3 a;
    Vector3 b;
    Vector3 c;
    Vector3 d;
    Vector3 first;
    Vector3 second;
    Vector3 normal;
    const int16_t offset = ((int16_t)(slot * sizeof(TerrainEffect)));
    const SHEN_BYTE *const terrainBytes = ((const SHEN_BYTE *)(g_terrainEffects)) + offset;
    const TerrainEffect *const terrain = ((const TerrainEffect *)(terrainBytes));
    g_activeWaveVertices = vertices;
    Matrix4x4_Push(nullptr);
    TRWV_MATRIX(InvertRigidTransform)();
    TRWV_MATRIX(TransformPoint)(TRWV_IN(point), TRWV_OUT(g_waveQueryPoint));
    TRWV_MATRIX(Pop)(1);
    g_waveHitVertex = -1;
    TRWave_FindQuadContainingPoint(0, 16);
    {
    const Vector3 *const quad = &g_activeWaveVertices[g_waveHitVertex];
    a = quad[0];
    b = quad[1];
    c = quad[18];
    d = quad[17];
    }
    a.y = (&terrain->real[0][0])[g_waveHitVertex];
    b.y = (&terrain->real[0][0])[g_waveHitVertex + 1];
    c.y = (&terrain->real[0][0])[g_waveHitVertex + 18];
    d.y = (&terrain->real[0][0])[g_waveHitVertex + 17];
    if (Vector3_Distance(&a, &g_waveQueryPoint) > Vector3_Distance(&c, &g_waveQueryPoint))
        a = c;
    Vector3_Difference(&first, &b, &a);
    Vector3_Difference(&second, &d, &a);
    Vector3_OuterProduct(&first, &second, &normal);
    g_waveQueryPoint.y = a.y - (normal.z * (g_waveQueryPoint.z - a.z) + (g_waveQueryPoint.x - a.x) * normal.x) / normal.y;
    TRWV_MATRIX(TransformPoint)(TRWV_IN(g_waveQueryPoint), TRWV_OUT(g_waveQueryPoint));
    return g_waveQueryPoint.y;
}

bool TRWave_IsPointOverPatch(const Vector3 *vertices, SHEN_CREF(Vector3) point) {
    g_activeWaveVertices = vertices;
    Matrix4x4_Push(nullptr);
    TRWV_MATRIX(InvertRigidTransform)();
    TRWV_MATRIX(TransformPoint)(TRWV_IN(point), TRWV_OUT(g_waveQueryPoint));
    TRWV_MATRIX(Pop)(1);
    g_waveHitVertex = -1;
    return TRWave_IsPointInQuad(0, 16);
}

#endif
