#include "s2/face_controller_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/sdk.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
std::int32_t BeginNeutralFacialGroup(FacialMorphVertex *vertices, std::int32_t count, float duration) {
    for (std::int32_t index = 0; index < count; ++index, ++vertices) {
        vertices->target.x = vertices->neutral.x;
        vertices->target.y = vertices->neutral.y;
        vertices->target.z = vertices->neutral.z;
        SnapshotFacialTarget(*vertices, duration);
    }
    return 1;
}

// @verified - d
void PrepareFacialMouth(FacialModelData &face, std::int32_t expression, std::int32_t duration, float scale) {
    face.mouthFrame = 0;
    face.mouthDuration = duration;
    const float floatDuration = static_cast<float>(duration);

    switch (static_cast<FacialMouthExpression>(expression)) {
    case FacialMouthExpression_Closed:
        PrepareMouthClosed(face, static_cast<std::int32_t>(floatDuration));
        break;
    case FacialMouthExpression_A:
        PrepareMouthA(face, static_cast<std::int32_t>(floatDuration), scale);
        break;
    case FacialMouthExpression_I:
        PrepareMouthI(face, static_cast<std::int32_t>(floatDuration), scale);
        break;
    case FacialMouthExpression_U:
        PrepareMouthU(face, static_cast<std::int32_t>(floatDuration), scale);
        break;
    case FacialMouthExpression_E:
        PrepareMouthE(face, static_cast<std::int32_t>(floatDuration), scale);
        break;
    case FacialMouthExpression_O:
        PrepareMouthO(face, static_cast<std::int32_t>(floatDuration), scale);
        break;
    case FacialMouthExpression_LeadIn:
        if (face.mouthExpression == static_cast<std::int32_t>(FacialMouthExpression_A) ||
            face.mouthExpression == static_cast<std::int32_t>(FacialMouthExpression_E)) {
            PrepareMouthLeadIn(face, static_cast<std::int32_t>(floatDuration), scale);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        } else if (face.mouthExpression == static_cast<std::int32_t>(FacialMouthExpression_O)) {
            PrepareMouthO(face, static_cast<std::int32_t>(floatDuration), scale * 0.5f);
#endif
        } else {
            const std::uint32_t active =
                BeginNeutralFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[7].offset), face.groups[7].count, floatDuration);
            reinterpret_cast<FacialModelFlagBits &>(face.flags).mouthInnerDirty = active;
        }
        break;
    default:
        break;
    }
    face.mouthExpression = expression;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t IsFacialMouthIdle(const FacialModelData *face) {
    if (face->mouthDuration)
        return 0;
    return 1;
}
#endif

