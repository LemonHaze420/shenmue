#include "platform/dc/sdk_dc.h"
#include "platform/dc/model_packets_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include "platform/dc/matrix_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/legacy_renderer_dc.h"
#include "s1/shadow_volume_dc.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <mathf.h>

#include "platform/dc/model_float_bits_dc.h"

static uint32_t *g_modifierOutput;
static bool g_modifierHasVertices;
static Vector3 g_modifierDirection;
static Vector3 g_modifierLightPosition;
static Vector3 g_modifierExtrusion;

static void AddModifierTriangle(const ShadowVertex *first, const ShadowVertex *second, const ShadowVertex *third) {
    if (!g_modifierHasVertices) {
        g_modifierHasVertices = true;
        g_modifierOutput = (uint32_t *)((g_sdkVertexBufferPointers[1] & 0x03ffffffU) | 0xac000000U);
        g_modifierOutput[0] = g_shadowVolumeStripContext[0];
        g_modifierOutput[1] = g_shadowVolumeStripContext[1];
        g_modifierOutput += 8;
    }
    g_modifierOutput[0] = 0xffffffffU;
    g_modifierOutput[1] = ModelFloatToBits(first->position.x * first->inverseDepth);
    g_modifierOutput[2] = ModelFloatToBits(first->position.y * first->inverseDepth);
    g_modifierOutput[3] = ModelFloatToBits(first->inverseDepth);
    g_modifierOutput[4] = ModelFloatToBits(second->position.x * second->inverseDepth);
    g_modifierOutput[5] = ModelFloatToBits(second->position.y * second->inverseDepth);
    g_modifierOutput[6] = ModelFloatToBits(second->inverseDepth);
    g_modifierOutput[7] = ModelFloatToBits(third->position.x * third->inverseDepth);
    g_modifierOutput[8] = ModelFloatToBits(third->position.y * third->inverseDepth);
    g_modifierOutput[9] = ModelFloatToBits(third->inverseDepth);
    g_modifierOutput += 16;
}

static uint32_t ModifierClipType(const ShadowVertex *vertices, const int16_t *indices) {
    uint32_t result = 0;
    {
        int32_t index;
        for (index = 0; index < 3; ++index)
            result = (result << 1) | (ModelFloatToBits(vertices[indices[index]].inverseDepth) >> 31);
    }
    return result;
}

static uint32_t AddModifierCap(ShadowVertex *vertices, const int16_t *indices, ShadowVertex *points, const int16_t *edges) {
    const uint32_t type = ModifierClipType(vertices, indices);
    switch (type) {
    case 0:
        AddModifierTriangle(&vertices[indices[0]], &vertices[indices[1]], &vertices[indices[2]]);
        break;
    case 1:
        AddModifierTriangle(&points[edges[2]], &vertices[indices[0]], &vertices[indices[1]]);
        AddModifierTriangle(&points[edges[2]], &vertices[indices[1]], &points[edges[1]]);
        break;
    case 2:
        AddModifierTriangle(&points[edges[1]], &vertices[indices[2]], &vertices[indices[0]]);
        AddModifierTriangle(&points[edges[1]], &vertices[indices[0]], &points[edges[0]]);
        break;
    case 3:
        AddModifierTriangle(&vertices[indices[0]], &points[edges[0]], &points[edges[2]]);
        break;
    case 4:
        AddModifierTriangle(&points[edges[0]], &vertices[indices[1]], &vertices[indices[2]]);
        AddModifierTriangle(&points[edges[0]], &vertices[indices[2]], &points[edges[2]]);
        break;
    case 5:
        AddModifierTriangle(&vertices[indices[1]], &points[edges[1]], &points[edges[0]]);
        break;
    case 6:
        AddModifierTriangle(&vertices[indices[2]], &points[edges[2]], &points[edges[1]]);
        break;
    case 7:
        break;
    }
    return type;
}

static void IntersectModifierEdge(const ShadowVertex *first, const ShadowVertex *second, ShadowVertex *point) {
    if ((int32_t)(ModelFloatToBits(first->inverseDepth) ^ ModelFloatToBits(second->inverseDepth)) >= 0) {
        point->inverseDepth = -1.0f;
        return;
    }
    {
        const float nearClip = g_tempNearClip;
        const float amount = (nearClip - second->position.z) * (1.0f / (first->position.z - second->position.z));
        point->inverseDepth = 1.0f / nearClip;
        point->position.z = nearClip;
        {
            float x = second->position.x;
            float y = second->position.y;
            const float deltaX = first->position.x - second->position.x;
            const float deltaY = first->position.y - second->position.y;
            x = SHEN_FMA(amount, deltaX, x);
            y = SHEN_FMA(amount, deltaY, y);
            point->position.x = x;
            point->position.y = y;
        }
    }
}

