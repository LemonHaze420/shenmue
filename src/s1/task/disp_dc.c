#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/boot_dc.h"
#include "s1/input_dc.h"

int32_t g_isOnMainMenu = 0;

void FreeAllTextureResources();
int32_t shenExecuteAICACommand(uint32_t command, uint32_t argument, int32_t parameter);
extern int32_t g_exitOnSoftReset;

void DISP_Module(TaskData * unused) {
    uint16_t first;
    uint16_t second;
    FreeAllTextureResources();
    shenExecuteAICACommand(0x100a0, 0, 0);
    first = g_inputState.slots[1].held;
    second = g_inputState.slots[2].held;
    if ((first & 0x5000) == 0x5000 && (second & 0xa000) == 0xa000 && (first & 0x400) && (second & 0x200) && !(first & 0x200) && !(second & 0x400)) {
        g_exitOnSoftReset = 0;
        HLib_UpdateTaskQueue(Credits, 0);
    } else {
        HLib_UpdateTaskQueue(TrialTitle, 0);
    }
}

#endif
