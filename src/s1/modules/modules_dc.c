#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "s1/boot_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/font_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/hlib_dc.h"
#include <string.h>

uint32_t g_ClearColour = 0;
int32_t g_audioModuleInitializationFlag = 0;
int32_t g_audioModuleAssetsReady = 0;

void CVWK_CancelStreamingSlots();
void shenInitDefaultSettings();
void shenInitDefaultStats();
void shenInitDefaultCassetteInventory();
void InitializeCachedTextureSurfaces();
void TIME_InitializeTrialClock();
int32_t RegisterDirectory(const char *path, int32_t mode);

// @verified - d
void InitMain() {
#if !SHENMUE_DC_HOST
    int32_t size;
#endif
    shenInitDefaultSettings();
    shenInitDefaultStats();
    shenInitDefaultCassetteInventory();
    SCRL_SetLuminanceEnabled(0);
    InitializeCachedTextureSurfaces();
    TIME_InitializeTrialClock();
    PrepareBuiltInModels();
#if SHENMUE_DC_HOST
    SIMM_LoadStartupData();
#else
    memset(g_simmStartupData, 0, kSimmStartupBytes);
    size = shenOpenFile("scene/80", "SIMMDATA.BIN");
    shenLoadFile("scene/80", "SIMMDATA.BIN", g_simmStartupData, size);
#endif
}

void Shenmue_Init(TaskData * unused) {
    InitMain();
    HLib_UpdateTaskQueue(Audio, 0);
}

void InitializeDebugPrint(int32_t loadAsciiFont) {
    void *texture;
#if defined(SHENMUE_S1_SHC)
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0);
#else
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0, g_punchThroughBufferBytes);
#endif
    SetBorderColour(0);
    texture = nullptr;
    if (loadAsciiFont)
        texture = ReadFile("font", "ASCII.PVR", SHEN_NAME_VALUE(TASK_ASCI));
    DEBUG_InitializePrint(texture);
    HLib_FreeTaskDataDefault(((TaskData *)(texture)));
    DEBUG_EnableLineOrigin();
    DEBUG_SetCharacterSize(16, 16);
}

void InitializeAudioModule() {
    g_audioModuleInitializationFlag = 1;
    CVWK_CancelStreamingSlots();
    SOND_FinishStreaming();
    SOND_StopVoice();
    shenInitDefaultStats();
    SCRL_SetLuminanceEnabled(0);
    g_audioModuleAssetsReady = 1;
    InitializeDebugPrint(1);
    RegisterDirectory("/model/chara", 1);
    RegisterDirectory("/scroll", 1);
    RegisterDirectory("/sprite", 1);
    RegisterDirectory("/weather", 1);
    LoadShadowMesh();
    SetupMoveShadow();
    ReadMOTI();
    AllocFONTs();
    FACE_LoadStartupPrograms();
    InitializeCachedTextureSurfaces();
    SOND_Init();
    SOND_InitializeStreaming();
    CloseAllFiles();
}

void Audio_Module(TaskData *taskData) {
    InitializeAudioModule();
    if (((const ModuleTaskData *)(taskData))->previousModule == SystemModule_Init)
        HLib_UpdateTaskQueue(SetToDisplay, 0);
    else
        HLib_UpdateTaskQueue(Display, 0);
}

#endif
