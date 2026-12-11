#if !defined(__cplusplus) && !defined(SHENMUE_S1_TEXTURE_LOADER_HPP)
#define SHENMUE_S1_TEXTURE_LOADER_HPP

#include "shenmue_dc.h"

#include <stdbool.h>
#include <stdint.h>
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/ninja_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct CachedTextureSurfaces {
    uint32_t references[2];
    NJS_TEXSURFACE surfaces[2];
    NJS_TEXSURFACE *active[2];
    uint32_t dimensions[2][2];
};

extern CachedTextureSurfaces g_cachedTextureSurfaces;
void InitializeCachedTextureSurfaces();
void ReleaseCachedTextureSurfaces();
NJS_TEXSURFACE *CreateCachedTextureSurface(int32_t width, int32_t height, int32_t format, const void *pixels, int32_t index);
void ReleaseCachedTextureSurface(int32_t enabled, int32_t index);
NJS_TEXSURFACE *GetCachedTextureSurface(int32_t index);
const uint32_t *GetCachedTextureDimensions(int32_t index);
#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void ReleaseSpriteTexture(int32_t slot);
extern uint32_t g_skyLuminanceEnabled;
extern uint16_t g_skyLuminanceHigh;
extern uint16_t g_skyLuminanceMiddle;
extern uint16_t g_skyLuminanceLow;
uint16_t ConvertLuminanceTexel(uint16_t pixel, uint8_t format);
#endif

int32_t LoadTEXN(void *texnData);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define LoadSpriteTextureList LoadSpriteTextureListSized
#endif
int32_t LoadSpriteTextureListSized(void *data, uint32_t size, int32_t *surfaces);

struct TextureLoadRequest {
    uint16_t generation;
    uint32_t texture;
    uint32_t linearColour;
};
extern SHEN_ARRAY(TextureLoadRequest, 0x2000, g_textureLoadRequests);
uint32_t LoadTextureFromFilepath(const char *path, uint32_t linearColour, uint32_t renderHandle);
uint32_t LoadTextureFromFilepathWithUsage(const char *path);

#endif
