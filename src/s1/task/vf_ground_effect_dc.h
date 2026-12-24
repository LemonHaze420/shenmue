#pragma once
#include "s1/task/vfma_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO



struct VFGroundEffectParameters {
    float velocityRangeX;
    float velocityRangeZ;
    float probability;
    uint8_t count;
    uint8_t frames;
    uint16_t retained0e;
};
typedef char VFGroundEffectParametersSize[(sizeof(VFGroundEffectParameters) == 0x10) ? 1 : -1];
static const Vector3 kVfGroundEffectColours[8] = {
    {0, 0, 0}, {3, 3, 3}, {5, 5, 5}, {8, 8, 7}, {6, 6, 6}, {5, 4, 3}, {5, 4, 2}, {16, 0, 0}};
static const VFGroundEffectParameters kVfGroundEffectParameters[5] = {
    {0.01f, 0.01f, 0.099999995f, 10, 75},
    {0.01f, 0.01f, 0.099999995f, 10, 75},
    {0.0139999996f, 0.0139999996f,
        0.7f, 15, 40},
    {0.02f, 0.02f, 0.59999997f, 14, 40},
    {0.0139999996f, 0.0139999996f,
        0.29999999f, 12, 90}};
void vfSpawnGroundImpactEffect(uint8_t event, void *actorOrCharacter) ;


#endif
