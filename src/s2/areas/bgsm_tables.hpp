#pragma once
const int bgsmPotHand[57] = {0, 726, 63534, 0, 0, 65354, 0, 65354, 2912, 0, 0, 60258, 0, 0, 61168, 0, 0, 58438, 0, 546, 1820, 0, 0, 58802, 0, 65172, 60986, 0,
    0, 59530, 0, 546, 1638, 0, 65172, 59348, 0, 64990, 58802, 0, 0, 62260, 0, 546, 1273, 0, 64627, 54070, 0, 64990, 182, 0, 0, 59530, 0, 546, 1092};
const int bgsmBetHand[57] = {0, 0, 56072, 0, 0, 64626, 0, 62624, 2912, 0, 0, 60258, 0, 0, 61168, 0, 0, 62988, 0, 546, 1820, 0, 0, 59712, 0, 0, 59894, 0, 0,
    62624, 0, 546, 2548, 0, 0, 61896, 0, 0, 59166, 0, 0, 64808, 0, 546, 1819, 0, 0, 52978, 0, 0, 53160, 0, 0, 57710, 0, 546, 1092};
const int bgsmReleaseHand[57] = {0, 0, 61896, 0, 0, 364, 0, 62624, 3640, 0, 0, 60258, 0, 0, 61168, 0, 0, 63352, 0, 546, 2002, 0, 0, 59712, 0, 0, 59894, 0, 0,
    62806, 0, 546, 2730, 0, 0, 61896, 0, 0, 59166, 0, 0, 64990, 0, 546, 2183, 0, 0, 52978, 0, 0, 53160, 0, 0, 57710, 0, 546, 1092};
const shen_name bgsmSpots[10] = {SHEN_NAME4('D', 'U', 'M', '0'), SHEN_NAME4('D', 'U', 'M', '1'), SHEN_NAME4('D', 'U', 'M', '2'), SHEN_NAME4('D', 'U', 'M', '3'),
    SHEN_NAME4('D', 'U', 'M', '4'), SHEN_NAME4('D', 'U', 'M', '5'), SHEN_NAME4('D', 'U', 'M', '6'), SHEN_NAME4('D', 'U', 'M', '7'),
    SHEN_NAME4('D', 'U', 'M', '8'), 0xffffffffu};
#if !defined(SHENMUE_TARGET_S2_DC_US) && !defined(SHENMUE_TARGET_S2_DC_EU)
#include "bgsm_actor_tables.hpp"
#endif
BgsmChoice bgsmChoices0[4] = {{2, -1, 1, 3, 2, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, -1, 2, -1, 3, -1}};
BgsmChoice bgsmChoices1[9] = {{2, -1, 5, 6, 1, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 1, 1},
    {1, -1, 4, 0, 1, 2}, {2, -1, 0, 7, 1, 4}, {3, -1, 6, 8, 1, 5}, {3, -1, 7, -1, 1, 6}};
BgsmChoice bgsmChoices2[9] = {{2, -1, 5, 6, 1, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 1, 1},
    {1, -1, 4, 0, 1, 2}, {2, -1, 0, 7, 1, 4}, {3, -1, 6, 8, 1, 5}, {3, -1, 7, -1, 1, 6}};
BgsmChoice bgsmChoices3[9] = {{2, -1, 5, 6, 0, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 0, 1},
    {1, -1, 4, 0, 0, 2}, {2, -1, 0, 7, 0, 4}, {3, -1, 6, 8, 0, 5}, {3, -1, 7, -1, 0, 6}};
BgsmChoice bgsmChoices4[9] = {{2, -1, 5, 6, 0, 3}, {-1, 4, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, 7, 2, -1, 3, -1}, {1, -1, -1, 5, 0, 1},
    {1, -1, 4, 0, 0, 2}, {2, -1, 0, 7, 0, 4}, {3, -1, 6, 8, 0, 5}, {3, -1, 7, -1, 0, 6}};
BgsmChoice bgsmChoices5[4] = {{2, -1, 1, 3, 5, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 2, -1}, {-1, -1, 2, -1, 3, -1}};
BgsmChoice bgsmChoices6[4] = {{2, -1, 1, 3, 5, -1}, {-1, -1, -1, 2, 4, -1}, {-1, 0, 1, 3, 0, -1}, {-1, -1, 2, -1, 3, -1}};
unsigned int bgsmCombinations[7] = {5, 6, 3, 1, 5, 36, 33};
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#if defined(SHENMUE_TARGET_S2_DC_EU)
char *bgsmChoiceDescriptions[8] = {"●緑Wai Sik", "", "●緑Chow", "●緑Small", "●緑Big", "●緑Zhen Zhong", "●緑Yidian Pair of ", "●緑Yidian Wai Sik of "};
#else
char *bgsmChoiceDescriptions[8] = {"Wai Sik", "", "Chow", "Small", "Big", "Zhen Zhong", "Yidian Pair of ", "Yidian Wai Sik of "};
#endif
#include "bgsm_actor_tables.hpp"
#endif
static int bgsmOpponentPose, bgsmInfoPlayed, bgsmOpponentIndex, bgsmStartingCash;
static char bgsmVoicePrefixes[4][16], bgsmVoices[16][12];
shen_name bgsmCharacters[3] = {BGSM_RYO, SHEN_NAME4('K', 'Y', 'O', '_'), 0xffffffffu};
int bgsmVoiceCount = 0;
