#if !defined(__cplusplus) && !defined(SHENMUE_S1_WEATHER_TEXTURES_RETAIL_DC_HPP)
#define SHENMUE_S1_WEATHER_TEXTURES_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/weather_texture_dc.h"
#include <stdbool.h>
#include <stdint.h>

void CreateDDSorPVR(const void *file);
void EFFE_CreateHamonTexture(const void *file);

#endif

#endif
