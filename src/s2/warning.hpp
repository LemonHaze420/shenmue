#pragma once

#include "common/types.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include <stddef.h>
namespace shenmue { namespace s2 {
typedef std::int32_t WarningState;
enum { WarningState_Idle, WarningState_Layout, WarningState_Shown, WarningState_Retiring };
#define WARNING_TASK SHEN_NAME(WARN)
#define WARNING_TEXT_TEXTURE_ID SHEN_NAME(9999)
#define WARNING_TEXN_CHUNK SHEN_NAME(TEXN)
#define WARNING_GBIX_CHUNK SHEN_NAME(GBIX)
#define WARNING_PVRT_CHUNK SHEN_NAME(PVRT)
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
static const char WARNING_DIGITS[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
#elif defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static const char WARNING_DIGITS[8] = {'\xa3', '\xb0', '\xa3', '\xb1', '\xa3', '\xb2', '\xa3', '\xb3'};
#else
static const char WARNING_DIGITS[20] = {'\xa3', '\xb0', '\xa3', '\xb1', '\xa3', '\xb2', '\xa3', '\xb3', '\xa3', '\xb4',
                                        '\xa3', '\xb5', '\xa3', '\xb6', '\xa3', '\xb7', '\xa3', '\xb8', '\xa3', '\xb9'};
#endif
extern "C" const char *WARNING_MESSAGES[];
#if defined(SHENMUE_TARGET_S2_DC_EU)
extern "C" const char *WARNING_MESSAGES_FRENCH[];
extern "C" const char *WARNING_MESSAGES_GERMAN[];
extern "C" const char *WARNING_MESSAGES_SPANISH[];
#endif
void WRN_CtrlWarning_Enqueue();
void WRN_SetWarning(std::int32_t warning, std::int32_t value);
static const std::size_t WARNING_TEXT_SLOTS = 21;
extern std::byte *warnText;
extern std::int16_t warnTextures[WARNING_TEXT_SLOTS];
extern std::uint32_t warnBaseColour;
std::int32_t WRN_UploadWarningLine(std::int16_t slot, const char *line);
const std::int16_t *WRN_GetWarningTextures();
std::uint32_t WRN_SetBaseColour(std::uint32_t colour);
} } // namespace shenmue::s2
#else

#include <array>
#include <cstddef>
#include <cstdint>

namespace shenmue::s2 {

inline constexpr shen_name WARNING_TASK{SHEN_NAME(WARN)};
inline constexpr shen_name WARNING_TEXT_TEXTURE{SHEN_NAME(WARN)};
inline constexpr shen_name RECONNECT_TEXT_TEXTURE{SHEN_NAME(WARP)};
inline constexpr shen_name WARNING_TEXT_TEXTURE_ID{SHEN_NAME(9999)};
inline constexpr std::uint16_t WARNING_TEXT_FORMAT = 0x8089;
inline constexpr std::int32_t WARNING_TEXT_WIDTH = 1024;
inline constexpr std::int32_t WARNING_TEXT_HEIGHT = 16;
// Line textures use the even slots; slot 28 holds the base '9999' admission.
inline constexpr std::size_t WARNING_TEXT_SLOTS = 29;
inline constexpr std::int32_t WARNING_LINE_TEXTURES = 14;
inline constexpr std::uint32_t WARNING_BASE_COLOUR = 0x76000000U;
inline constexpr std::uint32_t RECONNECT_BASE_COLOUR = 0xaf000000U;
inline constexpr std::uint32_t WARNING_COLOUR_STEP = 0x08000000U;

// Native WRN window phases, shared by the warning and reconnect prompts.
enum class WarningState : std::int32_t { Idle, Layout, Shown, Retiring };

// Native WARN message table: the Xbox save/system messages, indexed by warning id - 1. '%' ends a line, '@1'..'@6' open and
// close the message, Yes and No frames and '^' inserts the warning value. PC v1.07 keeps the Xbox text.
inline constexpr std::array<const char *, 29> WARNING_MESSAGES{
    "%%@1 Your Xbox doesn't have%enough free blocks.% ^ more block(s) must be free%to save Game Data.% Press A to continue.@2%",
    "%@1No memory card is inserted.%%Insert a memory card in Expansion%Socket 1 of Control Port A.%%%A minimum of ^ free memory "
    "blocks%is required to save game data.@2%",
    "%%%%@1No memory card or controller%is inserted, or now checking.@2%",
    "%%%@1This memory card has not been formatted.%%Format the memory card %from the Data Menu.@2%",
    "%%%     @3Yes@4        @5N o@6%%%@1Cancel saving game data?@2%",
    "%%%%%@1Cancelled save.@2%",
    "%%@1Create New Game Data before saving.%%Game Data%saves game progress data.%",
    "%@1There is not enough free memory.%%A minimum of ^ %free memory blocks%is required to save the Game Data.%%Insert a memory "
    "card in Expansion%Socket 1 of Control Port A.@2%",
    "%@1Now saving.%%Please don't turn off your Xbox console.@2%",
    "%%%%%@1Attempt to save unsuccessful.@2%",
    "%%%@1 Saving Game Data.%Please don't turn off%your Xbox console. @2%",
    "%%%@1Unable to locate System Data.%%A System Data is required %to play Shenmue II.@2%",
    "%%%    @3Yes@4     @5N o@6%%%@1Create System Data?@2%",
    "%%%      @3Yes@4        @5N o@6%%@1Overwrite saved Game Data?@2%",
    "%%%@1Unable to locate Game Data.%%A Game Data is required %to save game progress data.@2%",
    "%%%   @3Yes@4     @5N o@6%%%@1Create Game Data?@2%",
    "%%%         @3Yes@4     @5N o@6%%%@1Attempt to save unsuccessful.%Retry?@2%",
    "%%%%@1No memory card is inserted in%Expansion Socket 1 of Control.@2%",
    "%%%%@1DISC^ is complete.%Press A Button.@2%",
    "%%%   @3Yes@4   @5N o@6%%%@1Save Game Data?@2%",
    "%%%%%@1snap snap snap snap.@2%",
    "%%%@1 Your Xbox doesn't have%enough free blocks.% ^ more block(s) must be free%to save the snap-shots.% Press A to continue.@2%",
    "%%%@1Snapshots over ^ pictures.@2%",
    "%%%@1Please reconnect the controller%and press START to continue.@2%",
    "%%%@1Unable to load snap-shots data.%Press A to continue.@2%",
    "%%%@1There's a problem with %the disc you're using.%It may be dirty or damaged.@2%",
    "%%%@1    Save failed.%Press A to continue.@2%",
    "%%%@1There's a problem with the snap-shots data.%Press A to continue.@2%",
    "%%%@1There's a problem with the snap-shot.%Re-sort the snap-shots.%Press A to continue.@2%",
};
// The native message table's thirtieth entry: the reconnect prompt.
inline constexpr const char *RECONNECT_MESSAGE = "%Please reconnect the controller%";
inline constexpr std::array<char, 10> WARNING_DIGITS{'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

// WARN: the queue-15 null-payload warning owner constructed by CTRL and the title save module. It owns two kanji text
// banks (WARN for save/system messages, WARP for the controller reconnect prompt), their windows and the screen dim.
// Returns the WARP text buffer, as native does.
void *WRN_CtrlWarning_Enqueue();
void *AllocateWARP(std::int32_t textureSize);
// Native shenValidateMinMax: selects warning 1..29 (0 or out of range hides it) and the 0..99999 '^' value, whose
// nonzero/zero state also selects the highlighted Yes/No frame.
void WRN_SetWarning(std::int32_t warning, std::int32_t value);
// Requests the reconnect prompt for the next WARN frame; the request is consumed every frame.
void WRN_RequestReconnectPrompt();
// Replaces the warning dim colour and returns the previous one.
std::uint32_t WRN_SetBaseColour(std::uint32_t colour);
std::int16_t *WRN_GetWarningTextures();
// Uploads the WARN text buffer into line slot `slot`; HELP and ADVC also render their legacy text through it.
std::uint32_t WRN_UploadWarningLine(std::int16_t slot);

} // namespace shenmue::s2

#endif
