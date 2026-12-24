#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DISP_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_DISP_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/hplg_retail_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct DisplayTaskData {
    int32_t textures[119];
    OriginalStrip strip;
};

struct DisplayTitleQuad {
    int16_t x;
    int16_t y;
    int16_t width;
    int16_t height;
    int16_t depth;
};


extern const DisplayTitleQuad kDisplayTitleQuads[7];
struct DisplayMenuCaption {
    int16_t texture;
    int16_t width;
    int16_t height;
};

extern const DisplayTitleQuad kDisplayMainMenuQuads[11];
extern const int8_t kDisplayMainMenuTextures[6];
extern const DisplayMenuCaption kDisplayMainMenuCaptions[9];
extern const DisplayTitleQuad kDisplayMenuDecorationQuads[4];
extern const int8_t kDisplayMenuDecorationTextures[4];
extern const int8_t kDisplayOptionsBaseTextures[5];
extern const int8_t kDisplayOptionsEntryTextures[8];
extern const int8_t kDisplayGameplayEntryTextures[5];
extern const int8_t kDisplayDialogueDescriptionTextures[4];
extern const int8_t kDisplayOptionsDescriptions[14];
extern const DisplayMenuCaption kDisplayGameplayDescriptions[10];
extern const int8_t kDisplayToggleTextures[6];
extern const DisplayTitleQuad kDisplayOptionsQuads[31];
extern const int8_t kDisplayDialoguePreviewTextures[4];
extern const int8_t kDisplayGameplayPreviewTextures[11];
extern const int16_t kDisplayGameplayPreviewQuads[8][3];

extern int32_t g_displayNoVmuTexture;
extern const DisplayTitleQuad kDisplayLoadQuads[16];
extern const DisplayTitleQuad kDisplayLoadChoiceQuads[2];
extern const DisplayTitleQuad kDisplayBattleLoadQuads[3];
extern const DisplayTitleQuad kDisplayLoadSlotIconQuads[9];
extern const DisplayTitleQuad kDisplayBattleSlotIconQuads[3];
#define DISPLAY_LOAD_SAVE_STATE_QUADS {{560, 66, 128, 32, -4}, {560, 176, 128, 32, -4}, {560, 286, 128, 32, -4}}
SHEN_INLINE constexpr DisplayTitleQuad kDisplayLoadSaveStateQuads[3] = DISPLAY_LOAD_SAVE_STATE_QUADS;
extern const DisplayTitleQuad kDisplayBattleSaveStateQuad;
extern const int16_t kDisplayLoadGlyphX[15];
extern const int16_t kDisplayLoadGlyphY[6];

extern int16_t g_displayLoadTextures[16];
extern int16_t g_displayLoadChoiceTextures[2];
extern int16_t g_displayBattleLoadTextures[3];
extern int16_t g_displayLoadSaveStateTextures[3];
extern int16_t g_displayLoadGlyphs[90];
extern int16_t g_displayLoadSlotIcons[9];
extern DisplayTitleQuad g_displayLoadSaveStateQuads[3];
extern int8_t g_displayLoadDecorationTextures[4];
extern int32_t g_displayLoadConfirmationActive;

struct DisplayModuleWork {
    int32_t attractDelay;
    Task *film;
};




#define TASK_TITLE_TEMP ((shen_name)(SHEN_NAME4('T', 'E', 'M', 'P')))
SHEN_INLINE SHEN_CONSTEXPR const char *kDisplaySpriteFiles[2] = {"TITLE4_A.GZ", "OPTION.GZ"};
SHEN_INLINE SHEN_CONSTEXPR const char *kDisplayMusicFiles[2] = {"bgm110.snd", "spp004.snd"};
extern const uint32_t kDisplayMusicCommands[2];
extern const int32_t kDisplayMusicVolumes[2];
#define AREA_OP02 ((shen_name)(SHEN_NAME4('O', 'P', '0', '2')))
#define AREA_OP00 ((shen_name)(SHEN_NAME4('O', 'P', '0', '0')))
#define AREA_MFBT ((shen_name)(SHEN_NAME4('M', 'F', 'B', 'T')))
extern const int16_t kDisplayPhaseDelays[10];

extern DisplayTaskData *g_displayTaskData;
extern const BookkeepingDisplayPrefix *g_displayBookkeeping;
extern int32_t g_displayFadeOverrideActive;
extern int32_t g_displayMenuState;
extern int32_t g_displayPhase;
extern int32_t g_displayLastPhase;
extern int32_t g_displayPhaseDelay;
extern int32_t g_displayAlpha;
extern int32_t g_displayAlphaStep;
extern int32_t g_displayBlinkTicks;
extern float g_displayTitleAngle;
extern int32_t g_isOnMainMenu;
extern int32_t g_displayCapturedLanguageSettings[2];
extern int32_t g_displayCapturedGameplaySettings[4];
extern int32_t g_settingFlagsCaptured;
extern int32_t g_mainMenuSelection;
extern int32_t g_displayInputDelay;
extern int32_t g_displaySaveFlowState;
extern int32_t g_displayPromptMode;
extern int32_t g_displayPreviousStorageConnected;
extern int32_t g_is70ManBattleLoad;
extern int32_t g_displaySettingsDirty[2];
extern int32_t g_displayOptionsSelection;
extern int32_t g_displayGameplaySelection;

void DISP_Module(TaskData *taskData);
void DISP_Callback(TaskData *taskData);
void DISP_WaitForTitleInput(TaskData *taskData);
void DISP_OnBookkeepingCacheRefreshed(const SHEN_BYTE *cache);
void SetIntroSceneInfo(TaskData *taskData);
void DISP_BeginNewGame(TaskData *taskData);
void DISP_BeginLoadMenu(TaskData *taskData);
void DISP_BeginOptionsMenu(TaskData *taskData);
void DISP_UpdateOptionsMenu(TaskData *taskData);
void DISP_UpdateGameplayOptions(TaskData *taskData);
void DISP_InitializeLoadMenu(TaskData *taskData);
void DISP_UpdateStoragePrompt(TaskData *taskData);
void DISP_DelayedStartNewGame(TaskData *taskData);
void DISP_WaitForSaveBeforeNewGame(TaskData *taskData);
void DISP_CancelStoragePrompt();
void DISP_OpenStoragePrompt(int32_t mode);
void SetIntroScene(TaskData *taskData);
void DISP_LoadTitleSprites(int32_t index);
void DISP_ConfigureMusic(int32_t bank, int32_t reload);
void DISP_DrawSplashSprite(int32_t phase, OriginalStrip strip);
void DISP_DrawTitleSprites(OriginalStrip strip);
void DISP_DrawNoVmuPrompt(OriginalStrip strip);
void DISP_DrawMenuSprite(int32_t texture, const DisplayTitleQuad *quad, uint8_t flags);
int32_t DISP_HasSystemSave();
int32_t DISP_HasGameSaves();
void DISP_DrawMainMenu();
void DISP_DrawOptionsMenu();
void DISP_DrawLoadMenu();
void DISP_ResetMainMenu();
void SetSettingFlags();
void DISP_ApplySettings(int32_t mode);
void HLib_UpdateTaskQueueAndResetAICA(SystemModule module, int32_t resetTitleState);
int32_t DISP_AreSettingsCaptured();

#endif

#endif
