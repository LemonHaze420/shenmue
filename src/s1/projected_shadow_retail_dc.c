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
    uint32_t mask;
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
        float opacity;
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
    int32_t slot;
    if (!g_projectedShadowsEnabled || !shadowModel || direction == 0.0f)
        return;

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
    CharacterShadowState *state;
    int32_t slot;
    Vector3 lightPoint;
    uint32_t mask;
    int32_t mode;
    int32_t count;
    float fade;
    float maximumScale;
    bool scaled;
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
