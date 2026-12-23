#include "s2/arcade_rankings_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s1/arcade_scores.hpp"
#include "s2/arcade_modules_dc.hpp"

#include <cstring>
#include "s2/system_modules_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/pause.hpp"
#include "s2/player_stats_dc.hpp"
#include "s2/scene_data.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/initialization_dc.hpp"
#include "s2/input_dc.hpp"
#include "platform/dc/weather_texture.hpp"
#include "platform/dc/aica.hpp"
#include "platform/dc/aica_stream.hpp"
#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/file_loader_dc.hpp"
#include <sg_gd.h>
#if SHENMUE_S2_GCC295
#define SHENMUE_SYSTEM_MODULE(name) SystemModule_##name
#define SHENMUE_SYSTEM_MODULE_NULL 0
#else
#define SHENMUE_SYSTEM_MODULE(name) SystemModule::name
#define SHENMUE_SYSTEM_MODULE_NULL nullptr
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif
#if SHENMUE_S2_GCC295
#else
#endif

namespace shenmue {
namespace s2 {

std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);

std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);
std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);
std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);
std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);
ArcadeRankingRecord outRunRankingStorage[20], afterBurnerRankingStorage[20], hangOnRankingStorage[20], harrierRankingStorage[20];
ArcadeRankingRecord *g_outRunRankings = outRunRankingStorage;
ArcadeRankingRecord *g_afterBurnerRankings = afterBurnerRankingStorage;
ArcadeRankingRecord *g_hangOnRankings = hangOnRankingStorage;
ArcadeRankingRecord *g_harrierRankings = harrierRankingStorage;

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const NativeLongArcadeRanking kAfterBurnerDefaultRankings[20] = {
    {{0x00, 0x50, 0x00, 0x00}, {'Y', 'K', 'B', ' '}, {0x10, 0x00, 0x00, 0x05, 0x00, 0x00}},
    {{0x00, 0x47, 0x00, 0x00}, {'K', 'O', 'K', ' '}, {0x09, 0x00, 0x00, 0x05, 0x00, 0x00}},
    {{0x00, 0x44, 0x00, 0x00}, {'N', 'Z', 'M', ' '}, {0x08, 0x00, 0x00, 0x04, 0x00, 0x00}},
    {{0x00, 0x41, 0x00, 0x00}, {'K', 'I', 'S', ' '}, {0x07, 0x00, 0x00, 0x04, 0x00, 0x00}},
    {{0x00, 0x38, 0x00, 0x00}, {'I', 'W', 'A', ' '}, {0x06, 0x00, 0x00, 0x03, 0x00, 0x00}},
    {{0x00, 0x35, 0x00, 0x00}, {'C', 'H', 'A', ' '}, {0x05, 0x00, 0x00, 0x03, 0x00, 0x00}},
    {{0x00, 0x32, 0x00, 0x00}, {'I', 'N', 'E', ' '}, {0x04, 0x00, 0x00, 0x02, 0x00, 0x00}},
    {{0x00, 0x29, 0x00, 0x00}, {'J', 'I', 'M', ' '}, {0x03, 0x00, 0x00, 0x02, 0x00, 0x00}},
    {{0x00, 0x26, 0x00, 0x00}, {'Z', 'Z', 'B', ' '}, {0x02, 0x00, 0x00, 0x01, 0x00, 0x00}},
    {{0x00, 0x23, 0x00, 0x00}, {'O', 'I', 'S', ' '}, {0x01, 0x00, 0x00, 0x01, 0x00, 0x00}},
    {{0x00, 0x20, 0x00, 0x00}, {'C', 'H', 'T', ' '}, {0x00, 0x90, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x17, 0x00, 0x00}, {'F', 'U', 'B', ' '}, {0x00, 0x80, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x14, 0x00, 0x00}, {'A', 'C', 'S', ' '}, {0x00, 0x70, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x11, 0x00, 0x00}, {'G', 'A', 'T', ' '}, {0x00, 0x60, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x08, 0x00, 0x00}, {'A', 'M', 'E', ' '}, {0x00, 0x50, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x05, 0x00, 0x00}, {'S', 'I', 'B', ' '}, {0x00, 0x40, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x02, 0x00, 0x00}, {'J', 'E', 'A', ' '}, {0x00, 0x30, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x01, 0x70, 0x00}, {'T', 'U', 'B', ' '}, {0x00, 0x20, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x01, 0x40, 0x00}, {'J', 'N', 'C', ' '}, {0x00, 0x10, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x01, 0x10, 0x00}, {'H', 'O', 'S', ' '}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
};
const NativeLongArcadeRanking kOutRunDefaultRankings[20] = {
    {{0x05, 0x00, 0x00, 0x00}, {'Y', 'K', 'B', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x70, 0x00, 0x00}, {'K', 'O', 'K', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x40, 0x00, 0x00}, {'N', 'Z', 'M', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x10, 0x00, 0x00}, {'K', 'I', 'S', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x80, 0x00, 0x00}, {'I', 'W', 'A', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x50, 0x00, 0x00}, {'C', 'H', 'A', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x20, 0x00, 0x00}, {'I', 'N', 'E', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x90, 0x00, 0x00}, {'J', 'I', 'M', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x60, 0x00, 0x00}, {'Z', 'Z', 'B', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x30, 0x00, 0x00}, {'O', 'I', 'S', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x00, 0x00, 0x00}, {'C', 'H', 'T', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x70, 0x00, 0x00}, {'F', 'U', 'B', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x40, 0x00, 0x00}, {'A', 'C', 'S', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x10, 0x00, 0x00}, {'G', 'A', 'T', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x80, 0x00, 0x00}, {'A', 'M', 'E', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x50, 0x00, 0x00}, {'S', 'I', 'B', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x20, 0x00, 0x00}, {'J', 'E', 'A', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x17, 0x00, 0x00}, {'T', 'U', 'B', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x14, 0x00, 0x00}, {'J', 'N', 'C', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x00, 0x11, 0x00, 0x00}, {'H', 'O', 'S', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
};
#endif

struct ArcadeRankingTable {
    ArcadeRankingRecord records[20];
};

// @verified - d
void ResetHangOnRankings() {
    std::memset(g_hangOnRankings, 0, sizeof(hangOnRankingStorage));
    *reinterpret_cast<ArcadeRankingTable *>(g_hangOnRankings) = *reinterpret_cast<const ArcadeRankingTable *>(s1::kHangOnDefaultRankingImage);
    for (std::uint32_t index = 0; index < 20; ++index)
        g_hangOnRankings[index].score = DecodeArcadeRankingScore(s1::kHangOnDefaultRankingImage[index]);
}

// @verified - d
void HangOnVblankNullsub() {
}

void ResetSpaceHarrierRankings() {
#if SHENMUE_IS_DC && SHENMUE_IS_S2
    for (std::int32_t index = 0; index < 20; ++index) {
        g_harrierRankings[index].score = DecodeArcadeRankingScore(kSpaceHarrierModuleDefaultRankings[index]);
        reinterpret_cast<char *>(&g_harrierRankings[index].initials)[0] = static_cast<char>(kSpaceHarrierModuleDefaultRankings[index][4]);
        reinterpret_cast<char *>(&g_harrierRankings[index].initials)[1] = static_cast<char>(kSpaceHarrierModuleDefaultRankings[index][5]);
        reinterpret_cast<char *>(&g_harrierRankings[index].initials)[2] = static_cast<char>(kSpaceHarrierModuleDefaultRankings[index][6]);
        reinterpret_cast<char *>(&g_harrierRankings[index].initials)[3] = static_cast<char>(kSpaceHarrierModuleDefaultRankings[index][7]);
    }
#else
    for (std::int32_t index = 0; index < 20; ++index) {
        const std::uint8_t (&source)[10] = s1::kSpaceHarrierDefaultRanking[index];
        g_harrierRankings[index].score = DecodeArcadeRankingScore(source);
        for (std::int32_t character = 0; character < 4; ++character)
            reinterpret_cast<char *>(&g_harrierRankings[index].initials)[character] = static_cast<char>(source[character + 4]);
    }
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void HarrierVblankNullsub() {
}
#endif

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// OutRun stores two extra bytes separately in the Space Harrier save records.
std::uint32_t ReadOutRunRankingExtra(const std::uint8_t *source) {
    ArcadeRankingExtra extra;
    extra.bytes[0] = source[0];
    extra.bytes[1] = source[1];
    extra.bytes[2] = source[2];
    extra.bytes[3] = source[3];
    return extra.value;
}

void WriteOutRunRankingExtra(std::uint32_t value, std::uint8_t *destination) {
    ArcadeRankingExtra extra;
    extra.value = value;
    destination[0] = extra.bytes[0];
    destination[1] = extra.bytes[1];
    destination[2] = extra.bytes[2];
    destination[3] = extra.bytes[3];
}

std::uint32_t ReadOutRunSharedExtra(const std::uint8_t *source) {
    ArcadeRankingExtra extra;
    extra.bytes[0] = source[0];
    extra.bytes[1] = source[1];
    return extra.low;
}

void WriteOutRunSharedExtra(std::uint32_t value, std::uint8_t *destination) {
    ArcadeRankingExtra extra;
    extra.value = value;
    destination[0] = extra.bytes[0];
    destination[1] = extra.bytes[1];
}
#endif

void ResetOutRunRankings() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    for (std::int32_t index = 0; index < 20; ++index) {
        g_outRunRankings[index].score = DecodeArcadeRankingScore(kOutRunModuleDefaultRankings[index]);
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[0] = static_cast<char>(kOutRunModuleDefaultRankings[index][4]);
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[1] = static_cast<char>(kOutRunModuleDefaultRankings[index][5]);
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[2] = static_cast<char>(kOutRunModuleDefaultRankings[index][6]);
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[3] = static_cast<char>(kOutRunModuleDefaultRankings[index][7]);
    }
#else
    for (std::int32_t index = 0; index < 20; ++index) {
        g_outRunRankings[index].score = DecodeArcadeRankingScore(kOutRunDefaultRankings[index].scoreBcd);
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[0] = kOutRunDefaultRankings[index].initials[0];
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[1] = kOutRunDefaultRankings[index].initials[1];
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[2] = kOutRunDefaultRankings[index].initials[2];
        reinterpret_cast<char *>(&g_outRunRankings[index].initials)[3] = kOutRunDefaultRankings[index].initials[3];
        g_outRunRankings[index].extra = ReadOutRunRankingExtra(reinterpret_cast<const std::uint8_t *>(&kOutRunDefaultRankings[index]) + 10);
        g_harrierRankings[index].extra = ReadOutRunSharedExtra(kOutRunDefaultRankings[index].extra);
    }
#endif
}

void ResetAfterBurnerRankings() {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    for (std::int32_t index = 0; index < 20; ++index) {
        g_afterBurnerRankings[index].score = DecodeArcadeRankingScore(s1::kSpaceHarrierDefaultRanking[index]);
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[0] = static_cast<char>(s1::kSpaceHarrierDefaultRanking[index][4]);
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[1] = static_cast<char>(s1::kSpaceHarrierDefaultRanking[index][5]);
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[2] = static_cast<char>(s1::kSpaceHarrierDefaultRanking[index][6]);
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[3] = static_cast<char>(s1::kSpaceHarrierDefaultRanking[index][7]);
    }
#else
    for (std::int32_t index = 0; index < 20; ++index) {
        g_afterBurnerRankings[index].score = DecodeArcadeRankingScore(kAfterBurnerDefaultRankings[index].scoreBcd);
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[0] = kAfterBurnerDefaultRankings[index].initials[0];
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[1] = kAfterBurnerDefaultRankings[index].initials[1];
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[2] = kAfterBurnerDefaultRankings[index].initials[2];
        reinterpret_cast<char *>(&g_afterBurnerRankings[index].initials)[3] = kAfterBurnerDefaultRankings[index].initials[3];
        ArcadeRankingExtra extra;
        extra.bytes[0] = kAfterBurnerDefaultRankings[index].extra[0];
        extra.bytes[1] = kAfterBurnerDefaultRankings[index].extra[1];
        extra.bytes[2] = kAfterBurnerDefaultRankings[index].extra[2];
        extra.bytes[3] = kAfterBurnerDefaultRankings[index].extra[3];
        g_afterBurnerRankings[index].extra = extra.value;
    }
#endif
}

void AfterBurnerVblankNullsub() {
}

} // namespace s2
} // namespace shenmue

#endif
