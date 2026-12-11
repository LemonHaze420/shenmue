#include "auto_test_dc.h"
#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "platform/hybrid/steam_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "s1/boot_dc.h"
#include "s1/file_state_dc.h"
#include "s1/initialization_dc.h"
#include "s1/input_dc.h"

#include <errno.h>
#if SHEN_AUTO_TEST_ENABLED && SHENMUE_DC_HOST && SHENMUE_IS_S1
#include "s1/player_control_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/retail_dc.h"
#endif

uint32_t g_frameRateVblankInterval = 0;
uint32_t g_frameActive = 0;
uint32_t g_frameCounter = 0;
volatile uint32_t g_vblankCounter = 0;
#if SHENMUE_DC_HOST
void s2_host_wait_vblank(void);
#endif
int32_t g_softResetEnabled = 0;
int32_t g_frameDebugTextEnabled = 0;
int32_t g_frameStatus = 0;
int32_t g_exitOnSoftReset = 0;
float g_frameMilliseconds = 0.0f;
SHEN_ARRAY(float, 32, g_frameMillisecondsHistory) = SHEN_ZERO;
SHEN_ARRAY(uint32_t, 5, g_vertexBufferUsage) = SHEN_ZERO;
uint32_t g_previousTimerCount = 0;
uint32_t g_previousVblank = 0;
#if SHENMUE_IS_S1
int32_t g_framePresentationPermission = -1;
int32_t g_palPresentationOverride = 0;
int32_t g_softResetProcessing = 0;
int32_t g_discTrayProcessing = 0;
int32_t g_discTrayExitFrames = 0;
#endif

void UpdateSoundDriver() {
    ExecuteAudioMiddleware();
}

int32_t SetFrameRate(uint32_t rate) {
    uint32_t interval;
    if (rate > 60)
        return 0;
    interval = rate ? 60 / rate : 0;
    if (!rate)
        errno = 0x44e;
    g_defaultVblankInterval = interval;
    g_frameRateVblankInterval = interval;
    g_frameVblankInterval = interval;
    return 1;
}

void InitializeFrameTiming() {
    SetFrameRate(30);
    g_frameActive = 1;
    g_frameCounter = 0;
    g_vblankCounter = 0;
    Shenmue_nPauseState = 0;
    g_frameDebugTextEnabled = 0;
    g_frameStatus = 0;
    g_softResetEnabled = 0;
#if SHENMUE_IS_S1
    g_bDebugLog = 0;
    g_framePresentationPermission = -1;
    g_softResetProcessing = 1;
    g_discTrayProcessing = 1;
#endif
}

#if SHENMUE_IS_S1

void ExitBackupStorage() {
    while (buExit()) {
    }
}

void SetSoftResetProcessing(int32_t enabled) {
    g_softResetProcessing = enabled;
}

void SetDiscTrayProcessing(int32_t enabled) {
    g_discTrayProcessing = enabled;
}
#endif

#if SHENMUE_IS_S1

typedef void (*BootExit)(int32_t mode);

void CheckDiscTray() {
    const int32_t driveStatus = gdFsGetDrvStat();
    if (driveStatus != 6 && g_discTrayExitFrames <= 0)
        return;
    if (++g_discTrayExitFrames > 5) {
        BootExit exit;
        pdLcdExit();
        pdLcdInit();
        pdLcdExit();
        ExitBackupStorage();
        syRtcFinish();
        gdFsFinish();
        exit = *((BootExit volatile *)(kBootExitVector));
        exit(1);
    }
}

#else
void CheckDiscTray() {
    if (gdFsGetDrvStat() == 6) {
        syBtExit();
    }
}
#endif

void FrameInterruptCallback() {
    g_vblankCounter = g_vblankCounter + 1;
#if SHENMUE_IS_S1
    if (g_discTrayProcessing)
        CheckDiscTray();
#else
    CheckDiscTray();
#endif
}

void ProcessSoftReset() {
    if (g_softResetEnabled && (g_inputState.slots[0].pressedPriority & 0x800) && (g_inputState.slots[0].held & 0x606) == 0x606) {
        njSetBackColor(0xff000000, 0xff000000, 0xff000000);
        if (g_exitOnSoftReset)
            syBtExit();
        else
            HLib_UpdateTaskQueue(ENUM_VALUE(SystemModule, Audio), 0);
    }
}

void HLib_mainModule(TaskData *unused0) {
     uint32_t elapsed;
     float milliseconds;

#if SHENMUE_IS_S1
    if (g_videoMode == 'P') {
        const int32_t remainder = ((int32_t)(g_frameCounter % 6U));
        if (g_palPresentationOverride) {
            g_framePresentationPermission = remainder;
            if (!remainder && g_palPresentationOverride > 0)
                g_palPresentationOverride = -1;
            if (g_palPresentationOverride < 0)
                g_framePresentationPermission = -1;
        } else if (g_framePresentationPermission < 0) {
            if (!remainder)
                g_framePresentationPermission = 0;
        } else {
            g_framePresentationPermission = remainder;
        }
    } else {
        g_framePresentationPermission = -1;
    }
    if (g_framePresentationPermission) {
#else
    g_frameActive = 1;
#endif
        elapsed = g_previousTimerCount - *((volatile uint32_t *)(kTimerCounterRegister));
        milliseconds = ((float)(elapsed)) / 12.5f;
        g_frameMillisecondsHistory[g_frameCounter & 31] = milliseconds;
        g_frameMilliseconds = milliseconds;
        while (g_vblankCounter < g_previousVblank + g_frameVblankInterval - 1) {
#if SHENMUE_DC_HOST
            s2_host_wait_vblank();
#endif
        }
        GetVertexBufferUsage((&g_vertexBufferUsage[0]));
        CollectSystemMetrics();
        ExecutePeripheralServer();
#if SHEN_AUTO_TEST_ENABLED && SHENMUE_DC_HOST && SHENMUE_IS_S1
        if (NewGameScene()) {
            const int32_t author = CAME_GetAuthorGameState();
            ControlledFrame(g_playerCharacter && g_mapControlTask && g_pControlPadController && g_pControlPadController->blockedCanControl &&
                PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) && (Shenmue_nPauseState & 2) == 0 && (author == 0 || author == 17) &&
                SCNC_GetCurrentActionType() != 1);
        }
#endif
        SubmitFrame();
        SnapshotVertexBufferPointers();
        g_vblankCounter = g_vblankCounter & 0xffff;
        g_previousTimerCount = *((volatile uint32_t *)(kTimerCounterRegister));
        g_previousVblank = g_vblankCounter;
#if SHENMUE_IS_S1
    }
#endif
    UpdateInputsFromInputDevices();
#if SHENMUE_IS_S1
    if (g_framePresentationPermission) {
#endif
        ResetGraphicsWorkspace();
        ProcessDiscFileReads();
        UpdateSoundDriver();
#if SHENMUE_IS_S1
        if (g_softResetProcessing)
            ProcessSoftReset();
    }
#else
    ProcessSoftReset();
#endif
    ++g_frameCounter;
}

#endif
