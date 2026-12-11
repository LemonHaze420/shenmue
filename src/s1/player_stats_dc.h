#if !defined(__cplusplus) && !defined(SHENMUE_S1_PLAYER_STATS_HPP)
#define SHENMUE_S1_PLAYER_STATS_HPP
#include "common/types_dc.h"
#include "shenmue_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct PlayerStatShadowRecord {
    uint32_t bestValue SHEN_DEFAULT({});
    uint32_t count SHEN_DEFAULT({});
    uint32_t accumulatedValue SHEN_DEFAULT({});
};



#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define g_playerStatShadowRecords (g_playerStats.shadowRecords)
#else
extern SHEN_ARRAY(PlayerStatShadowRecord, 4, g_playerStatShadowRecords);
#endif

#pragma pack(push, 1)
struct PlayerStatSparsePairSlot {
    uint8_t key0 SHEN_DEFAULT({});
    uint8_t key1 SHEN_DEFAULT({});
    uint8_t value SHEN_DEFAULT({});
};

#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct MoveLearningCounts {
    uint8_t retained05;
    uint8_t learnedMoveCount;
};

struct DartsModeFrameState {
    uint32_t activeFrameSlots[32];
    uint32_t segaCoinsMaximum;
};

struct Weighted70ManBattleStats {
    uint8_t retained00[8];
    uint16_t count[2];
    uint16_t average[2];
};
#endif

