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
void TrackUniqueInventoryItem(int32_t itemId);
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
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
enum { kMenuEnglish, kMenuGerman, kMenuFrench, kMenuSpanish };
void ReadSystemLanguage(void);
int32_t GetMenuLanguage(void);
#endif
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

extern const int16_t kInventoryGroupTable[396];

#if SHENMUE_IS_DC && SHENMUE_IS_S1
enum { kSystemJapanese, kSystemEnglish, kSystemGerman, kSystemFrench, kSystemSpanish, kSystemItalian };
#endif

#endif
