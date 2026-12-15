#include "s2/face_controller_dc.hpp"
#include "s2/event_matrix_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "common/matrix_stack.hpp"
#include "platform/dc/runtime_arithmetic.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/motion_work_dc.hpp"
#include <cmath>
#include <cstring>

namespace shenmue {
namespace s2 {

void SetCharacterEyelidPitch(Character *character, float pitch);

Vector3 g_facialFocusTarget = {};

std::uint16_t g_facialFocusId = 0;

// @verified - d
void SetFacialEyelidPitch(FacialModelData &face, float pitch) {
    face.shapeCoefficients[29] = pitch * 0.7f;
    if (face.eyelid0Mode) {
        const float duration = face.eyelidDuration == 0 ? 0.0f : static_cast<float>(face.eyelidDuration);
        if (!(face.flags & 0x600U))
            PrepareOuterEyelids(face, duration, face.eyelid0OuterWeight, face.eyelid1OuterWeight);
    }
}

} // namespace s2
} // namespace shenmue

#endif
