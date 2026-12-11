#pragma once
#include <math.h>
#define fsca(rad, sinv, cosv) (*(sinv) = sinf(rad), *(cosv) = cosf(rad))
#define fsrra(v) (1.0f / sqrtf(v))
