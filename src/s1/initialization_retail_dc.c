#include "s1/boot_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/player_stats_dc.h"
#include "platform/dc/ninja_dc.h"
#endif
#define ENUM_VALUE(type, name) name

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#include "s1/cold_storage_dc.h"
#include "s1/font_dc.h"
#include "s1/hlib_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/debug_print_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/pack_retail_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include <stdio.h>

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
extern int32_t g_discTrayIdleFrames;
#endif
int32_t g_bDebugLog = 0;
uint32_t g_bPauseGameTasks = 0;
int32_t g_systemInitializationFlag = 0;
char g_videoMode = 'N';
void InitSpriteBank(int32_t enabled);
#include <smachine.h>
void ShcPurgeCacheLine(uintptr_t address);
void ShcNop8(void);
void ShcNop9(void);
typedef void (*CacheConfigurator)(uint32_t);

#pragma section ALIGN32
static Matrix4x4 g_primaryMatrixStorage[kPrimaryMatrixCapacity] = SHEN_ZERO;
static GraphicsWorkspace g_graphicsWorkspace = SHEN_ZERO;
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define g_startupLightStorage (*(LightStorage *)(kDiscWorkBegin - sizeof(LightStorage)))
#else
LightStorage g_startupLightStorage = SHEN_ZERO;
#endif
#pragma section
    int32_t
    syCblCheck();
    int32_t
    syRtcInit();
    void
    ADXT_Init();

LightStorage *g_lightDataStatics = &g_startupLightStorage;
LightStorage *g_LightData = &g_startupLightStorage;
ShenmueLightSlot *g_lightRenderSlots = g_startupLightStorage.renderSlots;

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
extern int32_t g_isOnMainMenu;

static void WeatherTaskCallback() {
    ExecuteWeatherTaskQueue_Internal();
}

void InitializeLightingStorage() {
    memset(&g_startupLightStorage, 0, sizeof(g_startupLightStorage));
    InitializeLightState();
}

void InitSpriteBank(int32_t enabled) {
#if defined(SHENMUE_S1_SHC)
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0);
#else
    SetVertexBufferSizes(0, kDebugOpaqueModifierBufferBytes, kDebugTransparentBufferBytes, 0, g_punchThroughBufferBytes);
#endif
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
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    {
        uint32_t fragmented;
        uint32_t largest;
        uint32_t total;
        kmGetFreeTextureMem((KMUINT32 *)&total, (KMUINT32 *)&largest);
        HLib_GetHeapStats(&total, &largest, &fragmented);
    }
#endif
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

int32_t GetVideoMode() {
    return ((signed char)(g_videoMode));
}

int32_t GetVideoRefreshRate() {
    return g_videoMode == 'P' ? 50 : 60;
}

void Initialization() {
    uint32_t status;
    int32_t displayMode;
    volatile uint8_t *const timerStart = ((volatile uint8_t *)(kTimerStartRegister));
    CacheConfigurator configureCache;
    *timerStart = ((uint8_t)(*timerStart & 0xfeU));
    *((volatile uint32_t *)(kTimerConstantRegister)) = UINT32_MAX;
    *((volatile uint32_t *)(kTimerCounterRegister)) = UINT32_MAX;
    *((volatile uint16_t *)(kTimerControlRegister)) = 0;
    *timerStart = ((uint8_t)(*timerStart | 1U));
    status = get_cr();
    status &= ~0xf0U;
    set_cr(status);
#if MATCHING
    configureCache = ((CacheConfigurator)(((uintptr_t)(&ConfigureCpuCache)) | kUncachedAlias));
#else
    configureCache = ConfigureCpuCache;
#endif
    configureCache(0x105);
    InitializeFrameTiming();
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
    g_discTrayExitFrames = 0;
    g_discTrayIdleFrames = 0;
#else
    g_systemInitializationFlag = 0;
#endif
    displayMode = 9;
    switch (syCblCheck()) {
    case 1:
        g_videoMode = 'V';
        displayMode = 0;
        break;
    case 2:
        g_videoMode = 'P';
        displayMode = 19;
        break;
    default:
        g_videoMode = 'N';
        break;
    }
    InitializeSystem(displayMode, 0x80, 1);
    SetVertexWorkBase(((void *)(kVertexWorkBegin)));
    *((volatile uint32_t *)(kG2DsTimeoutRegister)) = 0x1b;
    *((volatile uint32_t *)(kG2TrTimeoutRegister)) = 0x27a;
    SetTextureMemorySize(kTextureMemoryBytes);
    InitializeRenderingMode();
    SetPunchThroughBufferSize(0x10000);
    InitializeDebugPrint(0);
    InitializePeripheralInput();
    RegisterWeatherTaskCallback(WeatherTaskCallback);
    InitializeGraphicsWorkspace(g_graphicsWorkspace.vertices, g_graphicsWorkspace.lighting);
    InitializationNullsub();
    BUP_Initialize();
    syRtcInit();
    MatrixStack_InitTransformMatrixStack(g_primaryMatrixStorage, 32);
    SetActiveStack(ENUM_VALUE(MatrixStackType, Temporary2));
    SetActiveStack(ENUM_VALUE(MatrixStackType, Primary));
    SetupStack();
    InitializeTransformConstants();
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    InitializePvrTextureSlotStorage();
    InitializeLightingStorage();
    InitializeDiscFileSystem();
    RegisterInterruptCallback(FrameInterruptCallback);
    InitializeInputSlots();
    HLib_Init();
    HLib_InitTasks(ROOT_Callback);
    ADXT_Init();
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    ReadSystemLanguage();
#endif
}

void Reinit_Shenmue() {
    volatile uint8_t *const timerStart = ((volatile uint8_t *)(kTimerStartRegister));
    *timerStart = ((uint8_t)(*timerStart & 0xfeU));
    *((volatile uint32_t *)(kTimerConstantRegister)) = UINT32_MAX;
    *((volatile uint32_t *)(kTimerCounterRegister)) = UINT32_MAX;
    *((volatile uint16_t *)(kTimerControlRegister)) = 0;
    *timerStart = ((uint8_t)(*timerStart | 1U));
    ReleaseStreamedAudio();
    g_discTrayExitFrames = 0;
    CloseAllFiles();
    SetVertexWorkBase(((void *)(kVertexWorkBegin)));
    SetTextureMemorySize(kTextureMemoryBytes);
    InitializeRenderingMode();
    SetPunchThroughBufferSize(0x10000);
    InitializePvrTextureSlotStorage();
    InitSpriteBank(1);
    InitializePeripheralInput();
    InitializeGraphicsWorkspace(g_graphicsWorkspace.vertices, g_graphicsWorkspace.lighting);
    pdLcdInit();
    BUP_Initialize();
    syRtcInit();
    MatrixStack_InitTransformMatrixStack(g_primaryMatrixStorage, 32);
    SetActiveStack(ENUM_VALUE(MatrixStackType, Temporary2));
    SetActiveStack(ENUM_VALUE(MatrixStackType, Primary));
    SetupStack();
    InitializeTransformConstants();
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    InitializeLightState();
    SubmitFrame();
    set_imask(15);
    RegisterInterruptCallback(FrameInterruptCallback);
    RegisterWeatherTaskCallback(WeatherTaskCallback);
    ConfigureCpuCache(0x105);
    set_imask(0);
    InitializeInputSlots();
    InitializeAicaForNotebook();
    InitializeStreamedAudio();
    InitializeBuiltInCharacterModels();
}

#endif
