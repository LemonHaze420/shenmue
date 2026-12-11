#include "s1/subtitles_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

int32_t CVWK_QuerySequenceHold() {
    return 0;
}

#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t GetLoadedSubtitleLanguage() {
    return g_uiLoadedLanguage;
}

void SetLoadedSubtitleLanguage(int32_t language) {
    g_uiLoadedLanguage = language;
}

void AssignReadSubtitleByID(CVWKRuntimeSlot *slot) {
    shenForceClearCurrentSubtitles(slot);
}

void ReadSubtitleByID(Task *scenarioTask, CVWKRuntimeSlot *slot) {
}
#endif

#endif
