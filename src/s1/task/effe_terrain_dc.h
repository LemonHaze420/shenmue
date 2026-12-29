#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_TERRAIN_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_TERRAIN_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/particle_effects_dc.h"
struct TerrainColourEntry {
    float height;
    uint32_t diffuse;
    uint32_t specular;
};

extern TerrainColourEntry g_terrainColourBuffer[289];
float *EFFE_CalculateTerrainSpectrum(float frequency, float *amplitudes);
float *EFFE_ScaleTerrainSpectrum(float scale, float *amplitudes);
void EFFE_SetTerrainSpectrum(int16_t index, const float *amplitudes);
void EFFE_SetTerrainPhaseSteps(int16_t index, const float *steps);
void EFFE_UpdateTerrain(int16_t index);
void EFFE_ComputeTerrainLighting(int16_t index, float spacing, int32_t mode);
void EFFE_CopyUnlitTerrainHeights(int16_t index, uint32_t colour);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void EFFE_ApplyTerrainColours(int32_t terrainSlot, int32_t texture, int32_t offsetU, int32_t offsetV, BuiltInModel *model);
void EFFE_CopyTerrainColours(int32_t terrainSlot, int32_t texture, BuiltInModel *model);
void DrawTerrainTree(int32_t terrainSlot, int32_t texture, int32_t u, int32_t v, Mt5Object *node);
#else
void EFFE_ApplyTerrainColours(int32_t texture, int16_t offsetU, int16_t offsetV, BuiltInModel *model);
void EFFE_CopyTerrainColours(int32_t texture, BuiltInModel *model);
#endif
void EFFE_ApplyShoreAlpha(const uint8_t *alpha);
void EFFE_BuildTerrainUVs(int32_t divisionsX, int32_t divisionsZ, BuiltInModel *model);
void EFFE_OffsetTerrainUVs(int16_t offsetU, int16_t offsetV, BuiltInModel *model);
void EFFE_DrawTerrainModel(BuiltInModel *model);

#endif

#endif
