#include "shenmue_dc.h"
#include "s1/task/paus_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/input_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/effe_registry_dc.h"
#include "s1/task/effe_weather_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/esop_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/ui_state_retail_dc.h"

Task *g_pauseTask = nullptr;
int32_t g_pauseFrameAdvanceState = 0;
int32_t g_pauseFrameAdvanceDebugState = 0;

void PAUS_SetFreeState() {
    Shenmue_nPauseState |= PAUSE_STATE_FREE;
}

void PAUS_ClearFreeState() {
    Shenmue_nPauseState &= ~PAUSE_STATE_FREE;
}

uint8_t PAUS_GetMenuPauseState() {
    return ((uint8_t)(Shenmue_nPauseState)) & PAUSE_STATE_PAUSED;
}

bool GetInputStateForHelp() {
    if (!SCNC_GetCurrentActionType())
        return true;
    if (g_sceneId == 80) {
        char area[5];
        uint32_t areaId;
        char *source;
        source = ((char *)(&areaId));
        *((uint32_t *)(source)) = g_areaId;
        area[0] = source[0];
        area[1] = source[1];
        area[2] = 0;
        if (!SIMM_CompareNames(area, "HG"))
            return true;
    }
    return false;
}

void PAUS_Init() {
    g_pauseFrameAdvanceDebugState = 0;
    g_pauseFrameAdvanceState = 0;
    g_pauseTask = HLib_EnqueueTaskWithParameter(PAUS_Callback, 15, 2, 4);
    Shenmue_nPauseState = PAUSE_STATE_INIT | PAUSE_STATE_FREE;
}

void PAUS_Callback(TaskData *unused) {
    const int32_t previousState = Shenmue_nPauseState;
    if (g_pauseFrameAdvanceState < 0)
        g_pauseFrameAdvanceState = 0;
    if (g_inputState.slots[0].pressedPriority & 0x0800U)
        g_pauseFrameAdvanceState = 1;
    if (g_pauseFrameAdvanceState && g_framePresentationPermission <= 0)
        g_pauseFrameAdvanceState = -1;
    if (g_pauseFrameAdvanceDebugState < 0)
        g_pauseFrameAdvanceDebugState = 0;
    if (g_inputState.slots[1].pressedPriority & 0x0800U)
        g_pauseFrameAdvanceDebugState = 1;
    if (g_pauseFrameAdvanceDebugState && g_framePresentationPermission <= 0)
        g_pauseFrameAdvanceDebugState = -1;

    if (Shenmue_nPauseState & 0x0e) {
        if (!(Shenmue_nPauseState & PAUSE_STATE_HIDE_HELP)) {
            if (g_inputState.slots[0].held == 6)
                Shenmue_nPauseState |= PAUSE_STATE_HIDE_HELP;
        } else if (g_inputState.slots[0].pressedPriority & 0xf6c6U) {
            Shenmue_nPauseState &= ~PAUSE_STATE_HIDE_HELP;
        }
        if ((Shenmue_nPauseState & PAUSE_STATE_FREE) || g_pauseFrameAdvanceState < 0) {
            Shenmue_nPauseState &= ~0x1e;
            if (!(Shenmue_nPauseState & PAUSE_STATE_AUDIO_PAUSED)) {
                HLib_UnpauseTaskEnqueue();
                SCNF_SetPaused(0);
                EFFE_SetScriptPaused(0);
                SOND_SetPaused(false);
                CVWK_SetAudioPauseState(false);
                EFFE_SetPaused(0);
            }
        }
    } else {
        if (GetInputStateForHelp() && !(Shenmue_nPauseState & PAUSE_STATE_FREE) && g_pauseFrameAdvanceState < 0) {
            Shenmue_nPauseState |= PAUSE_STATE_PAUSED;
            if (!(Shenmue_nPauseState & PAUSE_STATE_AUDIO_PAUSED)) {
                HLib_PauseTaskRangeExecution(3, 12);
                SCNF_SetPaused(1);
                EFFE_SetScriptPaused(1);
                SOND_SetPaused(true);
                CVWK_SetAudioPauseState(true);
                EFFE_SetPaused(1);
            }
        }
        if (!(Shenmue_nPauseState & PAUSE_STATE_PAUSED)) {
            if (Shenmue_nPauseState & PAUSE_STATE_AUDIO_PAUSED) {
                if (!((uint8_t)(ESOP_IsActive())) && !SAVE_GetDisplayModuleState()) {
                    Shenmue_nPauseState &= ~PAUSE_STATE_AUDIO_PAUSED;
                    HLib_UnpauseTaskEnqueue();
                    SCNF_SetPaused(0);
                    EFFE_SetScriptPaused(0);
                    SOND_SetPaused(false);
                    CVWK_SetAudioPauseState(false);
                    EFFE_SetPaused(0);
                }
            } else if (g_sceneId != 80 && (((uint8_t)(ESOP_IsActive())) || SAVE_GetDisplayModuleState())) {
                Shenmue_nPauseState |= PAUSE_STATE_AUDIO_PAUSED;
                HLib_PauseTaskRangeExecution(3, 12);
                SCNF_SetPaused(1);
                EFFE_SetScriptPaused(1);
                SOND_SetPaused(true);
                CVWK_SetAudioPauseState(true);
                EFFE_SetPaused(1);
            }
        }
    }
    if (previousState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED)) {
        int32_t index;
        Task *const previousTask = CurrentTask;
        for (index = 0; index < g_renderCallbackCount; ++index) {
            const int16_t offset = ((int16_t)(((uint32_t)(index)) * sizeof(RenderCallbackEntry)));
            RenderCallbackEntry *entry = ((RenderCallbackEntry *)(((SHEN_BYTE *)(g_renderCallbacks)) + offset));
            CurrentTask = entry->task;
            if (entry->callback)
                entry->callback(entry->parameter);
        }
        CurrentTask = previousTask;
    }
    if (!(Shenmue_nPauseState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED)))
        g_renderCallbackCount = 0;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/ui_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/input_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/effe_registry_dc.h"

