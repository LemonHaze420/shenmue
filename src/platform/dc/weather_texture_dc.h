#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_WEATHER_TEXTURE_HPP)
#define SHENMUE_PLATFORM_DC_WEATHER_TEXTURE_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "platform/dc/ninja_dc.h"
#include <stdbool.h>
#include <stdint.h>

struct WeatherTextureSurfaces {
    NJS_TEXSURFACE surfaces[2];
    NJS_TEXSURFACE *active[2];
    uint32_t dimensions[2][2];
};
typedef char WeatherTextureLayout314[(sizeof(WeatherTextureSurfaces) == 0x68) ? 1 : -1];


extern WeatherTextureSurfaces g_weatherTextureSurfaces;
NJS_TEXSURFACE *CreateWeatherTextureSurface(int32_t width, int32_t height, uint32_t format, const void *pixels, int32_t index);
void InitializeWeatherTextureSurfaces();
NJS_TEXSURFACE *GetWeatherTextureSurface(int32_t index);
const uint32_t *GetWeatherTextureDimensions(int32_t index);
void ReleaseWeatherTextureSurfaces();

#endif

#endif
