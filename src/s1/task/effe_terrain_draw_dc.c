#include "shenmue_dc.h"
#include "s1/task/effe_terrain_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/model_render_dc.h"
#include <mathf.h>
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/model_types_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/model_packets_dc.h"
#include <machine.h>
#endif

TerrainColourEntry g_terrainColourBuffer[289] = SHEN_ZERO;

#if defined(SHENMUE_S1_SHC)
void EFFE_BuildTerrainUVs(int32_t divisionsX, int32_t divisionsZ, BuiltInModel *model) {
    int32_t row;
    uint32_t *first;
    uint32_t *second;
    uint32_t *chunk = (uint32_t *)model->polygons;
    uint32_t uvs[289];
    uint32_t *output = uvs;
    float stepZ;
    float stepX;
    row = 0;
    stepZ = (float)(16 / divisionsZ);
    stepX = (float)(16 / divisionsX);
    for (; row < 17; ++row) {
        int32_t column;
        const int16_t u = (int32_t)(((float)row * 256.0f) / stepX);
        for (column = 0; column < 17; ++column) {
            const int16_t v = (int32_t)(((float)column * 256.0f) / stepZ);
            *output++ = ((uint32_t)u << 16) | (uint16_t)v;
        }
    }
    first = uvs;
    second = uvs + 17;
    for (;;) {
        uint32_t strip;
        int32_t pairs;
        uint32_t type = *chunk;
        const int32_t size = (int32_t)type >> 8;
        type &= 255U;
        switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            chunk += 5;
            strip = *chunk++;
            pairs = 17;
            while (strip--) {
                const int32_t count = (int32_t)*chunk++;
                uint32_t remaining = count > 0 ? (uint32_t)count : 0U - (uint32_t)count;
                while (remaining--) {
                    if (pairs > 0) {
                        if (*chunk++ & 1U) {
                            chunk += 5;
                            *chunk = *first++;
                            chunk += 9;
                            *chunk = *second++;
                            chunk += 3;
                            --remaining;
                        }
                        --pairs;
                    } else if (*chunk++ & 1U) {
                        chunk += 5;
                        *chunk = *second++;
                        chunk += 3;
                    }
                }
            }
            break;
        case 7:
            ++chunk;
            *chunk++ = 256;
            break;
        case 255:
            return;
        default:
            chunk = (uint32_t *)((SHEN_BYTE *)chunk + size);
            break;
        }
    }
}

#define OFFSET_TERRAIN_UV(cursor) \
    do { \
        const uint32_t packed = *(cursor); \
        int16_t u = (int16_t)(packed >> 16); \
        int16_t v = (int16_t)((packed << 16) >> 16); \
        u += offsetU; \
        v += offsetV; \
        *(cursor) = ((uint32_t)(uint16_t)u << 16) | (uint16_t)v; \
    } while (0)

void EFFE_OffsetTerrainUVs(int16_t offsetU, int16_t offsetV, BuiltInModel *model) {
    uint32_t *chunk = ((uint32_t *)(model->polygons));
    for (;;) {
        uint32_t strip;
        int32_t pairs;
        uint32_t type = *chunk;
        const int32_t size = (int32_t)type >> 8;
        type &= 255U;
        switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            chunk += 5;
            strip = *chunk++;
            pairs = 17;
            while (strip--) {
                const int32_t count = (int32_t)*chunk++;
                uint32_t remaining = count > 0 ? (uint32_t)count : 0U - (uint32_t)count;
                while (remaining--) {
                    if (pairs > 0) {
                        if (*chunk++ & 1U) {
                            chunk += 5;
                            OFFSET_TERRAIN_UV(chunk);
                            chunk += 9;
                            OFFSET_TERRAIN_UV(chunk);
                            chunk += 3;
                            --remaining;
                        }
                        --pairs;
                    } else if (*chunk++ & 1U) {
                        chunk += 5;
                        OFFSET_TERRAIN_UV(chunk);
                        chunk += 3;
                    }
                }
            }
            break;
        case 255:
            return;
        default:
            chunk = (uint32_t *)((SHEN_BYTE *)chunk + size);
            break;
        }
    }
}

