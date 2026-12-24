#if !defined(__cplusplus) && !defined(SHENMUE_S1_FCV_DC_HPP)
#define SHENMUE_S1_FCV_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/stack_spline_dc.h"
#include "s1/hlib_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define SEQUENCE_SPLINE_DATA ((shen_name)(SHEN_NAME4('S', 'P', 'L', 'I')))
struct FcvSplineReader {
    int32_t keyCount;
    int32_t keyOffset;
    int32_t segmentKeyCount;
    const float *times;
    const float *values;
    const float *slopes;
    float *coefficients;
};



#if SHENMUE_IS_DEMO
int32_t InitializeFcvSplineReader(
    FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes, int32_t mode);
#else
SHEN_INLINE constexpr float kFcvPresentationWindow = 0.04f;
SHEN_INLINE constexpr float kFcvDiscontinuityLimit = 3.0f;
SHEN_INLINE constexpr float kFcvPresentationStep = 0.0062499996f;
int32_t InterpolatePresentedFcvKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients);
int32_t InitializeFcvSplineReader(FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes);
#endif
int32_t PrepareFcvSplineSegment(FcvSplineReader *reader);
int32_t Sequence_ReadFCVKey(FcvSplineReader *reader, float time, float *output);
#if SHENMUE_IS_DEMO
int32_t AllocSPLI_Heap(float *coefficients, int32_t count, const float *times, const float *values, const float *slopes);
#endif
int32_t HermiteSpline_InterpolateFCVKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients);

#endif

#endif
