#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "auto_test_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/disp_retail_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/input_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/krep_dc.h"
#include "s1/task/cdtt_retail_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/save_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/initialization_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/warn_dc.h"
#include "s1/task/wexe_dc.h"
#include "enhancements/misc_mods_dc.h"
#if SHENMUE_DC_MODS
#define DISP_70_MAN_AVAILABLE() (g_displayBookkeeping->progress || MOD_ENABLED(AlwaysAllowed70MB))
#define DISP_70_MAN_DRAWN() (g_displayMenuState == 1 ? DISP_70_MAN_AVAILABLE() : g_displayBookkeeping->progress)
#else
#define DISP_70_MAN_AVAILABLE() g_displayBookkeeping->progress
#define DISP_70_MAN_DRAWN() g_displayBookkeeping->progress
#endif

#if !MATCHING
int32_t SOND_GetBankPlaybackState(int32_t bank);
#endif

DisplayTaskData *g_displayTaskData;
const BookkeepingDisplayPrefix *g_displayBookkeeping = nullptr;
int32_t g_displayFadeOverrideActive;
int32_t g_displayMenuState;
int32_t g_displayPhase;
int32_t g_displayLastPhase;
int32_t g_displayPhaseDelay;
int32_t g_displayAlpha;
int32_t g_displayAlphaStep;
int32_t g_displayBlinkTicks;
float g_displayTitleAngle;
int32_t g_isOnMainMenu;
int32_t g_displayCapturedLanguageSettings[2] = {0, 0};
int32_t g_displayCapturedGameplaySettings[4] = {0, 0, 0, 0};
int32_t g_settingFlagsCaptured = 0;
int32_t g_mainMenuSelection = 0;
int32_t g_displayInputDelay;
int32_t g_displaySaveFlowState;
int32_t g_displayPromptMode;
int32_t g_displayPreviousStorageConnected;
int32_t g_is70ManBattleLoad;
int32_t g_displaySettingsDirty[2] = {0, 0};
int32_t g_displayOptionsSelection = 1;
int32_t g_displayGameplaySelection;
int32_t g_displayNoVmuTexture = -1;

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include <string.h>

static const char *displayLanguageCodes[] = {"E", "G", "F", "S"};
static const char *displayTitlePrefixes[] = {"TITLE4_", "OPTION_"};
static char displayTitleFile[32];
static char displayNoVmuFile[32];
static uint32_t displayVideoFlags = 0;
int32_t DISP_IsStoredVideoModeCompatible(void);
#endif

int32_t DISP_IsOptionChoiceSelected(int32_t choice);

void DISP_ResetMainMenu() {
    g_displayTitleAngle = 0.0f;
    g_displayMenuState = 0;
    g_displayAlpha = 0;
    g_displayAlphaStep = 16;
}

void DISP_LoadTitleSprites(int32_t index) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    void *data;
    if (index < 0 || index > 1)
        return;
    memset(displayTitleFile, 0, sizeof(displayTitleFile));
    strcpy(displayTitleFile, displayTitlePrefixes[index]);
    strcat(displayTitleFile, displayLanguageCodes[GetMenuLanguage()]);
    strcat(displayTitleFile, ".GZ");
    data = LoadGzippedSpriteIntoHeapMem("sprite", displayTitleFile, TASK_TITLE_TEMP);
#else
    void *const data = LoadGzippedSpriteIntoHeapMem("sprite", kDisplaySpriteFiles[index], TASK_TITLE_TEMP);
#endif
    LoadSpriteTextureList(data, g_displayTaskData->textures);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

int32_t DISP_HasSystemSave() {
    return g_displayBookkeeping->slots[0].savePresent;
}

int32_t DISP_HasGameSaves() {
    int32_t slot;
    for (slot = 1; slot < 4; ++slot) {
        if (g_displayBookkeeping->slots[slot].savePresent)
            return 1;
    }
    return 0;
}

void SetSettingFlags() {
    g_displayCapturedLanguageSettings[0] = GetLanguage() == 0;
    g_displayCapturedLanguageSettings[1] = GetDialogueMode();
    g_displayCapturedGameplaySettings[0] = SOND_GetSystemOutputMode() == 0;
    g_displayCapturedGameplaySettings[2] = GetDefaultTriggerLayout();
    g_displayCapturedGameplaySettings[3] = GetWeatherMode();
    g_displayCapturedGameplaySettings[1] = GetAreaJumpEnabled() == 0;
    g_settingFlagsCaptured = 1;
}

int32_t DISP_AreSettingsCaptured() {
    return g_settingFlagsCaptured;
}

void DISP_ApplySettings(int32_t mode) {
    SOND_SetSystemOutputMode(g_displayCapturedGameplaySettings[0] == 0);
    if (mode || g_displaySettingsDirty[0]) {
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        SetLanguage(g_displayCapturedLanguageSettings[0] == 0);
#else
        InitialiseShenmueSettings(g_displayCapturedLanguageSettings[0] == 0);
#endif
        SetDialogueMode(((uint8_t)(g_displayCapturedLanguageSettings[1])));
    }
    if (mode || g_displaySettingsDirty[1]) {
        SetDefaultTriggerLayout(g_displayCapturedGameplaySettings[2]);
        SetAreaJumpEnabled(g_displayCapturedGameplaySettings[1] == 0);
        SetWeatherMode(g_displayCapturedGameplaySettings[3]);
    }
    if (mode <= 1) {
        g_displaySettingsDirty[0] = 0;
        g_displaySettingsDirty[1] = 0;
    }
    if (!g_displayBookkeeping->progress)
        SetWeatherMode(0);
    Weather_SetWeatherDataByMode(GetWeatherMode());
}

#if SHENMUE_DC_MODS
#define DISP_MODS_SELECTION 4
#define DISP_MODS_STATE 4
static int32_t displayModsLabel = -1;
static int32_t displayModsHelp = -1;

static void DISP_UpdateModsMenu(TaskData *taskData) {
    if (ModsMenu_Update(g_inputState.slots[0].pressedPriority, g_inputState.slots[0].repeatedPresses)) {
        g_displayMenuState = 1;
        g_displayInputDelay = 4;
        HLib_SetCurrentTaskMainCallback(DISP_UpdateOptionsMenu);
    }
}

static void DISP_DrawModsEntry(void) {
    DisplayTitleQuad quad;
    const int32_t selected = g_displayOptionsSelection == DISP_MODS_SELECTION;
    const int32_t texture = g_displayTaskData->textures[selected ? 5 : 6];
    quad.x = DISP_70_MAN_AVAILABLE() ? 453 : 222;
    quad.y = 318;
    quad.width = 256;
    quad.height = 128;
    quad.depth = -4;
    DISP_DrawMenuSprite(texture, &quad, 0);
    if (selected)
        DISP_DrawMenuSprite(texture, &quad, 0x10);
    quad.width = 96;
    quad.height = 48;
    quad.depth = -3;
    DISP_DrawMenuSprite(displayModsLabel, &quad, 0);
}
#endif

void DISP_UpdateOptionsMenu(TaskData *taskData) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    register int32_t maximum;
#else
    int32_t maximum;
#endif
    const uint16_t input = g_inputState.slots[0].pressedPriority;
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
    maximum = DISP_70_MAN_AVAILABLE() ? 3 : 2;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (displayVideoFlags & 0x20000U) {
        if (input & 0x600U) {
            WRN_SetMessage(0, 0);
            displayVideoFlags &= ~0x20000U;
        }
        return;
    }
