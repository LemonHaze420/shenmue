#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SOND_HPP)
#define SHENMUE_S1_TASK_SOND_HPP

#include "shenmue_dc.h"

#include <stdbool.h>
#include <stdint.h>

struct CassetteSoundState {
    int32_t bank;
    SHEN_ARRAY(char, 16, filename);
    uint32_t command;
    uint32_t volume;
};

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include "platform/dc/aica_dc.h"
#include "common/math_dc.h"
#if SHENMUE_IS_S1
#include "s1/adfs_dc.h"
#endif

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>


enum SoundMapCommand SHEN_ENUM_BASE(int32_t) { SMC_End = 0, SMC_LoadBank = 1, SMC_PlayWithParameter = 2, SMC_Execute = 3, SMC_Condition = -1, SMC_Jump = -2 };

enum SoundMapOperand SHEN_ENUM_BASE(int32_t) {
    SMO_Equal = 0,
    SMO_LessEqual = 1,
    SMO_GreaterEqual = 2,
    SMO_Less = 3,
    SMO_Greater = 4,
    SMO_NotEqual = 5,
    SMO_Invert = 6,
    SMO_Constant = 16,
    SMO_Flag = 17,
    SMO_Entry = 18,
    SMO_Month = 19,
    SMO_Day = 20
};

#define TASK_BROM ((shen_name)(SHEN_NAME4('B', 'R', 'O', 'M')))
#define TASK_SDRV ((shen_name)(SHEN_NAME4('S', 'D', 'R', 'V')))
#define TASK_SDAT ((shen_name)(SHEN_NAME4('S', 'D', 'A', 'T')))
#define TASK_VBUF ((shen_name)(SHEN_NAME4('V', 'B', 'U', 'F')))
#if !SHENMUE_IS_S1
#define TASK_ADFS ((shen_name)(SHEN_NAME4('A', 'D', 'F', 'S')))
#endif
#define TASK_AMB1 ((shen_name)(SHEN_NAME4('A', 'M', 'B', '1')))
#define TASK_SNDT ((shen_name)(SHEN_NAME4('S', 'N', 'D', 'T')))
#if SHENMUE_IS_S1
SHEN_INLINE constexpr uint32_t kFootstepSoundCommands[18] = {0x804003abU, 0x0003abU, 0x0403abU, 0x0803abU, 0x0c03abU, 0x1003abU, 0x1403abU, 0x1803abU,
    0x801c03abU, 0x802003abU, 0x802403abU, 0x802803abU, 0x802c03abU, 0x803003abU, 0x803403abU, 0x3803abU, 0x3c03abU, 0x804003abU};
#else
SHEN_INLINE constexpr uint32_t kFootstepSoundCommands[18] = {0x4003abU, 0x0003abU, 0x0403abU, 0x0803abU, 0x0c03abU, 0x1003abU, 0x1403abU, 0x1803abU, 0x1c03abU,
    0x2003abU, 0x2403abU, 0x2803abU, 0x2c03abU, 0x3003abU, 0x3403abU, 0x3803abU, 0x3c03abU, 0x4003abU};
#endif

struct AmbientSoundEntry {
    int32_t active;
    int32_t fixedPan;
    const Vector3 *position;
    float minimumDistance;
    float fadeDistance;
    float spatialBlend;
    int32_t weatherMode;
    const float *halfHourVolume;
    int32_t currentVolume;
    int32_t currentPan;
#if SHENMUE_IS_S1
    int32_t currentCrossfeed;
#endif
};



void ProcessAmbientSoundEffects();
void SOND_ResetAmbientChannels();
#if SHENMUE_IS_S1
void SOND_SetAmbientChannel(int32_t reset, int32_t channel);
void SOND_ResetCewpChannels();
#endif
void ConfigureAmbientSound(int32_t index, int32_t value, const void *source, float minimumDistance, float fadeDistance, float spatialBlend,
    uint32_t weatherMode, const void *halfHourVolume);
void SND_LoadSND(int32_t scene, const char *const *filenames);

void SOND_SelectSceneDirectory();
bool SOND_CalculatePan(int32_t *pan, int32_t cameraYaw, const Vector3 *source, const Vector3 *listener);
void Execute3DSoundCommand(uint32_t command, uint32_t bank, const Vector3 *position, float minimumDistance, float fadeDistance, uint32_t releaseVolume);
void SNDWrapper(uint32_t command, uint32_t mode, Character *character);
void SOND_EmitVFSynchronizedReactionSound(Character *character);
void Shenmue_ExecuteAicaCommand(uint32_t command, Character *character);

#if SHENMUE_IS_DEMO

struct AudioPartition {
    int32_t id;
    void *info;
};

extern AudioPartition g_audioPartitions[32];
#else
#endif
void SOND_AllocateSharedVoiceBuffer();
void SOND_ResetPartitions();
AudioPartition *SOND_LoadPartition(const char *directory, const char *filename, int32_t fileCount);
void SOND_FreePartition(AudioPartition *partition);

extern void *g_voiceFile;
extern char g_soundTable[kAicaBankCount][16];
#if SHENMUE_IS_S1
struct EnvironmentAicaBank {
    int8_t active;
    int8_t releaseVolume;
    int8_t volume;
    int8_t pan;
};

