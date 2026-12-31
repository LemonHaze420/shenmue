#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include <string.h>
#define MODEL_VERTEX_FORM(name) name
#include <math.h>
#include <mathf.h>
#include <stdint.h>
#include <machine.h>

#include "platform/dc/model_float_bits_dc.h"

static int32_t ModelFloatToSignedBits(float value) {
    int32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static uint32_t g_packetTint = 0;

static void FlushPacket(uint32_t cursor) {
    prefetch((void *)cursor);
}

static void StorePacket(uint32_t cursor, uint32_t word, uint32_t value) { ((volatile uint32_t *)(cursor))[word] = value; }

static void StorePacketFloat(uint32_t cursor, uint32_t word, float value) { StorePacket(cursor, word, ModelFloatToBits(value)); }

static int32_t TruncatePacketFloat(float value) {
    if ((value != value) || value <= -2147483648.0f)
        return INT32_MIN;
    if (value >= 2147483648.0f)
        return INT32_MAX;
    return (int32_t)(value);
}

static uint32_t TintPacketColour(uint32_t colour, bool tintAlpha) {
    if (!(g_packetTint & 1U))
        return colour;
    {
        uint32_t result = tintAlpha ? 0 : colour & 0xff000000U;
        {
            uint32_t shift;
            for (shift = 0; shift < (tintAlpha ? 32U : 24U); shift += 8)
                result |= ((((colour >> shift) & 255U) * ((g_packetTint >> shift) & 255U)) >> 8U) << shift;
        }
        return result;
    }
}

static uint32_t PrecolouredPacketColour(uint32_t colour, bool tintAlpha) {
    if (g_modelAlphaEnabled)
        colour |= (uint32_t)(TruncatePacketFloat(g_modelPacketMaterial.alpha * g_modelAlpha)) << 24U;
    colour = TintPacketColour(colour, tintAlpha);
    if (!tintAlpha && !g_modelAlphaEnabled && (g_packetTint & 1U))
        colour = (colour & 0x00ffffffU) | (g_packetTint & 0xff000000U);
    return colour;
}

static uint32_t StreamPacketColour(uint32_t colour) {
    if (g_modelAlphaEnabled) {
        const uint32_t alpha = ((colour >> 24U) * (uint32_t)(g_modelAlphaByte)) >> 8U;
        colour = (colour & 0x00ffffffU) | (alpha << 24U);
    }
    return colour;
}

static float PacketSpecular(float dot) {
    if (!(dot > 0.0f))
        return 0.0f;
    {
        float value = dot * dot;
        value += value;
        {
            const bool positive = value > 1.0f;
            value -= 1.0f;
            if (!positive)
                return 0.0f;
            value *= value;
            {
                float result = value;
                switch (g_modelSpecularPowerOffset >> 2U) {
                case 0:
                case 1:
                    return result;
                case 2:
                    return result * result;
                case 3:
                    value *= value;
                    return result * value;
                case 4:
                    result *= result;
                    return result * result;
                case 5:
                    value *= value;
                    value *= value;
                    return result * value;
                case 6:
                    value *= value;
                    result *= value;
                    return result * value;
                case 7:
                    value *= value;
                    result *= value;
                    value *= value;
                    return result * value;
                case 8:
                    result *= result;
                    result *= result;
                    return result * result;
                case 9:
                    result *= result;
                    result *= result;
                    result *= result;
                    return result * result;
                case 10:
                    result *= result;
                    result *= result;
                    result *= result;
                    result *= result;
                    return result * result;
                }
            }
        }
    }
}

static void WritePacketVertex(PacketStream *stream, PacketVertexForm form, const PacketVertex *vertex, uint32_t control, bool unclipped,
                              bool middleStripVertex) {
    switch (form) {
    case MODEL_VERTEX_FORM(SingleLitTextured):
        StorePacketFloat(stream->cursor, 7, g_modelSpecularEnabled && !(SHENMUE_IS_S1 && unclipped) ? PacketSpecular(vertex->specularDot) : 0.0f);
        StorePacketFloat(stream->cursor, 6, vertex->luminance);
        StorePacketFloat(stream->cursor, 5, vertex->v);
        StorePacketFloat(stream->cursor, 4, vertex->u);
        break;
    case MODEL_VERTEX_FORM(PrecolouredTextured):
        StorePacket(stream->cursor, 7, 0);
        {
            uint32_t colour = PrecolouredPacketColour(vertex->colour, false);
            if (unclipped && !g_modelAlphaEnabled && (g_packetTint & 1U))
                colour = (colour & 0x00ffffffU) | (g_packetTint & 0xff000000U);
            StorePacket(stream->cursor, 6, colour);
        }
        StorePacketFloat(stream->cursor, 5, vertex->v);
        StorePacketFloat(stream->cursor, 4, vertex->u);
        break;
    case MODEL_VERTEX_FORM(StreamColouredTextured):
        StorePacket(stream->cursor, 6, StreamPacketColour(vertex->colour));
        StorePacketFloat(stream->cursor, 5, vertex->v);
        StorePacketFloat(stream->cursor, 4, vertex->u);
        break;
    case MODEL_VERTEX_FORM(SingleLitEnvironment):
        StorePacketFloat(stream->cursor, 7, g_modelSpecularEnabled ? PacketSpecular(vertex->specularDot) : 0.0f);
        StorePacketFloat(stream->cursor, 6, vertex->luminance);
        StorePacket(stream->cursor, 4, (ModelFloatToBits(vertex->u) & 0xffff0000U) | (ModelFloatToBits(vertex->v) >> 16U));
        break;
    case MODEL_VERTEX_FORM(PrecolouredEnvironment):
        StorePacket(stream->cursor, 7, 0);
        {
            uint32_t colour = PrecolouredPacketColour(vertex->colour, false);
            if (unclipped && !g_modelAlphaEnabled && (g_packetTint & 1U))
                colour = (colour & 0x00ffffffU) | (g_packetTint & 0xff000000U);
            StorePacket(stream->cursor, 6, colour);
        }
        StorePacket(stream->cursor, 4, (ModelFloatToBits(vertex->u) & 0xffff0000U) | (ModelFloatToBits(vertex->v) >> 16U));
        break;
    case MODEL_VERTEX_FORM(SingleLitUntextured):
        StorePacketFloat(stream->cursor, 7, g_modelSpecularEnabled ? PacketSpecular(vertex->specularDot) : 0.0f);
        StorePacketFloat(stream->cursor, 6, vertex->luminance);
        StorePacket(stream->cursor, 4, 0);
        break;
    case MODEL_VERTEX_FORM(PrecolouredUntextured):
        StorePacket(stream->cursor, 7, 0);
        StorePacket(stream->cursor, 6, PrecolouredPacketColour(vertex->colour, true));
        StorePacket(stream->cursor, 4, 0);
        break;
    case MODEL_VERTEX_FORM(StreamColouredUntextured):
        StorePacket(stream->cursor, 7, unclipped && middleStripVertex && !g_modelAlphaEnabled ? 1U : 0U);
        StorePacket(stream->cursor, 6, StreamPacketColour(vertex->colour));
        StorePacket(stream->cursor, 4, 0);
        break;
    }
    StorePacketFloat(stream->cursor, 3, vertex->inverseDepth);
    StorePacketFloat(stream->cursor, 2, vertex->y);
    StorePacketFloat(stream->cursor, 1, vertex->x);
    StorePacket(stream->cursor, 0, control);
}

static PacketVertex ClipPacketEdge(const PacketVertex *first, const PacketVertex *second, PacketClipWeights *weights) {
    const float firstZ = 1.0f / first->inverseDepth;
    const float secondZ = 1.0f / second->inverseDepth;
    const float firstDistance = SHEN_FABS(firstZ - g_modelPacketState.nearClip);
    const float secondDistance = SHEN_FABS(secondZ - g_modelPacketState.nearClip);
    const float total = firstDistance + secondDistance;
    weights->second = firstDistance / total;
    weights->first = secondDistance / total;
    {
        PacketVertex vertex;
        float x = first->x * firstZ;
        float y = first->y * firstZ;
        float otherX = second->x * secondZ;
        float otherY = second->y * secondZ;
        x *= weights->first;
        y *= weights->first;
        otherX *= weights->second;
        otherY *= weights->second;
        vertex.inverseDepth = 1.0f / g_modelPacketState.nearClip;
        vertex.x = (x + otherX) * vertex.inverseDepth;
        vertex.y = (y + otherY) * vertex.inverseDepth;
        {
            float firstU = first->u * weights->first;
            float firstV = first->v * weights->first;
            float secondU = second->u * weights->second;
            float secondV = second->v * weights->second;
            vertex.u = secondU + firstU;
            vertex.v = secondV + firstV;
            {
                float firstLuminance = first->luminance * weights->first;
                float secondLuminance = second->luminance * weights->second;
                vertex.luminance = secondLuminance + firstLuminance;
                {
                    float firstSpecular = first->specularDot * weights->first;
                    float secondSpecular = second->specularDot * weights->second;
                    vertex.specularDot = secondSpecular + firstSpecular;
                    return vertex;
                }
            }
        }
    }
}

static uint32_t ClipPacketColour(uint32_t first, uint32_t second, const PacketClipWeights *weights) {
    const float reciprocal255 = ModelFloatFromBits(0x3b808080U);
    uint32_t colour = 0;
    {
        uint32_t shift;
        for (shift = 0; shift < 32; shift += 8) {
            float a = (float)((first >> shift) & 255U) * reciprocal255;
            float b = (float)((second >> shift) & 255U) * reciprocal255;
            a *= weights->first;
            b *= weights->second;
            {
                const float mixed = (a + b) * 255.0f;
                colour |= ((uint32_t)(TruncatePacketFloat(mixed)) & 255U) << shift;
            }
        }
    }
    return colour;
}

static void EmitClippedPacketVertex(PacketStream *stream, PacketVertexForm form, const PacketVertex *triangle, unsigned index, bool last) {
    WritePacketVertex(stream, form, &triangle[index], last ? 0xffffffffU : stream->cursor, false, false);
    FlushPacket(stream->cursor);
    stream->cursor += 32;
}

static void EmitClippedPacketEdge(PacketStream *stream, PacketVertexForm form, const PacketVertex *triangle, unsigned a, unsigned b, bool last) {
    PacketClipWeights weights;
    PacketVertex vertex;
    vertex = ClipPacketEdge(&triangle[a], &triangle[b], &weights);
    vertex.colour = ClipPacketColour(triangle[a].colour, triangle[b].colour, &weights);
    WritePacketVertex(stream, form, &vertex, last ? 0xffffffffU : stream->cursor, false, false);
    FlushPacket(stream->cursor);
    stream->cursor += 32;
}

static void WriteClippedPacketTriangle(PacketStream *stream, PacketVertexForm form, const PacketVertex *triangle, uint32_t mask) {
    switch (mask & 7U) {
    case 0:
    case 1:
        EmitClippedPacketVertex(stream, form, triangle, 0, false);
        EmitClippedPacketVertex(stream, form, triangle, 1, false);
        EmitClippedPacketEdge(stream, form, triangle, 0, 2, false);
        EmitClippedPacketEdge(stream, form, triangle, 1, 2, true);
        break;
    case 2:
        EmitClippedPacketVertex(stream, form, triangle, 0, false);
        EmitClippedPacketEdge(stream, form, triangle, 0, 1, false);
        EmitClippedPacketVertex(stream, form, triangle, 2, false);
        EmitClippedPacketEdge(stream, form, triangle, 2, 1, true);
        break;
    case 3:
        EmitClippedPacketVertex(stream, form, triangle, 0, false);
        EmitClippedPacketEdge(stream, form, triangle, 0, 1, false);
        EmitClippedPacketEdge(stream, form, triangle, 0, 2, true);
        break;
    case 4:
        EmitClippedPacketEdge(stream, form, triangle, 1, 0, false);
        EmitClippedPacketVertex(stream, form, triangle, 1, false);
        EmitClippedPacketEdge(stream, form, triangle, 2, 0, false);
        EmitClippedPacketVertex(stream, form, triangle, 2, true);
        break;
    case 5:
        EmitClippedPacketEdge(stream, form, triangle, 1, 0, false);
        EmitClippedPacketVertex(stream, form, triangle, 1, false);
        EmitClippedPacketEdge(stream, form, triangle, 1, 2, true);
        break;
    case 7:
        if (form == MODEL_VERTEX_FORM(SingleLitTextured) || form == MODEL_VERTEX_FORM(PrecolouredTextured))
            break;

    case 6:
        EmitClippedPacketEdge(stream, form, triangle, 2, 0, false);
        EmitClippedPacketEdge(stream, form, triangle, 2, 1, false);
        EmitClippedPacketVertex(stream, form, triangle, 2, true);
        break;
    }
}

static float SignedReciprocalDepth(float inverseDepth) {
    float depth = njInvertSqrt(inverseDepth * inverseDepth);
    if (0.0f > inverseDepth)
        depth = -depth;
    return depth;
}

static int16_t ReadPacketShort(const uint16_t *source) { return (int16_t)(*source); }

static uint32_t ReadPacketLong(const uint16_t *source) { return source[0] | (uint32_t)(source[1]) << 16U; }

static void SelectPacketHeader(PacketStream *stream, uint32_t command) {
    const bool textured = command >= 5;
    uint32_t list = (command - 2U) % 3U;
    const bool alpha = g_modelAlphaEnabled != 0;
    if (alpha)
        list = 1;
    {
        const ModelPacketState *state = &g_modelPacketState;
        stream->selectedCursor = list == 0   ? &g_modelPacketState.opaqueCursor
                                 : list == 1 ? &g_modelPacketState.transparentCursor
                                             : &g_modelPacketState.punchThroughCursor;
        stream->cursor = *stream->selectedCursor;
        {
            const uint32_t queue = g_sdkVertexBufferPointers[list * 2] >> 24U;
            *(volatile uint32_t *)(0xff000038U) = queue;
            *(volatile uint32_t *)(0xff00003cU) = queue;
            {
                uint32_t control = ReadPacketLong(stream->source + 2);
                const uint32_t isp = ReadPacketLong(stream->source + 4);
                uint32_t tsp = ReadPacketLong(stream->source + 6);
                uint32_t texture = ReadPacketLong(stream->source + 8);
                if (textured)
                    texture += state->textureAddressBias;
                if (alpha) {
#if defined(SHENMUE_DC_HOST_S1)
                    control = (control & ~0x07000000U) | 0x02000000U;
#else
                    control |= 0x02000000U;
#endif
                    tsp = (tsp & 0x03ffffffU) | 0x001000c0U | ((~g_modelAlphaBlendMode & ~3U) << 24U);
                }
                {
                    const bool materialBlock = (control & 0x20U) != 0;
                    if (stream->multipleLights)
                        control &= 0xffffffcfU;
                    StorePacket(stream->cursor, 0, control);
                    StorePacket(stream->cursor, 1, isp);
                    StorePacket(stream->cursor, 2, tsp);
                    StorePacket(stream->cursor, 3, texture);
                    if (!stream->multipleLights && !alpha && list == 0) {
                        if (materialBlock) {
                            FlushPacket(stream->cursor);
                            stream->cursor += 32;
                            {
                                uint32_t word;
                                for (word = 0; word < 4; ++word)
                                    StorePacketFloat(stream->cursor, word, (&g_modelPacketMaterial.diffuse.x)[word]);
                            }
                        }
                        {
                            uint32_t word;
                            for (word = 0; word < 4; ++word)
                                StorePacketFloat(stream->cursor, word + 4,
                                                 materialBlock ? (&g_modelPacketMaterial.specular.x)[word] : (&g_modelPacketMaterial.diffuse.x)[word]);
                        }
                        FlushPacket(stream->cursor);
                    } else {
                        FlushPacket(stream->cursor);
                        if (!stream->multipleLights && materialBlock) {
                            stream->cursor += 32;
                            {
                                uint32_t word;
                                for (word = 0; word < 8; ++word)
                                    StorePacketFloat(stream->cursor, word,
                                                     alpha && (word == 0 || word == 4) ? g_modelAlpha
                                                     : word < 4                        ? (&g_modelPacketMaterial.diffuse.x)[word]
                                                                                       : (&g_modelPacketMaterial.specular.x)[word - 4]);
                            }
                            FlushPacket(stream->cursor);
                        }
                    }
                    stream->cursor += 32;
                    stream->source += 10;
                }
            }
        }
    }
}

static void SetPacketMaterial(PacketStream *stream, uint32_t command) {
    const float reciprocal255 = ModelFloatFromBits(0x3b808080U);
    stream->source += 2;
    if (command == 15)
        return;
    {
        const uint32_t diffuse = command == 13 ? 0 : ReadPacketLong(stream->source);
        const uint32_t specular = command == 14 ? ReadPacketLong(stream->source + 2) : command == 13 ? ReadPacketLong(stream->source) : 0;
        if (command != 13) {
            uint32_t material = diffuse;
            if (stream->multipleLights && command == 12)
                material = (diffuse & 0xffffU) | (diffuse << 16U);
            g_modelPacketState.materialColour = material;
            if (stream->multipleLights) {
                g_packetTint = command == 14 ? material == 0xffffffffU ? material & ~1U : material | 1U : material;
                if (command == 14) {
                    g_modelPacketMaterial.packedAlpha = material & 0xff000000U;
                    g_modelPacketMaterial.alpha = (float)(diffuse >> 24U);
                }
            }
            {
                float red = reciprocal255, green = reciprocal255, blue = reciprocal255;
                if (!stream->multipleLights) {
                    red *= ModelFloatFromBits(g_lightRecords[0][command == 12 ? 8 : 6]);
                    green *= ModelFloatFromBits(g_lightRecords[0][7]);
                    blue *= ModelFloatFromBits(g_lightRecords[0][8]);
                }
                g_modelPacketMaterial.diffuse.x = (float)(diffuse >> 24U) * reciprocal255;
                g_modelPacketMaterial.diffuse.y = (float)((diffuse >> 16U) & 255U) * red;
                g_modelPacketMaterial.diffuse.z = (float)((diffuse >> 8U) & 255U) * green;
                g_modelPacketMaterial.diffuse.w = (float)(diffuse & 255U) * blue;
            }
        }
        if (command != 12) {
            float red = reciprocal255, green = reciprocal255, blue = reciprocal255;
            if (!stream->multipleLights) {
                red *= ModelFloatFromBits(g_lightRecords[0][6]);
                green *= ModelFloatFromBits(g_lightRecords[0][7]);
                blue *= ModelFloatFromBits(g_lightRecords[0][8]);
            }
            g_modelPacketMaterial.specular.y = (float)((specular >> 16U) & 255U) * red;
            g_modelPacketMaterial.specular.z = (float)((specular >> 8U) & 255U) * green;
            g_modelPacketMaterial.specular.w = (float)(specular & 255U) * blue;
        }
        stream->source += command == 14 ? 4 : 2;
    }
}

static PacketVertex ReadPacketVertex(PacketStream *stream, PacketVertexForm form) {
    const uint16_t *record = stream->source;
    const int32_t index = ReadPacketShort(record);
    ModelProjectedVertex point;
    PacketVertex vertex;
    point = stream->vertices[index];
    vertex.x = point.x;
    vertex.y = point.y;
    vertex.inverseDepth = point.inverseDepth;
    vertex.luminance = point.luminance;
    vertex.colour = ModelFloatToBits(point.luminance);
    vertex.specularDot = 0.0f;
    vertex.u = vertex.v = 0.0f;
    switch (form) {
    case MODEL_VERTEX_FORM(SingleLitTextured):
    case MODEL_VERTEX_FORM(PrecolouredTextured):
    case MODEL_VERTEX_FORM(StreamColouredTextured):
        vertex.u = (float)(ReadPacketShort(record + 1)) * stream->uvDivisor;
        vertex.v = (float)(ReadPacketShort(record + 2)) * stream->uvDivisor;
        if (form == MODEL_VERTEX_FORM(StreamColouredTextured)) {
            vertex.colour = ReadPacketLong(record + 3);
            stream->source += 5;
        } else {
            stream->source += 3;
        }
        break;
    case MODEL_VERTEX_FORM(SingleLitEnvironment):
    case MODEL_VERTEX_FORM(PrecolouredEnvironment): {
        const uint32_t *workspace = (const uint32_t *)(g_modelPacketState.back);
        const uint32_t uv = workspace[index * (form == MODEL_VERTEX_FORM(SingleLitEnvironment) ? 2 : 1)];
        vertex.u = ModelFloatFromBits(uv);
        vertex.v = ModelFloatFromBits(uv << 16U);
        ++stream->source;
    } break;
    case MODEL_VERTEX_FORM(SingleLitUntextured):
    case MODEL_VERTEX_FORM(PrecolouredUntextured):
        ++stream->source;
        break;
    case MODEL_VERTEX_FORM(StreamColouredUntextured):
        vertex.colour = ReadPacketLong(record + 1);
        stream->source += 3;
        break;
    }
    if (form == MODEL_VERTEX_FORM(SingleLitTextured) || form == MODEL_VERTEX_FORM(SingleLitEnvironment) || form == MODEL_VERTEX_FORM(SingleLitUntextured))
        vertex.specularDot = ((const float *)(g_modelPacketState.back))[index * 2 + 1];
    return vertex;
}

static bool PacketVertexInFront(const PacketVertex *vertex) { return ModelFloatToSignedBits(vertex->inverseDepth) >= 0; }

static bool PacketVertexClipped(const PacketStream *stream, const PacketVertex *vertex) {
    return ModelFloatToBits(vertex->inverseDepth) > stream->inverseNearBits;
}

static bool PacketTriangleVisible(const PacketVertex *triangle, bool reverse) {
    const float first = (triangle[2].x - triangle[1].x) * (triangle[2].y - triangle[0].y);
    float area = 0.0f - first;
    area = SHEN_FMA(triangle[2].x - triangle[0].x, triangle[2].y - triangle[1].y, area);
    if (reverse)
        area = -area;
    return area > 0.0f;
}

static bool PrecolouredForm(PacketVertexForm form) {
    return form == MODEL_VERTEX_FORM(PrecolouredTextured) || form == MODEL_VERTEX_FORM(PrecolouredEnvironment) ||
           form == MODEL_VERTEX_FORM(PrecolouredUntextured);
}

static void ExecutePacketStrips(PacketStream *stream, PacketVertexForm form, bool useCullXor) {
    stream->source += 2;
    {
        uint32_t strips = (uint32_t)(ReadPacketShort(stream->source++));
        do {
            const int32_t signedCount = ReadPacketShort(stream->source++);
            uint32_t remaining = (uint32_t)(signedCount < 0 ? -signedCount : signedCount);
            bool reverse = signedCount >= 0;
            if (useCullXor)
                reverse ^= (int32_t)(g_modelCullXor) < 0;
            {
                PacketVertex triangle[3];
                triangle[0] = ReadPacketVertex(stream, form);
                reverse ^= PacketVertexInFront(&triangle[0]);
                {
                    uint32_t frontHistory = PacketVertexInFront(&triangle[0]);
                    uint32_t clipHistory = PacketVertexClipped(stream, &triangle[0]);
                    if (--remaining == 0)
                        continue;
                    triangle[1] = ReadPacketVertex(stream, form);
                    reverse ^= PacketVertexInFront(&triangle[1]);
                    frontHistory = (frontHistory << 1U) | PacketVertexInFront(&triangle[1]);
                    clipHistory = (clipHistory << 1U) | PacketVertexClipped(stream, &triangle[1]);
                    {
                        uint32_t activeStrip = 0;
                        while (--remaining != 0) {
                            triangle[2] = ReadPacketVertex(stream, form);
                            reverse ^= !(frontHistory & 4U);
                            reverse ^= PacketVertexInFront(&triangle[2]);
                            frontHistory = (frontHistory << 1U) | PacketVertexInFront(&triangle[2]);
                            clipHistory = ((clipHistory << 1U) | PacketVertexClipped(stream, &triangle[2])) & 7U;
                            {
                                const bool visible = PacketTriangleVisible(triangle, reverse);
                                if (activeStrip) {
                                    if (visible && clipHistory == 0) {
                                        FlushPacket(stream->cursor);
                                        stream->cursor += 32;
                                        WritePacketVertex(stream, form, &triangle[2], PrecolouredForm(form) ? stream->cursor + 4 : activeStrip, true, false);
                                    } else {
                                        StorePacket(stream->cursor, 0, 0xffffffffU);
                                        FlushPacket(stream->cursor);
                                        stream->cursor += 32;
                                        activeStrip = 0;
                                        if (visible && clipHistory != 0)
                                            WriteClippedPacketTriangle(stream, form, triangle, 1);
                                    }
                                } else if (visible && clipHistory != 7) {
                                    if (clipHistory) {
                                        WriteClippedPacketTriangle(stream, form, triangle, clipHistory);
                                    } else {
                                        activeStrip = stream->cursor;
                                        {
                                            unsigned vertex;
                                            for (vertex = 0; vertex < 3; ++vertex) {
                                                if (vertex) {
                                                    FlushPacket(stream->cursor);
                                                    stream->cursor += 32;
                                                }
                                                WritePacketVertex(stream, form, &triangle[vertex], PrecolouredForm(form) ? stream->cursor + 4 : activeStrip,
                                                                  true, vertex == 1);
                                            }
                                        }
                                    }
                                }
                                triangle[0] = triangle[1];
                                triangle[1] = triangle[2];
                            }
                        }
                        if (activeStrip) {
                            StorePacket(stream->cursor, 0, 0xffffffffU);
                            FlushPacket(stream->cursor);
                            stream->cursor += 32;
                        }
                    }
                }
            }
        } while (--strips != 0);
        *stream->selectedCursor = stream->cursor;
    }
}

#if SHENMUE_IS_DEMO
static const uint8_t angleTable[] = {0,  0,  1,  1,  1,  2,  2,  2,  3,  3,  3,  3,  4,  4,  4,  5,  5,  5,  6,  6,  6,  7,  7,  7,  8,  8,
                                      8,  8,  9,  9,  9,  10, 10, 10, 11, 11, 11, 11, 12, 12, 12, 13, 13, 13, 13, 14, 14, 14, 15, 15, 15, 15,
                                      16, 16, 16, 17, 17, 17, 17, 18, 18, 18, 18, 19, 19, 19, 19, 20, 20, 20, 20, 21, 21, 21, 21, 22, 22, 22,
                                      22, 23, 23, 23, 23, 23, 24, 24, 24, 24, 25, 25, 25, 25, 25, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 28,
                                      28, 28, 28, 28, 29, 29, 29, 29, 29, 29, 30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 32, 32, 32, 32};
static const uint16_t octantTable[] = {0x0, 0x81, 0x201, 0x180, 0x101, 0x80, 0x100, 0x181};
static uint32_t PackBumpLight(float x, float y, float z) {
    uint32_t octant = (0.0f > x ? 4U : 0U) | (0.0f > z ? 2U : 0U);
     float ratio;
    uint32_t packed;
     uint8_t index;
     int32_t angle;

    x = SHEN_FABS(x);
    z = SHEN_FABS(z);
    if (z > x) {
        const float swap = x;
        x = z;
        z = swap;
        octant |= 1U;
    }
    ratio = z / x;
    packed = octantTable[octant];
    if (!(0.0f > y))
        packed |= (uint32_t)(TruncatePacketFloat(y * 255.0f)) << 17U;
    {
const bool subtract = (packed & 1U) != 0;
    packed >>= 1U;
    index = (uint8_t)(TruncatePacketFloat(SHEN_FMA(128.0f, ratio, 0.5f)));
    angle = angleTable[index];
    packed += subtract ? -angle : angle;
    {
const float horizontal = SHEN_SQRT(1.0f - y * y);
    return packed | (uint32_t)(TruncatePacketFloat(horizontal * 255.0f)) << 8U;

}
}
}

static BumpVertex ReadBumpVertex(PacketStream *stream) {
    const BumpPacketVertex *record = (const BumpPacketVertex *)(stream->source);
    ModelProjectedVertex point;
    point = stream->vertices[record->index];
    {
BumpVertex vertex;
    vertex.record = record;
    vertex.projected.x = point.x;
    vertex.projected.y = point.y;
    vertex.projected.inverseDepth = point.inverseDepth;
    vertex.projected.u = (float)(record->u) * stream->uvDivisor;
    vertex.projected.v = (float)(record->v) * stream->uvDivisor;
    stream->source += 12;
    return vertex;

}
}

static uint32_t BumpVertexLight(const BumpPacketVertex *record, const Matrix4x4 *packetMatrix) {
    Vector3 basis[3] = {0};
    basis[0].x = ModelFloatFromBits((uint32_t)(record->basisX[0]) << 16U);
    basis[0].y = ModelFloatFromBits((uint32_t)(record->basisX[1]) << 16U);
    basis[0].z = ModelFloatFromBits((uint32_t)(record->basisX[2]) << 16U);
    basis[1].x = ModelFloatFromBits((uint32_t)(record->basisY[0]) << 16U);
    basis[1].y = ModelFloatFromBits((uint32_t)(record->basisY[1]) << 16U);
    basis[1].z = ModelFloatFromBits((uint32_t)(record->basisY[2]) << 16U);
    basis[2].x = ModelFloatFromBits((uint32_t)(record->basisZ[0]) << 16U);
    basis[2].y = ModelFloatFromBits((uint32_t)(record->basisZ[1]) << 16U);
    basis[2].z = ModelFloatFromBits((uint32_t)(record->basisZ[2]) << 16U);
    njSetMatrix(0, packetMatrix);
    {
        int32_t axis;
        for (axis = 0; axis < 3; ++axis)
            njCalcVector(0, &basis[axis], &basis[axis]);
    }
    {
Matrix4x4 transpose;
    transpose = *packetMatrix;
    {
        uint32_t row;
        for (row = 0; row < 3; ++row) {
            uint32_t column;
            for (column = 0; column < 3; ++column)
                (&transpose.rows[row].x)[column] = (&basis[column].x)[row];
        }
    }
    {
Vector3 light;
    light.x = packetMatrix->rows[3].x;
    light.y = packetMatrix->rows[3].y;
    light.z = packetMatrix->rows[3].z;
    njSetMatrix(0, &transpose);
    njCalcVector(0, &light, &light);
    njSetMatrix(0, packetMatrix);
    return PackBumpLight(light.x, light.y, light.z);

}
}
}

static void WriteBumpVertex(PacketStream *stream, const PacketVertex *vertex, bool full, uint32_t light) {
    if (full) {
        StorePacket(stream->cursor, 7, light);
        StorePacket(stream->cursor, 6, g_modelPacketState.materialColour);
    }
    StorePacketFloat(stream->cursor, 5, vertex->v);
    StorePacketFloat(stream->cursor, 4, vertex->u);
    StorePacketFloat(stream->cursor, 3, vertex->inverseDepth);
    StorePacketFloat(stream->cursor, 2, vertex->y);
    StorePacketFloat(stream->cursor, 1, vertex->x);
    StorePacket(stream->cursor, 0, stream->cursor + 4);
}

static PacketVertex BumpClipEdge(const PacketVertex *anchor, const PacketVertex *other, float anchorDepth, float otherDepth, uint32_t inverseNearBits) {
    const float anchorX = anchor->x * anchorDepth;
    const float anchorY = anchor->y * anchorDepth;
    const float otherX = other->x * otherDepth;
    const float otherY = other->y * otherDepth;
    const float delta = g_modelPacketState.nearClip - anchorDepth;
    const float fraction = delta / (otherDepth - anchorDepth);
    PacketVertex result;
    result.x = SHEN_FMA(fraction, otherX - anchorX, anchorX) * ModelFloatFromBits(inverseNearBits);
    result.y = SHEN_FMA(fraction, otherY - anchorY, anchorY) * ModelFloatFromBits(inverseNearBits);
    result.u = SHEN_FMA(fraction, other->u - anchor->u, anchor->u);
    result.v = SHEN_FMA(fraction, other->v - anchor->v, anchor->v);
    result.inverseDepth = ModelFloatFromBits(inverseNearBits);
    return result;
}

static void WriteOriginalBumpVertex(PacketStream *stream, const BumpVertex *triangle, unsigned index, uint32_t light) {
    WriteBumpVertex(stream, &triangle[index].projected, false, light);
    FlushPacket(stream->cursor);
    stream->cursor += 32;
}

static void BumpClipTriangle(PacketStream *stream, const BumpVertex *triangle, uint32_t mask, const Matrix4x4 *packetMatrix) {
    const uint32_t light = BumpVertexLight(triangle[2].record, packetMatrix);

    unsigned anchor, first, second;
     float depth;

    switch (mask) {
    case 1:
        WriteOriginalBumpVertex(stream, triangle, 0, light);
        WriteOriginalBumpVertex(stream, triangle, 1, light);
        anchor = 2;
        first = 0;
        second = 1;
        break;
    case 2:
        WriteOriginalBumpVertex(stream, triangle, 0, light);
        WriteOriginalBumpVertex(stream, triangle, 2, light);
        anchor = 1;
        first = 0;
        second = 2;
        break;
    case 3:
        WriteOriginalBumpVertex(stream, triangle, 0, light);
        anchor = 0;
        first = 1;
        second = 2;
        break;
    case 4:
        WriteOriginalBumpVertex(stream, triangle, 1, light);
        WriteOriginalBumpVertex(stream, triangle, 2, light);
        anchor = 0;
        first = 1;
        second = 2;
        break;
    case 5:
        WriteOriginalBumpVertex(stream, triangle, 1, light);
        anchor = 1;
        first = 0;
        second = 2;
        break;
    case 6:
        WriteOriginalBumpVertex(stream, triangle, 2, light);
        anchor = 2;
        first = 0;
        second = 1;
        break;
    default:
        return;
    }
    depth = 1.0f / triangle[anchor].projected.inverseDepth;
    {
PacketVertex clipped;
    clipped = BumpClipEdge(&triangle[anchor].projected, &triangle[first].projected, depth, 1.0f / triangle[first].projected.inverseDepth, stream->inverseNearBits);
    WriteBumpVertex(stream, &clipped, true, light);
    FlushPacket(stream->cursor);
    stream->cursor += 32;
    clipped =
        BumpClipEdge(&triangle[anchor].projected, &triangle[second].projected, depth, 1.0f / triangle[second].projected.inverseDepth, stream->inverseNearBits);
    WriteBumpVertex(stream, &clipped, true, light);

}
}

static void BumpClipContinuation(PacketStream *stream, const BumpVertex *triangle, const Matrix4x4 *packetMatrix) {
    const uint32_t light = BumpVertexLight(triangle[2].record, packetMatrix);
     float depth;

    FlushPacket(stream->cursor);
    stream->cursor += 32;
    depth = SignedReciprocalDepth(triangle[2].projected.inverseDepth);
    {
PacketVertex clipped;
    clipped = BumpClipEdge(&triangle[2].projected, &triangle[0].projected, depth, 1.0f / triangle[0].projected.inverseDepth, stream->inverseNearBits);
    WriteBumpVertex(stream, &clipped, true, light);
    FlushPacket(stream->cursor);
    stream->cursor += 32;
    clipped =
        BumpClipEdge(&triangle[2].projected, &triangle[1].projected, depth, SignedReciprocalDepth(triangle[1].projected.inverseDepth), stream->inverseNearBits);
    WriteBumpVertex(stream, &clipped, true, light);

}
}

static bool BumpTriangleVisible(const BumpVertex *triangle, bool reverse) {
    float area = triangle[1].projected.x - triangle[2].projected.x;
    area = -area;
    area *= triangle[0].projected.y - triangle[2].projected.y;
    area = SHEN_FMA(triangle[0].projected.x - triangle[2].projected.x, triangle[1].projected.y - triangle[2].projected.y, area);
    if (reverse)
        area = -area;
    return !(area > 0.0f);
}

static void CloseBumpStrip(PacketStream *stream) {
    StorePacket(stream->cursor, 0, (uint32_t)((int32_t)(stream->cursor) >> 1));
    FlushPacket(stream->cursor);
    stream->cursor += 32;
}

static void ExecuteBumpPacketStrips(PacketStream *stream) {
    Matrix4x4 packetMatrix;
    uint32_t strips;

    njGetMatrix(&packetMatrix);
    {
Matrix4x4 model;
    model = *(g_matrixStack.top.stack - 1);
    {
        uint32_t row;
        for (row = 0; row < 3; ++row) {
            uint32_t column;
            for (column = 0; column < 3; ++column)
                (&packetMatrix.rows[row].x)[column] = (&model.rows[row].x)[column];
        }
    }
    {
    struct Vector4 initialValue0 = {0};
    initialValue0.x = ModelFloatFromBits(g_lightRecords[0][16]);
    initialValue0.y = ModelFloatFromBits(g_lightRecords[0][17]);
    initialValue0.z = ModelFloatFromBits(g_lightRecords[0][18]);
    initialValue0.w = stream->uvDivisor;
    packetMatrix.rows[3] = initialValue0;
}
    njSetMatrix(0, &packetMatrix);
    stream->source += 2;
    strips = (uint32_t)(ReadPacketShort(stream->source++));
    do {
        const int32_t signedCount = ReadPacketShort(stream->source++);
        uint32_t remaining = (uint32_t)(signedCount < 0 ? -signedCount : signedCount);
        bool reverse = signedCount >= 0;
        BumpVertex triangle[3];
    uint32_t clipHistory;

        triangle[0] = ReadBumpVertex(stream);
        triangle[1] = ReadBumpVertex(stream);
        remaining -= 2;
        reverse ^= ModelFloatToSignedBits(triangle[0].projected.inverseDepth) > 0;
        reverse ^= ModelFloatToSignedBits(triangle[1].projected.inverseDepth) > 0;
        clipHistory = ((uint32_t)(PacketVertexClipped(stream, &triangle[0].projected)) << 1U) | PacketVertexClipped(stream, &triangle[1].projected);
        {
bool active = false;
        while (remaining-- != 0) {
            triangle[2] = ReadBumpVertex(stream);
            reverse ^= ModelFloatToSignedBits(triangle[2].projected.inverseDepth) > 0;
            clipHistory = ((clipHistory << 1U) | PacketVertexClipped(stream, &triangle[2].projected)) & 7U;
            {
const bool visible = clipHistory != 7 && BumpTriangleVisible(triangle, reverse);
            reverse ^= !(ModelFloatToSignedBits(triangle[0].projected.inverseDepth) > 0);
            if (active) {
                if (visible && clipHistory == 0) {
                    FlushPacket(stream->cursor);
                    stream->cursor += 32;
                    WriteBumpVertex(stream, &triangle[2].projected, true, BumpVertexLight(triangle[2].record, &packetMatrix));
                } else {
                    if (visible && clipHistory)
                        BumpClipContinuation(stream, triangle, &packetMatrix);
                    CloseBumpStrip(stream);
                    active = false;
                }
            } else if (visible) {
                if (clipHistory) {
                    BumpClipTriangle(stream, triangle, clipHistory, &packetMatrix);
                    CloseBumpStrip(stream);
                } else {
                    WriteBumpVertex(stream, &triangle[0].projected, false, 0);
                    FlushPacket(stream->cursor);
                    stream->cursor += 32;
                    WriteBumpVertex(stream, &triangle[1].projected, false, 0);
                    FlushPacket(stream->cursor);
                    stream->cursor += 32;
                    WriteBumpVertex(stream, &triangle[2].projected, true, BumpVertexLight(triangle[2].record, &packetMatrix));
                    active = true;
                }
            }
            triangle[0] = triangle[1];
            triangle[1] = triangle[2];
        
}
}
        if (active)
            CloseBumpStrip(stream);
    
}
} while (--strips != 0);
    *stream->selectedCursor = stream->cursor;

}
}
#endif

static void ExecutePacketCommand(PacketStream *stream, uint32_t command) {
    switch (command) {
    case 0:
        ++stream->source;
        return;
    case 1:
        stream->source = (const uint16_t *)((const SHEN_BYTE *)(stream->source + 2) + ReadPacketShort(stream->source + 1));
        return;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        SelectPacketHeader(stream, command);
        return;
    case 8: {
        int32_t power = ReadPacketShort(stream->source + 1);
        if (power >= 17)
            power = 10;
        else if (power >= 9)
            power = 9;
        g_modelSpecularPowerOffset = (uint32_t)(power) << 2U;
        stream->source += 2;
    }
        return;
    case 9:
        stream->source += 2;
        return;
    case 10: {
        const int32_t index = ReadPacketShort(stream->source + 3) + (int16_t)(g_modelPacketState.textureIndexOffset);
        const int32_t texture = (int16_t)(g_modelPacketState.textureTable[index * 3]);
        g_modelPacketState.textureAddressBias = (uint32_t)(texture) << 21U;
        stream->source += 4;
    }
        return;
    case 11:
        stream->uvDivisor = 1.0f / (float)(ReadPacketShort(stream->source + 1));
        stream->source += 2;
        return;
    case 12:
    case 13:
    case 14:
    case 15:
        SetPacketMaterial(stream, command);
        return;
    case 16:
        ExecutePacketStrips(stream, stream->multipleLights ? MODEL_VERTEX_FORM(PrecolouredUntextured) : MODEL_VERTEX_FORM(SingleLitUntextured), true);
        return;
    case 17:
        ExecutePacketStrips(stream, stream->multipleLights ? MODEL_VERTEX_FORM(PrecolouredTextured) : MODEL_VERTEX_FORM(SingleLitTextured), true);
        return;
    case 18:
    case 24:
    case 26:
        ExecutePacketStrips(stream, MODEL_VERTEX_FORM(StreamColouredUntextured), true);
        return;
    case 19:
        ExecutePacketStrips(stream, stream->multipleLights ? MODEL_VERTEX_FORM(PrecolouredEnvironment) : MODEL_VERTEX_FORM(SingleLitEnvironment), false);
        return;
    case 20:
    case 25:
    case 28:
        ExecutePacketStrips(stream, MODEL_VERTEX_FORM(StreamColouredTextured), true);
        return;
    case 21:
#if SHENMUE_IS_DEMO
        ExecuteBumpPacketStrips(stream);
        return;
#endif
    default:
        stream->source = (const uint16_t *)((const SHEN_BYTE *)(stream->source + 2) + ReadPacketShort(stream->source + 1));
        return;
    }
}

static void DispatchPacketCommand0(PacketStream *stream) { ExecutePacketCommand(stream, 0); }
static void DispatchPacketCommand1(PacketStream *stream) { ExecutePacketCommand(stream, 1); }
static void DispatchPacketCommand2(PacketStream *stream) { ExecutePacketCommand(stream, 2); }
static void DispatchPacketCommand3(PacketStream *stream) { ExecutePacketCommand(stream, 3); }
static void DispatchPacketCommand4(PacketStream *stream) { ExecutePacketCommand(stream, 4); }
static void DispatchPacketCommand5(PacketStream *stream) { ExecutePacketCommand(stream, 5); }
static void DispatchPacketCommand6(PacketStream *stream) { ExecutePacketCommand(stream, 6); }
static void DispatchPacketCommand7(PacketStream *stream) { ExecutePacketCommand(stream, 7); }
static void DispatchPacketCommand8(PacketStream *stream) { ExecutePacketCommand(stream, 8); }
static void DispatchPacketCommand9(PacketStream *stream) { ExecutePacketCommand(stream, 9); }
static void DispatchPacketCommand10(PacketStream *stream) { ExecutePacketCommand(stream, 10); }
static void DispatchPacketCommand11(PacketStream *stream) { ExecutePacketCommand(stream, 11); }
static void DispatchPacketCommand12(PacketStream *stream) { ExecutePacketCommand(stream, 12); }
static void DispatchPacketCommand13(PacketStream *stream) { ExecutePacketCommand(stream, 13); }
static void DispatchPacketCommand14(PacketStream *stream) { ExecutePacketCommand(stream, 14); }
static void DispatchPacketCommand15(PacketStream *stream) { ExecutePacketCommand(stream, 15); }
static void DispatchPacketCommand16(PacketStream *stream) { ExecutePacketCommand(stream, 16); }
static void DispatchPacketCommand17(PacketStream *stream) { ExecutePacketCommand(stream, 17); }
static void DispatchPacketCommand18(PacketStream *stream) { ExecutePacketCommand(stream, 18); }
static void DispatchPacketCommand19(PacketStream *stream) { ExecutePacketCommand(stream, 19); }
static void DispatchPacketCommand20(PacketStream *stream) { ExecutePacketCommand(stream, 20); }
static void DispatchPacketCommand21(PacketStream *stream) { ExecutePacketCommand(stream, 21); }

const uint32_t g_modelPacketSingleDispatch[32] = {
    (uint32_t)(&DispatchPacketCommand0),  (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand2),  (uint32_t)(&DispatchPacketCommand3),
    (uint32_t)(&DispatchPacketCommand4),  (uint32_t)(&DispatchPacketCommand5),
    (uint32_t)(&DispatchPacketCommand6),  (uint32_t)(&DispatchPacketCommand7),
    (uint32_t)(&DispatchPacketCommand8),  (uint32_t)(&DispatchPacketCommand9),
    (uint32_t)(&DispatchPacketCommand10), (uint32_t)(&DispatchPacketCommand11),
    (uint32_t)(&DispatchPacketCommand12), (uint32_t)(&DispatchPacketCommand13),
    (uint32_t)(&DispatchPacketCommand14), (uint32_t)(&DispatchPacketCommand15),
    (uint32_t)(&DispatchPacketCommand16), (uint32_t)(&DispatchPacketCommand17),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand19),
    (uint32_t)(&DispatchPacketCommand20), (uint32_t)(SHENMUE_IS_S1 ? DispatchPacketCommand1 : DispatchPacketCommand21),
    (uint32_t)(&DispatchPacketCommand1),  (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand20),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand20), (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand1),  (uint32_t)(&DispatchPacketCommand1),
};

