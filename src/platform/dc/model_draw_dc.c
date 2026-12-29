#include "platform/dc/model_render_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include "platform/dc/matrix_dc.h"
#include "s1/legacy_renderer_dc.h"
#if SHENMUE_IS_S1
#include "platform/dc/model_packets_dc.h"
#endif
#include <string.h>

#include "platform/dc/model_float_bits_dc.h"

uint32_t g_modelAlphaEnabled = 0;
float g_modelAlpha = 0.0f;
int32_t g_modelAlphaByte = 0;
#if SHENMUE_IS_S1
#else
uint32_t g_modelPretransformed = 0;
#endif

static void PrepareModelLight() {
#if SHENMUE_IS_S1
    g_modelPacketState.lightPreparation();
#else
    if (g_modelLightingMode == Single)
        PrepareSingleModelLight();
    else
        PrepareMultipleModelLights();
#endif
}

static void TransformModelVertices(BuiltInModel *model) {
#if SHENMUE_IS_S1
    ((void (*)(BuiltInModel *))(g_modelPacketState.vertexConverter))(model);
#else
    if (g_modelLightingMode == Single)
        TransformSingleLitModelVertices(model);
    else
        TransformMultipleLitModelVertices(model);
#endif
}

static void PrepareEnvironmentMapVertices(const BuiltInModel *model, size_t stride) {
    SHEN_BYTE *output = g_graphicsWorkspaceBack;
    const float scale = 0.5f / g_modelScale;
    {
        int32_t index;
        for (index = 0; index < model->vertexCount; ++index) {
            Vector3 normal;
            normal = model->vertices[index].normal;
            TransformCurrentVector(&normal, &normal);
            {
                const float u = (normal.x + g_modelScale) * scale;
                const float v = (normal.y + g_modelScale) * scale;
                *(uint32_t *)(output) = (ModelFloatToBits(u) & 0xffff0000U) | (ModelFloatToBits(v) >> 16);
                output += stride;
            }
        }
    }
}

static void ApplyModelReflectedLight(const BuiltInModel *model) {
    const float intensity = g_reflectedLightIntensity / g_modelScale;
    Vector3 direction;
    direction.x = g_reflectorViewDirection.x * intensity;
    direction.y = g_reflectorViewDirection.y * intensity;
    direction.z = g_reflectorViewDirection.z * intensity;
    {
        float *output = (float *)(g_graphicsWorkspaceFront + 12);
        {
            int32_t index;
            for (index = 0; index < model->vertexCount; ++index) {
                Vector3 normal;
                normal = model->vertices[index].normal;
                {
                    Vector3 light;
                    light = direction;
                    {
                        float amount = njInnerProduct(&normal, &light);
#if SHENMUE_IS_S1
                        amount *= kModelReflectedLightInputScale;
                        {
                            float scaled;
                            scaled = amount;
                            amount *= amount;
                            amount *= scaled;
                            amount *= kModelReflectedLightOutputScale;
                            amount = ModelFloatFromBits(ModelFloatToBits(amount) & 0x7fffffffU);
                        }
#endif
                            if (0.0f > amount)
                                amount = 0.0f;
                            *output += amount;
                            output += 4;
                    }
                }
            }
        }
    }
}

static void DrawModel(BuiltInModel *model) {
#if SHENMUE_IS_S1
    g_modelPacketState.opaqueCursor = (g_sdkVertexBufferPointers[0] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.transparentCursor = (g_sdkVertexBufferPointers[2] & 0x03ffffffU) | 0xe0000000U;
    g_modelPacketState.punchThroughCursor = (g_sdkVertexBufferPointers[4] & 0x03ffffffU) | 0xe0000000U;
#endif
    {
        Vector4 centre;
        TransformPosition(&model->centre, &centre);
        {
            float radius;
            bool visible;
            uint32_t index;
            radius = model->radius * g_modelScale;
            if (0.0f > -centre.z + radius || -centre.z - radius > g_tempFarClip)
                return;
            Matrix4x4_Push(0);
            if (!(model->flags & 0x10U))
                PrepareModelLight();
            if (g_reflectedLightingEnabled && g_modelLightingMode == Single) {
                njTransposeMatrix(0);
                TransformCurrentVector(&g_reflectorWorldDirection, &g_reflectorViewDirection);
                njTransposeMatrix(0);
            }
            if (model->flags & 0x20U) {
                if (g_modelLightingMode == Single)
                    PrepareSingleEnvironmentMapVertices(model);
                else
                    PrepareMultipleEnvironmentMapVertices(model);
            }
            TransformPosition(&model->centre, &centre);
            radius = model->radius * g_modelScale;
            visible = true;
            for (index = 0; index < 4; ++index) {
                if (!(radius > InnerProduct4(&centre, &g_projectionFrustumPlanes[index]))) {
                    visible = false;
                    break;
                }
            }
            if (visible) {
                PrepareModelProjection();
                if ((int32_t)(g_modelPretransformed) <= 0)
                    TransformModelVertices(model);
                if (g_reflectedLightingEnabled && g_modelLightingMode == Single)
                    ApplyModelReflectedLight(model);
                ExecuteModelPackets(model);
            }
            MODEL_POP(1);
        }
    }
}

static void DrawLitModelCommon(BuiltInModel *model) {
    Matrix4x4_Push(0);
    PrepareModelLight();
    PrepareModelProjection();
    TransformModelVertices(model);
    MODEL_POP(1);
    g_modelPretransformed = 1;
    DrawModel(model);
    g_modelScale = 1.0f;
    g_graphicsWorkspaceFront = g_graphicsWorkspaceFrontSaved;
    g_graphicsWorkspaceBack = g_graphicsWorkspaceBackSaved;
    g_modelPretransformed = 0;
}

void PrepareSingleEnvironmentMapVertices(const BuiltInModel *model) { PrepareEnvironmentMapVertices(model, 8); }

void PrepareMultipleEnvironmentMapVertices(const BuiltInModel *model) { PrepareEnvironmentMapVertices(model, 4); }

void DrawBuiltInModel(void *model) {
    g_modelAlphaEnabled = 0;
    DrawModel((BuiltInModel *)(model));
    g_modelScale = 1.0f;
}

void DrawBuiltInModelWithContext(void *model, void *context) {
    g_modelVertexColours = (const uint32_t *)(context);
    DrawBuiltInModel(model);
}

void DrawBuiltInModelAlpha(void *model, float opacity) {
    g_modelAlphaEnabled = opacity == 1.0f ? 0U : 1U;
    g_modelAlpha = opacity;
    g_modelAlphaByte = (int32_t)(opacity * 255.0f);
    DrawModel((BuiltInModel *)(model));
    g_modelScale = 1.0f;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void DrawBuiltInModelAlphaWithContext(void *model, void *context, float opacity) {
    g_modelVertexColours = ((const uint32_t *)(context));
    DrawBuiltInModelAlpha(model, opacity);
}
#endif

void DrawLitModel(void *model) {
    g_modelAlphaEnabled = 0;
    DrawLitModelCommon((BuiltInModel *)(model));
}

void DrawLitModelAlpha(void *model, float opacity) {
    g_modelAlphaEnabled = 1;
    g_modelAlpha = opacity;
    g_modelAlphaByte = (int32_t)(opacity * 255.0f);
    DrawLitModelCommon((BuiltInModel *)(model));
}

#endif
