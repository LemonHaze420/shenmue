#include "s2/palette_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"

namespace shenmue {
namespace s2 {

std::uint16_t g_paletteBlockMasks[4];
std::int32_t g_paletteDisabled = 0;
std::int32_t g_selectedPalette = 0;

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
void SetPaletteDisabled(std::int32_t disabled) {
    g_paletteDisabled = disabled;
}

std::int32_t LoadPaletteReference(std::int32_t index, const PaletteData &palette) {
    if (g_paletteDisabled != 0)
        return 0;
    if (index >= dc::sdk::g_graphicsState.paletteSlotCount)
        return 1;
    PaletteSlot &slot = dc::sdk::g_graphicsState.paletteSlots[index];
    if (slot.references != 0) {
        slot.references = static_cast<std::int16_t>(static_cast<std::uint16_t>(slot.references) + 1U);
        return 0;
    }
    const std::int32_t firstBlock = FindFreePaletteBlocks(palette.mode, palette.colourCount);
    if (firstBlock < 0)
        return 1;
    slot.mode = static_cast<std::uint8_t>(palette.mode);
    slot.blockCount = static_cast<std::uint8_t>((static_cast<std::uint32_t>(palette.colourCount) + 15U) >> 4U);
    slot.references = 1;
    slot.index = static_cast<std::int16_t>(index);
    slot.firstBlock = static_cast<std::int16_t>(firstBlock);
    ReservePaletteBlocks(firstBlock, palette.colourCount);
    dc::sdk::SetPaletteData(firstBlock * 16, palette.colours, palette.colourCount);
    return 0;
}

// @verified - d
void ReleasePaletteReference(std::int32_t index) {
    if (g_paletteDisabled == 0 && index < dc::sdk::g_graphicsState.paletteSlotCount)
        ReleasePaletteSlot(index);
}

// @verified - d
void SetSelectedPalette(std::int32_t index) {
    g_selectedPalette = index;
}

} // namespace s2
} // namespace shenmue

#endif
