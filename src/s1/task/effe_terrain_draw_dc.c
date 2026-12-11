#include "shenmue_dc.h"
#include "s1/task/effe_terrain_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/model_render_dc.h"
#include <mathf.h>

TerrainColourEntry g_terrainColourBuffer[289] = SHEN_ZERO;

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

static uint32_t LitTerrainColour(uint32_t colour, float intensity) {
    const uint32_t red = ((int32_t)(((float)((colour >> 16U) & 255U)) * intensity));
    const uint32_t green = ((int32_t)(((float)((colour >> 8U) & 255U)) * intensity));
    const uint32_t blue = ((int32_t)(((float)(colour & 255U)) * intensity));
    return (colour & 0xff000000U) | (red << 16U) | (green << 8U) | blue;
}

static void EmitTerrainColour(TerrainColourEntry **output, float height, const Vector3 *first, const Vector3 *second, const Vector3 *light,
    uint32_t colour, int32_t mode) {
#if SHENMUE_IS_S1
#else
float intensity;
#endif
#if SHENMUE_IS_S1
    float ambient;
#endif
#if SHENMUE_IS_S1
    float intensity;
#endif
    float diffuse;
    Vector3 normal;
    normal.x = first->y * second->z - first->z * second->y;
    normal.y = first->z * second->x - first->x * second->z;
    normal.z = first->x * second->y - first->y * second->x;
    njUnitVector(&normal);
#if SHENMUE_IS_S1
    ambient = mode == 2 ? 0.29999998f : g_ambientLight.x;
    intensity = njInnerProduct(&normal, light) + ambient;
#else
    intensity = njInnerProduct(&normal, light) + g_ambientLight.x;
#endif
    diffuse = intensity > 1.0f ? 1.0f : intensity < 0.0f ? 0.0f : intensity;
    (*output)->height = height;
    (*output)->diffuse = LitTerrainColour(colour, diffuse);
    if (mode) {
#if SHENMUE_IS_S1
        if (intensity < 0.36999997f)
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

static uint32_t *BeginTerrainChunk(uint32_t *chunk, const TerrainChannel *channel) {
    int32_t index;
    chunk[0] = (chunk[0] & 0xffffff00U) | ((channel->flags & 1U) ? 3U : 4U);
    for (index = 0; index < 4; ++index)
        chunk[index + 1] = channel->context[index];
    return chunk + 6;
}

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
    if (mode == 2) {
        const float ambient = g_ambientLight.x;
        const uint32_t red = ((int32_t)(((float)((colour >> 16U) & 255U)) * ambient));
        const uint32_t green = ((int32_t)(((float)((colour >> 8U) & 255U)) * ambient));
        const uint32_t blue = ((int32_t)(((float)(colour & 255U)) * ambient));
        colour = (colour & 0xff000000U) | (red << 16U) | (green << 8U) | blue;
    }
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

void EFFE_CopyUnlitTerrainHeights(int16_t index, uint32_t colour) {
    int32_t row;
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
