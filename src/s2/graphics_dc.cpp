#include "s2/initialization_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/debug_screen_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/load_title_dc.hpp"
#include "s2/map_render_profile.hpp"
#include "s2/pak_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/texture_dc.hpp"
#include "s2/title_sprite_dc.hpp"
#include <cstring>
#include "platform/dc/sdk.hpp"
namespace shenmue {
namespace dc {
namespace sdk {
// @verified - d
void SetLightModelColour(std::uint32_t index, const Vector4 *colour) {
#if SHENMUE_S2_GCC295
    float *const light = reinterpret_cast<float *>(g_lightRecords[index]);
    const float *channels = &colour->x;
    light[0x14 / 4] = *channels++;
    light[0x18 / 4] = *channels++;
    light[0x1c / 4] = *channels++;
    light[0x20 / 4] = *channels;
#else
    std::memcpy(&g_lightRecords[index][0x14 / 4], colour, sizeof(*colour));
#endif
}

// @verified - d
void SetLightAttenuation(std::uint32_t index, float constant, float linear, float quadratic) {
    float *const light = reinterpret_cast<float *>(g_lightRecords[index]);
    light[0x4c / 4] = constant;
    light[0x50 / 4] = linear;
    light[0x54 / 4] = quadratic;
}

std::uint32_t g_modifierVolumeMode = 0;
std::int32_t g_modifierVolumeListControl = 0;
std::int32_t g_printCharacterWidth = 0;
std::int32_t g_printCharacterHeight = 0;

// @verified - d
void SetPrintCharacterSize(std::int32_t width, std::int32_t height) {
    g_printCharacterWidth = width;
    g_printCharacterHeight = height;
}
} // namespace sdk
} // namespace dc
} // namespace shenmue
namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern const std::int32_t retainedSpriteFileCount = 4;
#endif
void ReadWeatherRipplePvrTexture(const void *data);
std::int32_t g_spriteTextureMemoryBytes;
std::int32_t g_spriteOpaqueModifierBytes;
std::int32_t g_spriteTransparentBytes;
std::int32_t g_spritePunchThroughBytes;
std::int32_t g_commonIconTextureCount;
// @verified - d
void LoadCommonIconSprites(PakGlobalData *package) {
    for (std::int32_t index = 0; index < static_cast<std::int32_t>(sizeof(g_commonIconTextures) / sizeof(g_commonIconTextures[0])); ++index) {
        g_commonIconTextures[index] = -1;
    }
    static const char commonIconSpriteFile[] = "COMICON.SPR";
    const std::uint32_t bytes = GetPakFileSize(package, commonIconSpriteFile, PACKAGE_BINARY_EXTENSION);
    const void *const texture = FileLoader(package, commonIconSpriteFile, PACKAGE_BINARY_EXTENSION);
    SetNamedTextureBank(2);
    g_commonIconTextureCount = ReadTitleSpriteTextures(texture, bytes, g_commonIconTextures);
}
// @verified - d
void LoadLoadScreenSpriteTexture(PakGlobalData *package) {
    static const char loadScreenSpriteFile[] = "LD_nl.SPR";
    const TextureChunk *const texture = reinterpret_cast<const TextureChunk *>(FileLoader(package, &loadScreenSpriteFile[0], PACKAGE_BINARY_EXTENSION));
    if (texture) {
        SetNamedTextureBank(2);
        g_loadScreenSpriteTexture = LoadAndFindTEXN_Wrapper(texture);
    }
}
void InitializeSprites(std::int32_t useCurrentArea, std::int32_t initializeCommonTextures) {
    const MapRenderProfile &profile = MatchMapRenderProfile(useCurrentArea ? g_currentMap : shen_name());
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    dc::sdk::SetVertexWorkBase(reinterpret_cast<void *>(0x0cec0000));
#else
    dc::sdk::SetVertexWorkBase(reinterpret_cast<void *>(0x8cec0000));
#endif
    g_spriteTextureMemoryBytes = static_cast<std::int32_t>(profile.field10);
    dc::sdk::SetTextureMemorySize(g_spriteTextureMemoryBytes / 4);
    InitializeTextureCellStorage();
    g_spritePunchThroughBytes = static_cast<std::int32_t>(profile.field0c);
    dc::sdk::SetPunchThroughBufferSize(g_spritePunchThroughBytes / 4);
    g_spriteOpaqueModifierBytes = static_cast<std::int32_t>(profile.field04);
    const std::int32_t opaqueModifierWords = g_spriteOpaqueModifierBytes / 4;
    g_spriteTransparentBytes = static_cast<std::int32_t>(profile.field08);
    dc::sdk::SetVertexBufferSizes(0, opaqueModifierWords, g_spriteTransparentBytes / 4, 0);
    g_vertexBufferHighWater[0] = g_vertexBufferHighWater[1] = g_vertexBufferHighWater[2] = g_vertexBufferHighWater[3] = g_vertexBufferHighWater[4] = 0;
    g_additionalVertexBufferHighWater = 0;
    dc::sdk::InitializeCheapShadow(0x80);
    dc::sdk::SetModifierVolumeMode(1);
    dc::sdk::SetModifierVolumeListControl(1);
    dc::sdk::SetBorderColour(0);
    if (initializeCommonTextures) {
        PakLoadTaskEntry_Enqueue(3, 0);
        ReadPakFileFromDirectory("/MISC", "TEXTURES", 4);
        pakLoadFlush();
        PakGlobalData *const package = GetPakLoadTaskDataPointer();
        if (package) {
            const void *const ripple = FileLoader(package, "w_hamon.pvr", PACKAGE_BINARY_EXTENSION);
            if (ripple)
                ReadWeatherRipplePvrTexture(ripple);
            InitializeDebugScreenPrint();
            SetNamedTextureBank(2);
            LoadCommonIconSprites(package);
            LoadLoadScreenSpriteTexture(package);
            ClearNamedTextureBank();
        }
        FreePakLoadTask();
    } else {
        InitializeDebugScreenPrint();
    }
    dc::sdk::EnablePrint();
    dc::sdk::SetPrintCharacterSize(16, 16);
}
} // namespace s2
} // namespace shenmue
#endif
