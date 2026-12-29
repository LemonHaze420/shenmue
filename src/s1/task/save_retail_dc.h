#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SAVE_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_SAVE_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/types_dc.h"
#include "common/math_dc.h"
#include "s1/date_time_dc.h"
#include "s1/hlib_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/task/fork_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct SaveSpriteGlyph {
    uint16_t code;
    uint8_t textureX;
    uint8_t textureY;
    uint8_t width;
    uint8_t height;
};

extern const SHEN_ARRAY(SaveSpriteGlyph, 59, kSaveSpriteGlyphs);

extern const float kSaveDiscTextureCoordinates[5];
extern const int32_t kSaveDiscFirstX[2];
extern const int32_t kSaveDiscFirstY[2];
extern const int32_t kSaveDiscSecondX[2];
extern const int32_t kSaveDiscSecondY[2];

void SAVE_DrawPromptArtwork(int32_t kind);
void SAVE_DrawGlyph(int32_t x, int32_t y, SHEN_CONST SaveSpriteGlyph *glyph, int32_t texture);
void SAVE_DrawEncodedText(int32_t x, int32_t y, const uint8_t *text, int32_t texture);

typedef void (*SaveTaskCallback)(SaveTaskData *);
typedef void (*SaveDisplayFlow)(SaveTaskData *);

struct SaveTaskData {
    uint16_t initialState;
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))

    SHEN_BYTE retained002[0x334];
    uint8_t promptText[0x242];
#else
    SHEN_BYTE retained002[0x576];
#endif
    SHEN_BYTE *spriteWork[3];
    int32_t surfaceSlots[16];
    int8_t transitionByte;
    SHEN_BYTE retained5c5[3];
    int32_t closeAsAccepted;
    int32_t displayInitState;
    PadCaptureEntry *inputCapture;
    PadCaptureEntry *previousInputCapture;
    InputSlot *inputState;
    SaveTaskCallback completionCallback;
    SaveDisplayFlow displayModuleFlow;
    int32_t stateFrame;
    int32_t flowActive;
    int32_t discSurfaceSlots[8];
    int32_t previousUiState;
    int32_t flowFrame;
    int32_t fadeInAlpha;
    int32_t mode;
    int32_t fadeFrame;
    int32_t fadeAlphaTarget;
    float fadeAlpha;
    int32_t stateIndex;
};

extern Task *g_saveTask;
extern SaveTaskData *g_saveTaskData;
extern int32_t g_saveDisplayModuleState;
extern int32_t g_temporarySaveSceneId;
extern uint32_t g_temporarySaveAreaId;
extern uint32_t g_temporarySaveEntryPoint;
extern int32_t g_saveScreenFlag;
extern float g_saveDisplayInitScale;
extern int32_t g_savePromptOriginY;
extern int32_t g_savePromptOriginX;
extern int32_t g_savePromptOffsetY;
extern int32_t g_savePromptOffsetX;
#define TASK_RESUME ((shen_name)(SHEN_NAME4('R', 'E', 'S', 'U')))
#define TASK_SAVE ((shen_name)(SHEN_NAME4('S', 'A', 'V', 'E')))
void SAVE_Callback(TaskData *data);
void SAVE_Callback_0(TaskData *data);
void SAVE_IdleDisplayTask(SaveTaskData *data);
void Save_CompletionTaskCallback(SaveTaskData *data);
void SAVE_InitDisplayModuleFlow(SaveTaskData *data);
void SAVE_UpdateDisplayModuleStateMachine(SaveTaskData *data);
void SAVE_CloseDisplayModuleFlow(SaveTaskData *data);
void SAVE_FadeIntoDisplayModule(SaveTaskData *data);
void SAVE_EnterDisplayModule(SaveTaskData *data);
void SAVE_FadeOutDisplayModule(SaveTaskData *data);
void SAVE_ShowWarning(int32_t message, int32_t choice);
void SAVE_SetOrEnqueueUiStateBits(int32_t state);
int32_t SAVE_LoadDisplayModuleSprites(int32_t kind);
void SAVE_SetTemporarySceneInfo(int32_t scene, uint32_t area, uint32_t entry);
void SAVE_SetScreenFlag(int32_t flag);
int32_t SAVE_GetScreenFlag();

#if defined(SHENMUE_S1_SHC)
extern const char *g_systemSaveFilename;
#else
SHEN_INLINE constexpr char kSystemSaveFilename[] = "SHENMUE1_000";
#define g_systemSaveFilename kSystemSaveFilename
#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#define SAVE_BOOKKEEPING_SIGNATURE ((shen_name)(SHEN_NAME4('S', 'H', 'E', 'E')))
enum { kBookkeepingVersion = 0x10e };
#elif SHENMUE_S1_DC_WESTERN || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define SAVE_BOOKKEEPING_SIGNATURE ((shen_name)(SHEN_NAME4('S', 'H', 'E', 'U')))
enum { kBookkeepingVersion = 0xfa };
#else
#define SAVE_BOOKKEEPING_SIGNATURE ((shen_name)(SHEN_NAME4('S', 'H', 'E', 'N')))
enum { kBookkeepingVersion = 0xe6 };
#endif

