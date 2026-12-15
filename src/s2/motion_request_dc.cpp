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
std::int32_t GetMotionFrameCount(std::uint16_t animation) {
    if (!animation)
        return 0;
    const MotnAnimationHeader *const data = MOTN_GetDataForAnimId(animation);
    if (!data)
        return 0;
    return data->frameCount;
}

// @verified - d
bool mtwkRequestMotion(MotionWork *work, std::int32_t motion, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    if (work && index < 5) {
        work->queuedMotionId[index] = motion;
        if (index && (work->regionFlags[index] & 0x800U))
            work->regionFlags[index] &= 0xf7ffU;
        return true;
    }
    return false;
}

} // namespace s2
} // namespace shenmue

#endif
