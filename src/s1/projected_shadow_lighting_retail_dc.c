#include "s1/shadow_volume_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/char_retail_dc.h"

void FindNearestShadowLights(const Vector3 *position, int32_t *nearest) {
    int32_t index;
    float distances[2];
    distances[0] = distances[1] = 1000000.0f;
    for (index = 0; index < 7; ++index) {
        float distance;
        if (GetRenderLightEnabled(index) == 1) {
            if (GetRenderLightBaseType(index) != 2) {
                Vector3 lightPosition;
                GetRenderLightPosition(index, &lightPosition);
                distance = CalculateDistanceSquaredBetweenPoints(position, &lightPosition);
            } else {
                distance = 0.0f;
            }
            if (distances[1] > distance) {
                if (distances[0] > distance) {
                    distances[1] = distances[0];
                    distances[0] = distance;
                    nearest[1] = nearest[0];
                    nearest[0] = index;
                } else {
                    distances[1] = distance;
                    nearest[1] = index;
                }
            }
        }
    }
}

void UpdateActiveShadowLightsAndTimers(const int32_t *nearest, CharacterShadowState *state, const Vector3 *position) {
    int32_t index;
    int32_t slot;
    int32_t candidates[2];
    volatile float distances[2];
    Vector3 lightPosition;
    for (index = 0; index < 2; ++index)
        candidates[index] = ((int32_t)(LGHT_GetShadowSourceIndex(nearest[index])));
    for (slot = 0; slot < 2; ++slot) {
        if (state->flag[slot] != 1) {
            for (index = 0; index < 2; ++index) {
                if (state->lightIndex[slot] == candidates[index])
                    break;
            }
            if (index == 2)
                state->flag[slot] = 1;
        }
    }
    for (slot = 0; slot < 2; ++slot) {
        int32_t index;
        if (state->lightIndex[slot] != -1 && state->flag[slot] == 1) {
            state->fade[slot] -= 0.024999999f;
            if (!(state->fade[slot] > 0.0f)) {
                state->fade[slot] = 0.0f;
                state->lightIndex[slot] = -1;
            }
            for (index = 0; index < 2; ++index) {
                if (candidates[index] == state->lightIndex[slot])
                    state->flag[slot] = 0;
            }
        }
    }
    for (slot = 0; slot < 2; ++slot) {
        int32_t index;
        if (state->lightIndex[slot] == -1) {
            for (index = 0; index < 2; ++index) {
                if (state->lightIndex[slot ^ 1] != candidates[index]) {
                    state->lightIndex[slot] = candidates[index];
                    state->flag[slot] = 0;
                    break;
                }
            }
        }
    }

    for (slot = 0; slot < 2; ++slot) {
        if (GetRenderLightBaseType(state->lightIndex[slot]) != 2) {
            GetLightPosition(state->lightIndex[slot], &lightPosition);
            distances[slot] = CalculateDistanceSquaredBetweenPoints(position, &lightPosition);
        }
    }
    if (distances[0] > distances[1]) {
        uint32_t flag;
        float fade;
        const int32_t lightIndex = state->lightIndex[0];
        state->lightIndex[0] = state->lightIndex[1];
        state->lightIndex[1] = lightIndex;
        flag = state->flag[0];
        state->flag[0] = state->flag[1];
        state->flag[1] = flag;
        fade = state->fade[0];
        state->fade[0] = state->fade[1];
        state->fade[1] = fade;
    }
}