struct PlayerStatsPages {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    union {
        uint8_t unknown000[0x2] SHEN_DEFAULT({});
        uint16_t saveCount;
    } u;
#else
    uint8_t unknown000[0x2] SHEN_DEFAULT({});
#endif
    uint16_t strayCatAffinityPoints SHEN_DEFAULT({});
    uint8_t strayCatInteractionCount SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    union {
        uint8_t unknown005[0x2] SHEN_DEFAULT({});
        MoveLearningCounts learning;
    } u1;
#else
    uint8_t unknown005[0x2] SHEN_DEFAULT({});
#endif
    uint8_t statU8_2 SHEN_DEFAULT({});
    uint16_t searchEnterCount SHEN_DEFAULT({});
    uint16_t searchSelectCount SHEN_DEFAULT({});
    uint32_t noInputFrameCount SHEN_DEFAULT({});
    uint32_t ctrlInitializedFrameCount SHEN_DEFAULT({});
    uint32_t nonNeutralNonRunAnimFrameCount SHEN_DEFAULT({});
    uint32_t runAnimFrameCount SHEN_DEFAULT({});
    uint32_t motorcycleRideFrameCountTotal SHEN_DEFAULT({});
    uint32_t motorcycleRaceBestTimeFrames SHEN_DEFAULT({});
    uint32_t statU32_1 SHEN_DEFAULT({});
    uint32_t statU32_0 SHEN_DEFAULT({});
    uint16_t statU16_0 SHEN_DEFAULT({});
    uint16_t statU16_1 SHEN_DEFAULT({});
    uint32_t statU32_2 SHEN_DEFAULT({});
    uint32_t bestCompositeTime SHEN_DEFAULT({});
    uint16_t dartsModePlayCountSlots[16] SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    union {
        uint32_t dartsModeActiveFrameSlots[33] SHEN_DEFAULT({});
        DartsModeFrameState darts;
    } u2;
#else
    uint32_t dartsModeActiveFrameSlots[33] SHEN_DEFAULT({});
#endif
    uint32_t slotMachineCashInTotal SHEN_DEFAULT({});
    uint8_t unknown0E0[0x4] SHEN_DEFAULT({});
    uint16_t slotMachinePlayCountBySlot[16] SHEN_DEFAULT({});
    uint32_t slotMachineTotalBetBySlot[16] SHEN_DEFAULT({});
    uint32_t slotMachineTotalWinBySlot[16] SHEN_DEFAULT({});
    PlayerStatSparsePairSlot sparsePairU8Slots[127] SHEN_DEFAULT({});
    uint8_t sparsePairTerminatorPadding[0x3] SHEN_DEFAULT({});
    uint16_t motorcycleRoadEdgeHitCount SHEN_DEFAULT({});
    uint16_t notebookOpenCount SHEN_DEFAULT({});
    uint8_t helpCounts[0x80] SHEN_DEFAULT({});
    uint32_t playerStatFlags SHEN_DEFAULT({});
    uint8_t indexedU8Table1[32] SHEN_DEFAULT({});
    uint16_t matrix4x8U16[32] SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SHEN_ARRAY(int32_t, 256, scenarioStepElapsedSeconds) SHEN_DEFAULT(SHEN_ZERO);
#else
    uint8_t unknown3EC[0x400] SHEN_DEFAULT({});
#endif
    uint8_t charaItemCounts[512] SHEN_DEFAULT({});
    uint8_t spotVisitCounts[128] SHEN_DEFAULT({});
    uint16_t areaIdleFrameCountSlots[128] SHEN_DEFAULT({});
    uint16_t strayCatSceneVisitCountSlots[16] SHEN_DEFAULT({});
    uint16_t indexedU16Table3[8] SHEN_DEFAULT({});
    uint8_t save70MBSamples[0x10] SHEN_DEFAULT({});
    uint32_t bestTimeTicks SHEN_DEFAULT({});
    uint32_t stateTick70MB SHEN_DEFAULT({});
    uint8_t indexedU8Table0[16] SHEN_DEFAULT({});
    uint16_t playerCombatContactCounts[128] SHEN_DEFAULT({});
    uint16_t playerCombatConfirmedHitCounts[128] SHEN_DEFAULT({});
    uint32_t vfBestFightTicks[32] SHEN_DEFAULT({});
    uint8_t vfHpRegenProfiles[32] SHEN_DEFAULT({});
    uint16_t totalDefeatsDeltaAccum SHEN_DEFAULT({});
    uint16_t attemptCount70MB SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define PSP_U3 u3.
    union {
        uint8_t timeAccum70MB[0x10] SHEN_DEFAULT({});
        Weighted70ManBattleStats weighted70MB;
    } u3;
#else
#define PSP_U3
    uint8_t timeAccum70MB[0x10] SHEN_DEFAULT({});
#endif
    uint8_t timeCap70MB[32] SHEN_DEFAULT({});
    uint8_t counter1_70MB SHEN_DEFAULT({});
    uint8_t counter0_70MB SHEN_DEFAULT({});
    uint8_t statU8_0 SHEN_DEFAULT({});
    uint8_t statU8_1 SHEN_DEFAULT({});
    uint16_t motorcycleRaceAttemptCount SHEN_DEFAULT({});
    uint16_t totalDefeated70MB SHEN_DEFAULT({});
    uint32_t bestSegmentTime SHEN_DEFAULT({});
    uint16_t indexedU16Table0[6] SHEN_DEFAULT({});
    uint32_t slotMachinePlayFramesBySlot[16] SHEN_DEFAULT({});
    uint32_t shugyoCourseActiveFrameSlots[5] SHEN_DEFAULT({});
    uint16_t shugyoCourseClearCountSlots[5] SHEN_DEFAULT({});
    uint8_t unknownF0E[0x52] SHEN_DEFAULT({});
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    uint8_t unknownF60[0xa0] SHEN_DEFAULT({});
#endif
};
#pragma pack(pop)




















struct CassetteTapeState {
    uint8_t count SHEN_DEFAULT({});
    uint8_t id SHEN_DEFAULT({0xff});
};

#if SHENMUE_IS_DEMO
struct TrialInventoryEntry {
    int16_t itemId;
    int16_t count;
};
struct TrialInventoryMetadata {
    int16_t values[3];
};
struct TrialMoveSetState {
    float learnValue[16];
    int16_t moveId[16];
    uint8_t count;
    uint8_t selection;
    uint16_t reserved;
};




extern const float kTrialMoveProgress[3][13];
bool AddTrialInventoryItem(uint8_t itemId, int16_t amount, int16_t attribute);
void RebuildTrialInventory();
void SetTrialInventoryItemAttribute(uint8_t itemId, int16_t attribute);
uint8_t RemoveTrialInventoryItem(uint8_t itemId, int16_t amount);
extern int32_t g_trialInventoryControl;
extern int16_t g_inventoryOwnedEntryCount;
extern int16_t g_inventoryOwnedItemCount;
extern int16_t g_inventorySlotsPerPage;
extern int8_t g_inventorySelectionPage;
extern int8_t g_inventorySelectionSlot;
extern int8_t g_inventoryPageCount;
extern int8_t g_inventorySelectedItem;
extern int32_t g_inventoryDirty;
#endif

