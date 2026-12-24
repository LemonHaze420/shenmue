#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODULES_HARRIER_RETAIL_DC_HPP)
#define SHENMUE_S1_MODULES_HARRIER_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/modules/arcade_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#define TASK_HARR ((shen_name)(SHEN_NAME4('H', 'A', 'R', 'R')))
#define kHarrierArchiveAddress ((uintptr_t)(0x0c508000))
static const uintptr_t kHarrierArchiveDataAddress = 0x0c508000 + 0x10;
#define kHarrierEntryAddress ((uintptr_t)(0x0c410000))
#define kHarrierInflateWindowAddress ((uintptr_t)(0x0c500000))
#define kHarrierInflateScratchAddress ((uintptr_t)(0x0c504000))
#define kHarrierBootDriverAddress ((uintptr_t)(0x0c800000))
#define kHarrierSoundDriverAddress ((uintptr_t)(0x0c810000))
#define kHarrierSoundBankAddress ((uintptr_t)(0x0c820000))
#define kHarrierAicaBootDriverAddress ((uintptr_t)(0xa452c000))
enum { kHarrierHostImportCount = 74 };

struct HarrierModuleRanking {
    uint8_t scoreBcd[4];
    char initials[4];
    SHEN_BYTE retained08[2];
};

struct HarrierModuleWork {
    SHEN_BYTE retained00[8];
    int32_t credits;
    SHEN_BYTE retained0c[4];
    int32_t creditsUsed;
    uint8_t lastScoreBcd[4];
    SHEN_BYTE retained18[4];
    HarrierModuleRanking rankings[20];
};

struct HarrierArchiveHeader {
    SHEN_BYTE retained00[0xc];
    uint32_t entriesOffset;
};

struct HarrierArchiveEntry {
    SHEN_BYTE retained00[0xc];
    uint32_t dataOffset;
    uint32_t compressedBytes;
};










extern const HarrierModuleRanking kHarrierPracticeRankings[7];

extern const SHEN_ARRAY(uintptr_t, kHarrierHostImportCount, g_harrierHostImports);
void HarrierModule(TaskData *parameter);

#endif

#endif
