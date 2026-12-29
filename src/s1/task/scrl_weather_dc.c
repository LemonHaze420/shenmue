#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scrl_dc.h"

#include "s1/task/pack_base_dc.h"

#if SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "platform/dc/ninja_dc.h"
#include <cri_adxf.h>
#else
#include <sg_xpt.h>
#include "platform/dc/ninja_dc.h"
#endif
#include <string.h>

bool SCRL_LoadSprite(const char *path, const char *filename, int32_t fadeFrames) {
#if SHENMUE_IS_S1
    KMUINT32 total;
    KMUINT32 largest;
    ADXF file;
#endif
    if (g_scrollFlag == 1 || PACK_HasValidPack())
        return false;
#if SHENMUE_IS_S1
    if (g_scrollCurrentInfo) {
        ADXF const file = ((ADXF)(g_scrollCurrentInfo));
        if (file->stm)
            ADXF_Stop(file);
        ADXF_Close(file);
    }
    kmGetFreeTextureMem(&total, &largest);
    if (largest < 0x28000U)
        return false;
    ReselectDiscDirectory("/");
    ReselectDiscDirectory(path);
    file = ADXF_Open(((char *)(filename)), 0);
    g_scrollCurrentInfo = file;
    if (!file)
        return false;
    strcpy(g_scrollRequestPath, path);
    strcpy(g_scrollRequestFile, filename);
    g_scrollRequestFadeFrames = fadeFrames;
    g_scrollFlag = 1;
    ADXF_ReadNw32(file, ADXF_GetFsizeSct(file), g_BGDT);
#else
    {
KMUINT32 textureTotal;
    KMUINT32 textureLargest;
    kmGetFreeTextureMem(&textureTotal, &textureLargest);
    if (textureLargest < 0x28000U)
        return false;
    {
uint32_t total;
    uint32_t largest;
    uint32_t fragmented;
    HLib_GetHeapStats(&total, &largest, &fragmented);
    if (largest < 0x280acU)
        return false;
    strcpy(g_scrollRequestPath, path);
    strcpy(g_scrollRequestFile, filename);
    g_scrollRequestFadeFrames = fadeFrames;
    g_scrollFlag = 1;
    g_scrollCurrentInfo = PACK_QueueFile(path, filename, 0);
#endif
    return true;

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#if SHENMUE_IS_S1

void SCRL_PollBackgroundRead() {
    ADXF const file = ((ADXF)(g_scrollCurrentInfo));
    if (g_scrollFlag == 1 && ADXF_GetStat(file) == ADXF_STAT_READEND && g_bShouldFreeActiveScroll) {
        if (file->stm)
            ADXF_Stop(file);
        ADXF_Close(file);
        if (g_bShouldFreeActiveScroll) {
            char filename[16];
            if (g_skySpriteLoaded[2] == 1)
                HLib_FreeTaskDataDefault(g_skySpriteData[2]);
            g_skySpriteData[2] = ((TaskData *)(g_BGDT));
            g_skySpriteLoaded[2] = 1;

            SCRL_CopySpriteSlotNames(kSkySpriteDirectory, filename, 2);
            g_bShouldFreeActiveScroll = 0;
            ControlSkyTextureFlags(2, g_scrollRequestFadeFrames, 0);
        }
    }
}

void Weather_SetCloudEnabled(int32_t enabled);

void SetShouldLoadWeatherSprites(int32_t shouldLoad) {
    Weather_SetCloudEnabled(shouldLoad);
    if (!shouldLoad) {
        ADXF file;
        if (g_skyScroll.mode)
            RefreshAndFreeCurrentSkyScroll();
        file = ((ADXF)(g_scrollCurrentInfo));
        if (g_scrollFlag == 1 && file && ADXF_GetStat(file) != ADXF_STAT_READEND) {
            if (file->stm)
                ADXF_Stop(file);
            ADXF_Close(file);
            SCRL_ResetPendingRead();
        }
    }
}

#endif

#endif
