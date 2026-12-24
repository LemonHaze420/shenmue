#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scrl_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/map_info_dc.h"
#include "s1/task/ctrl_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

extern SHEN_ARRAY(int32_t, 3, g_skySpriteLoaded);
extern SHEN_ARRAY(TaskData *, 3, g_skySpriteData);
extern int32_t g_skyMode;
extern int32_t g_spriteVerticalOffset;
extern int32_t g_spriteHorizontalOffset;
extern int32_t g_sentSkyNumber;

int32_t SCRL_ReadEntryOverride(const void *chunk) {
    const int32_t *entry;
    if (!chunk)
        return 0;
    g_sentSkyNumber = -1;
    entry = ((const int32_t *)(chunk)) + 2;
    for (;;) {
        if (*entry == ((int32_t)(g_entryPoint))) {
            ++entry;
            while (*entry != -1) {
            }
            ++entry;
            g_sentSkyNumber = *entry;
            return 1;
        }
        if (*entry == -1)
            break;
        ++entry;
        if (*entry == -1) {
            ++entry;
            while (*entry != -1)
                ++entry;
            ++entry;
        }
    }
    return 0;
}

#pragma inline(SCRL_ResetPacket)

void SCRL_SetVerticalOffset(int16_t offset) {
    g_spriteVerticalOffset = offset;
}

int32_t SCRL_GetVerticalOffset() {
    return g_spriteVerticalOffset;
}

void SCRL_SetHorizontalOffset(int16_t offset) {
    g_spriteHorizontalOffset = offset;
}

int32_t SCRL_GetHorizontalOffset() {
    return g_spriteHorizontalOffset;
}

void LoadSCR(void *data, const char *name, int32_t slot) {
    if (slot < 3) {
        char path[24];
        char file[24];
        if (g_skySpriteLoaded[slot] == 1)
            HLib_FreeTaskDataDefault(g_skySpriteData[slot]);

        strcpy(path, "sprite");
        strcpy(file, name);
        g_skySpriteData[slot] = ((TaskData *)(data));
        g_skySpriteLoaded[slot] = 1;
        SCRL_CopySpriteSlotNames(path, file, slot);
    }
}

void LoadSCRL(void *data, const char *name) {
    char path[24];
    char file[24];
    if (g_skyMode)
        RefreshAndFreeCurrentSkyScroll();

    strcpy(path, kSkySpriteDirectory);
    strcpy(file, name);
    SCRL_CopyCurrentTextureNames(path, file);
    LoadSpriteTexture(data, 0);
}

extern char g_scrollRequestPath[24];
extern char g_scrollRequestFile[24];
extern int32_t g_scrollRequestFadeFrames;
extern int32_t g_scrollFlag;
extern void *g_scrollCurrentInfo;
extern int32_t g_bShouldFreeActiveScroll;

void SCRL_ResetPendingRead() {
    int32_t index;
    for (index = 0; index < 24; index++) {
        g_scrollRequestPath[index] = 0;
        g_scrollRequestFile[index] = 0;
    }
    g_scrollRequestFadeFrames = 0;
    g_scrollFlag = 0;
    g_scrollCurrentInfo = nullptr;
    g_bShouldFreeActiveScroll = 1;
}

#endif
