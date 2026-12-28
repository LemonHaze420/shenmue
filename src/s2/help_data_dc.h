#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define HELP_AREA(a, b, c, d) ((a) | (b) << 8 | (c) << 16 | (d) << 24)

#ifdef __cplusplus
namespace shenmue {
namespace s2 {
extern "C" {
#endif

typedef struct HelpLocationLabel {
    unsigned long area;
    const char *text;
} HelpLocationLabel;

typedef struct HelpFormatButton {
    signed char row;
    unsigned char icon;
    float x;
} HelpFormatButton;

extern const HelpLocationLabel helpLocationLabels[];
extern const char *const helpMacroStrings[26];
extern const char *const helpTopicStrings[];
#if defined(SHENMUE_TARGET_S2_DC_EU)
extern const char *const helpMacroStringsFrench[26];
extern const char *const helpMacroStringsGerman[26];
extern const char *const helpMacroStringsSpanish[26];
#endif

#ifdef __cplusplus
}
} // namespace s2
} // namespace shenmue
#endif

#endif
