#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "s1/task/cdtt_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/frontend_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include <string.h>

SHEN_BYTE *g_cdttMapChunk = nullptr;
int32_t g_cdttLoadNumCount = 0;
int16_t g_cdttAlpha = 0;
int16_t g_cdttHeaderHeight = 0;
int16_t g_cdttSpecialDateHeight = 0;
uint8_t g_cdttExplicitLoadScreen = 0;
int8_t g_cdttYearTens = 0;
int8_t g_cdttYearOnes = 0;
int8_t g_cdttMonthTens = 0;
int8_t g_cdttMonthOnes = 0;
int8_t g_cdttDayTens = 0;
int8_t g_cdttDayOnes = 0;
int8_t g_cdttAmPm = 0;
int8_t g_cdttHourTens = 0;
int8_t g_cdttHourOnes = 0;
int8_t g_cdttMinuteTens = 0;
int8_t g_cdttMinuteOnes = 0;
int8_t g_cdttWeekday = 0;
uint8_t g_cdttIntroDateTimeSet = 0;

static const int8_t kScenarioFlagBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, -128};

void EndLoadingScreen() {
    int32_t active = 0;
    if (g_cdttLoadNumCount) {
        active = 1;
    } else {
        const int32_t mode = g_cdttMode;
        if (mode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt))
            active = 1;
        else if (mode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender))
            active = 1;
    }
    if (active) {
        Task **task = &g_cdttTask;
        TaskCallback release = ((TaskCallback)(CDTT_FreeCallback));
        if (!*task) {
            *task = HLib_EnqueueTaskWithoutParameter(g_cdttMapChunk ? ((TaskCallback)(CDTT_Callback)) : release, 4, 0);
            g_cdttAlpha = 255;
        } else {
            HLib_SetTaskMainCallback(*task, release);
        }
    }
}

void Script_cdttLoadScrUtils(ScenarioContext *unused, void *params) {
    switch (*((const int32_t *)(params))) {
    case 0:
        CDTT_Init(0, 0);
        break;
    case 1:
        EndLoadingScreen();
        break;
    case 2:
        CDTT_Init(1, *((const int32_t *)((const uint32_t *)(params) + 1)));
        break;
    }
}

bool GetFlag(int32_t rawFlag) {
    ScenarioFlagTables tables;
    int16_t flag;
    SCEN_GetFlagTablePointers(&tables);
    flag = ((int16_t)(rawFlag));
    if (flag < 0x2000)
        return (tables.globalFlagBits[flag >> 3] & kScenarioFlagBitMasks[flag & 7]) != 0;
    return false;
}

int32_t CDTT_RecordLeavingArea() {
    char area[5];
    union {
        uint32_t value;
        char bytes[4];
    } id;
    id.value = g_areaId;
    area[0] = id.bytes[0];
    area[1] = id.bytes[1];
    area[2] = id.bytes[2];
    area[3] = id.bytes[3];
    area[4] = 0;
    g_cdttPresentation = 0;
    if (!SIMM_CompareNames(area, "JOMO"))
        g_cdttPresentation = 1;
    else if (!SIMM_CompareNames(area, "JHD0"))
        g_cdttPresentation = 2;
    else if (!SIMM_CompareNames(area, "YDB1"))
        g_cdttPresentation = 3;
    return g_cdttPresentation;
}

void IncrementCurrentDateTime_Wrapper() {
    GameDateTime date;
    date.year = 0;
    date.month = 0;
    date.day = 0;
    date.hours = 0;
    date.minutes = 0;
    date.seconds = 0;
    IncrementCurrentDateTime(&(g_currentDateTime), &date);
    if (g_sceneId != 80) {
        uint32_t id;
        char area[5];
        const char *bytes = (const char *)&id;
        id = g_areaId;
        area[0] = bytes[0];
        area[1] = bytes[1];
        area[2] = bytes[2];
        area[3] = bytes[3];
        area[4] = 0;
        if (g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup) || g_cdttMode == ENUM_VALUE(CDTTMode, TitleOrIntroDateSetup)) {
            if (g_sceneId == 1 && !SIMM_CompareNames("OP00", area)) {
                date.year = 86;
                date.month = 11;
                date.day = 29;
                date.hours = 16;
                date.minutes = 0;
                date.seconds = 0;
                SetNewDateTime(&(date));
                g_cdttIntroDateTimeSet = 1;
            } else if (g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup)) {
                date.year = 86;
                date.month = 12;
                date.day = 3;
                TIME_UpdateDateTime(&date, 0);
                date.hours = 8;
                date.minutes = 30;
                date.seconds = 0;
                TIME_UpdateDateTime(&date, 2);
            }
        }
    }
}

