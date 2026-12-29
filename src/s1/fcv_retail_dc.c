#include "shenmue_dc.h"
#include "s1/fcv_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#include <string.h>
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/task/ctrl_dc.h"

static int32_t s_fcvRotation;
static int32_t s_fcvAreaMode;
#endif

static const float kFcvPresentationWindow = 0.04f;
static const float kFcvDiscontinuityLimit = 3.0f;

int32_t InitializeFcvSplineReader(
    FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes, int32_t mode) {
    (void)mode;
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
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    switch (g_areaId) {
    case SHEN_NAME4('M', 'A', '0', '0'):
    case SHEN_NAME4('O', 'P', '0', '0'):
    case SHEN_NAME4('M', 'S', '8', 'A'):
    case SHEN_NAME4('Y', 'D', 'M', 'A'):
    case SHEN_NAME4('M', '3', 'F', 'B'):
    case SHEN_NAME4('T', 'O', 'K', 'I'):
    case SHEN_NAME4('D', 'X', 'M', 'S'):
    case SHEN_NAME4('M', 'F', 'S', 'Y'):
        s_fcvAreaMode = FCV_HOLD_SHORT_SPANS;
        break;
    case SHEN_NAME4('N', 'B', 'I', 'K'):
        s_fcvAreaMode = FCV_CHECK_KEY_DELTAS;
        break;
    case SHEN_NAME4('M', 'E', 'N', 'D'):
    default:
        s_fcvAreaMode = FCV_CHECK_PRECEDING_SPAN;
        break;
    }
#endif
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

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
int32_t Sequence_ReadRotationFCVKey(FcvSplineReader *reader, float time, float *output) {
    s_fcvRotation = 1;
    return Sequence_ReadFCVKey(reader, time, output);
}

int32_t Sequence_ReadTranslationFCVKey(FcvSplineReader *reader, float time, float *output) {
    s_fcvRotation = 0;
    return Sequence_ReadFCVKey(reader, time, output);
}
#endif

int32_t PrepareFcvSplineSegment(FcvSplineReader *reader) {
    return AllocSPLI(reader->coefficients, reader->keyCount - reader->keyOffset, reader->times + reader->keyOffset, reader->values + reader->keyOffset,
        !reader->slopes ? nullptr : reader->slopes + reader->keyOffset);
}

#if !defined(SHENMUE_TARGET_S1_DC_JP)
int32_t InterpolatePresentedFcvKey(float *output, float time, register int32_t count, const float *times, const float *values, const float *coefficients) {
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
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        const float currentSpan = times[index] - times[index - 1];
        const float currentDelta = values[index] - values[index - 1];
        int32_t previousIndex = index - 2;
        int32_t followingIndex;
        float precedingSpan;
        float precedingDelta;
        float followingSpan;
        float followingDelta;
        float limit;

        if (previousIndex < 0)
            --previousIndex;
        precedingSpan = times[index - 1] - times[previousIndex];
        precedingDelta = values[index - 1] - values[previousIndex];
        followingIndex = index + 1;
        if (followingIndex >= count)
            ++followingIndex;
        followingSpan = times[followingIndex] - times[index];
        followingDelta = values[followingIndex] - values[index];
        limit = s_fcvRotation ? 1.0f : 5.0f;
        if (currentSpan < kFcvPresentationWindow) {
            if (s_fcvAreaMode == FCV_HOLD_SHORT_SPANS) {
                *output = values[index - 1];
            } else if (s_fcvAreaMode == FCV_CHECK_KEY_DELTAS) {
                if ((currentDelta < 0.0f ? -currentDelta : currentDelta) > limit ||
                    (precedingSpan < kFcvPresentationWindow && (precedingDelta < 0.0f ? -precedingDelta : precedingDelta) > limit) ||
                    (followingSpan < kFcvPresentationWindow && (followingDelta < 0.0f ? -followingDelta : followingDelta) > limit))
                    *output = values[index - 1];
            } else if (precedingSpan > kFcvPresentationWindow) {
                *output = values[index - 1];
            }
        }
#else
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
#endif
    }
    return index;
}

#endif

#endif
