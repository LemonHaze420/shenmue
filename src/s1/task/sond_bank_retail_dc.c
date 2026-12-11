#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/scen/retail_dc.h"
#include <sg_xpt.h>
#include <cri_adxf.h>
#include <cri_adxt.h>
#include <stdio.h>
#include <string.h>

char g_selectedSoundBankName[16] = SHEN_ZERO;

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
    SelectDiscDirectory(directory, 1);
    sectors = ((int32_t)(bufferBytes)) / 0x800;
    file = ADXF_Open(((char *)(filename)), nullptr);
    if (!file) {
        SelectDiscDirectory("/", 1);
        SelectDiscDirectory(directory, 1);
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

const char *SOND_ResolveBankName(const char *filename) {
    int32_t step;
    if (SIMM_CompareNames(filename, "SELECT"))
        return filename;
    step = ((int16_t)(SCEN_GetCurrentScenarioStep()));
    if (g_actNumber == 1) {
        if (step >= 110)
            step = 0;
    } else if (g_actNumber == 2) {
        if (step < 110 || step >= 200)
            step = 110;
    } else if (g_actNumber == 3 && step < 200) {
        step = 200;
    }
    sprintf(g_selectedSoundBankName, "fre%02d00.snd", step / 10);
    return g_selectedSoundBankName;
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

#endif
