#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DISP_HPP)
#define SHENMUE_S1_TASK_DISP_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include <stdbool.h>
#include <stdint.h>

extern int32_t g_bIsNewGame;
extern uint8_t g_displayActNumber;
extern int32_t g_isOnMainMenu;

extern int32_t g_mainMenuOpened;
extern int32_t g_returnToPressStart;
extern uint8_t g_hasPickedSaveData;
extern int32_t g_numRemainLoadAttempts;
extern int32_t g_is70ManBattleLoad;
extern int32_t g_pickedSaveResumeKind;
extern int32_t g_settingFlagsCaptured;
extern int32_t g_displayCapturedLanguageSettings[2];
extern int32_t g_displayCapturedGameplaySettings[4];
extern int32_t g_displaySettingsDirty[2];
extern int32_t g_70ManBattleLoadBeforeSettings;

struct LoadingScreenSaveRecord {
    int32_t present;
    char gameTime[16];
    char gameDate[16];
    int32_t locationKind;
    char location[32];
    char systemDate[16];
    char systemTime[16];
    int32_t actNumber;
};

extern SHEN_ARRAY(LoadingScreenSaveRecord, 10, g_loadingScreenSaveRecords);

SHEN_INLINE constexpr SHEN_ARRAY(SHEN_CONST char *, 5, kSaveLocationStringIds) = {"UISAVELOC0", "UISAVELOC1", "UISAVELOC2", "UISAVELOC3", "UISAVELOC4"};

int32_t DISP_GetTitleState() noexcept;
bool DISP_IsOnMainMenu() noexcept;

#if SHENMUE_IS_DEMO
struct TrialTitleWork {
    Task *film;
    int32_t attractDelay;
    int32_t fadeDelay;
};


struct TrialTitleQuad {
    float x;
    float y;
    int16_t width;
    int16_t height;
    int16_t texture;
    int16_t alternate;
    float depth;
};



extern const SHEN_ARRAY(TrialTitleQuad, 15, kTrialMainMenuQuads);

extern const SHEN_ARRAY(TrialTitleQuad, 26, kTrialAreaMenuQuads);

extern const SHEN_ARRAY(TrialTitleQuad, 31, kTrialOptionsQuads);

#define kTrialTitleToken ((shen_name)(SHEN_NAME4('T', 'N', 'T', 'L')))
#define kTrialSystemTitleToken ((shen_name)(SHEN_NAME4('S', 'L', 'T', 'L')))
#define kTrialAreaMain ((shen_name)(SHEN_NAME4('T', 'I', 'K', 'N')))
extern const SHEN_ARRAY(shen_name, 5, kTrialTitleAreas);
extern const int32_t kTrialDialogueGlyphs[4][3];
extern const int8_t kTrialOptionMaximum[2];

extern int8_t g_trialTitleState;
extern int8_t g_trialTitleSelection;
extern int8_t g_trialTitleAreaSelection;
extern int8_t g_trialTitleOptionSelection;
extern int8_t g_trialTitleAudioOption;
extern int8_t g_trialTitleAreaJumpOption;
extern int8_t g_trialTitleDialogueOption;
extern int8_t g_trialTitlePreviousDialogueOption;
extern uint16_t g_trialTitlePressed;
extern uint16_t g_trialTitleHeld;
extern uint16_t g_trialTitleRepeated;
extern uint16_t g_trialTitleRepeatDelay;
extern uint32_t g_trialTitleCursorColour;
extern int32_t g_trialTitleCursorAlpha;
extern int32_t g_trialTitleCursorDelta;
extern SHEN_ARRAY(int32_t, 71, g_trialSystemTitleTextures);
extern SystemModule g_trialTitleNextModule;
extern int32_t g_trialTitlePromptAlpha;
extern int32_t g_trialTitleAlternateAlpha;
extern uint32_t g_trialTitlePromptColour;
extern uint32_t g_trialTitleAlternateColour;
extern int16_t g_trialTitleInputDelay;
extern int16_t g_trialTitleBlinkTicks;
extern uint8_t g_trialTitleBlinkPhase;
extern SHEN_ARRAY(int32_t, 3, g_trialTitleTextures);
void TrialTitle_ResetBlink(uint8_t reverse);
void TrialTitle_DrawPressStart();
void TrialTitle_ResetState();
void TrialTitle_ResetGame();
void TrialTitle_Module(TaskData *taskData);
bool TrialTitle_DrawFrontend(uint32_t renderTarget);
void TrialTitle_FadeIn(TaskData *taskData);
void TrialTitle_FadeOut(TaskData *taskData);
void TrialTitle_PressStart(TaskData *taskData);
void TrialTitle_EnterMenu(TaskData *taskData);
void TrialTitle_Menu(TaskData *taskData);
void TrialTitle_AreaSelect();
void TrialTitle_Options();
void TrialTitle_DrawOptions();
void TrialTitle_Exit(TaskData *taskData);
#endif

void InternalInit();
void DISP_Module(TaskData *taskData);
int32_t LoadIntro();
void GetSaveSlotString();
void LoadSceneForSaveFile(int32_t actNumber);
void HLTaskFunc_InternalWeatherInit(int32_t mode);
void Script_cdttUtil(ScenarioContext *context, void *rawParams);
void Script_CtrlTimeLimit(ScenarioContext *context, void *rawParams);

#endif
