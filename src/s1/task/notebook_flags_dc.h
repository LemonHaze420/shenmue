#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_NOTEBOOK_FLAGS_DC_HPP)
#define SHENMUE_S1_TASK_NOTEBOOK_FLAGS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/flags_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "s1/task/mmtk_notebook_flags_dc.inc"

SHEN_INLINE constexpr uint16_t kEnglishUnusedFlagSlots[20] = {
    66, 195, 197, 232, 359, 481, 573, 610, 611, 647, 665, 859, 860, 922, 977, 978, 1112, 1192, 1236, 1266};

extern const uint16_t kEnglishFlagTable[9 * 143];
extern const uint16_t kJapaneseFlagTable[9 * 143];
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
extern const SHEN_ARRAY(uint16_t, 9 * 183, kDisabledFlagTable);
#else
extern const SHEN_ARRAY(uint16_t, 27, kDisabledFlagTable);
#endif

#endif

#endif