#endif
#if SHENMUE_DC_MODS
    if (input & 0x3000U) {
        sondExecuteAICACommand(0x200ab, 0, 0);
        if (input & 0x2000U)
            g_displayOptionsSelection = g_displayOptionsSelection == DISP_MODS_SELECTION ? 1 :
                g_displayOptionsSelection < maximum ? g_displayOptionsSelection + 1 : DISP_MODS_SELECTION;
        else
            g_displayOptionsSelection = g_displayOptionsSelection == DISP_MODS_SELECTION ? maximum :
                g_displayOptionsSelection > 1 ? g_displayOptionsSelection - 1 : DISP_MODS_SELECTION;
    }
    if (g_displayOptionsSelection == DISP_MODS_SELECTION) {
        if ((input & 0x600U) == 0x400U) {
            ModsMenu_Open();
            g_displayMenuState = DISP_MODS_STATE;
            HLib_SetCurrentTaskMainCallback(DISP_UpdateModsMenu);
            return;
        }
        maximum = DISP_MODS_SELECTION;
    }
#else
    if (input & 0x3000U) {
        SOND_ExecuteAICACommand(0x200ab, 0, 0);
        if (input & 0x2000U)
            ++g_displayOptionsSelection;
        else
            --g_displayOptionsSelection;
    }
#endif
    if (g_displayOptionsSelection > maximum)
        g_displayOptionsSelection = 1;
    if (g_displayOptionsSelection < 1)
        g_displayOptionsSelection = maximum;
    if (input & 0xc000U) {
        int32_t choice = (input & 0x4000U) ? 0 : 1;
        if (g_displayCapturedLanguageSettings[0] && g_displayOptionsSelection == 1) {
            if (!choice)
                choice = -1;
            g_displayCapturedLanguageSettings[g_displayOptionsSelection] += choice;
            if (g_displayCapturedLanguageSettings[g_displayOptionsSelection] < 0)
                g_displayCapturedLanguageSettings[g_displayOptionsSelection] = 0;
            else if (g_displayCapturedLanguageSettings[g_displayOptionsSelection] > 3)
                g_displayCapturedLanguageSettings[g_displayOptionsSelection] = 3;
            else
                SOND_ExecuteAICACommand(0x500ab, 0, 0);
        } else if (!g_displayOptionsSelection) {
            if (g_displayCapturedLanguageSettings[g_displayOptionsSelection] != choice) {
                SOND_ExecuteAICACommand(0x500ab, 0, 0);
                g_displayCapturedLanguageSettings[g_displayOptionsSelection] = choice;
            }
            if (!g_displayCapturedLanguageSettings[g_displayOptionsSelection])
                g_displayCapturedLanguageSettings[1] = 2;
        }
    }
    if (!(input & 0x600U))
        return;
    if ((input & 0x200U) || (g_displayOptionsSelection != 2 && g_displayOptionsSelection != 3)) {
        SOND_ExecuteAICACommand(0x900ab, 0, 0);
        FreeAllTextureResources();
        DISP_LoadTitleSprites(0);
        DISP_ApplySettings(2);
        g_displayTitleAngle = 0.0f;
        g_displayMenuState = 0;
        g_displayAlpha = 0;
        g_displayAlphaStep = 16;
        g_displayInputDelay = 4;
        HLib_SetCurrentTaskMainCallback(SetIntroSceneInfo);
    } else if (g_displayOptionsSelection == 2) {
        SOND_ExecuteAICACommand(0x900ab, 0, 0);
        g_displayMenuState = 3;
        g_displaySettingsDirty[1] = 1;
        HLib_SetCurrentTaskMainCallback(DISP_UpdateGameplayOptions);
    } else if (g_displayOptionsSelection == 3) {
        if (g_actNumber == 3) {
            if (DISP_HasGameSaves()) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
                if (!DISP_IsStoredVideoModeCompatible()) {
                    SOND_ExecuteAICACommand(0x800ab, 0, 0);
                    displayVideoFlags |= 0x20000U;
                    WRN_SetMessage((int8_t)GetVideoMode() == 'P' ? 29 : 31, 0);
                    return;
                }
#endif
                SOND_ExecuteAICACommand(0x900ab, 0, 0);
                g_is70ManBattleLoad = 2;
                g_displayInputDelay = 4;
                g_loadMenuJapaneseMode = g_displayCapturedLanguageSettings[0] == 0;
                HLib_SetCurrentTaskMainCallback(DISP_InitializeLoadMenu);
            } else {
                SOND_ExecuteAICACommand(0x800ab, 0, 0);
            }
        } else {
            g_displaySaveFlowState = 3;
            DISP_OpenStoragePrompt(22);
        }
    }
}

void DISP_UpdateGameplayOptions(TaskData *taskData) {
    const uint16_t input = g_inputState.slots[0].pressedPriority;
    const int32_t maximum = g_displayBookkeeping->progress ? 3 : 2;
    if (input & 0x2000U) {
        SOND_ExecuteAICACommand(0x200ab, 0, 0);
        ++g_displayGameplaySelection;
    } else if (input & 0x1000U) {
        SOND_ExecuteAICACommand(0x200ab, 0, 0);
        --g_displayGameplaySelection;
    }
    if (g_displayGameplaySelection > maximum)
        g_displayGameplaySelection = 0;
    else if (g_displayGameplaySelection < 0)
        g_displayGameplaySelection = maximum;
    if (input & 0xc000U) {
        const int32_t choice = (input & 0x4000U) ? 0 : 1;
        if (g_displayCapturedGameplaySettings[g_displayGameplaySelection] != choice) {
            SOND_ExecuteAICACommand(0x500ab, 0, 0);
            g_displayCapturedGameplaySettings[g_displayGameplaySelection] = choice;
        }
    }
    if (input & 0x600U) {
        SOND_ExecuteAICACommand(0x900ab, 0, 0);
        g_displayOptionsSelection = 2;
        g_displayMenuState = 1;
        g_displayInputDelay = 4;
        HLib_SetCurrentTaskMainCallback(DISP_UpdateOptionsMenu);
    }
}

void HLib_UpdateTaskQueueAndResetAICA(SystemModule module, int32_t resetTitleState) {
    if (resetTitleState)
        g_isOnMainMenu = 0;
    SOND_ExecuteAICACommand(0x1200a0, 2, 0);
    HLib_UpdateTaskQueue(module, 0);
}

void SetIntroScene(TaskData *unused) {
    g_sceneId = 1;
    g_areaId = SHEN_NAME_VALUE(AREA_OP02);
    g_entryPoint = 1;
    HLib_UpdateTaskQueueAndResetAICA(ENUM_VALUE(SystemModule, Map), 0);
}

void DISP_StartNewGame() {
    if (!shenSetupPlayerDefaultsNewGame()) {
        g_displaySaveFlowState = 2;
        DISP_OpenStoragePrompt(12);
        return;
    }
    WRN_SetMessage(0, 0);
    g_sceneId = 1;
    g_areaId = SHEN_NAME_VALUE(AREA_OP00);
    g_entryPoint = 0;
    FreeAllTextureResources();
    DISP_ApplySettings(1);
    HLib_UpdateTaskQueueAndResetAICA(Map, 1);
}

void DISP_WaitForSaveBeforeNewGame(TaskData *taskData) {
    if (!SAVE_GetDisplayModuleState())
        DISP_StartNewGame();
}

