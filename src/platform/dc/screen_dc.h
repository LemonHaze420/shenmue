#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_SCREEN_HPP)
#define SHENMUE_PLATFORM_DC_SCREEN_HPP
#include "shenmue_dc.h"
#include "platform/dc/ninja_dc.h"
#if !SHENMUE_S2_GCC295
#include <stdbool.h>
#include <stdint.h>
#endif
void SubmitScreenTextureStrip(const float *vertices, int32_t texture, uint32_t flags, int32_t blendMode);


#endif
