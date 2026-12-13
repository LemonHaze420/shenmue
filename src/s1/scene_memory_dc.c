#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/scene_memory_dc.h"
#include "s1/hlib_dc.h"

void *g_pSTCH = nullptr;
uint32_t g_TotalSceneFileReadBytes = 0;

#if SHENMUE_IS_S1
void ResetSceneTransientMemory() {
    g_TotalSceneFileReadBytes = 0;
}
#endif

void InitializeSceneTransientMemory() {
    g_pSTCH = HLib_AllocHeapMemBlock(0x4000, SHEN_NAME4('S', 'T', 'C', 'H'));
    g_TotalSceneFileReadBytes = 0;
}

void *AllocateSceneTransient(size_t size) {
    SHEN_BYTE *marker;
    if (!size)
        return nullptr;
    size = (size + 7U) & ~3U;
    marker = ((SHEN_BYTE *)(g_pSTCH)) + g_TotalSceneFileReadBytes;
    g_TotalSceneFileReadBytes += size;
    *((shen_name *)(marker)) = ((shen_name)(SHEN_NAME4('U', 'S', 'S', 'H')));
    return marker + sizeof(shen_name);
}

void ReleaseSceneTransient(void *data) {
    if (data) {
        data = ((SHEN_BYTE *)(data)) - sizeof(shen_name);
        g_TotalSceneFileReadBytes = ((SHEN_BYTE *)(data)) - ((SHEN_BYTE *)(g_pSTCH));
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCENE_NoOp_0() {
}
#endif

#endif