void DISP_UpdateStoragePrompt(TaskData *taskData) {
    int32_t previous;
    const uint16_t input = g_inputState.slots[0].pressedPriority;
#if SHEN_AUTO_TEST_ENABLED
    PromptFrame(g_displayPromptMode, g_displaySaveFlowState == 0);
#endif
    if (--g_displayInputDelay > 0) {
        WRN_SetMessage(g_displayPromptMode, g_displaySaveFlowState);
        return;
    }
    g_displayInputDelay = 0;
    previous = g_displaySaveFlowState;
    if (g_displayPromptMode != 14 && (previous < 2 || (previous > 3 && g_displayBookkeeping->storageConnected))) {
        if (input & 0x4000U)
            g_displaySaveFlowState = 0;
        else if (input & 0x8000U)
            g_displaySaveFlowState = 1;
        if (g_displaySaveFlowState != previous)
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
    }
    WRN_SetMessage(g_displayPromptMode, g_displaySaveFlowState);
    if (g_displayPreviousStorageConnected != g_displayBookkeeping->storageConnected) {
        WRN_SetMessage(0, 0);
        if (g_displayBookkeeping->storageConnected)
            DISP_CancelStoragePrompt();
        else
            DISP_OpenStoragePrompt(5);
    }
    if (!(input & 0x600U))
        return;
    if ((input & 0x200U) || g_displaySaveFlowState) {
        WRN_SetMessage(0, 0);
        DISP_CancelStoragePrompt();
        return;
    }
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    if (g_displayPromptMode == 13) {
        WRN_SetMessage(0, 0);
        SAVE_OpenDisplayModule(9);
        HLib_SetCurrentTaskMainCallback(DISP_WaitForSaveBeforeNewGame);
    } else {
        g_displayInputDelay = 15;
        HLib_SetCurrentTaskMainCallback(DISP_DelayedStartNewGame);
    }
}

void DISP_DelayedStartNewGame(TaskData *taskData) {
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
    DISP_StartNewGame();
}

void DISP_CancelStoragePrompt() {
    if (g_displaySaveFlowState == 4 || g_displayPromptMode == 13) {
        g_displaySaveFlowState = 1;
        DISP_OpenStoragePrompt(4);
    } else {
        SOND_ExecuteAICACommand(0x100ab, 0, 0);
        g_displayInputDelay = 4;
        HLib_SetCurrentTaskMainCallback(g_displaySaveFlowState == 3 ? DISP_UpdateOptionsMenu : SetIntroSceneInfo);
    }
}

void DISP_OpenStoragePrompt(int32_t mode) {
    SOND_ExecuteAICACommand(0x800ab, 0, 0);
    g_displayInputDelay = 15;
    g_displayPromptMode = mode;
    g_displayPreviousStorageConnected = g_displayBookkeeping->storageConnected;
    HLib_SetCurrentTaskMainCallback(DISP_UpdateStoragePrompt);
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
const uint32_t kDisplayMusicCommands[2] = {0x3fa8, 0x3fa8};
const int32_t kDisplayMusicVolumes[2] = {117, 117};
#endif

void DISP_ConfigureMusic(int32_t bank, int32_t reload) {
    if (g_displayPhase == 7) {
        SOND_PlayCdAudio(0xf0004, 0);
    } else if (g_displayPhase == 4) {
        SOND_PlayCdAudio(0xe0005, 0);
    } else {
        SOND_StopCdAudio();
        if (reload) {
            SetAudioScene(((uint32_t)(-1)), 4, "FREE");
            SetAudioScene(((uint32_t)(-1)), 2, kDisplayMusicFiles[bank]);
        }
        SOND_ExecuteAICACommand(kDisplayMusicCommands[bank], 0, 0);
        SOND_ExecuteAICACommand(0x4a0, 2, kDisplayMusicVolumes[bank]);
    }
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
int32_t DISP_IsStoredVideoModeCompatible(void) {
    const int8_t saved = (int8_t)HPLG_GetStoredVideoMode();
    if (saved == 'P') {
        if (saved == (int8_t)GetVideoMode())
            return 1;
        return 0;
    }
    if ((int8_t)GetVideoMode() == 'P')
        return 0;
    return 1;
}
#endif

void SetIntroSceneInfo(TaskData *unused) {
    int32_t previous;
    const uint16_t input = g_inputState.slots[0].pressedPriority;
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (displayVideoFlags & 0x8000U) {
        if (input & 0x600U) {
            WRN_SetMessage(0, 0);
            displayVideoFlags &= ~0x8000U;
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
        }
        return;
    }
#endif
    previous = g_mainMenuSelection;
    if (input & 0xf000U) {
        if ((input & 0x8000U) && previous != 2)
            g_mainMenuSelection = 2;
        else if ((input & 0x4000U) && previous != 1)
            g_mainMenuSelection = 1;
        else if ((input & 0x1000U) && previous != 0)
            g_mainMenuSelection = 0;
        else if ((input & 0x2000U) && previous != 3)
            g_mainMenuSelection = 3;
        if (g_mainMenuSelection != previous)
            SOND_ExecuteAICACommand(0x200ab, 0, 0);
    }
    if (input & 0x400U) {
        g_displayAlpha = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        if (!SAVE_CheckExistingGameFile() && !DISP_IsStoredVideoModeCompatible()) {
            WRN_SetMessage((int8_t)GetVideoMode() == 'P' ? 29 : 31, 0);
            SOND_ExecuteAICACommand(0x800ab, 0, 0);
            displayVideoFlags |= 0x8000U;
            return;
        }
#endif
        if (g_mainMenuSelection == 0) {
            if (g_actNumber == 1) {
                if (g_displayBookkeeping->storageConnected) {
                    g_displaySaveFlowState = 4;
                    if (SAVE_GetStorageStatus() == -3) {
                        DISP_OpenStoragePrompt(14);
                        return;
                    }
                    if (SAVE_CheckExistingGameFile() == -4 && ((uint32_t)(SAVE_GetFreeBlocks())) < 80U) {
                        DISP_OpenStoragePrompt(3);
                        return;
                    }
                    if (SAVE_CheckExistingGameFile() == -4 && ((uint32_t)(SAVE_GetFreeBlocks())) >= 80U) {
                        g_displaySaveFlowState = 1;
                        DISP_OpenStoragePrompt(13);
                        return;
                    }
                    g_displayInputDelay = 2;
                    HLib_SetCurrentTaskMainCallback(DISP_BeginNewGame);
                } else {
                    g_displaySaveFlowState = 1;
                    DISP_OpenStoragePrompt(4);
                }
            } else {
                g_displaySaveFlowState = 2;
                DISP_OpenStoragePrompt(21);
            }
        } else if (g_mainMenuSelection == 2 || g_mainMenuSelection == 1) {
            if (!((g_mainMenuSelection == 1 && DISP_HasGameSaves()) || (g_mainMenuSelection == 2 && DISP_HasSystemSave()))) {
                SOND_ExecuteAICACommand(0x800ab, 0, 0);
            } else {
                g_displayInputDelay = 2;
                HLib_SetCurrentTaskMainCallback(DISP_BeginLoadMenu);
            }
        } else if (g_mainMenuSelection == 3) {
            g_displayInputDelay = 2;
            HLib_SetCurrentTaskMainCallback(DISP_BeginOptionsMenu);
        }
    } else if (input & 0x200U) {
        SOND_ExecuteAICACommand(0x900ab, 0, 0);
        g_displayFadeOverrideActive = 0;
        g_isOnMainMenu = 1;
        g_displayPhase = 2;
        g_displayPhaseDelay = kDisplayPhaseDelays[2];
        g_displayTitleAngle = 0.0f;
        g_displayMenuState = 0;
        g_displayAlpha = 0;
        g_displayAlphaStep = 16;
        DISP_ConfigureMusic(0, 1);
        HLib_SetCurrentTaskMainCallback(DISP_WaitForTitleInput);
    }
}

void DISP_BeginNewGame(TaskData *unused) {
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    DISP_StartNewGame();
}

void DISP_BeginLoadMenu(TaskData *unused) {
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (g_framePresentationPermission >= 0 && g_framePresentationPermission != 2)
        return;
#endif
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    if (g_mainMenuSelection == 1) {
        g_is70ManBattleLoad = 0;
    } else {
        g_is70ManBattleLoad = 1;
    }
    g_loadMenuJapaneseMode = g_displayCapturedLanguageSettings[0] == 0;
    g_displayInputDelay = 4;
    HLib_SetCurrentTaskMainCallback(DISP_InitializeLoadMenu);
}

void DISP_BeginOptionsMenu(TaskData *unused) {
    if (--g_displayInputDelay > 0)
        return;
    g_displayInputDelay = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    if (g_framePresentationPermission >= 0 && g_framePresentationPermission != 2)
        return;
#endif
    SOND_ExecuteAICACommand(0x900ab, 0, 0);
    FreeAllTextureResources();
    DISP_LoadTitleSprites(1);
#if SHENMUE_DC_MODS
    displayModsLabel = ModsMenu_CreateText(MODS_ENTRY_LABEL, 64);
    displayModsHelp = ModsMenu_CreateText(MODS_ENTRY_HELP, 512);
#endif
    g_displayMenuState = 1;
    g_displayInputDelay = 4;
    g_displaySettingsDirty[0] = 1;
    SetSettingFlags();
    HLib_SetCurrentTaskMainCallback(DISP_UpdateOptionsMenu);
}

void DISP_DrawSplashSprite(int32_t phase, OriginalStrip strip) {
    int32_t texture;
    int32_t width;
    int32_t height;
    if (!g_framePresentationPermission)
        return;

    switch (phase) {
    case 3:
        texture = 9;
        width = 256;
        height = 128;
        break;
    case 7:
        texture = 10;
        width = 128;
        height = 128;
        break;
    case 5:
        texture = 8;
        height = 256;
        width = 256;
        break;
    case 4:
        width = 512;
        texture = 7;
        height = 128;
        break;
    case 8:
        texture = 11;
        height = 256;
        width = 256;
        break;
    }
    PlaceScreenQuad(&strip, 5, 320, 240, width, height);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_displayTaskData->textures[texture], -5.0f);
}

void DISP_DrawTitleSprites(OriginalStrip strip) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    register int16_t index;
    register float DISP_TITLE_STEP = 18.2044411f;
    register int32_t DISP_TITLE_BLINK_TICKS = 16;
#else
    int16_t index;
#define DISP_TITLE_STEP 18.2044411f
#define DISP_TITLE_BLINK_TICKS 16
#endif
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    for (index = 0; index < 7; ++index) {
        bool skip = false;
        float angle = 0.0f;
        if (index == 4) {
            skip = true;
            if (!g_displayFadeOverrideActive && (g_displayPhase == 2 || g_displayPhase == 0) && g_displayBlinkTicks >= DISP_TITLE_BLINK_TICKS)
                skip = false;
        } else if (index == 1) {
            skip = false;
#if SHEN_AUTO_TEST_ENABLED
            if (!TitleLatched())
#endif
                g_displayTitleAngle += DISP_TITLE_STEP;
            angle = g_displayTitleAngle;
        }
        if (!skip) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            UILayout_BuildQuad(&strip, 5, kDisplayTitleQuads[index].x, kDisplayTitleQuads[index].y, kDisplayTitleQuads[index].width,
                kDisplayTitleQuads[index].height, 1.0f, 1.0f, ((int32_t)(angle)));
            SetRenderFlags_UnmapAndDraw_0(&strip, g_displayTaskData->textures[index], ((float)(kDisplayTitleQuads[index].depth)));
#else
            const DisplayTitleQuad *const quad = &(kDisplayTitleQuads[index]);
            UILayout_BuildQuad(&strip, 5, quad->x, quad->y, quad->width, quad->height, 1.0f, 1.0f, ((int32_t)(angle)));
            SetRenderFlags_UnmapAndDraw_0(&strip, g_displayTaskData->textures[index], ((float)(quad->depth)));
#endif
        }
    }
