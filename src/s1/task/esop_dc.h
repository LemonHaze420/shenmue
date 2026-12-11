#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_ESOP_HPP)
#define SHENMUE_S1_TASK_ESOP_HPP
#include "shenmue_dc.h"

#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_dc.h"
#include "s1/task/padc_dc.h"
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct EasyOptionState {
    int8_t selectedOption;
    int8_t selectedValue;
    uint8_t embeddedOwner;
    uint8_t retained03;
    uint8_t state;
    uint8_t visible;
    uint8_t previousSicnPolicy;
    uint8_t previousSicnActive;
    uint16_t previousSicnState;
    uint16_t previousHelpToken;
    int16_t labels[15];
    int8_t rowTokens[4][3];
    uint8_t optionCount;
    int8_t binaryValueTokens[2];
    uint8_t retained39;
    IconMenuPosition position;
    SHEN_BYTE retained52[4];
    ScreenSpaceParams sprite;
    int16_t helpSurfaces[2];
    PadCaptureEntry *previousInput;
    PadCaptureEntry *input;
    int8_t optionValues[4];
    int16_t pulse;
    int16_t pulseStep;
};
#pragma pack(pop)

extern EasyOptionState g_easyOptionState;
extern uint8_t g_easyOptionRequest;
extern uint8_t g_easyOptionActive;
void ESOP_RequestOpen(uint8_t menu);
uint32_t ESOP_IsActive();
void SetupESOP(TaskData *data);
void UP_InitEasyOption_ESOP_Callback(TaskData *data);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/padc_dc.h"

struct EasyOptionState {
    int32_t state;
    PadCaptureEntry *padEntry;
    int16_t lastFileIndex;
    SHEN_BYTE retained0a[2];
};
struct EasyOptionText {
    int16_t x;
    int16_t y;
    int16_t width;
    int16_t height;
    int16_t surface;
    int16_t colour;
};
struct EasyOptionFile {
    int16_t kind;
    int16_t index;
    char label[40];
    EasyOptionText text;
};

extern const char kEasyOptionFileLabels[10][40];
SHEN_INLINE constexpr char kEasyOptionNewFileLabel[] = "\xbf\xb7\xb5\xac\xa5\xd5\xa5\xa1\xa5\xa4\xa5\xeb";
SHEN_INLINE constexpr char kEasyOptionConfirmLabel[] = "\xa4\xe8\xa4\xed\xa4\xb7\xa4\xa4\xa4\xc7\xa4\xb9\xa4\xab\xa1\xa9";
SHEN_INLINE constexpr char kEasyOptionCreateLabel[] = "\xbf\xb7\xb5\xac\xa5\xd5\xa5\xa1\xa5\xa4\xa5\xeb\xa4\xf2\xba\xee\xc0\xae\xa4"
                                                      "\xb7\xa4\xde\xa4\xb9";
SHEN_INLINE constexpr char kEasyOptionOverwriteLabel[] = "\xa4\xb3\xa4\xce\xa5\xd5\xa5\xa1\xa5\xa4\xa5\xeb\xa4\xcb\xbe\xe5\xbd\xf1\xa4"
                                                         "\xad\xa4\xb7\xa4\xde\xa4\xb9";
extern EasyOptionState g_easyOptionState;
extern Task *g_easyOptionTask;
extern EasyOptionFile g_easyOptionFiles[200];
extern EasyOptionText g_easyOptionConfirmText;
extern EasyOptionText g_easyOptionCreateText;
extern EasyOptionText g_easyOptionOverwriteText;
extern int16_t g_easyOptionFileCount;
extern PadCaptureEntry *g_easyOptionPreviousPad;
extern int16_t g_easyOptionFirstRow;
extern int16_t g_easyOptionSelectedRow;
Task *ESOP_Init();
void ESOP_Shutdown();
void SetupESOP(TaskData *taskData);
void UP_InitEasyOption_ESOP_Callback(TaskData *taskData);
void ESOP_DrawText(const EasyOptionText *text);
void ESOP_DrawBackground();
void ESOP_InitializeFileList();
void ESOP_AllocateTextSurfaces();
void ESOP_FreeTextSurfaces();
#endif

#endif
