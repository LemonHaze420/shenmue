#include "shenmue_dc.h"
#include "s1/map_prelight_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/dynamic_map_dc.h"

#include <mathf.h>

int32_t g_cachedGlobalLightingAdjustFlag = 0;
Matrix4x4 g_modelDrawBaseMatrix = SHEN_ZERO;
MapSpotLightRenderRecord *g_selectedMapPrelights[kMapSpotLightCapacity + 1] = SHEN_ZERO;

static float Dot(const Vector3 *first, const Vector3 *second) {
    Vector3 left;
    Vector3 right;
    left = *first;
    right = *second;
    return njInnerProduct(&left, &right);
}

static float Sqrt(float value) {
    value = __builtin_sqrtf(value);
    return value;
}

static float ReciprocalSqrt(float value) {
    value = 1.0f / sqrtf(value);
    return value;
}

static float ConeDot(const Vector3 *first, const Vector3 *second) {
    float value = first->x * second->x;
    value = __builtin_fmaf(first->y, second->y, value);
    value = __builtin_fmaf(first->z, second->z, value);
    return value;
}

static void AccumulateColour(Vector3 *colour, const Vector3 *light, float amount) {
    const float red = __builtin_fmaf(amount, light->x, colour->x);
    const float green = __builtin_fmaf(amount, light->y, colour->y);
    const float blue = __builtin_fmaf(amount, light->z, colour->z);
    colour->x = red;
    colour->y = green;
    colour->z = blue;
}

static uint32_t ColourByte(float value) {
    int32_t byte = ((int32_t)(value * 255.0f));
    if (byte > 255)
        byte = 255;
    if (byte < 0)
        byte = 0;
    return ((uint32_t)(byte));
}

int32_t BuildActiveSpotLightRenderParams_MapSpotLightRenderRecord(MapSpotLightRenderRecord *lights) {
    int32_t count;
    uint32_t index;
    if (g_cachedGlobalLightingAdjustFlag == 1)
        return 0;
    count = 0;
    for (index = 0; index < 128; ++index) {
        MapSpotLightRenderRecord *light;
        float luminance;
        float red;
        float blue;
        const ShenmueLightSlot *slot = &(g_LightData->slots[index]);
        if (slot->enabled != 1 || !(slot->modeFlags & 8U))
            continue;
        light = &(lights[count]);
        light->modeFlags = ((int16_t)(slot->modeFlags));
        light->colour.x = slot->colourR;
        light->colour.y = slot->colourG;
        light->colour.z = slot->colourB;
        light->scaledColour.x = slot->colourR * slot->intensity;
        light->scaledColour.y = slot->colourG * slot->intensity;
        light->scaledColour.z = slot->colourB * slot->intensity;
        luminance = light->scaledColour.y * 0.59f;
        red = 0.29999998f;
        blue = 0.11f;
        luminance = __builtin_fmaf(red, light->scaledColour.x, luminance);
        luminance = __builtin_fmaf(blue, light->scaledColour.z, luminance);
        light->luminance = luminance;
        light->position = slot->position;
        light->negativeNormalizedDirection.x = -slot->direction.x;
        light->negativeNormalizedDirection.y = -slot->direction.y;
        light->negativeNormalizedDirection.z = -slot->direction.z;
        light->range = slot->range;
        light->rangeSquared = slot->range * slot->range;
        light->inverseRange = 1.0f / slot->range;
        light->attenuationShape = fast_powf_approx(slot->falloff * slot->range, 8.0f);
        light->coneSine = CalculateFixedSine(((uint32_t)(slot->coneAngle)));
        light->coneCosine = CalculateFixedCosine(((uint32_t)(slot->coneAngle)));
        light->coneScale = 1.0f / (-light->coneCosine + 1.0f);
        light->intensity = slot->intensity;
        ++count;
    }
    return count;
}

void TransformPrelightLights(MapSpotLightRenderRecord *lights, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        MapSpotLightRenderRecord *light = &(lights[index]);
        light->scaledColour.x = light->colour.x * light->intensity;
        light->scaledColour.y = light->colour.y * light->intensity;
        light->scaledColour.z = light->colour.z * light->intensity;
        Matrix4x4_Transform(&light->negativeNormalizedDirection, &light->transformedDirection);
        Matrix4x4_TransformPoint(&light->position, &light->transformedPosition);
    }
}

void TranslatePrelightLightsToModelSpace(MapSpotLightRenderRecord *lights, int32_t count) {
    int32_t index;
    Matrix4x4_Push(nullptr);
    Matrix4x4_NormalizeAndSetTransformMatrix();
    for (index = 0; index < count; ++index) {
        MapSpotLightRenderRecord *light = &(lights[index]);
        Matrix4x4_Transform(&light->transformedDirection, &light->localDirection);
        Matrix4x4_TransformPoint(&light->transformedPosition, &light->localPosition);
    }
    Matrix4x4_Pop(1);
}

