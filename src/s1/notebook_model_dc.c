#include "shenmue_dc.h"
#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_types_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

#if SHENMUE_IS_S1 && !SHENMUE_DC_HOST
struct NotebookTextures g_notebookTextures = SHEN_ZERO;
#else
NotebookTextureBinding g_notebookMemoTextures[kNotebookTextureCapacity] = SHEN_ZERO;
NotebookTextureBinding g_notebookModelTextures[kNotebookTextureCapacity] = SHEN_ZERO;
NotebookTextureBinding g_notebookModelTextureCopies[kNotebookTextureCapacity] = SHEN_ZERO;
int32_t g_notebookStripTextures[32] = SHEN_ZERO;
void *g_notebookTextureFile = nullptr;
int32_t g_notebookTextureCount = 0;
#endif
int32_t g_notebookMemoSurfaceIds[4] = SHEN_ZERO;
PakChunkHeader *g_notebookMemoChunks[4] = SHEN_ZERO;
int32_t g_notebookSavedMotionVisible = 0;
int32_t g_notebookSavedShadowVisible = 0;

#if defined(SHENMUE_S1_SHC) && (SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_JP))
void PurgeTexturePayload(uint32_t *payload);
void UploadSurfaceTexture(int32_t texture, uint16_t *pixels);

SHEN_BYTE *Notebook_GetTextRow(PakChunkHeader *chunk, int16_t offset) {
    return (SHEN_BYTE *)chunk + 0x2c + offset * 4;
}

int32_t Notebook_ReloadTexture(int32_t surface, PakChunkHeader *chunk) {
    PurgeTexturePayload((uint32_t *)chunk + 4);
    UploadSurfaceTexture(surface, (uint16_t *)((SHEN_BYTE *)chunk + 0x2c));
    return surface;
}
#endif

int32_t MEMO_LoadPageTextures(void *file, uint32_t size, int32_t *surfaces, NotebookTextureBinding *textures) {
    int32_t count;
    SHEN_BYTE *cursor = ((SHEN_BYTE *)(file));
    const SHEN_BYTE *const end = cursor + size;
    count = 0;
    for (; cursor < end; cursor += ((const uint32_t *)(cursor))[1]) {
        surfaces[count] = LoadTEXN(cursor);
        textures[count].texture = ((const uint32_t *)(cursor + 8));
        textures[count].idLow = textures[count].texture[0];
        textures[count].idHigh = textures[count].texture[1];
        ++count;
    }
    return count;
}

#if !defined(SHENMUE_S1_SHC)
#include "s1/notebook_mesh_dc.inc"
#endif

#endif
