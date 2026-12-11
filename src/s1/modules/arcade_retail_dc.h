#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODULES_ARCADE_RETAIL_DC_HPP)
#define SHENMUE_S1_MODULES_ARCADE_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/modules/arcade_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/date_time_dc.h"

#define TASK_HANG ((shen_name)(SHEN_NAME4('H', 'A', 'N', 'G')))
#define kArcadeWorkAddress ((uintptr_t)(0x0c400000))
enum { kArcadeWorkBytes = 0x800000 };
#define kHangOnImageAddress ((uintptr_t)(0x0c600000))
#define kHangOnEntryAddress ((uintptr_t)(0x0c400000 + 0xa))

struct HangOnModuleRanking {
    uint8_t scoreBcd[4];
    char initials[4];
    uint32_t retained;
};
struct HangOnModuleWork {
    int32_t demo;
    HangOnModuleRanking rankings[20];
    SHEN_BYTE retained0f4[0x3c0];
};
struct HangOnModuleHost {
    HangOnModuleWork *work;
    SHEN_BYTE *audioWork;
};






extern HangOnModuleHost g_hangOnModuleHost;

GameDateTime *CalculateElapsedTime();
const GameDateTime *GetArcadeDeadline();
void Reinit_Shenmue();
void EncodeArcadeScoreBcd(int32_t score, uint8_t *digits);
void HangOnCreate(TaskData *data);

#endif

#endif
