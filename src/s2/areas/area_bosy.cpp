#include "s2/areas/area_bosy.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/door.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/seqp_event.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include <cstring>
namespace shenmue::s2::areas {
namespace {
constexpr shen_name event{SHEN_NAME(EVNT)}, ryo{SHEN_NAME(RYO_)}, syuei{SHEN_NAME(SYE_)}, base{SHEN_NAME(BASE)}, prop{SHEN_NAME(a043)};
constexpr shen_name names[]{ryo, syuei, shen_name{0xffffffffU}};
struct BoutWork {
    CompiledSequenceWork *sequence;
    HLib::Task *self;
    std::int32_t active, phase;
    std::byte reserved18[8];
    std::int32_t motions[16];
    EventReadCharactersWork *characters;
    std::int32_t argument, reserved6c;
};
struct AuthorWork {
    HLib::Task *self;
    std::uint32_t reserved08;
    shen_name command;
    std::uint16_t phase;
    std::byte reserved12[6];
};
static_assert(sizeof(BoutWork) == 0x70 && offsetof(BoutWork, characters) == 0x60);
static_assert(sizeof(AuthorWork) == 0x18 && offsetof(AuthorWork, phase) == 0x10);
std::uint64_t initializationState[8]{};
void Sequence_Callback(void *);
void Fight_Callback(void *);
void Author_Callback(void *);
void AuthorFrame_Callback(void *);
void Bout_Callback(void *);
std::int64_t NextBattleDialogue(void *);
std::int32_t ReadCounter(CompiledSequenceWork *work) {
    std::int32_t value;
    std::memcpy(&value, reinterpret_cast<std::byte *>(work) + 0x1d0, 4);
    return value;
}
void WriteCounter(CompiledSequenceWork *work, std::int32_t value) {
    std::memcpy(reinterpret_cast<std::byte *>(work) + 0x1d0, &value, 4);
}
std::uint32_t ReadDialogueId(CompiledSequenceWork *work) {
    std::uint32_t value;
    std::memcpy(&value, reinterpret_cast<std::byte *>(work) + 0x248, 4);
    return value;
}
void WriteDialogueId(CompiledSequenceWork *work, std::uint32_t value) {
    std::memcpy(reinterpret_cast<std::byte *>(work) + 0x248, &value, 4);
}
void Transition(CompiledSequenceWork *work, std::uint16_t mode) {
    work->previousMode = work->mode;
    work->mode = mode;
    work->continueAfterWait = 1;
    work->continueLoop = 1;
}
void Wait(CompiledSequenceWork *work, std::uint16_t mode, std::uint16_t next, std::int32_t delay, std::int32_t continueAfter) {
    work->mode = mode;
    work->nextMode = next;
    work->delay = delay;
    work->continueAfterWait = continueAfter;
}

#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 0
void BosyEntry(void *data) {
    AreaBOSYMain(data);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
Vector3 wbsrSmokePositions[2] = {{341.24029541015625f, 128.0225067138672f, 275.2820129394531f}, {330.6080017089844f, 128.00750732421875f, 275.2528991699219f}};
unsigned int wbsrSmokeEffects[2];
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 2
const shen_name bosyReadCharacters[] = {BOSY_RYO, BOSY_SYE, 0xffffffffU};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 1
void QueueAuthor(shen_name command) {
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Author_Callback, 4, 11, sizeof(AuthorWork), TASK_EVNT);
    AuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->self = task;
    work->phase = 1;
    work->command = command;
    BosyDisablePlayer();

#else

    auto *task = HLib::EnqueueTaskWithParameter(Author_Callback, 4, 0x0b, sizeof(AuthorWork), event);
    auto *work = static_cast<AuthorWork *>(HLib::GetTaskParameter(task));
    work->self = task;
    work->phase = 1;
    work->command = command;
    SetPlayerControlEnabled(0);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 1
void Author_Callback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    AuthorWork *work = data;
    switch (work->phase) {
    case 1:
        BosyStartAuthor(work);
        break;
    case 3:
        BosyRetireAuthor(work);
        break;
    }
#else

    auto *work = static_cast<AuthorWork *>(data);
    if (work->phase == 1) {
        auto *task = HLib::EnqueueTaskWithParameter(AuthorFrame_Callback, 4, 0x0b, sizeof(AuthorWork *), event);
        *static_cast<AuthorWork **>(HLib::GetTaskParameter(task)) = work;
        ResetAuthorCharacterForSequence(ryo);
        ResetAuthorCharacterForSequence(syuei);
        EV_EnableCharacterDisplay(prop);
        EV_SetCharaControllerFlags(prop, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(prop, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(prop, false);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(work->command.name));
        work->phase = 2;
    } else if (work->phase == 3)
        HLib::DestroyTask(work->self);

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyStartAuthor(AuthorWork *work) {
    HLibTaskCallback callbacks[3] = {BosyAuthor0Frame, BosyAuthor1Frame, BosyAuthor2Frame};
    int index = 0;
    HLibTask *task;
    AuthorWork **argument;
    switch (work->command) {
    case SHEN_NAME4('A', 'U', '_', '0'):
        index = 0;
        break;
    case SHEN_NAME4('A', 'U', '_', '1'):
        index = 1;
        break;
    case SHEN_NAME4('A', 'U', '_', '2'):
        index = 2;
        break;
    }
    task = FTBL.HLib_EnqueueTaskWithParameter(callbacks[index], 4, 11, sizeof(AuthorWork *), TASK_EVNT);
    argument = FTBL.HLib_GetTaskParameter(task);
    *argument = work;
    BosyPrepareAuthors();
    FTBL.EV_authSceneCtrl(work->command);
    work->phase = 2;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyAuthor0Frame(void *data) {
    AuthorWork **work = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    if ((short)frame == 0)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, frame, frame, frame, frame, frame);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreAuthorCharacters();
        (*work)->phase = 3;
        FTBL.HLib_SetupTimedTask((*work)->self, 30);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyAuthor1Frame(void *data) {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    AuthorWork **work = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    switch (frame) {
    case 0:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        break;
    case 191:
        BosyQueueBlur(BOSY_SYE, 2, 0);
        break;
    case 199:
        BosyQueueBlur(BOSY_SYE, 2, 1);
        break;
    case 202:
        BosyQueueBlur(BOSY_SYE, 2, 0);
        break;
    case 210:
        BosyQueueBlur(BOSY_SYE, 2, 1);
        break;
    case 190:
        BosyQueueBlur(BOSY_RYO, 3, 1);
        break;
    case 171:
        BosyQueueBlur(BOSY_RYO, 3, 0);
        break;
    case 211:
        BosyQueueBlur(BOSY_RYO, 3, 0);
        break;
    case 230:
        BosyQueueBlur(BOSY_RYO, 3, 1);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreAuthorCharacters();
        (*work)->phase = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
#else

    AuthorWork **work = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    if ((short)frame == 0)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, frame, frame, frame, frame, frame);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        RestoreAuthorCharacters();
        (*work)->phase = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyAuthor2Frame(void *data) {
    AuthorWork **work = data;
    short frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == FTBL.EV_authSceneCtrl(-5) - 15)
        FTBL.spmFadeOut(0);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.AddInventoryItem(0x1782, 1, 1);
        FTBL.HLib_SetupTimedTask((*work)->self, 130);
        RestoreAuthorCharacters();
        (*work)->phase = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BosyQueueBlur(shen_name character, short maximum, int direction) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(BosyBlurCallback, 4, 11, sizeof(BosyBlurWork), TASK_EVNT);
    BosyBlurWork *work = FTBL.HLib_GetTaskParameter(task);
    work->character = character;
    work->maximum = maximum;
    work->direction = direction;
    switch (direction) {
    case 0:
        work->frame = 0;
        break;
    case 1:
        work->frame = maximum;
        break;
    }
}
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void BosyBlurCallback(void *data) {
    BosyBlurWork *work = data;
    switch (work->direction) {
    case 0:
        FTBL.figpAssignModeFor(work->character, 1);
        if (work->frame < work->maximum) {
            work->frame++;
            FTBL.figpSetFlagsBlendForBlur(work->character, (unsigned char)work->frame, 1);
        } else
            FTBL.HLib_DestroyCurrentTask();
        break;
    case 1:
        if (work->frame < 1) {
            FTBL.figpSetFlagsBlendForBlur(work->character, (unsigned char)work->frame, 1);
            work->frame--;
        } else {
            FTBL.figpAssignModeFor(work->character, 0);
            FTBL.HLib_DestroyCurrentTask();
        }
        break;
    }
}
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
#define SHENMUE_WBSR_SMOKE_ONLY 1
#include "s2/areas/area_wbsr.cpp"
#undef SHENMUE_WBSR_SMOKE_ONLY
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyDisablePlayer(void) {
    FTBL.SetPlayerControlEnabled(0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyRetireAuthor(AuthorWork *work) {
    FTBL.HLib_DestroyTask(work->self);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyPrepareAuthors(void) {
    BosyPrepareCharacter(BOSY_RYO);
    BosyPrepareCharacter(BOSY_SYE);
    BosyPrepareProp(BOSY_PROP);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void RestoreAuthorCharacters(void)
#else
void RestoreAuthorCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    BosyRestoreCharacter(BOSY_RYO);
    BosyRestoreCharacter(BOSY_SYE);
    BosyRestoreProp(BOSY_PROP);
    FTBL.figpAssignModeFor(BOSY_RYO, 0);
    FTBL.figpAssignModeFor(BOSY_SYE, 0);
#else

    for (auto name : {ryo, syuei}) {
        EV_EnableCharacterDisplay(name);
        EV_SetCharaControllerFlags(name, 1, NpcCharacterControllerState::Enabled);
        mtwkSetExtraFlag(scenFindMotionwork(name), 6, 0);
        EV_SetCharacterAlphaEnabled(name, true);
    }
    EV_EnableCharacterDisplay(prop);
    EV_SetCharaControllerFlags(prop, 1, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(prop, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(prop, 3, NpcCharacterControllerState::Enabled);
    EV_SetCharacterAlphaEnabled(prop, true);
    figpAssignModeFor(ryo, 0);
    figpAssignModeFor(syuei, 0);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void AuthorFrame_Callback(void *data) {
    auto *work = *static_cast<AuthorWork **>(data);
    const auto command = work->command.name;
    const auto frame = static_cast<std::int16_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (command == SHEN_NAME(AU_2)) {
        if (frame == EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 15)
            spmFadeOut();
    } else if (frame == 0)
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    if (command == SHEN_NAME(AU_2)) {
        AddInventoryItem(0x1782, 1, 1);
        HLib::SetupTimedTask(work->self, 130);
        RestoreAuthorCharacters();
        work->phase = 3;
    } else {
        RestoreAuthorCharacters();
        work->phase = 3;
        if (command == SHEN_NAME(AU_0)) {
            HLib::SetupTimedTask(work->self, 30);
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        }
    }
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyPrepareCharacter(shen_name character) {
    float reflector[4] = {1, .3f, .3f, .3f};
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.SetScenarioReflectorBoardValues(character, reflector);
    FTBL.SetRefBoardParamsForCharaById(character, 1);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 0, 8, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(character), 1, 8, 16);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyRestoreCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyPrepareProp(shen_name prop) {
    FTBL.EV_EnableCharacterDisplay(prop);
    FTBL.EV_SetCharaControllerFlags(prop, 1, 0);
    FTBL.EV_SetCharaControllerFlags(prop, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(prop, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 1
void BosyRestoreProp(shen_name prop) {
    FTBL.EV_EnableCharacterDisplay(prop);
    FTBL.EV_SetCharaControllerFlags(prop, 1, 1);
    FTBL.EV_SetCharaControllerFlags(prop, 2, 1);
    FTBL.EV_SetCharaControllerFlags(prop, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharacterAlphaEnabled(prop, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaBOSYMain(void *data)
#else
void AreaBOSYMain(std::uintptr_t parameter)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task;
    BoutWork *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Bout_Callback, 4, 11, sizeof(BoutWork), TASK_EVNT);
    work = FTBL.HLib_GetTaskParameter(task);
    work->self = task;
    work->argument = (int)data;
    work->phase = 0;
    work->field10 = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, bosyReadCharacters);
    BosyInitialize(work);
    EventDebugRegister(3, BosyAbort, work, 36000);
    FTBL.DebugLogToFileRemoved("gw : %x\n", work);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->self);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");

#else

    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    auto *task = HLib::EnqueueTaskWithParameter(Bout_Callback, 4, 0x0b, sizeof(BoutWork), event);
    auto *work = static_cast<BoutWork *>(HLib::GetTaskParameter(task));
    work->self = task;
    work->argument = static_cast<std::int32_t>(parameter);
    work->phase = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, names);
    if (IsFightActive())
        check_dead_status(1);
    work->motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("BOSY"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BOSY"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, base);
    EV_FreeAuthorPak(1, "0032");
    EV_LoadCutsceneFromCurrentScene("0032A000");
    EV_spmBeginSampleExecute();
    EV_LoadAudio("0032A000", 1);
    SetMapControlStatusFlag(0, 1);
    SetWeatherUpdateEnabledTo(1);
    RefreshWeatherForCurrentTime(0);
    UpdateWeather();
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
    EV_EventSetUpHelpIcon_0(20, 0);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 2
void BosyInitialize(BoutWork *work) {
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "BOSY", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BOSY", 0, 0);
    FTBL.CreateEventCharacter(3, 0, BOSY_BASE);
    FTBL.EV_FreeAuthorPak(1, "0032");
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_SetNewSceneIndex();
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("0032A000");
    FTBL.EV_spmBeginSampleExecute(0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_LoadAudio("0032A000", 0);
#else
    FTBL.EV_LoadAudio("0032A000", 1);
#endif
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_EventSetUpHelpIcon_0(20, 0);
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 2
void BosyAbort(void *data) {
    Exit(data);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
void Exit(BoutWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)

    int index = 0;
    EventDebugUnregister(3);
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(BOSY_BASE, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOSY_RYO), 71, 0, 0);
    for (index = 0; work->motions[index]; index++)
        FTBL.DeleteMotion(work->motions[index]);
    FTBL.EV_FreeAuthorPak(0, "0032");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "BOSY", 0, 0);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
#else
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#endif
    FTBL.EV_HLKillOtherHierarchyTask(work->self);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);

#else

    using enum CameraState;
    ET_AT_KillWork(work->characters);
    SetPlayerControlEnabled(0);
    SetCharaKill(base, 1);
    mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
    for (auto *motion = work->motions; *motion; ++motion)
        DeleteMotion(*motion);
    EV_FreeAuthorPak(0, "0032");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("BOSY"), 0);
    ExecuteCleanupFuncForAreaWithCachedScene();
    if (EV_GetShenmueFlag(255))
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 1);
    shenSetClockAndCompassRenderTo(0);
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->self);
    EV_NPC_NewLoadSw(1);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    SetPlayerControlEnabled(1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
void Bout_Callback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    BoutWork *work = data;
    switch (work->phase) {
    case 0:
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BOSY", 0, 0);
        FTBL.LoadBlurModelForCharacter_0(BOSY_RYO, "RYO_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(BOSY_SYE, "SYE_B.MT7", 1);
        work->sequence = ThrCreate(Sequence_Callback, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        work->active = 1;
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->phase = 1;
        break;
    case 1:
        FTBL.SetLoadingBusy();
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->phase = 2;
        break;
    case 2:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->phase = 3;
        }
        break;
    case 3:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->phase = 4;
        break;
    case 4: {
        int i;
        for (i = 0; work->motions[i]; i++)
            FTBL.DeleteMotion(work->motions[i]);
        FTBL.FinishLoading();
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->phase = 5;
        break;
    }
    case 5:
        FTBL.EV_stepSetFlags(38, 0);
        Exit(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->phase);
        FTBL.EventAssertNullsub("./src/et_BoutSyuei.c",
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            361
#else
            367
#endif
        );
        break;
    }

#else

    auto *work = static_cast<BoutWork *>(data);
    switch (work->phase) {
    case 0:
        SetPlayerControlEnabled(0);
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BOSY"), 0);
        LoadBlurModelForCharacter(ryo, "RYO_B.MT7", 1);
        LoadBlurModelForCharacter(syuei, "SYE_B.MT7", 1);
        work->sequence = QueueCompiledSequence(Sequence_Callback, SHEN_NAME(SEQP), work);
        work->active = 1;
        work->phase = 1;
        break;
    case 1:
        work->phase = 2;
        break;
    case 2:
        if (!work->active)
            work->phase = 3;
        break;
    case 3:
        work->phase = 4;
        break;
    case 4:
        for (auto *motion = work->motions; *motion; ++motion)
            DeleteMotion(*motion);
        FinishLoading();
        work->phase = 5;
        break;
    case 5:
        EV_stepSetFlags(0, 38);
        Exit(work);
        break;
    default:
        break;
    }

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
void Sequence_Callback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Thr *thr = data;
    BoutWork *work = ThrGetWork(thr);
    shen_name id = ThrGetId(thr);
    ThrSetDebugId(id);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            if (work->argument == 1)
                ThrChangeSeq(thr, 102, 1);
            else
                ThrChangeSeq(thr, 100, 1);
            ThrChangeSeq(thr, 102, 1);
            break;
        case 100:
            break;
        case 101:
            ThrWaitFrames(thr, 102, 1, 32);
            break;
        case 102:
            QueueAuthor(SHEN_NAME4('A', 'U', '_', '0'));
            ThrWaitAuthor(thr, 103, 0);
            break;
        case 103:
            ThrWaitFrames(thr, 104, 1, 32);
            break;
        case 104:
            ThrMakeChild(thr, Fight_Callback, SHEN_NAME4('B', 'S', 'B', 'T'), work, 0);
            ThrWaitChildExit(thr, 105, 1, 0);
            break;
        case 105:
            ThrChangeSeq(thr, 106, 1);
            break;
        case 106:
            QueueAuthor(SHEN_NAME4('A', 'U', '_', '1'));
            ThrWaitAuthor(thr, 107, 0);
            break;
        case 107:
            ThrWaitFrames(thr, 108, 1, 32);
            break;
        case 108:
            QueueAuthor(SHEN_NAME4('A', 'U', '_', '2'));
            ThrWaitAuthor(thr, 109, 0);
            break;
        case 109:
            ThrWaitFrames(thr, 110, 1, 122);
            break;
        case 110:
            ThrChangeSeq(thr, 111, 1);
            break;
        case 111:
            work->active = 0;
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));

#else

    auto *work = static_cast<CompiledSequenceWork *>(data);
    auto *owner = static_cast<BoutWork *>(work->event);
    work->callbackFlag = 0;
    do {
        work->continueLoop = 0;
        switch (work->mode) {
        case 0:
            Transition(work, 102);
            break;
        case 100:
            return;
        case 101:
            Wait(work, 2, 102, 32, 1);
            return;
        case 102:
            QueueAuthor(SHEN_NAME(AU_0));
            Wait(work, 13, 103, 5, 0);
            SetQteCameraAtTop(1);
            break;
        case 103:
            Wait(work, 2, 104, 32, 1);
            SetQteCameraAtTop(0);
            break;
        case 104: {
            auto *child = QueueCompiledSequence(Fight_Callback, SHEN_NAME(BSBT), owner);
            if (!work->children[0])
                work->children[0] = child;
            child->parent = work;
            child->childSlot = 0;
            child->reference = work->reference + 1;
            work->timer = 0;
            std::uint32_t zero = 0;
            std::memcpy(work->parameters, &zero, 4);
            Wait(work, 10, 105, work->delay, 1);
            work->waitChildIndex = 0;
            break;
        }
        case 105:
            Transition(work, 106);
            break;
        case 106:
            QueueAuthor(SHEN_NAME(AU_1));
            Wait(work, 13, 107, 5, 0);
            break;
        case 107:
            Wait(work, 2, 108, 32, 1);
            return;
        case 108:
            QueueAuthor(SHEN_NAME(AU_2));
            Wait(work, 13, 109, 5, 0);
            break;
        case 109:
            Wait(work, 2, 110, 122, 1);
            return;
        case 110:
            Transition(work, 111);
            break;
        case 111:
            owner->active = 0;
            RetireCompiledSequenceLinks(work);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(work);
            break;
        }
    } while (work->continueLoop);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
void Fight_Callback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Thr *thr = data;
    int *counter = ThrGetBuffer1Address(thr, 0), *dialogue = ThrGetBuffer2Address(thr, 0);
    shen_name id = ThrGetId(thr);
    ThrSetDebugId(id);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_EnableCharacterDisplay(BOSY_RYO);
            FTBL.EV_EnableCharacterDisplay(BOSY_SYE);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100: {
            int slot;
            *counter = 0;
            FTBL.shenStartFGST(10, 10, 0, 0);
            FTBL.vfmDispatchControl(2, 0, "BOSY", 1);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(BOSY_RYO), 0, 0, 0, 0, 0);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(BOSY_SYE), 0, 1, 1, 20000, 15);
            FTBL.vfCopyPosFromEntity(0, 0, 336, 269.7f, 5);
            FTBL.vfmQueueFightStart(2, 99, 1, 0, 180);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EV_SetCharacterAlphaEnabled(BOSY_SYE, 0);
#endif
            FTBL.AllocateVCDS_2(11, 64, BOSY_RYO, 0, 10, 100, 0);
            FTBL.AllocateVCDS_2(10, 70, BOSY_RYO, 0, 20, 100, 0);
            slot = FTBL.AllocateVCDS_13(12, 0xffff, BOSY_RYO, 0, 240, 100, 1);
            FTBL.AssignNextTaskInQueueByDepth(slot, NextBattleDialogue);
            ThrChangeSeq(thr, 101, 1);
            break;
        }
        case 101:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            else {
                if (*counter > 900) {
                    if (((int (*)(void))FTBL.GetFightResult)() > 30) {
                        FTBL.check_dead_status(1);
                        ThrChangeSeq(thr, 12, 1);
                        break;
                    }
                }
                if (*counter >
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    1800
#else
                    1350
#endif
                ) {
                    *dialogue = FTBL.AllocateVCDS_6(0, 59, 0, 0, 100, 1, 0);
                    ThrChangeSeq(thr, 102, 1);
                } else
                    ++*counter;
            }
            break;
        case 102:
            if (FTBL.GetCameraDialogueFlags(*dialogue)) {
                FTBL.SetFlagForTaskData();
                FTBL.EV_SetCinemaBarVisibility(1, 5);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                FTBL.EV_vfBattleUtil(3, 4, 1);
#endif
                FTBL.GetFightOpponentCharacter(1);
                ThrChangeSeq(thr, 103, 1);
            }
            break;
        case 103:
            if (!FTBL.IsFightActive()) {
                FTBL.EV_SetCinemaBarVisibility(0, 5);
                ThrChangeSeq(thr, 104, 1);
            } else if (*counter > 2100) {
                FTBL.EV_SetCinemaBarVisibility(0, 5);
                FTBL.check_dead_status(1);
                ThrChangeSeq(thr, 12, 1);
            } else
                ++*counter;
            break;
        case 12:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(thr, 104, 1);
            break;
        case 104:
            FTBL.SetScreenFilmFade(5, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFade(thr, 105, 1);
            break;
        case 105:
            FTBL.figpAssignModeFor(BOSY_RYO, 0);
            FTBL.figpAssignModeFor(BOSY_SYE, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));

#else

    auto *work = static_cast<CompiledSequenceWork *>(data);
    work->callbackFlag = 0;
    do {
        work->continueLoop = 0;
        switch (work->mode) {
        case 0:
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EV_EnableCharacterDisplay(ryo);
            EV_EnableCharacterDisplay(syuei);
            Transition(work, 100);
            break;
        case 12:
            if (!IsFightActive())
                Transition(work, 104);
            break;
        case 100: {
            WriteCounter(work, 0);
            shenStartFGST(10, 10, 0, 0);
            vfmDispatchControl(FightControlOp::Package, shen_name{}, reinterpret_cast<std::uintptr_t>("BOSY"), 1);
            shenInitFightData(ctrlGetScenarioChara(ryo), nullptr, 0, 0, 0, 0);
            shenInitFightData(ctrlGetScenarioChara(syuei), nullptr, 1, 1, 20000, 15);
            vfCopyPosFromEntity(0, nullptr, 336, 269.7f, 5);
            vfmQueueFightStart(2, 99, 1, 0, 180);
            EV_SetCharacterAlphaEnabled(syuei, false);
            AllocateBattleDialogueCondition12(11, 64, ryo, shen_name{}, 10, 100, 0);
            AllocateBattleDialogueCondition12(10, 70, ryo, shen_name{}, 20, 100, 0);
            const auto id = AllocateBattleDialogueCondition15(12, -1, ryo, shen_name{}, 240, 100, 1);
            AssignBattleDialogueCallback(id, NextBattleDialogue);
            Transition(work, 101);
            break;
        }
        case 101:
            if (!IsFightActive()) {
                Transition(work, 104);
                break;
            }
            if (ReadCounter(work) > 900 && GetFightCounterHighWord() > 30) {
                check_dead_status(1);
                Transition(work, 12);
                break;
            }
            if (ReadCounter(work) > 1350) {
                WriteDialogueId(work, AllocatePeriodicBattleDialogue(0, 59, shen_name{}, shen_name{}, 1, 100, 0));
                Transition(work, 102);
                break;
            }
            WriteCounter(work, ReadCounter(work) + 1);
            break;
        case 102:
            if (!GetBattleDialogueCompletionCount(ReadDialogueId(work)))
                break;
            BeginFightDialogueRetirement();
            EV_SetCinemaBarVisibility(FilmControlFlag::Show, 5);
            EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{4}, 1);
            SetFightFlag400000(1);
            SetQteCameraAtTop(1);
            Transition(work, 103);
            break;
        case 103:
            if (IsFightActive()) {
                if (ReadCounter(work) <= 2100) {
                    WriteCounter(work, ReadCounter(work) + 1);
                    break;
                }
                EV_SetCinemaBarVisibility(FilmControlFlag::Hide, 5);
                check_dead_status(1);
                Transition(work, 12);
            } else {
                EV_SetCinemaBarVisibility(FilmControlFlag::Hide, 5);
                Transition(work, 104);
            }
            break;
        case 104:
            SetQteCameraAtTop(0);
            SetScreenFilmFade(5, 0, 0, 0, 0, 255, 0, 0, 0);
            Wait(work, 11, 105, 2, 1);
            break;
        case 105:
            figpAssignModeFor(ryo, 0);
            figpAssignModeFor(syuei, 0);
            RetireCompiledSequenceLinks(work);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(work);
            break;
        }
    } while (work->continueLoop);

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BOSY_PART == 2
int BosyCycleDialogue(const short *dialogues, unsigned short *index, int count) {
    int value = dialogues[*index];
    if (++*index >= count)
        *index = 0;
    return value;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BOSY_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
int NextBattleDialogue(void *data)
#else
std::int64_t NextBattleDialogue(void *data)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    short ids[] = {174, 175, 176};
    return BosyCycleDialogue(ids, data, 3);
#else

    auto *index = static_cast<std::uint16_t *>(data);
    constexpr std::int16_t ids[]{174, 175, 176};
    const auto result = ids[*index];
    if (++*index >= 3)
        *index = 0;
    return result;

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaBOSYInit() {
    for (auto &value : initializationState)
        value = 0;
}
const ScriptAreaDefinition areaBOSYScriptDefinition{.areaId = SHEN_NAME(BOSY), .field04 = 0, .init = AreaBOSYInit, .main = AreaBOSYMain};
} // namespace shenmue::s2::areas
#endif
