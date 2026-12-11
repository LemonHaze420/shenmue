#if !defined(__cplusplus) && !defined(SHENMUE_S1_SCENE_MEMORY_HPP)
#define SHENMUE_S1_SCENE_MEMORY_HPP

#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern void *g_pSTCH;
extern uint32_t g_sceneDataMemoryFlags;
extern uint32_t g_originalStripShaderCapacity;
extern uint32_t g_originalStripBufferCapacity;
extern uint32_t g_originalStripIndexCapacity;
extern void *g_original_strip00_shader;
extern void *g_original_strip00_buffer;
extern int32_t g_original_strip00_Buffer;

struct OriginalStripPassRecord {
    int32_t texture;
    int32_t vertexCount;
    int32_t startVertex;
    float depth;
};

extern uint32_t g_originalStrip00VertexCursor;
extern uint32_t g_originalStrip03VertexCursor;
extern int32_t g_originalStripPassCount;

extern uint32_t *g_originalStripBlendBlock;
SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 4, kOriginalStripBlendPairs) = {8, 6, 8, 10};

void *AllocateSceneTransient(size_t size);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void InitializeSceneTransientMemory();
void ReleaseSceneTransient(void *data);
#endif

int32_t InitBuffer(uint32_t recordSize);
int32_t InitSceneDataMemory();
void FreeSceneDataMemory();

#endif
