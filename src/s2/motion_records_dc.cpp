#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/motion_registry_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/model_dc.hpp"
#include "s2/motion_stream_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/hand_dc.hpp"
#include <cstring>

namespace shenmue {
namespace s2 {

// @verified - d
const std::byte *MOTN_FindAnimationExtraRecord(std::uint16_t animationId, std::uint32_t tag) {
    const std::byte *record = MOTN_GetMarkerData(animationId);
    if (!record)
        return 0;
    record += 12;
    while (static_cast<std::uint8_t>(*record) != tag) {
        const std::uint8_t type = static_cast<std::uint8_t>(*record);
        if (!type || type == 8)
            return 0;
        record += motionCommandWidths[static_cast<std::uint8_t>(*record)];
    }
    return record;
}

// @verified - d
std::int32_t MOTN_GetFootstepAttributes(std::uint16_t animationId, std::uint8_t *attributes) {
    const std::byte *record = MOTN_FindAnimationExtraRecord(animationId, 20);
    if (!record)
        return -1;
    ++record;
    attributes[0] = static_cast<std::uint8_t>(*record++);
    attributes[1] = static_cast<std::uint8_t>(*record++);
    attributes[2] = static_cast<std::uint8_t>(*record);
    return 0;
}

// @verified - d
std::uint16_t MOTN_GetLoopFrame(std::uint16_t animation) {
    const std::byte *record = MOTN_FindAnimationExtraRecord(animation, 1);
    if (!record)
        return 0;
    record += 2;
    return *reinterpret_cast<const std::uint16_t *>(record);
}

// @verified - d
std::uint32_t MOTN_GetLeadFootFlag(std::uint16_t animationId) {
    if (MOTN_FindAnimationExtraRecord(animationId, 19))
        return 0x20U;
    return 0U;
}

bool MOTN_HasHoldCommand(std::uint16_t animation) {
    if (MOTN_FindAnimationExtraRecord(animation, 24))
        return true;
    return false;
}

std::int32_t MOTN_IsEndlessMotion(std::uint16_t animation) {
    if (!animation)
        return 0;
    const MotnAnimationHeader *const header = MOTN_GetDataForAnimId(animation);
    if (!header || reinterpret_cast<const std::uint16_t *>(header)[1] != 0xFFFFU)
        return 0;
    return 1;
}

} // namespace s2
} // namespace shenmue

#endif
