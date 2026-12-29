#include "shenmue_dc.h"
#include "s1/weather_textures_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/pvr_decoder_dc.h"
#include "s1/texture_retail_dc.h"
#include <string.h>
#if defined(SHENMUE_S1_SHC)
#include "s1/task/effe_weather_dc.h"
#include "s1/task/effe_material_dc.h"
#endif

#if !defined(SHENMUE_S1_SHC)
void ReleaseWeatherTextureSurfaces() {
    if (g_weatherTextureSurfaces.active[0] != (uint32_t *)0x0) {
        kmFreeTexture(g_weatherTextureSurfaces.active[0]);
    }
    if (g_weatherTextureSurfaces.active[1] != (uint32_t *)0x0) {
        kmFreeTexture(g_weatherTextureSurfaces.active[1]);
    }
    InitializeWeatherTextureSurfaces();
}
#endif

void EFFE_CreateHamonTexture(const void *file) {
    CreateWeatherTextureSurface(64, 64, 770, ((const SHEN_BYTE *)(file)) + 0x1c, 1);
}

#if defined(SHENMUE_S1_SHC)
void EFFE_SetRippleDrawEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->ripple.flags |= 0x80000000U;
        else
            node->ripple.flags &= 0x7fffffffU;
    }
}

void EFFE_SetRippleCallbacksEnabled(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled)
            node->ripple.flags &= ~kWeatherCallbacksSuppressed;
        else
            node->ripple.flags |= kWeatherCallbacksSuppressed;
    }
}

void EFFE_SetRippleBlending(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled) {
            EnableWeatherBlend(&node->ripple.material);
            EnableWeatherAlpha(&node->ripple.material);
            SetWeatherBlendMode(&node->ripple.material, 0x94000000U);
            node->ripple.flags |= 0x40000000U;
        } else {
            DisableWeatherBlend(&node->ripple.material);
            DisableWeatherAlpha(&node->ripple.material);
            SetWeatherBlendMode(&node->ripple.material, 0x20000000U);
            node->ripple.flags &= ~0x40000000U;
        }
    }
}

void EFFE_SetRippleFiltering(WeatherNodeData *node, int32_t enabled) {
    if (node) {
        if (enabled) {
            ModelPolygonContext *header = &node->ripple.material;
            uint32_t *tsp = &header->tsp;
            *tsp = (*tsp & 0xffff9fffU) | 0x2000U;
        } else
            node->ripple.material.tsp &= 0xffff9fffU;
    }
}
#else
void CreateDDSorPVR(const void *file) {
    const PvrHeader *header;
    const uint32_t *texture = ((const uint32_t *)(file));
    if (*texture == SHEN_NAME_VALUE(TEXTURE_GBIX))
        texture += 3;
    header = ((const PvrHeader *)(texture));
    CreateWeatherTextureSurface(((int16_t)(header->width)), ((int16_t)(header->height)), texture[2], texture + 4, 0);
}
#endif

#endif
