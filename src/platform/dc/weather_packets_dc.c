#include "platform/dc/weather_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include <math.h>
#include <mathf.h>
#if !SHENMUE_IS_S1
#include <umachine.h>
#endif
#include <stdbool.h>
#include "s1/legacy_renderer_dc.h"
#include "s1/task/effe_terrain_dc.h"



uint32_t g_weatherClipScratch[7] = {0};







static float WeatherPlaneDistance(const Vector4 *point, const Vector4 *plane) {
#if SHENMUE_IS_S1
    float result = point->x * plane->x;
    result = SHEN_FMA(point->y, plane->y, result);
    result = SHEN_FMA(point->z, plane->z, result);
    return SHEN_FMA(point->w, plane->w, result);
#else
    float first[4];
    float second[4];
    first[0] = point->x;
    first[1] = point->y;
    first[2] = point->z;
    first[3] = point->w;
    second[0] = plane->x;
    second[1] = plane->y;
    second[2] = plane->z;
    second[3] = plane->w;
    return fipr(first, second);
#endif
}


void EFFE_DrawTerrainModel(BuiltInModel *model) {
    Vector4 centre;
    float radius, minimumDepth, maximumDepth;
    g_modelAlphaEnabled = 0;
    g_modelPacketState.nearClip = g_tempNearClip;
    g_modelPacketState.farClip = g_tempFarClip;
    g_modelPacketState.inverseNearClip = g_tempExtentNearClip;
    g_modelPacketState.modelScale = g_modelScale;
    g_modelPacketState.opaqueCursor = (g_sdkVertexBufferPointers[0] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.transparentCursor = (g_sdkVertexBufferPointers[2] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.punchThroughCursor = (g_sdkVertexBufferPointers[4] & 0x03ffffffU) | 0xe0000000U;
    TransformPosition(&model->centre, &centre);
    radius = model->radius * g_modelScale;
    minimumDepth = -centre.z - radius;
    maximumDepth = -centre.z + radius;
    if (!(g_tempNearClip > maximumDepth) && !(minimumDepth > g_tempFarClip)) {
        bool visible = true;
        int32_t index;
        for (index = 0; index < 4; ++index) {
            if (!(radius > WeatherPlaneDistance(&centre, &g_projectionFrustumPlanes[index]))) {
                visible = false;
                break;
            }
        }
        if (visible) {
            Matrix4x4_Push(0);
            PrepareModelProjection();
            ExecuteWeatherPacketStream((const uint32_t *)(model->polygons), minimumDepth > g_tempNearClip ? 1U : 0U);
            Matrix4x4_Pop(1);
        }
    }
    g_sdkVertexBufferPointers[0] = (g_sdkVertexBufferPointers[0] & 0xfc000000U) | (g_modelPacketState.opaqueCursor & 0x03ffffffU);
    g_sdkVertexBufferPointers[2] = (g_sdkVertexBufferPointers[2] & 0xfc000000U) | (g_modelPacketState.transparentCursor & 0x03ffffffU);
    g_sdkVertexBufferPointers[4] = (g_sdkVertexBufferPointers[4] & 0xfc000000U) | (g_modelPacketState.punchThroughCursor & 0x03ffffffU);
    g_modelScale = 1.0f;
}



#endif
