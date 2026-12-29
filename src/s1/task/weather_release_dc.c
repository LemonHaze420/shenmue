#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_weather_dc.h"
#include "s1/texture_loader_dc.h"

void EFFE_UnlinkWeatherNode(WeatherNodeData *node);
void Weather_FreeInterpolation(void *value);

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void Weather_GetDefaultRainDimensions(float *width, float *height) {
    *width = kWeatherRainPresets[0].width;
    *height = kWeatherRainPresets[0].height;
}

void Weather_GetDefaultRainVelocity(Vector3 *velocity) {
    *velocity = kWeatherRainPresets[0].velocity;
}

void Weather_GetDefaultRainVelocityRange(Vector3 *range) {
    *range = kWeatherRainPresets[0].velocityRange;
}

uint32_t Weather_GetDefaultRainColour(void) {
    return kWeatherRainPresets[0].colour;
}

float Weather_GetDefaultSnowSize(void) {
    return kWeatherSnowPresets[1].size;
}

void Weather_GetDefaultSnowVelocity(Vector3 *velocity) {
    *velocity = kWeatherSnowPresets[1].velocity;
}

void Weather_GetDefaultSnowVelocityRange(Vector3 *range) {
    *range = kWeatherSnowPresets[1].velocityRange;
}

uint32_t Weather_GetDefaultSnowColour(void) {
    return kWeatherSnowPresets[1].colour;
}

float Weather_GetDefaultRippleSize(void) {
    return kWeatherRipplePreset.size;
}

uint32_t Weather_GetDefaultRippleColour(void) {
    return kWeatherRipplePreset.colour;
}
#endif

void EFFE_FreeRainPool(WeatherNodeData *node) {
    if (!node || !node->rain.pool.records)
        return;
    Weather_FreeInterpolation(node->rain.pool.fade);
    HLib_FreeTaskDataDefault(((TaskData *)(node->rain.pool.records)));
    node->rain.pool.records = nullptr;
    node->rain.flags = 0;
}

void EFFE_FreeSnowPool(WeatherNodeData *node) {
    if (!node || !node->snow.pool.records)
        return;
    Weather_FreeInterpolation(node->snow.pool.fade);
    HLib_FreeTaskDataDefault(((TaskData *)(node->snow.pool.records)));
    if (node->snow.textureReference) {
#if SHENMUE_IS_DEMO
        ReleaseCachedTextureSurface(((int32_t)(node->snow.textureReference)), 0);
#endif
        node->snow.textureReference = nullptr;
    }
    node->snow.pool.records = nullptr;
    node->snow.flags = 0;
}

void EFFE_FreeRipplePool(WeatherNodeData *node) {
    if (!node)
        return;
    if (node->ripple.colourRamp)
        HLib_FreeTaskDataDefault(((TaskData *)(node->ripple.colourRamp)));
    if (!node->ripple.pool.records)
        return;
    Weather_FreeInterpolation(node->ripple.pool.fade);
    HLib_FreeTaskDataDefault(((TaskData *)(node->ripple.pool.records)));
    if (node->ripple.textureReference) {
#if SHENMUE_IS_DEMO
        ReleaseCachedTextureSurface(((int32_t)(node->ripple.textureReference)), 1);
#endif
        node->ripple.textureReference = nullptr;
    }
    node->ripple.pool.records = nullptr;
    node->ripple.flags = 0;
}

#if SHENMUE_IS_DEMO
void EFFE_NoOp_8(void) {
}
#endif

static void SetVolumeDimensions(WeatherNodeData *node, float x, float y, float z) {
    if (!node)
        return;
    node->u.bounds.dimensionX = x;
    node->u.bounds.dimensionY = y;
    node->u.bounds.dimensionZ = z;
    node->volume = (x * y) * z;
}

static void SetVolumeCenter(WeatherNodeData *node, const Vector3 *center) {
    node->u.bounds.maximumX = center->x + node->u.bounds.dimensionX / 2.0f;
    node->u.bounds.minimumX = center->x - node->u.bounds.dimensionX / 2.0f;
    node->u.bounds.maximumY = center->y + node->u.bounds.dimensionY / 2.0f;
    node->u.bounds.minimumY = center->y - node->u.bounds.dimensionY / 2.0f;
    node->u.bounds.maximumZ = center->z + node->u.bounds.dimensionZ / 2.0f;
    node->u.bounds.minimumZ = center->z - node->u.bounds.dimensionZ / 2.0f;
}

WeatherNodeData *EFFE_AllocateWeatherVolume(const Vector3 *center, float x, float y, float z) {
    WeatherNodeData *const node = ((WeatherNodeData *)(HLib_AllocHeapMemBlock(sizeof(WeatherNodeData), SHEN_NAME4('G', 'B', 'L', 'S'))));
#if SHENMUE_IS_DEMO
    if (!node)
        return nullptr;
#endif
    EFFE_ClearWords(((int32_t *)(node)), ((int32_t *)(&node->ripple.textureReference)));
    SetVolumeDimensions(node, x, y, z);
    SetVolumeCenter(node, center);
    EFFE_LinkWeatherNode(node);
    return node;
}

#if SHENMUE_IS_S1

void EFFE_FreeWeatherVolume(WeatherNodeData *node) {
    if (!node)
        return;
    EFFE_UnlinkWeatherNode(node);
    EFFE_FreeRainPool(node);
    EFFE_FreeSnowPool(node);
    EFFE_FreeRipplePool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

void EFFE_FreeSnowNode(WeatherNodeData *node) {
    if (!node)
        return;
    EFFE_UnlinkWeatherNode(node);
    EFFE_FreeSnowPool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

#endif

void EFFE_FreeWeatherNode(WeatherNodeData *node) {
    if (!node)
        return;
    EFFE_UnlinkWeatherNode(node);
    EFFE_FreeSnowPool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

#endif
