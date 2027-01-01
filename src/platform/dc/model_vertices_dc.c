#include "platform/dc/model_render_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/model_packets_dc.h"
#include <string.h>
#if !SHENMUE_IS_S1
#include <umachine.h>
#include <private.h>
void PrepareModelProjectionMatrix(const float *projection, const float *screen);
#endif

#include "platform/dc/model_float_bits_dc.h"

Matrix4x4 g_modelScreenTransform = SHEN_ZERO;
Vector3 g_modelLocalViewDirection = SHEN_ZERO;
uint32_t g_modelSpecularEnabled = 0;

static float ModelDotProduct(const Vector3 *first, const Vector3 *second) {
#if SHENMUE_IS_S1
    return njInnerProduct(first, second);
#else
    float source[4];
    float other[4];
    source[0] = first->x;
    source[1] = first->y;
    source[2] = first->z;
    source[3] = 0.0f;
    other[0] = second->x;
    other[1] = second->y;
    other[2] = second->z;
    other[3] = 0.0f;
    return fipr(source, other);
#endif
}

void UpdateModelScreenTransform() {
    const float width = g_projectionViewportWidth;
    const float height = g_projectionViewportHeight;
    float centreX = g_projectionViewportOriginX;
    float centreY = g_projectionViewportOriginY;
    const float half = 0.5f;
    centreX = SHEN_FMA(half, width, centreX);
    centreY = SHEN_FMA(half, height, centreY);

    {
        Matrix4x4 transform = {{{0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}}};
        transform.rows[0].x = width * half;
        transform.rows[1].y = -(height * half);
        transform.rows[2].z = -0.5f;
        transform.rows[3].x = centreX;
        transform.rows[3].y = centreY;
        transform.rows[3].z = half;
        transform.rows[3].w = 1.0f;
        g_modelScreenTransform = transform;
    }
}

void PrepareSingleModelLight() {
    njTransposeMatrix(0);
    {
        Vector3 direction;
        direction.x = ModelFloatFromBits(g_lightRecords[0][0x68 / 4]);
        direction.y = ModelFloatFromBits(g_lightRecords[0][0x6c / 4]);
        direction.z = ModelFloatFromBits(g_lightRecords[0][0x70 / 4]);
        TransformCurrentVector(&direction, &direction);
        g_lightRecords[0][0x80 / 4] = ModelFloatToBits(direction.x);
        g_lightRecords[0][0x84 / 4] = ModelFloatToBits(direction.y);
        g_lightRecords[0][0x88 / 4] = ModelFloatToBits(direction.z);
        {
            Vector3 viewer;
            viewer.x = 0.0f;
            viewer.y = 0.0f;
            viewer.z = 0.0f;
            TransformCurrentVector(&viewer, &g_modelLocalViewDirection);
            njTransposeMatrix(0);
        }
    }
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void PrepareModelProjection() {
#if SHENMUE_IS_S1 || SHENMUE_DC_HOST
    Matrix4x4 matrix;
    njGetMatrix(&matrix);
    njSetMatrix(0, g_matrixStack.entries[2].stack);
    MultiplyCurrentMatrix(&matrix);
    njGetMatrix(&matrix);
    njSetMatrix(0, &g_modelScreenTransform);
    MultiplyCurrentMatrix(&matrix);
#else
    const float *projection = &g_matrixStack.entries[2].stack->rows[0].x;
    const float *screen = &g_modelScreenTransform.rows[0].x;
    PrepareModelProjectionMatrix(projection, screen);
#endif
}
#endif

void TransformSingleLitModelVertices(BuiltInModel *model) {
    ModelProjectedVertex *output = (ModelProjectedVertex *)(g_graphicsWorkspaceFront);
    const float inverseScale = 1.0f / g_modelScale;
    Vector3 light;
    light.x = ModelFloatFromBits(g_lightRecords[0][0x80 / 4]) * inverseScale;
    light.y = ModelFloatFromBits(g_lightRecords[0][0x84 / 4]) * inverseScale;
    light.z = ModelFloatFromBits(g_lightRecords[0][0x88 / 4]) * inverseScale;
#if SHENMUE_IS_DEMO
    {
const bool specular = (model->flags & 4U) != 0;
    g_modelSpecularEnabled = specular ? 1U : 0U;
    {
Vector3 halfVector;
    ModelVertexLight *secondary = (ModelVertexLight *)(g_graphicsWorkspaceBack);
    if (specular) {
    float inverseLength;

        {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = g_modelLocalViewDirection.x * inverseScale + light.x;
    initialValue0.y = g_modelLocalViewDirection.y * inverseScale + light.y;
    initialValue0.z = g_modelLocalViewDirection.z * inverseScale + light.z;
    halfVector = initialValue0;
}
        inverseLength = ModelDotProduct(&halfVector, &halfVector);
        inverseLength = fsrra(inverseLength);
        halfVector.x *= inverseLength;
        halfVector.y *= inverseLength;
        halfVector.z *= inverseLength;
    }
#endif
    {
        const BuiltInModelVertex *vertices = model->vertices;
        uint32_t remaining = (uint32_t)(model->vertexCount);
        do {
            BuiltInModelVertex vertex;
            vertex = *vertices++;
            {
                Vector4 point;
                TransformPosition(&vertex.position, &point);
                {
                    float intensity = ModelDotProduct(&vertex.normal, &light);
                    const float inverseDepth = 1.0f / point.w;
                    if (intensity < 0.0f)
                        intensity = 0.0f;
                    output->luminance = intensity + g_ambientLight.x;
#if SHENMUE_IS_DEMO
                    if (specular) {
                        secondary->specularDot = ModelDotProduct(&vertex.normal, &halfVector);
                        ++secondary;
                    }
#endif
                    output->inverseDepth = inverseDepth;
                    output->y = point.y * inverseDepth;
                    output->x = point.x * inverseDepth;
                    ++output;
                }
            }
        } while (--remaining);
        g_graphicsWorkspaceFrontSaved = (SHEN_BYTE *)(output);
#if SHENMUE_IS_DEMO
        if (specular)
            g_graphicsWorkspaceBackSaved = (SHEN_BYTE *)(secondary);
#endif
    }

#if SHENMUE_IS_DEMO
}
#endif

#if SHENMUE_IS_DEMO
}
#endif
}

void TransformLitModel(void *data) {
    BuiltInModel *const model = (BuiltInModel *)(data);
    Matrix4x4_Push(0);
    PrepareModelProjection();
#if SHENMUE_IS_S1
    ((void (*)(BuiltInModel *))(g_modelPacketState.vertexConverter))(model);
#else
    if (g_modelLightingMode == Single)
        TransformSingleLitModelVertices(model);
    else
        TransformMultipleLitModelVertices(model);
#endif
    g_graphicsWorkspaceFront = g_graphicsWorkspaceFrontSaved;
    g_graphicsWorkspaceBack = g_graphicsWorkspaceBackSaved;
    MODEL_POP(1);
}

#endif
