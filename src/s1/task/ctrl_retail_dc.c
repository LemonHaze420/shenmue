#include "shenmue_dc.h"
#include "s1/task/ctrl_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/krep_dc.h"
#include "s1/task/modu_dc.h"

int32_t g_bShouldDraw = 0;
int32_t g_mapInitializationReserved = 0;
int32_t g_areaIdleFrameCounterIndex = 0;
uint32_t g_moduleInputActivityFlags = 0;
int32_t g_moduleInputSuppressFrames = 0;
SHEN_ARRAY(uint32_t, 5, g_saveDataRelated) = SHEN_ZERO;
uint32_t g_moduleFrameCount = 0;
uint8_t g_ctrlInitialized = false;

void FreeAllTextureResources();

void ResetModuleInputBookkeeping() {
    int32_t index;
    g_moduleInputActivityFlags = 0;
    for (index = 0; index < 4; ++index)
        g_saveDataRelated[index] = 0;
}

int32_t FindAreaIdleFrameCounterIndex(uint32_t area) {
    const AreaIdleStatsProfile *profile = kAreaIdleStatsProfiles;
    while (profile->areaId && profile->areaId != area)
        ++profile;
    return profile->counterIndex;
}

void MarkInitialized() {
    g_ctrlInitialized = true;
    g_moduleFrameCount = 0;
}

void MapControlTask_Init(TaskData *data) {
#if defined(SHENMUE_TARGET_S1_DC_EU)
    ClearPalPresentationOverride();
    if ((int8_t)GetVideoMode() == 'P' && g_framePresentationPermission != 1)
#else
    g_palPresentationOverride = 0;
    if (g_videoMode == 'P' && g_framePresentationPermission != 1)
#endif
        return;
    g_areaIdleFrameCounterIndex = FindAreaIdleFrameCounterIndex(g_areaId);
    ResetModuleInputBookkeeping();
    g_mapInitializationReserved = 0;
    g_ClearColour = 0x00ffffff;
    g_bShouldDraw = 1;
    g_moduleInputSuppressFrames = 0;
    CloseAllFiles();
    FreeAllTextureResources();
    HLTaskFunc_EnqueueMapControlTask(2);
    krepEnqueue(0);
    krepEnqueue(3);
    MarkInitialized();
    HLib_SetCurrentTaskMainCallback(MODU_Callback);
}

#if SHENMUE_IS_S1
void MapControlTask_NoOp_0() {
}
#endif

#endif

const AreaIdleStatsProfile kAreaIdleStatsProfiles[] = {{SHEN_NAME4('D', '0', '0', '0'), 99}, {SHEN_NAME4('J', 'D', '0', '0'), 19},
    {SHEN_NAME4('J', 'U', '0', '0'), 15}, {SHEN_NAME4('J', 'H', 'D', '0'), 16}, {SHEN_NAME4('M', 'N', '0', '1'), 85}, {SHEN_NAME4('M', 'O', '0', '1'), 95},
    {SHEN_NAME4('Y', 'D', 'B', '1'), 14}, {SHEN_NAME4('M', 'S', '0', '8'), 76}, {SHEN_NAME4('D', 'S', 'B', 'A'), 49}, {SHEN_NAME4('D', 'C', 'H', 'A'), 41},
    {SHEN_NAME4('D', 'P', 'I', 'A'), 56}, {SHEN_NAME4('D', 'K', 'P', 'A'), 57}, {SHEN_NAME4('D', 'R', 'S', 'A'), 46}, {SHEN_NAME4('D', 'A', 'Z', 'A'), 40},
    {SHEN_NAME4('D', 'B', 'H', 'B'), 42}, {SHEN_NAME4('J', 'A', 'B', 'E'), 23}, {SHEN_NAME4('D', 'R', 'M', 'E'), 58}, {SHEN_NAME4('D', 'S', 'K', 'I'), 38},
    {SHEN_NAME4('D', 'S', 'L', 'I'), 55}, {SHEN_NAME4('D', 'M', 'A', 'J'), 53}, {SHEN_NAME4('D', 'C', 'B', 'N'), 50}, {SHEN_NAME4('D', 'U', 'R', 'N'), 52},
    {SHEN_NAME4('J', 'O', 'M', 'O'), 0}, {SHEN_NAME4('D', 'B', 'Y', 'O'), 43}, {SHEN_NAME4('T', 'A', 'T', 'Q'), 45}, {SHEN_NAME4('M', 'S', '8', 'S'), 83},
    {SHEN_NAME4('D', 'S', 'U', 'S'), 51}, {SHEN_NAME4('D', 'G', 'C', 'T'), 37}, {SHEN_NAME4('D', 'R', 'H', 'T'), 47}, {SHEN_NAME4('D', 'S', 'L', 'T'), 54},
    {SHEN_NAME4('M', 'K', 'Y', 'U'), 97}, {SHEN_NAME4('D', 'T', 'K', 'Y'), 48}, {SHEN_NAME4('M', 'K', 'S', 'G'), 70}, {SHEN_NAME4('D', 'K', 'T', 'Y'), 39},
    {SHEN_NAME4('D', 'J', 'A', 'Z'), 44}, {SHEN_NAME4('D', 'Y', 'K', 'Z'), 59}, {SHEN_NAME4('M', 'F', 'S', 'Y'), 100}, {0, -1}};