struct SaveBackupImageDescriptor {
    char shortDescription[18];
    char longDescription[34];
    uint8_t applicationId[16];
    const uint16_t *palette;
    const SHEN_BYTE *icons;
    uint16_t iconCount;
    uint16_t iconSpeed;
    const void *eyecatch;
    uint16_t eyecatchType;
    uint16_t reserved56;
    const void *data;
    uint32_t bytes;
};

extern const uint8_t kVmuSaveApplicationId[16];
#if defined(SHENMUE_DC_HOST_ASSET_OFFSET)
extern uint16_t g_vmuSavePalette[16];
extern SHEN_BYTE g_vmuSaveIconFrames[0x600];
#else
extern const uint16_t g_vmuSavePalette[16];
extern const SHEN_BYTE g_vmuSaveIconFrames[0x600];
#endif

struct BookkeepingStoredStats {
    shen_name name;
    uint32_t version;
    uint8_t progress;
    SHEN_BYTE retained09[3];
    uint32_t settingsFlags;
    SHEN_BYTE retained10[0x70];
};

struct SaveSlotDateTime {
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint8_t dayOfWeek;
};

union SaveRtcTime {
    SaveSlotDateTime time;
    uint32_t words[3];
};

struct SaveSlotHeader {
    SaveSlotDateTime systemTime;
    SaveSlotDateTime gameTime;
    uint16_t saveCount;
    int16_t actNumber;
    uint16_t scenarioStep;
    int16_t scene;
    shen_name area;
    int32_t entry;
    uint32_t checksum;
    uint8_t saveState;
    SHEN_BYTE retained25[0x1b];
};

struct SaveHomeSnapshot {
    Vector3 position;
    int32_t yaw;
    uint8_t eventGroup;
    uint8_t stairGuideEntry;
    uint8_t stairGuideActive;
    SHEN_BYTE retained13;
    int16_t sleepPromptStartMinutes;
    int16_t sleepPromptEndMinutes;
    int16_t forcedSleepStartMinutes;
    int16_t forcedSleepEndMinutes;
    shen_name homeArea;
    int16_t requestedEntryPoint;
    uint8_t homeScene;
    uint8_t shouldSleep;
    GameDateTime temporaryDateTime;
    SHEN_BYTE retained2e[2];
};

#pragma pack(push, 1)
struct SaveSlotPayload {
    uint32_t savedFlags;
    int32_t currentVfSkill[4];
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
    SHEN_BYTE retained31;
    MoveSetRuntimeState moveSets[3];
    uint8_t scenarioLocalFlags[8];
    uint8_t scenarioGlobalFlags[128];
    SHEN_BYTE homeAuxiliary[32];
    SHEN_BYTE retained1d0[0x60];
    uint8_t scenarioCounters[32];
    uint8_t inventory0To66[256];
    uint8_t inventory67To234[256];
    CassetteTapeState cassetteTapes[32];
    uint8_t playerStatsStep[16];
    ForkliftLoadSnapshot followerLoadSnapshots[10];
    uint32_t arcadeHighScores[32];
    ArcadeScoreEntry spaceHarrierScores[20];
    ArcadeScoreEntry hangOnScores[20];
    uint16_t batteryLives[2];
    SaveHomeSnapshot homeSnapshot;
    int16_t recentItemKeyLatest;
    int16_t recentItemKeyPrevious;
    int16_t recentItemKeyOldest;
    int16_t scenarioStepUniqueItemCount;
    uint32_t gameCounters[5];
    SHEN_BYTE retained7f0[12];
    uint16_t notebookLastEntryPage;
    uint16_t notebookPersistenceWord;
    PlayerStatsPages stats;
};
#pragma pack(pop)

struct SaveFileData {
    SHEN_BYTE backupHeader[0x680];
    BookkeepingStoredStats storedStats;
    SaveSlotHeader slots[4];
    SaveSlotPayload slotData[4];
    PlayerStatsPages accumulatedStats;
    int16_t inventoryItemIds[512];
    int16_t inventoryItemCount;
    SHEN_BYTE retained7c02[2];
    uint32_t fastestProgressTicks;
    SHEN_BYTE retained7c08[0x23f8];
};

