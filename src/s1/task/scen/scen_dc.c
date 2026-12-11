#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/updb_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/player_control_dc.h"
#include "s1/initialization_dc.h"
#include "s1/ui_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/motion_dc.h"
#include <string.h>

SHEN_ARRAY(uint8_t, 128, g_shenmueFlags) = SHEN_ZERO;
ScenarioStepTable g_scenarioStepLut = SHEN_ZERO;
uint32_t g_scenFocusCharacterName = 0;
Vector3 g_scenFocusCharacterPosition = SHEN_ZERO;
int32_t g_generatedCharacterId = 0;
void RunScenRuntimeFrame();

void SCNF_Update(ScenarioFunctionWork *work) {
    g_scenarioFunctionWork = work;
    if (work->active == 1)
        RunScenRuntimeFrame();
}

void RunScenRuntimeFrame() {
    g_scenarioFunctionWork->u.flagBytes[2] &= 0x7fU;
    UpdateScenTaskData();
    if (g_scenarioFunctionWork->u.flagBytes[3] & 0x80U) {
        if (g_scenarioFunctionWork->activeObject) {
            SCNT_Core(g_scenarioFunctionWork->activeObject);
            if (g_scenarioFunctionWork->activeObject && g_scenarioFunctionWork->activeObject->runtimeState < 4) {
                g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
                g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
                g_scenarioFunctionWork->activeObjectName = 0;
                g_scenarioFunctionWork->activeObject = nullptr;
            }
        }
    } else {
        const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
        if (!g_scnfInteractionBlocked && (!active || (!(active->u.runtimeFlagBytes[0] & 0x12U) && !(active->u.runtimeFlagBytes[1] & 8U)))) {
            float distances[32];
            int32_t states[32];
            int32_t selected;
            int32_t index;
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfbU;

            selected = ((int16_t)(SCEN_InteractiveObjects(distances, states)));
            for (index = 0; index < g_scenarioFunctionWork->objectCount; ++index) {
                int16_t offset;
                if (index == selected)
                    continue;
                if (states[index] == 1)
                    states[index] = 2;
                offset = ((int16_t)(index * 0x17c));
                {
ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset));
                SCNF_UpdateObjectActivation(object, states[index], distances[index]);
            
}
}
            if (selected >= 0) {
                const int16_t offset = ((int16_t)(selected * 0x17c));
                ScenRuntimeObject *const object = ((ScenRuntimeObject *)(((SHEN_BYTE *)(g_scenarioFunctionWork->objects)) + offset));
                SCNF_UpdateObjectActivation(object, states[selected], distances[selected]);
            }
        }
        if (g_scenarioFunctionWork->activeObjectName) {
            g_scenFocusCharacterName = g_scenarioFunctionWork->activeObjectName;
            {
Character *const character = CHID_Find(g_scenarioFunctionWork->scenarioTask, g_scenarioFunctionWork->activeObjectName);
            if (character)
                CHAR_GetPosition(character, &g_scenFocusCharacterPosition);
        
}
} else {
            g_scenFocusCharacterName = 0;
        }
        if (g_scenarioFunctionWork->activeObjectName == g_scenarioFunctionWork->previousObjectName && g_scenarioFunctionWork->previousObjectName) {
            SCNT_Core(g_scenarioFunctionWork->activeObject);
        } else {
            g_scenarioFunctionWork->previousObjectName = g_scenarioFunctionWork->activeObjectName;
            g_scntScriptSlots[0].waitOffset = 0;
        }
    }
    if (!(g_scenarioFunctionWork->u.flagBytes[2] & 0x80U))
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xfbU;
}

ScenarioStepValue g_currentScenarioStep = 0.0f;

void ClearScenarioFlags() {
    memset(g_scenarioStepLut.bitFlags64, 0, sizeof(g_scenarioStepLut.bitFlags64));
    memset(g_shenmueFlags, 0, sizeof(g_shenmueFlags));
    memset(g_scenarioStepLut.steps, 0, sizeof(g_scenarioStepLut.steps));
}

ScenarioStepValue SCEN_GetCurrentScenarioStep() noexcept {
    return g_currentScenarioStep;
}

void SCEN_SetCurrentScenarioStep(ScenarioStepValue step) noexcept {
    if (g_currentScenarioStep > step)
        RequestStep(step);
    g_currentScenarioStep = step;
}

void SCEN_GetFlagTablePointers(ScenarioFlagTables *tables) {
    tables->localFlagBits = g_scenarioStepLut.bitFlags64;
    tables->globalFlagBits = (&g_shenmueFlags[0]);
    tables->counters = g_scenarioStepLut.steps;
}

bool GetFlag(int32_t flag) {
    ScenarioFlagTables tables;
    SCEN_GetFlagTablePointers(&tables);
    if (flag < 0x400)
        return (tables.globalFlagBits[flag >> 3] & (1U << (((uint32_t)(flag)) & 7U))) != 0;
    return false;
}

#endif
