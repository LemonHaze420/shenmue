#include "s2/face_controller_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/runtime_arithmetic.hpp"
#include "platform/dc/sdk.hpp"
#include <cmath>

namespace shenmue {
namespace s2 {

// @verified - d
void InterpolateFacialGroup(FacialMorphVertex *vertex, std::int32_t count, float amount) {
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        float *position = &vertex->position->x;
        float *start = &vertex->start.x;
        float *target = &vertex->target.x;
        *position = (*target - *start) * amount + *start;
        ++target;
        ++position;
        ++start;
        *position = (*target - *start) * amount + *start;
        ++target;
        ++position;
        ++start;
        *position = (*target - *start) * amount + *start;
        *reinterpret_cast<std::uint32_t *>(&vertex->position->x) |= 1U;
    }
}

// @verified - d
void InterpolateFacialGroup(FacialMorphVertex *vertex, std::int32_t count, std::int32_t frame, std::int32_t duration) {
    if (!duration)
        return;
    const float sine = dc::sdk::njSin((frame << 16) / duration);
    float amount = static_cast<float>(frame) / static_cast<float>(duration);
    amount -= sine * 0.1f;
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        float *position = &vertex->position->x;
        float *start = &vertex->start.x;
        float *target = &vertex->target.x;
        *position = (*target - *start) * amount + *start;
        ++target;
        ++position;
        ++start;
        *position = (*target - *start) * amount + *start;
        ++target;
        ++position;
        ++start;
        *position = (*target - *start) * amount + *start;
        *reinterpret_cast<std::uint32_t *>(&vertex->position->x) |= 1U;
    }
}

// @verified - d
void FinishFacialGroup(FacialMorphVertex *vertex, std::int32_t count) {
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        float *position = &vertex->position->x;
        float *target = &vertex->target.x;
        *position = *target;
        ++position;
        ++target;
        *position = *target;
        ++position;
        ++target;
        *position = *target;
        position = &vertex->start.x;
        target -= 2;
        *position = *target;
        ++position;
        ++target;
        *position = *target;
        ++position;
        ++target;
        *position = *target;
        *reinterpret_cast<std::uint32_t *>(&vertex->position->x) |= 1U;
    }
}

// @verified - d
void InterpolateUpperFace(FacialModelData &face) {
    if (face.flags & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset), face.groups[0].count, face.upperFaceFrame, face.upperFaceDuration);
}

// @verified - d
void FinishUpperFace(FacialModelData &face) {
    if (face.flags & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset), face.groups[0].count);
        face.flags &= ~1U;
    }
}

// @verified - d
void InterpolateLowerFace(FacialModelData &face) {
    if ((face.flags >> 3) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset), face.groups[3].count, face.lowerFaceFrame, face.lowerFaceDuration);
}

// @verified - d
void FinishLowerFace(FacialModelData &face) {
    if ((face.flags >> 3) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset), face.groups[3].count);
        face.flags &= ~8U;
    }
}

// @verified - d
void InterpolateEyelids(FacialModelData &face) {
    if (!face.eyelidDuration)
        return;
    float amount = static_cast<float>(face.eyelidFrame);
    amount /= static_cast<float>(face.eyelidDuration);
    if ((face.flags >> 1) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset), face.groups[1].count, amount);
    if ((face.flags >> 2) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset), face.groups[2].count, amount);
    if ((face.flags >> 4) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[4].offset), face.groups[4].count, amount);
    if ((face.flags >> 5) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[5].offset), face.groups[5].count, amount);
}

// @verified - d
void InterpolateClosingEyelids(FacialModelData &face) {
    if (!face.eyelidDuration)
        return;
    const float sine = dc::sdk::njSin(face.eyelidFrame * 32768 / face.eyelidDuration);
    float amount = static_cast<float>(face.eyelidFrame) / static_cast<float>(face.eyelidDuration);
    amount -= sine * 0.2f;
    if ((face.flags >> 1) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset), face.groups[1].count, amount);
    if ((face.flags >> 2) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset), face.groups[2].count, amount);
    if ((face.flags >> 4) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[4].offset), face.groups[4].count, amount);
    if ((face.flags >> 5) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[5].offset), face.groups[5].count, amount);
}

// @verified - d
void InterpolateOpeningEyelids(FacialModelData &face) {
    if (!face.eyelidDuration)
        return;
    const float sine = dc::sdk::njSin(face.eyelidFrame * 32768 / face.eyelidDuration);
    float amount = static_cast<float>(face.eyelidFrame) / static_cast<float>(face.eyelidDuration);
    amount += sine * 0.2f;
    if ((face.flags >> 1) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset), face.groups[1].count, amount);
    if ((face.flags >> 2) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset), face.groups[2].count, amount);
    if ((face.flags >> 4) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[4].offset), face.groups[4].count, amount);
    if ((face.flags >> 5) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[5].offset), face.groups[5].count, amount);
}