extern SaveFileData g_saveFileData;
extern SaveFileData *g_activeSaveFile;
extern int32_t g_currentSlotIndex;
extern int32_t g_saveDataAvailable;
extern int32_t g_loadMenuJapaneseMode;
extern SHEN_BYTE g_saveReadBuffer[512];
int32_t SAVE_WriteSystemFile(SaveFileData *data);
void SAVE_BuildBackupFileImage(SaveFileData *data);
void SAVE_UpdateBookkeeping(SaveFileData *data);
uint8_t *SAVE_FindSparsePairStatValue(uint8_t *table, uint32_t first, uint32_t second);
void SAVE_MergeSparsePairStats(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current);
void SAVE_MergeWeightedStat(PlayerStatsPages *total, const PlayerStatsPages *previous, const PlayerStatsPages *current, int32_t slot);
void SAVE_CaptureSlot(SaveSlotHeader *header, void *data, int32_t mode);
void SAVE_ReadSystemTime(SaveSlotDateTime *date);
void SAVE_ReadGameTime(SaveSlotDateTime *date);
void SAVE_RestoreGameTime(const SaveSlotDateTime *date);
void SAVE_ReadScenarioFlags(void *counters, void *localFlags, void *globalFlags);
void SAVE_RestoreScenarioFlags(const void *counters, const void *localFlags, const void *globalFlags);
void SAVE_RestoreSlot(const SaveSlotHeader *header, const SaveSlotPayload *data);
void SAVE_SetGameCounter(int32_t index, uint32_t value);
void SAVE_GetTemporarySceneInfo(int32_t *scene, uint32_t *area, uint32_t *entry);
uint32_t SAVE_GetGameCounter(int32_t index);
void SAVE_CaptureHomeSnapshot(SaveHomeSnapshot *snapshot, void *auxiliary);
void SAVE_Copy70ManBattleStats(PlayerStatsPages *destination, const PlayerStatsPages *source);
void SAVE_Capture70ManBattleStats(PlayerStatsPages *destination);
void SAVE_Restore70ManBattleStats(const PlayerStatsPages *source);
int32_t SAVE_UpdateConfirmation(int32_t showPrompt);
void SAVE_DrawDisplayModule(SaveTaskData *data, int32_t message);
void SAVE_SetDataAvailable(int32_t available);
int32_t SAVE_WaitForStorage();
int32_t SAVE_LoadSystemFile(SaveFileData *data);
bool SAVE_ValidateBackupImage(void *data);
bool SAVE_ValidateSlot(const SaveSlotHeader *header, const SaveSlotPayload *data);
uint32_t SAVE_CalculateChecksum(const void *data, int32_t size);
void SAVE_InitializeFile(SaveFileData *data);
void SAVE_SelectSlot(int32_t slot);
void SAVE_RestoreBookkeeping(const SaveFileData *data);
int32_t LoadScene(int32_t slot);
int32_t SAVE_LoadNewGameBookkeeping();
bool SAVE_AcceptNewGameBookkeeping(int32_t status);
void shenResetNewGameState();
bool shenSetupPlayerDefaultsNewGame();

extern SaveHomeSnapshot g_savedHomeSnapshot;
extern uint8_t g_homeSnapshotApplyPending;
extern SHEN_BYTE g_savedHomeAuxiliary[32];
extern uint32_t g_homeSnapshotRestoreEnabled;
uint32_t SAVE_GetHomeSnapshotRestoreEnabled();
void SAVE_SetHomeSnapshotRestoreEnabled(uint32_t enabled);
void SAVE_RestorePlayerHomePosition();
uint32_t SAVE_GetHomeAuxiliaryByte(int32_t index);
void SAVE_SetHomeAuxiliaryByte(int32_t index, uint8_t value);
float SAVE_GetHomeAuxiliaryFloat(int32_t index);
void SAVE_SetHomeAuxiliaryFloat(int32_t index, float value);
void SAVE_SetPendingMapStartStateFlag(uint8_t enabled);
void SAVE_ApplyPendingMapStartState();
void SAVE_CopyHomeSnapshot(const void *snapshot, const void *auxiliary);
extern volatile int32_t g_backupStorageStatus;
int32_t SAVE_OnBackupCompleted(int32_t drive, int32_t event, int32_t result);
void SAVE_InstallBackupCallback();
void BUP_Initialize();
void SAVE_Init(int32_t mode);
int32_t SAVE_OpenDisplayModule(int32_t mode);
int32_t SAVE_GetDisplayModuleState();
int32_t SAVE_GetStorageStatus();
int32_t SAVE_CheckExistingGameFile();
int32_t SAVE_GetFreeBlocks();
int32_t SAVE_ReadBookkeeping(void *data, int32_t firstBlock, int32_t blocks);
int32_t SAVE_IsBookkeepingValid(const void *data);

#endif

#endif
