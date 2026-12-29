#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/render_callbacks_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/task/wexe_dc.h"
#include "s1/task/effe_simulation_dc.h"
#endif
#endif
#include "s1/task/effe_weather_dc.h"

#if SHENMUE_IS_S1
WeatherCameraState *g_weatherCameraState = nullptr;
WeatherNodeData *g_weatherNodeHead = nullptr;
int32_t g_effePauseState = 0;
Task *g_effeTask = nullptr;
int32_t g_effectsTaskState = 0;
float g_weatherNearRange = 0.0f, g_weatherFarRange = 0.0f, g_weatherCameraHeight = 0.0f, g_weatherFrameStep = 0.0f;

void EFFE_SubmitWeatherDraw(void *nodes) {
    if (g_framePresentationPermission)
        EFFE_DrawWeatherNodes(nodes);
}
#endif

void WEXE_UpdateWeatherCameraPosition() {
    WeatherCameraState *const camera = g_weatherCameraState;
    camera->previousEye = camera->eye;
    camera->previousTarget = camera->target;
    camera->previousDirection = camera->direction;
    CAME_GetEyePosition(&camera->eye);
    CAME_GetTargetPosition(&camera->target);
    camera->direction.x = camera->target.x - camera->eye.x;
    camera->direction.y = camera->target.y - camera->eye.y;
    camera->direction.z = camera->target.z - camera->eye.z;
    njUnitVector(&camera->direction);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_SpawnCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_SpawnClippedCameraRain(WeatherSnowParticle *, WeatherNodeData *);
void EFFE_ResetCameraRain(WeatherSnowParticle *particle);
void EFFE_ResetClippedCameraRain(WeatherSnowParticle *particle);
void EFFE_InitializeVolumeRainMaterial(WeatherNodeData *node);
void EFFE_InitializeCameraRainMaterial(WeatherNodeData *node);
void EFFE_InitializeClippedCameraRainMaterial(WeatherNodeData *node);

static void SetRainSeed(WeatherNodeData *node, uint32_t seed) {
    if (node)
        node->rain.colour = seed;
}

static void SetRainDimensions(WeatherNodeData *node, float width, float height) {
    if (node) {
        node->rain.width = width;
        node->rain.height = height;
    }
}

static void SetRainDamping(WeatherNodeData *node, float damping) {
    node->rain.damping = damping;
}

void EFFE_UnlinkWeatherNode(WeatherNodeData *node);
void SetCameraVolumeSize(WeatherNodeData *node, float x, float y, float z);
void SetCameraVolumeCenter(WeatherNodeData *node, const Vector3 *center, float extent);

void EFFE_InitializeVolumeRippleMaterial(WeatherNodeData *node);
void EFFE_InitializeCameraRippleMaterial(WeatherNodeData *node);
void EFFE_InitializeClippedCameraRippleMaterial(WeatherNodeData *node);

static void SetRippleSize(WeatherNodeData *node, float size) {
    if (node)
        node->ripple.size = size;
}

#define DEFINE_RIPPLE_POOL(name, material) \
void name(WeatherNodeData *node, float intensity) { \
    if (!node || node->ripple.pool.records) \
        return; \
    if (intensity > g_weatherCameraHeight) \
        intensity = g_weatherCameraHeight; \
    node->ripple.pool.capacity = ((int32_t)(node->volume * intensity)); \
    if (!node->ripple.pool.capacity) \
        return; \
    if (node->ripple.pool.capacity > 600) \
        node->ripple.pool.capacity = 600; \
    node->ripple.pool.records = HLib_AllocHeapMemBlock(node->ripple.pool.capacity * sizeof(WeatherRippleParticle), SHEN_NAME4('R', 'P', 'L', 'P')); \
    node->ripple.pool.activeCount = 0; \
    node->ripple.pool.renderCount = 0; \
    node->ripple.pool.fade = Weather_AllocateInterpolation(); \
    node->ripple.pool.availableCount = 0; \
    EFFE_SetRippleColour(node, kWeatherRipplePreset.colour); \
    SetRippleSize(node, kWeatherRipplePreset.size); \
    NodeSetRippleCount(node, 0.0f); \
    material(node); \
}

#define DEFINE_RAIN_POOL(name, material) \
void name(WeatherNodeData *node, float intensity) { \
    const WeatherRainPreset *preset; \
    if (!node || node->rain.pool.records) \
        return; \
    if (intensity > g_weatherNearRange) \
        intensity = g_weatherNearRange; \
    node->rain.pool.capacity = ((int32_t)(node->volume * intensity)); \
    if (!node->rain.pool.capacity) \
        return; \
    if (node->rain.pool.capacity > 1100) \
        node->rain.pool.capacity = 1100; \
    node->rain.pool.records = HLib_AllocHeapMemBlock(node->rain.pool.capacity * sizeof(WeatherSnowParticle), SHEN_NAME4('R', 'I', 'N', 'P')); \
    node->rain.pool.activeCount = 0; \
    node->rain.pool.renderCount = 0; \
    node->rain.pool.fade = Weather_AllocateInterpolation(); \
    node->rain.pool.availableCount = 0; \
    preset = &kWeatherRainPresets[0]; \
    SetRainSeed(node, preset->colour); \
    SetRainDimensions(node, preset->width, preset->height); \
    NodeSetRainVectors(node, &preset->velocity, &preset->velocityRange); \
    SetRainCount(node, 0.0f); \
    SetRainDamping(node, preset->damping); \
    material(node); \
}

DEFINE_RAIN_POOL(EFFE_InitializeVolumeRain, EFFE_InitializeVolumeRainMaterial)
DEFINE_RIPPLE_POOL(InitializeVolumeRipplePool, EFFE_InitializeVolumeRippleMaterial)

WeatherNodeData *AllocateCameraVolume(const Vector3 *center, float extent, float volumeFactor, float depth) {
    WeatherNodeData *node = (WeatherNodeData *)HLib_AllocHeapMemBlock(0x170, SHEN_NAME4('G', 'B', 'L', 'S'));
    (void)depth;
    EFFE_ClearWords((int32_t *)node, (int32_t *)((uint8_t *)node + 0x170 - sizeof(int32_t)));
    SetCameraVolumeSize(node, extent, extent, volumeFactor);
    SetCameraVolumeCenter(node, center, extent);
    EFFE_LinkWeatherNode(node);
    return node;
}

void FreeCameraVolume(WeatherNodeData *node) {
    if (!node)
        return;
    EFFE_UnlinkWeatherNode(node);
    EFFE_FreeRainPool(node);
    EFFE_FreeSnowPool(node);
    EFFE_FreeRipplePool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

void UpdateCameraRain(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces) {
    int32_t status;
    WeatherSnowParticle *particle;
    int32_t index;
    int32_t available;
    status = Weather_AdvanceInterpolation(node->rain.pool.fade);
    UpdateRainDrift(node, forces);
    UpdateRainOrientation(node, previousTarget, target);
    node->rain.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->rain.pool.fade);
    if (node->rain.pool.availableCount >= node->rain.pool.capacity)
        node->rain.pool.availableCount = node->rain.pool.capacity - 1;
    if (!status && EFFE_GetRainCountMode(node)) {
        available = node->rain.pool.availableCount;
        particle = (WeatherSnowParticle *)node->rain.pool.records;
        EFFE_SetRainCountMode(node, 0);
        node->rain.pool.activeCount = 0;
        index = 0;
        while (node->rain.pool.availableCount > 0) {
            EFFE_SpawnCameraRain(particle, node);
            ++particle;
            ++index;
        }
        for (; index < node->rain.pool.capacity; ++index) {
            EFFE_ResetCameraRain(particle);
            ++particle;
        }
        node->rain.fallHeight = -node->rain.velocity.y;
        node->rain.pool.availableCount = (int32_t)(((float)available * node->rain.fallHeight) / node->u.bounds.dimensionY);
        if (node->rain.pool.availableCount >= node->rain.pool.capacity)
            node->rain.pool.availableCount = node->rain.pool.capacity - 1;
        Weather_ResetInterpolation(node->rain.pool.fade, (float)node->rain.pool.availableCount);
    }
    if (!node->rain.pool.activeCount && !node->rain.pool.availableCount)
        node->rain.pool.renderCount = 0;
    else
        node->rain.pool.renderCount = node->rain.pool.capacity;
}

void UpdateCameraRippleBudget(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces) {
    SetRippleCameraHeight(node, eye->y);
    Weather_AdvanceInterpolation(node->ripple.pool.fade);
    node->ripple.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->ripple.pool.fade);
    if (node->ripple.pool.availableCount >= node->ripple.pool.capacity)
        node->ripple.pool.availableCount = node->ripple.pool.capacity - 1;
    if (!node->ripple.pool.availableCount)
        node->ripple.pool.renderCount = 0;
    else
        node->ripple.pool.renderCount = node->ripple.pool.capacity;
}

