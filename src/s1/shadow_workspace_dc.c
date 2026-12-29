#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/shadow_volume_dc.h"
#include "s1/lighting_dc.h"
#include "platform/dc/ninja_dc.h"

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
int32_t g_shadowVertexCapacity = 0;
int32_t g_shadowEdgeCapacity = 0;
int32_t g_shadowFaceCapacity = 0;
ShadowVertex *g_shadowVertices = nullptr;
ShadowVertex *g_shadowExtrudedVertices = nullptr;
ShadowVertex *g_shadowNearPlaneVertices = nullptr;
ShadowVertex *g_shadowEdgeNearPoints = nullptr;
ShadowVertex *g_shadowEdgeFarPoints = nullptr;
Vector3 *g_shadowFaceLightVectors = nullptr;
uint8_t *g_shadowEdgeFlags = nullptr;
SHEN_ARRAY(uint32_t, 2, g_shadowVolumeStripContext) = SHEN_ZERO;
SHEN_ARRAY(uint32_t, 2, g_shadowVolumeLastStripContext) = SHEN_ZERO;
#endif

void lightSetShadowBlackness(float blackness) {
    float inverse;
    if (blackness < 0.0f || blackness > 1.0f)
        return;
    g_shadowBlackness = blackness;
    inverse = 1.0f - blackness;
    g_shadowStrength = ((int32_t)(inverse * 255.0f));
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void InitializeShadowVolumeStripContexts(void);

void SetupShadowVB(void *scratch, const MoveShadowSettings *settings) {
    int32_t offset;
    int32_t vertexBytes;
    int32_t edgeBytes;
    int32_t faceBytes;
    g_shadowVertexCapacity = settings->vertexCapacity;
    g_shadowEdgeCapacity = settings->edgeCapacity;
    g_shadowFaceCapacity = settings->faceCapacity;
    offset = 0;
    faceBytes = settings->faceCapacity * 12;
    vertexBytes = settings->vertexCapacity * 16;
    edgeBytes = settings->edgeCapacity * 16;
    g_shadowVertices = ((ShadowVertex *)(scratch));
    offset += vertexBytes;
    g_shadowExtrudedVertices = ((ShadowVertex *)(((SHEN_BYTE *)(scratch)) + offset));
    offset += vertexBytes;
    g_shadowNearPlaneVertices = ((ShadowVertex *)(((SHEN_BYTE *)(scratch)) + offset));
    offset += vertexBytes;
    g_shadowEdgeNearPoints = ((ShadowVertex *)(((SHEN_BYTE *)(scratch)) + offset));
    offset += edgeBytes;
    g_shadowEdgeFarPoints = ((ShadowVertex *)(((SHEN_BYTE *)(scratch)) + offset));
    offset += edgeBytes;
    g_shadowFaceLightVectors = ((Vector3 *)(((SHEN_BYTE *)(scratch)) + offset));
    offset += faceBytes;
    g_shadowEdgeFlags = ((uint8_t *)(((SHEN_BYTE *)(scratch)) + offset));
    kmSetCheapShadowMode(settings->strength);
    InitializeShadowVolumeStripContexts();
}

#if SHENMUE_IS_DEMO
void SHADOW_NoOp_2(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SHADOW_NoOp_0(void) {
}
#endif

void InitializeShadowVolumeStripContexts(void) {
    g_shadowVolumeStripContext[0] = 0x81000000;
    g_shadowVolumeStripContext[1] = 0;
    g_shadowVolumeLastStripContext[0] = 0x81000040;
    g_shadowVolumeLastStripContext[1] = 0x20000000;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SHADOW_NoOp_1(void) {
}
#endif

void RelocateShadowCasters(ShadowCaster *caster, SHEN_BYTE *base) {
    for (;;) {
        const uintptr_t address = ((uintptr_t)(base));
        caster->sourceVertices += address;
        caster->sourceNormals += address;
        caster->volume.vertices += address;
        caster->volume.edges += address;
        caster->volume.faces += address;
        if (caster->child) {
            caster->child += address;
            RelocateShadowCasters(((ShadowCaster *)(caster->child)), base);
        }
        if (!caster->sibling)
            return;
        caster->sibling += address;
        caster = ((ShadowCaster *)(caster->sibling));
    }
}

#endif
