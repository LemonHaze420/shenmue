#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/audio_dc.h"
#include <sg_gd.h>
#include <sg_xpt.h>

#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/time_dc.h"
#include <cri_adxf.h>
#include <cri_adxt.h>
#include <stdio.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "common/math_dc.h"
#include "s1/collision_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/player_control_dc.h"
#include <mathf.h>
#endif

#if SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/character_components_dc.h"
extern int32_t g_cewpSoundCount;
int32_t CountCewpSoundCharacter(Character *character, int32_t unused0);
void CVWK_Update(CVWK *work);
void ProcessSoundForCewpHandler();
void SuspendCassetteAmbientBank();
void ResumeCassetteAmbientBank();
#endif

void SOND_UpdateAICA();

int32_t syCfgInit(void *buffer);
int32_t syCfgExit();
int32_t syCfgGetSoundMode(int32_t *mode);
int32_t syCfgSetSoundMode(int32_t mode);

static ADXF g_soundBankFile = nullptr;
static void *g_soundBankData = nullptr;
static int32_t g_soundBankIndex = 0;
static uint32_t g_soundBankWordsPerFrame = 0;
static char g_soundBankFilename[16] = {0};
#if SHENMUE_IS_S1
static int32_t g_soundBankReadCompleted = 0;
static int32_t g_soundBankReleaseCompleted = 0;
#endif

#if SHENMUE_IS_DEMO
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

#if SHENMUE_IS_S1
void InitializeAicaForNotebook() {
    int32_t index;
    SOND_LoadDriver();
    for (index = kAicaBankCount - 1; index >= 0; --index)
        g_soundTable[index][0] = 0;
    g_aicaFrameTimer = 0;
    g_soundBankVolumesMuted = 0;
    SOND_LoadBank("MISC", "system1.snd", 0);
    shenExecuteAICACommand(0xa8, 0, 0);
    SOND_SetSystemOutputMode(SOND_GetSystemOutputMode());
}
#endif

int32_t SOND_GetSystemOutputMode() {
    int32_t mode;
    void *const buffer = HLib_AllocHeapMemBlock(0x4000, SHEN_NAME_VALUE(TASK_BROM));
    syCfgInit(buffer);

    syCfgGetSoundMode(&mode);
    syCfgExit();
    HLib_FreeTaskDataDefault(((TaskData *)(buffer)));
    return mode;
}

void SOND_SetSystemOutputMode(int32_t mode) {
    uint32_t command;
    uint32_t value;
    void *const buffer = HLib_AllocHeapMemBlock(0x4000, SHEN_NAME_VALUE(TASK_BROM));
    syCfgInit(buffer);
    syCfgSetSoundMode(mode);
    syCfgExit();
    HLib_FreeTaskDataDefault(((TaskData *)(buffer)));
    if (mode == 1) {
        command = 0x900a0U;
        value = SHENMUE_IS_S1 ? 14 : 13;
    } else {
        command = 0x800a0U;
        value = 15;
    }
    shenExecuteAICACommand(command, 0, 0);
    SOND_ExecuteRawAicaCommand((value << 16) + 0x1ba0U);
}

void SND_LoadSND(int32_t scene, const char *const *filenames) {
    int32_t bank;
#if SHENMUE_IS_S1
    for (bank = 7; bank >= 0; --bank) {
        const char *const filename = filenames[bank];
        if (filename && !SOND_IsBankNameLoaded(filename, bank))
            SOND_ReleaseSceneBank(((uint32_t)(bank)));
    }
#endif
    for (bank = 0; bank < kAicaBankCount; ++bank) {
        if (filenames[bank])
            SetAudioScene(((uint32_t)(scene)), bank, filenames[bank]);
    }
}

#if SHENMUE_IS_DEMO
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
#endif

#if SHENMUE_IS_S1
void SetAudioScene(uint32_t scene, uint32_t bank, const char *filename) {
    char directory[40];
    if (((int32_t)(scene)) < 0)
        strcpy(directory, "MISC");
    else
        sprintf(directory, "SCENE/%02d/SOUND", scene);
    if (filename) {
        if (!SIMM_CompareNames("FREE", filename))
            SOND_ReleaseSceneBank(bank);
        else
            SOND_LoadBank(directory, filename, bank);
    }
}
#endif

