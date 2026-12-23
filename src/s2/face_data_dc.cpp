#include "shenmue.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/face_data.hpp"
#include "s2/face_controller_dc.hpp"
#include "s2/model_dc.hpp"
#include "common/types.hpp"
namespace shenmue {
namespace s2 {

namespace {

// @verified - d
void ResetFacialModelTransitions(FacialModelData &data) {
    data.upperFaceDuration = 0.0f;
    data.lowerFaceDuration = 0.0f;
    data.eyelidDuration = 0.0f;
    data.mouthDuration = 0.0f;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag0 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag1 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag2 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).cheekDirty = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag4 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag5 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag6 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag8 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).mouthInnerDirty = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).flag9 = 0;
    reinterpret_cast<FacialModelFlagBits &>(data.flags).mouthOuterDirty = 0;
    data.expressionScale = 1.0f;
    data.eyelid0OuterWeight = 0.0f;
    data.eyelid1OuterWeight = 0.0f;
    data.eyelid0InnerWeight = 0.0f;
    data.eyelid1InnerWeight = 0.0f;
    data.eyelid0Mode = 1;
    data.eyelid1Mode = 1;
    if (data.shapeCoefficients[11] == 0.0f)
        data.shapeCoefficients[11] = 1.0f;
}

} // namespace

namespace {
void RelocateFacialVertexBuffers(std::byte *vertices, std::uint32_t modelBase, std::int32_t count);
}

// @verified - d
void InitializeFaceResource(void *face) {
    FacialModelData &data = *static_cast<FacialModelData *>(face);
    ResetFacialModelTransitions(data);
    data.signature = SHEN_NAME(FACE);
    data.version = 4;
    data.modelOffset = 0;
    data.reserved14 = 0;
    data.reserved10 = 0;
    data.groups[0].count = 0;
    data.groups[1].count = 0;
    data.groups[2].count = 0;
    data.groups[3].count = 0;
    data.groups[4].count = 0;
    data.groups[5].count = 0;
    data.groups[6].count = 0;
    data.groups[7].count = 0;
    data.groups[8].count = 0;
    data.groups[9].count = 0;
    for (std::int32_t index = 0; index < 6; ++index)
        data.lookLimits[index] = 0;
}

// @verified - d
std::int32_t ParseFaceResource(void *face, void *base) {
    FacialModelData &data = *static_cast<FacialModelData *>(face);
    const std::uint32_t signature = data.signature;
    if (signature != SHEN_NAME(FACE) || data.version != 4)
        return -1;
    ResetFacialModelTransitions(data);

#define RELOCATE_FACE_GROUP(group)                                                                                                                  \
    {                                                                                                                                               \
        const std::uint32_t faceBase = reinterpret_cast<std::uintptr_t>(&data);                                                                     \
        if ((group).count && static_cast<std::uint32_t>((group).offset) < faceBase) {                                                               \
            (group).offset = static_cast<std::int32_t>(faceBase + static_cast<std::uint32_t>((group).offset));                                      \
            RelocateFacialVertexBuffers(reinterpret_cast<std::byte *>((group).offset), reinterpret_cast<std::uintptr_t>(base), (group).count);      \
        }                                                                                                                                           \
    }
    RELOCATE_FACE_GROUP(data.groups[0]);
    RELOCATE_FACE_GROUP(data.groups[1]);
    RELOCATE_FACE_GROUP(data.groups[2]);
    RELOCATE_FACE_GROUP(data.groups[3]);
    RELOCATE_FACE_GROUP(data.groups[4]);
    RELOCATE_FACE_GROUP(data.groups[5]);
    RELOCATE_FACE_GROUP(data.groups[6]);
    RELOCATE_FACE_GROUP(data.groups[7]);
    RELOCATE_FACE_GROUP(data.groups[8]);
    RELOCATE_FACE_GROUP(data.groups[9]);
#undef RELOCATE_FACE_GROUP
    return 0;
}

namespace {

// @verified - d
void RelocateFacialVertexBuffers(std::byte *vertices, std::uint32_t modelBase, std::int32_t count) {
    for (std::int32_t index = 0; index < count; ++index) {
        std::uint32_t &buffer = *reinterpret_cast<std::uint32_t *>(vertices + 0x2c);
        buffer += modelBase;
        vertices += 0x30;
    }
}

} // namespace

} // namespace s2
} // namespace shenmue
#endif
