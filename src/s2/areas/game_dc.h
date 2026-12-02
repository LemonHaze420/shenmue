#ifndef SHENMUE_S2_AREAS_GAME_DC_H
#define SHENMUE_S2_AREAS_GAME_DC_H
#define GAME_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define GAME_MACHINE SHEN_NAME4('D', 'G', 'A', 'M')
#define GAME_ARENA SHEN_NAME4('Q', 'J', 'B', 'T')
#define GAME_INVALID 0xffffffffU
#if defined(SHENMUE_TARGET_S2_DC_EU)
#define GAME_PLAY_CHOICE 36
#define GAME_QUIT_CHOICE 23
#else
#define GAME_PLAY_CHOICE 74
#define GAME_QUIT_CHOICE 75
#endif
#endif
