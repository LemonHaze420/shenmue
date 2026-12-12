#pragma once
#define BKW0_SMOKE_ORIGINS {{330.64f, 128.05f, 268}, {341.21f, 128.05f, 268}}
#if defined(SHENMUE_EVENT_OVERLAY)
static const shen_name *bkw0Characters;
#define BKW0_CROWD                                                                                                                                             \
    SHEN_NAME4('K', '0', '4', '_'), SHEN_NAME4('K', '0', '1', '_'), SHEN_NAME4('S', '0', '4', '_'), SHEN_NAME4('S', '0', '1', '_'),                            \
        SHEN_NAME4('S', '1', '3', '_'), SHEN_NAME4('S', '0', '2', '_'), SHEN_NAME4('S', '1', '4', '_'), SHEN_NAME4('S', '0', '3', '_'),                        \
        SHEN_NAME4('S', '0', '7', '_'), SHEN_NAME4('K', '0', '3', '_'), SHEN_NAME4('K', '0', '2', '_'), SHEN_NAME4('S', '1', '0', '_'),                        \
        SHEN_NAME4('S', '1', '2', '_'), SHEN_NAME4('S', '0', '9', '_'), SHEN_NAME4('S', '1', '1', '_'), SHEN_NAME4('S', '0', '8', '_'),                        \
        SHEN_NAME4('S', '0', '6', '_'), SHEN_NAME4('S', '0', '5', '_')
const shen_name bkw0TrainingCharacters[23] = {BKW0_RYO, BKW0_BKN, BKW0_LKN, BKW0_MYS, BKW0_CROWD, -1};
const shen_name bkw0BowCharacters[21] = {BKW0_RYO, BKW0_MYS, BKW0_CROWD, -1};
#undef BKW0_CROWD
shen_name bkw0AuthorCharacters[] = {BKW0_LKN, BKW0_BKN, BKW0_MYS, SHEN_NAME4('S', '0', '1', '_'), SHEN_NAME4('S', '0', '2', '_'), -1};
Vector3 bkw0BasePosition = {0};
Vector3i bkw0BaseRotation = {0};
Vector3 bkw0InitialPlayerPosition = {109.86f, 100, 203.73f}, bkw0InitialOpponentPosition = {109.93f, 100, 205.12f},
        bkw0InitialThirdPosition = {110.97f, 100, 205.11f};
int bkw0InitialPlayerYaw = 32768, bkw0InitialOpponentYaw = 0, bkw0InitialThirdYaw = 16384;
Vector3 bkw0ThrowPlayerPosition = {109.86f, 100, 203.23f}, bkw0ThrowOpponentPosition = {109.93f, 100, 205.12f + 0.4f},
        bkw0TrainingTeacherPosition = {112.1f, 100, 204.6f};
