#include "platform/dc/model_render_dc.h"
#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include "platform/dc/matrix_dc.h"
#include <string.h>
#include <math.h>
#include <mathf.h>

#include "platform/dc/model_float_bits_dc.h"

ModelLocalLight g_modelLocalLights[kLightCount] = SHEN_ZERO;
ModelLocalLight *g_modelSelectedLights[kLightCount + 1] = SHEN_ZERO;
const uint32_t *g_modelVertexColours = 0;

static float Dot(const Vector3 *first, const Vector3 *second) {
    Vector3 source;
    source = *first;
    {
        Vector3 other;
        other = *second;
        return njInnerProduct(&source, &other);
    }
}

static float Sqrt(float value) {
    value = sqrtf(value);
    return value;
}

static float ReciprocalSqrt(float value) {
    value = njInvertSqrt(value);
    return value;
}

static void AccumulateLight(Vector3 *colour, const Vector3 *light, float amount) {
    colour->x = SHEN_FMA(amount, light->x, colour->x);
    colour->y = SHEN_FMA(amount, light->y, colour->y);
    colour->z = SHEN_FMA(amount, light->z, colour->z);

}

static void AccumulateVertexLight(Vector3 *colour, const BuiltInModelVertex *vertex, const ModelLocalLight *light) {
    if (light->type == 2) {
        const float amount = Dot(&vertex->normal, &light->direction);
        if (!(0.0f > amount))
            AccumulateLight(colour, &light->colour, amount);
        return;
    }
    {
        Vector3 delta;
        delta.x = light->position.x - vertex->position.x;
        delta.y = light->position.y - vertex->position.y;
        delta.z = light->position.z - vertex->position.z;
        {
            float amount = Dot(&delta, &vertex->normal);
            if (0.0f > amount)
                return;
            {
                const float square = Dot(&delta, &delta);
                if (!(light->rangeSquared > square))
                    return;
                {
                    const float inverseDistance = ReciprocalSqrt(square);
                    if (light->type == 4) {
#if SHENMUE_IS_S1
                        float cosine = light->direction.x * delta.x;
                        cosine = SHEN_FMA(light->direction.y, delta.y, cosine);
                        cosine = SHEN_FMA(light->direction.z, delta.z, cosine);
                        cosine = -cosine * inverseDistance;
#else
                        float cosine = -Dot(&delta, &light->direction) * inverseDistance;
#endif
                        if (light->coneCosine > cosine)
                            return;
                        cosine -= light->coneCosine;
                        cosine *= light->coneScale;
                        amount *= inverseDistance;
                        amount *= cosine;
                    } else if (light->type == 3) {
                        amount *= inverseDistance;
                    } else {
                        return;
                    }
                    {
                        float attenuation = inverseDistance * inverseDistance;
                        attenuation *= attenuation;
                        attenuation *= attenuation;
                        attenuation *= light->falloffPower;
                        if (!(attenuation > 1.0f))
                            amount *= attenuation;
                        AccumulateLight(colour, &light->colour, amount);
                    }
                }
            }
        }
    }
}

static uint32_t ColourByte(float value) {
    int32_t byte = (int32_t)(value * 255.0f);
    if (byte > 255)
        byte = 255;
    if (byte < 0)
        byte = 0;
    return (uint32_t)(byte);
}

void PrepareMultipleModelLights() {
    Matrix4x4_Push(0);
    njInvertMatrix(0);
    {
        uint32_t index;
        for (index = 0; index < kLightCount; ++index) {
            uint32_t *const source = g_lightRecords[index];
            if (!(int16_t)(source[0]))
                continue;
            {
                Vector3 direction;
                direction.x = ModelFloatFromBits(source[0x68 / 4]);
                direction.y = ModelFloatFromBits(source[0x6c / 4]);
                direction.z = ModelFloatFromBits(source[0x70 / 4]);
                TransformCurrentVector(&direction, &direction);
                source[0x80 / 4] = ModelFloatToBits(direction.x);
                source[0x84 / 4] = ModelFloatToBits(direction.y);
                source[0x88 / 4] = ModelFloatToBits(direction.z);
                {
                    Vector3 position;
                    position.x = ModelFloatFromBits(source[0x5c / 4]);
                    position.y = ModelFloatFromBits(source[0x60 / 4]);
                    position.z = ModelFloatFromBits(source[0x64 / 4]);
                    TransformCurrentPoint(&position, &position);
                    source[0x74 / 4] = ModelFloatToBits(position.x);
                    source[0x78 / 4] = ModelFloatToBits(position.y);
                    source[0x7c / 4] = ModelFloatToBits(position.z);
                    {
                        ModelLocalLight *light = &g_modelLocalLights[index];
                        light->type = (source[0] >> 16) & 7U;
                        light->luminance = ModelFloatFromBits(source[0x14 / 4]);
                        light->colour.x = ModelFloatFromBits(source[0x18 / 4]);
                        light->colour.y = ModelFloatFromBits(source[0x1c / 4]);
                        light->colour.z = ModelFloatFromBits(source[0x20 / 4]);
                        light->rangeSquared = ModelFloatFromBits(source[0x98 / 4]);
                        light->coneCosine = ModelFloatFromBits(source[0x58 / 4]);
                        light->coneScale = ModelFloatFromBits(source[0x9c / 4]);
                        light->falloffPower = ModelFloatFromBits(source[0x4c / 4]);
                        light->position = position;
                        light->direction = direction;
                    }
                }
            }
        }
    }
    MODEL_POP(1);
}

