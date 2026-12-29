#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_WEATHER_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_WEATHER_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
struct WeatherParticlePool {
    void *records;
    int32_t capacity;
    int32_t activeCount;
    int32_t renderCount;
    WeatherDataEntry *fade;
    int32_t availableCount;
};
struct WeatherRainGroup {
    uint32_t flags;
    WeatherParticlePool pool;
    float fallHeight;
    Vector3 frameVelocity;
    float damping;
    ModelPolygonContext material;
    uint32_t colour;
    float width;
    float height;
    Vector3i rotation;
    Vector3 velocity;
    Vector3 velocityRange;
    Vector3 smoothedVelocity;
};
struct WeatherSnowGroup {
    uint32_t flags;
    WeatherParticlePool pool;
    float fallHeight;
    Vector3 cameraPush;
    float damping;
    ModelPolygonContext material;
    uint32_t colour;
    float size;
    Vector3 velocity;
    Vector3 velocityRange;
    void *textureReference;
};
struct WeatherRippleGroup {
    uint32_t flags;
    WeatherParticlePool pool;
    ModelPolygonContext material;
    uint32_t colour;
    float size;
    float cameraEyeY;
    uint32_t *colourRamp;
#if SHENMUE_IS_S1
    CharacterIdTransform collisionProbe;
#else
    CharacterNodePrefix collisionProbe;
#endif
    void *textureReference;
};
struct WeatherVolumeBounds {
    float maximumY, minimumY, maximumX, minimumX, maximumZ, minimumZ;
    float dimensionX, dimensionY, dimensionZ;
};
struct WeatherSnowCenters {
    Vector3 current;
    Vector3 reflection;
    Vector3 previous;
};
struct WeatherPrismBounds {
    float maximumY, minimumY;
    float cornerX[4], cornerZ[3];
};
struct WeatherNodeData {
    WeatherNodeData *next;
    WeatherNodeData *previous;
    WeatherRainGroup rain;
    WeatherSnowGroup snow;
    WeatherRippleGroup ripple;
    float volume;
    union {
        WeatherVolumeBounds bounds;
        WeatherSnowCenters snowCenters;
        WeatherPrismBounds prismBounds;
    } u;
};
struct WeatherSnowSphere {
    WeatherNodeData node;
    float radius;
    float radiusSquared;
    float depth;
    float previousRadius;
    float previousRadiusSquared;
    float density;
    int32_t burstCount;
};

struct WeatherSnowParticle {
    uint32_t flags;
    void (*update)(WeatherSnowParticle *, WeatherNodeData *);
    Vector3 position;
    Vector3 velocity;
};
struct WeatherRippleParticle {
    uint32_t flags;
    void (*update)(WeatherRippleParticle *, WeatherNodeData *);
    Vector3 position;
    int32_t angleX, angleY, angleZ;
    const uint32_t *colour;
    float scale, maximumScale;
};


enum { kWeatherCallbacksSuppressed = 0x10000000U };
extern WeatherNodeData *g_weatherNodeHead;
extern int32_t g_effePauseState;










#define WEATHER_CLIP_ALLOCATION ((shen_name)(SHEN_NAME4('W', 'C', 'C', 'P')))
struct WeatherClipSource {
    Vector2 corners[4];
    float minimumY, maximumY;
    Vector3 center;
    float radius;
};
struct WeatherClipRecord {
    int32_t active;
    WeatherClipSource source;
};
struct WeatherClipSet {
    int32_t enabled;
    int32_t count;
    WeatherClipRecord *records;
};



struct WeatherRainPreset {
    float width, height;
    Vector3 velocity, velocityRange;
    uint32_t colour;
    float damping;
};
extern const WeatherRainPreset kWeatherRainPresets[];

#if SHENMUE_IS_S1
extern WeatherClipSet g_weatherClipSets[2];
struct WeatherSnowPreset {
    float size;
    Vector3 velocity, velocityRange;
    uint32_t colour;
    float damping;
};
extern const WeatherSnowPreset kWeatherSnowPresets[2];

#if defined(SHENMUE_S1_SHC)
struct WeatherRipplePreset {
    float size;
    uint32_t colour;
};
extern const struct WeatherRipplePreset kWeatherRipplePreset;
void Weather_GetDefaultRainDimensions(float *width, float *height);
void Weather_GetDefaultRainVelocity(Vector3 *velocity);
void Weather_GetDefaultRainVelocityRange(Vector3 *range);
uint32_t Weather_GetDefaultRainColour(void);
float Weather_GetDefaultSnowSize(void);
void Weather_GetDefaultSnowVelocity(Vector3 *velocity);
void Weather_GetDefaultSnowVelocityRange(Vector3 *range);
uint32_t Weather_GetDefaultSnowColour(void);
float Weather_GetDefaultRippleSize(void);
uint32_t Weather_GetDefaultRippleColour(void);
#endif

