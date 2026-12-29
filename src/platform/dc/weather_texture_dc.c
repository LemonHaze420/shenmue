#include "platform/dc/weather_texture_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)

#include <string.h>

WeatherTextureSurfaces g_weatherTextureSurfaces = SHEN_ZERO;

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void FreeWeatherTextureSurface(NJS_TEXSURFACE *surface) {
    if (surface)
        kmFreeTexture((KMSURFACEDESC *)surface);
}

NJS_TEXSURFACE *GetWeatherTextureSurface(int32_t index) {
    NJS_TEXSURFACE *surface;
    if (!index)
        surface = &g_weatherTextureSurfaces.primary;
    else
        surface = &g_weatherTextureSurfaces.secondary;
    return surface;
}

NJS_TEXSURFACE *CreateWeatherTextureSurface(int32_t width, int32_t height, uint32_t format, const void *pixels, int32_t index) {
    NJS_TEXSURFACE *surface;
    if (!index) {
        g_weatherTextureSurfaces.activePrimary = &g_weatherTextureSurfaces.primary;
        surface = &g_weatherTextureSurfaces.primary;
    } else {
        g_weatherTextureSurfaces.activeSecondary = &g_weatherTextureSurfaces.secondary;
        surface = &g_weatherTextureSurfaces.secondary;
    }
    if (kmCreateTextureSurface((KMSURFACEDESC *)(surface), width, height, (KMTEXTURETYPE)format))
        return 0;
    if (kmLoadTexture((KMSURFACEDESC *)(surface), (Uint32 *)((const Uint32 *)(pixels)), 0, 0))
        return 0;
    if (!index) {
        g_weatherTextureSurfaces.primaryDimensions.size.width = width;
        g_weatherTextureSurfaces.primaryDimensions.size.height = height;
    } else {
        g_weatherTextureSurfaces.secondaryDimensions.size.width = width;
        g_weatherTextureSurfaces.secondaryDimensions.size.height = height;
    }
    return surface;
}

int32_t LoadWeatherTextureSurface(NJS_TEXSURFACE *surface, const void *pixels) {
    const Uint32 *data = pixels;
    return kmLoadTexture((KMSURFACEDESC *)surface, (Uint32 *)data, 0, 0);
}

void InitializeWeatherTextureSurfaces() {
    memset(&g_weatherTextureSurfaces.primary, 0, sizeof(NJS_TEXSURFACE));
    memset(&g_weatherTextureSurfaces.secondary, 0, sizeof(NJS_TEXSURFACE));
    g_weatherTextureSurfaces.activePrimary = 0;
    g_weatherTextureSurfaces.activeSecondary = 0;
    g_weatherTextureSurfaces.primaryDimensions.size.width = 0;
    g_weatherTextureSurfaces.primaryDimensions.size.height = 0;
    g_weatherTextureSurfaces.secondaryDimensions.size.width = 0;
    g_weatherTextureSurfaces.secondaryDimensions.size.height = 0;
}

void ReleaseWeatherTextureSurfaces() {
    FreeWeatherTextureSurface(g_weatherTextureSurfaces.activePrimary);
    FreeWeatherTextureSurface(g_weatherTextureSurfaces.activeSecondary);
    InitializeWeatherTextureSurfaces();
}

const uint32_t *GetWeatherTextureDimensions(int32_t index) {
    if (!index)
        return g_weatherTextureSurfaces.primaryDimensions.values;
    return g_weatherTextureSurfaces.secondaryDimensions.values;
}

#else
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

#endif
