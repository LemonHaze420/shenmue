#if !defined(__cplusplus) && !defined(SHENMUE_S1_ARCADE_SCORES_HPP)
#define SHENMUE_S1_ARCADE_SCORES_HPP
#include "shenmue_dc.h"
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct ArcadeScoreEntry {
    uint32_t score;
    char initials[3];
    uint8_t reserved[5];
};
#pragma pack(pop)

typedef char ArcadeScoreLayoutCheck[(sizeof(ArcadeScoreEntry) == 0x0c) ? 1 : -1];

extern SHEN_ARRAY(ArcadeScoreEntry, 20, g_spaceHarrierScores);
extern SHEN_ARRAY(ArcadeScoreEntry, 20, g_hangOnScores);
void Arcade_InitDefaultHangOnRanking();
void Arcade_InitDefaultSpaceHarrierRanking();


extern const uint8_t kHangOnDefaultRankingImage[20][12];

extern const uint8_t kSpaceHarrierDefaultRanking[20][10];

#endif