float WeatherCameraExtent(float depth, int32_t fieldOfView) {
    return (depth * TanFixed(fieldOfView / 2)) * 2.0f;
}

void SetCameraVolumeSize(WeatherNodeData *node, float x, float y, float z) {
    if (node)
        node->volume = (x * y) * z;
}

void SetCameraVolumeDepth(WeatherNodeData *node, float depth) {
    node->u.bounds.dimensionX = depth;
}

DEFINE_RAIN_POOL(InitializeCameraRainPool, EFFE_InitializeCameraRainMaterial)
DEFINE_RIPPLE_POOL(InitializeCameraRipplePool, EFFE_InitializeCameraRippleMaterial)

void SetCameraVolumeCenter(WeatherNodeData *node, const Vector3 *center, float extent) {
    float half = extent / 2.0f;
    node->u.bounds.maximumX = center->x + half;
    node->u.bounds.minimumX = center->x - half;
    node->u.bounds.maximumY = center->y + half;
    node->u.bounds.minimumY = center->y - half;
    node->u.bounds.maximumZ = center->z + half;
    node->u.bounds.minimumZ = center->z - half;
}

WeatherNodeData *AllocateClippedCameraVolume(const Vector3 *center, float extent, float volumeFactor, float depth) {
    WeatherNodeData *node = (WeatherNodeData *)HLib_AllocHeapMemBlock(sizeof(WeatherClippedVolume), SHEN_NAME4('G', 'B', 'L', 'S'));
    (void)depth;
    EFFE_ClearWords((int32_t *)node, (int32_t *)((uint8_t *)node + sizeof(WeatherClippedVolume) - sizeof(int32_t)));
    node->u.bounds.dimensionZ = -100000.0f;
    ((WeatherClippedVolume *)node)->secondaryClip.maximumY = -100000.0f;
    SetCameraVolumeSize(node, extent, extent, volumeFactor);
    SetCameraVolumeCenter(node, center, extent);
    EFFE_LinkWeatherNode(node);
    return node;
}

