#include "auto_test.hpp"
#include "s2/title_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/sdk.hpp"
#include "s2/debug_screen_dc.hpp"
#include "s2/input_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/load_title_dc.hpp"
#include "s2/save_screen_state_dc.hpp"
#include "s2/title_sprite_dc.hpp"
#include "s2/title_save_dc.hpp"
#if SHENMUE_S2_GCC295 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "s2/backup_hotplug_dc.hpp"
#endif
#include "s2/scene_state_dc.hpp"
#include "s2/sound_dc.hpp"
#include "s2/title_warning.hpp"
#include "s2/door_control_dc.hpp"
#include "s2/legacy_sprite_slot.hpp"
#include "s2/texture_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include <cstring>
#include "s2/area_names.hpp"
#include "s2/calendar_dc.hpp"
#include "s2/player_config_dc.hpp"
#include "s2/startup_assets_dc.hpp"
#include "s2/system_modules_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/scene_data.hpp"
#include <cstdio>
#include <cmath>
#include "s2/prop_dc.hpp"
#include "s2/model_render_dc.hpp"
#include "s2/player_model_dc.hpp"
#include "s2/qron_dc.hpp"
#include "s2/search_dc.hpp"
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/date_time.hpp"
#include "s2/camera_dc.hpp"
#include "s2/camera_state_query_dc.hpp"
#include "s2/character_control_dc.hpp"
#include "s2/character_state_flags_dc.hpp"
#include "s2/character_placement_dc.hpp"
#include "s2/motion_ground_dc.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/magic_room_dc.hpp"
#include "s2/scenario_control_dc.hpp"
#include "s2/map_event_task_dc.hpp"
#include "s2/event_character_control_dc.hpp"
#include "s2/map_info.hpp"
#include "s2/door_state_dc.hpp"
#include "s2/field_event_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/math.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "platform/dc/matrix.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/player_control_state_dc.hpp"
#include "s2/scenario_flags_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/scenario_character_query_dc.hpp"
#include "s2/story_state.hpp"
#include "s2/sound_program.hpp"
#endif
#include "s2/flag_startup_dc.hpp"
#include "s2/lighting.hpp"
#include "s2/load_title.hpp"
#include "s2/map_event_transition_dc.hpp"
#include "s2/map_models_dc.hpp"
#include "s2/map_render_profile.hpp"
#include "s2/map_visibility_dc.hpp"
#include "s2/pak_dc.hpp"
#include "s2/screen_film.hpp"
#include "s2/weather.hpp"
#include "s2/weather_instruction_dc.hpp"
#include "s2/npc_area_route.hpp"
#define SHENMUE_NPC_NULL 0
#include "s2/directory_cache.hpp"
#include <sg_gd.h>
#include <string.h>
#define SHENMUE_LOADER_NULL 0
#define SHENMUE_LOADER_ALIGN __attribute__((aligned(32)))
#define SHENMUE_LOADER_INIT =
#define SHENMUE_LOADER_MEMCPY ::memcpy
#define SHENMUE_LOADER_STRCPY ::strcpy
#define SHENMUE_LOADER_STRCMP ::strcmp
#define SHENMUE_LOADER_STRSTR ::strstr
#define SHENMUE_LOADER_STRLEN ::strlen
#define SHENMUE_LOADER_STRNCPY ::strncpy
#define SHENMUE_LOADER_FILE_COUNT (sizeof(g_files) / sizeof(g_files[0]))
#define SHENMUE_LOADER_CONST_BYTES(value) static_cast<const std::byte *>(static_cast<const void *>(value))
#include <zlib.h>
#include "s2/event_overlay.hpp"
#include "enhancements/misc_mods_dc.h"

namespace shenmue {
namespace s2 {

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const std::int16_t titleSequenceDurations[13] = {150, 60, 240, 60, 60, 60, 60, 60, 60, 90, 90, 90, 90};
const HLib::TaskCallback titleDisplayCallbacks[13] = {SetPressStart, TitleDisplayNullsub, SetPressStart, DrawTitleAm2Logo, DrawTitleSegaLogo,
    DrawTitleDisc, TitleDisplayNullsub, DrawTitleYsMark, DrawTitleAdditionalLogo, DrawTitleWarning41, DrawTitleWarning40, DrawTitleWarning1,
    DrawTitleWarning43};
#else
void SOND_PlayCdAudio(std::uint32_t command, std::int32_t repeatCount);
void SOND_StopCdAudio();
void ControlTitleLogo(void *data);

const TitleSequenceEntry titleSequence[12] = {
#if defined(SHENMUE_TARGET_S2_DC_US)
    {150, {CheckTitleDebugInput, SetPressStart}},
#else
    {240, {AcceptTitlePressStart, SetPressStart}},
#endif
    {60, {TitleControlNullsub, DrawTitleAm2Logo}},
    {150, {ControlTitleLogo, DrawTitleYsMark}},
    {90, {ControlTitleLogo, DrawTitleDisc}},
    {60, {LoadTitleIntroArea, TitleDisplayNullsub}},
    {240, {AcceptTitlePressStart, SetPressStart}},
    {60, {LoadTitleAttractArea, TitleDisplayNullsub}},
    {90, {ControlTitleLogo, DrawTitleSegaLogo}},
    {60, {ControlTitleLogo, DrawTitleAdditionalLogo}},
    {90, {SkipTitleWarning, DrawTitleWarning41}},
    {90, {SkipTitleWarning, DrawTitleWarning40}},
    {90, {SkipTitleWarning, DrawTitleWarning1}},
};
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t GetGameLanguage();
#endif

void DrawTitleSaveSelection(void *);
void InitializeTitleNewGameSelection(void *);
void InitializeTitleLoadSelection(void *);
std::int32_t InitializeTitleDebugGame();
void ControlTitleDebugSceneSelector();
void ControlTitleDebugTimeAttack();
std::int32_t InitializeTitleDebugModule();
void SelectTitleSceneGroup(const TitleSceneGroup *groups);
void SelectTitleArea(const TitleSceneEntry *scenes);
void SetTitleDebugStartTime(shen_name area);
void ControlTitleNewGameConfirmation(void *);
void ControlTitleMissingContinue(void *data);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void PrepareTitleLoadSelection();
void PrepareTitleNewGameSelection();
void PrepareTitleDiscLoadSelection();
void InitializeTitleDiscLoadSelection(void *);
void ControlTitleNewGameDiscPrompt(void *data);
void ControlTitleDiscLoadPrompt(void *data);
void ControlTitleMovieDiscPrompt(void *data);
void RequestTitleMovieDisc(void *);
void StartTitleMovie(void *);
void DrawTitleMovieBackdrop(void *);
void ChangeToMovieTask(std::int32_t movie);
void SetTitleLogoLeaving();
#endif
void ControlTitleOptions(void *data);
void TitleMenuControl(void *data);
void DrawTitleMenu(void *);
void ApplyTitleMenuOptions(std::int32_t unused);
void DrawScaledTitleSprite(const TitleTextureRectangle *rectangle, const Vector3 &position, std::int32_t texture, float scale);
void DrawTitleInfoBar(std::int32_t line, std::int32_t secondaryLine);
void DrawTitleBackgroundAndButtons(std::uint32_t flags);
void DrawTitleOptions(void *);
void DrawTitleMissingContinue(void *data);
void DrawTitleNewGameConfirmation(void *);
void SetTitleWarningLogo(std::int32_t logo, const void *parameters);

void SetTitleSceneInfo(const TitleSceneEntry &scene);
void SetTitleLogoPresent();
void SetTitleSceneInfo(const TitleSceneEntry &scene);
void FreeTempSprites(std::int32_t index);
std::int32_t AllocateTempSprites(std::int32_t index);
bool BindTempSprite(std::int32_t index, std::int32_t texture, std::int32_t slot, const std::uint16_t *rectangles);
void InitializeTitlePacket(LegacySpritePacket &packet);

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t InitializeNewGameFromSaveSlot();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t LoadGameFromSaveSlot(std::int32_t slot, std::int32_t restorePlacement);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_S2_GCC295
#define TITLE_DEBUG_NAME __attribute__((section(".rodata.titleDebugNames"), aligned(4)))
#else
#define TITLE_DEBUG_NAME
#endif

#if defined(SHENMUE_TARGET_S2_DC_US)
static const char titleDebugNameAfterBurner[] TITLE_DEBUG_NAME = "AFTER BURNER ";
static const char titleDebugNameHangOn[] TITLE_DEBUG_NAME = "   HANGON    ";
static const char titleDebugNameSpaceHarrier[] TITLE_DEBUG_NAME = "  HARRIER    ";
static const char titleDebugNameOutRun[] TITLE_DEBUG_NAME = "   OUTRUN    ";
static const char titleDebugNameCredits[] TITLE_DEBUG_NAME = " STAFF ROLL  ";
#else
static const char titleDebugNameFreeBattle[] TITLE_DEBUG_NAME = " FREE BATTLE ";
static const char titleDebugNameCredits[] TITLE_DEBUG_NAME = " STAFF ROLL  ";
static const char titleDebugNameSpaceHarrier[] TITLE_DEBUG_NAME = "  HARRIER    ";
static const char titleDebugNameHangOn[] TITLE_DEBUG_NAME = "   HANGON    ";
static const char titleDebugNameAfterBurner[] TITLE_DEBUG_NAME = "AFTER BURNER ";
static const char titleDebugNameOutRun[] TITLE_DEBUG_NAME = "   OUTRUN    ";
static const char titleDebugNameOption[] TITLE_DEBUG_NAME = "   OPTION    ";
static const char titleDebugNameTest[] TITLE_DEBUG_NAME = "  COLOR BAR  ";
#endif
static const char titleDebugNameGame[] TITLE_DEBUG_NAME = "             ";
#undef TITLE_DEBUG_NAME

#if defined(SHENMUE_TARGET_S2_DC_US)
const TitleDebugModule titleDebugModules[6] = {
    {SHEN_FIELD(name) titleDebugNameGame, SHEN_FIELD(module) SystemModule_Game, SHEN_FIELD(control) ControlTitleDebugSceneSelector,
        SHEN_FIELD(initialize) InitializeTitleDebugGame},
    {SHEN_FIELD(name) titleDebugNameCredits, SHEN_FIELD(module) SystemModule_Credits, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameOutRun, SHEN_FIELD(module) SystemModule_OutRun, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameSpaceHarrier, SHEN_FIELD(module) SystemModule_SpaceHarrier, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameHangOn, SHEN_FIELD(module) SystemModule_HangOn, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameAfterBurner, SHEN_FIELD(module) SystemModule_AfterBurner, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
};
#else
const TitleDebugModule titleDebugModules[9] = {
    {SHEN_FIELD(name) titleDebugNameGame, SHEN_FIELD(module) SystemModule_Game, SHEN_FIELD(control) ControlTitleDebugSceneSelector,
        SHEN_FIELD(initialize) InitializeTitleDebugGame},
    {SHEN_FIELD(name) titleDebugNameTest, SHEN_FIELD(module) SystemModule_Test, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameOption, SHEN_FIELD(module) SystemModule_Option, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameOutRun, SHEN_FIELD(module) SystemModule_OutRun, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameAfterBurner, SHEN_FIELD(module) SystemModule_AfterBurner, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameHangOn, SHEN_FIELD(module) SystemModule_HangOn, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameSpaceHarrier, SHEN_FIELD(module) SystemModule_SpaceHarrier, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameCredits, SHEN_FIELD(module) SystemModule_Credits, SHEN_FIELD(control) 0, SHEN_FIELD(initialize) InitializeTitleDebugModule},
    {SHEN_FIELD(name) titleDebugNameFreeBattle, SHEN_FIELD(module) SystemModule_Game, SHEN_FIELD(control) ControlTitleDebugTimeAttack,
        SHEN_FIELD(initialize) InitializeTitleDebugGame},
};
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t g_titleMovieDiscRequested = 0;
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const TitleMenuDispatchEntry titleMenuDispatch[6] = {
    {SHEN_FIELD(control) TitleMenuControl, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(uiState) 1, SHEN_FIELD(sound) 0},
    {SHEN_FIELD(control) ControlTitleOptions, SHEN_FIELD(display) DrawTitleOptions, SHEN_FIELD(uiState) 3, SHEN_FIELD(sound) 0},
    {SHEN_FIELD(control) InitializeTitleLoadSelection, SHEN_FIELD(display) DrawTitleSaveSelection, SHEN_FIELD(uiState) 5, SHEN_FIELD(sound) 0},
    {SHEN_FIELD(control) InitializeTitleNewGameSelection, SHEN_FIELD(display) DrawTitleSaveSelection, SHEN_FIELD(uiState) 2, SHEN_FIELD(sound) 0},
    {SHEN_FIELD(control) ControlTitleNewGameConfirmation, SHEN_FIELD(display) DrawTitleNewGameConfirmation, SHEN_FIELD(uiState) - 1, SHEN_FIELD(sound) - 1},
    {SHEN_FIELD(control) ControlTitleMissingContinue, SHEN_FIELD(display) DrawTitleMissingContinue, SHEN_FIELD(uiState) - 1, SHEN_FIELD(sound) - 1},
};
#else
TitleMenuDispatchEntry titleMenuDispatch[11] = {
    {SHEN_FIELD(control) TitleMenuControl, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) ControlTitleOptions, SHEN_FIELD(display) DrawTitleOptions, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) InitializeTitleLoadSelection, SHEN_FIELD(display) DrawTitleSaveSelection, SHEN_FIELD(prepare) PrepareTitleLoadSelection},
    {SHEN_FIELD(control) InitializeTitleNewGameSelection, SHEN_FIELD(display) DrawTitleSaveSelection, SHEN_FIELD(prepare) PrepareTitleNewGameSelection},
    {SHEN_FIELD(control) ControlTitleDiscLoadPrompt, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) InitializeTitleDiscLoadSelection, SHEN_FIELD(display) DrawTitleSaveSelection, SHEN_FIELD(prepare) PrepareTitleDiscLoadSelection},
    {SHEN_FIELD(control) StartTitleMovie, SHEN_FIELD(display) DrawTitleMovieBackdrop, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) ControlTitleNewGameDiscPrompt, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) ControlTitleMovieDiscPrompt, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) ControlTitleMissingContinue, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
    {SHEN_FIELD(control) RequestTitleMovieDisc, SHEN_FIELD(display) DrawTitleMenu, SHEN_FIELD(prepare) 0},
};
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const TitleMenuRequest titleMenuRequests[5] = {{SHEN_FIELD(action) 2, SHEN_FIELD(callback) 3}, {SHEN_FIELD(action) 0, SHEN_FIELD(callback) 2},
    {SHEN_FIELD(action) - 1, SHEN_FIELD(callback) 1}, {SHEN_FIELD(action) - 1, SHEN_FIELD(callback) 4}, {SHEN_FIELD(action) - 1, SHEN_FIELD(callback) 5}};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const TitleMenuRequest *titlePendingMenuRequest = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t titleMenuAction = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t titleOptionsSelection = 0;
