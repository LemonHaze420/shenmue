#include "s2/face_controller_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <cmath>

namespace shenmue {
namespace s2 {

FacialShapeModifier mouthModifierUpper = 0;
FacialShapeModifier mouthModifierLower = 0;
FacialShapeModifier mouthModifierInner = 0;

// @verified - d
void ModifyUpperAsymmetricLip(const FacialModelData &data, FacialMorphVertex &v) {
    float amount = data.shapeCoefficients[8] * 0.001f;
    amount *= data.expressionScale;
    float inverse = 1.0f - v.weight0;
    v.target.x += inverse * amount;
    v.target.z += amount * v.weight0;
    if (v.neutral.y < 0.0f) {
        amount = data.shapeCoefficients[8] * 0.002f;
        amount *= data.expressionScale;
        inverse -= 0.5f;
        if (inverse < 0.0f)
            inverse = -inverse;
        v.target.z += amount * (0.5f - inverse);
    }
}

// @verified - d
void ModifyLowerAsymmetricLip(const FacialModelData &data, FacialMorphVertex &v) {
    float amount = data.shapeCoefficients[9] * 0.001f;
    amount *= data.expressionScale;
    float fall = data.shapeCoefficients[9] * 0.004f;
    fall *= data.expressionScale;
    const float inverse = 1.0f - v.weight1;
    v.target.x += inverse * amount;
    if (v.neutral.y > 0.0f)
        v.target.z -= v.weight1 * amount + v.weight1 * amount;
    else
        v.target.z -= (inverse + v.weight1) * fall;
}

// @verified - d
void ModifyUpperSmile(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[8] * data.expressionScale;
    float weight = 1.0f - v.weight0;
    weight *= scale;
    const float spread = weight * 0.001f;
    v.target.x += spread;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.004f + scale * 0.001f;
}

// @verified - d
void ModifyLowerSmile(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[9] * data.expressionScale;
    float second = 1.0f - v.weight1;
    second *= scale;
    float advance = scale * v.weight0;
    advance *= data.shapeCoefficients[12];
    float first = 1.0f - v.weight0;
    first *= scale;
    first *= data.shapeCoefficients[12];
    const float spread = second * 0.001f;
    v.target.x += spread - advance * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += second * 0.004f + first * 0.0025f + scale * 0.001f;
}


// @verified - d
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ModifyUpperHalfSmile(const FacialModelData &data, FacialMorphVertex &v) {
    float scale = data.shapeCoefficients[8] * data.expressionScale;
    scale *= 0.5f;
    float weight = 1.0f - v.weight0;
    weight *= scale;
    const float spread = weight * 0.001f;
    v.target.x += spread;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.004f + scale * 0.001f;
}

void ModifyLowerHalfSmile(const FacialModelData &data, FacialMorphVertex &v) {
    float scale = data.shapeCoefficients[9] * data.expressionScale;
    scale *= 0.5f;
    float second = 1.0f - v.weight1;
    second *= scale;
    float advance = scale * v.weight0;
    advance *= data.shapeCoefficients[12];
    float first = 1.0f - v.weight0;
    first *= scale;
    first *= data.shapeCoefficients[12];
    const float spread = second * 0.001f;
    v.target.x += spread - advance * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += second * 0.004f + first * 0.0025f + scale * 0.001f;
}
#endif

void ModifyUpperWideSmile(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[8] * data.expressionScale;
    float weight = 1.0f - v.weight0;
    weight *= scale;
    float spread = weight * 0.001f;
    v.target.x += spread;
    spread = weight * 0.006f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.005f + scale * 0.001f;
}

// @verified - d
void ModifyLowerWideSmile(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[9] * data.expressionScale;
    float second = 1.0f - v.weight1;
    second *= scale;
    float advance = scale * v.weight0;
    advance *= data.shapeCoefficients[12];
    float first = 1.0f - v.weight0;
    first *= scale;
    first *= data.shapeCoefficients[12];
    float spread = second * 0.001f;
    v.target.x += spread - advance * 0.002f;
    spread = second * 0.006f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += second * 0.005f + first * 0.0025f + scale * 0.001f;
}

// @verified - d
void ModifyUpperRaisedLip(const FacialModelData &data, FacialMorphVertex &v) {
    float inverse = 1.0f - v.weight0;
    inverse *= data.shapeCoefficients[8];
    inverse *= data.expressionScale;
    float tip;
    if (v.weight0 < 0.1f) {
        tip = 0.1f - v.weight0;
        tip *= 0.0132f;
    } else
        tip = 0.0f;
    float lift = v.weight0 * data.shapeCoefficients[8];
    lift *= data.expressionScale;
    lift *= 0.002f;
    float spread = inverse * 0.001f;
    v.target.x += spread;
    spread = inverse * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += inverse * 0.002f + tip + lift;
}

// @verified - d
void ModifyLowerRaisedLip(const FacialModelData &data, FacialMorphVertex &v) {
    float inverse = 1.0f - v.weight1;
    float lift = v.weight1;
    inverse *= data.shapeCoefficients[9];
    inverse *= data.expressionScale;
    lift *= data.shapeCoefficients[9];
    lift *= data.expressionScale;
    lift *= 0.002f;
    float spread = inverse * 0.001f;
    v.target.x += spread;
    spread = inverse * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += inverse * 0.002f + lift;
}

// @verified - d
void ModifyUpperPinchedLip(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[8] * data.expressionScale;
    const float weighted = scale * v.weight0;
    v.target.x = ((weighted) * ( 0.0005f) + ( v.target.x));
    v.target.z = (weighted * 0.002f - scale * 0.001f) + v.target.z;
}

// @verified - d
void ModifyLowerPinchedLip(const FacialModelData &data, FacialMorphVertex &v) {
    const float scale = data.shapeCoefficients[9] * data.expressionScale;
    const float weighted = scale * v.weight1;
    v.target.x = ((weighted) * ( 0.0005f) + ( v.target.x));
    v.target.z = (weighted * 0.002f - scale * 0.001f) + v.target.z;
}

// @verified - d
void ModifyLowerLipDrop(const FacialModelData &data, FacialMorphVertex &v) {
    float drop = v.weight1 * data.shapeCoefficients[9];
    drop *= data.expressionScale;
    v.target.z -= drop * 0.004f;
}

// @verified - d
void ModifyUpperLipCurl(const FacialModelData &data, FacialMorphVertex &v) {
    float upper = 1.0f - v.weight0;
    upper *= data.shapeCoefficients[8];
    upper *= data.expressionScale;
    float lower = v.weight1;
    lower *= data.shapeCoefficients[8];
    lower *= data.expressionScale;
    v.target.z += upper * -0.004f + lower * 0.004f;
}

// @verified - d
void ModifyLowerLipCurl(const FacialModelData &data, FacialMorphVertex &v) {
    float inverse = 1.0f - v.weight1;
    float weight = v.weight1;
    inverse *= data.shapeCoefficients[9];
    inverse *= data.expressionScale;
    weight *= data.shapeCoefficients[9];
    weight *= data.expressionScale;
    if (v.neutral.y > 0.0f)
        v.target.y += inverse * 0.004f;
    else
        v.target.y -= inverse * 0.004f;
    v.target.z -= inverse * 0.006f + weight * 0.006f;
}

// @verified - d
void ModifyInnerLipSpread(const FacialModelData &data, FacialMorphVertex &v) {
    float amount = 1.0f - v.weight1;
    amount *= data.shapeCoefficients[9];
    amount *= data.expressionScale;
    if (v.neutral.y > 0.0f)
        v.target.y += amount * 0.001f;
    else
        v.target.y -= amount * 0.001f;
}

// @verified - d
void ModifyUpperLipArch(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = v.weight0;
    if (weight > 0.25f)
        weight = 1.0f - weight;
    else {
        weight += 0.05f;
        weight *= 2.5f;
    }
    weight *= data.shapeCoefficients[8];
    weight *= data.expressionScale;
    v.target.z += weight * 0.003f;
}

// @verified - d
void ModifyLowerLipArch(const FacialModelData &data, FacialMorphVertex &v) {
    float spread = 1.0f - v.weight1;
    spread *= data.shapeCoefficients[9];
    spread *= data.expressionScale;
    float advance = v.weight0 * data.shapeCoefficients[9];
    advance *= data.expressionScale;
    advance *= data.shapeCoefficients[12];
    float lift = 1.0f - v.weight0;
    lift *= data.shapeCoefficients[9];
    lift *= data.expressionScale;
    lift *= data.shapeCoefficients[12];
    v.target.x -= advance * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread * 0.004f;
    else
        v.target.y -= spread * 0.004f;
    v.target.z -= data.shapeCoefficients[9] * 0.005f * data.expressionScale - lift * 0.0025f;
}

// @verified - d
void ModifyUpperLipRetract(const FacialModelData &data, FacialMorphVertex &v) {
    float amount = 1.0f - v.weight0;
    amount *= data.shapeCoefficients[8];
    amount *= data.expressionScale;
    const float spread = amount * 0.0005f;
    v.target.x -= spread;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += amount * 0.002f;
}

// @verified - d
void ModifyLowerLipRetract(const FacialModelData &data, FacialMorphVertex &v) {
    float amount = 1.0f - v.weight1;
    amount *= data.shapeCoefficients[9];
    amount *= data.expressionScale;
    const float spread = amount * 0.0005f;
    v.target.x -= spread;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += amount * 0.002f;
}

// @verified - d
void ModifyUpperLipTension(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = 0.8f - v.weight0;
    if (weight < 0.0f)
        weight = -weight;
    weight *= data.shapeCoefficients[8] * data.expressionScale;
    float spread = weight * 0.002f;
    v.target.x -= spread;
    spread = weight * 0.0042f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.004f;
}

// @verified - d
void ModifyLowerLipTension(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = 0.8f - v.weight1;
    if (weight < 0.0f)
        weight = -weight;
    weight *= data.shapeCoefficients[9] * data.expressionScale;
    float retreat = v.weight0 * data.shapeCoefficients[9];
    retreat *= data.expressionScale;
    retreat *= data.shapeCoefficients[12];
    float lift = 1.0f - v.weight0;
    lift *= data.shapeCoefficients[9];
    lift *= data.expressionScale;
    lift *= data.shapeCoefficients[12];
    float shift = weight * 0.002f;
    v.target.x -= shift + retreat * 0.001f;
    const float spread = weight * 0.0042f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.004f + lift * 0.0015f;
}

// @verified - d
void ModifyUpperLipCorner(const FacialModelData &data, FacialMorphVertex &v) {
    const float inverse = 1.0f - v.weight0;
    float amount = inverse * data.shapeCoefficients[8];
    amount *= data.expressionScale;
    float spread = amount * 0.001f;
    v.target.x += spread;
    if (inverse > 0.9f && inverse < 1.0f) {
        v.target.z += amount * 0.004f;
        spread *= 0.5f;
    } else
        v.target.z += amount * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
}

// @verified - d
void ModifyLowerLipCorner(const FacialModelData &data, FacialMorphVertex &v) {
    const float inverse = 1.0f - v.weight1;
    float amount = inverse * data.shapeCoefficients[9];
    amount *= data.expressionScale;
    float spread = amount * 0.001f;
    v.target.x += spread;
    if (inverse > 0.9f && inverse < 1.0f) {
        v.target.z += amount * 0.004f;
        spread *= 0.5f;
    } else
        v.target.z += amount * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
}

// @verified - d
void ModifyUpperLipTip(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = v.weight0;
    weight -= 0.9f;
    if (weight > 0.0f) {
        weight = 0.1f - weight;
        weight *= 9.0f;
    } else
        weight += 0.9f;
    weight *= data.shapeCoefficients[8] * data.expressionScale;
    const float shift = weight * 0.001f;
    v.target.x += shift;
    if (v.neutral.y > 0.0f)
        v.target.y += shift;
    else
        v.target.y -= shift;
    v.target.z += weight * 0.001f;
}

// @verified - d
void ModifyLowerLipTip(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = v.weight1;
    weight -= 0.9f;
    if (weight > 0.0f) {
        weight = 0.1f - weight;
        weight *= 9.0f;
    } else
        weight += 0.9f;
    weight *= data.shapeCoefficients[9] * data.expressionScale;
    float retreat = v.weight0 * data.shapeCoefficients[9];
    retreat *= data.expressionScale;
    retreat *= data.shapeCoefficients[12];
    float lift = 1.0f - v.weight0;
    lift *= data.shapeCoefficients[9];
    lift *= data.expressionScale;
    lift *= data.shapeCoefficients[12];
    const float spread = weight * 0.001f;
    v.target.x += spread - retreat * 0.005f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread;
    else
        v.target.y -= spread;
    v.target.z += weight * 0.002f + lift * 0.0025f;
}

// @verified - d
void ModifyUpperNegativeCorner(const FacialModelData &data, FacialMorphVertex &v) {
    if (v.neutral.y < 0.0f)
        ModifyUpperLipCorner(data, v);
}
// @verified - d
void ModifyLowerNegativeCorner(const FacialModelData &data, FacialMorphVertex &v) {
    if (v.neutral.y < 0.0f)
        ModifyLowerLipCorner(data, v);
}
// @verified - d
void ModifyUpperPositiveCorner(const FacialModelData &data, FacialMorphVertex &v) {
    if (v.neutral.y > 0.0f)
        ModifyUpperLipCorner(data, v);
}
// @verified - d
void ModifyLowerPositiveCorner(const FacialModelData &data, FacialMorphVertex &v) {
    if (v.neutral.y > 0.0f)
        ModifyLowerLipCorner(data, v);
}

// @verified - d
void ModifyUpperLipArchWeighted(const FacialModelData &data, FacialMorphVertex &v) {
    float weight = v.weight0;
    if (weight > 0.25f)
        weight = 1.0f - weight;
    else {
        weight += 0.05f;
        weight *= 2.5f;
    }
    weight *= data.shapeCoefficients[8];
    weight *= data.expressionScale;
    v.target.z += weight * 0.003f;
}

// @verified - d
void ModifyLowerLipArchWeighted(const FacialModelData &data, FacialMorphVertex &v) {
    float spread = 1.0f - v.weight1;
    spread *= data.shapeCoefficients[9];
    spread *= data.expressionScale;
    float advance = v.weight0 * data.shapeCoefficients[9];
    advance *= data.expressionScale;
    advance *= data.shapeCoefficients[12];
    float lift = 1.0f - v.weight0;
    lift *= data.shapeCoefficients[9];
    lift *= data.expressionScale;
    lift *= data.shapeCoefficients[12];
    v.target.x -= advance * 0.002f;
    if (v.neutral.y > 0.0f)
        v.target.y += spread * 0.004f;
    else
        v.target.y -= spread * 0.004f;
    v.target.z -= spread * 0.005f - lift * 0.0025f;
}

// @verified - d
void SelectMouthModifiers(const FacialModelData &data) {
    mouthModifierUpper = 0;
    mouthModifierLower = 0;
    mouthModifierInner = 0;
    switch (data.expression) {
    case 1:
        mouthModifierUpper = ModifyUpperLipTip;
        mouthModifierLower = ModifyLowerLipTip;
        break;
    case 3:
        mouthModifierUpper = ModifyUpperSmile;
        mouthModifierLower = ModifyLowerSmile;
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 21:
        mouthModifierUpper = ModifyUpperHalfSmile;
        mouthModifierLower = ModifyLowerHalfSmile;
        break;
#endif
    case 2:
    case 5:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 22:
#endif
        mouthModifierUpper = ModifyUpperPinchedLip;
        mouthModifierLower = ModifyLowerPinchedLip;
        break;
    case 6:
        mouthModifierUpper = ModifyUpperAsymmetricLip;
        mouthModifierLower = ModifyLowerAsymmetricLip;
        break;
    case 9:
        mouthModifierLower = ModifyLowerLipDrop;
        break;
    case 10:
        mouthModifierUpper = ModifyUpperLipCurl;
        mouthModifierLower = ModifyLowerLipCurl;
        mouthModifierInner = ModifyInnerLipSpread;
        break;
    case 11:
    case 14:
        mouthModifierUpper = ModifyUpperLipArch;
        mouthModifierLower = ModifyLowerLipArch;
        break;
    case 12:
        mouthModifierUpper = ModifyUpperLipRetract;
        mouthModifierLower = ModifyLowerLipRetract;
        break;
    case 13:
        mouthModifierUpper = ModifyUpperLipTension;
        mouthModifierLower = ModifyLowerLipTension;
        break;
    case 15:
        mouthModifierUpper = ModifyUpperRaisedLip;
        mouthModifierLower = ModifyLowerRaisedLip;
        break;
    case 16:
        mouthModifierUpper = ModifyUpperNegativeCorner;
        mouthModifierLower = ModifyLowerNegativeCorner;
        break;
    case 17:
        mouthModifierUpper = ModifyUpperPositiveCorner;
        mouthModifierLower = ModifyLowerPositiveCorner;
        break;
    case 18:
        mouthModifierUpper = ModifyUpperLipCorner;
        mouthModifierLower = ModifyLowerLipCorner;
        break;
    case 19:
        mouthModifierUpper = ModifyUpperWideSmile;
        mouthModifierLower = ModifyLowerWideSmile;
        break;
    case 20:
        mouthModifierUpper = ModifyUpperLipArchWeighted;
        mouthModifierLower = ModifyLowerLipArchWeighted;
        break;
    }
}

} // namespace s2
} // namespace shenmue

#endif
