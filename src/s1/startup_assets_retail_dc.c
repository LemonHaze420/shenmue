#include "shenmue_dc.h"
#include "s1/startup_assets_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_dc.h"
#include "s1/model_loader_dc.h"
#define COLD_STORAGE_ASSET_VALUE(name) name

SHEN_ARRAY(BaseMotionFile, 32, g_baseMotionFiles) = SHEN_ZERO;
BaseMotionFile *g_baseMotionFile = nullptr;
uint32_t g_registeredMotionFileBytes = 0;
int32_t g_basePoseMotionFrames = 20;
int32_t g_basePoseRootEndMarker = 0;
int32_t g_motionSoundCommandsEnabled = 1;
void *g_pFont = nullptr;
void *g_pSCST = nullptr;
void *g_LCDM[2] = SHEN_ZERO;
void *g_FMOT = nullptr;
void *g_YKBE = nullptr;
void *g_hndb = nullptr;
void *g_BGDT = nullptr;
void *g_shadowMeshData = nullptr;
int32_t g_actNumber = 0;

void ReadMOTI() {
    const uint32_t *header;
    {
        BaseMotionFile *file;
        for (file = &g_baseMotionFiles[0]; file != &g_baseMotionFiles[0] + sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0]); ++file) {
            (*file).handle = 0xffffffff;
            (*file).data = nullptr;
            (*file).firstAnimation = 0;
            (*file).endAnimation = 0;
            (*file).previous = nullptr;
            (*file).next = nullptr;
            (*file).dataSize = 0;
        }
    }
    g_baseMotionFile = (&g_baseMotionFiles[0]);
    g_baseMotionFile->handle = 0;
    g_baseMotionFile->previous = nullptr;
    g_baseMotionFile->next = nullptr;
    g_baseMotionFile->firstAnimation = 0;
    g_baseMotionFile->data = AllocateColdStorageAsset(COLD_STORAGE_ASSET_VALUE(Motion), 1, ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'I'))));
    HLib_KeepMemBlockOnReset(g_baseMotionFile->data);
    header = ((const uint32_t *)(g_baseMotionFile->data));
    g_baseMotionFile->endAnimation = ((uint16_t)(header[3]));
    g_baseMotionFile->dataSize = header[4];
    g_registeredMotionFileBytes = g_baseMotionFile->dataSize;
    MOTN_GetFrameCountFromAnimId(201);
}

void ReadDiscNumber() {
    void *const data = ReadFile("", "DISCNUM.BIN", SHEN_NAME4('D', 'I', 'S', 'C'));
    g_actNumber = *((const int32_t *)(data));
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

void AllocateScenarioTalkData() {
    g_pSCST = AllocateColdStorageAsset(COLD_STORAGE_ASSET_VALUE(ScenarioTalk), 0, ((shen_name)(SHEN_NAME4('S', 'C', 'S', 'T'))));
}

void AllocateLcdImageData() {
    void *const data = AllocateColdStorageAsset(COLD_STORAGE_ASSET_VALUE(LcdImage), 0, ((shen_name)(SHEN_NAME4('L', 'C', 'D', 'M'))));
    g_LCDM[1] = data;
}

void InitBGDT() {
    g_BGDT = HLib_AllocMemBlock(0x28800, SHEN_NAME4('B', 'G', 'D', 'T'));
    HLib_KeepMemBlockOnReset(g_BGDT);
}

void *LoadShadowMesh() {
    void *const data = AllocateColdStorageAsset(COLD_STORAGE_ASSET_VALUE(ShadowMesh), 0, ((shen_name)(SHEN_NAME4('S', 'H', 'D', 'S'))));
    HLib_KeepMemBlockOnReset(data);
    g_shadowMeshData = PAKF_CreateModelFromChunk(((PakChunkHeader *)(data)), nullptr);
    return data;
}

#endif