int32_t SOND_LoadDriver() {
#if SHENMUE_IS_S1
    int16_t result;
#else
    int32_t result;
#endif
    TaskData *driver;
    driver = ((TaskData *)(ReadFile(SHENMUE_IS_S1 ? "MISC" : "SOUND", "AICADRV.BIN", SHEN_NAME_VALUE(TASK_SDRV))));
    result = SOND_InitializeAicaDriver(((const uint32_t *)(driver)), 0);
    HLib_FreeTaskDataDefault(driver);
    return result;
}

#if SHENMUE_IS_DEMO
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

void *SOND_ReadSceneBank(int32_t scene, const char *filename, int32_t token) {
    char directory[40];
    sprintf(directory, "SCENE/%02d/SOUND", ((int)(scene)));
    if (scene < 0)
        strcpy(directory, "SOUND");
    return ReadFile(directory, filename, token);
}

#endif

#if SHENMUE_IS_S1
void SOND_ReleaseSceneBank(uint32_t bank) {
    if (g_soundTable[bank][0]) {
        SOND_StopEnvironmentBankSounds(((int32_t)(bank)));
        g_soundTable[bank][0] = 0;
        shenExecuteAICACommand(0x1100a0, bank, 0);
        SOND_ReleaseBank(((int32_t)(bank)));
    }
}

void SOND_StopEnvironmentBankSounds(int32_t bank) {
    if (bank <= 4) {
        int32_t index;
        for (index = 15; index >= 0; --index) {
            if (g_environmentAicaBanks[index].active == 1) {
                shenExecuteAICACommand(0xa6, ((uint32_t)(index)), 0);
                g_environmentAicaBanks[index].active = 0;
            }
        }
    }
}

void SOND_LoadBank(const char *directory, const char *filename, uint32_t bank) {
    const char *const name = SOND_ResolveBankName(filename);
    if (!SOND_IsBankNameLoaded(name, ((int32_t)(bank)))) {
        uint32_t total;
        uint32_t largest;
        uint32_t fragmented;
        shenExecuteAICACommand(0x1100a0, bank, 0);
        SOND_StopEnvironmentBankSounds(((int32_t)(bank)));
        SOND_ReleaseBank(((int32_t)(bank)));

        HLib_GetHeapStats(&total, &largest, &fragmented);
        if (largest < shenOpenFile(directory, name))
            SOND_LoadStreamedBank(directory, name, ((int32_t)(bank)), largest & 0xfffff800U);
        else
            SOND_LoadWholeBank(directory, name, ((int32_t)(bank)));
    }
}

void SOND_LoadStreamedBank(const char *directory, const char *filename, int32_t bank, uint32_t bufferBytes) {
    ADXF file;
    int32_t sectors;
    int32_t result;
    uint32_t *buffer;
    buffer = ((uint32_t *)(HLib_AllocHeapMemBlock(bufferBytes, SHEN_NAME_VALUE(TASK_SNDD))));
    ReselectDiscDirectory(directory);
    sectors = ((int32_t)(bufferBytes)) / 0x800;
    file = ADXF_Open(((char *)(filename)), nullptr);
    if (!file) {
        ReselectDiscDirectory("/");
        ReselectDiscDirectory(directory);
        file = ADXF_Open(((char *)(filename)), nullptr);
        if (!file)
            return;
    }
    ADXF_ReadNw32(file, sectors, buffer);
    while (ADXF_GetStat(file) != 3)
        ADXT_ExecServer();
    result = SOND_BeginStreamUpload(buffer, bank, bufferBytes >> 2U);
    if (result < 0) {
        HLib_FreeTaskDataDefault(((TaskData *)(buffer)));
        return;
    }
    while (SOND_PollBankUpload()) {
    }
    for (;;) {
        if (!SOND_WriteStreamChunk(buffer))
            break;
        ADXF_ReadNw32(file, sectors, buffer);
        while (ADXF_GetStat(file) != 3)
            ADXT_ExecServer();
    }
    while (SOND_PollBankUpload()) {
    }
    ADXF_Close(file);
    HLib_FreeTaskDataDefault(((TaskData *)(buffer)));
    strcpy(g_soundTable[bank], filename);
    SOND_ApplyMuteToLoadedBank(bank);
}

