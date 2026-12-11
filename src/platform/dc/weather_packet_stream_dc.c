#include "platform/dc/weather_packets_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO



#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "common/types_dc.h"
#include <math.h>
#include <mathf.h>
#include <stdbool.h>
#include <stdint.h>
#include <machine.h>



typedef struct WeatherPacketVertex {
    Vector4 projected;
    float u, v;
    uint32_t colour, specular;
} WeatherPacketVertex;

static void FlushWeatherPacket(uint32_t cursor) {
    prefetch((void *)cursor);
}

static void SetWeatherPacketQueue(uint32_t list) {
    const uint32_t address = g_sdkVertexBufferPointers[list] >> 24;
    *(volatile uint32_t *)(0xff000038U) = address;
    *(volatile uint32_t *)(0xff00003cU) = address;
}

static WeatherPacketVertex ReadWeatherPacketVertex(const uint32_t **stream, float divisor, bool clipped) {
    const uint32_t *source = (*stream);
    Vector3 position;
    WeatherPacketVertex vertex;
    uint32_t uv;
    if (*(*stream) & 1U) {
        (*stream) += 9;
    } else {
        source = (const uint32_t *)((const SHEN_BYTE *)((*stream)) - *(*stream));
        ++(*stream);
    }
    position.x = u32AsFloat(source[0]);
    position.y = u32AsFloat(source[1]);
    position.z = u32AsFloat(source[2]);
    TransformPosition(&position, &vertex.projected);
    uv = source[6];
    if (clipped) {
        vertex.u = (float)((uint16_t)(uv >> 16U));
        vertex.v = (float)((uint16_t)(uv));
    } else {
        vertex.u = (float)((int16_t)(uv >> 16U));
        vertex.v = (float)((int16_t)(uv));
    }
    vertex.u *= divisor;
    vertex.v *= divisor;
    vertex.colour = source[7];
    vertex.specular = source[8];
    return vertex;
}

static void WriteWeatherPacketVertex(uint32_t *cursor, const WeatherPacketVertex *vertex, bool last) {
    const float inverseDepth = 1.0f / vertex->projected.w;
    volatile uint32_t *const packet = (volatile uint32_t *)(*cursor);
    packet[0] = last ? 0xffffffffU : *cursor;
    packet[1] = floatAsU32(vertex->projected.x * inverseDepth);
    packet[2] = floatAsU32(vertex->projected.y * inverseDepth);
    packet[3] = floatAsU32(inverseDepth);
    packet[4] = floatAsU32(vertex->u);
    packet[5] = floatAsU32(vertex->v);
    packet[6] = vertex->colour;
    packet[7] = vertex->specular;
    FlushWeatherPacket(*cursor);
    *cursor += 0x20;
}

static uint32_t BlendWeatherPacketColour(uint32_t first, uint32_t second, float firstWeight, float secondWeight) {
    const uint32_t firstScale = (uint32_t)((int32_t)(firstWeight * 255.0f));
    const uint32_t secondScale = (uint32_t)((int32_t)(secondWeight * 255.0f));
    uint32_t result = 0;
    uint32_t shift;
    for (shift = 0; shift < 32; shift += 8) {
        uint32_t channel = (((first >> shift) & 0xffU) * firstScale >> 8U) +
            (((second >> shift) & 0xffU) * secondScale >> 8U);
        if (channel > 255U)
            channel = 255U;
        result |= channel << shift;
    }
    return result;
}

static WeatherPacketVertex ClipWeatherPacketEdge(const WeatherPacketVertex *first, const WeatherPacketVertex *second) {
    const float firstDistance = SHEN_FABS(first->projected.w - g_modelPacketState.nearClip);
    const float secondDistance = SHEN_FABS(second->projected.w - g_modelPacketState.nearClip);
    const float sum = firstDistance + secondDistance;
    const float firstWeight = secondDistance / sum;
    const float secondWeight = firstDistance / sum;
    WeatherPacketVertex vertex;
    vertex.projected.x = first->projected.x * firstWeight + second->projected.x * secondWeight;
    vertex.projected.y = first->projected.y * firstWeight + second->projected.y * secondWeight;
    vertex.projected.z = 0.0f;
    vertex.projected.w = g_modelPacketState.nearClip;
    vertex.u = first->u * firstWeight + second->u * secondWeight;
    vertex.v = first->v * firstWeight + second->v * secondWeight;
    vertex.colour = BlendWeatherPacketColour(first->colour, second->colour, firstWeight, secondWeight);
    vertex.specular = BlendWeatherPacketColour(first->specular, second->specular, firstWeight, secondWeight);
    return vertex;
}

