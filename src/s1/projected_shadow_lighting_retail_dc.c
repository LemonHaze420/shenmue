#include "s1/shadow_volume_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/char_retail_dc.h"

void FindNearestShadowLights(const Vector3 *position, int32_t *nearest) {
    int32_t index;
    float best = 1000000.0f;
    float second = 1000000.0f;
    for (index = 0; index < 7; ++index) {
        float distance;
        if (GetRenderLightEnabled(index) != 1)
            continue;

        if (GetRenderLightBaseType(index) != 2) {
            Vector3 lightPosition;
            GetRenderLightPosition(index, &lightPosition);
            distance = CalculateDistanceSquaredBetweenPoints(position, &lightPosition);
        } else {
            distance = 0.0f;
        }
        if (!(second > distance))
            continue;
        if (best > distance) {
            second = best;
            best = distance;
            nearest[1] = nearest[0];
            nearest[0] = index;
        } else {
            second = distance;
            nearest[1] = index;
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
        if (state->flag[slot] == 1)
            continue;
        for (index = 0; index < 2; ++index) {
            if (state->lightIndex[slot] == candidates[index])
                break;
        }
        if (index == 2)
            state->flag[slot] = 1;
    }
    for (slot = 0; slot < 2; ++slot) {
        int32_t index;
        if (state->lightIndex[slot] == -1 || state->flag[slot] != 1)
            continue;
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
    for (slot = 0; slot < 2; ++slot) {
        int32_t index;
        if (state->lightIndex[slot] != -1)
            continue;
        for (index = 0; index < 2; ++index) {
            if (state->lightIndex[slot ^ 1] != candidates[index]) {
                state->lightIndex[slot] = candidates[index];
                state->flag[slot] = 0;
                break;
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
    const Vector3 *position, float *fade, CharacterShadowState *state, Character *character, int32_t *count, int32_t *mode) {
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

#endif
