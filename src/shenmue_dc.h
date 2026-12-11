#pragma once
#define __GNUC__ 0
#define __GNUC_MINOR__ 0
#include "shenmue.h"
#undef __GNUC__
#undef __GNUC_MINOR__
#define SHENMUE_IS_PASSPORT 0
#include "s1/c_types_dc.h"
#define SHEN_ENUM_CLASS
#define SHEN_ATTR(a)
#define SHEN_ENUM_BASE(t)
#define SHEN_INLINE static
#define inline
#define constexpr const
#define noexcept
#define nullptr 0
#define SHEN_CREF(t) const t
#define SHEN_DEFAULT(v)
#define SHEN_ZERO {0}
#define SHEN_CONST
#define SHEN_CONSTEXPR
#define SHEN_BYTE uint8_t
#define SHEN_ARRAY(t, n, name) t name[n]
#define SHEN_ARRAY_BEGIN
#define SHEN_ARRAY_END
#define SHEN_FMA(a, b, c) ((a) * (b) + (c))
#define SHEN_SQRT(x) sqrtf(x)
#define __builtin_fmaf(a, b, c) ((a) * (b) + (c))
#define __builtin_sqrtf(x) sqrtf(x)
#if  defined(SHENMUE_S1_SHC) && !defined(__GNUC__)
#define __builtin_fabsf(x) _builtin_fabsf(x)
#define __builtin_trap() for (;;)
#endif
#define SHEN_ATAN(x) atanf(x)
#define SHEN_ATAN2(y, x) atan2f(y, x)
#define SHEN_SIN(x) sinf(x)
#define SHEN_COS(x) cosf(x)
#define SHEN_FABS(x) fabsf(x)
#define SHEN_ABS(x) abs(x)
#define SHEN_ABSF(x) fabsf(x)
#define SHEN_FLOOR(x) floorf(x)
#define SHEN_CEIL(x) ceilf(x)
#define SHEN_FMOD(y, x) fmodf(y, x)
#define MATRIX_CALL(name) Matrix4x4_##name
#define MATRIX_TRANSFORM_POINT(input, output) Matrix4x4_TransformPoint(&(input), &(output))
#define MODEL_POP Matrix4x4_Pop
#define MODEL_MULTIPLY Matrix4x4_Multiply
#define VECTOR3_CALL(name) Vector3_##name
#define VECTOR3_MAGNITUDE(value) Vector3_CalcMagnitude(&(value))
#define SHEN_DC_FMAF(a, b, c) ((a) * (b) + (c))
#define SHEN_DC_SQRTF(x) sqrtf(x)
#define BITS_TO_FLOAT(x) (*((const float *)(&(x))))
#define SHEN_DEBUG_NOP() do { } while (0)

#ifndef MATCHING
#define MATCHING 1
#endif

#if defined(SHENMUE_SHC_LAYOUT_CHECKS)
#define SHEN_CHECK_LAYOUT(name, value) const int shenmue_shc_layout_##name = (value)
#else
#define SHEN_CHECK_LAYOUT(name, value) typedef char name[1]
#endif