#undef DISP_TITLE_STEP
#undef DISP_TITLE_BLINK_TICKS
#if SHEN_AUTO_TEST_ENABLED
    LatchTitleFrame(g_displayTaskData && !g_displayFadeOverrideActive && g_displayPhase == 2 && g_displayBlinkTicks == 16);
#endif
}

void DISP_DrawNoVmuPrompt(OriginalStrip strip) {
    if (!g_framePresentationPermission)
        return;
    if (g_displayNoVmuTexture < 0) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
        void *data;
        strcpy(displayNoVmuFile, "NOVM_");
        strcat(displayNoVmuFile, displayLanguageCodes[GetMenuLanguage()]);
        strcat(displayNoVmuFile, ".SPR");
        data = ReadFile("sprite", displayNoVmuFile, SHEN_NAME_VALUE(TASK_TITLE_TEMP));
#else
        void *const data = ReadFile("sprite", "NOVM.SPR", SHEN_NAME_VALUE(TASK_TITLE_TEMP));
#endif
        g_displayNoVmuTexture = LoadTEXN(data);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
    } else {
        UILayout_BuildQuad(&strip, 5, 320, 240, 512, 512, 1.0f, 1.0f, 0);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_displayNoVmuTexture, -3.0f);
    }
}

void DISP_Callback(TaskData *taskData) {
    DisplayTaskData *const display = ((DisplayTaskData *)(taskData));
    Vector2 *uv;
    display->strip.flags = 0;
    display->strip.corner0 = 0xffffffffU;
    display->strip.vertexCount = 0;
    uv = &((Vector2 *)(&display->strip.normalizedY1))[0];
    uv->y = 0.0f;
    uv->x = 0.0f;
    uv = &((Vector2 *)(&display->strip.normalizedY1))[1];
    uv->y = 1.0f;
    uv->x = 1.0f;
    *((uint32_t *)(&display->strip.normalizedY3)) = 0;
    display->strip.flags |= 0x400U;
    if (!g_displayFadeOverrideActive) {
        uint32_t clear;
        if (g_displayAlphaStep & 0x8000) {
            if (g_actNumber > 1 && !SOND_GetBankPlaybackState(2))
                DISP_ConfigureMusic(0, 0);
#if SHEN_AUTO_TEST_ENABLED
            if (!TitleLatched())
#endif
                --g_displayPhaseDelay;
            if (g_displayPhaseDelay < 0) {
                if (g_actNumber == 1) {
                    if (g_displayPhase == 2)
                        SOND_ExecuteAICACommand(0xaa0, 2, 10);
                    if (g_displayPhase == 5 || g_displayPhase == 8)
                        SOND_StopCdAudio();
                }
                ++g_displayPhase;
                if (g_displayPhase == 4)
                    DISP_ConfigureMusic(0, 1);
                if (g_displayPhase > g_displayLastPhase) {
                    if (g_actNumber > 1) {
                        g_displayPhase = 2;
                    } else {
                        DISP_ConfigureMusic(0, 1);
                        g_displayTitleAngle = 0.0f;
                        g_displayPhase = 1;
                    }
                }
                g_displayPhaseDelay = kDisplayPhaseDelays[g_displayPhase];
                g_displayAlpha = 0;
                g_displayAlphaStep = 16;
            }
        } else if (g_displayPhase == 2) {
            g_displayAlphaStep = -16;
        } else {
            if ((g_displayAlpha += 4) > 255) {
                g_displayAlpha = 255;
                g_displayAlphaStep = -16;
            }
        }
        if (g_displayPhase != 2)
            display->strip.corner0 = (((uint32_t)(g_displayAlpha)) << 24U) | 0x00ffffff;
        clear = g_displayPhase == 8 || g_displayPhase == 4 || g_displayPhase == 3 || g_displayPhase == 7 || g_displayPhase == 5 ? 0xffffffffU : 0xff000000U;
        njSetBackColor(clear, clear, clear);
        RandomFloat();
#if SHEN_AUTO_TEST_ENABLED
        if (!TitleLatched())
#endif
            g_displayBlinkTicks = (g_displayBlinkTicks + 1) & 31;
        switch (g_displayPhase) {
        case 0:
        case 1:
        case 2:
            DISP_DrawTitleSprites(display->strip);
            break;
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
            DISP_DrawSplashSprite(g_displayPhase, display->strip);
            break;
        case 9:
            DISP_DrawNoVmuPrompt(display->strip);
            break;
        }
        return;
    }
    g_displayAlpha += g_displayAlphaStep;
    if (g_displayAlpha > 255) {
        g_displayAlpha = 255;
        g_displayAlphaStep = -16;
    } else if (g_displayAlpha < 0) {
        g_displayAlpha = 0;
        g_displayAlphaStep = 16;
    }
    switch (g_displayMenuState) {
    case 0:
        DISP_DrawMainMenu();
        break;
    case 1:
    case 3:
        DISP_DrawOptionsMenu();
        break;
    case 2:
        DISP_DrawLoadMenu();
        break;
#if SHENMUE_DC_MODS
    case DISP_MODS_STATE:
        DISP_DrawMenuSprite(g_displayTaskData->textures[kDisplayMenuDecorationTextures[0]], &kDisplayMenuDecorationQuads[0], 0);
        ModsMenu_Draw();
        break;
#endif
    default:
        display->strip.corner0 = 0xff808080;
        DISP_DrawTitleSprites(display->strip);
        break;
    }
}