extern EnvironmentAicaBank g_environmentAicaBanks[16];
extern int16_t g_environmentAicaBankSounds[16];
extern AmbientSoundEntry *g_activeAmbientSounds;
extern uint32_t g_ambientSoundPhase;
extern uintptr_t g_cewpSoundState;
#else
extern uint8_t g_aicaNeedsBankCleanup[16];
#endif
extern int32_t g_aicaFrameTimer;
extern int32_t g_soundTaskState;
extern void *g_pAMB1;

#if SHENMUE_IS_S1
int32_t SOND_AccessAicaMemory(int32_t owner);
int32_t SOND_ConsumeAicaEvent();
#endif
void SOND_Init();
void InitializeAicaForNotebook();
void SOND_InitializeMap();
void SOND_Callback(TaskData *data);
void SNDD_Parse(void *chunk, int32_t scene, uint32_t entry);
void SOND_SetPaused(bool paused);
void InitAMB1();
void ResetEnvironmentAicaBanks();
void SetEnvironmentAicaBanksActive(int32_t mode);
int32_t ReserveEnvironmentAicaBank(uint32_t sound);
void ReleaseEnvironmentAicaBank(int32_t bank);
#if SHENMUE_IS_S1
#define ExecuteAICACommand_Wrapper ReserveEnvironmentAicaBank
int32_t ExecuteAICACommand_Wrapper(uint32_t sound);
#endif
void SOND_ResetVoiceHandle();
void SOND_StopVoice();
void SOND_FreeStreamBuffer(CVWKAudioContext *context);
void SOND_StopStream(CVWKAudioContext *context);
CVWKAudioContext SOND_CreateStreamContext();
int32_t SOND_StartStream(CVWKAudioContext *context, int32_t partition, int32_t entry);
int32_t SOND_IsStreamActive(CVWKAudioContext *context);
void SOND_SetStreamVolume(CVWKAudioContext *context, int32_t volume);
void SOND_SetStreamPan(CVWKAudioContext *context, int32_t pan);
void SOND_UpdateStream(CVWKAudioContext *context);
void *SOND_ReadAuxiliarySector(const uint32_t *partition, int32_t file, int32_t sector, void *destination);
void SOND_CloseAuxiliaryFile(void *file);
int32_t SOND_IsAuxiliaryReadPending(void *file);
void SOND_InitializeStreaming();
void SOND_FinishStreaming();
#if SHENMUE_IS_S1
void shenExecuteAICACommand(uint32_t command, uint32_t bank, int32_t volume);
void SOND_ExecuteAICACommand(uint32_t command, uint32_t bank, int32_t value);
#else
int32_t shenExecuteAICACommand(uint32_t command, uint32_t bank, int32_t volume);
#endif
#if SHENMUE_IS_S1
extern int32_t g_soundBankVolumesMuted;
extern SHEN_ARRAY(uint8_t, 8, g_cassetteSavedBankLevels);
extern int32_t g_pendingAmbientBank3Volume;
#define TASK_SND1 ((shen_name)(SHEN_NAME4('S', 'N', 'D', '1')))
#define TASK_SNDD ((shen_name)(SHEN_NAME4('S', 'N', 'D', 'D')))
extern char g_selectedSoundBankName[16];
void SOND_StopEnvironmentBankSounds(int32_t bank);
void SOND_ReleaseSceneBank(uint32_t bank);
const char *SOND_ResolveBankName(const char *filename);
void SOND_LoadWholeBank(const char *directory, const char *filename, int32_t bank);
void SOND_LoadStreamedBank(const char *directory, const char *filename, int32_t bank, uint32_t bufferBytes);
void SOND_ApplyMuteToLoadedBank(int32_t bank);
#else
extern int32_t g_notebookAudioReferences;
#endif
void SOND_SetNotebookAudioMode(int32_t open);
void SOND_ExecuteSequenceSoundParameter(uint32_t bank, uint32_t channel, uint32_t command, int32_t value);
void SOND_RequestBankLoad(int32_t bank, const char *filename, uint32_t wordsPerFrame);
int32_t SOND_IsBankLoadPending();
int32_t SOND_LoadDriver();
void SOND_ResetBankNames();
int32_t SOND_IsBankNameLoaded(const char *filename, int32_t bank);
void *SOND_ReadSceneBank(int32_t scene, const char *filename, int32_t token);
void SOND_LoadSceneBank(int32_t scene, const char *filename, int32_t bank);
void SOND_LoadBank(const char *directory, const char *filename, uint32_t bank);
void SetAudioScene(uint32_t scene, uint32_t bank, const char *filename);
void SOND_PlayCdAudio(uint32_t command, int32_t repeatCount);
void SOND_StopCdAudio();
int32_t SOND_GetSystemOutputMode();
void SOND_SetSystemOutputMode(int32_t mode);
#if SHENMUE_IS_S1
void ResetAICA(CassetteSoundState *sound, uint32_t bank);
#else
void ResetAICA(CassetteSoundState *sound, float unused);
#endif
void ExecuteCassetteSND(const CassetteSoundState *sound);

#endif

#endif