// @verified - d
void FinishEyelids(FacialModelData &face) {
    if ((face.flags >> 1) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset), face.groups[1].count);
        face.flags &= ~0x2U;
    }
    if ((face.flags >> 2) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset), face.groups[2].count);
        face.flags &= ~0x4U;
    }
    if ((face.flags >> 4) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[4].offset), face.groups[4].count);
        face.flags &= ~0x10U;
    }
    if ((face.flags >> 5) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[5].offset), face.groups[5].count);
        face.flags &= ~0x20U;
    }
}

// @verified - d
void InterpolateMouth(FacialModelData &face) {
    if ((face.flags >> 6) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[6].offset), face.groups[6].count, face.mouthFrame, face.mouthDuration);
    if ((face.flags >> 8) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[8].offset), face.groups[8].count, face.mouthFrame, face.mouthDuration);
    if ((face.flags >> 11) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[9].offset), face.groups[9].count, face.mouthFrame, face.mouthDuration);
    if ((face.flags >> 7) & 1U)
        InterpolateFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[7].offset), face.groups[7].count, face.mouthFrame, face.mouthDuration);
}

// @verified - d
void FinishMouth(FacialModelData &face) {
    if ((face.flags >> 6) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[6].offset), face.groups[6].count);
        face.flags &= ~0x40U;
    }
    if ((face.flags >> 8) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[8].offset), face.groups[8].count);
        face.flags &= ~0x100U;
    }
    if ((face.flags >> 11) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[9].offset), face.groups[9].count);
        face.flags &= ~0x800U;
    }
    if ((face.flags >> 7) & 1U) {
        FinishFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[7].offset), face.groups[7].count);
        face.flags &= ~0x80U;
    }
}

// @verified - d
void BeginFacialBlink(FacialModelData &face) {
    if (face.eyelidDuration || face.upperFaceDuration)
        return;
    face.flags |= 0x200U;
    face.flags |= 0x400U;
    face.eyelidFrame = 0;
    face.eyelidDuration = 2;
    PrepareOuterEyelids(face, static_cast<float>(face.eyelidDuration),
                        face.eyelid0OuterWeight > 1.0f ? face.eyelid0OuterWeight : 2.0f - face.eyelid0InnerWeight,
                        face.eyelid1OuterWeight > 1.0f ? face.eyelid1OuterWeight : 2.0f - face.eyelid1InnerWeight);
}

// @verified - d
void BeginFacialBlinkRecovery(FacialModelData &face) {
    face.flags &= ~0x200U;
    face.eyelidFrame = 0;
    face.eyelidDuration = 3;
    const float duration = static_cast<float>(face.eyelidDuration);
    PrepareOuterEyelids(face, duration, face.eyelid0OuterWeight, face.eyelid1OuterWeight);
    PrepareInnerEyelids(face, duration, face.eyelid0InnerWeight, face.eyelid1InnerWeight);
}

// @verified - d
void AdvanceFacialModel(FacialModelData &face) {
    if (face.eyelidDuration) {
        if (face.eyelidFrame < face.eyelidDuration) {
            if (face.eyelidFrame) {
                if ((face.flags >> 9) & 1U) {
                    if ((face.flags >> 10) & 1U)
                        InterpolateClosingEyelids(face);
                    else
                        InterpolateOpeningEyelids(face);
                } else
                    InterpolateEyelids(face);
            }
            ++face.eyelidFrame;
        } else if ((face.flags >> 9) & 1U) {
            if ((face.flags >> 10) & 1U) {
                FinishEyelids(face);
                face.flags &= ~0x400U;
                face.eyelidFrame = 1;
                face.eyelidDuration = 1;
                BeginFacialBlinkRecovery(face);
            }
        } else {
            FinishEyelids(face);
            face.eyelidDuration = 0;
        }
    }
    if (face.upperFaceDuration) {
        if (face.upperFaceFrame < face.upperFaceDuration) {
            if (face.upperFaceFrame)
                InterpolateUpperFace(face);
            ++face.upperFaceFrame;
        } else {
            FinishUpperFace(face);
            face.upperFaceDuration = 0;
        }
    }
    if (face.lowerFaceDuration) {
        if (face.lowerFaceFrame < face.lowerFaceDuration) {
            if (face.lowerFaceFrame)
                InterpolateLowerFace(face);
            ++face.lowerFaceFrame;
        } else {
            FinishLowerFace(face);
            face.lowerFaceDuration = 0;
        }
    }
    if (face.mouthDuration) {
        if (face.mouthFrame < face.mouthDuration) {
            if (face.mouthFrame)
                InterpolateMouth(face);
            ++face.mouthFrame;
        } else {
            FinishMouth(face);
            face.mouthDuration = 0;
        }
    }
}

} // namespace s2
} // namespace shenmue

#endif
