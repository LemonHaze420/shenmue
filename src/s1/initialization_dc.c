#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/boot_dc.h"
#include "s1/initialization_dc.h"
#include "platform/dc/sdk_dc.h"
#include <smachine.h>
typedef void (*CacheConfigurator)(uint32_t);


int32_t g_bDebugLog = 0;

#pragma section ALIGN32
static GraphicsWorkspace g_graphicsWorkspace = {0};
static Matrix4x4 g_primaryMatrixStorage[kPrimaryMatrixCapacity] = {0};
#pragma section

// @verified - d
static void WeatherTaskCallback() {
    ExecuteWeatherTaskQueue_Internal();
}

// @verified - d
void Initialization() {
    uint32_t status;
    int32_t mode;
    CacheConfigurator configureCache;
    volatile uint8_t *const timerStart = ((volatile uint8_t *)(kTimerStartRegister));
    *timerStart = ((uint8_t)(*timerStart & 0xfeU));
    *((volatile uint32_t *)(kTimerConstantRegister)) = UINT32_MAX;
    *((volatile uint32_t *)(kTimerCounterRegister)) = UINT32_MAX;
    *((volatile uint16_t *)(kTimerControlRegister)) = 0;
    *timerStart = ((uint8_t)(*timerStart | 1U));
    status = get_cr();
    status &= ~0xf0U;
    set_cr(status);

    InitializeFrameTiming();
    mode = syCblCheckCable() == 0 ? 0 : 9;
    InitializeSystem(mode, 0x80, 1);
    UpdateModelScreenTransform();
    SetVertexWorkBase(((void *)(kVertexWorkBegin)));
    *((volatile uint32_t *)(kG2DsTimeoutRegister)) = 0x1b;
    *((volatile uint32_t *)(kG2TrTimeoutRegister)) = 0x27a;
    SetTextureMemorySize(kTextureMemoryBytes);
    InitializeRenderingMode();
    SetPunchThroughBufferSize(0x20000);
    InitializeDebugPrint(0);
    InitializePeripheralInput();
    RegisterWeatherTaskCallback(WeatherTaskCallback);
    InitializeGraphicsWorkspace(g_graphicsWorkspace.vertices, g_graphicsWorkspace.lighting);
    InitializationNullsub();
    MatrixStack_InitTransformMatrixStack(g_primaryMatrixStorage, 32);
    SetActiveStack(Temporary2);
    SetActiveStack(Primary);
    SetupStack();
    InitializeTransformConstants();
    njSetBackColor(0xff000000, 0xff000000, 0xff000000);
    InitializePvrTextureSlotStorage();
    InitializeLightState();
    InitializeDiscFileSystem();
    SOND_ResetVoiceHandle();
    RegisterInterruptCallback(FrameInterruptCallback);
#if MATCHING
    configureCache = ((CacheConfigurator)(((uintptr_t)(&ConfigureCpuCache)) | kUncachedAlias));
#else
    configureCache = ConfigureCpuCache;
#endif
    configureCache(0x105);
    InitializeInputSlots();
    HLib_Init();
    HLib_InitTasks(ROOT_Callback);
}


#endif
