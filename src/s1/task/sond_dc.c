#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void SOND_ExecuteSequenceSoundParameter(uint32_t bank, uint32_t channel, uint32_t command, int32_t value) {
    ExecuteAicaCommand2Ch(bank, channel, command, value);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/sdk_dc.h"
#include "platform/dc/audio_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_dc.h"
#include "s1/player_control_dc.h"

#include <sg_xpt.h>
#include <sg_gd.h>
#include <cri_adxf.h>
#include <cri_adxt.h>

#include <stdio.h>
#include <string.h>

int32_t syCfgInit(void *buffer);
int32_t syCfgExit();
int32_t syCfgGetSoundMode(int32_t *mode);
int32_t syCfgSetSoundMode(int32_t mode);

void *g_voiceFile = nullptr;
char g_soundTable[kAicaBankCount][16] = {0};
AudioPartition g_audioPartitions[32] = {0};
uint8_t g_aicaNeedsBankCleanup[16] = {0};
int32_t g_aicaFrameTimer = 0;
int32_t g_soundTaskState = 0;
void *g_pAMB1 = nullptr;

void SOND_UpdateAICA();

void SOND_SetPaused(bool paused) {
    if (paused) {
        if (g_aicaFrameTimer < 1) {
            uint32_t bank;
            shenExecuteAICACommand(0x400a0, 0, 0);
            shenExecuteAICACommand(0x1100a0, 0, 0);
            for (bank = 1; bank < 8; ++bank) {
                shenExecuteAICACommand(0x2a0, bank, 0);
                shenExecuteAICACommand(0x11a0, bank, -64);
            }
        }
        g_aicaFrameTimer = ((int32_t)(((uint32_t)(g_aicaFrameTimer)) + 1U));
    } else {
        g_aicaFrameTimer = ((int32_t)(((uint32_t)(g_aicaFrameTimer)) - 1U));
        if (g_aicaFrameTimer < 1) {
            uint32_t bank;
            for (bank = 1; bank < 8; ++bank) {
                shenExecuteAICACommand(0x11a0, bank, 0);
                shenExecuteAICACommand(0x3a0, bank, 0);
            }
        }
    }
}

void ResetEnvironmentAicaBanks() {
    shenExecuteAICACommand(0x400a0, 0, 0);
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_aicaNeedsBankCleanup) / sizeof(g_aicaNeedsBankCleanup[0]); ++arrayIndex0) {
        uint8_t *flag = &g_aicaNeedsBankCleanup[arrayIndex0];
(*flag) = 0;
    }
}
}

int32_t ReserveEnvironmentAicaBank(uint32_t sound) {
    int32_t bank = 0;
    for (; bank < 16; ++bank) {
        if (!g_aicaNeedsBankCleanup[bank]) {
            g_aicaNeedsBankCleanup[bank] = 1;
            break;
        }
    }
    if (bank < 16) {
        shenExecuteAICACommand(0xa5, ((uint32_t)(bank)), ((int32_t)(sound)));
        return bank;
    }
    return -1;
}

void ReleaseEnvironmentAicaBank(int32_t bank) {
    if (bank < 16) {
        shenExecuteAICACommand(0xa6, ((uint32_t)(bank)), 0);
        g_aicaNeedsBankCleanup[bank] = 0;
    }
}

void InitAMB1() {
    shenExecuteAICACommand(0x1200a0, 1, 0);
    g_pAMB1 = HLib_AllocHeapMemBlock(0x280, TASK_AMB1);
    memset(g_pAMB1, 0, 0x280);
}

void SOND_Callback(TaskData * unusedParameter0) {
    SOND_UpdateAICA();
    ProcessAmbientSoundEffects();
}

void SOND_InitializeMap() {
    HLib_EnqueueTaskWithoutParameter(SOND_Callback, 3, 3);
    ResetEnvironmentAicaBanks();
    g_soundTaskState = -1;
    InitAMB1();
    while (g_aicaFrameTimer > 0)
        SOND_SetPaused(false);
}

static void *g_sharedVoiceStreamBuffer = nullptr;

void SOND_AllocateSharedVoiceBuffer() {
    g_sharedVoiceStreamBuffer = HLib_AllocHeapMemBlock(0xd884, TASK_VBUF);
}

void SOND_ResetPartitions() {
    int32_t index;
    for (index = 0; index < 32; ++index)
        g_audioPartitions[index].id = -1;
}

