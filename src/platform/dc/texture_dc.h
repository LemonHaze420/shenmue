#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_TEXTURE_HPP)
#define SHENMUE_PLATFORM_DC_TEXTURE_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#if SHENMUE_IS_S1
#include "s1/texture_retail_dc.h"
#endif
extern NJS_TEXMEMLIST g_textureMemory[kTextureSlots];
extern NJS_TEXNAME g_textureNames[kTextureSlots];
extern NJS_TEXINFO g_textureInfos[kTextureSlots];
extern uint32_t g_textureNameLow[kTextureSlots];
extern uint32_t g_textureNameHigh[kTextureSlots];
extern uint8_t g_textureReferences[kTextureSlots];

#if SHENMUE_IS_S1

SHEN_INLINE constexpr uint32_t kDefaultTexturePixels[32] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
    UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX,
    UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};

struct TextureImage {
    uint16_t width;
    uint16_t height;
    KMTEXTURETYPE type;
    const uint32_t *pixels;
};

extern const TextureImage kDefaultTextureImage;

extern TextureCell g_defaultTextureSurface;
void InitializeDefaultTextureSurface();

#endif
#endif

#endif