struct WeatherClipBounds {
    float maximumY, minimumY;
    float cornerX[4], cornerZ[4];
    Vector2 edgePerpendicular[4];
};
struct WeatherClippedSnowSphere {
    WeatherSnowSphere sphere;
    WeatherClipBounds clips[2];
    Vector3 velocityMinimum;
};
struct WeatherClippedVolume {
    WeatherNodeData node;
    float clipMinimumY;
    float clipCornerX[4], clipCornerZ[4];
    Vector2 clipEdgePerpendicular[4];
    WeatherClipBounds secondaryClip;
};







#else
extern WeatherClipSet g_weatherClipSet;
#endif
void EFFE_SetPaused(int32_t paused);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float SnowSphereRadius(int32_t fieldOfView, float depth);
void SetSnowSphereRadius(WeatherSnowSphere *sphere, float radius, int32_t layer);
void SetSnowSphereDepth(WeatherSnowSphere *sphere, float depth);
WeatherSnowSphere *AllocateSnowSphere(const Vector3 *center, float radius, int32_t layer);
WeatherSnowSphere *AllocateClippedSnowSphere(const Vector3 *center, float radius, int32_t layer);
void EFFE_InitializeSphereSnowMaterial(WeatherNodeData *node);
void EFFE_InitializeClippedSphereSnowMaterial(WeatherNodeData *node);
void EFFE_InitializeVolumeSnowMaterial(WeatherNodeData *node);
void InitializeVolumeSnowPool(WeatherNodeData *node, float intensity);
void InitializeSphereSnowPool(WeatherNodeData *node, float intensity);
void InitializeClippedSphereSnowPool(WeatherNodeData *node, float intensity);
void EFFE_InitializeCameraSnow(WeatherCaraData *camera, float intensity);
void EFFE_InitializeClippedCameraSnow(WeatherCaraData *camera, float intensity);
#endif

