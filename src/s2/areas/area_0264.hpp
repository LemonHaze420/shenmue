#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/numeric_event_dc.h"
#define AREA_0264_AREA SHEN_NAME4('0', '2', '6', '4')
#define AREA_0264_CHN_ SHEN_NAME4('C', 'H', 'N', '_')
#define AREA_0264_A520 SHEN_NAME4('a', '5', '2', '0')
#define AREA_0264_ANP1 SHEN_NAME4('A', 'N', 'P', '1')
#define AREA_0264_SIK_ SHEN_NAME4('S', 'I', 'K', '_')
#define AREA_0264_SZY_ SHEN_NAME4('S', 'Z', 'Y', '_')
#define AREA_0264_TKY_ SHEN_NAME4('T', 'K', 'Y', '_')
#define AREA_AUTHOR_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define AREA_0264_CONVERSATION "0264"
#else

#include "s2/area_event.hpp"
#include "s2/areas/numeric_event.hpp"

namespace shenmue::s2::areas {

inline constexpr shen_name AREA_0264_AREA{SHEN_NAME(0264)};
inline constexpr shen_name AREA_0264_CHN_{SHEN_NAME(CHN_)};
inline constexpr shen_name AREA_0264_A520{SHEN_NAME(a520)};
inline constexpr shen_name AREA_0264_ANP1{SHEN_NAME(ANP1)};
inline constexpr shen_name AREA_0264_SIK_{SHEN_NAME(SIK_)};
inline constexpr shen_name AREA_0264_SZY_{SHEN_NAME(SZY_)};
inline constexpr shen_name AREA_0264_TKY_{SHEN_NAME(TKY_)};
inline constexpr shen_name AREA_0264_0308{SHEN_NAME(0308)};
inline constexpr shen_name AREA_0264_CHARACTERS[]{AREA_0264_CHN_, AREA_AUTHOR_INVALID};
inline constexpr char AREA_0264_MOTION[] = "0264A.MOT", AREA_0264_CONVERSATION[] = "0264";

extern const ScriptAreaDefinition area0264ScriptDefinition;

} // namespace shenmue::s2::areas

#endif