static void AddModifierClipWall(uint32_t nearType, uint32_t farType, const int16_t *vertices, const int16_t *edges) {
    ShadowVertex *const nearPlane = g_shadowNearPlaneVertices;
    ShadowVertex *const nearPoints = g_shadowEdgeNearPoints;
    ShadowVertex *const farPoints = g_shadowEdgeFarPoints;
    if (nearType == 0 || nearType == 7) {
        if (nearType == 7 && farType == 7)
            return;
        if (farType == (nearType == 0 ? 7U : 0U)) {
            AddModifierTriangle(&nearPlane[vertices[0]], &nearPlane[vertices[1]], &nearPlane[vertices[2]]);
            return;
        }
        AddModifierCap(nearPlane, vertices, farPoints, edges);
        return;
    }
    if (farType == 0 || farType == 7) {
        AddModifierCap(nearPlane, vertices, nearPoints, edges);
        return;
    }
    if (nearType == farType) {
        int16_t first;
        int16_t second;
        switch (nearType) {
        case 1:
        case 6:
            first = edges[2];
            second = edges[1];
            break;
        case 2:
        case 5:
            first = edges[1];
            second = edges[0];
            break;
        case 3:
        case 4:
            first = edges[0];
            second = edges[2];
            break;
        default:
            return;
        }
        AddModifierTriangle(&nearPoints[first], &nearPoints[second], &farPoints[second]);
        AddModifierTriangle(&nearPoints[first], &farPoints[second], &farPoints[first]);
        return;
    }
    if (nearType & 4U) {
        nearType = ~nearType & 7U;
        farType = ~farType & 7U;
    }
    {
        int16_t edge;
        int16_t vertex;
        int16_t otherEdge;
        const ShadowVertex *corner;
        switch (nearType) {
        case 1:
            corner = &farPoints[edges[0]];
            if (farType == 3) {
                edge = edges[2];
                vertex = vertices[1];
                otherEdge = edges[1];
            } else {
                edge = edges[1];
                vertex = vertices[0];
                otherEdge = edges[2];
            }
            break;
        case 2:
            corner = &farPoints[edges[2]];
            if (farType == 3) {
                edge = edges[0];
                vertex = vertices[2];
                otherEdge = edges[1];
            } else {
                edge = edges[1];
                vertex = vertices[0];
                otherEdge = edges[0];
            }
            break;
        case 3:
            corner = &farPoints[edges[1]];
            if (farType == 2) {
                edge = edges[0];
                vertex = vertices[2];
                otherEdge = edges[2];
            } else {
                edge = edges[2];
                vertex = vertices[1];
                otherEdge = edges[0];
            }
            break;
        default:
            return;
        }
        AddModifierTriangle(&nearPoints[edge], &nearPoints[otherEdge], &nearPlane[vertex]);
        AddModifierTriangle(&nearPoints[edge], &nearPlane[vertex], corner);
        AddModifierTriangle(&nearPoints[edge], corner, &farPoints[edge]);
    }
}

static void PrepareModifierVertices(const ShadowFace *faces, int32_t count, const ShadowEdge *edges, bool pointLight) {
    {
        int32_t index;
        for (index = 0; index < count; ++index) {
            const ShadowFace *face = &faces[index];
            Vector3 light;
            light = pointLight ? g_shadowFaceLightVectors[index] : g_modifierDirection;
            if (!(njInnerProduct(&face->normal, &light) < 0.0f))
                continue;
            {
                int edgeSlot;
                for (edgeSlot = 0; edgeSlot < 3; ++edgeSlot) {
                    int16_t edgeIndex = face->edges[edgeSlot];
                    uint8_t *flag = &g_shadowEdgeFlags[edgeIndex];
                    if (*flag) {
                        *flag = 2;
                    } else {
                        *flag = 1;
                        {
                            const ShadowEdge *edge = &edges[edgeIndex];
                            IntersectModifierEdge(&g_shadowVertices[edge->vertices[0]], &g_shadowVertices[edge->vertices[1]], &g_shadowEdgeNearPoints[edgeIndex]);
                            IntersectModifierEdge(&g_shadowExtrudedVertices[edge->vertices[0]], &g_shadowExtrudedVertices[edge->vertices[1]],
                                                  &g_shadowEdgeFarPoints[edgeIndex]);
                        }
                    }
                }
            }
            {
                const uint32_t nearType = AddModifierCap(g_shadowVertices, face->vertices, g_shadowEdgeNearPoints, face->edges);
                const uint32_t farType = AddModifierCap(g_shadowExtrudedVertices, face->vertices, g_shadowEdgeFarPoints, face->edges);
                if (nearType || farType)
                    AddModifierClipWall(nearType, farType, face->vertices, face->edges);
            }
        }
    }
}