#include <string.h>

Task *g_pauseTask = nullptr;
int32_t g_pauseActiveState = 0;
int32_t g_pauseBlinkCounter = 0;
int32_t g_pauseTemporaryMessageFrames = 0;
const char *g_pauseTemporaryMessage = nullptr;

int32_t SCNC_GetCurrentActionType();
void SCNF_SetPaused(int32_t paused);
void SOND_SetPaused(bool paused);
void EFFE_SetPaused(int32_t paused);

void PAUS_SetFreeState() {
    g_pauseActiveState |= PAUSE_STATE_FREE;
}

void PAUS_ClearFreeState() {
    g_pauseActiveState &= ~PAUSE_STATE_FREE;
}

uint8_t PAUS_GetMenuPauseState() {
    return ((uint8_t)(g_pauseActiveState)) & PAUSE_STATE_PAUSED;
}

void PAUS_Init() {
    g_pauseTask = HLib_EnqueueTaskWithParameter(PAUS_Callback, 15, 2, 4);
    g_pauseActiveState = 1;
    if (g_sceneId == 80)
        g_pauseActiveState = 0x21;
}

bool GetInputStateForHelp() {
    if (!SCNC_GetCurrentActionType())
        return true;
    if (g_sceneId == 80) {
        char area[5] = {0};
    area[0] = ((char)(g_areaId));
    area[1] = ((char)(g_areaId >> 8));
    area[2] = ((char)(g_areaId >> 16));
    area[3] = ((char)(g_areaId >> 24));
    area[4] = 0;
        if (!SIMM_CompareNames(area, "HGRF") || !SIMM_CompareNames(area, "HGYF") || !SIMM_CompareNames(area, "HGMF") || !SIMM_CompareNames(area, "HGSF"))
            return true;
    }
    return false;
}

void PAUS_Callback(TaskData * unused) {
    const int32_t previousState = g_pauseActiveState;
    if (previousState & 0x0e) {
        if (!(previousState & 0x10)) {
            g_pauseBlinkCounter = (g_pauseBlinkCounter + 1) & 31;
            if (g_inputState.slots[0].held == 6)
                g_pauseActiveState |= 0x10;
        }
        if ((g_pauseActiveState & 0x20) || (g_inputState.slots[0].pressedPriority & 0x800)) {
            g_pauseActiveState &= ~0x1e;
            if (!(g_pauseActiveState & 0x100)) {
                HLib_UnpauseTaskEnqueue();
                SCNF_SetPaused(0);
                EFFE_SetScriptPaused(0);
                SOND_SetPaused(false);
                CVWK_SetAudioPauseState(false);
                EFFE_SetPaused(0);
            }
        }
    } else {
        if (GetInputStateForHelp() && !(g_pauseActiveState & 0x20) && (g_inputState.slots[0].pressedPriority & 0x800)) {
            g_pauseActiveState |= 2;
            if (!(g_pauseActiveState & 0x100)) {
                HLib_PauseTaskRangeExecution(3, 12);
                g_pauseBlinkCounter = 0;
                SCNF_SetPaused(1);
                EFFE_SetScriptPaused(1);
                SOND_SetPaused(true);
                CVWK_SetAudioPauseState(true);
                EFFE_SetPaused(1);
            }
        }
        if (!(g_pauseActiveState & 2)) {
            if (g_pauseActiveState & 0x100) {
                if (UI_GetInputMode() == 7) {
                    g_pauseActiveState &= ~0x100;
                    HLib_UnpauseTaskEnqueue();
                    SCNF_SetPaused(0);
                    EFFE_SetScriptPaused(0);
                    SOND_SetPaused(false);
                    CVWK_SetAudioPauseState(false);
                    EFFE_SetPaused(0);
                }
            } else if (g_sceneId != 80 && UI_GetInputMode() == 0) {
                g_pauseActiveState |= 0x100;
                HLib_PauseTaskRangeExecution(3, 12);
                g_pauseBlinkCounter = 0;
                SCNF_SetPaused(1);
                EFFE_SetScriptPaused(1);
                SOND_SetPaused(true);
                CVWK_SetAudioPauseState(true);
                EFFE_SetPaused(1);
            }
        }
    }
    if (previousState & 0x102) {
        int32_t index;
        Task *const previousTask = CurrentTask;
        for (index = 0; index < g_renderCallbackCount; ++index) {
            RenderCallbackEntry *entry = &(g_renderCallbacks[index]);
            CurrentTask = entry->task;
            entry->callback(entry->parameter);
        }
        CurrentTask = previousTask;
    }
    if (!(g_pauseActiveState & 0x102))
        g_renderCallbackCount = 0;
    if (g_pauseTemporaryMessageFrames) {
        --g_pauseTemporaryMessageFrames;
        PrintText(25 - ((int32_t)(strlen(g_pauseTemporaryMessage))), 4, g_pauseTemporaryMessage);
    }
}

#endif