const uint32_t g_modelPacketMultipleDispatch[32] = {
    (uint32_t)(&DispatchPacketCommand0),  (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand2),  (uint32_t)(&DispatchPacketCommand3),
    (uint32_t)(&DispatchPacketCommand4),  (uint32_t)(&DispatchPacketCommand5),
    (uint32_t)(&DispatchPacketCommand6),  (uint32_t)(&DispatchPacketCommand7),
    (uint32_t)(&DispatchPacketCommand8),  (uint32_t)(&DispatchPacketCommand9),
    (uint32_t)(&DispatchPacketCommand10), (uint32_t)(&DispatchPacketCommand11),
    (uint32_t)(&DispatchPacketCommand12), (uint32_t)(&DispatchPacketCommand13),
    (uint32_t)(&DispatchPacketCommand14), (uint32_t)(&DispatchPacketCommand15),
    (uint32_t)(&DispatchPacketCommand16), (uint32_t)(&DispatchPacketCommand17),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand19),
    (uint32_t)(&DispatchPacketCommand20), (uint32_t)(SHENMUE_IS_S1 ? DispatchPacketCommand1 : DispatchPacketCommand21),
    (uint32_t)(&DispatchPacketCommand1),  (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand20),
    (uint32_t)(&DispatchPacketCommand18), (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand20), (uint32_t)(&DispatchPacketCommand1),
    (uint32_t)(&DispatchPacketCommand1),  (uint32_t)(&DispatchPacketCommand1),
};

void ExecuteModelPacketStream(const uint16_t *packets) {
    PacketStream stream;
    stream.source = packets;
    stream.vertices = (const ModelProjectedVertex *)(g_modelPacketState.front);
    stream.uvDivisor = 1.0f / 256.0f;
    stream.inverseNearBits = ModelFloatToBits(g_modelPacketState.inverseNearClip);
    stream.selectedCursor = 0;
    stream.multipleLights = g_modelPacketState.dispatch == g_modelPacketMultipleDispatch;
    while (ReadPacketShort(stream.source) >= 0) {
        const uint32_t command = *stream.source & (SHENMUE_IS_S1 ? 0x1fU : 0xffU);
        const uint32_t handler = g_modelPacketState.dispatch[command];
        ((void (*)(PacketStream *))(handler))(&stream);
    }
}
#endif
