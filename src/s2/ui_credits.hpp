#pragma once
#include "shenmue.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/hlib.hpp"
#include "s2/legacy_sprite_dc.hpp"
struct _adx_fs;
namespace shenmue { namespace s2 {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
struct StaffRollState {
    std::byte * SHENMUE_DC_PTR32 begin, * SHENMUE_DC_PTR32 cursor, * SHENMUE_DC_PTR32 initial, * SHENMUE_DC_PTR32 end;
    std::int32_t phase, finished;
    HLib::Task * SHENMUE_DC_PTR32 film;
    std::int32_t killPages;
    std::byte * SHENMUE_DC_PTR32 resource;
    std::int32_t signatureTexture;
};
struct StaffRollPage {
    std::int32_t texture, x, y, width, height;
    LegacySpritePacket packet;
    float alpha;
    std::int32_t remaining;
};
typedef char StaffRollStateSizeCheck[sizeof(StaffRollState) == 0x28 ? 1 : -1];
typedef char StaffRollPageSizeCheck[sizeof(StaffRollPage) == 0x74 ? 1 : -1];
#else
struct StaffRollState {
    std::byte *data, *signatureData, *reserved08, *reserved0c, *cursor, *background, *backgroundData;
    std::int32_t phase, finished, backgroundReady, lastPageReleased, reserved2c;
    HLib::Task *film;
    std::int32_t killPages, reserved38, signatureTexture, pageCount, pagesInFile, backgroundIndex, pageSectors, backgroundSectors;
    _adx_fs *pageFile, *backgroundFile;
};
struct StaffRollPage {
    std::int32_t texture, x, y, width, height;
    LegacySpritePacket packet;
    float alpha;
    std::int32_t remaining, index;
};
struct StaffRollBackground {
    std::int32_t texture;
    LegacySpritePacket packet;
    float alpha;
    std::int32_t frame, index, duration;
};
typedef char StaffRollStateSizeCheck[sizeof(StaffRollState) == 0x5c ? 1 : -1];
typedef char StaffRollPageSizeCheck[sizeof(StaffRollPage) == 0x78 ? 1 : -1];
typedef char StaffRollBackgroundSizeCheck[sizeof(StaffRollBackground) == 0x6c ? 1 : -1];
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
const std::int32_t STAFF_ROLL_LAST_PAGE = 38, STAFF_ROLL_PAGE_FILE_END = 9;
#else
const std::int32_t STAFF_ROLL_LAST_PAGE = 42, STAFF_ROLL_PAGE_FILE_END = 10;
#endif
#endif
void StaffRoll(void *data);
} }
#else
#pragma once

#include "d3t/ui_runtime.hpp"
#include "d3t/model.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace shenmue::s2 {
struct ConversationBuffer;
struct UIElementState;
namespace ui_detail {

enum CreditsCellKind : std::uint32_t { CCK_Empty, CCK_Image, CCK_Text, CCK_Spacer };
struct CreditsCell {
    std::uint32_t kind, value;
};
struct CreditsRow {
    std::array<CreditsCell, 4> cells;
};
struct CreditsImage {
    std::uint32_t request, texture;
    struct nk_image image;
};
struct CreditsTextHeap {
    char *data;
    std::uint32_t size, capacity;
};
struct CreditsTable {
    d3t::D3TRawArray<CreditsRow> rows;
    d3t::D3TRawArray<CreditsImage> images;
    CreditsTextHeap text;
    float height;
    std::uint8_t loaded;
    std::byte reserved35[3];
    std::uint32_t contentHandle, reserved3c;
};
struct CreditsLegacyParameters {
    float unknown00;
    std::uint32_t unknown04, unknown08, unknown0c;
};
static_assert(sizeof(CreditsLegacyParameters) == 0x10);
extern CreditsLegacyParameters creditsLegacyParameters;
struct CreditsState {
    std::array<CreditsTable, 3> tables;
    d3t::D3TRawArray<CreditsImage> sections;
    CreditsImage signature;
    float scrollSpeed, scrollProgress, fadeAlpha;
    std::uint8_t fadeOutRequested, scrollInitialized;
    std::byte reserved106[2];
    ConversationBuffer *voice;
    std::uint32_t textColour;
    std::byte reserved114[12];
    nk_panel panel;
};
static_assert(sizeof(CreditsCell) == 8 && sizeof(CreditsRow) == 0x20);
static_assert(sizeof(CreditsImage) == 0x28 && offsetof(CreditsImage, image) == 8);
static_assert(sizeof(CreditsTextHeap) == 0x10);
static_assert(sizeof(CreditsTable) == 0x40 && offsetof(CreditsTable, text) == 0x20);
static_assert(offsetof(CreditsTable, height) == 0x30 && offsetof(CreditsTable, loaded) == 0x34);
static_assert(offsetof(CreditsTable, contentHandle) == 0x38);
static_assert(offsetof(CreditsState, sections) == 0xc0 && offsetof(CreditsState, signature) == 0xd0);
static_assert(offsetof(CreditsState, scrollSpeed) == 0xf8 && offsetof(CreditsState, scrollProgress) == 0xfc);
static_assert(offsetof(CreditsState, fadeAlpha) == 0x100 && offsetof(CreditsState, voice) == 0x108);
static_assert(offsetof(CreditsState, textColour) == 0x110 && offsetof(CreditsState, panel) == 0x120);
inline constexpr std::array<const char *, 3> CREDITS_TYPES{"OriginalSM2", "d3t", "Sega"};
inline constexpr float CREDITS_ROW_SPACING = 12.0f, CREDITS_COLUMN_INSET = 16.0f, CREDITS_EDGE_FADE = 128.0f;
inline constexpr float CREDITS_DURATION = 365.0f, CREDITS_SIGNATURE_DURATION = 10.0f;
inline constexpr std::uint16_t CREDITS_SKIP_INPUT = 0x600;
extern CreditsState creditsState;
extern d3t::UIWindow *creditsScrollSpace;
extern UIElementState *creditsElement;
std::uint32_t LoadEndingCredits();
void InitializeEndingCreditsElement(UIElementState &element);
std::int64_t BindEndingCredits();
std::int64_t ResetEndingCredits();
std::int64_t HandleEndingCreditsInput();
std::int64_t InitializeEndingCredits();
std::int64_t UpdateEndingCredits();
std::int64_t ReleaseEndingCredits();
} // namespace ui_detail
} // namespace shenmue::s2

#endif