static void AddModifierSides(const ShadowEdge *edges, int32_t count) {
    {
        int32_t index;
        for (index = 0; index < count; ++index) {
            if (g_shadowEdgeFlags[index] != 1)
                continue;
            {
                const int16_t first = edges[index].vertices[0];
                const int16_t second = edges[index].vertices[1];
                const ShadowVertex *corners[6];
                int32_t size = 0;
                uint32_t sign = ModelFloatToBits(g_shadowVertices[first].inverseDepth);
                if (!(sign >> 31))
                    corners[size++] = &g_shadowVertices[first];
                {
                    uint32_t next = ModelFloatToBits(g_shadowVertices[second].inverseDepth);
                    if ((sign ^ next) >> 31) {
                        corners[size++] = &g_shadowEdgeNearPoints[index];
                        sign = next;
                    }
                    if (!(next >> 31))
                        corners[size++] = &g_shadowVertices[second];
                    next = ModelFloatToBits(g_shadowExtrudedVertices[second].inverseDepth);
                    if ((sign ^ next) >> 31) {
                        corners[size++] = &g_shadowNearPlaneVertices[second];
                        sign = next;
                    }
                    if (!(next >> 31))
                        corners[size++] = &g_shadowExtrudedVertices[second];
                    next = ModelFloatToBits(g_shadowExtrudedVertices[first].inverseDepth);
                    if ((sign ^ next) >> 31) {
                        corners[size++] = &g_shadowEdgeFarPoints[index];
                        sign = next;
                    }
                    if (!(next >> 31))
                        corners[size++] = &g_shadowExtrudedVertices[first];
                    next = ModelFloatToBits(g_shadowVertices[first].inverseDepth);
                    if ((sign ^ next) >> 31)
                        corners[size++] = &g_shadowNearPlaneVertices[first];
                    if (!size)
                        continue;
                    if (size != 3 && size != 4 && size != 5)
                        abort();
                    AddModifierTriangle(corners[0], corners[1], corners[2]);
                    if (size != 3) {
                        AddModifierTriangle(corners[0], corners[2], corners[3]);
                        if (size != 4)
                            AddModifierTriangle(corners[0], corners[3], corners[4]);
                    }
                }
            }
        }
    }
}