void SOND_LoadWholeBank(const char *directory, const char *filename, int32_t bank) {
    int32_t result;
    void *data;
    data = ReadFile(directory, filename, SHEN_NAME_VALUE(TASK_SND1));
    result = SOND_UploadBank(((const uint32_t *)(data)), bank);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    if (result >= 0) {
        strcpy(g_soundTable[bank], filename);
        SOND_ApplyMuteToLoadedBank(bank);
    }
}
#endif

int32_t SOND_IsBankNameLoaded(const char *filename, int32_t bank) {
    if (SIMM_CompareNames(filename, g_soundTable[bank]) == 0)
        return 1;
    return 0;
}

#if SHENMUE_IS_DEMO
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

void SOND_PlayCdAudio(uint32_t command, int32_t repeatCount) {
    const uint32_t volumeCommand = 0xa3U + (((command >> 16) & 15U) << 16);
    if (SOND_ExecuteRawAicaCommand(volumeCommand) == 0)
        SOND_ExecuteRawAicaCommand(volumeCommand + 0x100U);
    gdFsDaPlay(command & 0xffU, command & 0xffU, repeatCount);
}

void SOND_StopCdAudio() {
    gdFsDaStop();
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

void ResetEnvironmentAicaBanks() {
    int32_t bank;
    shenExecuteAICACommand(0x400a0, 0, 0);
    for (bank = 0; bank < 16; ++bank)
        g_aicaNeedsBankCleanup[bank] = 0;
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
#endif

#if SHENMUE_IS_S1
const char *SOND_ResolveBankName(const char *filename) {
    int16_t step;
    if (!SIMM_CompareNames(filename, "SELECT")) {
        step = ((int16_t)(SCEN_GetCurrentScenarioStep()));
        switch (g_actNumber) {
        case 1:
            if (step >= 110)
                step = 0;
            break;
        case 2:
            if (step < 110 || step >= 200)
                step = 110;
            break;
        case 3:
            if (step < 200)
                step = 200;
            break;
        }
        sprintf(g_selectedSoundBankName, "fre%02d00.snd", step / 10);
        filename = g_selectedSoundBankName;
    }
    return filename;
}

void SOND_SetPaused(bool paused) {
    uint32_t bank;
    if (paused) {
        if (g_aicaFrameTimer < 1) {
            shenExecuteAICACommand(0x1100a0, 0, 0);
            for (bank = 7; bank; --bank) {
                shenExecuteAICACommand(0x2a0, bank, 0);
                shenExecuteAICACommand(0x11a0, bank, -64);
            }
            shenExecuteAICACommand(0x1300a0, 4, 0);
            shenExecuteAICACommand(0x28a0, 4, 16);
            SetEnvironmentAicaBanksActive(0);
        } else {
            CVWK_SetVolume(nullptr, -999);
            CVWK_Update(nullptr);
        }
        ++g_aicaFrameTimer;
    } else {
        --g_aicaFrameTimer;
        if (g_aicaFrameTimer < 1) {
            for (bank = 7; bank; --bank) {
                shenExecuteAICACommand(0x11a0, bank, 0);
                shenExecuteAICACommand(0x3a0, bank, 0);
            }
            shenExecuteAICACommand(0x29a0, 4, 16);
            SetEnvironmentAicaBanksActive(1);
        } else if (g_aicaFrameTimer == 1) {
            CVWK_SetVolume(nullptr, 0);
            CVWK_Update(nullptr);
        }
    }
}

static void SetCassetteBankVolumesMuted(int32_t muted) {
    int32_t bank;
    for (bank = 7; bank; --bank) {
        if (muted) {
            g_cassetteSavedBankLevels[bank] = ((uint8_t)(SOND_QueryBankLevel(bank, 0x10a0)));
            shenExecuteAICACommand(0x10a0, bank, 0);
            if (bank <= 4)
                shenExecuteAICACommand(0x28a0, bank, 16);
            g_soundBankVolumesMuted = 1;
        } else {
            shenExecuteAICACommand(0x10a0, bank, g_cassetteSavedBankLevels[bank]);
            if (bank <= 4)
                shenExecuteAICACommand(0x29a0, bank, 16);
            g_soundBankVolumesMuted = 0;
        }
    }
}

void SOND_ApplyMuteToLoadedBank(int32_t bank) {
    if (g_soundBankVolumesMuted && bank && bank < 8) {
        int32_t index;
        for (index = 7; index >= bank; --index) {
            shenExecuteAICACommand(0x10a0, ((uint32_t)(index)), 0);
            if (index < 5)
                shenExecuteAICACommand(0x28a0, ((uint32_t)(index)), 16);
        }
    }
}

void SOND_PlayCdAudio(uint32_t command, int32_t repeatCount) {
    int32_t value;
    int32_t track;
    value = (int16_t)(command >> 16U);
    track = command & 255U;
    ExecuteCdAicaCommand(0xa3U, value);
    gdFsDaPlay(track, track, repeatCount);
}

void SOND_StopCdAudio() {
    gdFsDaStop();
}

#if !defined(SHENMUE_S1_SHC) || (!defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT))
void SOND_ExecuteAICACommand(uint32_t command, uint32_t bank, int32_t value) {
    shenExecuteAICACommand(command, bank, value);
}
#endif

void shenExecuteAICACommand(uint32_t command, uint32_t bank, int32_t value) {
    if ((command & 0xf0U) == 0xb0U) {
        ExecuteAicaCommand2Ch(bank, 16, command, value & 127);
        return;
    }
    if ((uint8_t)command >= 0xa8U) {
        SOND_ExecuteRawAicaCommand(command);
        return;
    }
    if ((uint8_t)command < 0xa5U) {
        ExecuteAicaCommand(((uint16_t)(bank)), command, value & 127);
        return;
    }
    if (bank <= 15) {
        int32_t field = 0;
        switch (command) {
        case 0xa6U:
            field = 1;
            break;
        case 0x10a5U:
            field = 2;
            break;
        case 0x20a5U:
            field = 3;
            break;
        }
        if (field && ((int8_t *)(&g_environmentAicaBanks[bank]))[field] != value) {
            ((int8_t *)(&g_environmentAicaBanks[bank]))[field] = ((int8_t)(value));
            field = 0;
        }
        if (!field && g_environmentAicaBanks[bank].active == 1)
            ExecuteEnvironmentAicaCommand(bank, command, value);
    }
}

int32_t shenExecuteAicaCommand2Ch(uint32_t bank, uint32_t channel, uint32_t command, int32_t volume) {
    return ExecuteAicaCommand2Ch(bank, channel, command, volume);
}

void SNDWrapper(uint32_t command, uint32_t mode, Character *character) {
    if (command < 0xffffffU) {
        Vector3 position;
        CHAR_GetLocalPosition(character, &position);
        Execute3DSoundCommand(command, mode, &position, 2.0f, 20.0f, 0);
    } else {
        Shenmue_ExecuteAicaCommand(command, character);
    }
}

void ResetAICA(CassetteSoundState *sound, uint32_t bank) {
    int32_t channel;
    int32_t playing;
    sound->bank = ((int32_t)(bank));
    playing = SOND_QueryBankPlaybackState(((int32_t)(bank)));
    if (playing) {
        strcpy(&sound->filename[0], g_soundTable[bank]);
        sound->command = 0x3fa8;
        sound->volume = ((uint32_t)(SOND_QueryBankLevel(bank, 0x4a0)));
    } else {
        sound->command = 0;
    }
    SuspendCassetteAmbientBank();
    for (channel = 16; channel; --channel)
        SOND_SetAmbientChannel(1, channel);
    SetEnvironmentAicaBanksActive(0);
    SetCassetteBankVolumesMuted(1);
}

void ExecuteCassetteSND(const CassetteSoundState *sound) {
    int32_t channel;
    const uint32_t bank = ((uint32_t)(sound->bank));
    shenExecuteAICACommand(0x1100a0, bank, 0);
    if (sound->command && sound->filename[0]) {
        SetAudioScene(((uint32_t)(g_sceneId)), bank, &sound->filename[0]);
        shenExecuteAICACommand(sound->command, 0, 0);
        shenExecuteAICACommand(0x4a0, bank, ((int32_t)(sound->volume)));
    }
    ResumeCassetteAmbientBank();
    for (channel = 16; channel; --channel)
        SOND_SetAmbientChannel(0, channel);
    SetEnvironmentAicaBanksActive(2);
    SetCassetteBankVolumesMuted(0);
}

int32_t SOND_AccessAicaMemory(int32_t owner) {
    return SOND_QueryBankPlaybackState(owner);
}

int32_t SOND_ConsumeAicaEvent() {
    return SOND_ConsumeDriverEvent();
}

void ResetEnvironmentAicaBanks() {
    int32_t bank;
    shenExecuteAICACommand(0x400a0, 0, 0);
    for (bank = 15; bank >= 0; --bank)
        g_environmentAicaBanks[bank].active = 0;
}

int32_t ReserveEnvironmentAicaBank(uint32_t sound) {
    int32_t bank = 15;
    while (bank >= 0 && g_environmentAicaBanks[bank].active)
        --bank;
    if (bank < 0)
        return -1;
    g_environmentAicaBanks[bank].active = 1;
    g_environmentAicaBanks[bank].releaseVolume = 0;
    g_environmentAicaBanks[bank].volume = 0;
    g_environmentAicaBanks[bank].pan = 0;
    shenExecuteAICACommand(0xa5, ((uint32_t)(bank)), ((int32_t)(sound)));
    g_environmentAicaBankSounds[bank] = ((int16_t)(sound));
    return bank;
}

void ReleaseEnvironmentAicaBank(int32_t bank) {
    if (bank <= 15) {
        shenExecuteAICACommand(0xa6, ((uint32_t)(bank)), 0);
        g_environmentAicaBanks[bank].active = 0;
    }
}

void SetEnvironmentAicaBanksActive(int32_t mode) {
    int32_t bank;
    for (bank = 15; bank >= 0; bank--) {
        if (g_environmentAicaBanks[bank].active) {
            if (mode) {
                int8_t *field;
                int32_t value;
                g_environmentAicaBanks[bank].active = 1;
                if (mode > 1) {
                    shenExecuteAICACommand(0xa5, ((uint32_t)(bank)), g_environmentAicaBankSounds[bank]);
                    g_environmentAicaBanks[bank].releaseVolume = 0;
                    field = &g_environmentAicaBanks[bank].volume;
                    value = *field;
                    *field = 0;
                    shenExecuteAICACommand(0x10a5, ((uint32_t)(bank)), value);
                    field = &g_environmentAicaBanks[bank].pan;
                    value = *field;
                    *field = 0;
                    shenExecuteAICACommand(0x20a5, ((uint32_t)(bank)), value);
                }
                field = &g_environmentAicaBanks[bank].releaseVolume;
                value = *field;
                *field = 0;
                shenExecuteAICACommand(0xa6, ((uint32_t)(bank)), value);
            } else {
                int8_t *const field = &g_environmentAicaBanks[bank].releaseVolume;
                const int8_t release = *field;
                shenExecuteAICACommand(0xa6, ((uint32_t)(bank)), 0);
                g_environmentAicaBanks[bank].active = 2;
                *field = release;
            }
        }
    }
}

void Execute3DSoundCommand(uint32_t command, uint32_t bank, const Vector3 *position, float minimumDistance, float fadeDistance, uint32_t releaseVolume) {
    Vector3 listener;
    float distance;
    int32_t volume;
    int32_t pan;
    int32_t cameraYaw;
    const int32_t sustained = command == UINT32_MAX ? 2 : 0;
    cameraYaw = -ReturnCurrentFixed16Angle();
    CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &listener);
    distance = CalculatePlanarDistanceBetweenPoints(&listener, position);

    if (minimumDistance > distance) {
        volume = 127;
    } else {
        const float limit = fadeDistance + minimumDistance;
        if (distance > limit) {
            if (!sustained)
                return;
            volume = 0;
        } else {
            volume = ((int32_t)((limit - distance) * (127.0f / fadeDistance)));
        }
    }

    SOND_CalculatePan(&pan, cameraYaw, position, &listener);
    if (sustained) {
        shenExecuteAICACommand(0x10a5U, bank, volume);
        if (volume) {
            shenExecuteAICACommand(0x20a5U, bank, pan);
            shenExecuteAICACommand(0xa6U, bank, ((int32_t)(releaseVolume)));
        }
    } else {
        shenExecuteAICACommand(0x27b0U, bank, volume);
        shenExecuteAICACommand(0x2ab0U, bank, pan);
        shenExecuteAICACommand(command, 0, 0);
        shenExecuteAICACommand(0x2ab0U, bank, 0);
        shenExecuteAICACommand(0x27b0U, bank, 127);
    }
}
#endif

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

#if SHENMUE_IS_DEMO
void SOND_InitializeMap() {
    HLib_EnqueueTaskWithoutParameter(SOND_Callback, 3, 3);
    ResetEnvironmentAicaBanks();
    g_soundTaskState = -1;
    InitAMB1();
    while (g_aicaFrameTimer > 0)
        SOND_SetPaused(false);
}
#endif

#if SHENMUE_IS_S1
void SOND_Init() {
    HLib_EnqueueTaskWithoutParameter(SOND_Callback, 3, 3);
    shenExecuteAICACommand(0x300a0, 0, 0);
    ResetEnvironmentAicaBanks();
    g_soundTaskState = -1;
    InitAMB1();
    shenExecuteAICACommand(0x1200a0, 3, 0);
    g_cewpSoundState = 0;
    while (g_aicaFrameTimer > 0)
        SOND_SetPaused(false);
    g_soundBankVolumesMuted = 0;
}

void SOND_Callback(TaskData *unused0) {
    SOND_UpdateAICA();
    ProcessAmbientSoundEffects();
    ProcessSoundForCewpHandler();
}
#endif

void SOND_SelectSceneDirectory() {
    char directory[40];
    sprintf(directory, "SCENE/%02d/SOUND", ((int)(g_sceneId)));
#if SHENMUE_IS_S1
    ReselectDiscDirectory(directory);
#else
    SelectDiscDirectory(directory, 0);
#endif
}

void SOND_RequestBankLoad(int32_t bank, const char *filename, uint32_t wordsPerFrame) {
#if SHENMUE_IS_S1
    char directory[40];
    uint32_t total;
    uint32_t largest;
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

#if SHENMUE_IS_DEMO
void SOND_Callback(TaskData * unusedParameter0) {
    SOND_UpdateAICA();
    ProcessAmbientSoundEffects();
}

void InitAMB1() {
    shenExecuteAICACommand(0x1200a0, 1, 0);
    g_pAMB1 = HLib_AllocHeapMemBlock(0x280, TASK_AMB1);
    memset(g_pAMB1, 0, 0x280);
}
#endif

#if SHENMUE_IS_S1
bool SOND_CalculatePan(int32_t *pan, int32_t cameraYaw, const Vector3 *source, const Vector3 *listener) {
    int32_t centered;
    int32_t value;
    bool folded = false;
    const uint16_t direction = Shenmue_Atan2NegatedFixed(source->x - listener->x, source->z - listener->z);
    uint16_t relative = ((uint16_t)(direction - cameraYaw + 0x4000));
    if (((int16_t)(relative)) < 0) {
        relative = ((uint16_t)(~relative));
        folded = true;
    }
    centered = ((int16_t)(relative + 0xc000));
    value = -((centered * 64) >> 14);
    if (value > 40)
        value = 40;
    else if (value < -40)
        value = -40;
    *pan = value;
    return folded;
}

void InitAMB1() {
    shenExecuteAICACommand(0x1200a0, 1, 0);
    g_activeAmbientSounds = nullptr;
    g_pAMB1 = HLib_AllocHeapMemBlock(sizeof(AmbientSoundEntry) * 16, SHEN_NAME_VALUE(TASK_AMB1));
    memset(g_pAMB1, 0, sizeof(AmbientSoundEntry) * 16);
}

void ProcessAmbientSoundEffects() {
    Vector3 listener;
    GameDateTime time;
    int32_t profile;
    int32_t next;
    float fraction;
    int32_t cameraYaw;
    uint32_t channel;
    AmbientSoundEntry *entry = g_activeAmbientSounds;
    if (!entry)
        return;
    g_ambientSoundPhase ^= 1U;

    shenGetCurrentDateTime(&time);
    profile = 2 * ((int8_t)(time.hours));
    if (((int8_t)(time.minutes)) >= 30)
        ++profile;
    profile -= 14;
    if (profile < 0)
        profile = 33;
    next = profile + 1;
    if (next > 33)
        next = 33;
    if ((fraction = ((float)(((int8_t)(time.minutes))))) >= 30.0f)
        fraction += -30.0f;
    cameraYaw = -ReturnCurrentFixed16Angle();

    if (ShouldRun()) {
        CHAR_GetPosition(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &listener);
    } else {
        CAME_GetEyePosition(&listener);
    }
    for (channel = 1; channel <= 16; ++channel, ++entry) {
        float distance;
        float volume;
        bool folded;
        int32_t pan;
        int32_t target;
        if (!entry->active)
            continue;
        distance = CalculatePlanarDistanceBetweenPoints(&listener, entry->position);

        if (distance > entry->minimumDistance + entry->fadeDistance)
            volume = 0.0f;
        else if (entry->minimumDistance > distance)
            volume = 127.0f;
        else
            volume = (127.0f / entry->fadeDistance) * ((entry->fadeDistance - distance) + entry->minimumDistance);
        if (volume > 0.0f) {
            const float first = entry->halfHourVolume[profile];
            float difference = entry->halfHourVolume[next] - first;
            difference *= fraction;
            volume = SHEN_FMA(0.033329999f, difference, first) * volume;
            if (volume > 0.0f) {
                switch (entry->weatherMode) {
#if defined(SHENMUE_S1_SHC)
                case 0:
                    break;
#endif
                case 1:
                    volume -= volume * WEXE_GetCloudIntensity();
                    break;
                case 2: {
                    float weather = WEXE_GetRainIntensity();
                    const float snow = WEXE_GetSnowIntensity();
                    if (snow > weather)
                        weather = snow;
                    if (weather > 0.01f)
                        weather += 1.0f;
                    else
                        weather = WEXE_GetCloudIntensity();
                    volume -= (volume * weather) * 0.45f;
                    break;
                }
                case 3:
                    volume *= WEXE_GetRainIntensity();
                    volume += 32.0f;
                    if (volume > 127.0f)
                        volume = 127.0f;
                    break;
                }
            }
        }
        if (50.0f > volume)
            volume = 0.0f;
        folded = false;

        if (volume > 0.0f && (!entry->fixedPan || entry->spatialBlend < 1.0f)) {
            folded = SOND_CalculatePan(&pan, cameraYaw, entry->position, &listener);
            if (!entry->fixedPan && pan != entry->currentPan) {
                ExecuteAicaCommand2Ch(1, channel, 0xab0, pan);
                entry->currentPan = pan;
            }
        }
        if (volume > 0.0f && entry->spatialBlend < 1.0f) {
            int32_t crossfeed = 0;
            if (folded) {
                const float foldedPan = SHEN_FABS(((float)(pan)) * 0.015625f);
                crossfeed = ((int32_t)(((1.0f - entry->spatialBlend) * (1.0f - foldedPan)) * 127.0f));
            }
            if (crossfeed != entry->currentCrossfeed) {
                ExecuteAicaCommand2Ch(1, channel, 0x2b0, crossfeed);
                entry->currentCrossfeed = crossfeed;
            }
        }
        target = ((int32_t)(volume));
        if (target == entry->currentVolume)
            continue;
        if (!target)
            shenExecuteAICACommand(0x28a0, 1, ((int32_t)(channel)));
        else if (!entry->currentVolume)
            shenExecuteAICACommand(0x29a0, 1, ((int32_t)(channel)));
        if (!target || ((((uint32_t)(target)) & 1U) != g_ambientSoundPhase)) {
            ExecuteAicaCommand2Ch(1, channel, 0x7b0, target);
            entry->currentVolume = target;
        }
    }
}

void SOND_SetAmbientChannel(int32_t reset, int32_t channel) {
    AmbientSoundEntry *entry;
    if (!g_activeAmbientSounds)
        return;
    entry = &(g_activeAmbientSounds[channel - 1]);
    if (reset) {
        entry->active = 0;
        entry->currentVolume = 0;
        entry->currentPan = 127;
        entry->currentCrossfeed = -1;
        ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0x7b0, 0);
    } else if (entry->position) {
        entry->active = 1;
    }
}

void SOND_ResetAmbientChannels() {
    int32_t channel;
    AmbientSoundEntry *entry = ((AmbientSoundEntry *)(g_pAMB1));
    g_activeAmbientSounds = entry;
    for (channel = 1; channel <= 16; ++channel) {
        ExecuteAicaCommand2Ch(1, ((uint32_t)(channel)), 0x7b0, 0);
        shenExecuteAICACommand(0x28a0, 1, channel);
        entry->currentVolume = 0;
        entry->currentPan = 0;
        entry->currentCrossfeed = 0;
        ++entry;
    }
}

void SOND_ResetCewpChannels() {
    int32_t channel;
    for (channel = 3; channel; --channel)
        ExecuteAicaCommand2Ch(3, ((uint32_t)(channel)), 0x7b0, 0);
    g_cewpSoundState = 1;
}

void ProcessSoundForCewpHandler() {
    int32_t channel;
    static const int32_t thresholds[4] = {0, 0, 4, 7};
    if (!g_cewpSoundState)
        return;
    g_cewpSoundCount = 0;
    ForEachCewpEntityApplyCallback(0, CountCewpSoundCharacter, 0);
    if (g_cewpSoundState == ((uint32_t)(g_cewpSoundCount)))
        return;
    for (channel = 3; channel; --channel)
        ExecuteAicaCommand2Ch(3, channel, 0x7b0, thresholds[channel] < g_cewpSoundCount ? 127 : 0);
    g_cewpSoundState = ((uint32_t)(g_cewpSoundCount));
}

int32_t CountCewpSoundCharacter(Character *character, int32_t unused0) {
    if (MOTM_HasComponent(character))
        g_cewpSoundCount = ((int32_t)(((uint32_t)(g_cewpSoundCount)) + 1U));

    return 1;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SOND_NoOp_2() {
}
#endif

void SOND_EmitVFSynchronizedReactionSound(Character *character) {
    if (!character)
        return;
    SNDWrapper(0x1e76abU, 5U, character);
}

void SuspendCassetteAmbientBank() {
    if (SOND_QueryBankPlaybackState(3)) {
        g_pendingAmbientBank3Volume = SOND_QueryBankLevel(3, 0x4a0);
        shenExecuteAICACommand(0x1100a0, 3, 0);
    } else {
        g_pendingAmbientBank3Volume = 0;
    }
}

void ResumeCassetteAmbientBank() {
    if (!g_pendingAmbientBank3Volume)
        return;
    shenExecuteAICACommand(0x5ea8, 0, 0);
    shenExecuteAICACommand(0x4a0, 3, g_pendingAmbientBank3Volume);
    if (g_cewpSoundState)
        SOND_ResetCewpChannels();
}

#if SHENMUE_IS_S1
void SOND_NoOp_0() {
}
#endif

#if SHENMUE_IS_S1
void SOND_NoOp_1() {
}
#endif
#endif

void SOND_ResetBankNames() {
    int32_t index;
    for (index = 0; index < kAicaBankCount; ++index)
        g_soundTable[index][0] = 0;
}
#endif
