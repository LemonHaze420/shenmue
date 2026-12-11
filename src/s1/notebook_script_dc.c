#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/input_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/sond_dc.h"

uint8_t g_notebookSavedHelpToken = 0;
uint8_t g_notebookAdvanceRequested = 0;

void MEMO_RequestClose() {
    if (g_notebookModelWork.draw.model) {
        shenForceClearCurrentSubtitles(nullptr);
        shenExecuteAICACommand(0x5a0U, 4, 0);
        if (g_sceneId == 80)
            SOND_SetNotebookAudioMode(0);
        g_notebookModelWork.state = 8;
        MEMO_Update();
    }
}

void MEMO_BeginScriptSession(uint8_t mode) {
    if (!g_notebookModelWork.task) {
        g_notebookModelWork.task = HLib_EnqueueTaskWithoutParameter(MEMO_ScriptCallback, 15, 0);
        g_notebookManualSession = mode;
        g_notebookSavedHelpToken = ((uint8_t)(UI_GetDefaultHelp(1)));
    }
}

void MEMO_EndScriptSession() {
    if (g_notebookModelWork.task) {
        UI_SICNClearAll();
        MEMO_RequestClose();
        HLib_DestroyTask(g_notebookModelWork.task);
        g_notebookModelWork.task = nullptr;
        g_notebookManualSession = 0;
        UI_SetDefaultHelp(((int8_t)(g_notebookSavedHelpToken)), 0);
    }
}

void MEMO_ScriptCallback(TaskData * unused) {
    if (g_notebookManualSession) {
        g_inputState.slots[0].pressedPriority &= 0xfdffU;
        if (g_inputState.slots[0].pressedPriority & 0x800U) {
            if (!g_notebookAdvanceRequested)
                UI_SICNSetState(12, 1);
            g_notebookAdvanceRequested = 1;
        }
    }
    if (((uint8_t)(MEMO_Update())))
        MEMO_EndScriptSession();
}

void MMTK_ScriptMemoToggle(ScenarioContext *context, void *rawParams) {
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    if (!parameters[0])
        MEMO_BeginScriptSession(((uint8_t)(parameters[1])));
    else if (parameters[0] == 1)
        MEMO_EndScriptSession();
    else if (parameters[0] == 2)
        context->stack->accumulator = g_notebookAdvanceRequested;
}

#endif
