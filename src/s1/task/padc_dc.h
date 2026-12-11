#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_PADC_HPP)
#define SHENMUE_S1_TASK_PADC_HPP
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/input_dc.h"
#endif

#pragma pack(push, 1)
struct PadCaptureEntry {
    uint32_t flags;
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    InputSlot input;
#endif
};

struct PadCaptureTaskData {
    PadCaptureEntry entries[16];
    PadCaptureEntry *currentBoundEntry;
};
#pragma pack(pop)







#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)




#endif

extern Task *g_pPadCaptureTask;
extern uint16_t g_xinputReserved;

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void PADC_Init(int16_t queue);
void PADC_ResetEntries();
void PADC_ClearInput(InputSlot *input);
InputSlot *PADC_GetInput(PadCaptureEntry *entry);
int32_t PADC_IsEntryCaptured(const PadCaptureEntry *entry);
void PADC_ReleaseEntry(PadCaptureEntry *entry);
#endif
void PADC_Shutdown();
PadCaptureTaskData *PADC_CurrentData();
void PADC_Task_Callback(TaskData *taskData);
PadCaptureEntry *AllocateClearedPADCEntry();
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
PadCaptureEntry *shenUpdateInputsInto(PadCaptureEntry *entry);
#endif
bool ReleasePADCEntry(PadCaptureEntry *entry, PadCaptureEntry *restoreEntry SHEN_DEFAULT(nullptr));
PadCaptureEntry *BindMapControlPADCEntry();
uint16_t ReadPadCaptureMode(const PadCaptureEntry *entry, uint32_t mode);

#endif