void DISP_DrawMenuSprite(int32_t texture, const DisplayTitleQuad *quad, uint8_t flags) {
    OriginalStrip strip;
    if (!g_framePresentationPermission || texture == -1)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    *((uint32_t *)(&(&strip)->normalizedY3)) = 0;
    if (flags & 0x10U)
        (&strip)->corner0 = (((uint32_t)(g_displayAlpha)) << 8U) | (((uint32_t)(g_displayAlpha)) << 16U) | ((uint32_t)(g_displayAlpha)) | 0x2f000000U;
    (&strip)->flags |= 0x400U;
    if (flags & 15U) {
        float scale;
        if (texture == g_displayTaskData->textures[86])
            scale = 1.3f;
        else
            scale = 1.3f;
        UILayout_BuildQuad(&strip, 5, quad->x, quad->y, quad->width, quad->height, scale, scale, 0);
    } else
        PlaceScreenQuad(&strip, 5, quad->x, quad->y, quad->width, quad->height);
    SetRenderFlags_UnmapAndDraw_0(&strip, texture, ((float)(quad->depth)));
}

void DISP_DrawMainMenu() {
    int32_t index;
    for (index = 0; index < 11; ++index) {
        DisplayTitleQuad quad;
        int32_t texture;
        quad.x = kDisplayMainMenuQuads[index].x;
        quad.y = kDisplayMainMenuQuads[index].y;
        quad.width = kDisplayMainMenuQuads[index].width;
        quad.height = kDisplayMainMenuQuads[index].height;
        quad.depth = kDisplayMainMenuQuads[index].depth;
        switch (index) {
        case 6:
        case 7:
        case 8:
        case 9:
            texture = g_displayTaskData->textures[g_mainMenuSelection == index - 6 ? 15 : 16];
            break;
        case 10: {
            const DisplayMenuCaption *entry;
            int32_t caption;
            if ((g_mainMenuSelection == 1 && !DISP_HasGameSaves()) || (g_mainMenuSelection == 2 && !DISP_HasSystemSave()))
                caption = 8;
            else
                caption = g_mainMenuSelection + (g_displayCapturedLanguageSettings[0] ? 0 : 4);
            entry = &(kDisplayMainMenuCaptions[caption]);
            texture = g_displayTaskData->textures[entry->texture];
            quad.width = entry->width;
            quad.height = entry->height;
            break;
        }
        default:
            texture = g_displayTaskData->textures[kDisplayMainMenuTextures[index]];
            break;
        }
        DISP_DrawMenuSprite(texture, &quad, 0);
        if (texture == g_displayTaskData->textures[15])
            DISP_DrawMenuSprite(texture, &quad, 0x10);
    }
    for (index = 0; index < 4; ++index) {
        DISP_DrawMenuSprite(g_displayTaskData->textures[kDisplayMenuDecorationTextures[index]], &kDisplayMenuDecorationQuads[index], index);
        if (index)
            DISP_DrawMenuSprite(g_displayTaskData->textures[kDisplayMenuDecorationTextures[index]], &kDisplayMenuDecorationQuads[index], index | 0x10);
    }
}

int32_t DISP_IsOptionChoiceSelected(int32_t choice) {
    if (g_displayMenuState == 1) {
        if (choice == 0 && !g_displayCapturedLanguageSettings[0])
            return 1;
        if (choice == 1 && g_displayCapturedLanguageSettings[0])
            return 1;
    } else if (g_displayMenuState == 3) {
        if ((choice & 1) && g_displayCapturedGameplaySettings[choice / 2])
            return 1;
        if (!(choice & 1) && !g_displayCapturedGameplaySettings[choice / 2])
            return 1;
    }
    return 0;
}

#if (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)) && !SHENMUE_DC_HOST
#define DISPLAY_JAPANESE_LAYOUT 1
#else
#define DISPLAY_JAPANESE_LAYOUT 0
#endif
static const int8_t kDisplayLanguagePreviewTextures[3];
static const int16_t kDisplayLanguagePreviewQuads[3][4];

#if SHENMUE_DC_HOST
#define DISPLAY_MENU_TEXTURES (g_displayTaskData->textures)
#else
#define DISPLAY_MENU_TEXTURES ((const int32_t *)g_displayTaskData)
#endif