void SelectMapPrelights(const Vector4 *sphere, MapSpotLightRenderRecord *lights, int32_t count) {
    MapSpotLightRenderRecord **output = g_selectedMapPrelights;
    do {
        bool selected = lights->modeFlags == 10;
        if (lights->modeFlags == 11 || lights->modeFlags == 12) {
            Vector3 delta;
            float distance;
            delta.x = lights->localPosition.x - sphere->x;
            delta.y = lights->localPosition.y - sphere->y;
            delta.z = lights->localPosition.z - sphere->z;
            distance = Sqrt(Dot(&delta, &delta));
            if (!(distance > lights->range + sphere->w)) {
                if (lights->modeFlags == 11 || sphere->w > distance) {
                    selected = true;
                } else {
                    const float inverseDistance = 1.0f / distance;
                    const float direction = -Dot(&delta, &lights->localDirection);
                    if (!(0.0f > direction)) {
                        const float cosine = direction * inverseDistance;
                        if (lights->coneCosine > cosine) {
                            selected = true;
                        } else {
                            const float relativeRadius = inverseDistance * sphere->w;
                            const float edge = lights->coneCosine * Sqrt(1.0f - relativeRadius * relativeRadius) - lights->coneSine * relativeRadius;
                            selected = !(edge > cosine);
                        }
                    }
                }
            }
        }
        if (selected)
            *output++ = lights;
        ++lights;
    } while (--count);
    *output = nullptr;
}

uint32_t *MT5_PrelightModelVertices(MapMeshPrefix *mesh, uint32_t *colours, MapSpotLightRenderRecord *lights, int32_t count) {
    Vector4 sphere;
    const MapPrelightVertex *vertex;
    uint32_t remaining;
    uint32_t *output;
    if (!colours)
        return nullptr;
    mesh->flags |= 0x10U;
    TranslatePrelightLightsToModelSpace(lights, count);
    sphere.x = mesh->centre.x;
    sphere.y = mesh->centre.y;
    sphere.z = mesh->centre.z;
    sphere.w = mesh->radius;
    SelectMapPrelights(&sphere, lights, count);
    vertex = ((const MapPrelightVertex *)(mesh->vertices));
    remaining = ((uint32_t)(mesh->vertexCount));
    output = colours;
    do {
        MapSpotLightRenderRecord *light;
        Vector3 colour;
        MapSpotLightRenderRecord **selected;
        colour.x = g_ambientLight.y;
        colour.y = g_ambientLight.z;
        colour.z = g_ambientLight.w;
        selected = g_selectedMapPrelights;
        for (light = *selected++; light; light = *selected++) {
            float amount;
            if (light->modeFlags == 10) {
                amount = Dot(&light->localDirection, &vertex->normal);
                if (0.0f > amount)
                    continue;
            } else {
                float square;
                float inverseDistance;
                float distancePower;
                float attenuation;
                Vector3 delta;
                delta.x = light->localPosition.x - vertex->position.x;
                delta.y = light->localPosition.y - vertex->position.y;
                delta.z = light->localPosition.z - vertex->position.z;
                amount = Dot(&delta, &vertex->normal);
                if (0.0f > amount)
                    continue;
                square = Dot(&delta, &delta);
                if (!(light->rangeSquared > square))
                    continue;
                if (light->modeFlags != 11 && light->modeFlags != 12)
                    continue;
                inverseDistance = ReciprocalSqrt(square);
                if (light->modeFlags == 12) {
                    float cosine = -ConeDot(&light->localDirection, &delta) * inverseDistance;
                    amount *= inverseDistance;
                    if (light->coneCosine > cosine)
                        continue;
                    cosine -= light->coneCosine;
                    cosine *= light->coneScale;
                    amount *= cosine;
                } else {
                    amount *= inverseDistance;
                }
                distancePower = inverseDistance * inverseDistance;
                distancePower *= distancePower;
                distancePower *= distancePower;
                attenuation = light->attenuationShape * distancePower;
                if (!(attenuation > 1.0f))
                    amount *= attenuation;
            }
            AccumulateColour(&colour, &light->scaledColour, amount);
        }
        *output++ = ColourByte(colour.x) << 16 | ColourByte(colour.y) << 8 | ColourByte(colour.z);
        ++vertex;
    } while (--remaining);
    return output + 1;
}

void hmdlPrelightNodeRecursive(Mt5Object *node, MapSpotLightRenderRecord *lights, int32_t count) {
    if (node->sibling)
        Matrix4x4_Push(nullptr);
    if (node->transform) {
        LoadMatrix(&g_modelDrawBaseMatrix);
        Matrix4x4_Multiply(node->transform);
    } else {
        const Vector3 *position = &node->position;
        Matrix4x4_preTranslate(position->x, position->y, position->z);
        if (node->rotation.z)
            Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
        if (node->rotation.y)
            Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
        if (node->rotation.x)
            Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
        {
            const Vector3 *scale = &node->scale;
            if (scale->x != 1.0f || scale->y != 1.0f || scale->z != 1.0f) {
                const Vector3 *applied = &node->scale;
                Matrix4x4_Scale(applied->x, applied->y, applied->z);
            }
        }
    }
    if (node->mesh) {
        ((MapMeshPrefix *)(node->mesh))->flags &= ~0x10U;
        if (node->attachment)
            MT5_PrelightModelVertices(((MapMeshPrefix *)(node->mesh)), ((uint32_t *)(node->attachment)), lights, count);
    }
    if (node->child)
        hmdlPrelightNodeRecursive(node->child, lights, count);
    if (node->sibling) {
        Matrix4x4_Pop(1);
        hmdlPrelightNodeRecursive(node->sibling, lights, count);
    }
}

void hmdlPrelightSpotLights(Mt5Object *model, MapSpotLightRenderRecord *lights, int32_t count) {
    if (!model)
        return;
    Matrix4x4_Push(nullptr);
    GetMatrix(&g_modelDrawBaseMatrix);
    hmdlPrelightNodeRecursive(model, lights, count);
    Matrix4x4_Pop(1);
}

#endif
