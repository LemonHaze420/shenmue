#include "s1/fcv_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_DEMO

int32_t AllocSPLI_Heap(float *coefficients, int32_t count, const float *times, const float *values, const float *slopes) {
    int32_t index;
    int32_t interior;
    float two;
    int32_t key;
    for (index = 0; index < count - 1; ++index) {
        if (times[index] == times[index + 1]) {
            count = index + 1;
            break;
        }
    }
    if (count < 2)
        return count == 1;
    {
float *const scratch = ((float *)(HLib_AllocHeapMemBlock(((uint32_t)(count)) * 28U, SEQUENCE_SPLINE_DATA)));
    float *const spans = scratch;
    float *const doubledSpans = spans + count;
    float *const diagonal = doubledSpans + count;
    float *const factors = diagonal + count;
    float *const deltas = factors + count;
    float *const rightHandSide = deltas + count;
    float *const derivatives = rightHandSide + count;
    interior = count - 2;
    index = 0;
    for (; index < interior; ++index) {
        spans[index] = times[index + 1] - times[index];
        doubledSpans[index] = (times[index + 2] - times[index]) * 2.0f;
        deltas[index] = values[index + 1] - values[index];
    }
    spans[index] = times[index + 1] - times[index];
    deltas[index] = values[index + 1] - values[index];
    derivatives[0] = slopes ? slopes[0] : 0.0f;
    derivatives[count - 1] = slopes ? slopes[count - 1] : 0.0f;
    if (count >= 3) {
        int32_t row;
        diagonal[0] = doubledSpans[0];
        for (row = 1; row < interior; ++row) {
            factors[row] = spans[row + 1] / diagonal[row - 1];
            diagonal[row] = doubledSpans[row] - factors[row] * spans[row - 1];
        }
        rightHandSide[0] = (deltas[1] / spans[1] - deltas[0] / spans[0]) * 6.0f;
        { int32_t row = 1;
for (; row < interior; ++row)
            rightHandSide[row] = (deltas[row + 1] / spans[row + 1] - deltas[row] / spans[row]) * 6.0f - factors[row] * rightHandSide[row - 1];
}
        derivatives[interior] = rightHandSide[interior - 1] / diagonal[interior - 1];
        { int32_t row = interior - 2;
for (; row >= 0; --row)
            derivatives[row + 1] = (rightHandSide[row] - derivatives[row + 2] * spans[row + 1]) / diagonal[row];
}
    }
    two = 2.0f;
    for (key = 1; key < count; ++key) {
        float value;
        float curvature = derivatives[key];
        curvature = __builtin_fmaf(two, derivatives[key - 1], curvature);
        curvature = ((curvature * spans[key - 1]) * spans[key - 1]) / 6.0f;
        coefficients[2 * key] = (values[key - 1] * 2.0f - curvature) + values[key];
        curvature = derivatives[key - 1];
        curvature = __builtin_fmaf(two, derivatives[key], curvature);
        curvature = ((curvature * spans[key - 1]) * spans[key - 1]) / 6.0f;
        value = values[key - 1] - curvature;
        value = __builtin_fmaf(two, values[key], value);
        coefficients[2 * key + 1] = value;
    }
    coefficients[0] = 1.0f;
    HLib_FreeTaskDataDefault(((TaskData *)(scratch)));
    return count;

}
}

#endif

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
int32_t HermiteSpline_InterpolateFCVKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients) {
    int32_t index;
    float toEnd;
    float fromStart;
    float toEndSquared;
    float toEndCubed;
    float fromStartSquared;
    float fromStartCubed;
    float firstBlend;
    float secondBlend;
    float span;
    float denominator;
    float value;
    if (times[0] > time || count < 2) {
        *output = values[0];
        return -1;
    }
    index = 1;
    while (index < count && !(times[index] > time))
        ++index;
    if (index == count) {
        *output = values[count - 1];
        return 0;
    }
    toEnd = times[index] - time;
    fromStart = time - times[index - 1];
    toEndSquared = toEnd * toEnd;
    toEndCubed = toEndSquared * toEnd;
    fromStartSquared = fromStart * fromStart;
    fromStartCubed = fromStart * fromStartSquared;
    firstBlend = toEndSquared * fromStart;
    secondBlend = fromStartSquared * toEnd;
    span = times[index] - times[index - 1];
    denominator = (span * span) * span;
    value = toEndCubed * values[index - 1] + fromStartCubed * values[index];
    value += firstBlend * coefficients[2 * index];
    value += secondBlend * coefficients[2 * index + 1];
    *output = value / denominator;
    return index;
}
#endif

#if SHENMUE_IS_DEMO

int32_t InitializeFcvSplineReader(
    FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes, int32_t mode) {
    if (!coefficients) {
        coefficients = ((float *)(HLib_AllocHeapMemBlock(((uint32_t)(count)) << 3, SEQUENCE_SPLINE_DATA)));
        if (!coefficients)
            return 0;
    }
    reader->coefficients = coefficients;
    *reader->coefficients = mode ? 1.0f : 0.0f;
    reader->keyCount = count;
    reader->times = times;
    reader->values = values;
    reader->slopes = slopes;
    reader->keyOffset = 0;
    reader->segmentKeyCount = PrepareFcvSplineSegment(reader);
    return 1;
}

int32_t PrepareFcvSplineSegment(FcvSplineReader *reader) {
    const float *const slopes = reader->slopes ? reader->slopes + reader->keyOffset : nullptr;
    if (*reader->coefficients == 0.0f)
        return AllocSPLI(
            reader->coefficients, reader->keyCount - reader->keyOffset, reader->times + reader->keyOffset, reader->values + reader->keyOffset, slopes);
    return AllocSPLI_Heap(
        reader->coefficients, reader->keyCount - reader->keyOffset, reader->times + reader->keyOffset, reader->values + reader->keyOffset, slopes);
}

int32_t Sequence_ReadFCVKey(FcvSplineReader *reader, float time, float *output) {
    for (;;) {
        const int32_t result = HermiteSpline_InterpolateFCVKey(
            output, time, reader->segmentKeyCount, reader->times + reader->keyOffset, reader->values + reader->keyOffset, reader->coefficients);
        if (result)
            return result;
        if (reader->keyOffset + reader->segmentKeyCount >= reader->keyCount)
            return 0;
        reader->keyOffset += reader->segmentKeyCount;
        reader->segmentKeyCount = PrepareFcvSplineSegment(reader);
    }
}

#endif

#endif
