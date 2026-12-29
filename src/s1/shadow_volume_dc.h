#if !defined(__cplusplus) && !defined(SHENMUE_S1_SHADOW_VOLUME_HPP)
#define SHENMUE_S1_SHADOW_VOLUME_HPP
#include "common/math_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct MoveShadowSettings {
    uint32_t flags;
    int32_t vertexCapacity;
    int32_t edgeCapacity;
    int32_t faceCapacity;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    int32_t strength;
    float length;
    Vector3 lightDirection;
#endif
};

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)


enum { kShadowWorkspaceBytes = 97000 };
#define TASK_MVSW ((shen_name)(SHEN_NAME4('M', 'V', 'S', 'W')))
SHEN_INLINE constexpr shen_name MAPINFO_MVTR = SHEN_NAME4('M', 'V', 'T', 'R');
extern int32_t g_shadowVertexCapacity;
extern int32_t g_shadowEdgeCapacity;
extern int32_t g_shadowFaceCapacity;
extern float g_shadowRange;
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
struct ShadowPlane {
    Vector3 point;
    Vector3 normal;
};

extern int32_t g_projectedShadowsEnabled;
extern Matrix4x4 g_shadowProjectionScratch;
extern void *g_shadowMeshData;
void *GetShadowMeshData();
void ApplyPlanarShadowProjection(const ShadowPlane *plane, const Vector3 *offset);
void DrawProjectedCharacterShadow(void (*draw)(void *, float), const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, void *posedModel,
    void *shadowModel, Character *character, float groundHeight, float direction);
#if SHENMUE_IS_DEMO
void InitializeMapModifierVolumes();
void InitializeMapShadowRange(void *chunk);
void DrawProjectedBuiltInShadow(
    const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, BuiltInModel *model, Character *character, float groundHeight);
#else
uint32_t ComputeShadowFadeAndActiveLights(
    const Vector3 *position, float *fade, CharacterShadowState *state, Character *character, int32_t *count, int32_t *mode);
float RecalculateLightParams(
    float direction, const Vector3 *position, Vector3 *lightPoint, CharacterShadowState *state, int32_t slot, ShadowPlane plane, int32_t mode);
void BeginProjectedShadow(Vector3 position, Vector3 lightPoint, ShadowPlane plane);
void DrawProjectedCharacterShadowWithState(void (*draw)(void *, float), const Vector3 *position, const Vector3i *rotation, const Vector3 *scale,
    void *posedModel, void *shadowModel, Character *character, CharacterShadowState *state, float groundHeight, float direction);
void DrawProjectedBuiltInShadow(
    const Vector3 *position, const Vector3i *rotation, const Vector3 *scale, BuiltInModel *model, Character *character, float groundHeight, float direction);
#endif
#endif

struct ShadowVolume {
    int32_t vertices;
    int32_t edges;
    int32_t faces;
    int16_t vertexCount;
    int16_t edgeCount;
    int16_t faceCount;
};

struct ShadowCaster {
    int16_t nodeId;
    int16_t reserved02;
    int32_t child;
    int32_t sibling;
    int32_t sourceVertices;
    int32_t sourceNormals;
    ShadowVolume volume;
};

struct ShadowEdge {
    int16_t vertices[2];
};

struct ShadowFace {
    Vector3 normal;
    int16_t vertices[3];
    int16_t edges[3];
};

struct MoveShadowFile {
    uint32_t magic;
    int16_t reserved04;
    int16_t relocated;
    int32_t root;
};

struct ShadowVertex {
    Vector3 position;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    union {
        float value;
        uint32_t bits;
    } depth;
#else
    float inverseDepth;
#endif
#endif
};

struct MoveShadowFileEntry {
    MoveShadowFile *file;
    char name[16];
};

struct ShadowModifierVertex {
    uint32_t parameterControlWord;
    Vector3 positions[3];
};


















typedef void (*ShadowCapEmitter)(ShadowVertex *vertices, const int16_t *faceVertices, ShadowVertex *edgePoints, const int16_t *faceEdges);

enum { kShadowTriangleVertexCapacity = 2048 };
enum { kShadowVideoBufferVertexCapacity = 524288 };

extern MoveShadowSettings g_moveShadow;
extern int32_t g_moveShadowFileCount;
extern SHEN_ARRAY(MoveShadowFileEntry, 8, g_moveShadowFiles);
extern ShadowCaster *g_shadowCasters;
extern ShadowCaster *g_armShadowCasters;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define g_shadowLength (g_moveShadow.length)
#define g_shadowLightDirection (g_moveShadow.lightDirection)
#endif
extern ShadowVolume *g_shadowCasterList[2];
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
extern Vector3 g_shadowLightPosition;
extern Vector3 g_shadowDirection;
extern Vector3 g_shadowExtrusion;
extern ShadowVertex *g_shadowVertices;
extern ShadowVertex *g_shadowExtrudedVertices;
extern ShadowVertex *g_shadowNearPlaneVertices;
extern ShadowVertex *g_shadowEdgeNearPoints;
extern ShadowVertex *g_shadowEdgeFarPoints;
extern Vector3 *g_shadowFaceLightVectors;
extern uint8_t *g_shadowEdgeFlags;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern SHEN_ARRAY(uint32_t, 2, g_shadowVolumeStripContext);
extern SHEN_ARRAY(uint32_t, 2, g_shadowVolumeLastStripContext);
#endif
extern int32_t g_shadowVolumeHasVertices;
#endif
extern ShadowModifierVertex g_shadowModifierVertex;
extern Vector3 g_shadowTriangle[3];
extern SHEN_ARRAY(Vector3, kShadowTriangleVertexCapacity, g_shadowTriangleVertices);
extern int32_t g_shadowTriangleVertexCount;
extern int32_t g_shadowVideoBufferVertex;
extern uint32_t g_shadowVideoBufferFrame;
extern int32_t g_shadowVideoBuffer;
extern uint8_t g_shadowCapReversed;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
extern SHEN_ARRAY(ShadowCapEmitter, 8, g_shadowCapEmitters);
#else
extern const SHEN_ARRAY(ShadowCapEmitter, 8, g_shadowCapEmitters);
#endif
extern const SHEN_ARRAY(int8_t, 40, g_shadowMatrixIndices);

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void RelocateShadowCasters(ShadowCaster *caster, SHEN_BYTE *base);
#endif

void SetupMoveShadow();
void SetupShadowVB(void *scratch, const MoveShadowSettings *settings);
void UpdateStencilShadowVolumesForParts(const Vector3 *worldPosition, void *model, void *reserved, Character *lightOverride);
void EvaluateShadowSourcesForEntity(Character *character);
void DoShadowPass();

#endif
