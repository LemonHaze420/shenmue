#pragma once
#if SHENMUE_DC_HOST && SHENMUE_DC_HOST_SH4_MATH
#include "platform/dc/host/math/sh4_math.h"
#endif
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
extern float dc_host_xmtrx[4][4];
uint32_t dc_host_get_cr(void);
void dc_host_set_cr(uint32_t value);
uint32_t dc_host_get_fpscr(void);
void dc_host_set_fpscr(uint32_t value);
void dc_host_trapa(uint32_t number);
void dc_host_prefetch(const void *address);
static inline int dc_host_get_imask(void) {
    return (int)((dc_host_get_cr() >> 4) & 15U);
}
static inline void dc_host_set_imask(int mask) {
    dc_host_set_cr((dc_host_get_cr() & ~0xf0U) | (((uint32_t)mask & 15U) << 4));
}
static inline float dc_host_fipr(const float *first, const float *second) {
#if SHENMUE_DC_HOST_SH4_MATH
    return sh4_fipr_f(first, second, 0);
#else
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2] + first[3] * second[3];
#endif
}
static inline void dc_host_ftrv(const float *input, float *output) {
#if SHENMUE_DC_HOST_SH4_MATH
    dc_host_transform(dc_host_xmtrx, input, output);
#else
    const float x = input[0], y = input[1], z = input[2], w = input[3];
    int row;
    for (row = 0; row < 4; ++row)
        output[row] = dc_host_xmtrx[0][row] * x + dc_host_xmtrx[1][row] * y + dc_host_xmtrx[2][row] * z + dc_host_xmtrx[3][row] * w;
#endif
}
static inline void dc_host_ld_ext(float (*matrix)[4]) {
    int row, column;
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 4; ++column)
            dc_host_xmtrx[row][column] = matrix[row][column];
}
static inline void dc_host_st_ext(float (*matrix)[4]) {
    int row, column;
    for (row = 0; row < 4; ++row)
        for (column = 0; column < 4; ++column)
            matrix[row][column] = dc_host_xmtrx[row][column];
}
#ifdef __cplusplus
}
#endif
