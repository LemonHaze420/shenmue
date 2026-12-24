#if !defined(__cplusplus) && !defined(SHENMUE_S1_BOOT_HPP)
#define SHENMUE_S1_BOOT_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stdbool.h>
#include <stdint.h>

#define TASK_BOOT_ROM ((shen_name)(SHEN_NAME4('B', 'R', 'O', 'M')))

enum SHEN_ENUM_CLASS SystemModule SHEN_ENUM_BASE(uint32_t) {
    Colbar = 0,
    SystemModule_Init = 1,
    SetToDisplay = 2,
    Audio = 3,
    Display = 4,
    SetToNull = 5,
    Null = 6,
    Map = 7,
    Null2 = 8,
    Harrier = 9,
    Credits = 10,
    HangOn = 11,
#if SHENMUE_IS_DEMO
    TrialTitle = 12,
#endif
    SystemModule_EnumEnd
};

enum { kSystemModuleCount = SHENMUE_IS_DEMO ? 23 : 22 };

struct SystemModuleEntry {
    TaskCallback callback;
    intptr_t reserved;
    intptr_t reservedData;
};

struct ModuleData {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    SHEN_BYTE data[0x100];
#endif
};

#pragma pack(push, 1)
struct ModuleTaskData {
    SystemModule currentModule;
    SystemModule nextModule;
    SystemModule previousModule;
    uint32_t previousNextModule;
    ModuleData *data;
};
#pragma pack(pop)





extern SHEN_ARRAY(SystemModuleEntry, kSystemModuleCount, SystemModules);
extern Task *g_pModuleTask;
extern int32_t g_isRenderSuppressed;
extern int32_t g_perspectiveProjection;
extern int32_t Shenmue_nNumVBLANKs;
extern int32_t Shenmue_nNumRenderedFrames;
extern int32_t Shenmue_nPauseState;
extern int32_t g_updateRenderFrameMode;
extern void *VFMA_TaskPtr;
extern uint32_t g_ClearColour;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern uint32_t g_TotalSceneFileReadBytes;
#endif
extern uint32_t g_EnvPrngSeed;

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void Initialization();
bool InitializeModule(SystemModule module, uint32_t parameter);
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
int32_t HLib_UpdateTaskQueue(SystemModule module, uint32_t parameter SHEN_DEFAULT(0));
extern uint32_t g_defaultVblankInterval;
extern uint32_t g_frameVblankInterval;
#endif
void InitMemory_callback(TaskData *);
void Initialization_2();

#endif