float RecalculateLightParams(
    float direction, const Vector3 *position, Vector3 *lightPoint, CharacterShadowState *state, int32_t slot, ShadowPlane plane, int32_t mode) {
    int32_t enabled;
    uint32_t type;
    float intensity;
    Vector3 ray;
    volatile float pointAngle;
    volatile float directionAngle;
    float angle;
    intensity = direction;
    if (mode != 0) {
        enabled = GetLightEnabled(state->lightIndex[slot]);
        type = GetLightBaseType(state->lightIndex[slot]);
        intensity = -1.0f;
    } else {
        enabled = GetRenderLightEnabled(slot);
        type = GetRenderLightBaseType(slot);
    }
    if (direction == -2.0f)
        intensity = 1.0f;
    if (enabled == 1) {
        switch (type) {
        case 2:
            if (mode != 0)
                GetLightDirection(state->lightIndex[slot], &ray);
            else
                GetRenderLightDirection(slot, &ray);
            lightPoint->x = position->x - ray.x;
            lightPoint->y = position->y - ray.y;
            lightPoint->z = position->z - ray.z;
            if (intensity == -1.0f) {
                angle = (-njInnerProduct(&plane.normal, &ray) + -0.25f) * 40.0f / 0.75f;
                directionAngle = angle;
                intensity = CalculateFixedSine(((int32_t)(angle * 8192.0f / 45.0f)) & 0xffff);
            }
            break;
        case 3:
        case 4:
            if (mode != 0)
                GetLightPosition(state->lightIndex[slot], lightPoint);
            else
                GetRenderLightPosition(slot, lightPoint);
            {
                float height = lightPoint->y - position->y;
                if (2.0f > height && height > 0.0f)
                    lightPoint->y = position->y + 2.0f;
            }
            if (intensity == -1.0f) {
                ray.x = position->x - lightPoint->x;
                ray.y = position->y - lightPoint->y;
                ray.z = position->z - lightPoint->z;
                njUnitVector(&ray);
                angle = (-njInnerProduct(&plane.normal, &ray) + -0.25f) * 40.0f / 0.75f;
                pointAngle = angle;
                intensity = CalculateFixedSine(((int32_t)(angle * 8192.0f / 45.0f)) & 0xffff);
                if (0.0f > intensity)
                    intensity = 0.0f;
                if (mode != 0) {
                    if (!state->flag[slot]) {
                        const float delta = intensity - state->fade[slot];
                        const float step = 0.024999999f;
                        if ((0.0f > delta ? -delta : delta) > step) {
                            if (delta >= 0.0f)
                                state->fade[slot] += step;
                            else
                                state->fade[slot] -= step;
                        } else {
                            state->fade[slot] = intensity;
                        }
                    }
                    if (state->fade[slot] > 1.0f)
                        state->fade[slot] = 1.0f;
                    else if (state->fade[slot] < 0.0f)
                        state->fade[slot] = 0.0f;
                    intensity = state->fade[slot];
                }
            }
            break;
        }
        if (0.0f > intensity)
            intensity = 0.0f;
        else if (intensity > 1.0f)
            intensity = 1.0f;
    } else {
        intensity = 0.0f;
    }
    return intensity;
}

