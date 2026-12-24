#include "s2/palette_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "platform/dc/mt7.hpp"
#include "platform/dc/screen.hpp"
#include "s2/texture_cache_dc.hpp"
#include "common/math.hpp"
#include <km2strct.h>

namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern const std::int32_t retainedPaletteIndex = -1;
#endif

std::uint16_t g_paletteBlockMasks[4];
std::int32_t g_paletteDisabled = 0;

// @verified - d
void InitializePaletteSlots(PaletteSlot *slots, std::int32_t count) {
    dc::sdk::g_graphicsState.paletteSlots = slots;
    dc::sdk::g_graphicsState.paletteSlotCount = static_cast<std::int16_t>(count);
    std::uint32_t i = count;
    while (i-- > 0) {
        slots->mode = slots->firstBlock = slots->index = -1;
        slots->blockCount = slots->references = 0;
        slots++;
    }
    for (i = 0; static_cast<std::int32_t>(i) < 4; i++)
        g_paletteBlockMasks[i] = 0;
}

// @verified - d
void ResetPaletteSlots() {
    InitializePaletteSlots(dc::sdk::g_graphicsState.paletteSlots, dc::sdk::g_graphicsState.paletteSlotCount);
}

// @verified - d
void ReleasePaletteSlot(std::int32_t index) {
    PaletteSlot *slot = dc::sdk::g_graphicsState.paletteSlots;
    slot += index;
    if (slot->references >= 2) {
        --slot->references;
        return;
    }
    index = slot->firstBlock;
    std::int32_t blocks = slot->blockCount;
    slot->mode = slot->firstBlock = slot->index = -1;
    slot->references = 0;
    std::uint32_t bit = 1U << (index & 15);
    index >>= 4;
    while (blocks-- > 0) {
        g_paletteBlockMasks[index] &= static_cast<std::uint16_t>(~bit);
        bit += bit;
        if (bit == 0x10000U) {
            bit = 1;
            ++index;
        }
    }
}

// @verified - d
std::int32_t GetPaletteFirstBlock(std::int32_t index) {
    return dc::sdk::g_graphicsState.paletteSlots[index].firstBlock;
}

// @verified - d
void UpdatePaletteColours(std::int32_t index, const void *colours) {
    const PaletteSlot *slot = dc::sdk::g_graphicsState.paletteSlots;
    slot += index;
    if (slot->references != 0)
        dc::sdk::SetPaletteData(slot->firstBlock * 16, colours, slot->blockCount * 16);
}

// @verified - d
void SetPaletteColours(std::int32_t index, const void *colours) {
    UpdatePaletteColours(index, colours);
}

// @verified - d
std::int32_t FindFreePaletteBlocks(std::int32_t mode, std::int32_t colourCount) {
    const std::int32_t blocks = (colourCount + 15) >> 4;
    std::int32_t available;
    std::int32_t first;
    if (mode == 16) {
        available = 0;
        first = -1;
        for (std::int32_t word = 0; word < 4; ++word) {
            std::int32_t bit = 1;
            for (std::int32_t position = 0; position < 16; bit += bit, ++position) {
                if ((static_cast<std::int16_t>(g_paletteBlockMasks[word]) & bit) == 0) {
                    if (available == 0)
                        first = word * 16 + position;
                    ++available;
                    if (available >= blocks)
                        break;
                } else {
                    available = 0;
                }
            }
        }
    } else {
        available = 0;
        first = -1;
        std::int32_t mask = 1 << blocks;
        mask--;
        for (std::int32_t word = 0; word < 4; ++word) {
            if ((static_cast<std::int16_t>(g_paletteBlockMasks[word]) & mask) == 0) {
                first = word * 16;
                available = blocks;
                break;
            }
        }
    }
    if (available < blocks)
        first = -1;
    return first;
}

// @verified - d
void ReservePaletteBlocks(std::int32_t firstBlock, std::int32_t colourCount) {
    std::int32_t word = firstBlock >> 4;
    std::int32_t bit = 1 << (firstBlock & 15);
    colourCount = (colourCount + 15) >> 4;
    while (colourCount-- > 0) {
        g_paletteBlockMasks[word] |= bit;
        bit += bit;
        if (bit > 0xffff) {
            ++word;
            bit = 1;
        }
    }
}

} // namespace s2

namespace dc {
namespace sdk {

extern "C" std::int32_t kmSetPaletteMode(std::uint32_t mode);
extern "C" std::int32_t kmSetPaletteData(const std::uint32_t *colours);

#if !SHENMUE_DC_HOST
// @verified - d
extern "C" void FlushPaletteData() {
    if (g_graphicsState.paletteDirty) {
        g_graphicsState.paletteDirty = 0;
        kmSetPaletteData(g_paletteShadow);
    }
}

const std::uint32_t kPaletteModes[4] = {
    KM_PALETTE_16BPP_ARGB1555, KM_PALETTE_16BPP_RGB565, KM_PALETTE_16BPP_ARGB4444, KM_PALETTE_32BPP_ARGB8888
};

extern "C" void njSetPaletteMode(std::uint32_t mode) {
    g_graphicsState.paletteMode = static_cast<std::uint8_t>(mode);
    kmSetPaletteMode(kPaletteModes[mode]);
}
#endif

} // namespace sdk
} // namespace dc

namespace s2 {

// @verified - d
void SetPaletteDisabled(std::int32_t disabled) {
    g_paletteDisabled = disabled;
}

} // namespace s2
} // namespace shenmue

#endif
