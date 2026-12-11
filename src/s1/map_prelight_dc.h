#if !defined(__cplusplus) && !defined(SHENMUE_S1_MAP_PRELIGHT_DC_HPP)
#define SHENMUE_S1_MAP_PRELIGHT_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/lighting_dc.h"
#include "s1/model_loader_dc.h"

enum { kMapSpotLightCapacity = 128 };

struct MapPrelightVertex {
    Vector3 position;
    Vector3 normal;
};
struct MapSpotLightRenderRecord {
    int16_t enabled;
    int16_t modeFlags;
    float retained04[4];
    float luminance;
    Vector3 scaledColour;
    float retained24;
    Vector3 colour;
    Vector3 position;
    Vector3 negativeNormalizedDirection;
    float attenuationShape;
    float retained50[2];
    float coneCosine;
    Vector3 transformedPosition;
    Vector3 transformedDirection;
    Vector3 localPosition;
    Vector3 localDirection;
    float retained8c;
    float inverseRange;
    uint32_t retained94;
    float rangeSquared;
    float coneScale;
    float range;
    float coneSine;
    uint32_t retaineda8;
    float intensity;
};




















extern MapSpotLightRenderRecord *g_selectedMapPrelights[kMapSpotLightCapacity + 1];

int32_t BuildActiveSpotLightRenderParams_MapSpotLightRenderRecord(MapSpotLightRenderRecord *lights);
void TransformPrelightLights(MapSpotLightRenderRecord *lights, int32_t count);
void TranslatePrelightLightsToModelSpace(MapSpotLightRenderRecord *lights, int32_t count);
void SelectMapPrelights(const Vector4 *sphere, MapSpotLightRenderRecord *lights, int32_t count);
uint32_t *MT5_PrelightModelVertices(MapMeshPrefix *mesh, uint32_t *colours, MapSpotLightRenderRecord *lights, int32_t count);
void hmdlPrelightNodeRecursive(Mt5Object *node, MapSpotLightRenderRecord *lights, int32_t count);
void hmdlPrelightSpotLights(Mt5Object *model, MapSpotLightRenderRecord *lights, int32_t count);

#endif

#endif
