#include "s2/memo_flags_dc.hpp"

#if defined(SHENMUE_TARGET_S2_DC_JP_1001) || defined(SHENMUE_TARGET_S2_DC_US)
const short memoLineFlags[135][10] = {
#include "s2/memo_page_flags.inl"
};

const ConditionalMemoLine conditionalMemoLines[45] = {
#include "s2/memo_conditional_lines.inl"
};
#endif