void RenderLoadingScreen() {
    CDTT_PrepareLoadScreen(0);
    g_cdttAlpha = 0;
    while (g_cdttAlpha <= 255) {
        CDTT_DrawLoadScreen(nullptr);
        SubmitFrame();
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
    }
}

void CDTT_PrepareLoadScreen(int32_t area) {
    char idName[4];
    int32_t found;
    int32_t specialDate;
    GameDateTime date;
    int8_t hours;
    const MapLoadingScreenEntry *entries;
    int32_t index;
    uint32_t luminance;
    IncrementCurrentDateTime_Wrapper();
    g_cdttTask = nullptr;
    g_cdttLoadNumCount = 0;
    g_cdttExplicitLoadScreen = 0;
    g_cdttMapChunk = MAPINFO_FindNativeChunk(&MAPINFO_LSCN, MAPCTRL_GetMapInfo());
    found = 0;
    specialDate = 0;
    if (((int8_t)(g_cdttMode)) >= 9)
        g_cdttMode = ENUM_VALUE(CDTTMode, None);
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt) || g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender))
        return;

    shenGetCurrentDateTime(&date);
    g_cdttYearTens = ((int8_t)(date.year)) / 10;
    g_cdttYearOnes = ((int8_t)(date.year)) % 10;
    g_cdttMonthTens = ((int8_t)(date.month)) / 10;
    g_cdttMonthOnes = ((int8_t)(date.month)) % 10;
    g_cdttDayTens = ((int8_t)(date.day)) / 10;
    g_cdttDayOnes = ((int8_t)(date.day)) % 10;
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SpecialDate)) {
        if (((int8_t)(date.month)) == 1 && ((int8_t)(date.day)) == 1)
            specialDate = 1;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 24)
            specialDate = 2;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 25)
            specialDate = 3;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 31)
            specialDate = 4;
    }
    hours = ((int8_t)(date.hours));
    if (hours < 12) {
        g_cdttAmPm = 18;
    } else {
        g_cdttAmPm = 17;
        if (hours != 12)
            hours -= 12;
    }
    g_cdttHourTens = hours / 10;
    g_cdttHourOnes = hours % 10;
    g_cdttMinuteTens = ((int8_t)(date.minutes)) / 10;
    g_cdttMinuteOnes = ((int8_t)(date.minutes)) % 10;
    g_cdttWeekday = ((int8_t)(date.dayOfWeek));
    {
    char areaName[5];
    *((int32_t *)(idName)) = area ? area : ((int32_t)(g_areaId));
    areaName[0] = idName[0];
    areaName[1] = idName[1];
    areaName[2] = idName[2];
    areaName[3] = idName[3];
    areaName[4] = 0;

    if (g_sceneId != 0 && g_cdttMode != ENUM_VALUE(CDTTMode, SpecialDate)) {
        entries = g_sceneId == 80 ? kDebugMapIdList : kMapIdList;
        index = 0;
        for (;;) {
            if (!SIMM_CompareNames("9999", entries[index].area))
                break;
            if (!SIMM_CompareNames(areaName, entries[index].area)) {
                found = 1;
                break;
            }
            ++index;
        }
    }
    if (g_cdttIntroDateTimeSet) {
        found = 1;
        index = 84;
    }
    g_cdttIntroDateTimeSet = 0;
    luminance = SCRL_GetLuminanceEnabled();
    SCRL_SetLuminanceEnabled(0);
    if (!SIMM_CompareNames("JOMO", areaName)) {
        if (g_entryPoint == 3 || g_entryPoint == 4) {
            if (g_cdttMode == ENUM_VALUE(CDTTMode, TitleOrIntroDateSetup) || g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup) || g_cdttPresentation)
                index = 77;
            else
                index = 54;
        } else if (g_entryPoint == 1) {
            index = 77;
        }
    }
    g_cdttPresentation = 0;
    if (!SIMM_CompareNames("JD00", areaName) && g_entryPoint == 20)
        index = 70;
    if (found) {
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", entries[index].filename, TASK_LDAR);
        LoadSpriteTextureList(data, &g_cdttHeaderSurface);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
        g_cdttHeaderHeight = entries[index].height;
    }
    if (specialDate) {
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", kCdttSpecialDateArchives[specialDate - 1], TASK_LDGJ);
        LoadSpriteTextureList(data, &g_cdttSpecialDateSurface);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
        g_cdttSpecialDateHeight = 512;
    }
    {
    void *const data = LoadGzippedSpriteIntoHeapMem("sprite", "LOADNUM.GZ", TASK_LDTD);
    g_cdttLoadNumCount = LoadSpriteTextureList(data, (&g_cdttLoadNumSurfaces[0]));
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    SCRL_SetLuminanceEnabled(luminance);
}
}
}

