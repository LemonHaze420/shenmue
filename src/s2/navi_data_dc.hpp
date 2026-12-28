#pragma once
#include "s2/navigation.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
namespace shenmue {
namespace s2 {
static const Vector2 nativeNaviMapCorners[4] = {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
static std::uint8_t nativeNaviStampPatterns[3][8] = {
    {0, 0, 0x18, 0x3c, 0x3c, 0x18, 0, 0}, {0, 0, 0x10, 0x38, 0x7c, 0xfe, 0, 0}, {0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18}};
static const NaviAreaConfig nativeNaviAreaConfigs[] = {
    {0x30305241U, 0},
    {0x31305241U, 0},
    {0x32305241U, 0},
    {0x33305241U, 18},
    {0x30304b41U, 17},
    {0x30304241U, 8},
    {0x30304557U, 1},
    {0x30305257U, 2},
    {0x30304b57U, 3},
    {0x30304e57U, 4},
    {0x30304257U, 5},
    {0x30305357U, 6},
    {0x30305457U, 7},
    {0x5457574bU, 15},
    {0x57454956U, 15},
    {0x315a4d4bU, 15},
    {0x325a4d4bU, 15},
    {0x335a4d4bU, 15},
    {0x345a4d4bU, 15},
    {0x3153454bU, 16},
    {0x30303151U, 19},
    {0x30303251U, 22},
    {0x30303351U, 21},
    {0x30304151U, 23},
    {0x31574151U, 13},
    {0x31454151U, 13},
    {0x36574151U, 23},
    {0x36454151U, 23},
    {0x54424a51U, 13},
    {0x31314151U, 29},
    {0x30304251U, 30},
    {0x30304351U, 24},
    {0x31304351U, 9},
    {0x36304351U, 24},
    {0x45414351U, 31},
    {0x30304451U, 25},
    {0x31304451U, 10},
    {0x30304551U, 26},
    {0x31304551U, 11},
    {0x36304551U, 26},
    {0x54424c51U, 26},
    {0x30304651U, 12},
    {0x31304651U, 12},
    {0x32304651U, 12},
    {0x39334651U, 28},
    {0x36304651U, 12},
    {0x30305251U, 20},
    {0x44465351U, 19},
    {0x41465351U, 19},
    {0x31425351U, 19},
    {0x32425451U, 19},
    {0x33425451U, 21},
    {0x34425451U, 21},
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {0x31425451U, 19},
#endif
    {0x43465351U, 22},
    {0x42465351U, 22},
    {0x31425351U, 22},
    {0x54424751U, 22},
};
static const std::uint32_t nativeNaviRetainedMapPairs[7][2] = {{0x315a4d4bU, 0x325a4d4bU}, {0x325a4d4bU, 0x335a4d4bU}, {0x335a4d4bU, 0x345a4d4bU},
    {0x335a4d4bU, 0x315a4d4bU}, {0x345a4d4bU, 0x315a4d4bU}, {0x325a4d4bU, 0x315a4d4bU}, {0x315a4d4bU, 0x315a4d4bU}};
} // namespace s2
} // namespace shenmue
#endif