struct MoveSetRuntimeState {
    SHEN_ARRAY(uint16_t, 20, learnValue) SHEN_DEFAULT(SHEN_ZERO);
    SHEN_ARRAY(uint16_t, 20, moveValue) SHEN_DEFAULT(SHEN_ZERO);
    uint8_t count SHEN_DEFAULT({});
    uint8_t countOrUnknown SHEN_DEFAULT({});
};


#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct PlayerStatsRuntimeState {
    SHEN_ARRAY(int32_t, 4, currentVfSkill);
    uint32_t runtimeFlags;
    int32_t cash;
    uint32_t segaCoins;
    uint16_t alternateHealth;
    uint16_t defaultHealth;
    uint16_t cameraShakeAmount;
    uint16_t fightAssistScale;
    uint32_t settingsFlags;
    uint16_t contextActionMode;
    SHEN_ARRAY(uint8_t, 3, fightInput);
    uint8_t vfHpRegenerationProfile;
    uint16_t reserved2e;
    SHEN_ARRAY(TrialInventoryEntry, 64, trialInventory);
    SHEN_ARRAY(TrialInventoryMetadata, 64, trialInventoryMetadata);
    SHEN_ARRAY(TrialMoveSetState, 3, trialMoveSets);
};








extern uint32_t g_playerSavedFlags;
extern SHEN_ARRAY(uint32_t, 8, g_arcadeHighScores);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#pragma pack(push, 1)
struct PlayerStatsRuntimeState {
    uint32_t savedFlags;
    SHEN_ARRAY(int32_t, 4, currentVfSkill);
    uint32_t runtimeFlags;
    int32_t cash;
    uint32_t segaCoins;
    uint16_t alternateHealth;
    uint16_t defaultHealth;
    uint16_t cameraShakeAmount;
    uint16_t fightAssistScale;
    uint32_t settingsFlags;
    uint16_t contextActionMode;
    uint8_t unknownSettings2e;
    uint8_t unknownSettings2f;
    uint8_t vfHpRegenerationProfile;
    uint8_t reserved31[3];
    PlayerStatsPages pages;
    SHEN_ARRAY(PlayerStatShadowRecord, 4, shadowRecords);
    SHEN_ARRAY(uint8_t, 0x100, inventoryItemCounts0To66);
    SHEN_ARRAY(MoveSetRuntimeState, 3, moveSets);
    uint16_t reserved125a;
    SHEN_ARRAY(uint32_t, 16, arcadeHighScores);
    SHEN_ARRAY(uint8_t, 0x100, inventoryItemCounts67To234);
    SHEN_ARRAY(CassetteTapeState, 32, cassetteTapes);
    SHEN_ARRAY(uint8_t, 16, step);
    SHEN_ARRAY(int16_t, 512, inventoryItemIds);
    int16_t inventoryItemCount;
    int16_t recentItemKeyLatest;
    int16_t recentItemKeyPrevious;
    int16_t recentItemKeyOldest;
    int16_t scenarioStepUniqueItemCount;
    uint16_t reserved17f6;
};
#pragma pack(pop)















#define g_arcadeHighScores (g_playerStats.arcadeHighScores)
extern SHEN_ARRAY(uint16_t, 2, g_batteryLives);
void ResetPlayerRecentItems();
int16_t GetScenarioStepUniqueItemCount();
#endif

