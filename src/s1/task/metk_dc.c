#include "shenmue_dc.h"
#define NOTEBOOK_TASK_STATE_VALUE(name) name

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/metk_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/player_control_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/initialization_dc.h"

PadCaptureEntry *g_notebookPadEntry[2] = {nullptr, nullptr};
int32_t g_notebookLinesHidden = 0;
extern int8_t g_notebookSavedHelpToken;

uint8_t UI_ICONSystemMenuAllowed();

void METK_Callback(TaskData *unused0) {
    if (g_notebookScriptSession && ((uint8_t)(ProcessNotebookStates())))
        shenEndNotebook();
}

void MMTK_Callback(TaskData *unused0) {
    g_notebookPadEntry[0] = AllocateClearedPADCEntry();
    g_notebookManualSession = 0;
    HLib_SetCurrentTaskMainCallback(MMTK_Callback_0);
}

void UpdateJinguruSoundAndUIState() {
    if (GetNotebookHelpOverrideActive())
        g_notebookJinglePending = 0;
    if ((((int16_t)(CAME_GetOverrideActive())) || ShouldRun()) && !SCNF_GetConversationBusyFlags() && g_notebookJinglePending) {
        g_notebookJingleDelayFrames = ((int32_t)(((uint32_t)(g_notebookJingleDelayFrames)) + 1U));
        if (g_notebookJingleDelayFrames > 3) {
            g_notebookJinglePending = 0;
            g_notebookJingleSubtitle = CVWK_OpenVoiceWithFlags("JINGURU03", 1);
            EnqueueSICN(((uint16_t)(UI_SICNQuery(0) | 0x200U)), 1);
        }
    }
}

void MMTK_ResetForEnqueue() {
    NotebookWork *work;
    g_notebookLinesHidden = 0;
    work = &(g_notebookWork);
    work->state = NOTEBOOK_TASK_STATE_VALUE(InactiveClosed);
    work->drawEnabled = 0;
    work->modelOwner = nullptr;
    work->draw.model = nullptr;
    work->cover = nullptr;
    work->leftStack = nullptr;
    work->turningPage = nullptr;
    work->rightStack = nullptr;
    work->finalRotation.z = 0.0f;
    work->curlFrameLimit = 8;
    work->open = 0;
    work->finalRotation.x = 0.0f;
    work->draw.lightColour.x = 2.0f;
    work->draw.lightColour.y = 2.0f;
    work->draw.lightColour.z = 2.0f;
    work->draw.lightColour.w = 2.0f;
    work->draw.lightYaw = 0;
    g_notebookSpread = 0;
    g_notebookScriptSession = 0;
    g_notebookRepeatedInput = 0;
    g_notebookHelpOverrideActive = 0;
    if (g_notebookPersistenceWord)
        Notebook_UpdateLastEntryPage(g_notebookPersistenceWord);
    g_notebookRefreshPages = 0;
}

bool EnqueueMETK() {
    MMTK_ResetForEnqueue();
    HLib_EnqueueTaskWithoutParameter(MMTK_Callback, 14, 0);
    return HLib_EnqueueTaskWithoutParameter(METK_Callback, 15, 0) != nullptr;
}

void MMTK_Callback_0(TaskData *unused0) {
    UpdateJinguruSoundAndUIState();
    switch (g_notebookManualSession) {
    case 0:
        if (UI_ICONSystemMenuAllowed() && (PADC_GetInput(MAPCTRL_GetPadCaptureEntry())->pressedPriority & 4U)) {
            shenExecuteAICACommand(0x400ab, 0, 0);
            if (!PADC_IsEntryCaptured(g_notebookPadEntry[0]))
                g_notebookPadEntry[1] = shenUpdateInputsInto(g_notebookPadEntry[0]);
            g_notebookManualSession = 1;
            g_notebookSavedHelpToken = ((int8_t)(UI_GetDefaultHelp(1)));
            g_notebookHelpOverrideActive = 1;
        }
        break;
    case 1:
        if (((uint8_t)(ProcessNotebookStates()))) {
            g_notebookHelpOverrideActive = 0;
            if (PADC_IsEntryCaptured(g_notebookPadEntry[0]))
                shenUpdateInputsInto(g_notebookPadEntry[1]);
            g_notebookManualSession = 0;
            UI_SetDefaultHelp(g_notebookSavedHelpToken, 0);
        }
        break;
    }
    if (g_notebookHelpOverrideActive && ((uint8_t)(ryoGetControlMode())) == 2)
        CHAR_SetDisplacementHandled(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, 1);
}

#endif
