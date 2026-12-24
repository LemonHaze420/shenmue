#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_STACK_SPLINE_HPP)
#define SHENMUE_PLATFORM_DC_STACK_SPLINE_HPP

#include "shenmue_dc.h"


#include <stdbool.h>
#include <stdint.h>

enum { kStackSplineKeyLimit = 200 };
int32_t AllocSPLI(float *coefficients, int32_t count, const float *times, const float *values, const float *slopes);


#endif
