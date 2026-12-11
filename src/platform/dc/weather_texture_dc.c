#include "platform/dc/weather_texture_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include <string.h>

WeatherTextureSurfaces g_weatherTextureSurfaces = SHEN_ZERO;

NJS_TEXSURFACE *CreateWeatherTextureSurface(int32_t width, int32_t height, uint32_t format, const void *pixels, int32_t index) {
    NJS_TEXSURFACE *surface;
    if (!index) {
        surface = &g_weatherTextureSurfaces.surfaces[0];
        g_weatherTextureSurfaces.active[0] = surface;
    } else {
        surface = &g_weatherTextureSurfaces.surfaces[1];
        g_weatherTextureSurfaces.active[1] = surface;
    }
    if (kmCreateTextureSurface((KMSURFACEDESC *)(surface), width, height, (KMTEXTURETYPE)format))
        return 0;
    if (kmLoadTexture((KMSURFACEDESC *)(surface), (Uint32 *)((const Uint32 *)(pixels)), 0, 0))
        return 0;
    if (!index) {
        g_weatherTextureSurfaces.dimensions[0][0] = width;
        g_weatherTextureSurfaces.dimensions[0][1] = height;
    } else {
        g_weatherTextureSurfaces.dimensions[1][0] = width;
        g_weatherTextureSurfaces.dimensions[1][1] = height;
    }
    return surface;
}

NJS_TEXSURFACE *GetWeatherTextureSurface(int32_t index) {
    return &g_weatherTextureSurfaces.surfaces[index ? 1 : 0];
}

const uint32_t *GetWeatherTextureDimensions(int32_t index) {
    return g_weatherTextureSurfaces.dimensions[index ? 1 : 0];
}

void InitializeWeatherTextureSurfaces() {
    memset(&g_weatherTextureSurfaces.surfaces[0], 0, sizeof(NJS_TEXSURFACE));
    memset(&g_weatherTextureSurfaces.surfaces[1], 0, sizeof(NJS_TEXSURFACE));
    g_weatherTextureSurfaces.active[0] = 0;
    g_weatherTextureSurfaces.active[1] = 0;
    g_weatherTextureSurfaces.dimensions[0][0] = 0;
    g_weatherTextureSurfaces.dimensions[0][1] = 0;
    g_weatherTextureSurfaces.dimensions[1][0] = 0;
    g_weatherTextureSurfaces.dimensions[1][1] = 0;
}

#endif