void DISP_DrawOptionsMenu() {
    int32_t index;
    int32_t texture;
    int32_t selected;
    DisplayTitleQuad quad;
    for (index = 0; index < 31; ++index) {
        quad.x = kDisplayOptionsQuads[index].x;
        quad.y = kDisplayOptionsQuads[index].y;
        quad.width = kDisplayOptionsQuads[index].width;
        quad.height = kDisplayOptionsQuads[index].height;
        quad.depth = kDisplayOptionsQuads[index].depth;
#if !DISPLAY_JAPANESE_LAYOUT
        if (g_displayMenuState == 1) {
            switch (index) {
            case 4:
            case 5:
            case 6:
                quad.y = ((int16_t)((index - 4) * 100 + 118));
                break;
            case 8:
            case 9:
            case 10:
                quad.y = ((int16_t)((index - 8) * 100 + 117));
                break;
            }
        }
#endif
        switch (index) {
        case 3:
        case 4:
        case 5:
        case 6:
            if (g_displayMenuState == 1)
                selected = g_displayOptionsSelection;
            else if (g_displayMenuState == 3)
                selected = g_displayGameplaySelection;
            if (index == 6 && !DISP_70_MAN_DRAWN())
                texture = -1;
#if !DISPLAY_JAPANESE_LAYOUT
            else if (g_displayMenuState == 1 && index == 3)
                texture = -1;
#endif
            else
                texture = DISPLAY_MENU_TEXTURES[selected == index - 3 ? 5 : 6];
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            if (index == 10 && !DISP_70_MAN_DRAWN()) {
                texture = -1;
            } else if (g_displayMenuState == 1) {
#if !DISPLAY_JAPANESE_LAYOUT
                if (index == 7) {
                    texture = -1;
                    break;
                }
#endif
                if (g_displayCapturedLanguageSettings[0])
                    selected = (index - 7) * 2;
                else
                    selected = (index - 7) * 2 + 1;
                texture = DISPLAY_MENU_TEXTURES[kDisplayOptionsEntryTextures[selected]];
            } else if (g_displayMenuState == 3) {
                selected = index - 7;
                quad.width = 128;
                quad.height = selected ? 64 : 32;
                if (selected == 2 && !g_displayCapturedLanguageSettings[0])
                    selected = 4;
                texture = DISPLAY_MENU_TEXTURES[kDisplayGameplayEntryTextures[selected]];
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            if ((index >= 17 && !g_displayBookkeeping->progress) || (!DISPLAY_JAPANESE_LAYOUT && g_displayMenuState == 1 && (index == 11 || index == 12)))
                texture = -1;
            else
                texture = DISPLAY_MENU_TEXTURES[kDisplayToggleTextures[DISP_IsOptionChoiceSelected(index - 11)]];
            if (g_displayMenuState == 1 && index == 12)
                index = 18;
            break;
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            if ((index >= 25 && !g_displayBookkeeping->progress) || (!DISPLAY_JAPANESE_LAYOUT && g_displayMenuState == 1 && (index == 19 || index == 20))) {
                texture = -1;
            } else {
                texture = DISPLAY_MENU_TEXTURES[kDisplayToggleTextures[DISP_IsOptionChoiceSelected(index - 19) + ((index & 1) ? 2 : 4)]];
            }
            if (g_displayMenuState == 1 && index == 20)
                index = 26;
            else if (g_displayMenuState == 3 && index == 26)
                index = 29;
            break;
        case 27:
#if !DISPLAY_JAPANESE_LAYOUT
            quad.y = 116;
#endif
            texture = DISPLAY_MENU_TEXTURES[8];
            break;
        case 28:
        case 29:
            if (!g_displayCapturedLanguageSettings[0] || ((index & 1) && g_displayCapturedLanguageSettings[1] == 3) ||
                (!(index & 1) && !g_displayCapturedLanguageSettings[1]))
                texture = -1;
            else
                texture = DISPLAY_MENU_TEXTURES[(index & 1) ? 16 : 15];
#if !DISPLAY_JAPANESE_LAYOUT
            quad.y = 117;
#endif
            break;
        case 30:
#if SHENMUE_DC_MODS
            if (g_displayMenuState == 1 && g_displayOptionsSelection == DISP_MODS_SELECTION) {
                quad.width = 512;
                quad.height = 32;
                texture = displayModsHelp;
            } else
#endif
            if (g_displayMenuState == 1) {
                selected = g_displayOptionsSelection * 4;
                if (!g_displayCapturedLanguageSettings[0] && g_displayOptionsSelection != 3)
                    selected += 2;
                quad.width = g_displayCapturedLanguageSettings[0] && g_displayOptionsSelection == 2 ? 256 : 512;
                quad.height = kDisplayOptionsDescriptions[selected + 1];
                if (g_displayCapturedLanguageSettings[0] && g_displayOptionsSelection == 1) {
                    texture = DISPLAY_MENU_TEXTURES[kDisplayDialogueDescriptionTextures[g_displayCapturedLanguageSettings[1]]];
                    if (g_displayCapturedLanguageSettings[1] == 1)
                        quad.height = 64;
                } else {
                    texture = DISPLAY_MENU_TEXTURES[kDisplayOptionsDescriptions[selected]];
                }
            } else if (g_displayMenuState == 3) {
                const DisplayMenuCaption *description = kDisplayGameplayDescriptions;
                selected = g_displayGameplaySelection * 2;
                if (g_displayGameplaySelection == 3 && g_displayCapturedGameplaySettings[3])
                    selected += 2;
                description += selected;
                if (!g_displayCapturedLanguageSettings[0])
                    ++description;
                quad.width = description->width;
                quad.height = description->height;
                texture = DISPLAY_MENU_TEXTURES[description->texture];
            }
            break;
        default:
            selected = index;
            if (g_displayMenuState == 3 && index == 1) {
#if DISPLAY_JAPANESE_LAYOUT
                if (g_displayCapturedLanguageSettings[0]) {
                    selected = 3;
                    quad.width = 64;
                    quad.height = 64;
                } else {
                    selected = 4;
                }
#else
                selected = 3;
                quad.width = 128;
                quad.height = 32;
#endif
            }
            texture = DISPLAY_MENU_TEXTURES[kDisplayOptionsBaseTextures[selected]];
            break;
        }
        DISP_DrawMenuSprite(texture, &quad, 0);
        if (texture == DISPLAY_MENU_TEXTURES[5])
            DISP_DrawMenuSprite(texture, &quad, 0x10);
    }
    if (g_displayMenuState == 1) {
#if DISPLAY_JAPANESE_LAYOUT
        for (index = 0; index < 3; ++index) {
            int32_t textureIndex;
            quad.x = kDisplayLanguagePreviewQuads[index][0];
            quad.y = kDisplayLanguagePreviewQuads[index][1];
            quad.width = kDisplayLanguagePreviewQuads[index][2];
            quad.height = kDisplayLanguagePreviewQuads[index][3];
            quad.depth = -2;
            textureIndex = kDisplayLanguagePreviewTextures[index];
            if (index == 2 && g_displayCapturedLanguageSettings[0])
                textureIndex = kDisplayDialoguePreviewTextures[g_displayCapturedLanguageSettings[1]];
            DISP_DrawMenuSprite(DISPLAY_MENU_TEXTURES[textureIndex], &quad, 0);
        }
#else
        int32_t textureIndex;
        quad.x = kDisplayLanguagePreviewQuads[2][0];
        quad.y = kDisplayLanguagePreviewQuads[2][1];
        quad.width = kDisplayLanguagePreviewQuads[2][2];
        quad.height = kDisplayLanguagePreviewQuads[2][3];
        quad.depth = -2;
        textureIndex = kDisplayLanguagePreviewTextures[2];
        if (g_displayCapturedLanguageSettings[0]) {
            textureIndex = kDisplayDialoguePreviewTextures[g_displayCapturedLanguageSettings[1]];
            quad.y = 117;
        }
        DISP_DrawMenuSprite(DISPLAY_MENU_TEXTURES[textureIndex], &quad, 0);
#endif
#if SHENMUE_DC_MODS
        DISP_DrawModsEntry();
#endif
    } else if (g_displayMenuState == 3) {
        for (index = 0; index < 8; ++index) {
            int32_t textureIndex;
            quad.x = kDisplayGameplayPreviewQuads[index][0];
            quad.y = kDisplayGameplayPreviewQuads[index][1];
            quad.width = ((int16_t)(index == 2 || index == 3 ? 64 : 128));
            quad.height = kDisplayGameplayPreviewQuads[index][2];
            quad.depth = -2;
            textureIndex = kDisplayGameplayPreviewTextures[index];
            if (!g_displayCapturedLanguageSettings[0]) {
                if (index == 4)
                    textureIndex = kDisplayGameplayPreviewTextures[8];
                else if (index == 5)
                    textureIndex = kDisplayGameplayPreviewTextures[9];
                else if (index == 7)
                    textureIndex = kDisplayGameplayPreviewTextures[10];
            }
            if (index >= 6 && !g_displayBookkeeping->progress)
                continue;
            DISP_DrawMenuSprite(DISPLAY_MENU_TEXTURES[textureIndex], &quad, 0);
        }
    }
    for (index = 0; index < 4; ++index) {
        const int32_t texture = DISPLAY_MENU_TEXTURES[kDisplayMenuDecorationTextures[index]];
        DISP_DrawMenuSprite(texture, &kDisplayMenuDecorationQuads[index], ((uint8_t)(index)));
        if (index)
            DISP_DrawMenuSprite(texture, &kDisplayMenuDecorationQuads[index], ((uint8_t)(index | 0x10)));
    }
}

void DISP_DrawLoadMenu() {
    int32_t index;
    DisplayTitleQuad quad;
    if (!g_is70ManBattleLoad) {
        for (index = 0; index < 16; ++index) {
            int32_t texture = -1;
            if (g_displayLoadTextures[index] != -1) {
                texture = DISPLAY_MENU_TEXTURES[g_displayLoadTextures[index]];
            }
            DISP_DrawMenuSprite(texture, &kDisplayLoadQuads[index], 0);
            if (texture == DISPLAY_MENU_TEXTURES[5])
                DISP_DrawMenuSprite(texture, &kDisplayLoadQuads[index], 0x10);
        }
    } else {
        for (index = 0; index < 3; ++index) {
            int32_t texture;
            texture = DISPLAY_MENU_TEXTURES[g_displayBattleLoadTextures[index]];
            DISP_DrawMenuSprite(texture, &kDisplayBattleLoadQuads[index], 0);
        }
    }
    for (index = 0; index < 90; ++index) {
        int32_t texture = -1;
        if (g_displayLoadGlyphs[index] != -1) {
            texture = DISPLAY_MENU_TEXTURES[g_displayLoadGlyphs[index]];
        }
#if DISPLAY_JAPANESE_LAYOUT
        if (texture == DISPLAY_MENU_TEXTURES[86]) {
            quad.width = 8;
            quad.height = 16;
        } else {
            quad.width = 16;
            quad.height = 32;
        }
#endif
        if (!g_is70ManBattleLoad) {
            quad.x = kDisplayLoadGlyphX[index % 15];
            quad.y = kDisplayLoadGlyphY[index / 15];
        } else {
            quad.x = kDisplayLoadGlyphX[index % 15] - 138;
            quad.y = index / 15 ? 332 : 307;
        }
#if !DISPLAY_JAPANESE_LAYOUT
        if (texture == DISPLAY_MENU_TEXTURES[86]) {
            quad.width = 8;
            quad.height = 16;
        } else if (texture == DISPLAY_MENU_TEXTURES[105]) {
            quad.width = 8;
            quad.height = 8;
            quad.y += 8;
        } else if (texture == DISPLAY_MENU_TEXTURES[106]) {
            quad.width = 8;
            quad.height = 16;
            quad.y += 12;
        } else if (texture == DISPLAY_MENU_TEXTURES[107] || texture == DISPLAY_MENU_TEXTURES[108] || texture == DISPLAY_MENU_TEXTURES[109] ||
                   texture == DISPLAY_MENU_TEXTURES[110] || texture == DISPLAY_MENU_TEXTURES[111] || texture == DISPLAY_MENU_TEXTURES[112] ||
                   texture == DISPLAY_MENU_TEXTURES[113] || texture == DISPLAY_MENU_TEXTURES[114] || texture == DISPLAY_MENU_TEXTURES[115] ||
                   texture == DISPLAY_MENU_TEXTURES[116] || texture == DISPLAY_MENU_TEXTURES[117] || texture == DISPLAY_MENU_TEXTURES[118]) {
            quad.width = 32;
            quad.height = 32;
        } else {
            quad.width = 16;
            quad.height = 32;
        }
#endif
        quad.depth = -4;
        DISP_DrawMenuSprite(texture, &quad, 0);
    }
    if (g_displayLoadConfirmationActive || g_is70ManBattleLoad == 1) {
        for (index = 0; index < 2; ++index) {
            int32_t texture = -1;
            if (g_displayLoadChoiceTextures[index] != -1) {
                texture = DISPLAY_MENU_TEXTURES[g_displayLoadChoiceTextures[index]];
            }
            DISP_DrawMenuSprite(texture, &kDisplayLoadChoiceQuads[index], 0);
        }
    }
    for (index = 0; index < 9; ++index) {
        int32_t texture = -1;
        if (g_displayLoadSlotIcons[index] != -1) {
            texture = DISPLAY_MENU_TEXTURES[g_displayLoadSlotIcons[index]];
        }
        if (!g_is70ManBattleLoad)
            DISP_DrawMenuSprite(texture, &kDisplayLoadSlotIconQuads[index], 0);
        else if (index == 3 || index == 6)
            DISP_DrawMenuSprite(texture, &kDisplayBattleSlotIconQuads[index / 3 - 1], 0);
        else if (!index)
            DISP_DrawMenuSprite(texture, &kDisplayBattleSlotIconQuads[2], 0);
    }
    for (index = 0; index < 3; ++index) {
        int32_t texture = -1;
        if (g_displayLoadSaveStateTextures[index] != -1) {
            texture = DISPLAY_MENU_TEXTURES[g_displayLoadSaveStateTextures[index]];
        }
        DISP_DrawMenuSprite(texture, !g_is70ManBattleLoad ? &g_displayLoadSaveStateQuads[index] : &kDisplayBattleSaveStateQuad, 0);
    }
    for (index = 0; index < 4; ++index) {
        if (g_displayLoadDecorationTextures[index] != -1) {
            DISP_DrawMenuSprite(g_displayTaskData->textures[g_displayLoadDecorationTextures[index]], &kDisplayMenuDecorationQuads[index], index);
            if (index)
                DISP_DrawMenuSprite(g_displayTaskData->textures[g_displayLoadDecorationTextures[index]], &kDisplayMenuDecorationQuads[index], index | 0x10);
        }
    }
}

#undef DISPLAY_MENU_TEXTURES

void DISP_WaitForTitleInput(TaskData *taskData) {
#if SHEN_AUTO_TEST_ENABLED
    if (!NewGameScene())
        return;
#endif
    if (g_displayPhase == 6 && g_actNumber == 1) {
        const ModuleTaskData *const module = ((const ModuleTaskData *)(taskData));
        DisplayModuleWork *const work = ((DisplayModuleWork *)(module->data));
        SetFilmFade(work->film, 1, 30);
        HLib_SetCurrentTaskMainCallback(SetIntroScene);
        HLib_DelayCurrentTask(30);
    }
    if ((g_inputState.slots[0].pressedPriority & 0x800U) != 0) {
        SetSettingFlags();
        if (g_displayPhase == 2) {
            g_displayPhase = -1;
            SOND_ExecuteAICACommand(0x900ab, 0, 0);
            DISP_ResetMainMenu();
            g_displayFadeOverrideActive = 1;
            g_displayMenuState = 0;
            g_isOnMainMenu = 0;
            SOND_ExecuteAICACommand(0x1200a0, 2, 0);
            DISP_ConfigureMusic(1, 1);
            HLib_SetCurrentTaskMainCallback(SetIntroSceneInfo);
        }
    }
}

void DISP_OnBookkeepingCacheRefreshed(const SHEN_BYTE *cache) {
    g_displayBookkeeping = ((const BookkeepingDisplayPrefix *)(cache));
}

void DISP_Module(TaskData *taskData) {
    const ModuleTaskData *const module = ((const ModuleTaskData *)(taskData));
    DisplayModuleWork *work;
    g_isOnMainMenu = 1;
    FreeAllTextureResources();
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
    displayVideoFlags = 0;
#endif
    SOND_ExecuteAICACommand(0x100a0, 0, 0);
    g_displayTaskData = ((DisplayTaskData *)(HLib_GetTaskDataForTask(HLib_EnqueueTaskWithParameter(DISP_Callback, 8, 0, sizeof(DisplayTaskData)))));
    work = ((DisplayModuleWork *)(module->data));
    work->attractDelay = 300;
    work->film = FILM_Init(15);
    InternalInit();
    g_displayFadeOverrideActive = 0;
    g_displayInputDelay = 0;
    DISP_LoadTitleSprites(0);
    g_displayTitleAngle = 0.0f;
    g_displayMenuState = 0;
    g_displayAlpha = 0;
    g_displayAlphaStep = 16;
    bupHotPlugTaskStart();
    HPLG_RegisterBookkeepingListener(DISP_OnBookkeepingCacheRefreshed);
    if (g_actNumber != 1) {
        g_displayPhase = 1;
        g_displayLastPhase = 2;
    } else {
        if (module->previousModule == ENUM_VALUE(SystemModule, Audio)) {
            g_displayPhase = 1;
        } else if (module->previousModule == ENUM_VALUE(SystemModule, SetToDisplay)) {
            g_displayPhase = g_displayBookkeeping->storageConnected ? 1 : 9;
        } else if (g_entryPoint == 49) {
            g_displayPhase = 1;
        } else if (g_displayPhase == 6) {
            ++g_displayPhase;
        } else {
            g_displayPhase = 1;
        }
        g_displayLastPhase = 8;
    }
    g_displayPhaseDelay = kDisplayPhaseDelays[g_displayPhase];
    krepEnqueue(0);
    HLib_SetCurrentTaskMainCallback(DISP_WaitForTitleInput);
    njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
    SAVE_Init(1);
    DISP_ConfigureMusic(0, 1);
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_EU))
const uint32_t kDisplayMusicCommands[2] = {0x3fa8, 0x3fa8};
const int32_t kDisplayMusicVolumes[2] = {117, 117};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kDisplayPhaseDelays[10] = {150, 60, 240, 60, 90, 60, 60, 60, 60, 150};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayTitleQuads[7] = {{320, 240, 1024, 512, -5}, {320, 240, 512, 512, -4}, {320, 233, 512, 256, -3},
    {310, 497, 512, 64, -3}, {320, 380, 512, 32, -3}, {302, 430, 256, 32, -3}, {424, 433, 64, 64, -3}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayMainMenuQuads[11] = {{320, 50, 512, 64, -4}, {323, 411, 512, 128, -4}, {310, 136, 256, 32, -3},
    {194, 224, 256, 32, -3}, {441, 224, 128, 32, -3}, {320, 308, 128, 32, -3}, {325, 141, 128, 128, -4}, {200, 228, 128, 128, -4}, {450, 228, 128, 128, -4},
    {325, 311, 128, 128, -4}, {319, 410, 256, 32, -3}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayMainMenuTextures[6] = {13, 14, 20, 22, 21, 23};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayMenuCaption kDisplayMainMenuCaptions[9] = {
    {24, 512, 32}, {26, 512, 64}, {25, 512, 64}, {27, 512, 32}, {28, 512, 32}, {29, 512, 32}, {31, 256, 64}, {30, 512, 32}, {32, 512, 32}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayMenuDecorationQuads[4] = {
    {320, 240, 1024, 512, -5}, {536, 429, 32, 32, -2}, {574, 429, 32, 32, -2}, {612, 429, 32, 32, -2}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayMenuDecorationTextures[4] = {12, 17, 18, 19};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayOptionsBaseTextures[5] = {1, 2, 4, 45, 46};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayOptionsEntryTextures[8] = {17, 21, 18, 22, 19, 23, 20, 20};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayGameplayEntryTextures[5] = {41, 42, 43, 44, 97};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayDialogueDescriptionTextures[4] = {32, 33, 34, 35};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayOptionsDescriptions[14] = {31, 64, 38, 64, 32, 32, 39, 64, 36, 64, 40, 32, 37, 64};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayMenuCaption kDisplayGameplayDescriptions[10] = {
    {58, 512, 32}, {63, 256, 64}, {59, 512, 64}, {64, 512, 64}, {60, 512, 32}, {65, 512, 64}, {61, 512, 64}, {66, 256, 32}, {62, 512, 64}, {67, 512, 64}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayToggleTextures[6] = {12, 8, 15, 13, 16, 14};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayOptionsQuads[31] = {{84, 118, 128, 128, -4}, {79, 114, 128, 32, -3}, {323, 411, 512, 128, -4},
    {222, 94, 256, 128, -4}, {222, 174, 256, 128, -4}, {222, 254, 256, 128, -4}, {222, 334, 256, 128, -4}, {222, 95, 128, 32, -3}, {222, 173, 128, 32, -3},
    {222, 253, 128, 32, -3}, {222, 337, 256, 64, -3}, {368, 93, 128, 64, -3}, {543, 93, 128, 64, -3}, {368, 173, 128, 64, -3}, {543, 173, 128, 64, -3},
    {368, 252, 128, 96, -3}, {543, 252, 128, 96, -3},
#if DISPLAY_JAPANESE_LAYOUT
    {368, 333, 128, 64, -3}, {543, 333, 128, 64, -3},
#else
    {368, 333, 128, 96, -3}, {543, 333, 128, 96, -3},
#endif
    {440, 93, 32, 32, -4}, {470, 93, 32, 32, -4},
    {440, 173, 32, 32, -4}, {470, 173, 32, 32, -4}, {440, 253, 32, 32, -4}, {470, 253, 32, 32, -4}, {440, 333, 32, 32, -4}, {470, 333, 32, 32, -4},
    {455, 172, 256, 128, -3}, {326, 173, 32, 32, -3}, {584, 173, 32, 32, -3}, {332, 410, 512, 64, -4}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
static const int8_t kDisplayLanguagePreviewTextures[3] = {49, 50, 30};
const int8_t kDisplayDialoguePreviewTextures[4] = {26, 27, 28, 29};
static const int16_t kDisplayLanguagePreviewQuads[3][4] = {{365, 92, 64, 32}, {543, 92, 64, 32}, {453, 173, 256, 128}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kDisplayGameplayPreviewTextures[11] = {47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kDisplayGameplayPreviewQuads[8][3] = {
    {366, 93, 32}, {545, 93, 32}, {365, 172, 32}, {543, 172, 32}, {369, 250, 64}, {543, 250, 64}, {366, 332, 64}, {545, 332, 64}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayLoadQuads[16] = {{84, 118, 128, 128, -4}, {79, 114, 128, 32, -4}, {323, 411, 512, 128, -3},
    {222, 94, 256, 128, -4}, {222, 205, 256, 128, -4}, {222, 315, 256, 128, -4}, {458, 93, 512, 128, -4}, {458, 203, 512, 128, -4}, {458, 313, 512, 128, -4},
    {221, 93, 128, 32, -4}, {221, 203, 128, 32, -4}, {221, 313, 128, 32, -4}, {320, 409, 512, 32, -2}, {324, 407, 512, 32, -2}, {324, 410, 512, 32, -2},
    {332, 410, 512, 64, -2}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayLoadChoiceQuads[2] = {{253, 215, 128, 64, -2}, {388, 215, 128, 64, -2}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayBattleLoadQuads[3] = {{320, 309, 512, 128, -4}, {323, 411, 512, 128, -4}, {319, 410, 512, 64, -4}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayLoadSlotIconQuads[9] = {{458, 93, 256, 32, -4}, {458, 203, 256, 32, -4}, {458, 313, 256, 32, -4},
    {363, 91, 128, 128, -4}, {363, 201, 128, 128, -4}, {363, 311, 128, 128, -4}, {396, 67, 16, 32, -4}, {396, 177, 16, 32, -4}, {396, 287, 16, 32, -4}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayBattleSlotIconQuads[3] = {{225, 307, 128, 128, -4}, {258, 283, 16, 32, -4}, {320, 309, 256, 32, -4}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kDisplayLoadGlyphX[15] = {507, 518, 529, 540, 494, 437, 448, 458, 472, 483, 561, 572, 582, 592, 603};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int16_t kDisplayLoadGlyphY[6] = {92, 117, 202, 227, 312, 337};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const DisplayTitleQuad kDisplayBattleSaveStateQuad = {420, 282, 128, 32, -3};
#endif
