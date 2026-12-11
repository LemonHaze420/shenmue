#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MITK_HPP)
#define SHENMUE_S1_TASK_MITK_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/scen/scen_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS MITKCommand SHEN_ENUM_BASE(int32_t) { StartFadeIn = 0, StartFadeOut = 1 };

#pragma pack(push, 1)
struct MITKParameters {
    MITKCommand command;
    int8_t timeOfDay;
    SHEN_BYTE reserved05[3];
    int16_t fadeFrames;
};
#pragma pack(pop)





extern Task *g_MITK_Task;
extern SHEN_ARRAY(int32_t, 18, g_memoryLoadingIconTexHandles);
extern int16_t g_memoryLoadingIconAlpha;
extern int16_t g_memoryLoadingIconAlphaStep;
extern int8_t g_memoryLoadingIconTimeOfDay;
extern uint8_t g_memoryLoadingIconFadeIn;

void EnqueueMITK(int8_t timeOfDay, int16_t fadeFrames);
void MITK_Callback(TaskData *taskData);
void MITK_Destroy();
bool MITK_ValidateLifecycle();
void Script_SetMITKFlags(ScenarioContext *context, void *rawParams);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define MEMORY_LOADING_SPRITE_TOKEN ((shen_name)(SHEN_NAME4('S', 'N', 'E', 'F')))
void MITK_StartFadeOut(int16_t fadeFrames);
void MITK_Draw(void *parameter);
#endif

struct MemoryQuadLayout {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    float centerX;
    float centerY;
#else
    int16_t centerX;
    int16_t centerY;
#endif
    float scaleX;
    float scaleY;
    uint32_t flags;
};
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#elif SHENMUE_IS_DC && SHENMUE_IS_S1

#endif

extern const SHEN_ARRAY(MemoryQuadLayout, 20, kMemoryLayouts);

extern const SHEN_ARRAY(MemoryQuadLayout, 20, kMemoryLayoutsPV);

#endif