AudioPartition *SOND_LoadPartition(const char *directory, const char *filename, int32_t fileCount) {
    int32_t index = 0;
    while (index < 32 && g_audioPartitions[index].id != -1)
        ++index;
    if (index < 32) {
        uint32_t bytes;
        AudioPartition *partition = &(g_audioPartitions[index]);
        partition->id = index;
        bytes = (((uint32_t)(fileCount + 1)) * 2U + 0x16U) & ~3U;
        partition->info = HLib_AllocHeapMemBlock(bytes, TASK_ADFS);
        SelectDiscDirectory(directory, 0);
        if (ADXF_LoadPartition(index, ((char *)(filename)), partition->info, fileCount) == 0)
            return &(*partition);
    }
    return nullptr;
}

void SOND_FreePartition(AudioPartition *partition) {
    HLib_FreeTaskDataDefault(((TaskData *)(partition->info)));
    partition->id = -1;
}

void navGetPlayerPosition(Vector3 *position) {
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CHAR_GetPosition(control->ryo, position);
}

void SOND_ResetVoiceHandle() {
    g_voiceFile = nullptr;
}

void SOND_StopVoice() {
    if (g_voiceFile) {
        ADXF_Stop(((ADXF)(g_voiceFile)));
        ADXF_Close(((ADXF)(g_voiceFile)));
        g_voiceFile = nullptr;
    }
}

void SOND_FreeStreamBuffer(CVWKAudioContext *context) {
    ADXT_Destroy(((ADXT)(context->sourceVoice)));
    if (context->streamBuffer != g_sharedVoiceStreamBuffer)
        HLib_FreeTaskDataDefault(((TaskData *)(context->streamBuffer)));
}

void SOND_StopStream(CVWKAudioContext *context) {
    if (context->sourceVoice) {
        ADXT_Stop(((ADXT)(context->sourceVoice)));
        SOND_FreeStreamBuffer(context);
        context->sourceVoice = nullptr;
    }
}

void SOND_CloseAuxiliaryFile(void *file) {
    if (file) {
        ADXF_Stop(((ADXF)(file)));
        ADXF_Close(((ADXF)(file)));
    }
}

int32_t shenExecuteAICACommand(uint32_t command, uint32_t bank, int32_t volume) {
    uint8_t low;
    if ((command & 0xf0U) == 0xb0U)
        return ExecuteAicaCommand2Ch(bank, 16, command, volume & 127);
    low = ((uint8_t)(command));
    if (low >= 0xa8)
        return SOND_ExecuteRawAicaCommand(command);
    if (low < 0xa5)
        return ExecuteAicaCommand(bank, command, volume & 127);
    return ExecuteEnvironmentAicaCommand(bank, command, volume);
}

void SOND_InitializeStreaming() {
    SOND_ConfigureStreamSlots(2, 0, 0);
    BindAudioStreams();
    ResetAudioMiddleware();
    ADXF_Init();
    SOND_ResetVoiceHandle();
}

void SOND_FinishStreaming() {
    ADXT_Finish();
}

void *SOND_ReadSceneBank(int32_t scene, const char *filename, int32_t token) {
    char directory[40];
    sprintf(directory, "SCENE/%02d/SOUND", ((int)(scene)));
    if (scene < 0)
        strcpy(directory, "SOUND");
    return ReadFile(directory, filename, token);
}

void SOND_LoadSceneBank(int32_t scene, const char *filename, int32_t bank) {
    if (SOND_IsBankNameLoaded(filename, bank))
        return;
    SOND_ReleaseBank(bank);
    {
void *const data = SOND_ReadSceneBank(scene, filename, TASK_SDAT);
    SOND_UploadBank(((const uint32_t *)(data)), bank);
    strcpy(g_soundTable[bank], filename);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));

}
}

void SetAudioScene(uint32_t scene, uint32_t bank, const char *filename) {
    if (!filename)
        return;
    if (SIMM_CompareNames("FREE", filename) == 0) {
        if (g_soundTable[bank][0]) {
            g_soundTable[bank][0] = 0;
            SOND_ReleaseBank(((int32_t)(bank)));
        }
        return;
    }
    SOND_LoadSceneBank(((int32_t)(scene)), filename, ((int32_t)(bank)));
}

void SOND_PlayCdAudio(uint32_t command, int32_t repeatCount) {
    const uint32_t volumeCommand = 0xa3U + (((command >> 16) & 15U) << 16);
    if (SOND_ExecuteRawAicaCommand(volumeCommand) == 0)
        SOND_ExecuteRawAicaCommand(volumeCommand + 0x100U);
    gdFsDaPlay(command & 0xffU, command & 0xffU, repeatCount);
}