#endif


#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t titleTimeAttackAlpha = 0, titleTimeAttackAlphaStep = 8;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int8_t titleDebugSaveLoaded;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
LegacySpritePacket titleSpritePacket;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const TitleOptionChoiceStyle *titleOptionChoiceCursor = 0;
#endif

std::int32_t titleOptionValues[4];

#if SHENMUE_IS_DC && SHENMUE_IS_S2
HLib::Task *titleWarningTask = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static std::int16_t titleWarningLogos[44][2] = {{-1, -1}, {0, 5}, {1, 6}, {1, 7}, {3, 8}, {0, 9}, {0, 9}, {0, 10}, {1, 11}, {3, 12}, {1, 13}, {1, 14}, {1, 14},
    {1, 15}, {3, 16}, {3, -1}, {1, -1}, {0, -1}, {1, -1}, {0, -1}, {1, -1}, {1, -1}, {0, -1}, {3, -1}, {3, -1}, {1, -1}, {3, -1}, {3, -1}, {1, 17}, {1, 18},
    {3, 19}, {0, 20}, {0, 21}, {0, 22}, {0, 23}, {0, 24}, {0, 25}, {0, 26}, {3, 27}, {0, 28}, {0, 3}, {0, 4}, {0, 29}, {0, 30}};
#else
static std::int16_t titleWarningLogos[47][2] = {{-1, -1}, {0, 3}, {1, 4}, {1, 5}, {3, 6}, {0, 7}, {0, 7}, {0, 8}, {1, 9}, {3, 10}, {1, 11}, {1, 12}, {1, 12}, {1, 13},
    {3, 14}, {3, -1}, {1, -1}, {0, -1}, {1, -1}, {0, -1}, {1, -1}, {1, -1}, {0, -1}, {3, -1}, {3, -1}, {1, -1}, {3, -1}, {3, -1}, {1, 15}, {1, 16}, {3, 17}, {0, 18},
    {0, 19}, {3, 20}, {0, 21}, {0, 22}, {0, 23}, {0, 24}, {3, 25}, {0, 26}, {0, 1}, {0, 2}, {3, 27}, {0, 28}, {3, 29}, {3, 30}, {0, 31}};
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static const std::uint16_t titleWarningDecorationRectangles[56] = {0, 0, 32, 32, 32, 0, 32, 32, 64, 0, 32, 32, 96, 0, 32, 32, 0, 32, 32, 32, 32, 32, 32, 32, 64,
    32, 32, 32, 96, 32, 32, 32, 0, 64, 32, 32, 32, 64, 32, 32, 0, 96, 32, 32, 32, 96, 32, 32, 64, 96, 32, 32, 96, 96, 32, 32};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
enum { kTitleWarningDecorationSlot = 33, kTitleCommonSpriteSlot = 35 };
#else
enum { kTitleWarningDecorationSlot = 34, kTitleCommonSpriteSlot = 36 };
#endif
static const std::int32_t titleWarningSelections[2][4] = {
    {kTitleCommonSpriteSlot + 1, 0, kTitleCommonSpriteSlot, 1}, {kTitleCommonSpriteSlot, 0, kTitleCommonSpriteSlot + 1, 1}};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static const std::int16_t titleWarningLogoY[4] = {240, 240, 400, 323};
#endif

void LoadTitleSoundProgram_Wrapper(std::int32_t sceneIndex);
void FreeTempSprites(std::int32_t index);
std::int32_t AllocateTempSprites(std::int32_t index);
bool BindTempSprite(std::int32_t index, std::int32_t texture, std::int32_t slot, const std::uint16_t *rectangles);