void PrepareBrowTilt(FacialModelData &face, float duration, float elevation, float contraction) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    elevation *= 0.008f;
    contraction *= 0.008f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        if (vertex->neutral.y < 0.0f)
            vertex->target.y = contraction * vertex->weight0 + vertex->neutral.y;
        else
            vertex->target.y = vertex->neutral.y - contraction * vertex->weight0;
        vertex->target.z = vertex->neutral.z + elevation * vertex->weight0;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareCurvedBrows(FacialModelData &face, float duration, float scale) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    const float factor = 1.0f - scale * 0.05f;
    scale *= 0.008f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        vertex->target.y = vertex->neutral.y * factor;
        float curve = dc::sdk::njCos(static_cast<std::int32_t>((1.0f - vertex->weight0) * 36864.0f + 8192.0f));
        curve += 0.3f;
        vertex->target.z = vertex->neutral.z + curve * scale;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareBrowElevation(FacialModelData &face, float duration, float elevation) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        vertex->target.y = vertex->neutral.y;
        vertex->target.z = vertex->neutral.z + elevation;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareInvertedBrowTilt(FacialModelData &face, float duration, float elevation, float contraction) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    elevation *= 0.008f;
    contraction *= 0.008f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        if (vertex->neutral.y < 0.0f)
            vertex->target.y = contraction * vertex->weight0 + vertex->neutral.y;
        else
            vertex->target.y = vertex->neutral.y - contraction * vertex->weight0;
        const float weight = 0.6f - vertex->weight0;
        vertex->target.z = vertex->neutral.z + weight * elevation;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareSuppressedBrowTilt(FacialModelData &face, float duration, float elevation, float contraction) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    elevation *= 0.008f;
    contraction *= 0.008f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        if (vertex->neutral.y < 0.0f)
            vertex->target.y = contraction * vertex->weight0 + vertex->neutral.y;
        else
            vertex->target.y = vertex->neutral.y - contraction * vertex->weight0;
        float weight = 0.6f - vertex->weight0;
        if (weight > 0.0f)
            weight *= 0.3f;
        vertex->target.z = vertex->neutral.z + weight * elevation;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareAsymmetricBrowTilt(FacialModelData &face, float duration, float scale, std::int32_t side) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    scale *= 0.008f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    if (side == 1) {
        for (std::int32_t index = 0; index < count; ++index, ++vertex) {
            vertex->target.x = vertex->neutral.x;
            vertex->target.y = vertex->neutral.y;
            float weight;
            if (vertex->neutral.y < 0.0f) {
                weight = 0.6f - vertex->weight0;
                if (weight > 0.0f)
                    weight *= 0.3f;
                vertex->target.z = vertex->neutral.z + weight * scale;
            } else {
                weight = 0.6f - vertex->weight0;
                vertex->target.z = vertex->neutral.z + weight * scale;
            }
            SnapshotFacialTarget(*vertex, duration);
        }
    } else {
        for (std::int32_t index = 0; index < count; ++index, ++vertex) {
            vertex->target.x = vertex->neutral.x;
            vertex->target.y = vertex->neutral.y;
            float weight;
            if (vertex->neutral.y > 0.0f) {
                weight = 0.6f - vertex->weight0;
                if (weight > 0.0f)
                    weight *= 0.3f;
                vertex->target.z = vertex->neutral.z + weight * scale;
            } else {
                weight = 0.6f - vertex->weight0;
                vertex->target.z = vertex->neutral.z + weight * scale;
            }
            SnapshotFacialTarget(*vertex, duration);
        }
    }
    face.flags |= 1U;
}

void PrepareOneSidedBrow(FacialModelData &face, float duration, float scale) {
    const std::int32_t count = face.groups[0].count;
    if (!count)
        return;
    const float displacement = scale * 0.003f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        const float inverse = 1.0f - vertex->weight0;
        vertex->target.x = vertex->neutral.x;
        vertex->target.y = vertex->neutral.y;
        if (vertex->neutral.y > 0.0f)
            vertex->target.z = vertex->neutral.z - displacement * vertex->weight0;
        else
            vertex->target.z = vertex->neutral.z - (inverse + vertex->weight0) * displacement;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 1U;
}

void PrepareNegativeCheek(FacialModelData &face, float duration, float scale) {
    const std::int32_t count = face.groups[3].count;
    if (!count)
        return;
    const float horizontal = scale * 0.005f;
    const float elevation = scale * 0.001f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        if (vertex->neutral.y < 0.0f) {
            vertex->target.y = vertex->neutral.y - vertex->weight0 * horizontal;
            vertex->target.z = vertex->neutral.z + elevation * vertex->weight0;
        } else {
            vertex->target.y = vertex->neutral.y;
            vertex->target.z = vertex->neutral.z;
        }
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 8U;
}

void PreparePositiveCheek(FacialModelData &face, float duration, float scale) {
    const std::int32_t count = face.groups[3].count;
    if (!count)
        return;
    const float horizontal = scale * 0.005f;
    const float elevation = scale * 0.001f;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset);
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x;
        if (vertex->neutral.y > 0.0f) {
            vertex->target.y = vertex->neutral.y + horizontal * vertex->weight0;
            vertex->target.z = vertex->neutral.z + elevation * vertex->weight0;
        } else {
            vertex->target.y = vertex->neutral.y;
            vertex->target.z = vertex->neutral.z;
        }
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 8U;
}