#undef OFFSET_TERRAIN_UV
#endif

#if defined(SHENMUE_S1_SHC)
#pragma inline(CopyTerrainColourSeams)
#if !SHENMUE_IS_S1
#pragma inline(LitTerrainColour)
#endif
#endif
static void CopyTerrainColourSeams() {
    int32_t index;
    int32_t row;
    int32_t column;
    for (index = 0; index < 2; ++index) {
        g_terrainColourBuffer[index + 32].diffuse = g_terrainColourBuffer[index].diffuse;
        g_terrainColourBuffer[index + 32].specular = g_terrainColourBuffer[index].specular;
    }
    for (row = 2; row < 17; ++row) {
        g_terrainColourBuffer[row * 17 + 16].diffuse = g_terrainColourBuffer[row * 17].diffuse;
        g_terrainColourBuffer[row * 17 + 16].specular = g_terrainColourBuffer[row * 17].specular;
    }
    for (column = 0; column < 17; ++column) {
        g_terrainColourBuffer[column + 272].diffuse = g_terrainColourBuffer[column * 2].diffuse;
        g_terrainColourBuffer[column + 272].specular = g_terrainColourBuffer[column * 2].specular;
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void StageTransposeMatrix(void);
void Vector3_OuterProduct(const Vector3 *first, const Vector3 *second, Vector3 *out);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
#else
static uint32_t LitTerrainColour(uint32_t colour, float intensity) {
    const uint32_t red = (int32_t)((int32_t)((colour >> 16) & 255U) * intensity);
    const uint32_t green = (int32_t)((int32_t)((colour >> 8) & 255U) * intensity);
    const uint32_t blue = (int32_t)((int32_t)(colour & 255U) * intensity);
    return (colour & 0xff000000U) | (red << 16U) | (green << 8U) | blue;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(EmitTerrainColour)
#endif
static void EmitTerrainColour(TerrainColourEntry **output, float height, const Vector3 *first, const Vector3 *second, const Vector3 *light,
    uint32_t colour, int32_t mode) {
#if SHENMUE_IS_S1
    float ambient;
#endif
    float intensity;
    float diffuse;
    Vector3 normal;
    normal.x = first->y * second->z - first->z * second->y;
    normal.y = first->z * second->x - first->x * second->z;
    normal.z = first->x * second->y - first->y * second->x;
    njUnitVector(&normal);
#if SHENMUE_IS_S1
    ambient = mode == 2 ? 0.299999983f : g_ambientLight.x;
    intensity = njInnerProduct(&normal, light) + ambient;
#else
    intensity = njInnerProduct(&normal, light) + g_ambientLight.x;
#endif
    diffuse = intensity > 1.0f ? 1.0f : intensity < 0.0f ? 0.0f : intensity;
    (*output)->height = height;
    (*output)->diffuse = LitTerrainColour(colour, diffuse);
    if (mode) {
#if SHENMUE_IS_S1
        if (intensity < 0.369999976f)
            intensity = 0.0f;
        else {
            intensity = fast_powf_approx(intensity, 16.0f);
            if (intensity > 1.0f)
                intensity = 1.0f;
        }
#else
        intensity = powf(intensity, 16.0f);
        intensity = intensity > 1.0f ? 1.0f : intensity < 0.0f ? 0.0f : intensity;
#endif
        (*output)->specular = LitTerrainColour(colour, intensity);
    } else {
        (*output)->specular = 0xff000000U;
    }
    ++(*output);
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
static uint32_t *BeginTerrainChunk(uint32_t *chunk, const TerrainChannel *channel) {
    int32_t index;
    chunk[0] = (chunk[0] & 0xffffff00U) | ((channel->flags & 1U) ? 3U : 4U);
    for (index = 0; index < 4; ++index)
        chunk[index + 1] = channel->context[index];
    return chunk + 6;
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(OffsetTerrainUV)
#endif
static uint32_t OffsetTerrainUV(uint32_t uv, int16_t u, int16_t v, int32_t wrapU, int32_t wrapV, int32_t period) {
    const uint16_t high = ((uint16_t)(((int16_t)(uv >> 16U)) + u - wrapU * period));
    const uint16_t low = ((uint16_t)(((int16_t)(uv)) + v - wrapV * period));
    return (((uint32_t)(high)) << 16U) | low;
}

static void StoreTerrainVertex(uint32_t *vertex, SHEN_CREF(TerrainColourEntry *) colour) {
    vertex[1] = (*(const uint32_t *)&(colour->height));
    vertex[7] = colour->diffuse;
    vertex[8] = colour->specular;
    ++colour;
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define TERRAIN_EDGES(origin, other) \
    do { \
        first.x = (other)->x - (origin)->x; \
        first.y = (other)->y - (origin)->y; \
        first.z = (other)->z - (origin)->z; \
        second.x = next->x - (origin)->x; \
        second.y = next->y - (origin)->y; \
        second.z = next->z - (origin)->z; \
    } while (0)

#define TERRAIN_TRIANGLE(row, column) \
    do { \
        top->x = (float)(row) * spacing; \
        top->y = terrain->real[(row)][(column)]; \
        top->z = (float)(column) * spacing; \
        bottom->x = top->x + spacing; \
        bottom->y = terrain->real[(row) + 1][(column)]; \
        bottom->z = top->z; \
        next->x = top->x; \
        next->y = *(const float *)((const SHEN_BYTE *)&terrain->real + (row) * sizeof(terrain->real[0]) \
            + ((column) + 1) * sizeof(float)); \
        next->z = top->z + spacing; \
    } while (0)

#define SHADE_TERRAIN_VERTEX(vertex, ambientValue) \
    do { \
        Vector3_NormalizeInPlace(&normal); \
        output->height = (vertex)->y; \
        intensity = Vector3_InnerProduct(&normal, (const Vector3 *)&lightRecord[0x80 / 4]) + (ambientValue); \
        diffuse = intensity; \
        if (diffuse > 1.0f) \
            diffuse = 1.0f; \
        else if (diffuse < 0.0f) \
            diffuse = 0.0f; \
        r = (int32_t)(red * diffuse); \
        g = (int32_t)(green * diffuse); \
        b = (int32_t)(blue * diffuse); \
        output->diffuse = ((uint32_t)r << 16) | ((uint32_t)g << 8) | alpha | (uint32_t)b; \
    } while (0)

#define SHADE_TERRAIN_SPECULAR() \
    do { \
        if (intensity < 0.369999976f) { \
            r = g = b = 0; \
        } else { \
            intensity = powf(intensity, 16.0f); \
            if (intensity > 1.0f) \
                intensity = 1.0f; \
            r = (int32_t)(red * intensity); \
            g = (int32_t)(green * intensity); \
            b = (int32_t)(blue * intensity); \
        } \
        output->specular = ((uint32_t)r << 16) | ((uint32_t)g << 8) | alpha | (uint32_t)b; \
    } while (0)

void EFFE_ComputeTerrainLighting(int16_t index, float spacing, int32_t mode) {
    Vector3 points[3];
    Vector3 first;
    Vector3 second;
    Vector3 normal;
    Vector3 *top;
    Vector3 *bottom;
    Vector3 *next;
    float ambient = 0.299999983f;
    const TerrainEffect *terrain = &g_terrainEffects[index];
    const uint32_t colour = terrain->colour;
    const uint32_t alpha = colour & 0xff000000U;
    int32_t red = ((int32_t)colour & 0xff0000) >> 16;
    int32_t green = ((int32_t)colour & 0xff00) >> 8;
    int32_t blue = colour & 0xff;
    TerrainColourEntry *output = g_terrainColourBuffer;
    int32_t row;
    int32_t column;
    int32_t r;
    int32_t g;
    int32_t b;
    float intensity;
    float diffuse;
    const float *ambientLight;
    const uint32_t *lightRecord;

    StageTransposeMatrix();
    Matrix4x4_Transform((const Vector3 *)&g_lightRecords[0][0x68 / 4], (Vector3 *)&g_lightRecords[0][0x80 / 4]);
    StageTransposeMatrix();

    ambientLight = &g_ambientLight.x;
    top = &points[0];
    bottom = &points[1];
    next = &points[2];
    lightRecord = g_lightRecords[0];
    if (mode) {
        switch (mode) {
        case 1:
            ambient = *ambientLight;
            break;
        case 2:
            red = (int32_t)(red * (*ambientLight));
            green = (int32_t)(green * (*ambientLight));
            blue = (int32_t)(blue * (*ambientLight));
            ambient = 0.299999983f;
            break;
        }
        for (row = 0; row < 16; ++row) {
            for (column = 0; column < 17; ++column) {
                TERRAIN_TRIANGLE(row, column);
                if (!row) {
                    TERRAIN_EDGES(top, bottom);
                    Vector3_OuterProduct(&second, &first, &normal);
                    SHADE_TERRAIN_VERTEX(top, ambient);
                    SHADE_TERRAIN_SPECULAR();
                    ++output;
                }
                TERRAIN_EDGES(bottom, top);
                Vector3_OuterProduct(&first, &second, &normal);
                SHADE_TERRAIN_VERTEX(bottom, ambient);
                SHADE_TERRAIN_SPECULAR();
                ++output;
            }
        }
    } else {
        for (row = 0; row < 16; ++row) {
            for (column = 0; column < 17; ++column) {
                TERRAIN_TRIANGLE(row, column);
                if (!row) {
                    TERRAIN_EDGES(top, bottom);
                    Vector3_OuterProduct(&second, &first, &normal);
                    SHADE_TERRAIN_VERTEX(top, *ambientLight);
                    output->specular = 0xff000000U;
                    ++output;
                }
                TERRAIN_EDGES(bottom, top);
                Vector3_OuterProduct(&first, &second, &normal);
                SHADE_TERRAIN_VERTEX(bottom, *ambientLight);
                output->specular = 0xff000000U;
                ++output;
            }
        }
    }
    CopyTerrainColourSeams();
}

#undef SHADE_TERRAIN_VERTEX
#undef SHADE_TERRAIN_SPECULAR
#undef TERRAIN_TRIANGLE
#undef TERRAIN_EDGES
#else
void EFFE_ComputeTerrainLighting(int16_t index, float spacing, int32_t mode) {
#if SHENMUE_IS_S1
    Vector3 direction;
#endif
    Vector3 light;
    const float *heights;
    TerrainEffect *terrain;
    TerrainColourEntry *output;
    uint32_t colour;
    int32_t row;
#if SHENMUE_IS_S1
    njTransposeMatrix(nullptr);
    direction.x = (*(const float *)&(g_lightRecords[0][0x68 / 4]));
    direction.y = (*(const float *)&(g_lightRecords[0][0x6c / 4]));
    direction.z = (*(const float *)&(g_lightRecords[0][0x70 / 4]));
    njCalcVector(nullptr, &direction, &direction);
    g_lightRecords[0][0x80 / 4] = (*(const uint32_t *)&(direction.x));
    g_lightRecords[0][0x84 / 4] = (*(const uint32_t *)&(direction.y));
    g_lightRecords[0][0x88 / 4] = (*(const uint32_t *)&(direction.z));
    njTransposeMatrix(nullptr);
#else
    if (g_modelLightingMode == Single)
        PrepareSingleModelLight();
    else
        PrepareMultipleModelLights();
#endif
    light.x = (*(const float *)&(g_lightRecords[0][0x80 / 4]));
    light.y = (*(const float *)&(g_lightRecords[0][0x84 / 4]));
    light.z = (*(const float *)&(g_lightRecords[0][0x88 / 4]));
    terrain = &(g_terrainEffects[index]);
    heights = &terrain->real[0][0];
    output = g_terrainColourBuffer;
    colour = terrain->colour;
#if SHENMUE_IS_S1
    if (mode == 2)
        colour = LitTerrainColour(colour, g_ambientLight.x);
#endif
    for (row = 0; row < 16; ++row) {
        int32_t column;
        for (column = 0; column < 17; ++column) {
            Vector3 top;
            Vector3 bottom;
            Vector3 next;
            top.x = ((float)(row)) * spacing;
            top.y = heights[row * 17 + column];
            top.z = ((float)(column)) * spacing;
            bottom.x = top.x + spacing;
            bottom.y = heights[(row + 1) * 17 + column];
            bottom.z = top.z;
            next.x = top.x;
            next.y = heights[row * 17 + column + 1];
            next.z = top.z + spacing;
            if (!row) {
                Vector3 first;
                Vector3 second;
                first.x = next.x - top.x;
                first.y = next.y - top.y;
                first.z = next.z - top.z;
                second.x = bottom.x - top.x;
                second.y = bottom.y - top.y;
                second.z = bottom.z - top.z;
                EmitTerrainColour(&(output), top.y, &first, &second, &light, colour, mode);
            }
            {
                Vector3 first;
                Vector3 second;
                first.x = top.x - bottom.x;
                first.y = top.y - bottom.y;
                first.z = top.z - bottom.z;
                second.x = next.x - bottom.x;
                second.y = next.y - bottom.y;
                second.z = next.z - bottom.z;
                EmitTerrainColour(&(output), bottom.y, &first, &second, &light, colour, mode);
            }
        }
    }
    CopyTerrainColourSeams();
}

#endif

void EFFE_CopyUnlitTerrainHeights(int16_t index, uint32_t colour) {
    uint32_t row;
    const TerrainEffect *terrain = &(g_terrainEffects[index]);
    TerrainColourEntry *output = g_terrainColourBuffer;
    for (row = 0; row < 16; ++row) {
        int32_t column;
        for (column = 0; column < 17; ++column) {
            if (!row) {
                output->height = terrain->real[row][column];
                output->diffuse = colour;
                ++output;
            }
            output->height = terrain->real[row + 1][column];
            output->diffuse = colour;
            ++output;
        }
    }
    CopyTerrainColourSeams();
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void EFFE_CopyTerrainColours(int32_t terrainSlot, int32_t texture, BuiltInModel *model) {
    uint32_t *chunk = (uint32_t *)model->polygons;
    const uint32_t *colour = (const uint32_t *)g_terrainColourBuffer;
    const TerrainChannel *channel = &g_terrainChannels[texture];
    for (;;) {
        uint32_t type = *chunk;
        const int32_t size = (int32_t)type >> 8;
        type &= 255U;
        switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            uint32_t *start = chunk;
            const uint32_t flags = channel->flags;
            const uint32_t *context = channel->context;
            uint32_t strip;
            if (flags & 1U)
                *chunk++ = ((uint32_t)size << 8) | 3U;
            else
                *chunk++ = ((uint32_t)size << 8) | 4U;
            *chunk++ = *context++;
            *chunk++ = *context++;
            *chunk++ = *context++;
            *chunk++ = *context++;
            strip = *chunk++;
            while (strip--) {
                const int32_t count = (int32_t)*chunk++;
                uint32_t remaining = count > 0 ? (uint32_t)count : 0U - (uint32_t)count;
                while (remaining--) {
                    if (*chunk++ & 1U) {
                        *chunk = *colour++;
                        chunk += 6;
                        _builtin_prefetch((void *)chunk);
                        *chunk++ = *colour++;
                        *chunk++ = *colour++;
                    }
                }
            }
            chunk = start;
            break;
        }
        case 255:
            return;
        }
        chunk = (uint32_t *)((SHEN_BYTE *)chunk + size);
    }
}

void EFFE_ApplyTerrainColours(int32_t terrainSlot, int32_t texture, int32_t offsetU, int32_t offsetV, BuiltInModel *model) {
    uint32_t *chunk = (uint32_t *)model->polygons;
    const uint32_t *colour = (const uint32_t *)g_terrainColourBuffer;
    const TerrainChannel *channel = &g_terrainChannels[texture];
    int32_t period;
    for (;;) {
        uint32_t type = *chunk;
        const int32_t size = (int32_t)type >> 8;
        type &= 255U;
        switch (type) {
        case 7:
            ++chunk;
            period = (int32_t)*chunk++;
            continue;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            uint32_t *start = chunk;
            const uint32_t flags = channel->flags;
            const uint32_t *context = channel->context;
            uint32_t strip;
            int32_t pairs;
            int32_t wrapU = 0;
            int32_t wrapV = 0;
            int16_t u = (int16_t)((int16_t)(chunk[13] >> 16) + offsetU);
            int16_t v = (int16_t)((int16_t)chunk[13] + offsetV);
            if (u > period)
                wrapU = 1;
            else if (u < 0)
                wrapU = -1;
            if (v > period)
                wrapV = 1;
            else if (v < 0)
                wrapV = -1;
            if (flags & 1U)
                *chunk++ = ((uint32_t)size << 8) | 3U;
            else
                *chunk++ = ((uint32_t)size << 8) | 4U;
            *chunk++ = *context++;
            *chunk++ = *context++;
            *chunk++ = *context++;
            *chunk++ = *context++;
            strip = *chunk++;
            pairs = 17;
            while (strip--) {
                const int32_t count = (int32_t)*chunk++;
                uint32_t remaining = count > 0 ? (uint32_t)count : 0U - (uint32_t)count;
                while (remaining--) {
                    if (pairs > 0) {
                        if (*chunk++ & 1U) {
                            *chunk = *colour++;
                            chunk += 5;
                            {
                                const uint32_t uv = *chunk;
                                int16_t high = (int16_t)((int16_t)(uv >> 16) + offsetU);
                                uint32_t low = uv + offsetV;
                                if (wrapU)
                                    high -= wrapU * period;
                                if (wrapV)
                                    low -= wrapV * period;
                                *chunk++ = (((uint32_t)high << 16) & 0xffff0000U) | (uint16_t)low;
                            }
                            *chunk++ = *colour++;
                            *chunk++ = *colour++;
                            ++chunk;
                            *chunk = *colour++;
                            chunk += 5;
                            {
                                const uint32_t uv = *chunk;
                                int16_t high = (int16_t)((int16_t)(uv >> 16) + offsetU);
                                uint32_t low = uv + offsetV;
                                if (wrapU)
                                    high -= wrapU * period;
                                if (wrapV)
                                    low -= wrapV * period;
                                *chunk++ = (((uint32_t)high << 16) & 0xffff0000U) | (uint16_t)low;
                            }
                            *chunk++ = *colour++;
                            *chunk++ = *colour++;
                            --remaining;
                        }
                        --pairs;
                    } else if (*chunk++ & 1U) {
                        *chunk = *colour++;
                        chunk += 5;
                        {
                            const uint32_t uv = *chunk;
                            int16_t high = (int16_t)((int16_t)(uv >> 16) + offsetU);
                            uint32_t low = uv + offsetV;
                            if (wrapU)
                                high -= wrapU * period;
                            if (wrapV)
                                low -= wrapV * period;
                            *chunk++ = (((uint32_t)high << 16) & 0xffff0000U) | (uint16_t)low;
                        }
                        *chunk++ = *colour++;
                        *chunk++ = *colour++;
                    }
                }
            }
            chunk = start;
            break;
        }
        case 255:
            return;
        }
        chunk = (uint32_t *)((SHEN_BYTE *)chunk + size);
    }
}

void DrawTerrainTree(int32_t terrainSlot, int32_t texture, int32_t u, int32_t v, Mt5Object *node) {
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(node->position.x, node->position.y, node->position.z);
    if (node->rotation.z)
        Matrix4x4_RotateAroundZ_Wrapper(node->rotation.z);
    if (node->rotation.y)
        Matrix4x4_RotateAroundY_Wrapper(node->rotation.y);
    if (node->rotation.x)
        Matrix4x4_RotateAroundX_Wrapper(node->rotation.x);
    if (node->scale.x != 1.0f || node->scale.y != 1.0f || node->scale.z != 1.0f) {
        Matrix4x4_Scale(node->scale.x, node->scale.y, node->scale.z);
        SetModelScale(node->scale.x);
    }
    if (node->mesh) {
        Vector3 centre;
        int32_t index;
        const Vector4 *plane;
        const float radius = ((BuiltInModel *)node->mesh)->radius * g_modelScale;
        Matrix4x4_TransformPoint(&((BuiltInModel *)node->mesh)->centre, &centre);
        plane = g_projectionFrustumPlanes;
        for (index = 0; index < 4; ++index, ++plane) {
            float distance = plane->x * centre.x + plane->y * centre.y + plane->z * centre.z;
            if (radius < distance)
                goto children;
        }
        EFFE_ApplyTerrainColours(terrainSlot, texture, u, v, (BuiltInModel *)node->mesh);
        EFFE_DrawTerrainModel((BuiltInModel *)node->mesh);
    }
children:
    if (node->child)
        DrawTerrainTree(terrainSlot, texture, u, v, node->child);
    Matrix4x4_Pop(1);
    if (node->sibling)
        DrawTerrainTree(terrainSlot, texture, u, v, node->sibling);
}
#else
void EFFE_ApplyTerrainColours(int32_t texture, int16_t offsetU, int16_t offsetV, BuiltInModel *model) {
    const TerrainChannel *channel = &(g_terrainChannels[texture]);
    const TerrainColourEntry *colour = g_terrainColourBuffer;
    uint32_t *chunk = ((uint32_t *)(model->polygons));
    int32_t period;
    for (;;) {
        const uint32_t type = *chunk & 255U;
        const int32_t size = ((int32_t)(*chunk)) >> 8;
        if (type == 255U)
            return;
        if (type == 7U) {
            period = ((int32_t)(chunk[1]));
            chunk += 2;
            continue;
        }
        if (type <= 5U) {
            uint32_t strip;
            const int16_t u = ((int16_t)(((int16_t)(chunk[13] >> 16U)) + offsetU));
            const int16_t v = ((int16_t)(((int16_t)(chunk[13])) + offsetV));
            const int32_t wrapU = u > period ? 1 : u < 0 ? -1 : 0;
            const int32_t wrapV = v > period ? 1 : v < 0 ? -1 : 0;
            int32_t pairs = 17;
            uint32_t *vertex = BeginTerrainChunk(chunk, channel);
            for (strip = chunk[5]; strip; --strip) {
                const int32_t count = ((int32_t)(*vertex++));
                uint32_t remaining = count > 0 ? ((uint32_t)(count)) : 0U - ((uint32_t)(count));
                while (remaining) {
                    if (*vertex & 1U) {
                        StoreTerrainVertex(vertex, colour);
                        vertex[6] = OffsetTerrainUV(vertex[6], offsetU, offsetV, wrapU, wrapV, period);
                        vertex += 9;
                        --remaining;
                        if (pairs > 0) {
                            StoreTerrainVertex(vertex, colour);
                            vertex[6] = OffsetTerrainUV(vertex[6], offsetU, offsetV, wrapU, wrapV, period);
                            vertex += 9;
                            --remaining;
                        }
                    } else {
                        ++vertex;
                        --remaining;
                    }
                    --pairs;
                }
            }
        }
        chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + size));
    }
}

void EFFE_CopyTerrainColours(int32_t texture, BuiltInModel *model) {
    const TerrainChannel *channel = &(g_terrainChannels[texture]);
    const TerrainColourEntry *colour = g_terrainColourBuffer;
    uint32_t *chunk = ((uint32_t *)(model->polygons));
    for (;;) {
        const uint32_t type = *chunk & 255U;
        const int32_t size = ((int32_t)(*chunk)) >> 8;
        if (type == 255U)
            return;
        if (type <= 5U) {
            uint32_t strip;
            uint32_t *vertex = BeginTerrainChunk(chunk, channel);
            for (strip = chunk[5]; strip; --strip) {
                const int32_t count = ((int32_t)(*vertex++));
                uint32_t remaining = count > 0 ? ((uint32_t)(count)) : 0U - ((uint32_t)(count));
                while (remaining--) {
                    if (*vertex & 1U) {
                        StoreTerrainVertex(vertex, colour);
                        vertex += 9;
                    } else {
                        ++vertex;
                    }
                }
            }
        }
        chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + size));
    }
}
#endif

