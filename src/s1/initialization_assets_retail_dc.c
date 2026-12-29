#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"

int32_t g_loadingSprite = -1;

void CreateDDSorPVR(const void *file);
void EFFE_CreateHamonTexture(const void *file);
extern int32_t g_commonIconTextures[15];
extern int32_t g_commonIconSpriteCount;

void COMICONSPRLoad(PackSlot *pack);

void LoadLoadingSprite(PackSlot *pack);

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/loading_sprite_dc.inc"
#endif

void COMICONSPRLoad(PackSlot *pack) {
    const uint32_t bytes = PACK_FindFileSize(pack, "COMICON.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    void *const data = LoadFileIntoHeapMem(pack, "COMICON.SPR", SHEN_NAME_VALUE(PACK_FILE_BIN));
    SetSpriteTextureBank(2);
    g_commonIconSpriteCount = LoadSpriteTextureListSized(data, bytes, g_commonIconTextures);
}

#endif
