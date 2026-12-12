#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <stddef.h>

#ifdef __cplusplus
namespace shenmue {
namespace s2 {
#endif

typedef struct ConditionalMemoLine {
    long flags[2];
    const char *text[2];
    const char *ruby[2];
} ConditionalMemoLine;
typedef char Layout_memo_flags_dc_0[(sizeof(ConditionalMemoLine) == 24) ? 1 : -1];
typedef char Layout_memo_flags_dc_1[(offsetof(ConditionalMemoLine, text) == 8) ? 1 : -1];
typedef char Layout_memo_flags_dc_2[(offsetof(ConditionalMemoLine, ruby) == 16) ? 1 : -1];

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US)
#ifdef __cplusplus
struct MemoPageState {
    std::int16_t selectedPage, latestPage, savedFlag;
    std::uint16_t requestFlags;
    std::int32_t category;
    std::uint32_t categoryMask;
};
typedef char MemoPageStateSizeCheck[sizeof(MemoPageState) == 0x10 ? 1 : -1];
extern MemoPageState *g_memoPageState;
extern "C" {
#endif
extern const short memoLineFlags[135][10];
extern const ConditionalMemoLine conditionalMemoLines[45];
#ifdef __cplusplus
}
#endif
#else
extern const short memoLineFlags[146][10];
extern const ConditionalMemoLine conditionalMemoLines[14];
#endif

#ifdef __cplusplus
} // namespace s2
} // namespace shenmue
#endif

#endif
