#pragma once

// https://gist.github.com/skmp/4bd7b38149fc455978b5104201573236
#include "sh4_fpu_approx.h"
#include <math.h>

// Single precision, round to nearest, denormals flushed to zero.
static inline float dc_host_sin(int angle) {
    float s, c;
    sh4_fsca_f(angle, 0, &s, &c);
    return s;
}

static inline float dc_host_cos(int angle) {
    float s, c;
    sh4_fsca_f(angle, 0, &s, &c);
    return c;
}

static inline float dc_host_dot3(const float *a, const float *b) {
    const float x[4] = {a[0], a[1], a[2], 0.0f};
    const float y[4] = {b[0], b[1], b[2], 0.0f};
    return sh4_fipr_f(x, y, 0);
}

static inline void dc_host_transform(const void *matrix, const float *input, float *output) {
    uint32_t m[16], v[4];
    memcpy(m, matrix, sizeof(m));
    memcpy(v, input, sizeof(v));
    sh4_ftrv(m, v, 0);
    memcpy(output, v, sizeof(v));
}

static inline float dc_host_flush_denormal(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    if ((bits & 0x7f800000u) == 0)
        bits &= 0x80000000u;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

// FMAC value semantics from skmp/shrike4-rtl, tb/sh4_fpdn.h (5843f0cc).
static inline float dc_host_fmac(float a, float b, float c) {
    float value = fmaf(dc_host_flush_denormal(a), dc_host_flush_denormal(b), dc_host_flush_denormal(c));
    if (isnan(value)) {
        const uint32_t nanBits = 0x7fbfffffu;
        memcpy(&value, &nanBits, sizeof(value));
    }
    return dc_host_flush_denormal(value);
}
