#pragma once

#include "enhancements/misc_mods.hpp"

#if SHENMUE_MODS_ENABLED
namespace shenmue::mods {
bool DrawNotebookPage(std::uint32_t target, const char *text, float margin, float top, float lineHeight);

struct LoadingScreen {
    std::array<std::uint32_t, SHENMUE_IS_S1 ? 30 : 36> digits{};
    std::uint32_t title{}, label{}, floorTitle{};
    int year, month, day, week, hour, minute;
    int floor;
    std::uint32_t flags;
};
void PrepareLoadingScreen(std::span<const std::int32_t> digits, int title, int label, int year, int month, int day, int week, int hour, int minute,
    int floorTitle = -1, int floor = 0, std::uint32_t flags = 0);
void ReleaseLoadingScreen();
bool DrawLoadingScreen(nk_context &context, float background, float opacity, float label);
} // namespace shenmue::mods
#endif
