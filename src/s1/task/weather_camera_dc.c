#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include "s1/render_callbacks_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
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

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t EFFE_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t EFFE_ReturnOne_0() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void EFFE_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t EFFE_ReturnOne_1() {
    return 1;
}
#endif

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

void EFFE_FreeWeatherCara(WeatherCaraData *camera) {
    EFFE_FreeWeatherVolume(camera->rainPrimary);
    EFFE_FreeWeatherVolume(camera->rainSecondary);
    EFFE_FreeWeatherNode(camera->snowPrimary);
    EFFE_FreeWeatherNode(camera->snowSecondary);
    EFFE_FreeWeatherVolume(camera->windSystem);
    HLib_FreeTaskDataDefault(((TaskData *)(camera)));
}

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

#endif
