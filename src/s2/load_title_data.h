#pragma once

#include "shenmue.h"

#ifdef __cplusplus
namespace shenmue {
namespace s2 {
#endif

typedef struct LoadTitleEntry {
    const char * SHENMUE_DC_PTR32 key;
    const char * SHENMUE_DC_PTR32 alias;
} LoadTitleEntry;

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#ifdef __cplusplus
extern "C" {
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern const LoadTitleEntry loadTitleEntries[280];
#else
extern const LoadTitleEntry loadTitleEntries[300];
extern const LoadTitleEntry questTitles[4];
#endif
#ifdef __cplusplus
}
#endif
#endif

#ifdef __cplusplus
} // namespace s2
} // namespace shenmue
#endif