void EFFE_ApplyShoreAlpha(const uint8_t *alpha) {
    int32_t column;
    int32_t row;
    TerrainColourEntry *output = g_terrainColourBuffer;
    for (column = 0; column < 17; ++column) {
        output[0].diffuse = (output[0].diffuse & 0x00ffffffU) | (((uint32_t)(alpha[column * 17])) << 24U);
        output[1].diffuse = (output[1].diffuse & 0x00ffffffU) | (((uint32_t)(alpha[column * 17 + 1])) << 24U);
        output += 2;
    }
    for (row = 2; row < 17; ++row) {
        int32_t column;
        for (column = 0; column < 17; ++column) {
            output->diffuse = (output->diffuse & 0x00ffffffU) | (((uint32_t)(alpha[column * 17 + row])) << 24U);
            ++output;
        }
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void EFFE_SetTerrainColour(int32_t index, uint32_t colour) {
    TerrainEffect *effect = &g_terrainEffects[index];
    effect->colour = colour;
}
#endif

#if !defined(SHENMUE_S1_SHC)
void EFFE_BuildTerrainUVs(int32_t divisionsX, int32_t divisionsZ, BuiltInModel *model) {
    int32_t row;
    uint32_t *first;
    uint32_t *second;
    uint32_t *chunk;
    uint32_t uvs[289];
    const float stepX = ((float)(16 / divisionsX));
    const float stepZ = ((float)(16 / divisionsZ));
    for (row = 0; row < 17; ++row) {
        int32_t column;
        const uint16_t u = ((int32_t)((((float)(row)) * 256.0f) / stepX));
        for (column = 0; column < 17; ++column) {
            const uint16_t v = ((int32_t)((((float)(column)) * 256.0f) / stepZ));
            uvs[row * 17 + column] = (((uint32_t)(u)) << 16U) | v;
        }
    }
    first = uvs;
    second = uvs + 17;
    chunk = ((uint32_t *)(model->polygons));
    for (;;) {
        uint32_t *vertex;
        int32_t pairs;
        uint32_t strip;
        const uint32_t type = *chunk & 255U;
        const int32_t size = ((int32_t)(*chunk)) >> 8;
        if (type == 255U)
            return;
        if (type == 7U) {
            chunk[1] = 256;
            chunk += 2;
            continue;
        }
        if (type > 5U) {
            chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + size));
            continue;
        }
        vertex = chunk + 6;
        pairs = 17;
        for (strip = chunk[5]; strip; --strip) {
            const int32_t count = ((int32_t)(*vertex++));
            uint32_t remaining = count > 0 ? ((uint32_t)(count)) : 0U - ((uint32_t)(count));
            while (remaining) {
                if (*vertex & 1U) {
                    if (pairs > 0) {
                        vertex[6] = *first++;
                        vertex[15] = *second++;
                        vertex += 18;
                        remaining -= 2;
                    } else {
                        vertex[6] = *second++;
                        vertex += 9;
                        --remaining;
                    }
                } else {
                    ++vertex;
                    --remaining;
                }
                --pairs;
            }
        }
        chunk = vertex;
    }
}

