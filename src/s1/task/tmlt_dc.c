#include "shenmue_dc.h"
#include "s1/task/tmlt_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/cdtt_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/disp_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/task/atck_retail_dc.h"
#endif

Task *g_TMLT_Task = nullptr;
SHEN_ARRAY(int32_t, 10, g_tmltDigitPVRs) = SHEN_ZERO;
int32_t g_tmltDotPVR0 = 0;
int32_t g_tmltDotPVR1 = 0;
int16_t g_BeepIntervalFrames = 0;
int16_t g_BeepFrameCounter = 0;
uint8_t g_tmlt_Active = 0;
int16_t g_FrameCounter30 = 0;
#if SHENMUE_IS_S1
int32_t g_curr_time_left = 0;
int16_t g_tmp_tmlt_textures_initialised = 0;
#else
int16_t g_curr_time_left = 0;
#endif

#if SHENMUE_IS_S1
#include "s1/task/frontend_state_retail_dc.h"
#endif
#if SHENMUE_IS_S1

void ResetFrontendPublishedState() {
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    g_cdttTask = nullptr;
#else
    int32_t index;
#endif
    g_MITK_Task = nullptr;
    g_pEDTK_Task = nullptr;
    g_TMLT_Task = nullptr;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    g_cdttTask = nullptr;
    for (index = 0; index < 30; ++index)
        g_cdttLoadNumSurfaces[index] = -1;
    g_cdttHeaderSurface = -1;
    g_cdttSpecialDateSurface = -1;
#endif
}

#endif
#if !(defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1)
void TMLT_Disable() {
    g_tmlt_Active = 0;
}

#if SHENMUE_IS_DEMO
void TMLT_Toggle() {
    g_tmlt_Active = ((uint8_t)((g_tmlt_Active + 1) & 1));
}
#endif