void PrepareCheekSmile(FacialModelData &face, float duration, float scale) {
    const std::int32_t count = face.groups[3].count;
    if (!count)
        return;
    FacialMorphVertex *vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset);
    float normalScale = scale * 0.005f;
    normalScale *= face.shapeCoefficients[7];
    float elevation = scale * 0.01f;
    elevation *= face.shapeCoefficients[6];
    for (std::int32_t index = 0; index < count; ++index, ++vertex) {
        vertex->target.x = vertex->neutral.x + normalScale * vertex->position[1].x * vertex->weight0;
        vertex->target.y = vertex->neutral.y + normalScale * vertex->position[1].y * vertex->weight0;
        vertex->target.z = vertex->neutral.z + (elevation + normalScale * vertex->position[1].z) * vertex->weight0;
        *reinterpret_cast<std::uint32_t *>(&vertex->target.x) |= 1U;
        SnapshotFacialTarget(*vertex, duration);
    }
    face.flags |= 8U;
}

static void SetOuterFacialEyelidWeights(FacialModelData &face, float duration, float first, float second) {
    if (face.eyelid0Mode) {
        face.eyelid0OuterWeight = first;
        face.eyelid1OuterWeight = second;
        if (!face.eyelidDuration)
            PrepareOuterEyelids(face, duration, first, second);
    }
}

static void SetInnerFacialEyelidWeights(FacialModelData &face, float duration, float first, float second) {
    if (face.eyelid1Mode) {
        face.eyelid0InnerWeight = first;
        face.eyelid1InnerWeight = second;
        if (!face.eyelidDuration)
            PrepareInnerEyelids(face, duration, first, second);
    }
}

void SetOuterEyelidWeights(FacialModelData &face, float duration, float first, float second) {
    if (first == 0.0f && second == 0.0f)
        face.eyelid0Mode = 1;
    else
        face.eyelid0Mode = 0;
    face.eyelid0OuterWeight = first;
    face.eyelid1OuterWeight = second;
    if (!face.eyelidDuration)
        PrepareOuterEyelids(face, duration, first, second);
}

// @verified - d
void SetFacialEyelidPitch(FacialModelData &face, float pitch) {
    face.shapeCoefficients[29] = pitch * 0.7f;
    if (face.eyelid0Mode) {
        const float duration = face.eyelidDuration == 0 ? 0.0f : static_cast<float>(face.eyelidDuration);
        if (!(face.flags & 0x600U))
            PrepareOuterEyelids(face, duration, face.eyelid0OuterWeight, face.eyelid1OuterWeight);
    }
}

void SetInnerEyelidWeights(FacialModelData &face, float duration, float first, float second) {
    if (first == 0.0f && second == 0.0f)
        face.eyelid1Mode = 1;
    else
        face.eyelid1Mode = 0;
    face.eyelid0InnerWeight = first;
    face.eyelid1InnerWeight = second;
    if (!face.eyelidDuration)
        PrepareInnerEyelids(face, duration, first, second);
}

static void StartFacialEyelidTransition(FacialModelData &face) {
    if (!face.eyelidDuration) {
        face.eyelidFrame = face.upperFaceFrame;
        face.eyelidDuration = face.upperFaceDuration;
    }
}

static void ResetUpperFacialEyelids(FacialModelData &face, float duration) {
    face.eyelid0OuterWeight = 0.0f;
    face.eyelid1OuterWeight = 0.0f;
    face.eyelid0InnerWeight = 0.0f;
    face.eyelid1InnerWeight = 0.0f;
    if (!face.eyelidDuration) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        face.eyelidFrame = face.upperFaceFrame;
        face.eyelidDuration = face.upperFaceDuration;
        PrepareOuterEyelids(face, duration, 0.0f, 0.0f);
        PrepareInnerEyelids(face, duration, 0.0f, 0.0f);
#else
        SetOuterFacialEyelidWeights(face, duration, 0.0f, 0.0f);
        SetInnerFacialEyelidWeights(face, duration, 0.0f, 0.0f);
        StartFacialEyelidTransition(face);
#endif
    }
}

