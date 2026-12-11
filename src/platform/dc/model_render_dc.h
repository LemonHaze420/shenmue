#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_MODEL_RENDER_HPP)
#define SHENMUE_PLATFORM_DC_MODEL_RENDER_HPP
#include "shenmue_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_types_dc.h"

struct ModelProjectedVertex {
    float x;
    float y;
    float inverseDepth;
    float luminance;
};
#if SHENMUE_IS_DEMO
struct ModelVertexLight {
    float retained00;
    float specularDot;
};
#endif

struct ModelLocalLight {
    uint32_t type;
    float luminance;
    Vector3 colour;
    Vector3 position;
    Vector3 direction;
    float rangeSquared;
    float coneCosine;
    float retained34;
    float coneScale;
    float falloffPower;
};
struct ModelColouredProjectedVertex {
    float x;
    float y;
    float inverseDepth;
    uint32_t colour;
};

#if SHENMUE_IS_DEMO

#endif




extern Matrix4x4 g_modelScreenTransform;
extern Vector3 g_modelLocalViewDirection;
extern ModelLocalLight g_modelLocalLights[kLightCount];
extern ModelLocalLight *g_modelSelectedLights[kLightCount + 1];
ModelLocalLight *const *SelectModelLights(const BuiltInModel *model, uint32_t mask);
uint32_t SelectModelLightMask(const BuiltInModel *model, uint32_t mask);
extern uint32_t g_modelSpecularEnabled;
#if SHENMUE_IS_DEMO
uint32_t *InitializeModelVertexColours(BuiltInModel *model, uint32_t *colours);
uint32_t *AddModelVertexColours(BuiltInModel *model, uint32_t *colours);
#endif

#if SHENMUE_IS_S1
SHEN_INLINE constexpr float kModelReflectedLightInputScale = 4.3f;
SHEN_INLINE constexpr float kModelReflectedLightOutputScale = 0.23255813f;
#endif

extern const uint32_t *g_modelVertexColours;
extern uint32_t g_modelAlphaEnabled;
extern float g_modelAlpha;
extern int32_t g_modelAlphaByte;
#if SHENMUE_IS_S1
#define g_modelPretransformed g_modelPacketState.pretransformed
#else
extern uint32_t g_modelPretransformed;
#endif
void PrepareSingleModelLight();
void PrepareMultipleModelLights();
void PrepareModelProjection();
void TransformSingleLitModelVertices(BuiltInModel *model);
void TransformPrecolouredModelVertices(BuiltInModel *model);
void TransformMultipleLitModelVertices(BuiltInModel *model);
void PrepareSingleEnvironmentMapVertices(const BuiltInModel *model);
void PrepareMultipleEnvironmentMapVertices(const BuiltInModel *model);
void ExecuteModelPackets(const BuiltInModel *model);

#endif

#endif
