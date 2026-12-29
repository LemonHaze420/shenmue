#include "s1/task/cstc_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && (SHENMUE_DC_HOST || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE))
#include "s1/input_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/sond_dc.h"

void CSTC_Callback(TaskData *taskData) {
    const InputSlot *input = &(g_inputState.slots[0]);
    const uint32_t previous = input->previousHeld;
    if (((input->held ^ previous) & previous) & kCstcLanguageToggleButton) {
        if (!PAUS_GetMenuPauseState()) {
            SetLoadedSubtitleLanguage(GetLoadedSubtitleLanguage() == 0);
            mmtkRequestPageRefresh();
            shenExecuteAICACommand(kCstcLanguageToggleSoundCommand, 0, 0);
        }
    }
}

#endif
