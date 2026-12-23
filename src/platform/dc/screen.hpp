#pragma once
#include "shenmue.h"
#if SHENMUE_IS_DC
#include "platform/dc/ninja.hpp"
#if !SHENMUE_S2_GCC295
#include <cstdint>
#endif
namespace shenmue {
#if SHENMUE_IS_S2
namespace s2 {
struct TextureImage;
}
#endif
namespace dc {
namespace sdk {
void SubmitScreenTextureStrip(const float *vertices, std::int32_t texture, std::uint32_t flags, std::int32_t blendMode);
#if SHENMUE_IS_S2
void ResetScreenTextureState();
void SetScreenTextureTransformEnabled(std::int32_t enabled);
std::int32_t LoadScreenTextureReference(std::int32_t index, const s2::TextureImage *image);
void ReleaseScreenTextureReference(std::int32_t index);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern std::int32_t g_screenTextureTransformEnabled;
void GetSpriteBlend(KMBLENDINGMODE *source, KMBLENDINGMODE *destination);
void SetSpriteBlend(KMBLENDINGMODE source, KMBLENDINGMODE destination);
void SetScreenUserClipMode(std::uint32_t mode);
void SetVertexListClipMode(std::uint32_t lists, std::uint32_t mode);
void SetVertexListClipping(std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom, std::uint32_t lists);
#endif
}
}
}
#endif
