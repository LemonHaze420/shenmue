#include "shenmue_dc.h"
#include "s1/weather_textures_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/pvr_decoder_dc.h"
#include "s1/texture_retail_dc.h"
#include <string.h>

void ReleaseWeatherTextureSurfaces() {
    if (g_weatherTextureSurfaces.active[0] != (uint32_t *)0x0) {
        kmFreeTexture(g_weatherTextureSurfaces.active[0]);
    }
    if (g_weatherTextureSurfaces.active[1] != (uint32_t *)0x0) {
        kmFreeTexture(g_weatherTextureSurfaces.active[1]);
    }
    InitializeWeatherTextureSurfaces();
}

void EFFE_CreateHamonTexture(const void *file) {
    CreateWeatherTextureSurface(64, 64, 770, ((const SHEN_BYTE *)(file)) + 0x1c, 1);
}

void CreateDDSorPVR(const void *file) {
    const PvrHeader *header;
    const uint32_t *texture = ((const uint32_t *)(file));
    if (*texture == SHEN_NAME_VALUE(TEXTURE_GBIX))
        texture += 3;
    header = ((const PvrHeader *)(texture));
    CreateWeatherTextureSurface(((int16_t)(header->width)), ((int16_t)(header->height)), texture[2], texture + 4, 0);
}

#endif