uint32_t SelectModelLightMask(const BuiltInModel *model, uint32_t mask) {
    uint32_t selected = 0;
    uint32_t index = 0;
    uint32_t selectedBit = 1U;
    do {
        const bool enabled = (mask & 1U) != 0;
        mask >>= 1;
        if (enabled) {
            const uint32_t *const source = g_lightRecords[index];
            const uint32_t type = (source[0] >> 16) & 7U;
            bool include = type == 2;
            if (type == 3 || type == 4) {
                Vector3 delta;
                delta.x = ModelFloatFromBits(source[0x74 / 4]) - model->centre.x;
                delta.y = ModelFloatFromBits(source[0x78 / 4]) - model->centre.y;
                delta.z = ModelFloatFromBits(source[0x7c / 4]) - model->centre.z;
                {
                    const float distance = Sqrt(Dot(&delta, &delta));
                    if (!(distance > ModelFloatFromBits(source[0xa0 / 4]) + model->radius)) {
                        include = type == 3 || model->radius > distance;
                        if (!include) {
                            Vector3 direction;
                            direction.x = ModelFloatFromBits(source[0x80 / 4]);
                            direction.y = ModelFloatFromBits(source[0x84 / 4]);
                            direction.z = ModelFloatFromBits(source[0x88 / 4]);
                            {
                                const float negativeDot = -Dot(&delta, &direction);
                                if (!(0.0f > negativeDot)) {
                                    const float inverseDistance = 1.0f / distance;
                                    const float cosine = negativeDot * inverseDistance;
                                    const float coneCosine = ModelFloatFromBits(source[0x58 / 4]);
                                    include = coneCosine > cosine;
                                    if (!include) {
                                        const float radiusRatio = model->radius * inverseDistance;
                                        const float sineMargin = ModelFloatFromBits(source[0xa4 / 4]) * radiusRatio;
                                        include = !(coneCosine * Sqrt(1.0f - radiusRatio * radiusRatio) - sineMargin > cosine);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (include)
                selected |= selectedBit;
        }
        ++index;
        selectedBit <<= 1;
    } while (mask);
    return selected;
}

ModelLocalLight *const *SelectModelLights(const BuiltInModel *model, uint32_t mask) {
    mask = SelectModelLightMask(model, mask);
    {
        uint32_t selected = 0;
        {
            uint32_t index;
            for (index = 0; mask; ++index, mask >>= 1) {
                if (mask & 1U)
                    g_modelSelectedLights[selected++] = &g_modelLocalLights[index];
            }
        }
        g_modelSelectedLights[selected] = 0;
        return g_modelSelectedLights;
    }
}

#if SHENMUE_IS_DEMO

static Vector3 CalculateModelVertexColour(const BuiltInModelVertex *vertex, uint32_t mask, const Vector3 *initial) {
    Vector3 colour;
    colour = *initial;
    {
        uint32_t index;
        for (index = 0; mask; ++index, mask >>= 1) {
            if (!(mask & 1U))
                continue;
            {
const uint32_t type = (uint16_t)(g_lightRecords[index][0] >> 16);
            if (type == 10 || type == 11 || type == 12)
                AccumulateVertexLight(&colour, vertex, &g_modelLocalLights[index]);
        
}
}
    }
    return colour;
}

static uint32_t AddColourByte(float value, uint32_t previous) {
    const int32_t addition = (int32_t)(value * 255.0f);
    int32_t result = (int32_t)((uint32_t)(addition) + previous);
    if (result > 255)
        result = 255;
    if (result < 0)
        result = 0;
    return (uint32_t)(result);
}

uint32_t *InitializeModelVertexColours(BuiltInModel *model, uint32_t *colours) {
    if (!colours)
        return 0;
    model->flags |= 0x10U;
    PrepareMultipleModelLights();
    {
const uint32_t mask = SelectModelLightMask(model, g_enabledLightMask);
    const BuiltInModelVertex *vertex = model->vertices;
    uint32_t remaining = (uint32_t)(model->vertexCount);
    do {
        Vector3 ambient;
        Vector3 colour;
        ambient.x = g_ambientLight.y;
        ambient.y = g_ambientLight.z;
        ambient.z = g_ambientLight.w;
        colour = CalculateModelVertexColour(vertex++, mask, &ambient);
        {
const uint32_t red = ColourByte(colour.x);
        const uint32_t green = ColourByte(colour.y);
        const uint32_t blue = ColourByte(colour.z);
        *colours++ = (red << 16) | (green << 8) | blue;
    
}
} while (--remaining);
    return colours + 1;

}
}

uint32_t *AddModelVertexColours(BuiltInModel *model, uint32_t *colours) {
    if (!colours)
        return 0;
    model->flags |= 0x10U;
    PrepareMultipleModelLights();
    {
const uint32_t mask = SelectModelLightMask(model, g_enabledLightMask);
    const BuiltInModelVertex *vertex = model->vertices;
    uint32_t remaining = (uint32_t)(model->vertexCount);
    do {
        Vector3 black = {0};
        Vector3 colour;
        colour = CalculateModelVertexColour(vertex++, mask, &black);
        {
const uint32_t previous = *colours;
        const uint32_t red = AddColourByte(colour.x, (previous >> 16) & 255U);
        const uint32_t green = AddColourByte(colour.y, (previous >> 8) & 255U);
        const uint32_t blue = AddColourByte(colour.z, previous & 255U);
        *colours++ = (red << 16) | (green << 8) | blue;
    
}
} while (--remaining);
    return colours + 1;

}
}
#endif

void TransformPrecolouredModelVertices(BuiltInModel *model) {
    ModelColouredProjectedVertex *output = (ModelColouredProjectedVertex *)(g_graphicsWorkspaceFront);
    const BuiltInModelVertex *vertices = model->vertices;
    const uint32_t *colours = g_modelVertexColours;
    uint32_t remaining = (uint32_t)(model->vertexCount);
    do {
        Vector4 point;
        TransformPosition(&vertices++->position, &point);
        {
            const float inverseDepth = 1.0f / point.w;
            output->colour = *colours++;
            output->inverseDepth = inverseDepth;
            output->y = point.y * inverseDepth;
            output->x = point.x * inverseDepth;
            ++output;
        }
    } while (--remaining);
    g_graphicsWorkspaceFrontSaved = (SHEN_BYTE *)(output);
}

void TransformMultipleLitModelVertices(BuiltInModel *model) {
    if (model->flags & 0x10U) {
        TransformPrecolouredModelVertices(model);
        return;
    }
    {
        ModelColouredProjectedVertex *output = (ModelColouredProjectedVertex *)(g_graphicsWorkspaceFront);
        ModelLocalLight *const *const lights = SelectModelLights(model, g_lightMaskByMode[0] | g_lightMaskByMode[1]);
        const BuiltInModelVertex *vertices = model->vertices;
        uint32_t remaining = (uint32_t)(model->vertexCount);
        do {
            BuiltInModelVertex vertex;
            vertex = *vertices++;
            {
                Vector3 colour;
                colour.x = g_ambientLight.y;
                colour.y = g_ambientLight.z;
                colour.z = g_ambientLight.w;
                {
                    uint32_t lightIndex;
                    for (lightIndex = 0; lights[lightIndex]; ++lightIndex) {
                        ModelLocalLight light;
                        light = *lights[lightIndex];
                        AccumulateVertexLight(&colour, &vertex, &light);
                    }
                }
                {
                    Vector4 point;
                    TransformPosition(&vertex.position, &point);
                    {
                        const float inverseDepth = 1.0f / point.w;
                        const uint32_t red = ColourByte(colour.x);
                        const uint32_t green = ColourByte(colour.y);
                        const uint32_t blue = ColourByte(colour.z);
                        output->inverseDepth = inverseDepth;
                        output->y = point.y * inverseDepth;
                        output->x = point.x * inverseDepth;
                        output->colour = (red << 16) | (green << 8) | blue;
                        ++output;
                    }
                }
            }
        } while (--remaining);
        g_graphicsWorkspaceFrontSaved = (SHEN_BYTE *)(output);
    }
}

#endif
