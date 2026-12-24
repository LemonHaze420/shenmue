#include "s2/load_title_data.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const LoadTitleEntry loadTitleEntries[280] = {
#include "s2/load_title_entries.inl"
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S2
const LoadTitleEntry loadTitleEntries[300] = {
#include "s2/load_title_entries.inl"
};

const LoadTitleEntry questTitles[4] = {
#include "s2/load_title_quest_entries.inl"
};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const int loadTitleEntryCount = sizeof(loadTitleEntries) / sizeof(loadTitleEntries[0]);
#endif
