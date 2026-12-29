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
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
#include <smachine.h>
int32_t IsBackupStorageBusy(void);
#endif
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
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
int32_t g_framePresentationPermission = -1;
#endif
int32_t g_palPresentationOverride = 0;
int32_t g_softResetProcessing = 0;
int32_t g_discTrayProcessing = 0;
int32_t g_discTrayExitFrames = 0;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
int32_t g_discTrayIdleFrames = 0;
#endif
#endif

void UpdateSoundDriver() {
    ExecuteAudioMiddleware();
}

int32_t SetFrameRate(uint32_t rate) {
    if (rate > 60)
        return 0;
#if !defined(SHENMUE_S1_SHC) || SHENMUE_DC_HOST
    if (!rate) {
        errno = 0x44e;
        g_frameRateVblankInterval = 0;
    } else
#endif
        g_frameRateVblankInterval = 60 / rate;
    g_defaultVblankInterval = g_frameRateVblankInterval;
    g_frameVblankInterval = g_defaultVblankInterval;
    return 1;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void HLib_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_TARGET_S1_DC_EU)
void SetVideoMode(char value) {
    g_videoMode = value;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
char GetVideoMode2() {
    return g_videoMode;
}
#endif

#if SHENMUE_IS_S1

void SetSoftResetProcessing(int32_t enabled) {
    g_softResetProcessing = enabled;
}

void SetDiscTrayProcessing(int32_t enabled) {
    g_discTrayProcessing = enabled;
}
#endif

void InitializeFrameTiming() {
    SetFrameRate(30);
#if SHENMUE_IS_DEMO
    g_frameActive = 1;
#endif
    g_frameCounter = 0;
    g_vblankCounter = 0;
    Shenmue_nPauseState = 0;
    g_bDebugLog = 0;
    g_softResetEnabled = 0;
#if defined(SHENMUE_TARGET_S1_DC_EU)
    g_palPresentationOverride = 0;
#endif
#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_JP)
    g_framePresentationPermission = -1;
#endif
    g_frameStatus = 0;
#if SHENMUE_IS_S1
    SetSoftResetProcessing(1);
#if defined(SHENMUE_TARGET_S1_DC_EU)
    SetDiscTrayProcessing(0);
#else
    SetDiscTrayProcessing(1);
#endif
#endif
}

#if SHENMUE_IS_DEMO && !SHENMUE_DC_HOST
void pdLcdExit(void);
void gdFsFinish(void);
#endif

#if SHENMUE_IS_S1 || !SHENMUE_DC_HOST
typedef void (*BootExit)(int32_t mode);

static void ReturnToBootMenu() {
    gdFsFinish();
    (*(BootExit volatile *)kBootExitVector)(1);
}
#endif

void CheckDiscTray() {
#if SHENMUE_IS_S1
    if (gdFsGetDrvStat() != 6 && g_discTrayExitFrames <= 0)
        return;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
    ++g_discTrayExitFrames;
    if (!IsBackupStorageBusy())
        ++g_discTrayIdleFrames;
    if (g_discTrayIdleFrames > 5 || g_discTrayExitFrames > 1800) {
#else
    if (++g_discTrayExitFrames > 5) {
#endif
        pdLcdExit();
        pdLcdInit();
        pdLcdExit();
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) && !SHENMUE_DC_HOST
        if (!IsBackupStorageBusy())
#endif
            ExitBackupStorage();
        syRtcFinish();
        ReturnToBootMenu();
    }
#else
    if (gdFsGetDrvStat() == 6) {
#if SHENMUE_DC_HOST
        syBtExit();
#else
        pdLcdExit();
        ReturnToBootMenu();
#endif
    }
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
int32_t IsDiscTrayExitPending() {
    return g_discTrayExitFrames > 0;
}
#endif

void FrameInterruptCallback() {
    ++g_vblankCounter;
#if SHENMUE_IS_S1
    if (g_discTrayProcessing)
        CheckDiscTray();
#else
    CheckDiscTray();
#endif
}

void ProcessSoftReset() {
    const InputSlot *input = &g_inputState.slots[0];
    if (g_softResetEnabled && (input->pressedPriority & 0x800) && (input->held & 0x606) == 0x606) {
        njSetBackColor(0xff000000, 0xff000000, 0xff000000);
        if (g_exitOnSoftReset) {
#if SHENMUE_DC_HOST
            syBtExit();
#else
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            set_imask(15);
            (*(BootExit volatile *)kBootExitVector)(1);
#endif
            pdLcdExit();
#if SHENMUE_IS_S1
            ExitBackupStorage();
            syRtcFinish();
#endif
            ReturnToBootMenu();
#endif
        } else
            HLib_UpdateTaskQueue(ENUM_VALUE(SystemModule, Audio), 0);
    }
}

void HLib_mainModule(TaskData *unused0) {
     uint32_t elapsed;
     float milliseconds;

#if SHENMUE_IS_S1
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#if defined(SHENMUE_TARGET_S1_DC_EU)
    if (g_videoMode != 'P' || g_palPresentationOverride > 0) {
        g_framePresentationPermission = -1;
    } else if (g_palPresentationOverride < 0) {
        g_framePresentationPermission = 0;
        g_palPresentationOverride = 0;
    } else if (g_framePresentationPermission >= 0) {
        g_framePresentationPermission = (g_framePresentationPermission + 1) % 6;
    } else {
        g_framePresentationPermission = -1;
    }
#else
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
#endif
#endif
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
