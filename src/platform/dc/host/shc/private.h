#pragma once
#include <math.h>
#if SHENMUE_DC_HOST && SHENMUE_DC_HOST_SH4_MATH
#include "platform/dc/host/math/sh4_math.h"
#define fsca(rad, sinv, cosv) sh4_fsca_f((int)((rad) * (65536.0f / 6.283185482025146484375f)), 0, sinv, cosv)
#define fsrra(v) sh4_fsrra_f((v), 0)
#else
#define fsca(rad, sinv, cosv) (*(sinv) = sinf(rad), *(cosv) = cosf(rad))
#define fsrra(v) (1.0f / sqrtf(v))
#endif