void FreeClippedCameraVolume(WeatherNodeData *node) {
    if (!node)
        return;
    EFFE_UnlinkWeatherNode(node);
    EFFE_FreeRainPool(node);
    EFFE_FreeSnowPool(node);
    EFFE_FreeRipplePool(node);
    HLib_FreeTaskDataDefault(((TaskData *)(node)));
}

void UpdateClippedCameraRain(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces, int32_t layer) {
    int32_t status;
    WeatherSnowParticle *particle;
    int32_t index;
    int32_t available;
    status = Weather_AdvanceInterpolation(node->rain.pool.fade);
    {
        float intensity = WEXE_GetRainIntensity();
        if (intensity > 1.0f)
            intensity = 1.0f;
        UpdateClippedRainParameters(node, intensity, layer);
    }
    UpdateRainDrift(node, forces);
    UpdateRainOrientation(node, previousTarget, target);
    node->rain.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->rain.pool.fade);
    if (node->rain.pool.availableCount >= node->rain.pool.capacity)
        node->rain.pool.availableCount = node->rain.pool.capacity - 1;
    if (!status && EFFE_GetRainCountMode(node)) {
        available = node->rain.pool.availableCount;
        particle = (WeatherSnowParticle *)node->rain.pool.records;
        EFFE_SetRainCountMode(node, 0);
        node->rain.pool.activeCount = 0;
        index = 0;
        while (node->rain.pool.availableCount > 0) {
            EFFE_SpawnClippedCameraRain(particle, node);
            ++particle;
            ++index;
        }
        for (; index < node->rain.pool.capacity; ++index) {
            EFFE_ResetClippedCameraRain(particle);
            ++particle;
        }
        node->rain.fallHeight = -node->rain.velocity.y;
        node->rain.pool.availableCount = (int32_t)(((float)available * node->rain.fallHeight) / node->u.bounds.dimensionY);
        if (node->rain.pool.availableCount >= node->rain.pool.capacity)
            node->rain.pool.availableCount = node->rain.pool.capacity - 1;
        Weather_ResetInterpolation(node->rain.pool.fade, (float)node->rain.pool.availableCount);
    }
    if (!node->rain.pool.activeCount && !node->rain.pool.availableCount)
        node->rain.pool.renderCount = 0;
    else
        node->rain.pool.renderCount = node->rain.pool.capacity;
}