// @verified - d
void PrepareUpperFace(FacialModelData &face, std::int32_t expression, std::int32_t duration, float scale) {
    face.upperExpression = expression;
    face.upperFaceFrame = 0;
    face.upperFaceDuration = duration;
    const float frames = static_cast<float>(duration);
    switch (expression) {
    case 0: {
        const std::uint32_t active = BeginNeutralFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[0].offset), face.groups[0].count, frames);
        face.flags = (active & 1U) | (face.flags & ~1U);
        ResetUpperFacialEyelids(face, frames);
        break;
    }
    case 1:
        SetOuterFacialEyelidWeights(face, frames, scale * 0.25f, scale * 0.25f);
        SetInnerFacialEyelidWeights(face, frames, 0.0f, 0.0f);
        StartFacialEyelidTransition(face);
        PrepareBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.2f);
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 22:
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.1f, -scale * 0.1f);
        SetInnerFacialEyelidWeights(face, frames, 0.0f, 0.0f);
        StartFacialEyelidTransition(face);
        PrepareBrowTilt(face, frames, -scale * face.shapeCoefficients[1] * 0.8f, 0.16f);
        break;
#endif
    case 2:
        SetOuterFacialEyelidWeights(face, frames, scale * 0.3f, scale * 0.3f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.3f, scale * 0.3f);
        StartFacialEyelidTransition(face);
        PrepareCurvedBrows(face, frames, scale * face.shapeCoefficients[0]);
        break;
    case 3:
    case 10:
    case 19:
        PrepareInvertedBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.0f);
        SetOuterFacialEyelidWeights(face, frames, scale * 0.1f, scale * 0.1f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.5f, scale * 0.5f);
        StartFacialEyelidTransition(face);
        break;
    case 15:
        PrepareInvertedBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.0f);
        SetOuterFacialEyelidWeights(face, frames, scale * 0.056f, scale * 0.056f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.56f, scale * 0.56f);
        StartFacialEyelidTransition(face);
        break;
    case 4:
        PrepareBrowElevation(face, frames, scale * 0.003f * face.shapeCoefficients[0]);
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.5f, -scale * 0.5f);
        SetInnerFacialEyelidWeights(face, frames, -scale * 0.2f, -scale * 0.2f);
        StartFacialEyelidTransition(face);
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 21:
        PrepareBrowElevation(face, frames, scale * 0.0006f * face.shapeCoefficients[0]);
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.1f, -scale * 0.1f);
        SetInnerFacialEyelidWeights(face, frames, -scale * 0.04f, -scale * 0.04f);
        StartFacialEyelidTransition(face);
        break;
