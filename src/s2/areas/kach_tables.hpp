#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
const int kachSelectHandPose[57] = {0, 0, 56072, 0, 0, 64627, 0, 62624, 2912, 0, 0, 60258, 0, 0, 61168, 0, 0, 62988, 0, 546, 1820, 0, 0, 59712, 0, 0, 59894, 0,
    0, 62624, 0, 546, 2548, 0, 0, 61896, 0, 0, 59166, 0, 0, 0, 0, 546, 2183, 0, 0, 58802, 0, 0, 61532, 0, 0, 65354, 0, 546, 2002};
const int kachReleaseCoinPose[57] = {0, 0, 61896, 0, 0, 364, 0, 62624, 3640, 0, 0, 60258, 0, 0, 61168, 0, 0, 63352, 0, 546, 2002, 0, 0, 59712, 0, 0, 59894, 0,
    0, 62806, 0, 546, 2730, 0, 0, 61896, 0, 0, 59166, 0, 0, 64990, 0, 546, 2183, 0, 0, 58802, 0, 0, 61532, 0, 0, 65354, 0, 546, 2002};
const unsigned int kachIdleMotions[3] = {0x1e08, 0x1e1f, 0x1e25};
const unsigned int kachRetainedMotions[3] = {0x1e0e, 0x1e22, 0x1e26};
const unsigned int kachSleepMotions[3] = {0x1e0d, 0x1e21, 0x1e25};
const unsigned int kachThrowMotions[3] = {0x1e03, 0x1e1d, 0x1e24};
const unsigned int kachLoseMotions[3] = {0x1e07, 0x1e1e, 0x1e27};
const unsigned int kachWinMotions[3] = {0x1e08, 0x1e1f, 0x1e23};

#else
#include "s2/areas/area_kach.hpp"
namespace shenmue::s2 {
inline constexpr KachDealerEntry kachDealers[]{
    {SHEN_NAME(EYR_), 1384},
    {SHEN_NAME(KD5_), 1385},
    {SHEN_NAME(KD3_), 1449},
    {SHEN_NAME(KD4_), 1450},
    {SHEN_NAME(TSY_), 1376},
};
inline constexpr std::uint32_t kachIdleMotions[]{0x1e08, 0x1e1f, 0x1e25};
inline constexpr std::uint32_t kachSleepMotions[]{0x1e0d, 0x1e21, 0x1e25};
inline constexpr std::uint32_t kachThrowMotions[]{0x1e03, 0x1e1d, 0x1e24};
inline constexpr std::uint32_t kachLoseMotions[]{0x1e07, 0x1e1e, 0x1e27};
inline constexpr std::uint32_t kachWinMotions[]{0x1e08, 0x1e1f, 0x1e23};
inline constexpr std::int32_t kachNeighbours[4][8]{{0, 0, 2, 2, 1, 3, 3, 0}, {0, 2, 2, 1, 1, 1, 3, 3}, {0, 2, 2, 2, 1, 1, 3, 0}, {0, 0, 2, 1, 1, 3, 3, 3}};
inline constexpr Vector3 kachChoicePositions[]{
    {0.07000000029802322f, 0.800000011920929f, 0.5400000214576721f},
    {0.07999999821186066f, 0.800000011920929f, 0.7699999809265137f},
    {-0.03999999910593033f, 0.800000011920929f, 0.6700000166893005f},
    {0.17000000178813934f, 0.800000011920929f, 0.6700000166893005f},
};
inline constexpr KachCone kachBowlCones[]{
    {1.5517239570617676f, -0.07388400286436081f},
    {1.131579041481018f, -0.029766999185085297f},
    {0.5666670203208923f, 0.008994000032544136f},
    {0.06666699796915054f, 0.030022000893950462f},
};
inline constexpr KachDisk kachBowlDisks[]{
    {0.013000000268220901f, 0.0f, 0.009200000204145908f},
    {0.013000000268220901f, 0.0f, -0.009200000204145908f},
    {0.013000000268220901f, 0.009200000204145908f, 0.0f},
    {0.013000000268220901f, -0.009200000204145908f, 0.0f},
};
inline std::int32_t kachSelectHandPose[58]{0, 0, 56072, 0, 0, 64627, 0, 62624, 2912, 0, 0, 60258, 0, 0, 61168, 0, 0, 62989, 0, 546, 1820, 0, 0, 59712, 0, 0,
    59894, 0, 0, 62624, 0, 546, 2547, 0, 0, 61897, 0, 0, 59167, 0, 0, 0, 0, 546, 2182, 0, 0, 58802, 0, 0, 61532, 0, 0, 65354, 0, 546, 2001, 0};
inline std::int32_t kachReleaseCoinPose[58]{0, 0, 61896, 0, 0, 364, 0, 62623, 3639, 0, 0, 60257, 0, 0, 61167, 0, 0, 63352, 0, 546, 2001, 0, 0, 59712, 0, 0,
    59893, 0, 0, 62805, 0, 546, 2730, 0, 0, 61896, 0, 0, 59166, 0, 0, 64989, 0, 546, 2182, 0, 0, 58802, 0, 0, 61532, 0, 0, 65354, 0, 546, 2001, 0};
inline std::int32_t kachDealerRestPose[58]{1999, 65354, 62444, 1638, 180, 63171, 546, 64719, 3366, 0, 64809, 56618, 0, 64809, 52248, 0, 0, 63352, 0, 0, 64628,
    0, 0, 56800, 0, 0, 50792, 0, 65172, 60441, 0, 0, 65354, 0, 729, 57891, 0, 65173, 49156, 0, 65172, 60988, 0, 0, 0, 0, 547, 51884, 0, 1639, 49154, 0, 64809,
    62444, 64080, 182, 65535, 0};
inline std::int32_t kachDealerThrowPose[58]{1999, 65354, 62444, 1638, 180, 63900, 546, 64719, 3365, 0, 64810, 60984, 0, 64628, 61893, 0, 0, 64261, 0, 0, 64628,
    0, 0, 60074, 0, 0, 59710, 0, 65172, 63353, 0, 0, 65354, 0, 729, 61165, 0, 65173, 58073, 0, 65172, 64444, 0, 0, 0, 0, 547, 57161, 0, 1639, 61165, 0, 64810,
    64080, 64080, 182, 0, 0};
inline std::int32_t kachDealerFinishPose[58]{1999, 65354, 62444, 1638, 180, 63900, 546, 64719, 3366, 0, 64809, 60257, 0, 64809, 59528, 0, 0, 62623, 0, 0, 64628,
    0, 0, 58983, 0, 0, 58073, 0, 65172, 61897, 0, 0, 65354, 0, 729, 60074, 0, 65173, 57163, 0, 65172, 63171, 0, 0, 0, 0, 547, 56252, 0, 1639, 60074, 0, 64809,
    61715, 64080, 182, 65535, 0};
inline constexpr const char *kachChoiceLabels[]{"\x81\x9c\x97\xce"
                                                "Flower",
    "\x81\x9c\x97\xce"
    "Bird",
    "\x81\x9c\x97\xce"
    "Moon",
    "\x81\x9c\x97\xce"
    "Wind"};
static_assert(sizeof(kachDealers) == 5 * 8 && sizeof(kachNeighbours) == 4 * 8 * 4);
static_assert(sizeof(kachChoicePositions) == 4 * 12 && sizeof(kachBowlCones) == 4 * 8 && sizeof(kachBowlDisks) == 4 * 12);
} // namespace shenmue::s2

#endif
