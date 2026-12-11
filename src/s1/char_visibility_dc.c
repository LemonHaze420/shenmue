#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/map_frustum_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/lighting_dc.h"
#include "s1/shadow_volume_dc.h"
#if SHENMUE_IS_S1
#include "s1/map_state_retail_dc.h"
#endif

int32_t g_characterMapOccluderCount = 0;
#if SHENMUE_IS_S1
float g_shadowRange = 0.0f;
float g_inverseShadowRange = 0.0f;

void lightSetShadowRange(float range) {
    if (0.099999995f > range)
        range = 0.099999995f;
    g_shadowRange = range;
    g_inverseShadowRange = 1.0f / range;
}

float lightGetShadowRange() noexcept {
    return g_shadowRange;
}

float lightGetInverseShadowRange() noexcept {
    return g_inverseShadowRange;
}

void InitializeMapShadowRange(void *chunk) {
    lightSetShadowRange(chunk ? ((const float *)(chunk))[2] : 14.0f);
}
#endif

int32_t CHAR_UpdateVisibility(Character *character, int32_t parameter);

void CLIP_Callback(TaskData *unused) {
    g_characterMapOccluderCount = COLS_GetMapOccluderCount();
    ForEachCewpEntityApplyCallback(0, CHAR_UpdateVisibility, 0);
}

int32_t CHAR_UpdateVisibility(Character *character, int32_t unused) {
    int32_t shadowVisible;
    Vector3 position;
    bool visible = false;
#if SHENMUE_IS_S1
    int32_t hasMotion;
    int32_t motionVisible;
#endif
    if (CHAR_HasMotionFlags(character, 3)) {
        int32_t occlusionVisible = 1;
#if SHENMUE_IS_S1
        hasMotion = MOTM_HasComponent(character);
        if (hasMotion) {
            motionVisible = CHAR_HasMotionFlags(character, 5);
            if (motionVisible) {
#else
        if (MOTM_HasComponent(character)) {
            if (CHAR_HasMotionFlags(character, 5)) {
#endif
                if (g_characterMapOccluderCount && !CHAR_IsMapOcclusionBypassed(character)) {
                    CHAR_GetCachedViewPosition(character, &position);
#if SHENMUE_IS_S1
                    position.z = -position.z;
#endif
                    occlusionVisible = COLS_TestViewOcclusionSphere(&position, 0.5f);
                }
                if (occlusionVisible)
                    visible = true;
            }
        } else {
            float radius;
            int32_t inFrustum;
#if SHENMUE_IS_S1
            visible = true;
#endif
            radius = CHAR_GetClipAngle(character);
            CHAR_GetPosition(character, &position);
            inFrustum = MT5_TestPrimaryClipSphere(&position, radius);
            if (inFrustum) {
                if (g_characterMapOccluderCount && !CHAR_IsMapOcclusionBypassed(character))
                    occlusionVisible = COLS_TestWorldOcclusionSphere(&position, radius);
#if SHENMUE_IS_DEMO
                if (occlusionVisible)
                    visible = true;
#endif
            }
            CHAR_SetMotionFlags(character, 1, inFrustum);
        }
        CHAR_SetMotionFlags(character, 2, occlusionVisible);
    }
    shadowVisible = 0;
    if ((visible || CHAR_IsForcedVisibilityCheck(character)) && CHAR_IsShadowEnabled(character)) {
#if SHENMUE_IS_S1
        if (hasMotion) {
            if (motionVisible) {
#else
        if (MOTM_HasComponent(character)) {
            if (CHAR_HasMotionFlags(character, 5)) {
#endif
#if SHENMUE_IS_S1
                const float distance = CHAR_GetCachedCullDistance(character) - CHAR_GetClipAngle(character) * 2.0f;
                if (distance < g_shadowRange)
                    shadowVisible = 1;
#else
                const float distance = CHAR_GetCachedCullDistance(character);
                const float radius = CHAR_GetClipAngle(character);
                if (distance - radius < g_shadowRange)
                    shadowVisible = 1;
#endif
            }
        } else {
#if SHENMUE_IS_S1
            shadowVisible = MT5_IsSphereWithinDistance(&position, CHAR_GetClipAngle(character) * 3.0f, g_shadowRange);
#else
            const float radius = CHAR_GetClipAngle(character);
            shadowVisible = MT5_IsSphereWithinDistance(&position, radius, g_shadowRange);
#endif
        }
    }
    CHAR_SetShadowVisible(character, shadowVisible);
    return 1;
}

#endif
