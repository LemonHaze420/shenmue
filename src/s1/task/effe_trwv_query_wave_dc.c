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

int32_t TRWV_QueryPitch(const Vector3 *origin, const Vector3 *endpoint, const Vector3 *span) {
#if SHENMUE_IS_S1
    float dy;
    float dz;
    int32_t angle;
    dy = (endpoint->y + span->y) * 0.5f - origin->y;
    dz = endpoint->z - origin->z;
    angle = Shenmue_Atan2Fixed(dy, dz);
    return angle;
#else
    return ((int32_t)(ArcTan2Fixed((endpoint->y + span->y) * 0.5f - origin->y, endpoint->z - origin->z)));
#endif
}

float TRWV_QueryWaveHeight(int32_t index, const Vector3 *point) {
    float result;
    int32_t z;
    const TransformedWaveform *const wave = g_transformedWaveforms[index];
    Matrix4x4_Push(nullptr);

    for (z = -wave->negativeExtentZ; z < wave->positiveExtentZ + 1; ++z) {
        int32_t x = -wave->negativeExtentX;
        for (; x < wave->positiveExtentX + 1; ++x) {
            PushUnitMatrix();
            Matrix4x4_preTranslate(wave->patchSizeX * ((float)(x)), 0.0f, wave->patchSizeZ * ((float)(z)));
            if (TRWave_IsPointOverPatch(((const Vector3 *)(wave->vertexFile)), *point)) {
                result = TRWave_GetHeightAtPoint(((int16_t)(wave->terrainSlot)), ((const Vector3 *)(wave->vertexFile)), *point);
                Matrix4x4_Pop(1);
                break;
            }
            Matrix4x4_Pop(1);
        }
        if (x < wave->positiveExtentX + 1)
            break;
    }
    Matrix4x4_Pop(1);
    return result;
}

int32_t TRWV_QueryRoll(uint32_t mode, const Vector3 *left, const Vector3 *right) {
#if SHENMUE_IS_S1
    float dx;
    float dy;
    int32_t angle;
    dx = left->x - right->x;
    dy = left->y - right->y;
    angle = Shenmue_Atan2Fixed(dy, dx);
    return angle;
#else
    return ((int32_t)(ArcTan2Fixed(left->y - right->y, left->x - right->x)));
#endif
}

#endif