extern PlayerStatsRuntimeState g_playerStats;
enum { kArcadeHighScoreCount = SHENMUE_IS_DEMO ? 8 : 16 };
void RegisterInventoryItem(int16_t itemId);
void RegisterInventoryItemGroup(uint16_t groupId);
bool AddInventoryItemCount(uint16_t itemId, uint8_t amount);
uint8_t RemoveInventoryItemCount(uint16_t itemId, uint8_t amount);
uint8_t GetInventoryItemCount(uint16_t itemId);
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
int32_t GetTrialInventoryItemCount(uint8_t itemId);
#endif
void SetOwnedItemMenuInteractive(uint16_t itemId, bool enabled);
bool AddCassetteTapeCount(uint8_t tapeId, uint8_t amount);
uint8_t RemoveCassetteTapeCount(uint8_t tapeId, uint8_t amount);
int16_t GetCassetteTapeCount(uint8_t tapeId);
uint16_t CountOwnedCassetteTapes();
uint32_t GetPlayerSimpleStat(uint32_t command);
void SetPlayerSimpleStat(uint32_t command, uint32_t value);
void ResetInventoryControlValue9();
uint32_t AccessBatteryLife(uint32_t mode, uint8_t index, uint32_t value);
int32_t AccessScenarioStepUniqueItemCount(uint32_t mode);
void UpdateAveragedRuntimeStatPageSlot(int8_t slotIndex, int32_t sampleValue);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
uint32_t ConsumeCassetteUtilityResult();
#else
uint32_t ConsumeCassetteUtilityResult(bool gameStateActive);
#endif
uint32_t SAVE_GetArcadeHighScore(size_t slot);
void SAVE_SetArcadeHighScore(size_t slot, uint32_t value);

extern const uint8_t g_dialogueModeVoiceTextEnable[4][2];
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void RecordArcadeFrames(uint32_t frames);
uint32_t GetVoicePlaybackEnabled();
uint8_t GetLanguage();
uint8_t GetAreaJumpEnabled();
uint8_t GetDialogueMode();
int32_t GetDefaultTriggerLayout();
int32_t GetWeatherMode();
void SetAreaJumpEnabled(uint8_t enabled);
void SetDialogueMode(uint8_t mode);
void SetDefaultTriggerLayout(int32_t enabled);
void SetWeatherMode(int32_t enabled);
#endif
void InitialiseShenmueSettings();
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SetLanguage(uint8_t language);
#endif
void shenInitDefaultSettings();
#if SHENMUE_IS_DEMO
#define g_fightInputSettings (g_playerStats.fightInput)
void SetVfSkillFlags(int8_t mode, uint32_t flags);
void SetAreaJumpEnabled(uint8_t enabled);
uint8_t GetAreaJumpEnabled();
void SetDialogueMode(uint8_t mode);
uint8_t GetDialogueMode();
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void InitializePlayerStatPages(PlayerStatsPages *pages);
#endif
void shenInitDefaultStats();
void shenInitDefaultCassetteInventory();

uint32_t SetPlayerStats(const uint32_t *arguments);
void Script_PlayerStatsUtils(ScenarioContext *context, void *rawParams);

SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 301, kValidCharaNames) = {SHEN_ARRAY_BEGIN SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('S', 'O', 'R', 'Y'),
    SHEN_NAME4('I', 'W', 'A', 'O'), SHEN_NAME4('J', 'A', 'K', 'R'), SHEN_NAME4('F', 'U', 'K', 'U'), SHEN_NAME4('I', 'N', 'E', '_'),
    SHEN_NAME4('K', 'I', 'S', 'Y'), SHEN_NAME4('T', 'A', 'I', 'J'), SHEN_NAME4('C', 'H', 'A', 'I'), SHEN_NAME4('K', 'U', 'R', 'A'),
    SHEN_NAME4('K', 'U', 'R', 'B'), SHEN_NAME4('K', 'A', 'M', 'E'), SHEN_NAME4('J', 'I', 'M', 'Y'), SHEN_NAME4('T', 'O', 'N', 'Y'),
    SHEN_NAME4('S', 'M', 'T', 'H'), SHEN_NAME4('A', 'K', 'M', 'I'), SHEN_NAME4('Y', 'O', 'K', 'O'), SHEN_NAME4('Y', 'U', 'K', 'K'),
    SHEN_NAME4('S', 'Y', 'Z', 'U'), SHEN_NAME4('J', 'U', 'K', 'Y'), SHEN_NAME4('O', 'I', 'S', 'I'), SHEN_NAME4('N', 'A', 'M', 'S'),
    SHEN_NAME4('S', 'E', 'T', 'A'), SHEN_NAME4('M', 'T', 'U', 'K'), SHEN_NAME4('H', 'O', 'R', 'S'), SHEN_NAME4('S', 'N', 'K', 'C'),
    SHEN_NAME4('Y', 'O', 'S', 'E'), SHEN_NAME4('M', 'R', 'I', 'G'), SHEN_NAME4('N', 'I', 'T', 'O'), SHEN_NAME4('T', 'S', 'U', 'C'),
    SHEN_NAME4('H', 'A', 'T', 'O'), SHEN_NAME4('I', 'T', 'O', 'I'), SHEN_NAME4('T', 'U', 'R', 'U'), SHEN_NAME4('K', 'U', 'R', 'I'),
    SHEN_NAME4('A', 'O', 'K', 'I'), SHEN_NAME4('M', 'A', 'D', 'A'), SHEN_NAME4('E', 'T', 'K', 'O'), SHEN_NAME4('B', 'U', 'S', 'S'),
    SHEN_NAME4('T', 'O', 'M', '_'), SHEN_NAME4('H', 'I', 'R', 'A'), SHEN_NAME4('H', 'I', 'S', 'A'), SHEN_NAME4('Y', 'U', 'R', 'I'),
    SHEN_NAME4('N', 'A', 'N', 'S'), SHEN_NAME4('H', 'R', 'K', 'O'), SHEN_NAME4('A', 'K', 'S', 'K'), SHEN_NAME4('M', 'R', 'U', 'A'),
    SHEN_NAME4('H', 'O', 'N', 'D'), SHEN_NAME4('O', 'N', 'R', 'R'), SHEN_NAME4('T', 'A', 'T', 'M'), SHEN_NAME4('K', 'Y', 'U', 'R'),
    SHEN_NAME4('U', 'N', 'O', '_'), SHEN_NAME4('K', 'Y', 'O', 'H'), SHEN_NAME4('A', 'S', 'D', 'A'), SHEN_NAME4('Y', 'A', 'M', 'A'),
    SHEN_NAME4('M', 'I', 'S', 'M'), SHEN_NAME4('K', 'O', 'N', 'D'), SHEN_NAME4('R', 'N', 'K', 'T'), SHEN_NAME4('N', 'O', 'R', 'K'), 0x00000000u,
    SHEN_NAME4('Y', 'N', 'H', 'S'), SHEN_NAME4('K', 'K', 'B', 'N'), SHEN_NAME4('Y', 'O', 'P', 'A'), SHEN_NAME4('C', 'A', 'T', 'M'),
    SHEN_NAME4('K', 'J', 'I', 'Y'), 0x00000000u, SHEN_NAME4('E', 'I', 'I', 'U'), SHEN_NAME4('P', 'E', 'D', 'R'), SHEN_NAME4('P', 'A', 'U', 'R'),
    SHEN_NAME4('T', 'O', 'M', '1'), SHEN_NAME4('K', 'E', 'B', 'A'), SHEN_NAME4('K', 'E', 'B', 'B'), SHEN_NAME4('K', 'E', 'B', 'C'),
    SHEN_NAME4('K', 'E', 'B', 'D'), SHEN_NAME4('S', 'T', 'P', '1'), SHEN_NAME4('S', 'A', 'G', 'A'), SHEN_NAME4('M', 'S', 'Y', 'U'),
    SHEN_NAME4('R', 'Y', 'B', 'I'), SHEN_NAME4('K', 'Y', 'A', 'S'), SHEN_NAME4('S', 'I', 'I', 'N'), SHEN_NAME4('S', 'K', 'G', 'K'), 0x00000000u,
    SHEN_NAME4('K', 'I', 'M', '_'), 0x00000000u, SHEN_NAME4('M', 'I', 'K', 'M'), SHEN_NAME4('N', 'S', 'M', 'R'), SHEN_NAME4('T', 'K', 'Y', 'M'),
    SHEN_NAME4('M', 'T', 'U', 'R'), SHEN_NAME4('E', 'D', 'S', 'T'), SHEN_NAME4('M', 'Y', 'K', 'N'), SHEN_NAME4('T', 'M', 'N', 'Y'),
    SHEN_NAME4('M', 'Y', 'T', 'Y'), SHEN_NAME4('H', 'R', 'O', 'T'), SHEN_NAME4('K', 'Y', 'K', 'W'), SHEN_NAME4('M', 'W', 'A', 'K'),
    SHEN_NAME4('M', 'K', 'I', 'I'), SHEN_NAME4('H', 'R', 'E', 'O'), SHEN_NAME4('S', 'C', 'K', 'O'), SHEN_NAME4('E', 'I', 'K', 'K'),
    SHEN_NAME4('K', 'U', 'K', 'T'), SHEN_NAME4('J', 'O', 'H', 'N'), 0x00000000u, SHEN_NAME4('C', 'M', 'A', 'L'), SHEN_NAME4('S', 'A', 'T', 'M'),
    SHEN_NAME4('B', 'I', 'K', 'A'), SHEN_NAME4('B', 'I', 'K', 'B'), SHEN_NAME4('T', 'M', 'M', 'R'), SHEN_NAME4('M', 'E', 'Y', 'S'),
    SHEN_NAME4('T', 'Y', 'H', 'G'), SHEN_NAME4('K', 'J', 'H', 'S'), SHEN_NAME4('T', 'Y', 'M', 'K'), 0x00000000u, 0x00000000u, SHEN_NAME4('S', 'I', 'N', 'D'),
    SHEN_NAME4('M', 'A', 'S', 'R'), SHEN_NAME4('O', 'N', 'O', '_'), SHEN_NAME4('M', 'I', 'K', 'I'), SHEN_NAME4('H', 'A', 'T', 'R'), 0x00000000u,
    SHEN_NAME4('Y', 'A', 'M', 'O'), SHEN_NAME4('N', 'O', 'M', 'R'), SHEN_NAME4('M', 'E', 'G', 'M'), SHEN_NAME4('M', 'A', 'Y', 'M'),
    SHEN_NAME4('Y', 'K', 'D', 'M'), SHEN_NAME4('Y', 'O', 'S', '1'), SHEN_NAME4('Y', 'O', 'S', '2'), SHEN_NAME4('Y', 'O', 'B', '1'),
    SHEN_NAME4('Y', 'O', 'B', '2'), SHEN_NAME4('Y', 'J', 'J', 'I'), SHEN_NAME4('Y', 'B', 'B', 'A'), SHEN_NAME4('S', 'U', 'M', 'I'),
    SHEN_NAME4('K', 'O', 'M', 'N'), SHEN_NAME4('S', 'A', 'J', 'O'), 0x00000000u, SHEN_NAME4('S', 'K', 'M', 'T'), SHEN_NAME4('K', 'O', 'T', 'A'),
    SHEN_NAME4('Y', 'A', 'S', 'U'), SHEN_NAME4('K', 'A', 'Y', 'O'), 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, SHEN_NAME4('T', 'T', 'Y', 'A'),
    SHEN_NAME4('S', 'O', 'B', 'A'), SHEN_NAME4('A', 'S', 'O', 'U'), SHEN_NAME4('H', 'I', 'N', 'A'), SHEN_NAME4('Y', 'S', 'H', 'Y'),
    SHEN_NAME4('M', 'J', 'N', 'T'), 0x00000000u, SHEN_NAME4('K', 'K', 'E', 'N'), SHEN_NAME4('T', 'K', 'N', 'B'), SHEN_NAME4('T', 'O', 'S', 'K'),
    SHEN_NAME4('S', 'E', 'R', 'A'), SHEN_NAME4('H', 'M', 'R', 'O'), SHEN_NAME4('B', 'S', 'J', 'M'), SHEN_NAME4('B', 'O', 'B', '_'),
    SHEN_NAME4('F', 'K', 'S', 'M'), SHEN_NAME4('K', 'J', 'M', 'A'), SHEN_NAME4('N', 'R', 'S', 'K'), SHEN_NAME4('A', 'S', 'N', 'O'),
    SHEN_NAME4('N', 'A', 'K', 'A'), SHEN_NAME4('N', 'M', 'K', 'I'), SHEN_NAME4('Y', 'M', 'G', 'C'), SHEN_NAME4('K', 'O', 'G', 'A'),
    SHEN_NAME4('T', 'M', 'R', 'A'), SHEN_NAME4('M', 'I', 'T', 'A'), SHEN_NAME4('Y', 'A', 'Y', 'I'), SHEN_NAME4('H', 'T', 'S', 'I'),
    SHEN_NAME4('J', 'O', 'E', '_'), SHEN_NAME4('S', 'A', 'K', 'I'), SHEN_NAME4('M', 'I', 'H', 'O'), SHEN_NAME4('E', 'N', 'D', 'O'),
    SHEN_NAME4('Y', 'O', 'S', 'I'), SHEN_NAME4('T', 'K', 'S', 'A'), SHEN_NAME4('T', 'A', 'G', 'W'), SHEN_NAME4('R', 'Y', 'K', 'O'),
    SHEN_NAME4('I', 'R', 'I', 'E'), SHEN_NAME4('K', 'U', 'R', 'T'), SHEN_NAME4('H', 'A', 'N', 'A'), SHEN_NAME4('S', 'I', 'M', 'Z'), 0x00000000u,
    SHEN_NAME4('T', 'T', 'A', 'Y'), SHEN_NAME4('D', 'I', 'C', 'K'), SHEN_NAME4('M', 'A', 'R', 'K'), SHEN_NAME4('R', 'B', 'R', 'T'),
    SHEN_NAME4('H', 'A', 'R', 'Y'), SHEN_NAME4('J', 'O', 'N', 'Z'), SHEN_NAME4('T', 'A', 'K', 'I'), SHEN_NAME4('H', 'I', 'R', 'I'),
    SHEN_NAME4('T', 'A', 'K', 'E'), SHEN_NAME4('A', 'K', 'T', 'G'), SHEN_NAME4('T', 'O', 'K', 'I'), SHEN_NAME4('K', 'N', 'J', 'I'),
    SHEN_NAME4('R', 'I', 'K', 'A'), SHEN_NAME4('S', 'T', 'S', 'I'), SHEN_NAME4('G', 'O', 'R', 'O'), SHEN_NAME4('M', 'K', 'M', 'R'),
    SHEN_NAME4('T', 'D', 'S', 'I'), SHEN_NAME4('H', 'R', 'N', 'O'), 0x00000000u, SHEN_NAME4('K', 'U', 'D', 'O'), SHEN_NAME4('M', 'U', 'R', 'I'),
    SHEN_NAME4('F', 'L', 'D', '1'), SHEN_NAME4('F', 'L', 'D', '2'), SHEN_NAME4('F', 'L', 'D', '3'), SHEN_NAME4('F', 'L', 'D', '4'),
    SHEN_NAME4('F', 'L', 'D', '5'), SHEN_NAME4('F', 'L', 'D', '6'), SHEN_NAME4('F', 'L', 'D', '7'), SHEN_NAME4('F', 'L', 'D', '8'),
    SHEN_NAME4('F', 'L', 'D', '9'), SHEN_NAME4('F', 'L', 'D', 'A'), SHEN_NAME4('F', 'L', 'D', 'B'), SHEN_NAME4('F', 'L', 'D', 'C'),
    SHEN_NAME4('F', 'L', 'D', 'D'), SHEN_NAME4('K', 'E', 'B', 'E'), SHEN_NAME4('K', 'E', 'B', 'F'), SHEN_NAME4('K', 'E', 'B', 'G'),
    SHEN_NAME4('K', 'E', 'B', 'H'), SHEN_NAME4('K', 'E', 'B', 'I'), SHEN_NAME4('K', 'E', 'B', 'J'), SHEN_NAME4('K', 'E', 'B', 'K'),
    SHEN_NAME4('K', 'E', 'B', 'L'), SHEN_NAME4('Y', 'O', 'H', 'I'), SHEN_NAME4('N', 'G', 'A', 'I'), SHEN_NAME4('I', 'T', 'O', 'H'),
    SHEN_NAME4('S', 'K', 'R', 'D'), SHEN_NAME4('Y', 'J', 'I', 'H'), SHEN_NAME4('T', 'J', 'M', 'A'), SHEN_NAME4('J', 'O', 'N', 'O'),
    SHEN_NAME4('U', 'D', 'G', 'W'), SHEN_NAME4('O', 'K', 'Y', 'S'), SHEN_NAME4('I', 'S', 'D', 'A'), SHEN_NAME4('M', 'U', 'R', 'A'),
    SHEN_NAME4('S', 'N', 'G', 'A'), SHEN_NAME4('M', 'I', 'T', 'I'), SHEN_NAME4('M', 'S', 'T', 'A'), SHEN_NAME4('M', 'R', 'S', 'K'),
    SHEN_NAME4('M', 'N', 'W', 'A'), SHEN_NAME4('H', 'T', 'N', 'K'), SHEN_NAME4('H', 'R', 'S', 'K'), SHEN_NAME4('N', 'M', 'N', 'O'),
    SHEN_NAME4('I', 'S', 'Y', 'M'), SHEN_NAME4('K', 'Y', 'M', 'A'), SHEN_NAME4('E', 'N', 'K', 'I'), SHEN_NAME4('N', 'G', 'S', 'M'),
    SHEN_NAME4('T', 'K', 'H', 'S'), SHEN_NAME4('H', 'I', 'D', 'E'), SHEN_NAME4('K', 'T', 'R', 'O'), SHEN_NAME4('K', 'E', 'N', 'I'),
    SHEN_NAME4('K', 'Y', 'H', 'N'), SHEN_NAME4('Y', 'M', 'S', 'T'), SHEN_NAME4('S', 'N', 'D', 'O'), SHEN_NAME4('N', 'M', 'T', 'O'),
    SHEN_NAME4('K', 'W', 'M', 'T'), SHEN_NAME4('T', 'A', 'E', 'N'), SHEN_NAME4('S', 'Z', 'E', 'N'), SHEN_NAME4('K', 'Y', 'S', 'N'),
    SHEN_NAME4('S', 'A', 'T', 'O'), SHEN_NAME4('Y', 'S', 'K', 'T'), SHEN_NAME4('S', 'T', 'A', 'K'), SHEN_NAME4('I', 'Z', 'W', 'A'), 0x00000000u,
    SHEN_NAME4('S', 'G', 'R', 'H'), SHEN_NAME4('M', 'T', 'R', 'I'), SHEN_NAME4('T', 'E', 'R', 'Y'), SHEN_NAME4('Y', 'K', 'H', 'I'),
    SHEN_NAME4('S', 'B', 'N', 'K'), SHEN_NAME4('D', 'T', 'R', 'Y'), 0x00000000u, 0x00000000u, SHEN_NAME4('R', 'I', 'N', 'S'), SHEN_NAME4('E', 'C', 'H', 'O'),
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, SHEN_NAME4('G', 'R', 'K', 'N'), SHEN_NAME4('M', 'A', 'G', 'O'), SHEN_NAME4('C', 'H', 'R', 'L'),
    0x00000000u, SHEN_NAME4('M', 'O', 'R', 'N'), SHEN_NAME4('H', 'D', 'E', 'I'), SHEN_NAME4('T', 'E', 'Y', 'I'), SHEN_NAME4('T', 'O', 'M', 'H'),
    SHEN_NAME4('F', 'L', 'D', 'E'), SHEN_NAME4('F', 'L', 'D', 'F'), SHEN_NAME4('F', 'L', 'D', 'G'), SHEN_NAME4('T', 'M', 'H', 'N'),

    SHEN_NAME4('D', 'J', 'U', 'N'), 0x00000000u, SHEN_NAME4('H', 'S', 'O', 'A'), SHEN_NAME4('G', 'J', 'H', 'M'), SHEN_NAME4('G', 'J', 'B', 'M'),
    SHEN_NAME4('G', 'J', 'H', 'F'), SHEN_NAME4('G', 'J', 'B', 'F'), SHEN_NAME4('Y', 'U', 'M', 'M'), SHEN_NAME4('S', 'Y', 'K', 'U'),
    SHEN_NAME4('H', 'T', 'S', 'K'), SHEN_NAME4('S', 'M', 'I', 'K'), SHEN_NAME4('S', 'N', 'J', 'Y'), SHEN_NAME4('S', 'I', 'N', 'F') SHEN_ARRAY_END};

extern const int16_t kInventoryGroupTable[396];

#endif