void UpdateRippleBucket(WeatherNodeData *node, const Vector3 *eye, const Vector3 *previousTarget,
    const Vector3 *target, const Vector3 *forces) {
    UpdateClippedRippleParameters(WEXE_GetRainIntensity());
    SetRippleCameraHeight(node, eye->y);
    Weather_AdvanceInterpolation(node->ripple.pool.fade);
    node->ripple.pool.availableCount = (int32_t)Weather_GetInterpolationValue(node->ripple.pool.fade);
    if (node->ripple.pool.availableCount >= node->ripple.pool.capacity)
        node->ripple.pool.availableCount = node->ripple.pool.capacity - 1;
    if (!node->ripple.pool.availableCount)
        node->ripple.pool.renderCount = 0;
    else
        node->ripple.pool.renderCount = node->ripple.pool.capacity;
}

DEFINE_RAIN_POOL(InitializeClippedCameraRainPool, EFFE_InitializeClippedCameraRainMaterial)
DEFINE_RIPPLE_POOL(InitializeClippedCameraRipplePool, EFFE_InitializeClippedCameraRippleMaterial)
#undef DEFINE_RAIN_POOL
#undef DEFINE_RIPPLE_POOL
#endif

void EFFE_SetVolumeClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (!node)
        return;
    ((WeatherClippedVolume *)(node))->clipCornerX[0] = c0->x;
    ((WeatherClippedVolume *)(node))->clipCornerZ[0] = c0->y;
    ((WeatherClippedVolume *)(node))->clipCornerX[1] = c1->x;
    ((WeatherClippedVolume *)(node))->clipCornerZ[1] = c1->y;
    ((WeatherClippedVolume *)(node))->clipCornerX[2] = c2->x;
    ((WeatherClippedVolume *)(node))->clipCornerZ[2] = c2->y;
    ((WeatherClippedVolume *)(node))->clipCornerX[3] = c3->x;
    ((WeatherClippedVolume *)(node))->clipCornerZ[3] = c3->y;
    ((WeatherClippedVolume *)(node))->clipMinimumY = minimumY;
    node->u.bounds.dimensionZ = maximumY;
#if SHENMUE_IS_S1
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[0].y = c1->x - c0->x;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[1].y = c2->x - c1->x;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[2].y = c3->x - c2->x;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[3].y = c0->x - c3->x;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[0].x = c1->y - c0->y;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[1].x = c2->y - c1->y;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[2].x = c3->y - c2->y;
    ((WeatherClippedVolume *)(node))->clipEdgePerpendicular[3].x = c0->y - c3->y;
#endif
}

