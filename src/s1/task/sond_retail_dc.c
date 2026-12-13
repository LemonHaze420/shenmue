#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_retail_dc.h"
#include <string.h>
#include <sg_gd.h>

void CVWK_Update(CVWK *work);
void SOND_UpdateAICA();
void ProcessSoundForCewpHandler();

void SuspendCassetteAmbientBank();
void ResumeCassetteAmbientBank();

void *g_voiceFile = nullptr;
char g_soundTable[kAicaBankCount][16] = SHEN_ZERO;
EnvironmentAicaBank g_environmentAicaBanks[16] = SHEN_ZERO;
int16_t g_environmentAicaBankSounds[16] = SHEN_ZERO;
AmbientSoundEntry *g_activeAmbientSounds = nullptr;
uint32_t g_ambientSoundPhase = 0;
uintptr_t g_cewpSoundState = 0;
int32_t g_aicaFrameTimer = 0;
int32_t g_soundBankVolumesMuted = 0;
SHEN_ARRAY(uint8_t, 8, g_cassetteSavedBankLevels) = SHEN_ZERO;
int32_t g_pendingAmbientBank3Volume = 0;
int32_t g_soundTaskState = 0;
void *g_pAMB1 = nullptr;

int32_t g_cewpSoundCount = 0;

int32_t CountCewpSoundCharacter(Character *character, int32_t unused0);

int32_t SOND_GetBankPlaybackState(int32_t bank) {
    return SOND_QueryBankPlaybackState(bank);
}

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
        if (--g_aicaFrameTimer < 1) {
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

void SOND_ExecuteAICACommand(uint32_t command, uint32_t bank, int32_t value) {
    shenExecuteAICACommand(command, bank, value);
}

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

#if SHENMUE_IS_S1
int32_t shenExecuteAicaCommand2Ch(uint32_t bank, uint32_t channel, uint32_t command, int32_t volume) {
    return ExecuteAicaCommand2Ch(bank, channel, command, volume);
}
#endif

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
                int8_t *const active = &g_environmentAicaBanks[bank].active;
                int8_t *const field = &g_environmentAicaBanks[bank].releaseVolume;
                const int8_t release = *field;
                shenExecuteAICACommand(0xa6, ((uint32_t)(bank)), 0);
                *active = 2;
                *field = release;
            }
        }
    }
}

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

void InitAMB1() {
    shenExecuteAICACommand(0x1200a0, 1, 0);
    g_activeAmbientSounds = nullptr;
    g_pAMB1 = HLib_AllocHeapMemBlock(sizeof(AmbientSoundEntry) * 16, SHEN_NAME_VALUE(TASK_AMB1));
    memset(g_pAMB1, 0, sizeof(AmbientSoundEntry) * 16);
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

int32_t SOND_ConsumeAicaEvent() {
    return SOND_ConsumeDriverEvent();
}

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
