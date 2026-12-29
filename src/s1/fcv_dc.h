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

int32_t InitializeFcvSplineReader(
    FcvSplineReader *reader, float *coefficients, int32_t count, const float *times, const float *values, const float *slopes, int32_t mode);
#if SHENMUE_IS_S1
int32_t InterpolatePresentedFcvKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients);
#endif
int32_t PrepareFcvSplineSegment(FcvSplineReader *reader);
int32_t Sequence_ReadFCVKey(FcvSplineReader *reader, float time, float *output);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
int32_t Sequence_ReadRotationFCVKey(FcvSplineReader *reader, float time, float *output);
int32_t Sequence_ReadTranslationFCVKey(FcvSplineReader *reader, float time, float *output);
#else
#define Sequence_ReadRotationFCVKey Sequence_ReadFCVKey
#define Sequence_ReadTranslationFCVKey Sequence_ReadFCVKey
#endif
#if SHENMUE_IS_DEMO
int32_t AllocSPLI_Heap(float *coefficients, int32_t count, const float *times, const float *values, const float *slopes);
#endif
int32_t HermiteSpline_InterpolateFCVKey(float *output, float time, int32_t count, const float *times, const float *values, const float *coefficients);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
enum {
    FCV_HOLD_SHORT_SPANS = 0,
    FCV_CHECK_KEY_DELTAS = 1,
    FCV_CHECK_PRECEDING_SPAN = 9
};
#endif

#endif