int bkw0ThrowPlayerYaw = 32768, bkw0ThrowOpponentYaw = 0, bkw0TrainingTeacherYaw = 0x438e;
Vector3 bkw0DismissalPlayerPosition = {109.86f, 100, 203.23f}, bkw0DismissalTeacherPosition = {112.1f, 100, 204.6f};
int bkw0DismissalPlayerYaw = 0, bkw0DismissalTeacherYaw = 0;
Vector3 bkw0SmokePositions[2] = BKW0_SMOKE_ORIGINS;
#else
#include "s2/areas/area_bkw0.hpp"
namespace shenmue::s2::areas {
inline constexpr Vector3 BKW0_RYO_POSITION{109.86f, 100.0f, 203.23f}, BKW0_LKN_POSITION{109.93f, 100.0f, 205.12f};
inline constexpr Vector3 BKW0_BKN_POSITION{112.1f, 100.0f, 204.6f}, BKW0_RYO_INITIAL_POSITION{109.86f, 100.0f, 203.73f};
inline constexpr Vector3 BKW0_BOW_MYS_POSITION{0.3119f, 0.13f, -0.9995f}, BKW0_BOW_BASE_POSITION{97.17f, 99.9f, 204.23f};
inline constexpr Vector3i BKW0_BOW_BASE_ROTATION{0, 46239, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
char bkw0FightPackage[] = "BKW0";
Vector3 bkw0CrowdPositions[18] =
#else
inline constexpr Vector3 BKW0_CROWD_POSITIONS[]
#endif
{{110, 100, 199.5f}, {108, 100, 199.5f}, {106, 100, 199.5f}, {104, 100, 199.5f}, {102, 100, 199.5f},
    {109, 100, 198.1f}, {107, 100, 198.1f}, {105, 100, 198.1f}, {103, 100, 198.1f}, {110.4f, 100, 209.3f}, {108.4f, 100, 209.3f}, {106.4f, 100, 209.3f},
    {104.4f, 100, 209.3f}, {102.4f, 100, 209.3f}, {109.4f, 100, 210.7f}, {107.4f, 100, 210.7f}, {105.4f, 100, 210.7f}, {103.4f, 100, 210.7f}};
#if defined(SHENMUE_EVENT_OVERLAY)
struct Bkw0Transform {
    Vector3 position;
    Vector3i rotation;
};
struct Bkw0Transform bkw0Offsets[] = {{{.05f, 0, .05f}, {0, 0, 0x6aaa}}, {{.05f, 0, -.05f}, {0, 0, 0x6aaa}}};
unsigned char bkw0PracticeLcd[194] =
#else
inline constexpr Vector3 BKW0_SMOKE_POSITIONS[] BKW0_SMOKE_ORIGINS;
inline constexpr shen_name BKW0_S01{SHEN_NAME(S01_)}, BKW0_S02{SHEN_NAME(S02_)}, BKW0_K04{SHEN_NAME(K04_)};
inline constexpr shen_name BKW0_AUTHOR_CHARACTERS[]{BKW0_LKN, BKW0_BKN, BKW0_MYS, BKW0_S01, BKW0_S02, EVENT_CHARACTER_INVALID};
inline Vector3 bkw0BasePosition{}, bkw0BowRyoPosition{};
inline Vector3i bkw0BaseRotation{}, bkw0BowRyoRotation{}, bkw0BowMysRotation{};
inline constexpr std::uint8_t BKW0_PRACTICE_LCD[200]
#endif
{0x06, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xc0, 0x03, 0xf8, 0, 0, 0x80,
    0x20, 0x02, 0x08, 0, 0, 0x80, 0x10, 0x02, 0x08, 0, 0, 0x80, 0x08, 0x02, 0x08, 0, 0, 0x8f, 0x88, 0x02, 0x08, 0, 0, 0x88, 0x88, 0x3e, 0x0f, 0x80, 0, 0x8f,
    0x88, 0x20, 0xe0, 0x80, 0, 0x80, 0x10, 0x21, 0x10, 0x80, 0, 0x80, 0x20, 0x21, 0x10, 0x80, 0, 0x80, 0x10, 0x21, 0x10, 0x80, 0, 0x8f, 0x88, 0x20, 0xe0, 0x80,
    0, 0x88, 0x88, 0x3e, 0x0f, 0x80, 0, 0x8f, 0x88, 0x02, 0x08, 0, 0, 0x80, 0x08, 0x02, 0x08, 0, 0, 0x80, 0x10, 0x02, 0x08, 0, 0, 0x80, 0x20, 0x02, 0x08, 0, 0,
    0xff, 0xc0, 0x03, 0xf8, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
Vector3 bkw0BowBasePosition = {97.17f, 99.9f, 204.23f};
Vector3i bkw0BowBaseRotation = {0, 46239, 0};
Vector3 bkw0BowPlayerPosition = {0}, bkw0BowWomanPosition = {0.3119f, 0.13f, -.9995f};
Vector3i bkw0BowPlayerRotation = {0}, bkw0BowWomanRotation = {0};

unsigned int bkw0Effects[16];
int bkw0CrowdOffset;
int bkw0AdviceIssued;
#else
} // namespace shenmue::s2::areas
#endif
#undef BKW0_SMOKE_ORIGINS
