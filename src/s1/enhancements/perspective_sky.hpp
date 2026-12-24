#pragma once

#include <array>

namespace shenmue::s1 {
inline constexpr unsigned kPerspectiveSkyColumns = 32, kPerspectiveSkyRows = 16;
inline constexpr float kSkyYawToPixels = .058597326f;
inline constexpr float kSkyVerticalProjection = 8523;
inline constexpr float kSkyVerticalPixels = (1048591.0f / kSkyVerticalProjection) * .00045775712f;

using SkyMatrix = std::array<float, 16>;

struct PerspectiveSkyConstants {
    SkyMatrix clipFromWorld;
    std::array<float, 4> scroll, bands, options;
    std::array<std::array<float, 4>, 4> cloud;
    std::array<float, 4> shownUpper, incomingUpper;
};

bool ReadPerspectiveSkyCamera(SkyMatrix &projection, SkyMatrix &view);
bool DrawPerspectiveSky(const SkyMatrix &projection, const SkyMatrix &view);
void ReleasePerspectiveSky();
} // namespace shenmue::s1