void SOND_StopCdAudio() {
    gdFsDaStop();
}

void SOND_Init() {
    if (((int16_t)(SOND_LoadDriver())) >= 0) {
        SOND_ResetBankNames();
        SOND_LoadSceneBank(-1, "system1.snd", 0);
        SOND_LoadSceneBank(-1, "dummy.snd", 2);
        shenExecuteAICACommand(0x1a8, 0, 0);
        SOND_SetSystemOutputMode(SOND_GetSystemOutputMode());
    }
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/flags_retail_dc.h"
#endif
#include <stdio.h>
#include <string.h>
#include "s1/subtitles_dc.h"
#include <cri_adxf.h>
#include <cri_adxt.h>

static ADXF g_soundBankFile = nullptr;
static void *g_soundBankData = nullptr;
static int32_t g_soundBankIndex = 0;
static uint32_t g_soundBankWordsPerFrame = 0;
static char g_soundBankFilename[16] = {0};
#if SHENMUE_IS_S1
static int32_t g_soundBankReadCompleted = 0;
static int32_t g_soundBankReleaseCompleted = 0;
#endif

void SOND_SelectSceneDirectory() {
    char directory[SHENMUE_IS_S1 ? 44 : 40];
    sprintf(directory, "SCENE/%02d/SOUND", ((int)(g_sceneId)));
    SelectDiscDirectory(directory, SHENMUE_IS_S1 ? 1 : 0);
}

ADXT g_sharedVoiceStreamHandle = nullptr;

CVWKAudioContext SOND_CreateStreamContext() {
    const int32_t state = g_sharedVoiceStreamHandle ? ADXT_GetStat(g_sharedVoiceStreamHandle) : -1;
    CVWKAudioContext context;
    if (state == 1 || state == 2 || state == 3 || state == 4) {
        context.streamBuffer = HLib_AllocHeapMemBlock(0xd884, SHEN_NAME_VALUE(TASK_VBUF));
        if (!context.streamBuffer) {
            context.sourceVoice = nullptr;
            return context;
        }
        context.sourceVoice = ADXT_Create(1, context.streamBuffer, 0xd884);
    } else {
        context.streamBuffer = g_sharedVoiceStreamBuffer;
        g_sharedVoiceStreamHandle = ADXT_Create(1, context.streamBuffer, 0xd884);
        context.sourceVoice = g_sharedVoiceStreamHandle;
    }
    ADXT_SetReloadSct(((ADXT)(context.sourceVoice)), 30);
    return context;
}

int32_t SOND_StartStream(CVWKAudioContext *context, int32_t partition, int32_t entry) {
    SOND_StopStream(context);
    *context = SOND_CreateStreamContext();
    if (!context->streamBuffer)
        return 0;
    context->volume = -1;
    context->pan = -1;
    ADXT_StartAfs(((ADXT)(context->sourceVoice)), partition, entry);
    return 1;
}

int32_t SOND_IsStreamActive(CVWKAudioContext *context) {
    int32_t state;
    if (!context->sourceVoice)
        return 0;
    state = ADXT_GetStat(((ADXT)(context->sourceVoice)));
    return state > 0 && state < 5;
}

void SOND_SetStreamVolume(CVWKAudioContext *context, int32_t volume) {
    context->volume = volume;
}

void SOND_SetStreamPan(CVWKAudioContext *context, int32_t pan) {
    context->pan = pan;
}

void SOND_UpdateStream(CVWKAudioContext *context) {
    int32_t state;
    if (!context->sourceVoice)
        return;
    state = ADXT_GetStat(((ADXT)(context->sourceVoice)));
    if ((state == 2 || state == 3 || state == 4) && context->volume != -1) {
        ADXT_SetOutVol(((ADXT)(context->sourceVoice)), context->volume);
        context->volume = -1;

        if (context->volume != -1) {
            ADXT_SetOutPan(((ADXT)(context->sourceVoice)), 0, context->pan);
            context->pan = -1;
        }
    }
}

void *SOND_ReadAuxiliarySector(const uint32_t *partition, int32_t file, int32_t sector, void *destination) {
    ADXF const handle = ADXF_OpenAfs(*partition, file);
    ADXF_Seek(handle, sector, 0);
    ADXF_ReadNw32(handle, 1, destination);
    return handle;
}

int32_t SOND_IsAuxiliaryReadPending(void *file) {
    int32_t state;
    if (!file)
        return 0;
    state = ADXF_GetStat(((ADXF)(file)));
    return state != 3 && state != 0 && state != 4;
}

void SND_LoadSND(int32_t scene, const char *const *filenames) {
#if SHENMUE_IS_S1
    uint32_t index;
    int32_t bank;
    for (bank = 7; bank >= 0; --bank) {
        const char *const filename = filenames[bank];
        if (filename && !SOND_IsBankNameLoaded(filename, bank))
            SOND_ReleaseSceneBank(((uint32_t)(bank)));
    }
#else
    int32_t index;
#endif
    for (index = 0; index < kAicaBankCount; ++index) {
        if (filenames[index])
            SetAudioScene(((uint32_t)(scene)), index, filenames[index]);
    }
}

void SNDD_Parse(void *chunk, int32_t scene, uint32_t entry) {
    int32_t values[2];
#if SHENMUE_IS_S1
    GameDateTime dateTime;
#endif
    const int32_t *cursor;
    int32_t command;
    int32_t operand;
    int32_t comparison;
    int32_t inversion;
    if (!chunk)
        return;
    cursor = ((const int32_t *)(chunk)) + 2;
#if SHENMUE_IS_S1
    shenGetCurrentDateTime(&dateTime);
#endif

    while ((command = *cursor++) != SMC_End) {
        if (command < 0) {
            if (command == SMC_Condition) {
                bool accepted;
                int32_t count = 0;
                while ((operand = *cursor++) >= 0) {
                    int32_t *const value = &values[count];
                    if (operand == SMO_Constant) {
                        *value = *cursor++;
                        ++count;
                    } else if (operand < SMO_Invert) {
                        comparison = operand;
                    } else if (operand < SMO_Constant) {
                        inversion = operand;
                    } else if (operand == SMO_Flag) {
#if SHENMUE_IS_S1
                        *value = GetScenarioGlobalFlag(*cursor++);
#else
                        *value = GetFlag(*cursor++) ? 1 : 0;
#endif
                        ++count;
                    } else if (operand == SMO_Entry) {
                        *value = ((int32_t)(entry));
                        ++count;
                    }
#if SHENMUE_IS_S1
                    else if (operand == SMO_Month) {
                        *value = ((int8_t)(dateTime.month));
                        ++count;
                    } else if (operand == SMO_Day) {
                        *value = ((int8_t)(dateTime.day));
                        ++count;
                    }
#endif
                }
                if (count < 2) {
                    values[1] = 0;
                    comparison = SMO_NotEqual;
                }
                accepted = false;
                switch (comparison) {
                case SMO_Equal:
                    if (values[0] == values[1])
                        accepted = true;
                    break;
                case SMO_LessEqual:
                    if (values[0] <= values[1])
                        accepted = true;
                    break;
                case SMO_GreaterEqual:
                    if (values[0] >= values[1])
                        accepted = true;
                    break;
                case SMO_Less:
                    if (values[0] < values[1])
                        accepted = true;
                    break;
                case SMO_Greater:
                    if (values[0] > values[1])
                        accepted = true;
                    break;
                case SMO_NotEqual:
                    if (values[0] != values[1])
                        accepted = true;
                    break;
                }
                if (inversion == SMO_Invert)
                    accepted ^= 1;
                if (accepted)
                    cursor++;
                else
                    cursor = ((const int32_t *)(((const SHEN_BYTE *)(cursor)) + *cursor));
            } else if (command == SMC_Jump) {
                cursor = ((const int32_t *)(((const SHEN_BYTE *)(cursor)) + *cursor));
            }
        } else if (command == SMC_LoadBank) {
            const uint32_t bank = ((uint32_t)(*cursor++));
            const char *const name = ((const char *)(cursor));
            cursor += 4;
            SetAudioScene(((uint32_t)(scene)), bank, name);
        } else if (command == SMC_PlayWithParameter) {
            uint32_t bank;
            const uint32_t sound = ((uint32_t)(*cursor++));
            shenExecuteAICACommand(sound, 0, 0);
            bank = ((uint32_t)(*cursor++));
            shenExecuteAICACommand(0x4a0U, bank, *cursor++);
        } else if (command == SMC_Execute) {
            const uint32_t sound = ((uint32_t)(*cursor++));
            const uint32_t bank = ((uint32_t)(*cursor++));
            shenExecuteAICACommand(sound, bank, *cursor++);
        }
    }
}

void SOND_RequestBankLoad(int32_t bank, const char *filename, uint32_t wordsPerFrame) {
#if SHENMUE_IS_S1
    char directory[40];
#endif
#if SHENMUE_IS_S1
    uint32_t total;
#endif
#if SHENMUE_IS_S1
    uint32_t largest;
#endif
#if SHENMUE_IS_S1
    uint32_t fragmented;
#endif
    int32_t sectors;
    uint32_t bytes;
#if SHENMUE_IS_S1
    const char *const name = SOND_ResolveBankName(filename);
#else
    const char *const name = filename;
#endif
    if (SOND_IsBankNameLoaded(name, bank))
        return;
#if SHENMUE_IS_S1

    sprintf(&directory[0], "SCENE/%02d/SOUND", g_sceneId);
    ReselectDiscDirectory(directory);
#endif
    strcpy(g_soundBankFilename, name);
    g_soundBankFile = ADXF_Open(((char *)(name)), nullptr);
#if SHENMUE_IS_S1
    if (!g_soundBankFile) {
        ReselectDiscDirectory("/");
        sprintf(&directory[0], "SCENE/%02d/SOUND", g_sceneId);
        ReselectDiscDirectory(directory);
        g_soundBankFile = ADXF_Open(((char *)(name)), nullptr);
        if (!g_soundBankFile)
            return;
    }

    HLib_GetHeapStats(&total, &largest, &fragmented);
#endif
    sectors = ADXF_GetFsizeSct(g_soundBankFile);
    bytes = ((uint32_t)(sectors)) << 11U;
#if SHENMUE_IS_S1
    if (largest < bytes) {
        ADXF_Close(g_soundBankFile);
        shenExecuteAICACommand(0x1100a0, ((uint32_t)(bank)), 0);
        SOND_StopEnvironmentBankSounds(bank);
        SOND_ReleaseBank(bank);
        largest &= 0xfffff800U;
        sprintf(&directory[0], "SCENE/%02d/SOUND", g_sceneId);
        SOND_LoadStreamedBank(directory, filename, bank, largest);
        return;
    }
#endif
    g_soundBankData = HLib_AllocHeapMemBlock(bytes, SHEN_NAME_VALUE(TASK_SNDT));
    ADXF_ReadNw32(g_soundBankFile, SHENMUE_IS_S1 ? ((int32_t)(bytes)) : sectors, g_soundBankData);
    g_soundBankIndex = bank;
    g_soundBankWordsPerFrame = wordsPerFrame;
    g_soundTaskState = 0;
#if SHENMUE_IS_S1
    g_soundBankReadCompleted = 0;
    g_soundBankReleaseCompleted = 0;
    shenExecuteAICACommand(0x1100a0, ((uint32_t)(bank)), 0);
    SOND_StopEnvironmentBankSounds(bank);
    SOND_BeginBankRelease(bank);
#else
    SOND_ReleaseBank(bank);
#endif
}

int32_t SOND_IsBankLoadPending() {
    return g_soundTaskState >= 0 ? 1 : 0;
}

void SOND_UpdateAICA() {
    if (!g_soundTaskState) {
#if SHENMUE_IS_S1
        if (ADXF_GetStat(g_soundBankFile) == 3)
            g_soundBankReadCompleted = 1;
        if (SOND_PollBankUpload() != 1)
            g_soundBankReleaseCompleted = 1;
        if (!g_soundBankReadCompleted || !g_soundBankReleaseCompleted)
            return;
#else
        if (ADXF_GetStat(g_soundBankFile) != 3 || SOND_PollBankUpload() == 1)
            return;
#endif
        ADXF_Close(g_soundBankFile);
#if SHENMUE_IS_S1
        SOND_BeginBankUpload(((const uint32_t *)(g_soundBankData)), g_soundBankIndex, g_soundBankWordsPerFrame);
#else
        if (SOND_BeginBankUpload(((const uint32_t *)(g_soundBankData)), g_soundBankIndex, g_soundBankWordsPerFrame) >= 0)
            strcpy(g_soundTable[g_soundBankIndex], g_soundBankFilename);
#endif
        ++g_soundTaskState;
    } else if (g_soundTaskState == 1 && SOND_PollBankUpload() <= 0) {
#if SHENMUE_IS_S1
        strcpy(g_soundTable[g_soundBankIndex], g_soundBankFilename);
        SOND_ApplyMuteToLoadedBank(g_soundBankIndex);
#endif
        HLib_FreeTaskDataDefault(((TaskData *)(g_soundBankData)));
        g_soundTaskState = -1;
    }
}

#endif