void EFFE_OffsetTerrainUVs(int16_t offsetU, int16_t offsetV, BuiltInModel *model) {
    uint32_t *chunk = ((uint32_t *)(model->polygons));
    for (;;) {
        uint32_t *vertex;
        int32_t pairs;
        uint32_t strip;
        const uint32_t type = *chunk & 255U;
        const int32_t size = ((int32_t)(*chunk)) >> 8;
        if (type == 255U)
            return;
        if (type > 5U) {
            chunk = ((uint32_t *)(((SHEN_BYTE *)(chunk)) + size));
            continue;
        }
        vertex = chunk + 6;
        pairs = 17;
        for (strip = chunk[5]; strip; --strip) {
            const int32_t count = ((int32_t)(*vertex++));
            uint32_t remaining = count > 0 ? ((uint32_t)(count)) : 0U - ((uint32_t)(count));
            while (remaining) {
                if (*vertex & 1U) {
                    vertex[6] = OffsetTerrainUV(vertex[6], offsetU, offsetV, 0, 0, 0);
                    vertex += 9;
                    --remaining;
                    if (pairs > 0) {
                        vertex[6] = OffsetTerrainUV(vertex[6], offsetU, offsetV, 0, 0, 0);
                        vertex += 9;
                        --remaining;
                    }
                } else {
                    ++vertex;
                    --remaining;
                }
                --pairs;
            }
        }
        chunk = vertex;
    }
}
#endif

#endif
