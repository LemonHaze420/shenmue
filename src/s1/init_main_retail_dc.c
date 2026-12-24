#include "s1/boot_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/cold_storage_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/hlib_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include <stdio.h>

void InitSettings();
void CreateDDSorPVR(const void *file);
void EFFE_CreateHamonTexture(const void *file);
void COMICONSPRLoad(PackSlot *pack);
void LoadLoadingSprite(PackSlot *pack);
void InitializeWeatherStartup();
void PreLoad_InitCycleman();
void SelectAudio();
int32_t InitializeBuiltInCharacterModels();
void ReleaseStreamedAudio();
void InitializeStreamedAudio();
void InitializeAicaForNotebook();
void ResetTemporaryClearColour();
void shenInitDefaultStatsAndLuminance();
extern uint32_t g_bPauseGameTasks;
extern int32_t g_isOnMainMenu;

void InitSpriteBank(int32_t enabled) {
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0, g_punchThroughBufferBytes);
    SetBorderColour(0);
    if (enabled) {
        PACK_Init(3, 0);
        PACK_QueueFile("/MISC", "TEXTURES", PackDataLoadPksDirect);
        PACK_Drain();
        {
        PackSlot *const pack = PACK_GetReadyPack();
        if (pack) {
            const void *snow;
            const void *hamon;
            snow = LoadFileIntoHeapMem(pack, "w_snow.pvr", SHEN_NAME_VALUE(PACK_FILE_BIN));
            if (snow)
                CreateDDSorPVR(snow);
            hamon = LoadFileIntoHeapMem(pack, "w_hamon.pvr", SHEN_NAME_VALUE(PACK_FILE_BIN));
            if (hamon)
                EFFE_CreateHamonTexture(hamon);
            ReservePersistentTextureMemory(0x54000);
            SetSpriteTextureBank(2);
            DEBUG_InitializePrint(LoadFileIntoHeapMem(pack, "ASCII.PVR", SHEN_NAME_VALUE(PACK_FILE_BIN)));
            COMICONSPRLoad(pack);
            LoadLoadingSprite(pack);
            ResetSpriteTextureBank();
        }
        PACK_Shutdown();
    }
    } else {
        DEBUG_InitializePrint(nullptr);
    }
    DEBUG_EnableLineOrigin();
    DEBUG_SetCharacterSize(16, 16);
}

void InitMain() {
    char path[256];
    InitSettings();
    InitSpriteBank(1);
    DrawLoadingGraphics(0xff000000);
    SubmitFrame();
    SubmitFrame();
    ReadDiscNumber();
    PrepareBuiltInModels();
    LookupDirectoryEntry("/MISC", 1, 0);
    LookupDirectoryEntry("/MODEL/OBJECT", 1, 0);

    sprintf(path, "/scene/%02d/FREE", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    sprintf(path, "/scene/%02d/MODEL/CHARA", g_actNumber);
    LookupDirectoryEntry(path, 1, 1);
    sprintf(path, "/scene/%02d/SOUND", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    sprintf(path, "/scene/%02d/STREAM", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    LookupDirectoryEntry("/SPRITE", 1, 0);
    sprintf(path, "/scene/%02d/D000", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    sprintf(path, "/scene/%02d/JOMO", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    sprintf(path, "/scene/%02d/JHD0", g_actNumber);
    LookupDirectoryEntry(path, 1, 0);
    ReadColdStorage();
    InitializeSceneTransientMemory();
    LoadShadowMesh();
    SetupMoveShadow();
    ReadMOTI();
    AllocFONTs();
    InitializeWeatherStartup();
    AllocateScenarioTalkData();
    AllocateLcdImageData();
    AllocateFMOTandYKBE();
    AllocateHandDatabase();
    InitBGDT();
    FreeColdStorage();
    PreLoad_InitCycleman();
    SelectAudio();
    UpdateTaskData_0();
    HLib_ResetArena();
    InitializeBuiltInCharacterModels();
}

void Shenmue_Init(TaskData *taskData) {
    (void)taskData;
    InitMain();
    HLib_UpdateTaskQueue(Audio, 0);
}

void ResetAudioModule() {
    g_bPauseGameTasks = 1;
    g_isOnMainMenu = 1;
    FreeAllTextureResources();
    ReleaseStreamedAudio();
    CloseAllFiles();
    ResetTemporaryClearColour();
    shenInitDefaultStatsAndLuminance();
    InitializeAicaForNotebook();
    InitializeStreamedAudio();
}

void Audio_Module(TaskData *parameter) {
    ResetAudioModule();
    VFMA_TaskPtr = nullptr;
    if (((const ModuleTaskData *)(parameter))->previousModule == SystemModule_Init)
        HLib_UpdateTaskQueue(SetToDisplay, 0);
    else
        HLib_UpdateTaskQueue(Display, 0);
}

#endif