#endif
    case 5:
        PrepareBrowElevation(face, frames, -scale * 0.003f * face.shapeCoefficients[1]);
        SetOuterFacialEyelidWeights(face, frames, scale * 0.2f, scale * 0.2f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.1f, scale * 0.1f);
        StartFacialEyelidTransition(face);
        break;
    case 6:
        SetOuterFacialEyelidWeights(face, duration, scale * 0.8f, scale * 0.25f);
        SetInnerFacialEyelidWeights(face, duration, scale * 0.6f, scale * 0.2f);
        StartFacialEyelidTransition(face);
        PrepareOneSidedBrow(face, duration, scale);
        break;
    case 7:
        PrepareBrowElevation(face, frames, -scale * 0.004f * face.shapeCoefficients[1]);
        SetOuterFacialEyelidWeights(face, frames, scale * 0.2f, scale * 0.2f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.1f, scale * 0.1f);
        StartFacialEyelidTransition(face);
        break;
    case 8:
        PrepareBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.0f);
        SetOuterFacialEyelidWeights(face, frames, scale, scale);
        SetInnerFacialEyelidWeights(face, frames, 0.0f, 0.0f);
        StartFacialEyelidTransition(face);
        break;
    case 9:
        PrepareBrowElevation(face, frames, scale * 0.004f * face.shapeCoefficients[0]);
        SetOuterFacialEyelidWeights(face, frames, scale * 0.5f, scale * 0.5f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.2f, scale * 0.2f);
        StartFacialEyelidTransition(face);
        break;
    case 11:
        SetOuterFacialEyelidWeights(face, duration, scale * 1.1f, scale * 1.1f);
        SetInnerFacialEyelidWeights(face, duration, scale * 1.1f, scale * 1.1f);
        StartFacialEyelidTransition(face);
        PrepareBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.2f);
        break;
    case 12:
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.2f, -scale * 0.2f);
        SetInnerFacialEyelidWeights(face, frames, 0.0f, 0.0f);
        StartFacialEyelidTransition(face);
        PrepareBrowTilt(face, frames, scale * face.shapeCoefficients[0], 0.0f);
        break;
    case 13:
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.1f, -scale * 0.1f);
        SetInnerFacialEyelidWeights(face, frames, 0.1f, 0.1f);
        StartFacialEyelidTransition(face);
        PrepareSuppressedBrowTilt(face, frames, scale * face.shapeCoefficients[0], 0.0f);
        break;
    case 14:
        SetOuterFacialEyelidWeights(face, frames, scale * 0.25f, scale * 0.25f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.8f, scale * 0.8f);
        StartFacialEyelidTransition(face);
        PrepareBrowTilt(face, frames, -scale * face.shapeCoefficients[1], 0.2f);
        break;
    case 16:
        SetOuterFacialEyelidWeights(face, frames, -scale * 0.2f, -scale);
        SetInnerFacialEyelidWeights(face, frames, scale, scale * 0.2f);
        StartFacialEyelidTransition(face);
        PrepareAsymmetricBrowTilt(face, frames, scale * face.shapeCoefficients[0], 0);
        break;
    case 17:
        SetOuterFacialEyelidWeights(face, frames, -scale, -scale * 0.2f);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.2f, scale);
        StartFacialEyelidTransition(face);
        PrepareAsymmetricBrowTilt(face, frames, scale * face.shapeCoefficients[0], 1);
        break;
    case 18:
        SetOuterFacialEyelidWeights(face, frames, -scale, -scale);
        SetInnerFacialEyelidWeights(face, frames, scale * 0.8f, scale * 0.8f);
        StartFacialEyelidTransition(face);
        PrepareSuppressedBrowTilt(face, frames, scale * face.shapeCoefficients[0], 0.0f);
        break;
    case 20:
        SetOuterFacialEyelidWeights(face, duration, scale * 1.1f, scale * 1.1f);
        SetInnerFacialEyelidWeights(face, duration, scale * 1.1f, scale * 1.1f);
        StartFacialEyelidTransition(face);
        PrepareCurvedBrows(face, frames, scale * face.shapeCoefficients[0] * 0.5f);
        break;
    }
}

void PrepareLowerFace(FacialModelData &face, std::int32_t expression, std::int32_t duration, float scale) {
    face.expression = expression;
    face.lowerFaceFrame = 0;
    face.lowerFaceDuration = duration;
    face.expressionScale = scale;
    const float frames = static_cast<float>(duration);
    switch (expression) {
    case 0:
    case 1:
    case 2:
    case 4:
    case 5:
    case 7:
    case 11:
    case 12:
    case 20:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 22:
#endif
    {
        const std::uint32_t active = BeginNeutralFacialGroup(reinterpret_cast<FacialMorphVertex *>(face.groups[3].offset), face.groups[3].count, frames);
        reinterpret_cast<FacialModelFlagBits &>(face.flags).cheekDirty = active;
        break;
    }
    case 3:
    case 10:
    case 15:
    case 19:
        PrepareCheekSmile(face, frames, scale);
        break;
    case 8:
    case 9:
        PrepareCheekSmile(face, frames, scale);
        break;
    case 13:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 21:
#endif
        PrepareCheekSmile(face, frames, scale * 0.5f);
        break;
    case 14:
        PrepareCheekSmile(face, frames, scale);
        break;
    case 6:
    case 16:
        PrepareNegativeCheek(face, static_cast<float>(duration), scale);
        break;
    case 17:
        PreparePositiveCheek(face, static_cast<float>(duration), scale);
        break;
    case 18:
        break;
    }
    if (!face.mouthDuration)
        PrepareFacialMouth(face, face.mouthExpression, duration, scale);
}

} // namespace s2
} // namespace shenmue

#endif
