#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/cdtt_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/save_format_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#include "platform/dc/sdk_dc.h"

CDTTMode g_cdttMode = None;
Task *g_cdttTask = nullptr;
int32_t g_cdttSurfaces[kCdttSurfaceCount] = {0};
int32_t g_cdttHeaderSurface = 0;
int32_t g_cdttLoadNumCount = 0;
int16_t g_cdttAlpha = 0;
int16_t g_cdttHasHeader = 0;
int16_t g_cdttHeaderHeight = 0;
int8_t g_cdttPresentation = 0;
int8_t g_cdttDateDigits[6] = {0};
int8_t g_cdttAmPm = 0;
int8_t g_cdttTimeDigits[4] = {0};
int32_t g_cdttIntroDateTimeSet = 0;

void ReleaseSpriteTexture(int32_t surface);

void CDTT_SetMode(CDTTMode mode) {
    if (g_cdttMode != TitleOrIntroDateSetup)
        g_cdttMode = mode;
}

void IncrementCurrentDateTime_Wrapper() {
    if (g_sceneId != 80) {
        char area[5] = {0};
    area[0] = ((char)(g_areaId));
    area[1] = ((char)(g_areaId >> 8));
    area[2] = ((char)(g_areaId >> 16));
    area[3] = ((char)(g_areaId >> 24));
    area[4] = 0;
        if (g_sceneId == 1 && !SIMM_CompareNames("OP02", area)) {
            GameDateTime date;
            date.year = 86;
            date.month = 11;
            date.day = 29;
            date.hours = 8;
            date.minutes = 30;
            date.seconds = 0;
            SetNewDateTime(&(date));
            g_cdttIntroDateTimeSet = 1;
        } else if (g_cdttMode == GameplayDateSetup) {
            GameDateTime date;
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

void RenderLoadingScreen() {
    GameDateTime date;
    int8_t hours;
    MapLoadingScreenEntry *entries;
    int16_t index;
    uint32_t luminance;
    g_cdttTask = nullptr;
    g_cdttLoadNumCount = 0;
    if (((int8_t)(g_cdttMode)) >= 7)
        g_cdttMode = None;
    if (g_cdttMode == SkipLoadScreenRenderAlt || g_cdttMode == SkipLoadScreenRender)
        return;
    IncrementCurrentDateTime_Wrapper();

    shenGetCurrentDateTime(&date);
    g_cdttDateDigits[0] = ((int8_t)(date.year)) / 10;
    g_cdttDateDigits[1] = ((int8_t)(date.year)) % 10;
    g_cdttDateDigits[2] = ((int8_t)(date.month)) / 10;
    g_cdttDateDigits[3] = ((int8_t)(date.month)) % 10;
    g_cdttDateDigits[4] = ((int8_t)(date.day)) / 10;
    g_cdttDateDigits[5] = ((int8_t)(date.day)) % 10;
    hours = ((int8_t)(date.hours));
    if (hours < 12) {
        g_cdttAmPm = 12;
    } else {
        g_cdttAmPm = 11;
        if (hours != 12)
            hours = ((int8_t)(hours - 12));
    }
    g_cdttTimeDigits[0] = hours / 10;
    g_cdttTimeDigits[1] = hours % 10;
    g_cdttTimeDigits[2] = ((int8_t)(date.minutes)) / 10;
    g_cdttTimeDigits[3] = ((int8_t)(date.minutes)) % 10;
    g_cdttHasHeader = 0;
    g_cdttPresentation = 0;
    {
char area[5] = {0};
    area[0] = ((char)(g_areaId));
    area[1] = ((char)(g_areaId >> 8));
    area[2] = ((char)(g_areaId >> 16));
    area[3] = ((char)(g_areaId >> 24));
    area[4] = 0;

    if (g_sceneId) {
        entries = kMapIdList;
        if (g_sceneId == 80) {
            entries = kDebugMapIdList;
            if (!SIMM_CompareNames(area, kCdttForkliftAreas[0]) || !SIMM_CompareNames(area, kCdttForkliftAreas[1]) ||
                !SIMM_CompareNames(area, kCdttForkliftAreas[2]) || !SIMM_CompareNames(area, kCdttForkliftAreas[3])) {
                g_cdttPresentation = 1;
            } else if (!SIMM_CompareNames(area, kCdttRaceAreas[0]) || !SIMM_CompareNames(area, kCdttRaceAreas[1]) ||
                !SIMM_CompareNames(area, kCdttRaceAreas[2]) || !SIMM_CompareNames(area, kCdttRaceAreas[3])) {
                g_cdttPresentation = 2;
            } else if (g_cdttMode == TitleOrIntroDateSetup || g_cdttMode == GameplayDateSetup) {
                g_cdttPresentation = 3;
            }
        }
        index = 0;
        while (SIMM_CompareNames("99", entries[index].area)) {
            if (!SIMM_CompareNames(area, entries[index].area)) {
                g_cdttHasHeader = 1;
                break;
            }
            ++index;
        }
    }
    luminance = g_skyLuminanceEnabled;
    SCRL_SetLuminanceEnabled(0);
    if (!SIMM_CompareNames("JOMO", area)) {
        if (g_cdttIntroDateTimeSet == 1) {
            index = 43;
            g_cdttIntroDateTimeSet = 0;
        } else if (g_entryPoint == 3 || g_entryPoint == 4 || g_entryPoint == 80) {
            index = 44;
        }
    }
    if (g_cdttPresentation == 2 || g_cdttPresentation == 3) {
        uint32_t size;
        const char *filename;
    void * data;

        if (g_cdttPresentation == 2)
            filename = (S1SettingsFlags_Get() & 4U) ? "TNLOAD02.SPR" : "TNLOAD00.SPR";
        else
            filename = (S1SettingsFlags_Get() & 4U) ? "TNLOAD03.SPR" : "TNLOAD01.SPR";
        g_cdttHasHeader = 0;
        size = shenOpenFile("sprite", filename);
        data = HLib_AllocHeapMemBlock(size, TASK_LDTD);
        shenLoadFile("sprite", filename, data, size);
        g_cdttLoadNumCount = LoadSpriteTextureList(data, size, g_cdttSurfaces);
    } else {
        if (g_cdttHasHeader) {
            const uint32_t size = shenOpenFile("title", entries[index].filename);
            void *const data = HLib_AllocHeapMemBlock(size, TASK_LDAR);
            shenLoadFile("title", entries[index].filename, data, size);
            LoadSpriteTextureList(data, size, &g_cdttHeaderSurface);
            HLib_FreeTaskDataDefault(((TaskData *)(data)));
            g_cdttHeaderHeight = entries[index].height;
        }
        {
const uint32_t size = shenOpenFile("title", "LOADNUM.SPR");
        void *const data = HLib_AllocHeapMemBlock(size, TASK_LDTD);
        shenLoadFile("title", "LOADNUM.SPR", data, size);
        g_cdttLoadNumCount = LoadSpriteTextureList(data, size, g_cdttSurfaces);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
    
}
}
    SCRL_SetLuminanceEnabled(luminance);

}
}

void BeginLoadingScreen() {
    RenderLoadingScreen();
    g_cdttAlpha = 0;
    while (g_cdttAlpha <= 255) {
        CDTT_DrawLoadScreen();
        SubmitFrame();
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
    }
}

void CDTT_Init() {
    if (!g_cdttTask) {
        RenderLoadingScreen();
        g_cdttTask = HLib_EnqueueTaskWithoutParameter(CDTT_Callback, 4, 0);
    }
}

void CDTT_Callback(TaskData * unused) {
    if (!(g_pauseActiveState & 0x102)) {
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
        if (g_cdttAlpha > 255)
            g_cdttAlpha = 255;
    }
    SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
}

void EndLoadingScreen() {
    if (!g_cdttLoadNumCount)
        return;
    if (g_cdttTask) {
        HLib_SetTaskMainCallback(g_cdttTask, CDTT_FreeCallback);
    } else {
        g_cdttTask = HLib_EnqueueTaskWithoutParameter(CDTT_FreeCallback, 4, 0);
        g_cdttAlpha = 255;
    }
}

void CDTT_FreeCallback(TaskData * unused) {
    if (!(g_pauseActiveState & 0x102))
        g_cdttAlpha = ((int16_t)(g_cdttAlpha - 8));
    if (g_cdttAlpha < 0) {
        if (g_cdttMode != SkipLoadScreenRenderAlt && g_cdttMode != SkipLoadScreenRender) {
            int8_t index;
            if (g_cdttHasHeader)
                ReleaseSpriteTexture(g_cdttHeaderSurface);
            for (index = 0; index < g_cdttLoadNumCount; ++index)
                ReleaseSpriteTexture(g_cdttSurfaces[index]);
        }
        g_cdttMode = None;
        HLib_DestroyTask(g_cdttTask);
        g_cdttTask = nullptr;
        g_cdttHasHeader = 0;
        g_cdttLoadNumCount = 0;
    } else {
        SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
    }
}

void CDTT_DrawLoadScreen(void * unused) {
    OriginalStrip strip;
    strip.flags = 0x400;
    strip.corner0 = (((uint32_t)(g_cdttAlpha)) << 24) | 0xffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = 0.0f;
    strip.normalizedX2 = 0.0f;
    strip.normalizedY2 = 1.0f;
    strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    if (g_cdttPresentation == 2) {
        AdjustAspectRatioMatrix(&strip, 5, 320, 240, 512, 512, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[0], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 300, 262, 64, 64, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[2], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 224, 404, 256, 32, 0);
        strip.normalizedY1 = 0.0f;
        strip.normalizedX2 = 0.5f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedX3 = 0.6f;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[1], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 428, 403, 256, 32, 0);
        strip.normalizedY1 = 0.0f;
        strip.normalizedX2 = 0.4f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedX3 = 0.5f;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[1], 9.0f);
        return;
    }
    if (g_cdttPresentation == 3) {
        float scale;
        AdjustAspectRatioMatrix(&strip, 5, 328, 230, 512, 512, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[2], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 370, 184, 64, 64, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[4], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 82, 342, 64, 64, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[4], 9.0f);
        scale = 1.1999999f;
        UILayout_BuildQuad(&strip, 5, 450, 280, 32, 32, scale, scale, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[1], 9.0f);
        strip.vertexCount = 0xff003300U;
        UILayout_BuildQuad(&strip, 5, 160, 182, 64, 32, scale, scale, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[5], 9.0f);
        UILayout_BuildQuad(&strip, 5, 82, 282, 64, 32, scale, scale, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[5], 9.0f);
        strip.vertexCount = 0xff330000U;
        UILayout_BuildQuad(&strip, 5, 450, 334, 32, 32, scale, scale, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[0], 9.0f);
        strip.flags = 0x400;
        strip.corner0 = (((uint32_t)(g_cdttAlpha)) << 24) | 0xffffffU;
        strip.vertexCount = 0;
        strip.normalizedY1 = 0.0f;
        strip.normalizedX2 = 0.0f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedX3 = 1.0f;
        strip.normalizedY3 = 0.0f;
        AdjustAspectRatioMatrix(&strip, 5, 224, 404, 256, 32, 0);
        strip.normalizedY1 = 0.0f;
        strip.normalizedX2 = 0.5f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedX3 = 0.6f;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[3], 9.0f);
        AdjustAspectRatioMatrix(&strip, 5, 428, 403, 256, 32, 0);
        strip.normalizedY1 = 0.0f;
        strip.normalizedX2 = 0.4f;
        strip.normalizedY2 = 1.0f;
        strip.normalizedX3 = 0.5f;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[3], 9.0f);
        return;
    }
    if (g_cdttMode == SkipLoadScreenRender || g_cdttMode == SkipLoadScreenRenderAlt) {
        if (g_cdttMode == SkipLoadScreenRenderAlt)
            strip.corner0 = ((uint32_t)(g_cdttAlpha)) << 24;
        AdjustAspectRatioMatrix(&strip, 5, 320, 224, 640, 480, 0);
        DrawOriginalStrip(&strip, 5.0f);
        return;
    }
    if (g_cdttMode == Loading) {
        AdjustAspectRatioMatrix(&strip, 5, 64, 160, 32, 32, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[17], 9.0f);
    }
    if (g_cdttHasHeader) {
        AdjustAspectRatioMatrix(&strip, 5, 520, 228, 128, g_cdttHeaderHeight, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttHeaderSurface, 6.0f);
    }
    if (g_sceneId != 80) {
        if (((int8_t)(g_cdttMode)) >= 3) {
            AdjustAspectRatioMatrix(&strip, 5, 64, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[0]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 96, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[1]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 140, 208, 64, 64, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[14], 7.0f);
            AdjustAspectRatioMatrix(&strip, 5, 184, 208, 32, 32, 0);
            if (g_cdttDateDigits[2])
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[2]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 216, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[3]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 260, 208, 64, 64, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[16], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 304, 208, 32, 32, 0);
            if (g_cdttDateDigits[4])
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[4]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 336, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[5]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 380, 208, 64, 64, 0);
        } else {
            AdjustAspectRatioMatrix(&strip, 5, 128, 208, 32, 32, 0);
            if (g_cdttDateDigits[2])
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[2]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 160, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[3]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 204, 208, 64, 64, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[16], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 248, 208, 32, 32, 0);
            if (g_cdttDateDigits[4])
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[4]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 280, 208, 32, 32, 0);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttDateDigits[5]], 9.0f);
            AdjustAspectRatioMatrix(&strip, 5, 324, 208, 64, 64, 0);
        }
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[15], 9.0f);
    }
    if (g_cdttPresentation)
        return;
    AdjustAspectRatioMatrix(&strip, 5, 108, 272, 128, 128, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttAmPm], 7.0f);
    AdjustAspectRatioMatrix(&strip, 5, 180, 272, 32, 32, 0);
    if (g_cdttTimeDigits[0])
        SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttTimeDigits[0]], 8.0f);
    AdjustAspectRatioMatrix(&strip, 5, 212, 272, 32, 32, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttTimeDigits[1]], 9.0f);
    AdjustAspectRatioMatrix(&strip, 5, 260, 272, 64, 64, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[13], 7.0f);
    AdjustAspectRatioMatrix(&strip, 5, 308, 272, 32, 32, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttTimeDigits[2]], 8.0f);
    AdjustAspectRatioMatrix(&strip, 5, 340, 272, 32, 32, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[g_cdttTimeDigits[3]], 9.0f);
    AdjustAspectRatioMatrix(&strip, 5, 388, 272, 64, 64, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSurfaces[10], 7.0f);
}

#endif
