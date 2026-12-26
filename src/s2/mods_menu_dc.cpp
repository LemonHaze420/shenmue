#include "enhancements/misc_mods_dc.h"

#if SHENMUE_DC_MODS && SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/legacy_sprite_dc.hpp"
#include "s2/sound_program.hpp"
#include "s2/sound_dc.hpp"
#include "s2/texture_dc.hpp"
#include "s2/window.hpp"

namespace shenmue {
namespace s2 {

bool ParseGuiPtx(TextureChunk *texture, std::int32_t height, std::int32_t width, std::uint32_t idLow, std::uint32_t idHigh, std::uint32_t format);
void ReleaseNamedTexture_Wrapper(std::int32_t index);

enum { kModsTextCount = MODS_ROWS * 2 + MODS_LINES + 3, kModsTextWidth = 512 };
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
enum { kModsFontMode = 0 };
#else
enum { kModsFontMode = 1 };
#endif

static std::uint32_t modsTextBuffer[(sizeof(TextureChunk) + kModsTextWidth * 8 + 32) / 4] __attribute__((aligned(32)));
static std::int32_t modsTextTextures[kModsTextCount] = {};
extern "C" int ModsMenu_CreateText(const char *text, int width) {
    TextureChunk *const texture = reinterpret_cast<TextureChunk *>(modsTextBuffer);
    std::int32_t slot = 0;
    while (slot < kModsTextCount && modsTextTextures[slot])
        ++slot;
    if (slot == kModsTextCount || !ParseGuiPtx(texture, 16, width, SHEN_NAME4('M', 'O', 'D', 'S'),
        static_cast<std::uint32_t>(slot + 0x30) << 24 | SHEN_NAME4('E', 'Z', '1', 0), 0x502))
        return -1;
    RasterizeWindowTextLine4bpp(reinterpret_cast<std::byte *>(texture + 1), width, text, kModsFontMode, 1);
    const std::int32_t index = LoadAndFindTEXN_Wrapper(texture);
    if (index >= 0)
        modsTextTextures[slot] = index + 1;
    return index;
}

extern "C" void ModsMenu_FreeText(int texture) {
    for (std::int32_t slot = 0; slot < kModsTextCount; ++slot) {
        if (modsTextTextures[slot] == texture + 1) {
            modsTextTextures[slot] = 0;
            ReleaseNamedTexture_Wrapper(texture);
            return;
        }
    }
}

extern "C" void ModsMenu_DrawText(int texture, int width, float x, float y, float scale) {
    LegacyIconSprite sprite;
    InitializeLegacyIconSprite(sprite);
    sprite.x = x;
    sprite.y = y;
    sprite.scaleX = scale;
    sprite.scaleY = scale;
    sprite.depth = 5.0f;
    sprite.flags = 0;
    sprite.rotation = 0;
    sprite.icon = static_cast<std::uint16_t>(texture);
    sprite.width = static_cast<std::int16_t>(width);
    sprite.height = 32;
    sprite.alignment = 5;
    PrepareDrawTextureWithMode(sprite);
}

extern "C" void ModsMenu_FillBox(float x, float y, int width, int height, unsigned int fill, unsigned int border) {
    shenSubmitQuadsUI(x, y, fill, border, width, height, 3.0f);
}

extern "C" void ModsMenu_DrawBackground(void) {
    DrawMainIconOverlay(0x76000000U, 0.0f);
}

extern "C" void ModsMenu_PlaySound(int command) {
    ExecuteAicaCommand(command, 0, 0);
}

static std::int32_t modsEntryLabel = -1, modsEntryHelp = -1;

extern "C" void ModsMenu_LoadEntry(void) {
    if (modsEntryLabel == -1)
        modsEntryLabel = ModsMenu_CreateText(MODS_ENTRY_LABEL, 64);
    if (modsEntryHelp == -1)
        modsEntryHelp = ModsMenu_CreateText(MODS_ENTRY_HELP, 512);
}

extern "C" void ModsMenu_ReleaseEntry(void) {
    ModsMenu_Close();
    if (modsEntryLabel != -1)
        ModsMenu_FreeText(modsEntryLabel);
    if (modsEntryHelp != -1)
        ModsMenu_FreeText(modsEntryHelp);
    modsEntryLabel = -1;
    modsEntryHelp = -1;
}

extern "C" void ModsMenu_DrawEntryLabel(float x, float y) {
    if (modsEntryLabel != -1)
        ModsMenu_DrawText(modsEntryLabel, 64, x, y, 1.0f);
}

extern "C" void ModsMenu_DrawEntryHelp(float x, float y) {
    if (modsEntryHelp != -1)
        ModsMenu_DrawText(modsEntryHelp, 512, x, y, 1.0f);
}

} // namespace s2
} // namespace shenmue
#endif
