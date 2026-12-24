#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"

int32_t syCfgInit(void *buffer);
int32_t syCfgExit();
int32_t syCfgGetSoundMode(int32_t *mode);
int32_t syCfgSetSoundMode(int32_t mode);

void SOND_ResetBankNames() {
    int32_t index;
    for (index = 0; index < kAicaBankCount; ++index)
        g_soundTable[index][0] = 0;
}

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

int32_t SOND_IsBankNameLoaded(const char *filename, int32_t bank) {
    if (SIMM_CompareNames(filename, g_soundTable[bank]) == 0)
        return 1;
    return 0;
}

#endif