static void WriteClippedWeatherTriangle(uint32_t *cursor, const WeatherPacketVertex *triangle) {
    WeatherPacketVertex polygon[4];
    int32_t count = 0;
    const WeatherPacketVertex *previous = &triangle[2];
    bool previousVisible = previous->projected.w >= g_modelPacketState.nearClip;
    int32_t index;
    for (index = 0; index < 3; ++index) {
        const WeatherPacketVertex *current = &triangle[index];
        const bool visible = current->projected.w >= g_modelPacketState.nearClip;
        if (visible != previousVisible)
            polygon[count++] = ClipWeatherPacketEdge(previous, current);
        if (visible)
            polygon[count++] = *current;
        previous = current;
        previousVisible = visible;
    }
    if (count < 3)
        return;
    WriteWeatherPacketVertex(cursor, &polygon[0], false);
    WriteWeatherPacketVertex(cursor, &polygon[1], false);
    WriteWeatherPacketVertex(cursor, &polygon[count - 1], count == 3);
    if (count == 4)
        WriteWeatherPacketVertex(cursor, &polygon[2], true);
}

static void SetWeatherPacketMaterial(const uint32_t *material) {
    const float reciprocal255 = u32AsFloat(0x3b808080U);
    const float red = u32AsFloat(g_lightRecords[0][6]) * reciprocal255;
    const float green = u32AsFloat(g_lightRecords[0][7]) * reciprocal255;
    const float blue = u32AsFloat(g_lightRecords[0][8]) * reciprocal255;
    const uint32_t diffuse = material[0], specular = material[1];
    uint32_t power;
    Vector4 diffuseColour, specularColour;
    g_modelPacketState.materialColour = (diffuse << 16U) | (diffuse >> 16U);
    diffuseColour.x = (float)(diffuse & 0xffU) * red;
    diffuseColour.y = (float)(diffuse >> 24U) * green;
    diffuseColour.z = (float)((diffuse >> 16U) & 0xffU) * blue;
    diffuseColour.w = (float)((diffuse >> 8U) & 0xffU) * reciprocal255;
    g_modelPacketMaterial.diffuse = diffuseColour;
    specularColour.x = (float)(specular & 0xffU) * red;
    specularColour.y = (float)(specular >> 24U) * green;
    specularColour.z = (float)((specular >> 16U) & 0xffU) * blue;
    specularColour.w = 0.0f;
    g_modelPacketMaterial.specular = specularColour;
    power = (specular >> 8U) & 0xffU;
    if (power >= 17U) power = 10;
    else if (power >= 9U) power = 9;
    g_modelSpecularPowerOffset = power * 4U;
}

void ExecuteWeatherPacketStream(const uint32_t *stream, uint32_t unclipped) {
    float divisor = 1.0f / 256.0f;
    while ((int8_t)(*stream) >= 0) {
        const uint32_t command = *stream;
        const uint32_t operation = command & 0xffU;
        if (operation == 6) {
            SetWeatherPacketMaterial(stream + 1);
            stream += 3;
        } else if (operation == 7) {
            divisor = 1.0f / (float)(stream[1]);
            stream = (const uint32_t *)((const SHEN_BYTE *)(stream) + (command >> 8U));
        } else {
            const uint32_t list = operation % 3U;
            uint32_t *cursor = list == 0 ? &g_modelPacketState.opaqueCursor :
                list == 1 ? &g_modelPacketState.transparentCursor : &g_modelPacketState.punchThroughCursor;
            volatile uint32_t *header;
            int32_t strips;
            SetWeatherPacketQueue(list == 0 ? 0 : list == 1 ? 4 : 2);
            header = (volatile uint32_t *)(*cursor);
            header[0] = stream[1] & ~0x30U;
            header[1] = stream[2];
            header[2] = stream[3];
            header[3] = stream[4];
            FlushWeatherPacket(*cursor);
            *cursor += 0x20;
            stream += 5;
            strips = (int32_t)(*stream++);
            while (strips-- > 0) {
                int32_t vertices = (int32_t)(*stream++);
                int32_t index;
                WeatherPacketVertex previous[2];
                if (vertices < 0)
                    vertices = -vertices;
                for (index = 0; index < vertices; ++index) {
                    WeatherPacketVertex current;
                    current = ReadWeatherPacketVertex(&stream, divisor, !unclipped);
                    if (unclipped) {
                        WriteWeatherPacketVertex(cursor, &current, index + 1 == vertices);
                    } else if (index >= 2) {
                        WeatherPacketVertex triangle[3];
                        triangle[0] = previous[(index - 2 + (index & 1)) & 1];
                        triangle[1] = previous[(index - 1 - (index & 1)) & 1];
                        triangle[2] = current;
                        WriteClippedWeatherTriangle(cursor, triangle);
                    }
                    previous[index & 1] = current;
                }
            }
        }
    }
}


#endif
