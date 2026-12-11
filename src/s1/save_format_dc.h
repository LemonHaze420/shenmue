#if !defined(__cplusplus) && !defined(SHENMUE_S1_SAVE_FORMAT_HPP)
#define SHENMUE_S1_SAVE_FORMAT_HPP
#include "shenmue_dc.h"
#include "common/types_dc.h"
#include "s1/arcade_scores_dc.h"
#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define kS1SaveIdentifier ((shen_name)(SHEN_NAME4('S', 'H', 'E', 'E')))
enum { kS1SaveVersion = 0x10e };
enum { kS1SaveImageSize = 0xa000 };
enum { kS1SaveInternalHeaderOffset = 0x680 };
enum { kS1SaveSummaryOffset = 0x740 };
enum { kS1SaveMainBlockOffset = 0x2000 };
enum { kS1SaveGlobalStatsOffset = 0x6800 };

#if SHENMUE_IS_DEMO
#pragma pack(push, 1)
struct TrialSavedGameState {
    float version;
    int32_t sceneId;
    uint32_t areaId;
    uint32_t entryPoint;
    uint8_t playerStats[0x34];
    uint8_t dateTime[10];
    uint8_t scenarioBits[8];
    uint8_t shenmueFlags[128];
    uint8_t scenarioSteps[32];
    uint8_t inventory[256];
    uint8_t reserved1f6[2];
    float scenarioStep;
    uint32_t arcadeScores[8];
    uint32_t checksum;
};
#pragma pack(pop)





extern TrialSavedGameState g_trialSavedGameState;
void S1Save_CaptureTrialState();
uint32_t S1Save_CalculateTrialChecksum(uint32_t count, const void *data);
void S1Save_CaptureTrialStateTo(TrialSavedGameState *save);
int32_t S1Save_ValidateTrialState(const TrialSavedGameState *save);
int32_t S1Save_RestoreTrialStateFrom(const TrialSavedGameState *save);
int32_t S1Save_RestoreTrialState();
#endif

struct S1SaveImage {
    SHEN_ARRAY(uint8_t, kS1SaveImageSize, bytes) SHEN_DEFAULT(SHEN_ZERO);
};

struct S1SaveDateTime {
    uint16_t year SHEN_DEFAULT({});
    uint8_t month SHEN_DEFAULT({});
    uint8_t day SHEN_DEFAULT({});
    uint8_t hour SHEN_DEFAULT({});
    uint8_t minute SHEN_DEFAULT({});
    uint8_t second SHEN_DEFAULT({});
    uint8_t dayOfWeek SHEN_DEFAULT({});
};

#pragma pack(push, 1)

struct S1SaveSummary {
    S1SaveDateTime systemTime;
    S1SaveDateTime gameTime;
    int16_t numberOfSaves;
    int16_t actNumber;
    uint16_t scenarioStep;
    int16_t sceneId;
    uint32_t areaId;
    int32_t entryId;
    uint32_t mainBlockCrc;
    uint8_t saveState;
    uint8_t unknown25[27];
};

struct BookkeepingRefreshStatus {
    uint32_t isLoaded SHEN_DEFAULT({});
    uint32_t hasProgress SHEN_DEFAULT({});
};

struct BookkeepingCache {
    SHEN_ARRAY(uint8_t, 0x1800, globalStatsMirror) SHEN_DEFAULT(SHEN_ZERO);
    uint8_t aggregateSaveProgress SHEN_DEFAULT({});
    uint8_t progressReserved[3] SHEN_DEFAULT(SHEN_ZERO);
    SHEN_ARRAY(S1SaveSummary, 10, saveSummaries) SHEN_DEFAULT(SHEN_ZERO);
    BookkeepingRefreshStatus refreshStatus SHEN_DEFAULT({});
};
#pragma pack(pop)








extern BookkeepingCache g_bookkeepingStatsCache;

struct S1SaveMetadata {
    S1SaveDateTime systemTime SHEN_DEFAULT({});
    S1SaveDateTime gameTime SHEN_DEFAULT({});
    int16_t numberOfSaves SHEN_DEFAULT({});
    int16_t actNumber SHEN_DEFAULT({});
    uint16_t scenarioStep SHEN_DEFAULT({});
    int16_t sceneId SHEN_DEFAULT({});
    uint32_t areaId SHEN_DEFAULT({});
    int32_t entryId SHEN_DEFAULT({});
    uint8_t saveState SHEN_DEFAULT({});
    uint8_t progress SHEN_DEFAULT({});
};

#define kPassportSaveIdentifier ((shen_name)(SHEN_NAME4('S', 'H', 'E', 'U')))
enum { kPassportSaveVersion = 0xfa };
SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 4, kVmuEyecatchSizes) = {0, 0x1f80, 0x11c0, 0x800};

struct PassportSaveProgress {
    uint8_t progress SHEN_DEFAULT({});
    SHEN_ARRAY(int16_t, 512, inventoryItemIds) SHEN_DEFAULT(SHEN_ZERO);
    int16_t inventoryItemCount SHEN_DEFAULT({});
};

enum SHEN_ENUM_CLASS S1SaveResult SHEN_ENUM_BASE(uint8_t) {
    Success = 0,
    Unavailable,
    InvalidArgument,
    InvalidSize,
    InvalidHeader,
    InvalidChecksum,
    InvalidData,
    OpenFailed,
    ReadFailed,
    WriteFailed,
    CommitFailed
};

bool S1Save_ValidatePassportIdentity(const void *header) noexcept;
S1SaveResult S1Save_DecodePassportProgress(SHEN_CREF(S1SaveImage) image, PassportSaveProgress *progress);
void S1Save_InitializeImage(S1SaveImage *image);
void shenUpdateFighterStats(S1SaveImage *image);
S1SaveResult S1Save_Capture(S1SaveImage *image, bool skipHomeSnapshotUpdate);
S1SaveResult S1Save_Validate(SHEN_CREF(S1SaveImage) image);
void S1Save_PrepareStorageWrite(S1SaveImage *image);
S1SaveResult S1Save_Apply(SHEN_CREF(S1SaveImage) image, int32_t block);
void S1Save_ApplyPendingMapStartState();
extern uint8_t g_homeSnapshotApplyPending;
extern int32_t g_loadedSaveBlock;

uint32_t S1SettingsFlags_Get();
void S1SettingsFlags_Set(uint32_t flags);

#endif