static void DrawModifierVolume(const ShadowVolume *volume, const MoveShadowSettings *settings) {
    const int32_t flagWords = ((uint32_t)((int32_t)(volume->edgeCount)) >> 2) + ((volume->edgeCount & 3) != 0);
    {
        int32_t index;
        for (index = 0; index < flagWords; ++index)
            ((uint32_t *)(g_shadowEdgeFlags))[index] = 0;
    }
    {
        const Vector3 *const vertices = (const Vector3 *)(volume->vertices);
        const ShadowEdge *const edges = (const ShadowEdge *)(volume->edges);
        const ShadowFace *const faces = (const ShadowFace *)(volume->faces);
        const bool pointLight = (settings->flags & 1U) != 0;
        if (pointLight) {
            {
                int32_t index;
                for (index = 0; index < volume->faceCount; ++index) {
                    Vector3 vertex;
                    vertex = vertices[faces[index].vertices[0]];
                    g_shadowFaceLightVectors[index].x = g_modifierLightPosition.x - vertex.x;
                    g_shadowFaceLightVectors[index].y = g_modifierLightPosition.y - vertex.y;
                    g_shadowFaceLightVectors[index].z = g_modifierLightPosition.z - vertex.z;
                }
            }
        }
        {
            int32_t index;
            for (index = 0; index < volume->vertexCount; ++index) {
                if (pointLight) {
                    Vector3 delta;
                    delta.x = vertices[index].x - g_modifierLightPosition.x;
                    delta.y = vertices[index].y - g_modifierLightPosition.y;
                    delta.z = vertices[index].z - g_modifierLightPosition.z;
                    {
                        const float scale = settings->length / njScalor(&delta);
                        Vector3 extrusion;
                        extrusion.x = delta.x * scale;
                        extrusion.y = delta.y * scale;
                        extrusion.z = delta.z * scale;
                        njCalcVector(0, &extrusion, &g_modifierExtrusion);
                    }
                }
                {
                    ShadowVertex *near = &g_shadowVertices[index];
                    ShadowVertex *far = &g_shadowExtrudedVertices[index];
                    njCalcPoint(0, (Vector3 *)(vertices + index), &near->position);
                    far->position.x = near->position.x + g_modifierExtrusion.x;
                    far->position.y = near->position.y + g_modifierExtrusion.y;
                    far->position.z = near->position.z + g_modifierExtrusion.z;
                    near->inverseDepth = g_tempNearClip > near->position.z ? -1.0f : 1.0f / near->position.z;
                    far->inverseDepth = g_tempNearClip > far->position.z ? -1.0f : 1.0f / far->position.z;
                    IntersectModifierEdge(near, far, &g_shadowNearPlaneVertices[index]);
                }
            }
        }
        PrepareModifierVertices(faces, volume->faceCount, edges, pointLight);
        AddModifierSides(edges, volume->edgeCount);
        if (g_modifierHasVertices) {
            uint32_t *const last = g_modifierOutput - 16;
            memcpy(last + 16, last, 64);
            last[0] = g_shadowVolumeStripContext[0];
            last[1] = g_shadowVolumeStripContext[1];
            last[8] = g_shadowVolumeLastStripContext[0];
            last[9] = g_shadowVolumeLastStripContext[1];
            g_modifierOutput += 16;
            g_sdkVertexBufferPointers[1] = (g_sdkVertexBufferPointers[1] & 0xfc000000U) | ((uintptr_t)(g_modifierOutput)&0x03ffffffU);
        }
    }
}

void DrawShadowVolumes(ShadowVolume *SHEN_CONST *volumes, SHEN_CONST MoveShadowSettings *settings) {
    Matrix4x4_Push(0);
    kmSetCheapShadowMode(settings->strength);
    g_modifierDirection = settings->lightDirection;
    njTransposeMatrix(0);
    njCalcVector(0, &g_modifierDirection, &g_modifierDirection);
    njTransposeMatrix(0);
    if (settings->flags & 1U) {
        Matrix4x4_Push(0);
        njInvertMatrix(0);
        njCalcPoint(0, (Vector3 *)(&settings->lightDirection), &g_modifierLightPosition);
        MODEL_POP(1);
    }
    {
        Matrix4x4 view;
        GetMatrix(&view);
        LoadMatrix(g_matrixStack.entries[2].stack);
        MODEL_MULTIPLY(&view);
        {
            Matrix4x4 projection;
            GetMatrix(&projection);
            {
                const float halfWidth = g_projectionViewportWidth * 0.5f;
                const float halfHeight = g_projectionViewportHeight * 0.5f;
                const float centreX = g_projectionViewportOriginX + halfWidth;
                const float centreY = g_projectionViewportOriginY + halfHeight;
                {
                    int rowIndex;
                    for (rowIndex = 0; rowIndex < 4; ++rowIndex) {
                        Vector4 *row = &projection.rows[rowIndex];
                        float x = row->x * halfWidth;
                        float y = row->y * -halfHeight;
                        x = SHEN_FMA(row->w, centreX, x);
                        y = SHEN_FMA(row->w, centreY, y);
                        row->x = x;
                        row->y = y;
                        row->z = row->w;
                    }
                }
                LoadMatrix(&projection);
                if (!(settings->flags & 1U)) {
                    Vector3 extrusion;
                    extrusion.x = g_modifierDirection.x * -settings->length;
                    extrusion.y = g_modifierDirection.y * -settings->length;
                    extrusion.z = g_modifierDirection.z * -settings->length;
                    njCalcVector(0, &extrusion, &g_modifierExtrusion);
                }
                for (; *volumes; ++volumes) {
                    g_modifierHasVertices = false;
                    DrawModifierVolume(*volumes, settings);
                }
                MODEL_POP(1);
            }
        }
    }
}

#endif
