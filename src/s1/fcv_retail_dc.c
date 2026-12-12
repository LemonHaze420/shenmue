#include "shenmue_dc.h"
#include "s1/fcv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include <string.h>

int32_t InitializeFcvSplineReader(FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes) {
    if (!coefficients) {
        coefficients = ((float *)(HLib_AllocHeapMemBlock(((uint32_t)(count)) << 3U, SHEN_NAME_VALUE(SEQUENCE_SPLINE_DATA))));
        if (!coefficients)
            return 0;
    }
    reader->coefficients = coefficients;
    *reader->coefficients = 0.0f;
    reader->keyCount = count;
    reader->times = times;
    reader->values = values;
    reader->slopes = slopes;
    reader->keyOffset = 0;
    reader->segmentKeyCount = PrepareFcvSplineSegment(reader);
    return 1;
}

int32_t Sequence_ReadFCVKey(FcvSplineReader *reader, float time, float *output) {
#if defined(SHENMUE_TARGET_S1_DC_JP)
    for (;;) {
        int32_t result = HermiteSpline_InterpolateFCVKey(
            output, time, reader->segmentKeyCount, &reader->times[reader->keyOffset], &reader->values[reader->keyOffset], reader->coefficients);
        if (result)
            return result;
        if (reader->keyOffset + reader->segmentKeyCount >= reader->keyCount)
            return 0;
        reader->keyOffset += reader->segmentKeyCount;
        reader->segmentKeyCount = PrepareFcvSplineSegment(reader);
    }
#else
    if (g_framePresentationPermission > 0)
        time += 0.00625f * (float)g_framePresentationPermission;
    for (;;) {
        int32_t result;
        if (g_framePresentationPermission < 0)
            result = HermiteSpline_InterpolateFCVKey(
                output, time, reader->segmentKeyCount, reader->times + reader->keyOffset, reader->values + reader->keyOffset, reader->coefficients);
        else
            result = InterpolatePresentedFcvKey(
                output, time, reader->segmentKeyCount, reader->times + reader->keyOffset, reader->values + reader->keyOffset, reader->coefficients);
        if (result)
            return result;
        if (reader->keyOffset + reader->segmentKeyCount >= reader->keyCount)
            return 0;
        reader->keyOffset += reader->segmentKeyCount;
        reader->segmentKeyCount = PrepareFcvSplineSegment(reader);
    }
#endif
}

int32_t PrepareFcvSplineSegment(FcvSplineReader *reader) {
    return AllocSPLI(reader->coefficients, reader->keyCount - reader->keyOffset, reader->times + reader->keyOffset, reader->values + reader->keyOffset,
        !reader->slopes ? nullptr : reader->slopes + reader->keyOffset);
}

#if !defined(SHENMUE_TARGET_S1_DC_JP)
int32_t InterpolatePresentedFcvKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients) {
    int32_t index;
    float span;
    float fromStart;
    float toEnd;
    float fromStartSquared;
    float toEndSquared;
    float fromStartCubed;
    float toEndCubed;
    float denominator;
    float secondBlend;
    float firstBlend;
    float value;
    float previousValue;
    float nextValue;
    if (times[0] > time || count < 2) {
        *output = values[0];
        return -1;
    }
    for (index = 1; index < count; ++index) {
        if (times[index] > time)
            break;
    }
    if (index == count) {
        *output = values[count - 1];
        return 0;
    }
    span = times[index] - times[index - 1];
    fromStart = time - times[index - 1];
    toEnd = times[index] - time;
    fromStartSquared = fromStart * fromStart;
    toEndSquared = toEnd * toEnd;
    fromStartCubed = fromStart * fromStartSquared;
    toEndCubed = toEnd * toEndSquared;
    denominator = (span * span) * span;
    secondBlend = toEnd * fromStartSquared;
    firstBlend = toEndSquared * fromStart;
    value = coefficients[2 * index + 1] * secondBlend;
    previousValue = values[index - 1];
    nextValue = values[index];
    value = __builtin_fmaf(firstBlend, coefficients[2 * index], value);
    value = __builtin_fmaf(toEndCubed, previousValue, value);
    value = __builtin_fmaf(fromStartCubed, nextValue, value);
    *output = value / denominator;
    if (time > kFcvPresentationWindow) {
        const int32_t previousIndex = index == 1 ? index - 3 : index - 2;
        const float precedingValue = values[previousIndex];
        const float precedingTime = times[previousIndex];
        const float previousTime = times[index - 1];
        const float heldValue = values[index - 1];
        const float nextTime = times[index];
        const float currentValue = values[index];
        const float followingTime = (&times[index])[index + 1 == count ? 2 : 1];
        const float currentSpan = nextTime - previousTime;
        const float precedingSpan = previousTime - precedingTime;
        if (currentSpan < kFcvPresentationWindow) {
            if (followingTime - nextTime > kFcvPresentationWindow && precedingSpan < kFcvPresentationWindow) {
                *output = heldValue;
            } else {
                const float difference = currentValue - heldValue < 0.0f ? heldValue - currentValue : currentValue - heldValue;
                if (difference > kFcvDiscontinuityLimit)
                    *output = heldValue;
            }
            if (precedingSpan < kFcvPresentationWindow) {
                const float difference = heldValue - precedingValue < 0.0f ? precedingValue - heldValue : heldValue - precedingValue;
                if (difference > kFcvDiscontinuityLimit)
                    *output = heldValue;
            }
        } else if (precedingSpan < kFcvPresentationWindow && time - previousTime < kFcvPresentationWindow) {
            const float difference = heldValue - precedingValue < 0.0f ? precedingValue - heldValue : heldValue - precedingValue;
            if (difference > kFcvDiscontinuityLimit)
                *output = heldValue;
        }
    }
    return index;
}

#endif

#endif