#if SHENMUE_IS_S1
void EFFE_SetVolumeSecondaryClip(WeatherNodeData *node, const Vector2 *c0, const Vector2 *c1, const Vector2 *c2, const Vector2 *c3, float minimumY, float maximumY) {
    if (!node)
        return;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerX[0] = c0->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerZ[0] = c0->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerX[1] = c1->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerZ[1] = c1->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerX[2] = c2->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerZ[2] = c2->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerX[3] = c3->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.cornerZ[3] = c3->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.minimumY = minimumY;
    ((WeatherClippedVolume *)(node))->secondaryClip.maximumY = maximumY;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[0].y = c1->x - c0->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[1].y = c2->x - c1->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[2].y = c3->x - c2->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[3].y = c0->x - c3->x;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[0].x = c1->y - c0->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[1].x = c2->y - c1->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[2].x = c3->y - c2->y;
    ((WeatherClippedVolume *)(node))->secondaryClip.edgePerpendicular[3].x = c0->y - c3->y;
}
#endif

void EFFE_UpdateWeatherGeometry(TaskData *unused) {
    if (g_effectsTaskState)
        SubmitRenderCallback(
#if SHENMUE_IS_S1
            EFFE_SubmitWeatherDraw,
#else
            EFFE_DrawWeatherNodes,
#endif
            g_weatherNodeHead);
}

