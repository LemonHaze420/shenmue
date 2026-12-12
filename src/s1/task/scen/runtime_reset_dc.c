#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/initialization_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/debug_print_dc.h"

#include <string.h>

void ResetScenScriptRuntimeState_s1() {
    ScenRuntimeObject *object;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0x7fU;
    g_scenarioFunctionWork->u.flagBytes[2] &= 0xbfU;
    g_scenarioFunctionWork->activeObjectName = 0;
    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
    object = g_scenarioFunctionWork->activeObject;
    if (object) {
        g_scenarioFunctionWork->activeObject = nullptr;
        if (!ShouldRun())
            SCNF_RestorePlayerControl();
        SCNF_RestorePadContext();
        FinalizeScenRuntimeObject_s1(object);
        object->name = 0;
    }
}

#endif
