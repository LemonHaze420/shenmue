#pragma once

#include "s2/motion_work_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

namespace shenmue {
namespace s2 {

inline IKRig &FrameRig(MotionWork *work) {
    return reinterpret_cast<MotionWorkBindings *>(work)->rig;
}
inline const IKRig &FrameRig(const MotionWork *work) {
    return reinterpret_cast<const MotionWorkBindings *>(work)->rig;
}

static const float motionFrameSeconds = 0.033333335f;

} // namespace s2
} // namespace shenmue

#endif