uint32_t ComputeShadowFadeAndActiveLights(
    const Vector3 *position, float *fade, CharacterShadowState *state, register Character *character, int32_t *count, int32_t *mode) {
    Vector3 view;
    float distance;
    uint32_t mask;
    DisableLightingForShadow();

    Matrix4x4_TransformPoint(position, &view);
    distance = CalculatePlanarMagnitude(view.x, view.z);
    *fade = -(distance * lightGetInverseShadowRange()) + 1.0f;
    if (0.0f > *fade)
        *fade = 0.0f;
    else if (*fade > 1.0f)
        *fade = 1.0f;
    mask = character ? CHAR_GetLightMask(character) : g_defaultLightMask;
    if (g_prevCachedGlobalLightingAdjustFlag == 3) {
        int32_t nearest[2];
        *count = 2;
        *mode = 1;
        nearest[0] = -1;
        nearest[1] = -1;
        FindNearestShadowLights(position, nearest);
        UpdateActiveShadowLightsAndTimers(nearest, state, position);
    } else {
        *count = 29;
        *mode = 0;
    }
    return mask;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void * GetShadowMeshData2(void) {
    return g_shadowMeshData;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
void * GetShadowMeshData3(void) {
    return g_shadowMeshData;
}
#endif

#if SHENMUE_S1_DC_WESTERN
void * GetShadowMeshData3(void) {
    return g_shadowMeshData;
}
#endif

#endif

#include "s1/shadow_volume_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_retail_dc.h"

int32_t g_projectedShadowsEnabled = 1;

void BeginProjectedShadow(Vector3 position, Vector3 lightPoint, ShadowPlane plane) {
    Vector3 offset;
    Matrix4x4_Push(nullptr);
    ResetGraphicsWorkspace();
    offset.x = position.x - lightPoint.x;
    offset.y = position.y - lightPoint.y;
    offset.z = position.z - lightPoint.z;
    ApplyPlanarShadowProjection(&plane, &offset);
}

void DrawProjectedMotionShadow(const Vector3 *position, Mt5Object *model, Mt5Object *shadowModel, Character *character, float height, float direction) {
    ShadowPlane plane;
    CharacterShadowState *state;
    int32_t slot;
    Vector3 lightPoint;
    register uint32_t mask;
    int32_t mode;
    int32_t count;
    float fade;
    Vector3 eye;
    if (!g_projectedShadowsEnabled || !shadowModel)
        return;
    state = GetCharacterShadowState(character);
    if (direction == 0.0f)
        return;

    CAME_GetEyePosition(&eye);
    if (!(eye.y > height))
        return;
    plane.point.x = 0.0f;
    plane.point.y = height + 0.012999999f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    if (model != shadowModel) {
        MOTN_ClearModelTransforms(shadowModel);
        MT5_CopyModelTransforms(model, shadowModel);
    }

    mask = ComputeShadowFadeAndActiveLights(position, &fade, state, character, &count, &mode);

    for (slot = 0; slot < count; ++slot) {
        register float opacity;
        if (mode == 0 || (mode == 1 && state->lightIndex[slot] >= 0)) {
            if (((mask >> slot) & 1U) == 1) {
                opacity = RecalculateLightParams(direction, position, &lightPoint, state, slot, plane, mode) * fade;
                if (opacity != 0.0f) {
                    BeginProjectedShadow(*position, lightPoint, plane);
                    CharacterHandler_AlphaDraw(shadowModel, opacity);
                    Matrix4x4_Pop(1);
                }
            }
        }
    }
    RestoreLightingAfterShadow();
}

void DrawProjectedCharacterShadowWithState(CharacterDrawCallback draw, const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, void *posedModel,
    void *shadowModel, Character *character, CharacterShadowState *state, float groundHeight, float direction) {
    ShadowPlane plane;
    Vector3 eye;
    bool scaled;
    float maximumScale;
    float fade;
    int32_t count;
    int32_t mode;
    uint32_t mask;
    Vector3 lightPoint;
    register int32_t slot;
    if (!g_projectedShadowsEnabled || !shadowModel || direction == 0.0f)
        return;

    CAME_GetEyePosition(&eye);
    if (!(eye.y > groundHeight))
        return;
    plane.point.x = 0.0f;
    plane.point.y = groundHeight + 0.0129999997f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
        scaled = true;
        maximumScale = scale->x;
        if (scale->y > maximumScale)
            maximumScale = scale->y;
        if (scale->z > maximumScale)
            maximumScale = scale->z;
    } else {
        scaled = false;
        maximumScale = 1.0f;
    }

    mask = ComputeShadowFadeAndActiveLights(position, &fade, state, character, &count, &mode);

    for (slot = 0; slot < count; ++slot) {
        float opacity;
        if (mode == 0 || (mode == 1 && state->lightIndex[slot] >= 0)) {
            if (((mask >> slot) & 1U) == 1) {
                opacity = RecalculateLightParams(direction, position, &lightPoint, state, slot, plane, mode);
                opacity *= fade;
                if (opacity != 0.0f) {
                    BeginProjectedShadow(*position, lightPoint, plane);
                    Matrix4x4_preTranslate(position->x, position->y, position->z);
                    if (((const int32_t *)rotation)[2])
                        Matrix4x4_RotateAroundZ_Wrapper(((const int32_t *)rotation)[2]);
                    if (((const int32_t *)rotation)[1])
                        Matrix4x4_RotateAroundY_Wrapper(((const int32_t *)rotation)[1]);
                    if (((const int32_t *)rotation)[0])
                        Matrix4x4_RotateAroundX_Wrapper(((const int32_t *)rotation)[0]);
                    if (scaled)
                        Matrix4x4_Scale(scale->x, scale->y, scale->z);
                    SetModelScale(maximumScale);
                    draw(shadowModel, opacity);
                    SetModelScale(1.0f);
                    Matrix4x4_Pop(1);
                }
            }
        }
    }
    RestoreLightingAfterShadow();
}

void DrawProjectedCharacterShadow(CharacterDrawCallback draw, const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, void *posedModel,
    void *shadowModel, Character *character, float groundHeight, float direction) {
    CharacterShadowState *state = GetCharacterShadowState(character);
    DrawProjectedCharacterShadowWithState(draw, position, rotation, scale, posedModel, shadowModel, character, state, groundHeight, direction);
}

void DrawProjectedBuiltInShadow(
    const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, BuiltInModel *model, Character *character, float groundHeight, float direction) {
    ShadowPlane plane;
    register CharacterShadowState *state;
    register int32_t slot;
    Vector3 lightPoint;
    register uint32_t mask;
    int32_t mode;
    int32_t count;
    float fade;
    register float maximumScale;
    register bool scaled;
    Vector3 eye;
    if (!g_framePresentationPermission || !g_projectedShadowsEnabled || !model)
        return;
    state = GetCharacterShadowState(character);

    CAME_GetEyePosition(&eye);
    if (!(eye.y > groundHeight))
        return;
    plane.point.x = 0.0f;
    plane.point.y = groundHeight + 0.012999999f;
    plane.point.z = 0.0f;
    plane.normal.x = 0.0f;
    plane.normal.y = 1.0f;
    plane.normal.z = 0.0f;
    if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
        scaled = true;
        maximumScale = scale->x;
        if (scale->y > maximumScale)
            maximumScale = scale->y;
        if (scale->z > maximumScale)
            maximumScale = scale->z;
    } else {
        scaled = false;
        maximumScale = 1.0f;
    }
    maximumScale *= 2.0f;

    mask = ComputeShadowFadeAndActiveLights(position, &fade, state, character, &count, &mode);

    for (slot = 0; slot < count; ++slot) {
        float opacity;
        if (mode == 0 || (mode == 1 && state->lightIndex[slot] >= 0)) {
            if (((mask >> slot) & 1U) == 1) {
                opacity = RecalculateLightParams(direction, position, &lightPoint, state, slot, plane, mode) * fade;
                if (opacity != 0.0f) {
                    BeginProjectedShadow(*position, lightPoint, plane);
                    Matrix4x4_preTranslate(position->x, position->y, position->z);
                    if (((const int32_t *)rotation)[2])
                        Matrix4x4_RotateAroundZ_Wrapper(((const int32_t *)rotation)[2]);
                    if (((const int32_t *)rotation)[1])
                        Matrix4x4_RotateAroundY_Wrapper(((const int32_t *)rotation)[1]);
                    if (((const int32_t *)rotation)[0])
                        Matrix4x4_RotateAroundX_Wrapper(((const int32_t *)rotation)[0]);
                    if (scaled)
                        Matrix4x4_Scale(scale->x, scale->y, scale->z);
                    SetModelScale(maximumScale);
                    if (opacity == 1.0f)
                        DrawBuiltInModel(model);
                    else
                        DrawBuiltInModelAlpha(model, opacity);
                    SetModelScale(1.0f);
                    Matrix4x4_Pop(1);
                }
            }
        }
    }
    RestoreLightingAfterShadow();
}

#endif
