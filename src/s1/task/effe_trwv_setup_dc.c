#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_instances_dc.h"
#include "s1/task/effe_terrain_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/task/trwv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/texture_retail_dc.h"

void TRWV_SetTilingExtents(int32_t index, float x, float z, int32_t positiveX, int32_t negativeX, int32_t positiveZ, int32_t negativeZ) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->patchSizeX = x;
    waveform->patchSizeZ = z;
    waveform->positiveExtentX = positiveX;
    waveform->negativeExtentX = negativeX;
    waveform->positiveExtentZ = positiveZ;
    waveform->negativeExtentZ = negativeZ;
}

void TRWV_SetStripDivisions(int32_t index, int32_t x, int32_t z) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    if (waveform->model->mesh)
        EFFE_BuildTerrainUVs(x, z, ((BuiltInModel *)(waveform->model->mesh)));
    else if (waveform->model->child && waveform->model->child->mesh)
        EFFE_BuildTerrainUVs(x, z, ((BuiltInModel *)(waveform->model->child->mesh)));
}

void TRWV_SetLightDirection(int32_t index, int32_t unused, float x, float y, float z) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->lightDirection.x = x;
    waveform->lightDirection.y = y;
    waveform->lightDirection.z = z;
    waveform->flags |= 0x04000000U;
}

void TRWV_SetVertexFile(int32_t index, const char *root, const char *filename) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    if (waveform->vertexFile)
        HLib_FreeTaskDataDefault(((TaskData *)(waveform->vertexFile)));
    waveform->vertexFile = ReadFile(root, filename, SHEN_NAME_VALUE(kTrwvAllocationToken));
}

void TRWV_SetYaw(int32_t index, int32_t yaw) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->yaw = yaw;
}

void TRWV_SetLocalOffset(int32_t index, const Vector3 *offset) {
    TransformedWaveform *const waveform = g_transformedWaveforms[index];
    waveform->localOffset = *offset;
}

#endif