#if SHENMUE_IS_S1
int32_t TMLT_GetTimeLeft() {
#else
int16_t TMLT_GetTimeLeft() {
#endif
    return g_curr_time_left;
}

#if SHENMUE_IS_S1
#include "s1/task/tmlt_script_dc.inc"
#else
void Script_CtrlTimeLimit(ScenarioContext *context, void *rawParams) {
    const TMLTControlRequest *request = ((const TMLTControlRequest *)(rawParams));
    switch (request->mode) {
    case TMLT_CONTROL_MODE(Init):
        InitTMLT();
        break;
    case TMLT_CONTROL_MODE(Update):
        TMLT_SetTimeLeft(((int16_t)(request->seconds)));
        break;
    case TMLT_CONTROL_MODE(Disable):
        TMLT_Disable();
        break;
    case TMLT_CONTROL_MODE(Destroy):
        FreeTMLT();
        break;
    case TMLT_CONTROL_MODE(GetTimeLeft):
        context->stack->accumulator = ((uint32_t)(((int32_t)(TMLT_GetTimeLeft()))));
        break;
    default:
        break;
    }
}
#endif
#endif

#if SHENMUE_IS_S1
void InitTMLT(int16_t texturesInitialised) {
    g_tmp_tmlt_textures_initialised = texturesInitialised;
    if (!g_tmp_tmlt_textures_initialised) {
#else
void InitTMLT() {
#endif
        const uint32_t size = ((uint32_t)(shenOpenFile("sprite", "SWLDNUM.SPR")));
        void *const file = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(TASK_LDTD));
#if SHENMUE_IS_DEMO
        MapControlData *control;
#endif
        shenLoadFile("sprite", "SWLDNUM.SPR", file, ((int32_t)(size)));
        LoadSpriteTextureListSized(file, size, (&g_tmltDigitPVRs[0]));
        HLib_FreeTaskDataDefault(((TaskData *)(file)));
#if SHENMUE_IS_DEMO
        g_TMLT_Task = HLib_EnqueueTaskWithoutParameter(TMLT_Callback, 6, 0);
#endif
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
        {
            MapControlData *control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_tmltDotPVR0 = WIND_CreateCenteredTextSurface(
                control->windTask, kTimeLimitRemainingCaption, 64, 0xffffU, ((int16_t)(0xf000U)),
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                1);
#else
                0);
#endif
            control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_tmltDotPVR1 = WIND_CreateCenteredTextSurface(
                control->windTask, kTimeLimitSeparatorCaption, 64, 0xffffU, ((int16_t)(0xf000U)), 1);
        }
#else
        g_tmltDotPVR0 = WIND_CreateCenteredTextSurface(
            ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTimeLimitRemainingCaption, 64, 0xffffU, ((int16_t)(0xf000U)), 0);
        g_tmltDotPVR1 = WIND_CreateCenteredTextSurface(
            ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kTimeLimitSeparatorCaption, 64, 0xffffU, ((int16_t)(0xf000U)), 1);
#endif
#else
        control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    g_tmltDotPVR0 = WIND_CreateCenteredTextSurface(control->windTask, kTimeLimitRemainingCaption, 64, 0xffffU, ((int16_t)(0xf000U)), 1);
        control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        g_tmltDotPVR1 = WIND_CreateCenteredTextSurface(control->windTask, kTimeLimitSeparatorCaption, 64, 0xffffU, ((int16_t)(0xf000U)), 1);
#endif
#if SHENMUE_IS_S1
    }
    g_TMLT_Task = HLib_EnqueueTaskWithoutParameter(TMLT_Callback, 6, 0);
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    g_FrameCounter30 = g_tmlt_Active = 0;
    g_BeepFrameCounter = g_BeepIntervalFrames = 30;
#else
    g_tmlt_Active = 0;
    g_FrameCounter30 = 0;
    g_BeepIntervalFrames = 30;
    g_BeepFrameCounter = 30;
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/tmlt_set_time_left_dc.inc"

void TMLT_Disable() {
    g_tmlt_Active = 0;
}

void TMLT_Toggle() {
    g_tmlt_Active = ((uint8_t)((g_tmlt_Active + 1) & 1));
}

#endif

void FreeTMLT() {
    int32_t index;
    if (g_TMLT_Task) {
#if SHENMUE_IS_S1
        if (!g_tmp_tmlt_textures_initialised) {
#endif
            for (index = 0; index < 10; ++index)
                ReleaseSpriteTexture(g_tmltDigitPVRs[index]);
            ReleaseSpriteTexture(g_tmltDotPVR0);
            ReleaseSpriteTexture(g_tmltDotPVR1);
#if SHENMUE_IS_S1
        }
#endif
        HLib_DestroyTask(g_TMLT_Task);
        g_TMLT_Task = nullptr;
#if SHENMUE_IS_S1
        g_tmp_tmlt_textures_initialised = 0;
#endif
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t TMLT_GetTimeLeft() {
    return g_curr_time_left;
}
#else
#include "s1/task/tmlt_set_time_left_dc.inc"
#endif

void TMLT_Callback(TaskData *task) {
    if (!g_tmlt_Active)
        return;
    if ((g_FrameCounter30 = ((int16_t)(g_FrameCounter30 + 1))) >= 30) {
        g_FrameCounter30 = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (--g_curr_time_left <= 0)
            g_curr_time_left = 0;
#else
#if SHENMUE_IS_S1
        --g_curr_time_left;
#else
        g_curr_time_left = ((int16_t)(g_curr_time_left - 1));
#endif
        if (g_curr_time_left <= 0)
            g_curr_time_left = 0;
#endif
        g_BeepIntervalFrames = (&kTimeLimitBeepIntervals[0])[g_curr_time_left];
    }
    SubmitRenderCallback(TMLT_Draw, nullptr);
    if (g_curr_time_left <= 10) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        if (++g_BeepFrameCounter >= g_BeepIntervalFrames) {
#else
        g_BeepFrameCounter = ((int16_t)(g_BeepFrameCounter + 1));
        if (g_BeepFrameCounter >= g_BeepIntervalFrames) {
#endif
            g_BeepFrameCounter = 0;
            if (g_curr_time_left > 0)
                shenExecuteAICACommand(0xd00abU, 0, 0);
        }
    }
}

void TMLT_Draw(void *context) {
    OriginalStrip strip;
#if SHENMUE_IS_S1
    int16_t hours;
#endif
#if SHENMUE_IS_S1
    int16_t hourTens;
#endif
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
    int16_t hourOnes;
#endif
#if SHENMUE_IS_S1
    int16_t minutes;
#endif
#if SHENMUE_IS_S1
    int16_t minuteTens;
#endif
#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
    int16_t minuteOnes;
#endif
    int16_t remainder;
    int16_t tens;
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
    int16_t ones;
#endif
#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (g_tmp_tmlt_textures_initialised) {
        ATCK_DrawTimeLimit(g_curr_time_left, 72.0f, 56.0f);
        return;
    }
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    (&strip)->flags |= 0x400U;
#if SHENMUE_IS_S1
    hours = ((int16_t)(g_curr_time_left / 3600));
    hourTens = ((int16_t)(hours / 10));
#if defined(SHENMUE_S1_SHC)
    hours %= 10;
    remainder = ((int16_t)(g_curr_time_left % 3600));
    minutes = remainder;
    minutes /= 60;
    minuteTens = ((int16_t)(minutes / 10));
    minutes %= 10;
    remainder = ((int16_t)(remainder % 60));
#else
    hourOnes = ((int16_t)(hours % 10));
    remainder = ((int16_t)(g_curr_time_left % 3600));
    minutes = ((int16_t)(remainder / 60));
    minuteTens = ((int16_t)(minutes / 10));
    minuteOnes = ((int16_t)(minutes % 10));
    remainder = ((int16_t)(remainder % 60));
#endif
#else
    {
const int16_t minutes = ((int16_t)(g_curr_time_left / 60));
    remainder = ((int16_t)(g_curr_time_left % 60));
#endif
    tens = ((int16_t)(remainder / 10));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    remainder %= 10;
#else
    ones = ((int16_t)(remainder % 10));
#endif
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
    PlaceScreenQuad(&strip, 5, 208, 64, 64, 32);
#elif defined(SHENMUE_S1_SHC)
    UILayout_BuildQuad(&strip, 5, 192, 64, 64, 32, 1.2f, 1.2f, 0);
#else
    UILayout_BuildQuad(&strip, 5, 192, 64, 64, 32, 1.1999999f, 1.1999999f, 0);
#endif
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDotPVR0, 5.0f);
    PlaceScreenQuad(&strip, 5, 248, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[hourTens], 5.0f);
    PlaceScreenQuad(&strip, 5, 280, 64, 32, 32);
#if defined(SHENMUE_S1_SHC)
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[hours], 5.0f);
#else
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[hourOnes], 5.0f);
#endif
    PlaceScreenQuad(&strip, 5, 304, 64, 64, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDotPVR1, 5.0f);
    PlaceScreenQuad(&strip, 5, 328, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[minuteTens], 5.0f);
    PlaceScreenQuad(&strip, 5, 360, 64, 32, 32);
#if defined(SHENMUE_S1_SHC)
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[minutes], 5.0f);
#else
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[minuteOnes], 5.0f);
#endif
    PlaceScreenQuad(&strip, 5, 384, 64, 64, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDotPVR1, 5.0f);
    PlaceScreenQuad(&strip, 5, 408, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[tens], 5.0f);
    PlaceScreenQuad(&strip, 5, 440, 64, 32, 32);
#if defined(SHENMUE_S1_SHC)
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[remainder], 5.0f);
#else
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[ones], 5.0f);
#endif
#else
    PlaceScreenQuad(&strip, 5, 248, 64, 64, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDotPVR0, 5.0f);
    PlaceScreenQuad(&strip, 5, 304, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[minutes], 5.0f);
    PlaceScreenQuad(&strip, 5, 336, 64, 64, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDotPVR1, 5.0f);
    PlaceScreenQuad(&strip, 5, 368, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[tens], 5.0f);
    PlaceScreenQuad(&strip, 5, 400, 64, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_tmltDigitPVRs[ones], 5.0f);
#endif

#if SHENMUE_IS_DEMO
}
#endif
}

#endif