typedef void (*CdttAspectFn)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t, int32_t);

void CDTT_DrawLoadScreen(void *unused) {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    strip.corner0 = (((uint32_t)(g_cdttAlpha)) << 24) | 0x00ffffff;
    (&strip)->flags |= 0x400;
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender) || g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt)) {
        if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt))
            strip.corner0 = ((uint32_t)(g_cdttAlpha)) << 24;
        ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 240, 640, 480);
        DrawOriginalStrip(&strip, 11.0f);
    } else if (g_cdttMode == ENUM_VALUE(CDTTMode, LoadingIndicator)) {
        DrawLoadingGraphics(((uint32_t)(g_cdttAlpha)) << 24);
    } else {
        if (g_cdttHeaderSurface != -1) {
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 160, g_cdttHeaderHeight, g_cdttHeaderHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttHeaderSurface, 6.0f);
        }
        if (g_cdttSpecialDateSurface != -1) {
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 160, g_cdttSpecialDateHeight, g_cdttSpecialDateHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSpecialDateSurface, 6.0f);
        }
        if (g_sceneId != 80) {
            uint8_t monthTexture;
            int16_t timeX;
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 144, 344, 128, 128);
            monthTexture = g_cdttMonthTens ? kCdttMonthTextures[g_cdttMonthOnes] : kCdttMonthTextures[g_cdttMonthOnes + 2];
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[monthTexture], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 202, 352, 16, 16);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[14], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 230, 344, 32, 32);
            if (g_cdttDayTens)
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttDayTens], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 258, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttDayOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 288, 352, 16, 16);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[12], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 316, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[1], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 344, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[9], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 372, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttYearTens], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 400, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttYearOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 476, 344, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[28], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 476, 344, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[kCdttWeekdayTextures[g_cdttWeekday]], 9.0f);
            timeX = g_cdttHourTens ? 232 : 220;
            if (g_cdttHourTens) {
                ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX, 296, 32, 32);
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttHourTens], 8.0f);
            }
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + 32, 296, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttHourOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + 58, 296, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[11], 7.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + 84, 296, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttMinuteTens], 8.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + 112, 296, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttMinuteOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + 160, 300, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttAmPm], 7.0f);
            if (g_cdttMode != ENUM_VALUE(CDTTMode, SpecialDate) && !g_cdttExplicitLoadScreen)
                DrawLoadingGraphics(((uint32_t)(g_cdttAlpha)) << 24);
        }
    }
}

void CDTT_Init(int32_t mode, int32_t area) {
    if (!g_cdttTask) {
        CDTT_PrepareLoadScreen(area);
        g_cdttTask = HLib_EnqueueTaskWithoutParameter(CDTT_Callback, 4, 0);
        g_cdttExplicitLoadScreen = 1;
    }
}

void CDTT_Callback(TaskData *unused) {
    if (!(g_pauseActiveState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED))) {
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
        if (g_cdttAlpha > 255)
            g_cdttAlpha = 255;
    }
    SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
}

void CDTT_FreeCallback(TaskData *unused) {
    int32_t index;
    if (!(g_pauseActiveState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED)))
        g_cdttAlpha = ((int16_t)(g_cdttAlpha - 8));
    if (g_cdttAlpha >= 0) {
        SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
        return;
    }
    if (g_cdttHeaderSurface != -1)
        ReleaseSpriteTexture(g_cdttHeaderSurface);
    g_cdttHeaderSurface = -1;
    if (g_cdttSpecialDateSurface != -1)
        ReleaseSpriteTexture(g_cdttSpecialDateSurface);
    g_cdttSpecialDateSurface = -1;
    for (index = 0; index < g_cdttLoadNumCount; ++index) {
        if (g_cdttLoadNumSurfaces[index] != -1)
            ReleaseSpriteTexture(g_cdttLoadNumSurfaces[index]);
        g_cdttLoadNumSurfaces[index] = -1;
    }
    g_cdttLoadNumCount = 0;
    g_cdttMode = ENUM_VALUE(CDTTMode, None);
    HLib_DestroyTask(g_cdttTask);
    g_cdttTask = nullptr;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kCdttWeekdayTextures[7] = {24, 21, 26, 27, 25, 16, 23};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const uint8_t kCdttMonthTextures[7] = {23, 22, 13, 19, 15, 20, 10};
#endif
