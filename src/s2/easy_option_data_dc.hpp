#pragma once

#include "s2/easy_option_state_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue { namespace s2 {

struct EasyOptionCaption {
    std::int8_t first, second;
    std::int16_t size, x, y, condition, value;
};
typedef char EasyOptionCaptionSizeCheck[sizeof(EasyOptionCaption) == 12 ? 1 : -1];
struct EasyOptionLabel { const char *text; std::int8_t width; };
extern "C" {
extern EasyOptionLabel easyOptionLabels[18];
extern const char easyOptionSkipText[];
extern const char *easyOptionDescriptions[4];
extern const char *easyOptionDescriptionLines[6];
}
#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t GetGameLanguage();

extern "C" {
extern EasyOptionLabel easyOptionLabelsDE[18], easyOptionLabelsFR[18], easyOptionLabelsES[18];
extern const char *easyOptionDescriptionsDE[4], *easyOptionDescriptionsFR[4], *easyOptionDescriptionsES[4];
extern const char *easyOptionDescriptionLinesDE[6], *easyOptionDescriptionLinesFR[6], *easyOptionDescriptionLinesES[6];
}

static const EasyOptionLabel *const easyOptionLabelLanguages[4] = {
    easyOptionLabels, easyOptionLabelsDE, easyOptionLabelsFR, easyOptionLabelsES};
static const char *const *const easyOptionDialogueLanguages[4] = {
    easyOptionDescriptions, easyOptionDescriptionsDE, easyOptionDescriptionsFR, easyOptionDescriptionsES};
static const char *const *const easyOptionHelpLanguages[4] = {
    easyOptionDescriptionLines, easyOptionDescriptionLinesDE, easyOptionDescriptionLinesFR, easyOptionDescriptionLinesES};
#endif
static const EasyOptionCaption easyOptionCaptions[10] = {
    {0, -1, 4, 0, 0, 2, 0},
    {1, -1, 4, 0, 44, 2, 1},
    {2, 17, 3, 0, 108, 2, 2},
    {3, 4, 3, 0, 192, 2, 3},
    {10, -1, 6, 200, 44, 4, 0},
    {9, -1, 6, 400, 44, 4, 1},
    {15, -1, 6, 200, 108, 5, 0},
    {16, -1, 6, 400, 108, 5, 1},
    {14, 13, 5, 200, 192, 6, 0},
    {13, 14, 5, 400, 192, 6, 1},
};
static const std::int8_t easyOptionDialogueDescriptionIndices[4][2] = {{0, -1}, {1, 2}, {1, -1}, {3, -1}};
static const std::uint8_t easyOptionDialogueLabels[4] = {6, 5, 8, 7};
static const std::int16_t easyOptionBoxSizes[7][2] = {{568, 80}, {248, 80}, {248, 40}, {200, 80}, {200, 40}, {136, 80}, {136, 40}};

} } // namespace shenmue::s2

#endif
