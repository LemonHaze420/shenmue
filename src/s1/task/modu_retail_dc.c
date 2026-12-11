#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/modu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/ui_state_retail_dc.h"

void shenForceClearCurrentSubtitles(CVWKRuntimeSlot *slot);
extern SHEN_ARRAY(uint32_t, 5, g_saveDataRelated);

void SuppressModuleInput() {
    g_moduleInputSuppressFrames = ((int32_t)(((uint32_t)(g_moduleInputSuppressFrames)) - 1U));
    if (g_moduleInputSuppressFrames < 0) {
        g_moduleInputSuppressFrames = 0;
    } else {
        InputSlot *input = &(g_inputState.slots[0]);
        input->held = 0;
        input->previousHeld = 0;
        input->pressedPriority = 0;
        input->u.rawPressed = 0;
        input->repeatedPresses = 0;
        input->triggers[0] = 0;
        input->triggers[1] = 0;
        input->leftStickX = 0x80;
        input->leftStickY = 0x80;
    }
}

void UpdateModuleInputBookkeeping() {
    const InputSlot *input = &(g_inputState.slots[0]);
    if (input->held & 0xf000U)
        g_moduleInputActivityFlags |= 1U;
    else
        g_moduleInputActivityFlags &= ~1U;
    if (input->held & 0x40U)
        g_moduleInputActivityFlags |= 2U;
    else
        g_moduleInputActivityFlags &= ~2U;
    if (input->held & 0x80U)
        g_moduleInputActivityFlags |= 4U;
    else
        g_moduleInputActivityFlags &= ~4U;
    if (input->leftStickX < 0x7e || input->leftStickX > 0x82 || input->leftStickY < 0x7e || input->leftStickY > 0x82)
        g_moduleInputActivityFlags |= 8U;
    else
        g_moduleInputActivityFlags &= ~8U;
    if (CONV_IsConversationActive())
        g_moduleInputActivityFlags |= 0x10U;
    else
        g_moduleInputActivityFlags &= ~0x10U;
    if (shenGetPlayerGameState() && !GetNotebookHelpOverrideActive() && g_moduleInputActivityFlags) {
        size_t index;
        for (index = 0; index < 4; ++index)
            --g_saveDataRelated[index];
        ++g_saveDataRelated[4];
    }
}

void MarkTaskForDestruction(Task *task);

void MarkTaskChildrenForDestruction(Task *task) {
    if (task) {
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (task->child)
            MarkTaskForDestruction(task->child);
        if (task->nextSibling)
            MarkTaskForDestruction(task->nextSibling);
    }
}

void MarkTaskForDestruction(Task *task) {
    if (task) {
        task->mainTaskCallbackFnPtr = ((TaskCallback)(&HLib_DestroyCurrentTask));
        if (task->child)
            MarkTaskChildrenForDestruction(task->child);
    }
}

void MODU_Callback(TaskData *unused0) {
    SuppressModuleInput();
    UpdateModuleInputBookkeeping();
    if (MAPCTRL_HasPendingModuleTransition()) {
        uint32_t colour;
        SystemModule module;
        module = MAPCTRL_GetPendingModuleTransition(&g_sceneId, &g_areaId, &g_entryPoint);
        shenForceClearCurrentSubtitles(nullptr);
        MarkTaskForDestruction(CurrentTask);
        colour = 0xff000000U;
        if (g_shouldUseTemporaryClearColour && (module == ENUM_VALUE(SystemModule, Map) || module == ENUM_VALUE(SystemModule, Harrier) || module == ENUM_VALUE(SystemModule, HangOn))) {
            colour = ((uint32_t)(g_temporaryClearColour.red)) << 24U | ((uint32_t)(g_temporaryClearColour.green)) << 16U |
                ((uint32_t)(g_temporaryClearColour.blue)) << 8U | g_temporaryClearColour.alpha;
        }
        njSetBackColor(colour, colour, colour);
        HLib_UpdateTaskQueue(module, 0);
    }
    RandomFloat();
    if (g_ctrlInitialized) {
        ++g_moduleFrameCount;
        if (g_playerStats.pages.ctrlInitializedFrameCount != 0xffffffffU)
            ++g_playerStats.pages.ctrlInitializedFrameCount;
    }
}

void MODU_SetActivityFlag(int32_t index) {
    g_moduleInputActivityFlags |= 1 << index;
}

void MODU_ClearActivityFlag(int32_t index) {
    g_moduleInputActivityFlags &= ~(1 << index);
}

uint32_t MODU_GetActivityFlag(int32_t index) {
    return g_moduleInputActivityFlags & (1 << index);
}

#endif
