#include "s1/boot_dc.h"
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
LightStorage g_startupLightStorage = SHEN_ZERO;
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

static void WeatherTaskCallback() {
    ExecuteWeatherTaskQueue_Internal();
}

void InitializeLightingStorage() {
    memset(&g_startupLightStorage, 0, sizeof(g_startupLightStorage));
    InitializeLightState();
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
