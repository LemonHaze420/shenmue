#include "s2/time_hud_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/camera_state_query_dc.hpp"
#include "s2/camera_spline_dc.hpp"
#include "s2/map_event_character_dc.hpp"
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/player_readiness_dc.hpp"
#include "s2/ui_state_dc.hpp"
#endif

namespace shenmue { namespace s2 {

std::int32_t UpdateCompassAdmission(TimeCompassContext &context) {
    Vector3 position;
    camCtrlGetNextCamPos(&position);
    std::int32_t counter = context.counter;
    const std::uint32_t frame = static_cast<std::uint32_t>(spliGetCurrentFrmCnt());
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const bool controlled = IsPlayerControlEnabled();
#else
    const std::int32_t controlled = IsPlayerControlEnabled();
#endif
    const std::int32_t state = camCtrlGetState();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (controlled && state != 14) {
#else
    if ((controlled && state != 14 && !HasScenarioCharacterControl()) || IsModeBitActive(64)) {
#endif
        if (static_cast<float>(counter) < 45.0f)
            ++counter;
        else
            context.enabled = 1;
    } else if (counter <= 0) {
        context.enabled = 0;
    } else {
        if (!context.previousSearch) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if ((static_cast<std::int32_t>(frame - context.previousFrame) >= 0 ? static_cast<std::int32_t>(frame - context.previousFrame)
                                                                               : static_cast<std::int32_t>(context.previousFrame - frame)) > 2 &&
                static_cast<float>(counter) > 22.5f)
                counter = 22;
#else
            const std::int32_t delta = static_cast<std::int32_t>(frame - context.previousFrame);
            const std::int32_t magnitude = delta < 0 ? static_cast<std::int32_t>(context.previousFrame - frame) : delta;
            if (magnitude > 2 && static_cast<float>(counter) > 22.5f)
                counter = 22;
#endif
        }
        const Vector3 previous = context.previousCameraPosition;
        const float epsilon = 0.00000011920929f;
        if (position.x < epsilon)
            position.x = 0.0f;
        if (position.y < epsilon)
            position.y = 0.0f;
        if (position.z < epsilon)
            position.z = 0.0f;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (state == 9 || state == 14 || authGetLoaded() ||
            (position.x - previous.x < 0.0f ? -(position.x - previous.x) : position.x - previous.x) > epsilon ||
            (position.y - previous.y < 0.0f ? -(position.y - previous.y) : position.y - previous.y) > epsilon ||
            (position.z - previous.z < 0.0f ? -(position.z - previous.z) : position.z - previous.z) > epsilon)
            --counter;
#else
        bool changed = state == 9 || state == 14 || authGetLoaded() != 0;
        if (!changed) {
            const float x = position.x - previous.x;
            changed = (x < 0.0f ? -x : x) > epsilon;
            if (!changed) {
                const float y = position.y - previous.y;
                changed = (y < 0.0f ? -y : y) > epsilon;
                if (!changed) {
                    const float z = position.z - previous.z;
                    changed = (z < 0.0f ? -z : z) > epsilon;
                }
            }
        }
        if (changed)
            --counter;
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    context.previousCameraPosition.x = position.x;
    context.previousCameraPosition.y = position.y;
    context.previousCameraPosition.z = position.z;
#else
    context.previousCameraPosition = position;
#endif
    context.counter = counter;
    context.previousFrame = frame;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    context.previousSearch = controlled ? 1 : 0;
#else
    context.previousSearch = controlled;
#endif
    return context.enabled;
}

} } // namespace shenmue::s2

#endif
