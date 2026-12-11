#include "shenmue_dc.h"
#include "s1/task/mitk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/texture_loader_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif
#define MITKCOMMAND_VALUE(name) name

Task *g_MITK_Task = nullptr;
SHEN_ARRAY(int32_t, 18, g_memoryLoadingIconTexHandles) = SHEN_ZERO;
int16_t g_memoryLoadingIconAlpha = 0;
int16_t g_memoryLoadingIconAlphaStep = 0;
int8_t g_memoryLoadingIconTimeOfDay = 0;
uint8_t g_memoryLoadingIconFadeIn = 0;

void Script_SetMITKFlags(ScenarioContext *scenarioContext, void *rawParams) {
    const MITKParameters *parameters = ((const MITKParameters *)(rawParams));
    if (parameters->command == MITKCOMMAND_VALUE(StartFadeIn))
        EnqueueMITK(parameters->timeOfDay, parameters->fadeFrames);
    else if (parameters->command == MITKCOMMAND_VALUE(StartFadeOut))
        MITK_StartFadeOut(parameters->fadeFrames);
}

#endif

const SHEN_ARRAY(MemoryQuadLayout, 20, kMemoryLayouts) = {SHEN_ARRAY_BEGIN{160, 120, 20.0f, 15.0f, 0x200}, {480, 120, 20.0f, 15.0f, 0x300},
    {160, 360, 20.0f, 15.0f, 0x000}, {480, 360, 20.0f, 15.0f, 0x100},

    {120, 100, 15.0f, 10.0f, 0x200}, {520, 100, 15.0f, 10.0f, 0x300}, {120, 380, 15.0f, 10.0f, 0x000}, {520, 380, 15.0f, 10.0f, 0x100},

    {120, 110, 17.5f, 12.5f, 0x200}, {520, 110, 17.5f, 12.5f, 0x300}, {120, 370, 17.5f, 12.5f, 0x000}, {520, 370, 17.5f, 12.5f, 0x100},

    {160, 120, 20.0f, 15.0f, 0x200}, {480, 120, 20.0f, 15.0f, 0x300}, {160, 360, 20.0f, 15.0f, 0x000}, {480, 360, 20.0f, 15.0f, 0x100},

    {64, 84, 14.0f, 10.0f, 0x200}, {288, 84, 14.0f, 10.0f, 0x300}, {64, 244, 14.0f, 10.0f, 0x000}, {288, 244, 14.0f, 10.0f, 0x100} SHEN_ARRAY_END};

const SHEN_ARRAY(MemoryQuadLayout, 20, kMemoryLayoutsPV) = {SHEN_ARRAY_BEGIN{160, 120, 20.0f, 15.0f, 0x200}, {480, 120, 20.0f, 15.0f, 0x300},
    {160, 360, 20.0f, 15.0f, 0x000}, {480, 360, 20.0f, 15.0f, 0x100},

    {120, 80, 15.0f, 10.0f, 0x200}, {520, 80, 15.0f, 10.0f, 0x300}, {120, 400, 15.0f, 10.0f, 0x000}, {520, 400, 15.0f, 10.0f, 0x100},

    {120, 100, 17.5f, 12.5f, 0x200}, {520, 100, 17.5f, 12.5f, 0x300}, {120, 380, 17.5f, 12.5f, 0x000}, {520, 380, 17.5f, 12.5f, 0x100},

    {160, 120, 20.0f, 15.0f, 0x200}, {480, 120, 20.0f, 15.0f, 0x300}, {160, 360, 20.0f, 15.0f, 0x000}, {480, 360, 20.0f, 15.0f, 0x100},

    {64, 84, 14.0f, 10.0f, 0x200}, {288, 84, 14.0f, 10.0f, 0x300}, {64, 244, 14.0f, 10.0f, 0x000}, {288, 244, 14.0f, 10.0f, 0x100} SHEN_ARRAY_END};
