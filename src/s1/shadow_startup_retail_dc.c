#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/shadow_volume_dc.h"
#include "s1/lighting_dc.h"
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include <stdio.h>
#include <string.h>

#define SHADOW_COLD_ASSET(name) name

int32_t g_moveShadowFileCount = 0;
SHEN_ARRAY(MoveShadowFileEntry, 8, g_moveShadowFiles) = SHEN_ZERO;
ShadowCaster *g_shadowCasters = nullptr;
ShadowCaster *g_armShadowCasters = nullptr;
MoveShadowSettings g_moveShadow = SHEN_ZERO;
float g_shadowBlackness = 0.0f;
int32_t g_shadowFlag = 0;

static ShadowCaster *RelocateMoveShadowFile(MoveShadowFile *file) {
    if (!file->relocated) {
        file->root += ((uintptr_t)(file));
        RelocateShadowCasters(((ShadowCaster *)(file->root)), ((SHEN_BYTE *)(file)));
        file->relocated = 1;
    }
    return ((ShadowCaster *)(file->root));
}

static ShadowCaster *LoadShadowCasters(const char *name) {
    MoveShadowFile *file;
    int32_t count;
    int32_t slot;
    char directory[16];
    char filename[16];
    file = nullptr;
    sprintf(directory, "/model/object/");
    sprintf(filename, "%s.MVS", name);
    if (g_moveShadowFileCount > 8)
        count = 8;
    else
        count = g_moveShadowFileCount;
    slot = 0;
    for (; slot < count; ++slot) {
        if (!strcmp(g_moveShadowFiles[slot].name, filename))
            file = g_moveShadowFiles[slot].file;
    }
    if (!file) {
        char first;
        char second;
        shen_name token;
        int32_t tens;
#if MATCHING
        (void)&first;
        (void)&second;
#endif
        tens = g_moveShadowFileCount / 10;
        first = ((char)(tens + '0'));
        second = ((char)(g_moveShadowFileCount - tens * 10 + '0'));
        token = ((shen_name)(0x564dU | (((uint32_t)((uint8_t)(second))) << 24) | (((uint32_t)((uint8_t)(first))) << 16)));
        if (!strcmp(name, "SYD_MUNE"))
            file = ((MoveShadowFile *)(AllocateColdStorageAsset(SHADOW_COLD_ASSET(MoveShadow), 0, token)));
        else
            file = ((MoveShadowFile *)(ReadFile(directory, filename, ((int32_t)(SHEN_NAME_VALUE(token))))));
        HLib_KeepMemBlockOnReset(file);
        if (slot < 8) {
            g_moveShadowFiles[slot].file = file;
            strcpy(g_moveShadowFiles[slot].name, filename);
        }
        ++g_moveShadowFileCount;
    }
    return RelocateMoveShadowFile(file);
}

void SetupMoveShadow() {
    void *scratch;
    g_moveShadowFileCount = 0;
    g_shadowCasters = LoadShadowCasters("SYD_MUNE");
    g_armShadowCasters = nullptr;
    scratch = HLib_AllocHeapMemBlock(kShadowWorkspaceBytes, SHEN_NAME_VALUE(TASK_MVSW));
    g_moveShadow.flags = 0;
    g_moveShadow.vertexCapacity = 1000;
    g_moveShadow.edgeCapacity = 1000;
    g_moveShadow.faceCapacity = 1000;
    lightSetShadowBlackness(0.5f);
    g_shadowFlag = 0;
    SetupShadowVB(scratch, &g_moveShadow);
}

#endif