// @verified - d
void TitleControlNullsub(void *) {
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ControlTitleLogo(void *data) {
    TitleControlData &control = *static_cast<TitleControlData *>(data);
    if (g_inputBuffer[0].pressedPriority & 0x800U) {
        TitleDisplayData &display = *static_cast<TitleDisplayData *>(HLib::GetTaskParameter(control.titleSequenceTask));
        if (g_loadedActNumber == 1) {
            titleLoopSequence = 4;
            logoFlags |= 0x80U;
        } else {
            titleLoopSequence = 5;
        }
        titleSequenceTime = titleSequence[titleLoopSequence].duration;
        dc::sdk::njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
        display.currentStateFrame = 0.0f;
        display.stateFrame = 0.062745102f;
        logoFlags &= ~0x600U;
        HLib::AssignCallbackForTask(control.titleSequenceTask, titleSequence[titleLoopSequence].callbacks.display);
    } else {
        if (logoFlags & 0x200U) {
            SOND_PlayCdAudio(0xf0004, 0);
            logoFlags &= ~0x600U;
        }
        if (logoFlags & 0x400U) {
            SOND_PlayCdAudio(0xe0005, 0);
            logoFlags &= ~0x600U;
        }
    }
}
#endif

// @verified - d
void TitleControl(void *data) {
#if SHEN_AUTO_TEST_ENABLED
    if (auto_test::TitleLatched())
        return;
#endif
    TitleControlData &control = *static_cast<TitleControlData *>(data);
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (titleLoopSequence == 3) {
        titleLoopSequence = 4;
        dc::sdk::njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
    }
#endif
    TitleDisplayData &display = *static_cast<TitleDisplayData *>(HLib::GetTaskParameter(control.titleSequenceTask));
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const TitleCallbackPair *callbacks = &titleSequence[titleLoopSequence].callbacks;
#endif
    if (control.state > 0) {
        HLib::SetCurrentTaskTo(titleSecondaryCallbacks[control.state - 1].control);
        HLib::AssignCallbackForTask(control.titleSequenceTask, titleSecondaryCallbacks[control.state - 1].display);
        control.state = 0;
        return;
    }
    display.frameCount = (display.frameCount + 1U) & 31U;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if ((logoFlags & 0xc0U) == 0x40U) {
#else
    if ((logoFlags & 0x1c0U) == 0x140U) {
#endif
        titleSequenceTime = static_cast<std::int32_t>(static_cast<std::uint32_t>(titleSequenceTime) - 1U);
        if (titleSequenceTime < 0) {
            SetTitleWarningLogo(0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            const std::uint32_t backup = GetBackupInfo(0) & 0x11U;
#else
            const std::uint32_t backup = GetBackupInfo(0);
#endif
            switch (titleLoopSequence) {
            case 9:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                switch (backup) {
                case 0x11:
#else
                switch (backup & 0x141U) {
                case 0x41:
                case 0x101:
                case 0x141:
#endif
                    titleLoopSequence = setPressStartPending;
                    break;
                case 1:
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    titleLoopSequence = 12;
#else
                    titleLoopSequence = 11;
#endif
                    break;
                default:
                    titleLoopSequence = 10;
                    break;
                }
                break;
            case 10:
                if (backup & 1U)
                    titleLoopSequence = setPressStartPending;
                else
                    titleLoopSequence = 11;
                break;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            case 11:
                ++titleLoopSequence;
                break;
#endif
            default:
                ++titleLoopSequence;
                if (titleLoopSequence > needsTitleSequenceDraw)
                    titleLoopSequence = setPressStartPending;
                break;
            }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (titleLoopSequence == 2)
                LoadTitleSoundProgram_Wrapper(0);
            else
                LoadTitleSoundProgram_Wrapper(-1);
            titleSequenceTime = titleSequenceDurations[titleLoopSequence];
#else
            if (titleLoopSequence == 5) {
                SOND_StopCdAudio();
                LoadTitleSoundProgram_Wrapper(0);
            } else {
                LoadTitleSoundProgram_Wrapper(-1);
                if (titleLoopSequence == 7)
                    logoFlags |= 0x200U;
                else if (titleLoopSequence == 2)
                    logoFlags |= 0x400U;
                else
                    SOND_StopCdAudio();
            }
            callbacks = &titleSequence[titleLoopSequence].callbacks;
            titleSequenceTime = titleSequence[titleLoopSequence].duration;
#endif
            dc::sdk::njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            HLib::AssignCallbackForTask(control.titleSequenceTask, titleDisplayCallbacks[titleLoopSequence]);
#else
            HLib::AssignCallbackForTask(control.titleSequenceTask, callbacks->display);
#endif
            display.currentStateFrame = 0.0f;
            display.stateFrame = 0.062745102f;
            logoFlags |= 0x80U;
            return;
        }
    } else {
        display.currentStateFrame += 0.015686275f;
        if (display.currentStateFrame > 1.0f) {
            display.currentStateFrame = 1.0f;
            display.stateFrame = -0.062745102f;
            logoFlags &= ~0x80U;
        }
    }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    titleSequenceControlCallbacks[titleLoopSequence](&control);
#else
    callbacks->control(&control);
#endif
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
struct TitleSaveSpriteSheet {
    const TitleTextureRectangle *rectangles;
    std::int32_t texture;
};

struct TitleSaveSprite {
    std::int8_t sheet, rectangle;
    Vector3 position;
};

extern "C" {
void DrawTitleSaveElement(const TitleSaveSprite *sprite);
void DrawTitleSaveDigits(std::int32_t value, std::int32_t digits, std::int32_t leading, float x, float y);
void DrawTitleSaveDate(std::int32_t x, std::int32_t y, const std::uint8_t *date);
}

static const TitleTextureRectangle titleSaveGlyphs[37] = {
    {0, 875, 62, 1000}, {62, 875, 125, 1000}, {125, 875, 187, 1000}, {187, 875, 250, 1000}, {250, 875, 312, 1000},
    {312, 875, 375, 1000}, {375, 875, 437, 1000}, {437, 875, 500, 1000}, {500, 875, 562, 1000}, {562, 875, 625, 1000},
    {625, 875, 687, 1000}, {687, 875, 750, 1000}, {750, 875, 812, 1000}, {812, 875, 875, 1000}, {875, 875, 937, 1000},
    {937, 875, 1000, 1000}, {625, 750, 1000, 875}, {0, 718, 250, 812}, {0, 625, 250, 718}, {0, 531, 250, 625},
    {0, 437, 250, 531}, {0, 343, 250, 437}, {0, 250, 250, 343}, {250, 718, 500, 812}, {250, 625, 500, 718},
    {250, 531, 500, 625}, {250, 437, 500, 531}, {250, 343, 500, 437}, {250, 250, 500, 343}, {500, 531, 1000, 625},
    {500, 437, 1000, 531}, {500, 343, 750, 437}, {500, 250, 750, 343}, {750, 250, 1000, 343}, {750, 343, 1000, 437},
    {0, 125, 1000, 250}, {0, 0, 1000, 125}};

extern const TitleTextureRectangle titleSaveMapFrames[31] = {
#include "s2/title_save_map_frames.inl"
};

static const TitleTextureRectangle titleSavePanels[6] = {
    {0, 796, 625, 1000}, {0, 593, 625, 796}, {0, 218, 750, 593}, {0, 0, 234, 218}, {234, 0, 468, 218},
    {773, 132, 1000, 1000}};

static const TitleSaveSpriteSheet titleSaveSpriteSheets[2] = {{titleSavePanels, 10}, {titleSaveGlyphs, 11}};
static const TitleSaveSprite titleSaveSprites[2] = {
    {0, 0, {160.0f, 59.0f, -1.8f}},
    {0, 1, {480.0f, 59.0f, -1.8f}},
};
static const TitleSaveSprite titleSaveMapPanel = {0, 5, {512.0f, 224.0f, -1.8f}};
static const TitleSaveSprite titleSaveDiscLabel = {1, 34, {103.0f, 149.0f, -1.5999999046325684f}};
static const TitleSaveSprite titleSaveDiscNumber = {1, 0, {135.0f, 152.0f, -1.5999999046325684f}};
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
static const TitleSaveSprite titleSaveDateLabel = {1, 31, {208.0f, 97.0f, -1.5999999046325684f}};
#else
static const TitleSaveSprite titleSaveDateLabel = {1, 31, {198.0f, 97.0f, -1.5999999046325684f}};
#endif
static const TitleSaveSprite titleSaveDateSuffix = {1, 33, {248.0f, 97.0f, -1.5999999046325684f}};
static const TitleSaveSprite titleSaveSlotHighlight = {0, 3, {109.0f, 111.0f, -1.6999999284744263f}};
static const TitleSaveSprite titleSaveSlotPanel = {0, 2, {243.0f, 131.0f, -1.8f}};
static const TitleSaveSprite titleSaveEmptySlot = {1, 35, {283.0f, 131.0f, -1.5999999046325684f}};
static const TitleSaveSprite titleSaveSlotLabel = {1, 16, {99.0f, 111.0f, -1.5999999046325684f}};
static const TitleSaveSprite titleSaveSlotNumber = {1, 13, {147.0f, 111.0f, -1.5999999046325684f}};
static const TitleSaveSprite titleSaveClearedSlot = {1, 0, {108.0f, 150.0f, -1.5999999046325684f}};

struct TitleSaveArea {
    std::uint32_t pattern;
    std::int32_t index;
};

extern const TitleSaveArea titleSaveAreaAliases[] = {
#include "s2/save_area_aliases.inl"
    {0, -1},
};

extern const TitleSaveArea titleSaveAreas[] = {
#include "s2/save_areas.inl"
    {0, 0},
};

static void DrawTitleSaveSprite(std::int32_t sheet, std::int32_t rectangle, const Vector3 &position) {
    if (sheet > 1)
        return;
    if (sheet == 0 && rectangle == 5)
        DrawScaledTitleSprite(&titleSaveSpriteSheets[sheet].rectangles[rectangle], position, titleSaveSpriteSheets[sheet].texture, 1.25f);
    else
        DrawScaledTitleSprite(&titleSaveSpriteSheets[sheet].rectangles[rectangle], position, titleSaveSpriteSheets[sheet].texture, 1.0f);
}

void DrawTitleSaveElement(const TitleSaveSprite *sprite) {
    DrawTitleSaveSprite(sprite->sheet, sprite->rectangle, sprite->position);
}

#if SHENMUE_S2_GCC295
static const Vector3 titleSaveMapPosition = {512.0f, 299.0f, -1.6999999284744263f};

static void DrawSizedTitleSprite(const TitleTextureRectangle *rectangle, const Vector3 &position, std::int32_t texture, std::int16_t width,
    std::int16_t height) {
    InitializeTitlePacket(titleSpritePacket);
    titleSpritePacket.quad.flags |= 0x400;
    if (rectangle) {
        titleSpritePacket.uv[0] = static_cast<float>(rectangle->left) * 0.001f;
        titleSpritePacket.uv[1] = static_cast<float>(rectangle->top) * 0.001f;
        titleSpritePacket.uv[2] = static_cast<float>(rectangle->right) * 0.001f;
        titleSpritePacket.uv[3] = static_cast<float>(rectangle->bottom) * 0.001f;
    }
    AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, static_cast<std::int32_t>(position.x), static_cast<std::int32_t>(position.y),
        width, height);
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[texture], position.z);
}

static TitleSaveSprite titleSaveRowSprite = {};

static void DrawTitleSaveRowSprite(const TitleSaveSprite *sprite, std::int32_t frame, float offset) {
    titleSaveRowSprite = *sprite;
    titleSaveRowSprite.rectangle = sprite->rectangle + frame;
    titleSaveRowSprite.position.y = sprite->position.y + offset;
    DrawTitleSaveSprite(titleSaveRowSprite.sheet, titleSaveRowSprite.rectangle, titleSaveRowSprite.position);
}

static inline void ReplaceTextureFromPack(std::int32_t texture, std::int32_t image, const TextureChunk *chunk) {
    std::int32_t index = 0;
    if (!chunk)
        return;
    while (chunk->name && chunk->size) {
        if (chunk->name == SHEN_NAME(TEXN)) {
            if (image == index) {
                ReplacePtxTexture(texture, chunk);
                return;
            }
            ++index;
        }
        chunk = reinterpret_cast<const TextureChunk *>(reinterpret_cast<const std::uint8_t *>(chunk) + chunk->size);
    }
}

// @verified - d
static void SelectTitleAreaTexture(std::int32_t texture, std::int32_t image, const void *file) {
    ReplaceTextureFromPack(texture, image, static_cast<const TextureChunk *>(file));
}

static void DrawTitleLocalArea(std::int32_t image) {
    if (image < 0) {
        titleActiveSaveSelection->field3c = -1;
        return;
    }
    if (image != titleActiveSaveSelection->field3c) {
        SelectTitleAreaTexture(titleActiveSaveSelection->localAreaSprite, image, titleActiveSaveSelection->localAreaTask);
        titleActiveSaveSelection->field3c = image;
    }
    if (titleActiveSaveSelection->localAreaSprite >= 0) {
        LegacySpritePacket packet;
        INIT_LEGACY_SPRITE_PACKET(packet);
        packet.quad.flags |= 0x400;
        AdjustScreenAspectRatio(packet.quad, HorizontalStretch, 512, 235, 128, 32);
        DrawLegacySpritePacket(packet, titleActiveSaveSelection->localAreaSprite, -1.5999999046325684f);
    }
}

static void DrawTitleFileSelectAreaPreview(std::int32_t area) {
    const TitleSaveArea *const entry = &titleSaveAreas[area];
    const std::uint32_t pattern = entry->pattern;
    std::int32_t image = -1;
    switch (pattern) {
    case SHEN_NAME4('0', '2', '0', '0'):
        image = 2;
        break;
    case SHEN_NAME4('W', 'A', 'T', '0'):
        image = 1;
        break;
    case SHEN_NAME4('K', 'R', 'F', '1'):
        image = 3;
        break;
    case SHEN_NAME4('C', 'L', 'S', '1'):
        image = 4;
        break;
    case SHEN_NAME4('C', 'L', 'S', '2'):
        image = 5;
        break;
    default:
        switch (static_cast<char>(pattern)) {
        case 'A':
            image = 0;
            break;
        case 'W':
            image = 1;
            break;
        case 'Q':
            image = 2;
            break;
        case 'K':
            image = 3;
            break;
        }
    }
    std::int32_t location = image;
    if (image == 5)
        location = 4;
    if (image < 0) {
        titleActiveSaveSelection->field38 = -1;
        return;
    }
    if (image != titleActiveSaveSelection->field38) {
        if (titleActiveSaveSelection->imageSprite >= 0) {
            SelectTitleAreaTexture(titleActiveSaveSelection->imageSprite, image, titleActiveSaveSelection->imageTask);
            SelectTitleAreaTexture(titleActiveSaveSelection->areaSprite, location, titleActiveSaveSelection->areaTask);
        }
        titleActiveSaveSelection->field38 = image;
    }
    if (titleActiveSaveSelection->imageSprite >= 0) {
        LegacySpritePacket packet;
        if (image != -1) {
            INIT_LEGACY_SPRITE_PACKET(packet);
            packet.quad.flags |= 0x400;
            AdjustScreenAspectRatio(packet.quad, HorizontalStretch, 512, 149, 100, 100);
            DrawLegacySpritePacket(packet, titleActiveSaveSelection->imageSprite, -1.6999999284744263f);
            INIT_LEGACY_SPRITE_PACKET(packet);
            packet.quad.flags |= 0x400;
            AdjustScreenAspectRatio(packet.quad, HorizontalStretch, 512, 213, 128, 32);
            DrawLegacySpritePacket(packet, titleActiveSaveSelection->areaSprite, -1.6999999284744263f);
        }
        if (entry->index >= 0) {
            DrawTitleLocalArea(area);
            DrawSizedTitleSprite(&titleSaveMapFrames[entry->index], titleSaveMapPosition, 12, 100, 100);
        }
    }
}

static std::int32_t MatchSaveArea(std::uint32_t name, std::uint32_t pattern, std::int32_t *exact) {
    std::int32_t matches = 0, wildcards = 0;
    const std::uint32_t patternName = pattern, mapName = name;
    for (std::int32_t i = 0; i < 4; ++i) {
        if (reinterpret_cast<const char *>(&patternName)[i] == reinterpret_cast<const char *>(&mapName)[i])
            ++matches;
        else if (reinterpret_cast<const char *>(&patternName)[i] == '*')
            ++wildcards;
    }
    *exact = matches;
    return matches + wildcards;
}

// @verified - d
static std::int32_t SaveMenuAreaIndex(std::uint32_t name) {
    std::int32_t matches;
    struct {
        std::int32_t matches, area;
    } best;
    best.matches = 0;
    best.area = -1;
    const TitleSaveArea *entry = titleSaveAreas;
    std::int32_t index = 0;
    while (entry->pattern) {
        if (MatchSaveArea(name, entry->pattern, &matches) >= 4 && matches > best.matches) {
            best.matches = matches;
            best.area = index;
        }
        ++entry;
        ++index;
    }
    if (best.matches < 4) {
        entry = titleSaveAreaAliases;
        while (entry->pattern) {
            if (MatchSaveArea(name, entry->pattern, &matches) >= 4 && matches > best.matches) {
                best.matches = matches;
                best.area = entry->index;
            }
            ++entry;
        }
    }
    return best.area;
}

static void DrawTitleSaveSlot(std::int32_t slot, std::int32_t game) {
    const BackupSlotMetadata *const metadata = titleSaveSelection.slots[slot].metadata;
    const float y = static_cast<float>(slot * 97);
    DrawTitleSaveRowSprite(&titleSaveSlotLabel, 0, y);
    DrawTitleSaveRowSprite(&titleSaveSlotNumber, slot, y);
    const std::uint32_t flags = titleSaveSelection.slots[slot].flags;
    if (slot == titleSaveSelection.selectedSlot) {
        DrawTitleSaveRowSprite(&titleSaveSlotHighlight, 0, y);
        if (flags & 2) {
            if (game)
                DrawTitleFileSelectAreaPreview(SaveMenuAreaIndex(SHEN_NAME(CLS2)));
            else
                DrawTitleFileSelectAreaPreview(SaveMenuAreaIndex(SHEN_NAME(CLS1)));
        } else {
            const std::int32_t area = SaveMenuAreaIndex(metadata->mapName);
            if (area >= 0)
                DrawTitleFileSelectAreaPreview(area);
        }
    } else {
        DrawTitleSaveRowSprite(&titleSaveSlotHighlight, 1, y);
    }
    if ((flags & 1) == 0) {
        DrawTitleSaveRowSprite(&titleSaveEmptySlot, 0, y);
    } else {
        if (flags & 2) {
            DrawTitleSaveRowSprite(&titleSaveClearedSlot, 29, y);
        } else {
            DrawTitleSaveRowSprite(&titleSaveDiscLabel, 0, y);
            DrawTitleSaveRowSprite(&titleSaveDiscNumber, metadata->discNumber, y);
        }
        DrawTitleSaveRowSprite(&titleSaveDateLabel, 0, y);
        DrawTitleSaveRowSprite(&titleSaveDateSuffix, 0, y);
        DrawTitleSaveRowSprite(&titleSaveDateLabel, 1, y + 42.0f);
        DrawTitleSaveRowSprite(&titleSaveDateSuffix, 0, y + 42.0f);
        const std::uint8_t *dates = reinterpret_cast<const std::uint8_t *>(metadata);
        DrawTitleSaveDate(242, static_cast<std::int32_t>(116.0f + y), dates + 8);
        DrawTitleSaveDate(242, static_cast<std::int32_t>(160.0f + y), dates);
    }
    DrawTitleSaveRowSprite(&titleSaveSlotPanel, 0, y);
}

void DrawTitleFileSelect(void *) {
    const std::int32_t inserted = GetBackupInfo(GetTitleSaveBackupPort()) & 1;
    std::int32_t background = 0;
    if (titleActiveSaveSelection->result & 8)
        background = 1;
    if (titleActiveSaveSelection->result & 1) {
        DrawTitleSaveElement(&titleSaveSprites[0]);
        DrawTitleSaveElement(&titleSaveSprites[1]);
        background |= 2;
    }
    if ((titleActiveSaveSelection->result & 4) && inserted) {
        DrawTitleSaveElement(&titleSaveMapPanel);
        for (std::int32_t slot = 0; slot < 3; ++slot)
            DrawTitleSaveSlot(slot, titleActiveSaveSelection->phase != 0);
        if (titleActiveSaveSelection->phase == 0)
            DrawTitleInfoBar(12, -1);
        else
            DrawTitleInfoBar(4, -1);
    }
    DrawTitleBackgroundAndButtons(background);
}
#endif

#endif

// @verified - d
void DrawTitleSaveSelection(void *) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (titleActiveSaveSelection->result & 1) {
        DrawTitleSaveElement(&titleSaveSprites[0]);
        DrawTitleSaveElement(&titleSaveSprites[1]);
    }
#endif
    DrawTitleBackgroundAndButtons(1);
    HLib::SetCurrentTaskTo(DrawTitleFileSelect);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void PrepareTitleLoadSelection() {
    titleActiveSaveSelection->result = 9;
    titleActiveSaveSelection->phase = 1;
}

void PrepareTitleNewGameSelection() {
    titleActiveSaveSelection->result = 8;
    titleActiveSaveSelection->phase = 0;
}

void PrepareTitleDiscLoadSelection() {
    titleActiveSaveSelection->result = 9;
    titleActiveSaveSelection->phase = 2;
}
#endif

// @verified - d
void InitializeTitleNewGameSelection(void *) {
    titleSaveBackupListener = HPLG_RegisterCallback(TitleSaveHotplugCallback);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    titleSaveSelection.phase = 0;
    titleActiveSaveSelection->inherited = 0;
#endif
    SetTitleWarningLogo(0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    titleSaveTransitionTimer = 0;
    titleSaveState = 0;
    InitializeTitleFileSelectState();
#else
    InitializeTitleFileSelectState();
    titleSaveState = 0;
    titleActiveSaveSelection->result = 8;
#endif
    HLib::SetCurrentTaskTo(ControlTitleFileSelect);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void InitializeTitleLoadSelection(void *) {
    titleSaveBackupListener = HPLG_RegisterCallback(TitleSaveHotplugCallback);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    titleSaveSelection.phase = 0;
#endif
    SetTitleWarningLogo(0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    titleSaveTransitionTimer = 0;
    titleSaveState = 6;
    InitializeTitleFileSelectState();
#else
    InitializeTitleFileSelectState();
    titleSaveState = 6;
    titleActiveSaveSelection->phase = 1;
    titleActiveSaveSelection->result = 9;
#endif
    HLib::SetCurrentTaskTo(ControlTitleFileSelect);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void InitializeTitleDiscLoadSelection(void *) {
    titleSaveBackupListener = HPLG_RegisterCallback(TitleSaveHotplugCallback);
    SetTitleWarningLogo(0, 0);
    InitializeTitleFileSelectState();
    titleSaveState = 6;
    titleActiveSaveSelection->result |= 1;
    HLib::SetCurrentTaskTo(ControlTitleFileSelect);
}
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t InitializeTitleDebugGame() {
    if (titleDebugSaveSlot < 0) {
        if (!InitializeNewGameFromSaveSlot())
            return 0;
        SetTitleDebugStartTime(g_currentMap);
        ApplyTitleMenuOptions(1);
        return 1;
    }
    if (!LoadGameFromSaveSlot(titleDebugSaveSlot, titleDebugSaveLoaded))
        return 0;
    ApplyTitleMenuOptions(0);
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ControlTitleDebugSceneSelector() {
    const std::uint16_t input = g_inputBuffer[0].repeatedPresses;
    SelectTitleSceneGroup(TITLE_SCENE_GROUPS);
    SelectTitleArea(TITLE_SCENE_GROUPS[titleDebugAct].scenes);
    if (input & 0x4000U) {
        switch (titleDebugSelection) {
        case 0:
            do {
                titleDebugSaveSlot = titleDebugSaveSlot < 0 ? 3 : titleDebugSaveSlot - 1;
            } while (titleDebugSaveSlot >= 0 && !titleBackupData->saves[titleDebugSaveSlot].saveKind);
            if (titleDebugSaveSlot >= 0) {
                const BackupSlotMetadata &save = titleBackupData->saves[titleDebugSaveSlot];
                g_actNumber = save.sceneNumber;
                g_currentMap = save.mapName;
                g_entryPoint = save.entryPoint;
                titleDebugSaveLoaded = 1;
                break;
            }
            titleDebugSaveLoaded = 0;
            break;
        case 1:
            g_actNumber = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_actNumber) - 1U);
            if (g_actNumber == -1)
                g_actNumber = 99;
            titleDebugSaveLoaded = 0;
            break;
        case 2:
            if (--titleDebugAreaCharacter < -1)
                titleDebugAreaCharacter = 3;
            titleDebugSaveLoaded = 0;
            break;
        case 3:
            g_entryPoint = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_entryPoint) - 1U);
            if (g_entryPoint == -1)
                g_entryPoint = 99;
            titleDebugSaveLoaded = 0;
            break;
        }
    } else if (input & 0x8000U) {
        switch (titleDebugSelection) {
        case 0:
            do {
                titleDebugSaveSlot = titleDebugSaveSlot > 2 ? -1 : titleDebugSaveSlot + 1;
                if (titleDebugSaveSlot < 0)
                    break;
            } while (!titleBackupData->saves[titleDebugSaveSlot].saveKind);
            if (titleDebugSaveSlot >= 0) {
                const BackupSlotMetadata &save = titleBackupData->saves[titleDebugSaveSlot];
                g_actNumber = save.sceneNumber;
                g_currentMap = save.mapName;
                g_entryPoint = save.entryPoint;
                titleDebugSaveLoaded = 1;
                break;
            }
            titleDebugSaveLoaded = 0;
            break;
        case 1:
            g_actNumber = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_actNumber) + 1U);
            if (static_cast<std::uint32_t>(g_actNumber) > 99U)
                g_actNumber = 0;
            titleDebugSaveLoaded = 0;
            break;
        case 2:
            if (++titleDebugAreaCharacter > 3)
                titleDebugAreaCharacter = -1;
            titleDebugSaveLoaded = 0;
            break;
        case 3:
            g_entryPoint = static_cast<std::int32_t>(static_cast<std::uint32_t>(g_entryPoint) + 1U);
            if (static_cast<std::uint32_t>(g_entryPoint) > 99U)
                g_entryPoint = 0;
            titleDebugSaveLoaded = 0;
            break;
        }
    }
    if (!g_currentMap)
        g_currentMap = TITLE_AREA_0000;
    shen_name area = g_currentMap;
    if (input & 0x1000U) {
        if (titleDebugAreaCharacter < 0) {
            if (--titleDebugSelection < 0)
                titleDebugSelection = 3;
        } else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == '_')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = '0';
        else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == '9')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = 'A';
        else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == 'Z')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = '_';
        else
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] + 1;
    } else if (input & 0x2000U) {
        if (titleDebugAreaCharacter < 0) {
            if (++titleDebugSelection > 3)
                titleDebugSelection = 0;
        } else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == '_')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = 'Z';
        else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == '0')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = '_';
        else if (reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] == 'A')
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = '9';
        else
            reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] - 1;
    }
    g_currentMap = area;
    if ((g_frameCounter & 15U) > 7U && titleDebugAreaCharacter >= 0)
        reinterpret_cast<char *>(&area)[titleDebugAreaCharacter] = ' ';
    SetDebugScreenTextPosition(14, 21);
    switch (titleDebugSaveSlot) {
    case 0:
    case 1:
    case 2:
        shenmue_s2_event_DebugLogToScreen("CONTINUE - #%d:STEP%2.4f", titleDebugSaveSlot + 1,
            static_cast<double>(static_cast<float>(titleBackupData->saves[titleDebugSaveSlot].stepHundreds) * 0.0001f));
        break;
    case 3:
        shenmue_s2_event_DebugLogToScreen("CONTINUE - RAM");
        break;
    default:
        shenmue_s2_event_DebugLogToScreen("CONTINUE - OFF");
        break;
    }
    shenmue_s2_event_DebugLogToScreen(" %c\n", titleDebugSaveLoaded ? 'R' : ' ');
    shenmue_s2_event_DebugLogToScreen("SCENE    - %02d\n", g_actNumber);
    shenmue_s2_event_DebugLogToScreen("AREA     - %c%c%c%c\n", reinterpret_cast<const char *>(&area)[0], reinterpret_cast<const char *>(&area)[1],
        reinterpret_cast<const char *>(&area)[2], reinterpret_cast<const char *>(&area)[3]);
    shenmue_s2_event_DebugLogToScreen("ENTRY    - %02d\n", g_entryPoint);
    SetDebugScreenTextPosition(12, titleDebugSelection + 21);
    shenmue_s2_event_DebugLogToScreen(">");
    SetDebugScreenTextPosition(1, 25);
    if (titleCurrentAreaIndex >= 0)
        shenmue_s2_event_DebugLogToScreen("(%2d:%2d)", titleDebugAct, titleCurrentAreaIndex);
    else
        shenmue_s2_event_DebugLogToScreen("(%2d:--)", titleDebugAct);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ControlTitleDebugTimeAttack() {
    g_actNumber = 3;
    g_currentMap = shen_name(SHEN_NAME(MFBT));
    g_entryPoint = 99;
    titleTimeAttackAlpha += titleTimeAttackAlphaStep;
    if (titleTimeAttackAlpha > 255) {
        titleTimeAttackAlpha = 255;
        titleTimeAttackAlphaStep = -titleTimeAttackAlphaStep;
    } else if (titleTimeAttackAlpha < 0) {
        titleTimeAttackAlpha = 0;
        titleTimeAttackAlphaStep = -titleTimeAttackAlphaStep;
    }
    SetDebugScreenTextColour((static_cast<std::uint32_t>(titleTimeAttackAlpha) << 24U) | 0x00800000U);
    SetDebugScreenTextPosition(15, 23);
    static const char timeAttack[] = "TIME ATTACK";
    shenmue_s2_event_DebugLogToScreen(timeAttack);
    SetDebugScreenTextColour(UINT32_MAX);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t InitializeTitleDebugModule() {
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void BeginTitleModule(SystemModule module, std::int32_t unpause) {
    if (unpause)
        g_gamePauseState = 0;
    ExecuteAicaCommand(0x1200a0, 5, 0);
    ChangeSystemModule(module, 0);
}
#endif

void LoadTitleSoundProgram_Wrapper(std::int32_t sceneIndex) {
    LoadTitleSoundProgram(sceneIndex);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void RestoreTitleCallbacks(std::int32_t menu) {
    TitleControlData &control = *static_cast<TitleControlData *>(HLib::GetTaskParameter(titleControlTask));
    if (menu) {
        HLib::AssignCallbackForTask(titleControlTask, TitleMenuControl);
        HLib::AssignCallbackForTask(control.titleSequenceTask, DrawTitleMenu);
    } else {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        titleSequenceTime = titleSequenceDurations[titleLoopSequence];
        HLib::AssignCallbackForTask(titleControlTask, TitleControl);
        HLib::AssignCallbackForTask(control.titleSequenceTask, titleDisplayCallbacks[titleLoopSequence]);
#else
        const TitleCallbackPair *callbacks = &titleSequence[titleLoopSequence].callbacks;
        titleSequenceTime = titleSequence[titleLoopSequence].duration;
        HLib::AssignCallbackForTask(titleControlTask, TitleControl);
        HLib::AssignCallbackForTask(control.titleSequenceTask, callbacks->display);
#endif
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ClearOrSetShenmueFlags(std::int32_t flag, std::int32_t enabled);

void ResetTitleScenarioFlags() {
    ClearOrSetShenmueFlags(0x3f3, 0);
    ClearOrSetShenmueFlags(0x3f4, 0);
    ClearOrSetShenmueFlags(0x3f5, 0);
    ClearOrSetShenmueFlags(0x3f6, 0);
    ClearOrSetShenmueFlags(0x3f7, 0);
    ClearOrSetShenmueFlags(0x3f8, 0);
    ClearOrSetShenmueFlags(0x3f9, 0);
    ClearOrSetShenmueFlags(0x3fa, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t HasTitleContinueSave() {
    if (GetBackupInfo(0) & 0x40U)
        return 1;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void RefreshTitleMenuSelection() {
    if (g_titleMenuSelection < 0)
        g_previousTitleMenuSelection = g_titleMenuSelection = HasTitleContinueSave() != 0;
}

void SetTitleMenuSelection(std::int32_t selection) {
    g_titleMenuSelection = g_previousTitleMenuSelection = selection;
}
#endif

// @verified - d
std::int32_t SetTitleMenuUIState(std::int32_t mode) {
    if (mode == 1 && g_titleMenuSelection < 0) {
        g_previousTitleMenuSelection = g_titleMenuSelection = HasTitleContinueSave() != 0;
    }
    const std::int32_t previous = g_titleMenuUIState;
    g_titleMenuUIState = mode;
    return previous;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t FindLastTitleSceneGroup(const TitleSceneGroup *groups) {
    std::int32_t count = 0;
    for (;;) {
        if (groups[count].scenes == reinterpret_cast<const TitleSceneEntry *>(UINTPTR_MAX)) {
            --count;
            break;
        }
        ++count;
    }
    return count;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t FindLastTitleArea(const TitleSceneEntry *scenes) {
    std::int32_t count = 0;
    while (scenes[count].act != 255)
        ++count;
    --count;
    return count;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SelectTitleSceneGroup(const TitleSceneGroup *groups) {
    const std::uint16_t input = g_inputBuffer[0].repeatedPresses;
    if (input & 2U) {
        do {
            if (titleDebugAct == 0)
                titleDebugAct = FindLastTitleSceneGroup(groups);
            else
                --titleDebugAct;
        } while (!groups[titleDebugAct].scenes);
    } else if (input & 4U) {
        do {
            ++titleDebugAct;
            if (groups[titleDebugAct].scenes == reinterpret_cast<const TitleSceneEntry *>(UINTPTR_MAX))
                titleDebugAct = 0;
        } while (!groups[titleDebugAct].scenes);
    } else {
        return;
    }
    titleCurrentAreaIndex = groups[titleDebugAct].index;
    SetTitleSceneInfo(groups[titleDebugAct].scenes[titleCurrentAreaIndex]);
    titleDebugSaveLoaded = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SelectTitleArea(const TitleSceneEntry *scenes) {
    const std::uint16_t input = *reinterpret_cast<const volatile std::uint16_t *>(&g_inputBuffer[0].repeatedPresses);
    if (titleCurrentAreaIndex == -2)
        return;
    if (input & 0x200U) {
        if (titleCurrentAreaIndex == -1)
            titleCurrentAreaIndex = FindLastTitleArea(scenes);
        else if (titleCurrentAreaIndex == 0)
            titleCurrentAreaIndex = FindLastTitleArea(scenes);
        else
            --titleCurrentAreaIndex;
    } else if (input & 0x400U) {
        if (titleCurrentAreaIndex == -1) {
            titleCurrentAreaIndex = 0;
        } else {
            ++titleCurrentAreaIndex;
            if (scenes[titleCurrentAreaIndex].act == 255)
                titleCurrentAreaIndex = 0;
        }
    } else {
        return;
    }
    SetTitleSceneInfo(scenes[titleCurrentAreaIndex]);
    titleDebugSaveLoaded = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetTitleDebugStartTime(shen_name area) {
    DateTime time;
    GetCurrentCalendarRecord(time);
    if (area == TITLE_AREA_0200) {
        time.hour = 10;
        time.minute = 0;
        time.second = 0;
        time.flags = 0;
    } else if (reinterpret_cast<const char *>(&area)[0] == 'K') {
        if (area == TITLE_AREA_KRF1) {
            time.hour = 8;
            time.minute = 0;
        } else {
            time.hour = 9;
            time.minute = 30;
        }
        time.second = 0;
        time.flags = 0;
    }
    SetCurrentDateTimeTo(time);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t GetTitleMenuAction() {
    return titleMenuAction;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t SetTitleMenuAction(std::int32_t action) {
    const std::int32_t previous = titleMenuAction;
    titleMenuAction = action;
    return previous;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ControlTitleNewGameConfirmation(void *) {
    if (IsSaveAllowed() || !InitializeNewGameFromSaveSlot())
        return;
    SetTitleWarningLogo(0, 0);
    g_actNumber = 1;
    g_currentMap = TITLE_AREA_0004;
    g_entryPoint = 0;
    ApplyTitleMenuOptions(1);
    BeginTitleModule(SystemModule_Game, 1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t ControlTitlePrompt(TitleControlData *control) {
    const std::uint8_t previous = control->warningParameters[1];
    if (g_inputBuffer[0].pressedPriority & 0x4000U)
        control->warningParameters[1] = 1;
    else if (g_inputBuffer[0].pressedPriority & 0x8000U)
        control->warningParameters[1] = 0;
    else if (g_inputBuffer[0].pressedPriority & 0x400U) {
        if (control->warningParameters[1] == 1)
            ExecuteAicaCommand(0x900ab, 0, 0);
        else
            ExecuteAicaCommand(0x800ab, 0, 0);
        return control->warningParameters[1];
    } else if (g_inputBuffer[0].pressedPriority & 0x200U) {
        ExecuteAicaCommand(0x800ab, 0, 0);
        return 0;
    }
    if (previous != control->warningParameters[1])
        ExecuteAicaCommand(0x200ab, 0, 0);
    return -1;
}

void DrawTitleMovieBackdrop(void *) {
    DrawTitleBackgroundAndButtons(1);
}
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ControlTitleMissingContinue(void *data) {
    if (g_inputBuffer[0].pressedPriority & kTitleSkipButtons) {
        SetTitleWarningLogo(0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        ExecuteTitleMenuCallback(static_cast<TitleControlData *>(data), 0);
#else
        ExecuteTitleMenuCallback(static_cast<TitleControlData *>(data), 0, 0);
#endif
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ControlTitleNewGameDiscPrompt(void *data) {
    TitleControlData *const control = static_cast<TitleControlData *>(data);
    switch (ControlTitlePrompt(control)) {
    case 0:
        SetTitleWarningLogo(0, 0);
        ExecuteTitleMenuCallback(control, 0, -1);
        break;
    case 1:
        SetTitleWarningLogo(0, 0);
        ExecuteTitleMenuCallback(control, 3, -1);
        break;
    default:
        SetTitleWarningLogo(42, control->warningParameters);
    }
    DrawMainIconOverlay(0x7f000000, -1.5899999f);
}

void ControlTitleDiscLoadPrompt(void *data) {
    TitleControlData *const control = static_cast<TitleControlData *>(data);
    switch (ControlTitlePrompt(control)) {
    case 0:
        SetTitleWarningLogo(0, 0);
        ExecuteTitleMenuCallback(control, 0, -1);
        break;
    case 1:
        SetTitleWarningLogo(0, 0);
        ExecuteTitleMenuCallback(control, 5, -1);
        break;
    default:
        SetTitleWarningLogo(45, control->warningParameters);
    }
    DrawMainIconOverlay(0x7f000000, -1.5899999f);
}

void ControlTitleMovieDiscPrompt(void *data) {
    TitleControlData *const control = static_cast<TitleControlData *>(data);
    switch (ControlTitlePrompt(control)) {
    case 0:
        SetTitleWarningLogo(0, 0);
        ExecuteTitleMenuCallback(control, 0, -1);
        break;
    case 1:
        SetTitleWarningLogo(0, 0);
        ExecuteAicaCommand(0xaa0, 5, 30);
        ExecuteTitleMenuCallback(control, 10, -1);
        break;
    default:
        SetTitleWarningLogo(44, control->warningParameters);
    }
    DrawMainIconOverlay(0x7f000000, -1.5899999f);
}

void RequestTitleMovieDisc(void *) {
    g_titleMovieDiscRequested = 1;
    SetDiscChangeNumber(4);
    g_gamePauseState = 0;
    ChangeSystemModule(SystemModule_Null24, 0);
}

void StartTitleMovie(void *) {
    ChangeToMovieTask(0);
}
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t ExecuteTitleMenuCallback(TitleControlData *control, std::int32_t callback, std::int32_t sound) {
    switch (sound) {
    case 0:
        ExecuteAicaCommand(0x900ab, 0, 0);
        break;
    case 1:
        ExecuteAicaCommand(0x800ab, 0, 0);
        break;
    }
    if (titleMenuDispatch[callback].prepare)
        (*titleMenuDispatch[callback].prepare)();
    HLib::SetCurrentTaskTo(titleMenuDispatch[callback].control);
    switch (callback) {
    case 10:
        HLib::SetupTaskDelay(10);
    case 6:
        ExecuteAicaCommand(0xaa0, 5, 30);
    }
    if (control->titleSequenceTask)
        HLib::AssignCallbackForTask(control->titleSequenceTask, titleMenuDispatch[callback].display);
    return 1;
}
#else
// @verified - d
std::int32_t ExecuteTitleMenuCallback(TitleControlData *control, std::int32_t callback) {
    switch (titleMenuDispatch[callback].sound) {
    case 0:
        ExecuteAicaCommand(0x900ab, 0, 0);
        break;
    case 1:
        ExecuteAicaCommand(0x800ab, 0, 0);
        break;
    }
    if (titleMenuDispatch[callback].uiState >= 0) {
        SetTitleMenuUIState(titleMenuDispatch[callback].uiState);
        ExecuteAicaCommand(0x900ab, 0, 0);
    }
    HLib::SetCurrentTaskTo(titleMenuDispatch[callback].control);
    if (control->titleSequenceTask)
        HLib::AssignCallbackForTask(control->titleSequenceTask, titleMenuDispatch[callback].display);
    return 1;
}
#endif
#endif


#if SHENMUE_IS_DC && SHENMUE_IS_S2
enum { kTitleLastOption = 3 + SHENMUE_DC_MODS };

// @verified - d
void ControlTitleOptions(void *data) {
    std::uint16_t buttons = g_inputBuffer[0].pressedPriority;
#if SHENMUE_DC_MODS
    if (ModsMenu_IsOpen()) {
        if (ModsMenu_Update(buttons, g_inputBuffer[0].repeatedPresses))
            ModsMenu_LoadEntry();
        return;
    }
    if (titleOptionsSelection == kTitleLastOption && (buttons & 0x400U)) {
        ModsMenu_ReleaseEntry();
        ModsMenu_Open();
        return;
    }
    ModsMenu_LoadEntry();
#endif
    if (buttons & kTitleSkipButtons) {
#if SHENMUE_DC_MODS
        ModsMenu_ReleaseEntry();
        if (titleOptionsSelection == kTitleLastOption)
            titleOptionsSelection = 0;
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        ExecuteTitleMenuCallback(static_cast<TitleControlData *>(data), 0);
#else
        ApplyTitleMenuOptions(1);
        ExecuteTitleMenuCallback(static_cast<TitleControlData *>(data), 0, 0);
#endif
        return;
    }
    const std::int32_t previousSelection = titleOptionsSelection;
    if (buttons & 0x2000U) {
        if (++titleOptionsSelection > kTitleLastOption)
            titleOptionsSelection = 0;
        buttons &= 0x3fffU;
    }
    if (buttons & 0x1000U) {
        if (--titleOptionsSelection < 0)
            titleOptionsSelection = kTitleLastOption;
        buttons &= 0x3fffU;
    }
#if SHENMUE_DC_MODS
    if (titleOptionsSelection == kTitleLastOption) {
        if (previousSelection != titleOptionsSelection)
            ExecuteAicaCommand(0x500ab, 0, 0);
        return;
    }
#endif
    const std::int32_t previousValue = titleOptionValues[titleOptionsSelection];
    if (titleOptionsSelection != 4) {
        std::int32_t value = previousValue;
        if (buttons & 0x4000U) {
            if (--value < 0)
                value = titleOptionsSelection == 0 ? titleOptionLimits[titleOptionsSelection] - 1 : 0;
        }
        if (buttons & 0x8000U) {
            if (++value >= titleOptionLimits[titleOptionsSelection]) {
                if (!titleOptionsSelection)
                    value = 0;
                else
                    value = titleOptionLimits[titleOptionsSelection] - 1;
            }
        }
        titleOptionValues[titleOptionsSelection] = value;
    }
    if ((previousSelection ^ titleOptionsSelection) | (titleOptionValues[titleOptionsSelection] ^ previousValue))
        ExecuteAicaCommand(0x500ab, 0, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void TitleMenuControl(void *data) {
    TitleControlData *const control = static_cast<TitleControlData *>(data);
    std::int32_t callback = -1;
    std::uint16_t buttons = g_inputBuffer[0].pressedPriority;
    std::uint16_t directions = g_inputBuffer[0].repeatedPresses;
    if (titleWheelRotation) {
        buttons = 0;
        directions = 0;
    }
    g_previousTitleMenuSelection = g_titleMenuSelection;
    if (directions & 0x4000U) {
        if (--g_titleMenuSelection < 0)
            g_titleMenuSelection = 4;
        buttons = 0;
        directions = 0;
    }
    if (directions & 0x8000U) {
        if (++g_titleMenuSelection > 4)
            g_titleMenuSelection = 0;
        buttons = 0;
    }
    if (g_previousTitleMenuSelection != g_titleMenuSelection)
        ExecuteAicaCommand(0x200ab, 0, 0);
    if (buttons & 0x400U) {
        const std::uint32_t backup = GetBackupInfo(0);
        switch (g_titleMenuSelection) {
        case 0:
            if (g_loadedActNumber == 1)
                callback = 3;
            else {
                callback = 7;
                ExecuteAicaCommand(0x800ab, 0, 0);
                control->warningParameters[1] = 0;
                DrawMainIconOverlay(0x7f000000, -1.5899999f);
                SetTitleWarningLogo(42, control->warningParameters);
            }
            break;
        case 1:
            if (HasTitleContinueSave())
                callback = 2;
            else
                ExecuteAicaCommand(0x800ab, 0, 0);
            break;
        case 4:
            callback = 1;
            break;
        case 3:
            if (g_loadedActNumber == 4) {
                callback = 6;
                ExecuteAicaCommand(0x900ab, 0, 0);
            } else {
                ExecuteAicaCommand(0x800ab, 0, 0);
                control->warningParameters[1] = 0;
                SetTitleWarningLogo(44, control->warningParameters);
                DrawMainIconOverlay(0x7f000000, -1.5899999f);
                callback = 8;
            }
            break;
        case 2:
            if (backup & 0xe00U) {
                if (g_loadedActNumber == 4) {
                    ExecuteAicaCommand(0x900ab, 0, 0);
                    callback = 5;
                } else {
                    ExecuteAicaCommand(0x800ab, 0, 0);
                    control->warningParameters[1] = 0;
                    SetTitleWarningLogo(45, control->warningParameters);
                    DrawMainIconOverlay(0x7f000000, -1.5899999f);
                    callback = 4;
                }
            } else {
                ExecuteAicaCommand(0x800ab, 0, 0);
                DrawMainIconOverlay(0x7f000000, -1.5899999f);
                SetTitleWarningLogo(46, 0);
                callback = 9;
            }
            break;
        default:
            ExecuteAicaCommand(0x800ab, 0, 0);
            break;
        }
        if (callback >= 0) {
            switch (callback) {
            case 1:
            case 2:
            case 3:
                ExecuteTitleMenuCallback(control, callback, 0);
                break;
            default:
                ExecuteTitleMenuCallback(control, callback, -1);
                break;
            }
        }
    } else if (buttons & 0x200U) {
        ExecuteAicaCommand(0x900ab, 0, 0);
        g_gamePauseState = 1;
        RestoreTitleCallbacks(0);
        LoadTitleSoundProgram(-1);
        SetTitleLogoLeaving();
    }
}
#else
// @verified - d
void TitleMenuControl(void *data) {
    titlePendingMenuRequest = 0;
    std::uint16_t buttons = g_inputBuffer[0].pressedPriority;
    std::uint16_t directions = g_inputBuffer[0].repeatedPresses;
    if (titleWheelRotation) {
        buttons = 0;
        directions = 0;
    }
    g_previousTitleMenuSelection = g_titleMenuSelection;
    if (directions & 0x4000U) {
        if (--g_titleMenuSelection < 0)
            g_titleMenuSelection = 2;
        buttons = 0;
        directions = 0;
    }
    if (directions & 0x8000U) {
        if (++g_titleMenuSelection > 2)
            g_titleMenuSelection = 0;
        buttons = 0;
    }
    if (g_previousTitleMenuSelection != g_titleMenuSelection)
        ExecuteAicaCommand(0x200ab, 0, 0);
    if (buttons & 0x400U) {
        switch (g_titleMenuSelection) {
        case 0:
            if (g_loadedActNumber == 1)
                titlePendingMenuRequest = &titleMenuRequests[0];
            else
                ExecuteAicaCommand(0x800ab, 0, 0);
            break;
        case 1:
            if (HasTitleContinueSave())
                titlePendingMenuRequest = &titleMenuRequests[1];
            else
                titlePendingMenuRequest = &titleMenuRequests[4];
            break;
        case 2:
            titlePendingMenuRequest = &titleMenuRequests[2];
            break;
        default:
            ExecuteAicaCommand(0x800ab, 0, 0);
            break;
        }
        if (titlePendingMenuRequest) {
            if (titlePendingMenuRequest->action >= 0)
                SetTitleMenuAction(titlePendingMenuRequest->action);
            ExecuteTitleMenuCallback(static_cast<TitleControlData *>(data), titlePendingMenuRequest->callback);
        }
    } else if (buttons & 0x200U) {
        ExecuteAicaCommand(0x900ab, 0, 0);
        g_titleMenuUIState = 0;
        g_gamePauseState = 1;
        RestoreTitleCallbacks(0);
        LoadTitleSoundProgram(-1);
    }
}
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleMenuWheel() {
    std::int32_t item, angle;
    const TitleTextureRectangle *orb;
    Vector3 position;
    float scale, orbitY, orbitX;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::int32_t count = 3, step = 0xaaa, rotation = 0x4aab, sector = 0x5555;
#else
    const std::int32_t count = 5, step = 0x666, rotation = 0x2ccd, sector = 0x3333;
#endif
    if (titleWheelRotation > 0) {
        titleWheelRotation -= step;
        if (titleWheelRotation < 255)
            titleWheelRotation = 0;
    } else if (titleWheelRotation < 0) {
        titleWheelRotation += step;
        if (titleWheelRotation > -255)
            titleWheelRotation = 0;
    }
    const std::int32_t selectionStep = g_titleMenuSelection - g_previousTitleMenuSelection;
    if (titleWheelRotation == 0) {
        switch (selectionStep) {
        case -1:
        case count - 1:
            titleWheelRotation = rotation;
            break;
        case 1 - count:
        case 1:
            titleWheelRotation = -rotation;
            break;
        }
    }
    item = 0;
    do {
        orb = &titleMenuOrbRectangles[1];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        position.z = 1.2f;
#endif
        angle = static_cast<std::int32_t>(static_cast<float>((g_titleMenuSelection - item) * sector)) + titleWheelRotation;
        float radius = dc::sdk::njCos(angle);
        orbitY = radius;
        radius = orbitY + 2.5f;
        orbitY = orbitY * 70.0f + 200.0f;
        orbitX = dc::sdk::njSin(angle) * (radius * 70.0f) + 320.0f;
        scale = (radius * 0.2f + 0.2f) * 1.1111111640930176f;
        if (item == g_titleMenuSelection)
            orb = &titleMenuOrbRectangles[0];
        position.x = scale * 10.0f + orbitX;
        position.y = scale * 15.0f + orbitY;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        float depth;
        position.z = depth = -1.8f + scale * 0.001f;
#endif
        DrawScaledTitleSprite(orb, position, 7, scale);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        position.z = 1.4000000953674316f;
#else
        position.z = depth + 0.001f;
#endif
        DrawScaledTitleSprite(&titleMenuLabelRectangles[item], position, 7, scale);
        ++item;
    } while (item < count);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleMenu(void *) {
    Vector3 position;
    position.x = 160.0f;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    position.y = 59.0f;
    position.z = 1.2f;
#else
    position.y = 59.0f;
    position.z = -1.8f;
#endif
    DrawScaledTitleSprite(&titleMenuHeadingRectangles[0], position, 7, 1.0f);
    position.x = 480.0f;
    DrawScaledTitleSprite(&titleMenuHeadingRectangles[1], position, 7, 1.0f);
    DrawTitleMenuWheel();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (g_titleMenuSelection == 1 && !HasTitleContinueSave())
        DrawTitleInfoBar(3, -1);
    else
        DrawTitleInfoBar(g_titleMenuSelection, -1);
#else
    static const std::int32_t captions[5] = {0, 1, 13, 15, 2};
    if (g_titleMenuSelection == 1 && !HasTitleContinueSave())
        DrawTitleInfoBar(3, -1);
    else {
        switch (g_titleMenuSelection) {
        case 2:
            DrawTitleInfoBar(14, 13);
            break;
        case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
            DrawTitleInfoBar(16, 15);
#else
            DrawTitleInfoBar(15, -1);
#endif
            break;
        default:
            DrawTitleInfoBar(captions[g_titleMenuSelection], -1);
            break;
        }
    }
#endif
    DrawTitleBackgroundAndButtons(UINT32_MAX);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ApplyTitleMenuOptions(std::int32_t) {
    SetNormalTriggerMapping(titleOptionValues[TitleOptionTrigger] == 0);
    SetSystemAudioOutputMode(titleOptionValues[TitleOptionAudio]);
    ApplyS2DialogueMode(static_cast<std::uint8_t>(titleOptionValues[TitleOptionDialogue]));
    ApplyS2ControlMode(titleOptionValues[TitleOptionControl]);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void TitleUnusedNullsub() {
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawScaledTitleSprite(const TitleTextureRectangle *rectangle, const Vector3 &position, std::int32_t texture, float scale) {
    std::int32_t width = titleTextureDimensions[texture][0];
    std::int32_t height = titleTextureDimensions[texture][1];
    InitializeTitlePacket(titleSpritePacket);
    titleSpritePacket.quad.flags |= 0x400U;
    if (rectangle) {
        titleSpritePacket.uv[0] = static_cast<float>(rectangle->left) * 0.001f;
        titleSpritePacket.uv[1] = static_cast<float>(rectangle->top) * 0.001f;
        titleSpritePacket.uv[2] = static_cast<float>(rectangle->right) * 0.001f;
        titleSpritePacket.uv[3] = static_cast<float>(rectangle->bottom) * 0.001f;
        width = static_cast<std::int32_t>(static_cast<float>(rectangle->right - rectangle->left) * 0.001f * static_cast<float>(width));
        height = static_cast<std::int32_t>(static_cast<float>(rectangle->bottom - rectangle->top) * 0.001f * static_cast<float>(height));
    }
    AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, static_cast<std::int32_t>(position.x), static_cast<std::int32_t>(position.y),
        static_cast<std::int32_t>(static_cast<float>(width) * scale), static_cast<std::int32_t>(static_cast<float>(height) * scale));
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[texture], position.z);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleMenuBackground() {
    InitializeTitlePacket(titleSpritePacket);
    titleSpritePacket.quad.flags |= 0x400U;
    AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, 320, 240, 640, 640);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const float depth = 1.1f;
#else
    const float depth = -1.9f;
#endif
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[titleMenuBackgroundTexture], depth);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleControllerIcons() {
    for (std::int32_t icon = 0; icon < 3; ++icon) {
        const float u = static_cast<float>(icon & 1) * 0.5f;
        const float v = static_cast<float>((icon & 2) >> 1) * 0.5f;
        InitializeTitlePacket(titleSpritePacket);
        titleSpritePacket.quad.flags |= 0x400U;
        AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, 485 + icon * 48, 54, 32, 32);
        titleSpritePacket.uv[0] = u;
        titleSpritePacket.uv[1] = v;
        titleSpritePacket.uv[2] = u + 0.5f;
        titleSpritePacket.uv[3] = v + 0.5f;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        const float depth = 1.3000000715255737f;
#else
        const float depth = -1.6999999284744263f;
#endif
        DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[titleControllerIconsTexture], depth);
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleInfoLine(float y, std::int32_t line) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    const std::int32_t page = line / 17;
    line -= page * 17;
#endif
    const float bottom = static_cast<float>(17 - line) * 30.0f * 0.001953125f;
    const float top = static_cast<float>(16 - line) * 30.0f * 0.001953125f;
    InitializeTitlePacket(titleSpritePacket);
    titleSpritePacket.quad.flags |= 0x400U;
    AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, 320, static_cast<std::int32_t>(y), 512, 30);
    titleSpritePacket.uv[0] = 0.0f;
    titleSpritePacket.uv[1] = top;
    titleSpritePacket.uv[2] = 1.0f;
    titleSpritePacket.uv[3] = bottom;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[11], 1.4000000953674316f);
#else
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[page + 14], -1.5999999046325684f);
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleInfoBar(std::int32_t line, std::int32_t secondaryLine) {
    float y = 415.0f;
    if (secondaryLine >= 0) {
        void (*drawLine)(float, std::int32_t) = DrawTitleInfoLine;
        drawLine(400.0f, secondaryLine);
        y = 430.0f;
    }
    DrawTitleInfoLine(y, line);
    InitializeTitlePacket(titleSpritePacket);
    titleSpritePacket.quad.flags |= 0x400U;
    AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, 320, 415, 512, 128);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[titleInfoBarTexture], 1.2f);
#else
    DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[titleInfoBarTexture], -1.8f);
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleBackgroundAndButtons(std::uint32_t flags) {
    if (flags & 1U)
        DrawTitleMenuBackground();
    if (flags & 2U)
        DrawTitleControllerIcons();
}
#endif

// @verified - d
void ResetTitleMenuState() {
    titleOptionValues[TitleOptionDialogue] = GetS2DialogueMode();
    titleOptionValues[TitleOptionAudio] = GetSystemAudioOutputMode();
    titleOptionValues[TitleOptionTrigger] = GetNormalTriggerMapping() == 0;
    titleOptionValues[TitleOptionControl] = GetS2ControlMode();
    SetTitleLogoPresent();
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleOptionSprite(std::int32_t texture, std::int32_t rectangle, const Vector3 &position) {
    const std::int32_t table = texture - 8;
    static const TitleTextureRectangle *const optionRectangleSets[2] = {titleOptionPanelRectangles, titleOptionLabelRectangles};
    DrawScaledTitleSprite(&optionRectangleSets[table][rectangle], position, texture, 1.0f);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const float kTitleOptionSpriteDepth = 1.2f, kTitleOptionLabelDepth = 1.4000000953674316f;
#else
static const float kTitleOptionSpriteDepth = -1.8f, kTitleOptionLabelDepth = -1.5999999046325684f;
#endif

void DrawTitleOptionValue(const std::int16_t *labels, std::int32_t value, float y) {
    Vector3 position;
    position.y = y;
    value &= 1;
    titleOptionChoiceCursor = &titleOptionChoiceStyles[value * 2];
    for (std::int32_t choice = 0; choice < 2; ++choice) {
        position.z = kTitleOptionSpriteDepth;
        position.x = static_cast<float>(titleOptionArrowPositions[choice]);
        DrawTitleOptionSprite(8, titleOptionChoiceCursor->arrow, position);
        position.x = static_cast<float>(choice * 210 + 310);
        DrawTitleOptionSprite(8, titleOptionChoiceCursor->panel, position);
        position.z = kTitleOptionLabelDepth;
        const std::int16_t &label = labels[choice];
        DrawTitleOptionSprite(9, label, position);
        ++titleOptionChoiceCursor;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleOptions(void *) {
#if SHENMUE_DC_MODS
    if (ModsMenu_IsOpen()) {
        DrawTitleBackgroundAndButtons(1);
        ModsMenu_Draw();
        return;
    }
#endif
    Vector3 position;
    position.x = 160.0f;
    position.y = 59.0f;
    position.z = kTitleOptionSpriteDepth;
    DrawTitleOptionSprite(8, 0, position);
    position.x = 480.0f;
    DrawTitleOptionSprite(8, 1, position);
    for (std::int32_t option = 0; option < 4; ++option) {
        position.x = 130.0f;
        position.z = kTitleOptionSpriteDepth;
        std::int32_t sprite = 3;
        if (option == titleOptionsSelection)
            sprite = 2;
        position.y = static_cast<float>(option * 45 + 140);
        DrawTitleOptionSprite(8, sprite, position);
        position.z = kTitleOptionLabelDepth;
        DrawTitleOptionSprite(9, titleOptionLabels[option].rectangle, position);
    }
#if SHENMUE_DC_MODS
    position.x = 130.0f;
    position.y = 320.0f;
    position.z = kTitleOptionSpriteDepth;
    DrawTitleOptionSprite(8, titleOptionsSelection == kTitleLastOption ? 2 : 3, position);
    ModsMenu_DrawEntryLabel(130.0f, 320.0f);
#endif
    position.x = 415.0f;
    position.y = 140.0f;
    position.z = kTitleOptionSpriteDepth;
    DrawTitleOptionSprite(8, 6, position);
    position.z = kTitleOptionLabelDepth;
    DrawTitleOptionSprite(9, titleOptionDialogueLabels[titleOptionValues[TitleOptionDialogue]], position);
    position.z = kTitleOptionSpriteDepth;
    position.x = 300.0f;
    DrawTitleOptionSprite(8, 7, position);
    position.x = 525.0f;
    DrawTitleOptionSprite(8, 8, position);
    for (std::int32_t option = 1; option < 4; ++option)
        DrawTitleOptionValue(titleOptionValueLabels[option - 1], titleOptionValues[option], static_cast<float>(option * 45 + 140));
#if SHENMUE_DC_MODS
    if (titleOptionsSelection == kTitleLastOption) {
        ModsMenu_DrawEntryHelp(320.0f, 415.0f);
        InitializeTitlePacket(titleSpritePacket);
        titleSpritePacket.quad.flags |= 0x400U;
        AdjustScreenAspectRatio(titleSpritePacket.quad, HorizontalStretch, 320, 415, 512, 128);
        DrawLegacySpritePacket(titleSpritePacket, titleSpriteTextures[titleInfoBarTexture], kTitleOptionSpriteDepth);
        DrawTitleBackgroundAndButtons(UINT32_MAX);
        return;
    }
#endif
    const std::int8_t *information;
    std::int32_t index;
    if (!titleOptionsSelection) {
        information = titleOptionDialogueInfo[0];
        index = titleOptionValues[TitleOptionDialogue];
    } else {
        information = titleOptionItemInfo[0];
        index = titleOptionsSelection;
    }
    std::int32_t first = information[index * 2];
    ++information;
    DrawTitleInfoBar(first, information[index * 2]);
    DrawTitleBackgroundAndButtons(UINT32_MAX);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleMissingContinue(void *data) {
    SetTitleWarningLogo(11, 0);
    DrawTitleMenu(data);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void DrawTitleNewGameConfirmation(void *) {
    DrawTitleBackgroundAndButtons(1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void SetTitleWarningSelection(std::int32_t selection) {
    if (selection >= 0) {
        titleWarningUsesLogoParameters = 1;
        titleWarningLogoParameters[1] = static_cast<std::uint8_t>(selection);
    } else {
        titleWarningUsesLogoParameters = 0;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static void BindTitleWarningDecorationSprites(std::int32_t texture) {
    BindTempSprite(texture, 1, kTitleWarningDecorationSlot, titleWarningDecorationRectangles);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void LoadTitleWarningLogo(TitleWarningTaskData *data, std::int32_t texture, std::int32_t x, std::int32_t y) {
    if (data->textureIndex != texture) {
        if (data->textureIndex >= 0) {
            FreeTempSprites(data->textureIndex);
            data->textureIndex = -1;
            return;
        }
        if (AllocateTempSprites(texture) != 1)
            return;
        BindTitleWarningDecorationSprites(texture);
    }
    data->textureIndex = texture;
    DrawTempSpriteSlot(static_cast<std::uint32_t>(texture) << 16, (static_cast<std::uint32_t>(x) << 16) | static_cast<std::uint32_t>(y), 13.0f, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
static void DrawTitleWarningDecorations(std::int32_t logo, const std::uint8_t *parameters) {
    switch (logo) {
    case 28:
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | (parameters[2] + 10U), 0x12e00dcU, 14.0f, 0);
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | (parameters[3] + 1U), 0x1d900dcU, 14.0f, 0);
        break;
    case 36:
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | parameters[5], 0x13100bfU, 14.0f, 0);
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | parameters[6], 0x0ee0110U, 14.0f, 0);
        break;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    case 33:
#if defined(SHENMUE_TARGET_S2_DC_JP_1001)
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | parameters[5], 0x01150135U, 14.0f, 0);
#elif defined(SHENMUE_TARGET_S2_DC_EU)
    {
        std::int32_t offsetX, offsetY;
        switch (GetGameLanguage()) {
        case 1:
            offsetX = -18;
            offsetY = 9;
            break;
        case 2:
            offsetX = 53;
            offsetY = 15;
            break;
        case 3:
            offsetX = -11;
            offsetY = 9;
            break;
        default:
            offsetX = 95;
            offsetY = 15;
            break;
        }
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | parameters[5],
            ((0x140 - offsetX) << 16) | (0x143 - offsetY), 14.0f, 0);
    }
#else
        DrawTempSpriteSlot((static_cast<std::uint32_t>(kTitleWarningDecorationSlot) << 16) | parameters[5], 0x00e10134U, 14.0f, 0);
#endif
        break;
#endif
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static void DrawTitleWarningSelections(std::int32_t index) {
    static const std::int32_t *warningSelection;
    warningSelection = titleWarningSelections[index];
    DrawTempSpriteSlot((static_cast<std::uint32_t>(warningSelection[0]) << 16) | warningSelection[1], 0x00e600a2U, 13.0f, 16);
    warningSelection += 2;
    DrawTempSpriteSlot((static_cast<std::uint32_t>(warningSelection[0]) << 16) | warningSelection[1], 0x019a00a2U, 13.0f, 16);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static void DrawTitleWarningLogo(TitleWarningTaskData *data, std::int32_t logo, const std::uint8_t *parameters) {
    std::int16_t *entry = titleWarningLogos[logo];
    if (entry[0] < 0)
        return;
    LoadTitleWarningLogo(data, entry[1], 320, titleWarningLogoY[entry[0]]);
    if (!parameters)
        return;
    DrawTitleWarningDecorations(logo, parameters);
    if (entry[0] == 3)
        DrawTitleWarningSelections(parameters[1]);
}

void SubmitTitleWarningLogo(void *) {
    TitleWarningTaskData *const data = static_cast<TitleWarningTaskData *>(HLib::GetTaskParameter(titleWarningTask));
    if (titleWarningUsesLogoParameters)
        DrawTitleWarningLogo(data, titleWarningLogo, titleWarningLogoParameters);
    else
        DrawTitleWarningLogo(data, titleWarningLogo, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void InitTitleWarningTaskData(TitleWarningTaskData *data) {
    data->textureIndex = -1;
}
#endif

struct TitleWarningLogoParameters {
    std::uint8_t values[sizeof(titleWarningLogoParameters)];
};

// @verified - d
void SetTitleWarningLogo(std::int32_t logo, const void *parameters) {
    if (logo >= static_cast<std::int32_t>(sizeof(titleWarningLogos) / sizeof(titleWarningLogos[0])))
        logo = 0;
    titleWarningLogo = logo;
    if (parameters) {
        titleWarningUsesLogoParameters = 1;
        *reinterpret_cast<TitleWarningLogoParameters *>(titleWarningLogoParameters) = *static_cast<const TitleWarningLogoParameters *>(parameters);
    } else
        titleWarningUsesLogoParameters = 0;
}

// @verified - d
void InitializeTitleCommonTempSprites() {
    if (AllocateTempSprites(0) == 1) {
        BindTempSprite(0, 0, kTitleCommonSpriteSlot, titleCommonTempRectangles);
        BindTempSprite(0, 1, kTitleCommonSpriteSlot + 1, titleCommonTempRectangles);
    }
}

// @verified - d
void FreeTitleWarningResources() {
    ReleaseBorrowedLegacySpriteSlot(kTitleCommonSpriteSlot + 1);
    ReleaseBorrowedLegacySpriteSlot(kTitleCommonSpriteSlot);
    FreeTempSprites(0);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
TitleWarningTaskData *GetTitleWarningTaskData() {
    return static_cast<TitleWarningTaskData *>(HLib::GetTaskParameter(titleWarningTask));
}
#endif

} // namespace s2
} // namespace shenmue

#endif
