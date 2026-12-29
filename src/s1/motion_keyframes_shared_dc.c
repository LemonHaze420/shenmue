#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_keyframes_dc.h"
#include "common/float_bits_dc.h"

uint16_t g_motnDecodeFrameCount = 0;
const uint16_t *g_motnDecodeInstructions = nullptr;
const uint8_t *g_motnDecodeBlock2Bytes = nullptr;
const uint16_t *g_motnDecodeBlock2Words = nullptr;
const uint8_t *g_motnDecodeBlock3Bytes = nullptr;
const uint16_t *g_motnDecodeBlock3Words = nullptr;
const uint8_t *g_motnDecodeBlock4 = nullptr;
const uint16_t *g_motnDecodeBlock5 = nullptr;
int32_t g_motnFrameCount = 0;

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void MOTN_ReadKeyframeData(MotnKeyframeChannel *channel) {
    uint32_t descriptors;
    uint32_t index;
    const uint32_t encoded = g_motnDecodeBlock2Bytes ? *g_motnDecodeBlock2Bytes++ : *g_motnDecodeBlock2Words++;
    channel->keyframeCount = 0;
    channel->block5Cursor = nullptr;
    channel->block3Bytes = g_motnDecodeBlock3Bytes;
    if (g_motnDecodeBlock3Bytes)
        g_motnDecodeBlock3Bytes += encoded;
    channel->block3Words = g_motnDecodeBlock3Words;
    if (g_motnDecodeBlock3Words)
        g_motnDecodeBlock3Words += encoded;
    channel->block4Data = g_motnDecodeBlock4;
    channel->present = ((uint16_t)(encoded + 2U));
    channel->block5Begin = g_motnDecodeBlock5;
    descriptors = (encoded + 5U) / 4U;
    for (index = 0; index < descriptors; ++index) {
        const uint32_t descriptor = *g_motnDecodeBlock4++;
        g_motnDecodeBlock5 += ((descriptor >> 6U) & 3U) + ((descriptor >> 4U) & 3U) + ((descriptor >> 2U) & 3U) + (descriptor & 3U);
    }
    channel->block5End = g_motnDecodeBlock5;
}

void MOTN_ConstructCurveKey(const MotnKeyReference *source, MotnCurveKey *destination) {
    destination->time = source->time;
    switch (source->type) {
    case 0:
        destination->leftSlope = 0;
        destination->rightSlope = 0;
        destination->value = 0;
        break;
    case 1:
        destination->leftSlope = 0;
        destination->rightSlope = 0;
        destination->value = ((int16_t)(source->data[0]));
        break;
    case 2:
        destination->leftSlope = ((int16_t)(source->data[0]));
        destination->rightSlope = destination->leftSlope;
        destination->value = ((int16_t)(source->data[1]));
        break;
    case 3:
        destination->leftSlope = ((int16_t)(source->data[0]));
        destination->rightSlope = ((int16_t)(source->data[1]));
        destination->value = ((int16_t)(source->data[2]));
        break;
    }
}

float MOTN_InterpolateCurveKeys(const MotnCurveKey *first, const MotnCurveKey *second, float time) {
    float squared;
    float cubed;
    float doubledCube;
    float doubledSquare;
    float tripledSquare;
    float firstTangent;
    float secondTangent;
    float tangents;
    float firstTerm;
    float secondTerm;
    const float firstValue = F16ToF32(first->value);
    const float firstSlope = F16ToF32(first->rightSlope);
    const float secondSlope = F16ToF32(second->leftSlope);
    const float secondValue = F16ToF32(second->value);
    const float duration = second->time - first->time;
    const float amount = (time - first->time) / duration;
#if SHENMUE_IS_S1
    if (g_motnHoldShortIntervals && duration < 0.04f)
        return firstValue;
#endif
    squared = amount * amount;
    cubed = squared * amount;
    doubledCube = cubed + cubed;
    doubledSquare = squared + squared;
    tripledSquare = doubledSquare + squared;
    firstTangent = (amount + cubed - doubledSquare) * firstSlope;
    secondTangent = (cubed - squared) * secondSlope;
    tangents = (secondTangent + firstTangent) * duration;
    firstTerm = (doubledCube - tripledSquare + 1.0f) * firstValue;
    secondTerm = (tripledSquare - doubledCube) * secondValue;
    return secondTerm + (tangents + firstTerm);
}

#endif

#endif