void EFFE_InitializeSnowMaterial(WeatherNodeData *node, void (*spawn)(WeatherSnowParticle *, WeatherNodeData *));
void EFFE_SpawnSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_SpawnClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_UpdateSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_UpdateClippedSphereSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_SpawnVolumeSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_UpdateVolumeSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
int32_t GetWeatherType(WeatherFixc *weather);
int32_t WeatherHasRain(WeatherFixc *weather);
int32_t WeatherHasSnow(WeatherFixc *weather);
int32_t WeatherHasRipple(WeatherFixc *weather);
void EFFE_InitializeCameraRain(WeatherCaraData *camera, float intensity);
void EFFE_InitializeClippedCameraRain(WeatherCaraData *camera, float intensity);
#if SHENMUE_IS_DEMO
void EFFE_InitializePrismRain(WeatherNodeData *node, float intensity);
#endif
void EFFE_InitializeVolumeRain(WeatherNodeData *node, float intensity);
void EFFE_SetRainCountMode(WeatherNodeData *node, int32_t enabled);
void EFFE_SetRippleColour(WeatherNodeData *node, uint32_t colour);
void EFFE_SetSnowCountMode(WeatherNodeData *node, int32_t enabled);
void SetRainCount(WeatherNodeData *node, float intensity);
void ApplyRainIntensity(WeatherNodeData *node, float intensity, int32_t steps);
void SetSnowCount(WeatherNodeData *node, float intensity);
void ApplySnowIntensity(WeatherNodeData *node, float intensity, int32_t steps);
void SetSphereSnowCount(WeatherNodeData *node, float intensity);
void ApplySphereSnowIntensity(WeatherNodeData *node, float intensity, int32_t steps);
int32_t NodeHasRain(WeatherNodeData *node);
void NodeSetRainSeed(WeatherNodeData *node, uint32_t seed);
void NodeSetRainVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range);
void NodeSetRainDimensions(WeatherNodeData *node, float width, float height);
int32_t NodeHasSnow(WeatherNodeData *node);
void NodeSetSnowSeed(WeatherNodeData *node, uint32_t seed);
void NodeSetSnowVectors(WeatherNodeData *node, const Vector3 *velocity, const Vector3 *range);
void NodeSetSnowSize(WeatherNodeData *node, float size);
int32_t NodeHasRipple(WeatherNodeData *node);
void NodeSetRippleCount(WeatherNodeData *node, float intensity);
void NodeApplyRippleIntensity(WeatherNodeData *node, float intensity, int32_t steps);
void NodeSetRippleSize(WeatherNodeData *node, float size);
int32_t CaraHasRain(WeatherCaraData *cara);
void CaraSetRainCount(WeatherCaraData *cara, float intensity);
void CaraApplyRainIntensity(WeatherCaraData *cara, float intensity, int32_t steps);
void CaraSetRainSeed(WeatherCaraData *cara, uint32_t seed);
void CaraSetRainVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range);
void CaraSetRainDimensions(WeatherCaraData *cara, float width, float height);
int32_t CaraHasSnow(WeatherCaraData *cara);
void CaraSetSnowCount(WeatherCaraData *cara, float intensity);
void CaraApplySnowIntensity(WeatherCaraData *cara, float intensity, int32_t steps);
void CaraSetSnowSeed(WeatherCaraData *cara, uint32_t seed);
void CaraSetSnowVectors(WeatherCaraData *cara, const Vector3 *velocity, const Vector3 *range);
void CaraSetSnowSize(WeatherCaraData *cara, float size);
int32_t CaraHasRipple(WeatherCaraData *cara);
void CaraSetRippleCount(WeatherCaraData *cara, float intensity);
void CaraApplyRippleIntensity(WeatherCaraData *cara, float intensity, int32_t steps);
void CaraSetRippleColour(WeatherCaraData *cara, uint32_t colour);
void CaraSetRippleSize(WeatherCaraData *cara, float size);
void EFFE_FreeCaraRain(WeatherCaraData *camera);
void EFFE_FreeCaraSnow(WeatherCaraData *camera);
void EFFE_FreeCaraRipple(WeatherCaraData *camera);
void EFFE_SetSnowSphereClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetVolumeClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraRainClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraSnowClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraWindClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherRainClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherSnowClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherWindClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
#if SHENMUE_IS_S1
void EFFE_SetSnowSphereSecondaryClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetVolumeSecondaryClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraRainSecondaryClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraSnowSecondaryClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetCaraWindSecondaryClip(WeatherCaraData *camera, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherRainSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherSnowSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
void EFFE_SetWeatherWindSecondaryClip(WeatherFixc *weather, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY);
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/wexe_dc.h"

struct WeatherClipBounds {
    float maximumY, minimumY;
    float cornerX[4], cornerZ[4];
};
struct WeatherClippedSnowSphere {
    WeatherSnowSphere sphere;
    WeatherClipBounds clip;
};
struct WeatherClippedVolume {
    WeatherNodeData node;
    float clipMinimumY;
    float clipCornerX[4], clipCornerZ[4];
};

struct WeatherSnowTriangle {
    float originX, extentX, cornerX, originZ, cornerZ, extentZ;
    float cosine, sine, area;
};
struct WeatherSnowPrism {
    WeatherNodeData node;
    float lastCornerZ;
    WeatherSnowTriangle triangles[2];
};








void EFFE_SetRainCallbacksEnabled(WeatherNodeData *node, int32_t enabled);
void EFFE_SetSnowCallbacksEnabled(WeatherNodeData *node, int32_t enabled);
void EFFE_SetRippleCallbacksEnabled(WeatherNodeData *node, int32_t enabled);
void EFFE_LinkWeatherNode(WeatherNodeData *node);
void EFFE_InitializeSnowWeatherSystems(float intensity);
void EFFE_SetSnowSize(float size);
void EFFE_SetSnowVectors(const Vector3 *velocity, const Vector3 *range);
void EFFE_InitializeSnowSystems(WeatherFixc *weather, float intensity);
void EFFE_SetWeatherSnowCount(WeatherFixc *weather, float intensity);
void EFFE_ApplyWeatherSnowIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_SetWeatherRainCount(WeatherFixc *weather, float intensity);
void EFFE_ApplyWeatherRainIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_SetWeatherRainDimensions(WeatherFixc *weather, float width, float height);
void EFFE_SetWeatherRainVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range);
void EFFE_SetWeatherRainSeed(WeatherFixc *weather, uint32_t seed);
void EFFE_SetWeatherSnowSize(WeatherFixc *weather, float size);
void EFFE_SetWeatherSnowSeed(WeatherFixc *weather, uint32_t seed);
void EFFE_SetWeatherSnowVectors(WeatherFixc *weather, const Vector3 *velocity, const Vector3 *range);
void EFFE_SetWeatherRippleCount(WeatherFixc *weather, float intensity);
void EFFE_ApplyWeatherRippleIntensity(WeatherFixc *weather, float intensity, int32_t steps);
void EFFE_SetWeatherRippleColour(WeatherFixc *weather, uint32_t colour);
void EFFE_SetWeatherRippleSize(WeatherFixc *weather, float size);
void EFFE_DrawWeatherNodes(void *nodes);
int32_t EFFE_SetSnowTexture(WeatherNodeData *node, int32_t width, int32_t height, int32_t format, const void *pixels);
void EFFE_LoadSnowTexture(WeatherNodeData *node, void *file);
void EFFE_SpawnPrismSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_UpdatePrismSnow(WeatherSnowParticle *particle, WeatherNodeData *node);
void EFFE_UpdateWeatherClipSelection();

#endif

#endif