void EFFE_InitializeWeatherCamera(float nearRange, float farRange, float height, float step) {
    g_weatherCameraState = ICAR();
    g_weatherFrameStep = step;
    g_weatherNearRange = nearRange;
    g_weatherFarRange = farRange;
    g_weatherCameraHeight = height;
    g_effectsTaskState = 0;
    g_effePauseState = 0;
    g_weatherNodeHead = nullptr;
    g_effeTask = HLib_EnqueueTaskWithoutParameter(EFFE_UpdateWeatherGeometry, 14, 8);
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
static WeatherNodeData *NextWeatherNode(WeatherNodeData *node) {
    if (!node)
        return nullptr;
    return node->next;
}

static void DisconnectWeatherNodes(WeatherNodeData *previous, WeatherNodeData *next) {
    if (previous)
        previous->next = nullptr;
    if (next)
        next->previous = nullptr;
}

void EFFE_DetachWeatherNode(WeatherNodeData *node);
void EFFE_ConnectWeatherNodes(WeatherNodeData *previous, WeatherNodeData *next);
WeatherNodeData *EFFE_GetWeatherTail(WeatherNodeData *node);
void EFFE_SetRainDrawEnabled(WeatherNodeData *node, int32_t enabled);
void EFFE_SetSnowDrawEnabled(WeatherNodeData *node, int32_t enabled);
void EFFE_SetRippleDrawEnabled(WeatherNodeData *node, int32_t enabled);

static void InsertWeatherNode(WeatherNodeData *previous, WeatherNodeData *node, WeatherNodeData *next) {
    EFFE_ConnectWeatherNodes(previous, node);
    EFFE_ConnectWeatherNodes(node, next);
}

void EFFE_LinkWeatherNode(WeatherNodeData *node) {
    WeatherNodeData *previous = EFFE_GetWeatherTail(g_weatherNodeHead);
    WeatherNodeData *next = nullptr;
    InsertWeatherNode(previous, node, next);
    if (!g_weatherNodeHead)
        g_weatherNodeHead = node;
    g_effectsTaskState = (int32_t)((uint32_t)g_effectsTaskState + 1U);
}

void EFFE_UnlinkWeatherNode(WeatherNodeData *node) {
    if (!node->previous)
        g_weatherNodeHead = node->next;
    EFFE_DetachWeatherNode(node);
    g_effectsTaskState = (int32_t)((uint32_t)g_effectsTaskState - 1U);
}

void EFFE_SetPaused(int32_t paused) {
    WeatherNodeData *node = g_weatherNodeHead;
    int32_t enabled;
    if (paused) {
        g_effePauseState = 1;
        enabled = 0;
    } else {
        g_effePauseState = 0;
        enabled = 1;
    }
    while (node) {
        EFFE_SetRainCallbacksEnabled(node, enabled);
        EFFE_SetSnowCallbacksEnabled(node, enabled);
        EFFE_SetRippleCallbacksEnabled(node, enabled);
        node = NextWeatherNode(node);
    }
}

int32_t EFFE_GetPaused() {
    return g_effePauseState;
}

void EFFE_UpdateWeatherDrawBits(int32_t enabled) {
    WeatherNodeData *node = g_weatherNodeHead;
    while (node) {
        EFFE_SetRainDrawEnabled(node, enabled);
        EFFE_SetSnowDrawEnabled(node, enabled);
        EFFE_SetRippleDrawEnabled(node, enabled);
        node = NextWeatherNode(node);
    }
}

void EFFE_DetachWeatherNode(WeatherNodeData *node) {
    WeatherNodeData *previous = node->previous;
    WeatherNodeData *next = node->next;
    DisconnectWeatherNodes(previous, node);
    DisconnectWeatherNodes(node, next);
    EFFE_ConnectWeatherNodes(previous, next);
}

void EFFE_ConnectWeatherNodes(WeatherNodeData *previous, WeatherNodeData *next) {
    if (previous)
        previous->next = next;
    if (next)
        next->previous = previous;
}

WeatherNodeData *EFFE_GetWeatherTail(WeatherNodeData *node) {
    while (node) {
        if (!node->next)
            return node;
        node = node->next;
    }
    return nullptr;
}
#else
void EFFE_LinkWeatherNode(WeatherNodeData *node) {
    WeatherNodeData *tail = g_weatherNodeHead;
    while (tail && tail->next)
        tail = tail->next;
    if (tail)
        tail->next = node;
    if (node)
        node->previous = tail;
    if (node)
        node->next = nullptr;
    if (!g_weatherNodeHead)
        g_weatherNodeHead = node;
#if SHENMUE_IS_S1
    g_effectsTaskState = ((int32_t)(((uint32_t)(g_effectsTaskState)) + 1U));
#else
    ++g_effectsTaskState;
#endif
}

void EFFE_UnlinkWeatherNode(WeatherNodeData *node) {
    WeatherNodeData *const previous = node->previous;
    WeatherNodeData *const next = node->next;
    if (!previous)
        g_weatherNodeHead = next;
    if (previous)
        previous->next = nullptr;
    node->previous = nullptr;
    node->next = nullptr;
    if (next)
        next->previous = nullptr;
    if (previous)
        previous->next = next;
    if (next)
        next->previous = previous;
#if SHENMUE_IS_S1
    g_effectsTaskState = ((int32_t)(((uint32_t)(g_effectsTaskState)) - 1U));
#else
    --g_effectsTaskState;
#endif
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_1() {
}

void EFFE_NoOp_2() {
}

int32_t EFFE_ReturnZero_0() {
    return 0;
}

void EFFE_NoOp_3() {
}

void EFFE_NoOp_4() {
}

void EFFE_NoOp_5() {
}

int32_t EFFE_ReturnOne_0() {
    return 1;
}

void EFFE_NoOp_6() {
}

void EFFE_NoOp_7() {
}

int32_t EFFE_ReturnOne_1() {
    return 1;
}
#endif

WeatherCaraData *EFFE_AllocateCara(int32_t fieldOfView) {
    WeatherCaraData *const data = ((WeatherCaraData *)(HLib_AllocHeapMemBlock(sizeof(WeatherCaraData), SHEN_NAME_VALUE(WEATHER_CARA))));
    EFFE_ClearWords(((int32_t *)(data)), ((int32_t *)(&data->windSecondary)));
    data->fieldOfView = fieldOfView;
    return data;
}

#if SHENMUE_IS_S1
void EFFE_FreeWeatherVolume(WeatherNodeData *node);

void EFFE_FreeCaraData(WeatherCaraData *camera) {
    EFFE_FreeWeatherVolume(camera->rainPrimary);
    EFFE_FreeWeatherVolume(camera->rainSecondary);
    EFFE_FreeSnowNode(camera->snowPrimary);
    EFFE_FreeSnowNode(camera->snowSecondary);
    EFFE_FreeWeatherVolume(camera->windSystem);
    HLib_FreeTaskDataDefault(((TaskData *)(camera)));
}

#if !defined(SHENMUE_S1_SHC)
void EFFE_FreeWeatherCara(WeatherCaraData *camera) {
    EFFE_FreeWeatherVolume(camera->rainPrimary);
    EFFE_FreeWeatherVolume(camera->rainSecondary);
    EFFE_FreeWeatherNode(camera->snowPrimary);
    EFFE_FreeWeatherNode(camera->snowSecondary);
    EFFE_FreeWeatherVolume(camera->windSystem);
    HLib_FreeTaskDataDefault(((TaskData *)(camera)));
}
#endif

void Weather_SetBudgetEnabled(int32_t enabled) {
    g_weatherBudgetEnabled = enabled;
}

int32_t Weather_GetBudgetEnabled() {
    return g_weatherBudgetEnabled;
}
#endif

WeatherCameraState *ICAR() {
    WeatherCameraState *const camera = ((WeatherCameraState *)(HLib_AllocHeapMemBlock(sizeof(WeatherCameraState), SHEN_NAME_VALUE(WEATHER_ICAR))));
    CAME_GetEyePosition(&camera->previousEye);
    CAME_GetEyePosition(&camera->eye);
    CAME_GetTargetPosition(&camera->previousTarget);
    CAME_GetTargetPosition(&camera->target);
    camera->direction.x = 0.0f;
    camera->previousDirection.x = 0.0f;
    camera->direction.y = 0.0f;
    camera->previousDirection.y = 0.0f;
    camera->direction.z = 0.0f;
    camera->previousDirection.z = 0.0f;
    return camera;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_InitializeCameraSnow(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    WeatherSnowSphere *sphere;
    float radius;

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;

    radius = SnowSphereRadius(camera->fieldOfView, 2.8f);
    if (!camera->snowPrimary)
        camera->snowPrimary = (WeatherNodeData *)AllocateSnowSphere(&center, radius, 0);
    sphere = (WeatherSnowSphere *)camera->snowPrimary;
    InitializeSphereSnowPool(&sphere->node, intensity);
    SetSnowSphereDepth(sphere, 2.8f);
    SetSnowSphereRadius(sphere, SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth), 0);
    sphere->node.snow.pool.availableCount = 0;
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;

    radius = SnowSphereRadius(camera->fieldOfView, 7.7999998f);
    if (!camera->snowSecondary)
        camera->snowSecondary = (WeatherNodeData *)AllocateSnowSphere(&center, radius, 1);
    sphere = (WeatherSnowSphere *)camera->snowSecondary;
    InitializeSphereSnowPool(&sphere->node, intensity);
    SetSnowSphereDepth(sphere, 7.7999998f);
    SetSnowSphereRadius(sphere, SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth), 1);
    sphere->node.snow.pool.availableCount = 0;
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;
}

void EFFE_InitializeClippedCameraSnow(WeatherCaraData *camera, float intensity) {
    Vector3 center;
    WeatherSnowSphere *sphere;
    float radius;

    center.x = center.y = center.z = 0.0f;

    radius = SnowSphereRadius(camera->fieldOfView, 2.8f);
    if (!camera->snowPrimary)
        camera->snowPrimary = (WeatherNodeData *)AllocateClippedSnowSphere(&center, radius, 0);
    sphere = (WeatherSnowSphere *)camera->snowPrimary;
    InitializeClippedSphereSnowPool(&sphere->node, intensity);
    SetSnowSphereDepth(sphere, 2.8f);
    SetSnowSphereRadius(sphere, SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth), 0);
    sphere->node.snow.pool.availableCount = 0;
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;

    radius = SnowSphereRadius(camera->fieldOfView, 7.7999998f);
    if (!camera->snowSecondary)
        camera->snowSecondary = (WeatherNodeData *)AllocateClippedSnowSphere(&center, radius, 1);
    sphere = (WeatherSnowSphere *)camera->snowSecondary;
    InitializeClippedSphereSnowPool(&sphere->node, intensity);
    SetSnowSphereDepth(sphere, 7.7999998f);
    SetSnowSphereRadius(sphere, SnowSphereRadius(CAME_GetFieldOfView(), sphere->depth), 1);
    sphere->node.snow.pool.availableCount = 0;
    sphere->previousRadius = sphere->radius;
    sphere->previousRadiusSquared = sphere->radiusSquared;
}
#endif

#endif
