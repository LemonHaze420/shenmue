#include "s2/areas/area_bt40.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_bt40_data.hpp"
#if SHENMUE_BT40_PART == 2
static const shen_name *bt40AdmittedCharacters;
static int *bt40Completion;
#endif
#else
#include "s2/pause.hpp"
#include "s2/areas/area_bt40_data.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <bit>
#include <cstring>
namespace shenmue::s2 {
namespace bt40 {
// @verified - p: PC nullsub_0 occupies the event-table slot of DC SetLoadingBusy.
void LoadingBusyNullsub() {
}
const shen_name *admittedCharacters{};
std::int32_t *completion{};
struct AuthorWork {
    HLib::Task *task;
    std::uint32_t reserved08;
    shen_name command;
    std::uint16_t phase;
    std::byte reserved12[6];
};
static_assert(sizeof(AuthorWork) == 0x18);
void NormalSequence(void *);
void ChallengeSequence(void *);
void FightSequence(void *);
void AuthorCallback(void *);
void AuthorFrame(void *parameter);

void Wait(CompiledSequenceWork &w, std::uint16_t mode, std::uint16_t next, int delay) {
    w.mode = mode;
    w.nextMode = next;
    w.continueAfterWait = 1;
    w.delay = delay;
}
void Transition(CompiledSequenceWork &w, std::uint16_t next) {
    w.previousMode = w.mode;
    w.mode = next;
    w.continueAfterWait = w.continueLoop = 1;
}
void SetAuthorCharacters(bool restore, shen_name command) {
    if (!restore) {
        EnsureScenarioCharacterDraw(ryo);
        EnableScenarioCharacterDisplay(ryo);
        EV_SetCharaControllerFlags(ryo, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(ryo, 3, NpcCharacterControllerState::Disabled);
    } else
        EnableScenarioCharacterDisplay(ryo);
    mtwkSetExtraFlag(scenFindMotionwork(ryo), 6, restore ? 0 : 2);
    EV_SetCharacterAlphaEnabled(ryo, restore);
    for (auto name : {SHEN_NAME(aa97), SHEN_NAME(aa98)}) {
        if (restore)
            DisableScenarioCharacterDisplay(name);
        else
            EnableScenarioCharacterDisplay(name);
        EV_SetCharaControllerFlags(name, 1, restore ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
        if (restore)
            EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Enabled);
        EV_SetCharaControllerFlags(name, 3, restore ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(name, restore);
    }
    const shen_name *list = command.name == SHEN_NAME(AU_0) ? characters + 1 : command.name == SHEN_NAME(AU_1) ? challengeCharacters + 1 : nullptr;
    if (list)
        for (; list->name != 0xffffffffU; ++list) {
            if (!restore)
                EnsureScenarioCharacterDraw(*list);
            EnableScenarioCharacterDisplay(*list);
            if (!restore) {
                EV_SetCharaControllerFlags(*list, 1, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(*list, 3, NpcCharacterControllerState::Disabled);
            }
            mtwkSetExtraFlag(scenFindMotionwork(*list), 6, restore ? 0 : 2);
            EV_SetCharacterAlphaEnabled(*list, restore);
        }
}
void BattleSetup() {
    EV_LoadAudio("0340A000", 1);
    EV_spmBeginSampleExecute();
    DisableScenarioCharacterDisplay(SHEN_NAME(aa97));
    DisableScenarioCharacterDisplay(SHEN_NAME(aa98));
    for (int i = 0; i < 7; ++i)
        EV_AT_SetPos(characters[i], EventTransformFlags::World | EventTransformFlags::AllAxes, battlePositions[i]);
    for (int i = 0; i < 7; ++i)
        EV_AT_SetAngY(characters[i], EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, battleYaw[i], 0});
    for (int i = 0; i < 7; ++i)
        mtwkRequestMotion(scenFindMotionwork(characters[i]), i == 1 ? 0x29c1U : 306U, MotionRegion::LowerBody);
    for (int i = 0; i < 7; ++i)
        mtwkSetRegionFlag(scenFindMotionwork(characters[i]), 71, 0, MotionRegion::LowerBody);
    EVS_LoopCamera(9001, shen_name{0xffffffffU}, shen_name{0xffffffffU});
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    for (int i = 0; i < 7; ++i)
        if (i != 1)
            EnableScenarioCharacterDisplay(characters[i]);
    DisableScenarioCharacterDisplay(joy);
    ToggleScenarioCharacterFlag(joy);
    EV_SetObjectFlagByIndex(1, 0);
}
void BeginBattle(Bt40BoutWork &owner, CompiledSequenceWork &w) {
    shenStartFGST(10, 10, 0, 0);
    vfmDispatchControl(FightControlOp::Package, {}, reinterpret_cast<std::uintptr_t>("BT40"), 1);
    const auto playerHp = static_cast<std::uint16_t>(owner.retries < 3 ? 330 : 30 * ((owner.retries > 12 ? 12 : owner.retries) + 9));
    shenInitFightData(ctrlGetCharaByName(ryo), nullptr, 0, 0, playerHp, 0);
    constexpr int hp[]{80, 100, 80, 140, 100};
    constexpr std::uint8_t styles[]{34, 35, 36, 38, 37};
    for (int i = 0; i < 5; ++i)
        shenInitFightData(
            ctrlGetCharaByName(characters[i + 2]), nullptr, 1, 1, static_cast<std::uint16_t>(difficultyScale[owner.difficulty] * hp[i]), styles[i]);
    for (int i = 0; i < 5; ++i)
        vfUpdateFlagsFor(ctrlGetCharaByName(characters[i + 2]), 0, 0x8000000U, difficultyFlags[owner.difficulty]);
    EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x800}, 1);
    std::int32_t zero = 0;
    std::memcpy(reinterpret_cast<std::byte *>(&w) + 0x1d0, &zero, 4);
    SetScreenFilmFade(10, 255, 0, 0, 0, 0, 0, 0, 0);
    Wait(w, 2, 101, 30);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 0
void Bt40EventEntry(int parameter) {
    FTBL.DebugLogToFileRemoved("select : %d\n", parameter);
    BT40_event_function(parameter);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 1
void QueueAuthor(shen_name command) {
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(AuthorCallback, 4, 11, sizeof(Bt40AuthorWork), TASK_EVNT);
    Bt40AuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->command = command;
    work->phase = 1;
    Bt40AuthorSetup(work);

#else

    auto *task = HLib::EnqueueTaskWithParameter(AuthorCallback, 4, 0x0b, sizeof(AuthorWork), AREA_EVENT_TASK);
    auto *w = static_cast<AuthorWork *>(HLib::GetTaskParameter(task));
    w->task = task;
    w->command = command;
    w->phase = 1;
    SetPlayerControlEnabled(0);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 1
void AuthorCallback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Bt40AuthorWork *work = parameter;
    switch (work->phase) {
    case 0:
        break;
    case 1:
        Bt40AuthorStart(work);
        break;
    case 3:
        Bt40AuthorExit(work);
        break;
    }

#else

    auto &w = *static_cast<AuthorWork *>(parameter);
    if (w.phase == 1) {
        auto *task = HLib::EnqueueTaskWithParameter(AuthorFrame, 4, 0x0b, sizeof(AuthorWork *), AREA_EVENT_TASK);
        *static_cast<AuthorWork **>(HLib::GetTaskParameter(task)) = &w;
        EV_spmBeginSampleExecute();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EV_authSceneCtrl(static_cast<AuthSceneCtrl>(w.command.name));
        w.phase = 2;
    } else if (w.phase == 3)
        HLib::DestroyTask(w.task);

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40AuthorStart(Bt40AuthorWork *work) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(AuthorFrame, 4, 11, sizeof(Bt40AuthorWork *), TASK_EVNT);
    *(Bt40AuthorWork **)FTBL.HLib_GetTaskParameter(task) = work;
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_authSceneCtrl(work->command);
    work->phase = 2;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 1
void AuthorFrame(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Bt40AuthorWork **work = parameter;
    int frame = FTBL.EV_authSceneCtrl(-6);
    if (frame == 0)
        Bt40HideAuthorCharacters(work);
    switch ((*work)->command) {
    case BT40_AU0:
        if (frame == FTBL.EV_authSceneCtrl(-5) - 10)
            FTBL.SetScreenFilmFade(10, 0, 0, 0, 0, 255, 0, 0, 0);
        break;
    case BT40_AU1:
        if (frame == 1) {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '9', '7'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '9', '8'));
            FTBL.EV_NPC_NewLoadSw_0(1);
        }
        if (frame == FTBL.EV_authSceneCtrl(-5) - 30)
            FTBL.spmFadeOut(0);
        break;
    }
    if (!FTBL.EV_authSceneCtrl(-1)) {
        (*work)->phase = 3;
        Bt40RestoreAuthorCharacters(work);
        FTBL.HLib_DestroyCurrentEventTask();
    }

#else

    auto &w = **static_cast<AuthorWork **>(parameter);
    const int frame = static_cast<int>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (!frame)
        SetAuthorCharacters(false, w.command);
    if (w.command.name == SHEN_NAME(AU_0)) {
        if (frame == EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 10)
            SetScreenFilmFade(10, 0, 0, 0, 0, 255, 0, 0, 0);
    } else if (w.command.name == SHEN_NAME(AU_1)) {
        if (frame == 1) {
            DisableScenarioCharacterDisplay(SHEN_NAME(aa97));
            DisableScenarioCharacterDisplay(SHEN_NAME(aa98));
            EV_NPC_NewLoadSw(1);
        }
        if (frame == EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - 30)
            spmFadeOut();
    }
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    w.command = SHEN_NAME(AU_0);
    if (GetAuthorFlags())
        SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    w.phase = 3;
    SetAuthorCharacters(true, w.command);
    HLib::DestroyCurrentTask();

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40AuthorSetup(Bt40AuthorWork *work) {
    FTBL.SetPlayerControlEnabled(0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40AuthorExit(Bt40AuthorWork *work) {
    FTBL.HLib_DestroyTask(work->task);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40HideAuthorCharacters(Bt40AuthorWork **work) {
    int i;
    Bt40PrepareAuthorCharacter(BT40_RYO);
    Bt40PrepareAuthorProp(SHEN_NAME4('a', 'a', '9', '7'));
    Bt40PrepareAuthorProp(SHEN_NAME4('a', 'a', '9', '8'));
    switch ((*work)->command) {
    case BT40_AU0:
        i = 0;
        while (bt40AuthorCharacters[i] != -1) {
            Bt40PrepareAuthorCharacter(bt40AuthorCharacters[i]);
            i++;
        }
        break;
    case BT40_AU1:
        i = 0;
        while (bt40AuthorChallengeCharacters[i] != -1) {
            Bt40PrepareAuthorCharacter(bt40AuthorChallengeCharacters[i]);
            i++;
        }
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40RestoreAuthorCharacters(Bt40AuthorWork **work) {
    int i;
    Bt40RestoreAuthorCharacter(BT40_RYO);
    Bt40RestoreAuthorProp(SHEN_NAME4('a', 'a', '9', '7'));
    Bt40RestoreAuthorProp(SHEN_NAME4('a', 'a', '9', '8'));
    switch ((*work)->command) {
    case BT40_AU0:
        i = 0;
        while (bt40AuthorCharacters[i] != -1) {
            Bt40RestoreAuthorCharacter(bt40AuthorCharacters[i]);
            i++;
        }
        break;
    case BT40_AU1:
        i = 0;
        while (bt40AuthorChallengeCharacters[i] != -1) {
            Bt40RestoreAuthorCharacter(bt40AuthorChallengeCharacters[i]);
            i++;
        }
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40PrepareAuthorCharacter(shen_name character) {
    FTBL.EV_EnsureCharacterDraw(character);
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40RestoreAuthorCharacter(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40PrepareAuthorProp(shen_name character) {
    FTBL.EV_EnableCharacterDisplay(character);
    FTBL.EV_SetCharaControllerFlags(character, 1, 0);
    FTBL.EV_SetCharaControllerFlags(character, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 1
void Bt40RestoreAuthorProp(shen_name character) {
    FTBL.EV_DisableCharacterDisplay(character);
    do {
        FTBL.EV_SetCharaControllerFlags(character, 1, 1);
        FTBL.EV_SetCharaControllerFlags(character, 2, 1);
        FTBL.EV_SetCharaControllerFlags(character, 3, 1);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace bt40
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void BT40_event_function(int parameter)
#else
void BT40_event_function(std::uintptr_t parameter)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    HLibTask *task;
    Bt40BoutWork *work;
    FTBL.SetPlayerControlEnabled(0);
    task = FTBL.HLib_EnqueueTaskWithParameter(Bt40BoutCallback, 4, 11, sizeof(Bt40BoutWork), TASK_EVNT);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->phase = 0;
    work->reserved10 = 0;
    work->difficulty = 0;
    work->retries = 0;
    work->lastAdjustment = 0;
    if (parameter < 256) {
        bt40Completion = 0;
        work->mode = parameter;
    } else {
        bt40Completion = (int *)parameter;
        work->mode = 1;
    }
    if (!work->mode)
        bt40AdmittedCharacters = bt40Characters;
    else
        bt40AdmittedCharacters = bt40ChallengeCharacters;
    work->characters = Queue_EVT_AT_ReadChr(work->task, bt40AdmittedCharacters);
    if (work->mode)
        FTBL.SetPlayerGameFlags(22, 0);
    EventDebugRegister(3, (HLibTaskCallback)Bt40DebugExit, work, 36000);
    Bt40Initialize(work);
    FTBL.DebugLogToFileRemoved("gw : %x\n", work);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");

#else

    using namespace bt40;
    SetPlayerControlEnabled(0);
    auto *task = HLib::EnqueueTaskWithParameter(Bt40BoutCallback, 4, 0x0b, sizeof(Bt40BoutWork), AREA_EVENT_TASK);
    auto &w = *static_cast<Bt40BoutWork *>(HLib::GetTaskParameter(task));
    w.task = task;
    w.phase = 0;
    std::uint32_t zero = 0;
    std::memcpy(reinterpret_cast<std::byte *>(&w) + 0x18, &zero, 4);
    w.difficulty = 0;
    w.retries = w.lastAdjustment = 0;
    if (static_cast<std::intptr_t>(parameter) >= 256) {
        completion = reinterpret_cast<std::int32_t *>(parameter);
        w.mode = 1;
    } else {
        completion = nullptr;
        w.mode = static_cast<std::intptr_t>(parameter);
    }
    admittedCharacters = w.mode ? challengeCharacters : characters;
    w.characters = Queue_EVT_AT_ReadChr(task, admittedCharacters);
    if (w.mode)
        SetPlayerGameFlags(static_cast<PlayerGameFlagMode>(22), nullptr);
    w.motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("BT40"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("BT40"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, base);
    EV_FreeAuthorPak(1, "0340");
    if (!w.mode) {
        EV_SetNewSceneIndex();
        EV_LoadCutsceneFromCurrentScene("0340A000");
        LoadBlurModelForCharacter(ryo, "RYO_B.MT7", 1);
        EV_LoadAudio("0340A000", 0);
    }
    SetMapControlStatusFlag(0, 0);
    shenSetClockAndCompassRenderTo(1);
    FinishLoading();

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 2
void Bt40Initialize(Bt40BoutWork *work) {
    work->motions[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "BT40", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "BT40", 0, 0);
    FTBL.CreateEventCharacter(3, 0, BT40_BASE);
    FTBL.EV_FreeAuthorPak(1, "0340");
    if (!work->mode) {
        FTBL.EV_SetNewSceneIndex();
        FTBL.EV_LoadCutsceneFromCurrentScene("0340A000");
        FTBL.LoadBlurModelForCharacter_0(BT40_RYO, "RYO_B.MT7", 1);
        FTBL.EV_LoadAudio("0340A000", 0);
    }
    FTBL.SetMapControlStatusFlag(0, 0);
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.FinishLoading();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 2
void Bt40DebugExit(Bt40BoutWork *work) {
    Exit(work);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace bt40 {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void Exit(Bt40BoutWork *work)
#else
void Exit(Bt40BoutWork &w)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    int mode = work->mode, result = work->result, i;
    EventDebugUnregister(3);
    ET_AT_KillWork(work->characters);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BT40_RYO), 0xf004, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BT40_RYO), 71, 0, 0);
    if (FTBL.DoesScenarioCharacterExist(BT40_JOY)) {
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BT40_JOY), 0xf05f, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BT40_JOY), 71, 0, 0);
    }
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('B', 'T', '4', '0'), 0);
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('0', '0', '0', '0'), 1);
    FTBL.SetScenarioCharacterKillMode(BT40_BASE, 1);
    FTBL.EV_FreeAuthorPak(0, "0340");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "BT40", 0, 0);
    i = 0;
    while (work->motions[i]) {
        FTBL.DeleteMotion((void *)work->motions[i]);
        i++;
    }
    if (!mode)
        FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.FinishLoading();
    FTBL.SetObjectFlagByIndex(1, 1);
    FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    if (mode) {
        if (bt40Completion)
            *bt40Completion = 0;
    } else if (result == 3) {
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.camCtrlSetState(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.EV_NPC_NewLoadSw_0(1);
    } else
        FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('Q', 'F', '3', '9'), 1);

#else

    using enum CameraState;
    const auto mode = w.mode;
    const auto result = w.result;
    ET_AT_KillWork(w.characters);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0xf004, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
    if (DoesScenarioCharacterExist(joy)) {
        mtwkRequestMotion(scenFindMotionwork(joy), 0xf05f, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(joy), 71, 0, MotionRegion::LowerBody);
    }
    flddSetPointFlagOnGrid(SHEN_NAME(BT40), 0);
    flddSetPointFlagOnGrid(SHEN_NAME(0000), 1);
    SetCharaKill(base, 1);
    EV_FreeAuthorPak(0, "0340");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("BT40"), 0);
    for (auto *motion = w.motions; *motion; ++motion)
        DeleteMotion(*motion);
    if (!mode)
        sbtLoadProgram();
    shenSetClockAndCompassRenderTo(0);
    FinishLoading();
    EV_SetObjectFlagByIndex(1, 1);
    EV_lightLoad(SHEN_NAME(0001));
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(w.task);
    if (mode) {
        if (completion)
            *completion = 0;
    } else if (result == 3) {
        EV_spmBeginSampleExecute();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetPlayerControlEnabled(1);
        camCtrlSetState(Init);
        camCtrlSetFovTransitionTo(true);
        EV_NPC_NewLoadSw(1);
    } else
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(QF39), 1);

#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_BT40_PART == 2
void Bt40SetCharacterHidden(shen_name character, int hidden) {
    if (hidden) {
        FTBL.EV_DisableCharacterDisplay(character);
        FTBL.EV_ToggleCharacterFlag(character);
    } else {
        FTBL.EV_EnableCharacterDisplay(character);
        FTBL.EV_EnsureCharacterDraw(character);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace bt40
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
void Bt40BoutCallback(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Bt40BoutWork *work = parameter;
    HLibTaskCallback callback;
    switch (work->phase) {
    case 0:
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->phase = 4;
        break;
    case 4:
        EventDebugCheck(3, 4);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('0', '0', '0', '0'), 0);
        FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('B', 'T', '4', '0'), 1);
        FTBL.SetLoadingBusy();
        if (!work->mode)
            work->sequence = ThrCreate(NormalSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        else
            work->sequence = ThrCreate(ChallengeSequence, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        work->active = 1;
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->phase = 5;
        break;
    case 5:
        if (!work->active) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->phase = 6;
        }
        break;
    case 6:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->phase = 7;
        break;
    case 7:
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->phase = 8;
        break;
    case 8:
        work->phase = 9;
        break;
    case 9:
        Exit(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->phase);
        FTBL.EventAssertNullsub("./src/et_bt40.c", 0x194);
        break;
    }

#else

    using namespace bt40;
    auto &w = *static_cast<Bt40BoutWork *>(parameter);
    switch (w.phase) {
    case 0:
        w.phase = 4;
        break;
    case 4:
        flddSetPointFlagOnGrid(SHEN_NAME(0000), 0);
        flddSetPointFlagOnGrid(SHEN_NAME(BT40), 1);
        LoadingBusyNullsub();
        w.sequence = QueueCompiledSequence(w.mode ? ChallengeSequence : NormalSequence, SHEN_NAME(SEQP), &w);
        w.active = 1;
        w.phase = 5;
        break;
    case 5:
        if (!w.active)
            w.phase = 6;
        break;
    case 6:
        w.phase = 7;
        break;
    case 7:
        w.phase = 8;
        break;
    case 8:
        w.phase = 9;
        break;
    case 9:
        Exit(w);
        break;
    default:
        break;
    }

#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace bt40 {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
void NormalSequence(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Thr *sequence = parameter;
    Bt40BoutWork *work = ThrGetWork(sequence);
    ThrSetDebugId(ThrGetId(sequence));
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            FTBL.SetObjectFlagByIndex(1, 1);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'R', 'E', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '2', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '4', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '8', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', 'A', '_'), 1, 0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'R', 'E', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('K', 'R', 'E', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '2', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '2', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '4', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '4', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '8', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', '8', '_'), 3, 0);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', 'A', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('B', 'F', 'A', '_'), 3, 0);
            } while (0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('K', 'R', 'E', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '2', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '4', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '8', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', 'A', '_')), 1);
            ThrWaitFrames(sequence, 100, 1, 1);
            break;
        case 100:
            FTBL.EV_spmBeginSampleExecute(0);
            ThrWaitFrames(sequence, 101, 1, 1);
            break;
        case 101:
            if (work->retries)
                FTBL.EV_authSceneCtrl(-16);
            QueueAuthor(BT40_AU0);
            ThrWaitFrames(sequence, 102, 1, 1);
            break;
        case 102:
            if (FTBL.EV_authSceneCtrl(-1))
                ThrWaitFrames(sequence, 103, 1, 1);
            break;
        case 103:
            if (!FTBL.EV_authSceneCtrl(-1))
                ThrWaitFrames(sequence, 104, 1, 1);
            break;
        case 104:
            ThrWaitFrames(sequence, 105, 1, 1);
            break;
        case 105:
            ThrMakeChild(sequence, FightSequence, SHEN_NAME4('B', 'S', 'B', 'T'), work, 0);
            ThrWaitChildExit(sequence, 106, 1, 0);
            break;
        case 106:
            if (work->result == 3)
                ThrWaitFrames(sequence, 107, 1, 1);
            else
                ThrChangeSeq(sequence, 0, 1);
            break;
        case 107:
            FTBL.npcLockUnlock(SHEN_NAME4('B', 'F', '2', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('B', 'F', '4', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('B', 'F', '8', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('B', 'F', 'A', '_'));
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('B', 'F', '2', '_'), SHEN_NAME4('Q', '4', '0', '0'), 0, 36408);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('B', 'F', '4', '_'), SHEN_NAME4('Q', '4', '0', '1'), 0, 54613);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('B', 'F', '8', '_'), SHEN_NAME4('Q', '4', '0', '2'), 0, 22755);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('B', 'F', 'A', '_'), SHEN_NAME4('Q', '4', '0', '3'), 0, 12743);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('K', 'R', 'E', '_'), SHEN_NAME4('Q', '4', '0', '4'), 0, 2730);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '2', '_')), 38407, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '4', '_')), 38405, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '8', '_')), 38405, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', 'A', '_')), 38407, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('K', 'R', 'E', '_')), 38407, 0);
            ThrWaitFrames(sequence, 108, 1, 10);
            break;
        case 108:
            QueueAuthor(BT40_AU1);
            ThrWaitFrames(sequence, 109, 1, 1);
            break;
        case 109:
            if (FTBL.EV_authSceneCtrl(-1))
                ThrWaitFrames(sequence, 110, 1, 1);
            break;
        case 110:
            if (!FTBL.EV_authSceneCtrl(-1))
                ThrWaitFrames(sequence, 111, 1, 1);
            break;
        case 111:
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0);
            if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('K', 'R', 'E', '_')))
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('K', 'R', 'E', '_')), 0);
            if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('B', 'F', '2', '_')))
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '2', '_')), 0);
            if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('B', 'F', '4', '_')))
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '4', '_')), 0);
            if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('B', 'F', '8', '_')))
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '8', '_')), 0);
            if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('B', 'F', 'A', '_')))
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', 'A', '_')), 0);
            work->active = 0;
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));

#else

    auto &w = *static_cast<CompiledSequenceWork *>(parameter);
    auto &owner = *static_cast<Bt40BoutWork *>(w.event);
    w.callbackFlag = 0;
    do {
        w.continueLoop = 0;
        switch (w.mode) {
        case 0:
            EV_SetObjectFlagByIndex(1, 1);
            for (int i = 0; i < 7; ++i)
                EV_SetCharaControllerFlags(characters[i], 1, NpcCharacterControllerState::Disabled);
            for (int i = 0; i < 7; ++i) {
                EV_SetCharaControllerFlags(characters[i], 2, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(characters[i], 3, NpcCharacterControllerState::Disabled);
            }
            for (int i = 0; i < 7; ++i)
                SetPluralControlFor(ctrlGetCharaByName(characters[i]), 1);
            Wait(w, 2, 100, 1);
            break;
        case 100:
            EV_spmBeginSampleExecute();
            Wait(w, 2, 101, 1);
            break;
        case 101:
            if (owner.retries) {
                EV_authSceneCtrl(static_cast<AuthSceneCtrl>(-16));
                EV_SetAuthorActiveTo(1);
            }
            QueueAuthor(SHEN_NAME(AU_0));
            Wait(w, 2, 102, 1);
            break;
        case 102:
            if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
                Wait(w, 2, 103, 1);
            break;
        case 103:
            if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
                if (GetAuthorFlags())
                    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
                Wait(w, 2, 104, 1);
            }
            break;
        case 104:
            Wait(w, 2, 105, 1);
            return;
        case 105: {
            auto *child = QueueCompiledSequence(FightSequence, SHEN_NAME(BSBT), &owner);
            if (!w.children[0])
                w.children[0] = child;
            child->parent = &w;
            child->childSlot = 0;
            child->reference = w.reference + 1;
            w.timer = 0;
            std::uint32_t zero = 0;
            std::memcpy(w.parameters, &zero, 4);
            Wait(w, 10, 106, w.delay);
            w.waitChildIndex = 0;
            break;
        }
        case 106:
            if (owner.result != 3)
                Transition(w, 0);
            else {
                Wait(w, 2, 107, 1);
                return;
            }
            break;
        case 107: {
            for (int i = 3; i < 7; ++i)
                EV_npcLockUnlock(characters[i]);
            constexpr shen_name walkers[]{characters[3], characters[4], characters[5], characters[6], characters[2]};
            for (int i = 0; i < 5; ++i)
                PlaceNpcAtAreaPoint(walkers[i], walkAreas[i], nullptr, walkYaw[i]);
            for (int i = 0; i < 5; ++i)
                mtwkRequestMotion(scenFindMotionwork(walkers[i]), (i == 1 || i == 2) ? 0x9605U : 0x9607U, MotionRegion::LowerBody);
            Wait(w, 2, 108, 10);
            break;
        }
        case 108:
            QueueAuthor(SHEN_NAME(AU_1));
            Wait(w, 2, 109, 1);
            break;
        case 109:
            if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
                Wait(w, 2, 110, 1);
            break;
        case 110:
            if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
                Wait(w, 2, 111, 1);
            break;
        case 111:
            for (int i = 0; i < 7; ++i)
                if (i < 2 || DoesScenarioCharacterExist(characters[i]))
                    SetPluralControlFor(ctrlGetCharaByName(characters[i]), 0);
            owner.active = 0;
            RetireCompiledSequenceLinks(&w);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(&w);
            break;
        }
    } while (w.continueLoop);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
void FightSequence(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Thr *sequence = parameter;
    Bt40BoutWork *work = ThrGetWork(sequence);
    int *buffer = ThrGetBuffer1Address(sequence, 0);
    ThrSetDebugId(ThrGetId(sequence));
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            FTBL.DebugLogToFileRemoved("EN %d : %d %f\n", work->difficulty, bt40DifficultyFlags[work->difficulty], bt40DifficultyScale[work->difficulty]);
            FTBL.EV_LoadAudio("0340A000", 1);
            FTBL.EV_spmBeginSampleExecute(0);
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '9', '7'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', 'a', '9', '8'));
            FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x78000000, &bt40RyoPosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('J', 'O', 'P', '_'), 0x78000000, &bt40JoyPosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('K', 'R', 'E', '_'), 0x78000000, &bt40KrePosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('B', 'F', '2', '_'), 0x78000000, &bt40ThirdPosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('B', 'F', '4', '_'), 0x78000000, &bt40FourthPosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('B', 'F', '8', '_'), 0x78000000, &bt40FifthPosition);
            FTBL.EV_AT_SetPos(SHEN_NAME4('B', 'F', 'A', '_'), 0x78000000, &bt40SixthPosition);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'Y', 'O', '_'), 0x78000000, &bt40RyoAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('J', 'O', 'P', '_'), 0x78000000, &bt40JoyAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('K', 'R', 'E', '_'), 0x78000000, &bt40KreAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('B', 'F', '2', '_'), 0x78000000, &bt40ThirdAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('B', 'F', '4', '_'), 0x78000000, &bt40FourthAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('B', 'F', '8', '_'), 0x78000000, &bt40FifthAngle, 0);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('B', 'F', 'A', '_'), 0x78000000, &bt40SixthAngle, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 10689, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('K', 'R', 'E', '_')), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '2', '_')), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '4', '_')), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '8', '_')), 306, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', 'A', '_')), 306, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('K', 'R', 'E', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '2', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '4', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', '8', '_')), 71, 0, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('B', 'F', 'A', '_')), 71, 0, 0);
            FTBL.EVS_LoopCamera(9001, -1, -1);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('K', 'R', 'E', '_'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('B', 'F', '2', '_'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('B', 'F', '4', '_'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('B', 'F', '8', '_'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('B', 'F', 'A', '_'));
            Bt40SetCharacterHidden(BT40_JOY, 1);
            FTBL.SetObjectFlagByIndex(1, 0);
            ThrWaitFrames(sequence, 100, 1, 1);
            break;
        case 100:
            FTBL.shenStartFGST(10, 10, 0, 0);
            FTBL.vfmDispatchControl(2, 0, "BT40", 1);
            if (work->retries < 3)
                FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(BT40_RYO), 0, 0, 0, 330, 0);
            else {
                int retry;
                if (work->retries > 12)
                    retry = 12;
                else
                    retry = work->retries;
                FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(BT40_RYO), 0, 0, 0, (retry - 2) * 30 + 330, 0);
            }
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SHEN_NAME4('K', 'R', 'E', '_')), 0, 1, 1, (int)(bt40DifficultyScale[work->difficulty] * 80.0f), 34);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '2', '_')), 0, 1, 1, (int)(bt40DifficultyScale[work->difficulty] * 100.0f), 35);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '4', '_')), 0, 1, 1, (int)(bt40DifficultyScale[work->difficulty] * 80.0f), 36);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '8', '_')), 0, 1, 1, (int)(bt40DifficultyScale[work->difficulty] * 140.0f), 38);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', 'A', '_')), 0, 1, 1, (int)(bt40DifficultyScale[work->difficulty] * 100.0f), 37);
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('K', 'R', 'E', '_')), 0, 0x8000000, bt40DifficultyFlags[work->difficulty]);
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '2', '_')), 0, 0x8000000, bt40DifficultyFlags[work->difficulty]);
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '4', '_')), 0, 0x8000000, bt40DifficultyFlags[work->difficulty]);
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', '8', '_')), 0, 0x8000000, bt40DifficultyFlags[work->difficulty]);
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('B', 'F', 'A', '_')), 0, 0x8000000, bt40DifficultyFlags[work->difficulty]);
            FTBL.EV_vfBattleUtil(3, 0x800, 1);
            *buffer = 0;
            FTBL.SetScreenFilmFade(10, 255, 0, 0, 0, 0, 0, 0, 0);
            ThrWaitFrames(sequence, 101, 1, 30);
            break;
        case 101:
            FTBL.vfmQueueFightStart(6, 2, 1, 1, -1);
            ThrChangeSeq(sequence, 102, 1);
            break;
        case 102:
            if (!FTBL.IsFightActive())
                ThrChangeSeq(sequence, 12, 1);
            else
                work->rank = FTBL.vfmDispatchControl(19, 0, 0, -1);
            break;
        case 12:
            if (!FTBL.IsFightActive()) {
                work->result = FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(BT40_RYO));
                if (work->result == 3) {
                    FTBL.EV_stepSetFlags(879, 0);
                    ThrChangeSeq(sequence, 108, 1);
                } else
                    ThrChangeSeq(sequence, 105, 1);
            }
            break;
        case 105: {
            int adjustment = 0;
            FTBL.DebugLogToFileRemoved("BEAT:%d\n", work->rank);
            work->retries++;
            switch (work->rank) {
            case 0:
            case 1:
                adjustment = 4;
                break;
            case 2:
                adjustment = 3;
                break;
            case 3:
                adjustment = 2;
                break;
            case 4:
                adjustment = work->lastAdjustment > 1;
                break;
            }
            work->difficulty += adjustment;
            work->lastAdjustment = adjustment;
            if (work->difficulty > 15)
                work->difficulty = 15;
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFrames(sequence, 106, 1, 30);
            break;
        }
        case 106:
            FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '2'));
            ThrWaitFrames(sequence, 107, 1, 60);
            break;
        case 107:
            FTBL.ST_LoadTitleFade();
            ThrWaitFrames(sequence, 109, 1, 1);
            break;
        case 108:
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(5, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFade(sequence, 109, 1);
            break;
        case 109:
            Bt40SetCharacterHidden(BT40_JOY, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_JOY), 0, 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('R', 'Y', 'O', '_'), 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('K', 'R', 'E', '_'), 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('B', 'F', '2', '_'), 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('B', 'F', '4', '_'), 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('B', 'F', '8', '_'), 0);
            FTBL.figpAssignModeFor(SHEN_NAME4('B', 'F', 'A', '_'), 0);
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));

#else

    auto &w = *static_cast<CompiledSequenceWork *>(parameter);
    auto &owner = *static_cast<Bt40BoutWork *>(w.event);
    w.callbackFlag = 0;
    do {
        w.continueLoop = 0;
        switch (w.mode) {
        case 0:
            BattleSetup();
            Wait(w, 2, 100, 1);
            break;
        case 12:
            if (!IsFightActive()) {
                owner.result = GetBtlStatus(ctrlGetCharaByName(ryo));
                if (owner.result == 3) {
                    EV_stepSetFlags(0, 879);
                    Transition(w, 108);
                } else
                    Transition(w, 105);
            }
            break;
        case 100:
            BeginBattle(owner, w);
            break;
        case 101:
            vfmQueueFightStart(6, 2, 1, 1, -1);
            Transition(w, 102);
            break;
        case 102:
            if (!IsFightActive())
                Transition(w, 12);
            else
                owner.rank = static_cast<int>(vfmDispatchControl(FightControlOp::BattleCounter, {}, 0, -1));
            break;
        case 105: {
            ++owner.retries;
            int adjustment = 0;
            switch (owner.rank) {
            case 0:
            case 1:
                adjustment = 4;
                break;
            case 2:
                adjustment = 3;
                break;
            case 3:
                adjustment = 2;
                break;
            case 4:
                adjustment = owner.lastAdjustment > 1;
                break;
            default:
                break;
            }
            owner.difficulty += adjustment;
            owner.lastAdjustment = adjustment;
            if (owner.difficulty > 15)
                owner.difficulty = 15;
            spmFadeOut();
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            Wait(w, 2, 106, 30);
            break;
        }
        case 106:
            Queue_ST_LoadTitleFadeIn(SHEN_NAME(RTR2));
            Wait(w, 2, 107, 60);
            break;
        case 107:
            ST_LoadTitleFade();
            Wait(w, 2, 109, 1);
            break;
        case 108:
            spmFadeOut();
            SetScreenFilmFade(5, 0, 0, 0, 0, 255, 0, 0, 0);
            Wait(w, 11, 109, 2);
            break;
        case 109:
            EnableScenarioCharacterDisplay(joy);
            EnsureScenarioCharacterDraw(joy);
            mtwkUpdateWithPosition(scenFindMotionwork(joy), nullptr, 0);
            figpAssignModeFor(ryo, 0);
            for (int i = 2; i < 7; ++i)
                figpAssignModeFor(characters[i], 0);
            RetireCompiledSequenceLinks(&w);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(&w);
            break;
        }
    } while (w.continueLoop);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_BT40_PART == 2
void ChallengeSequence(void *parameter) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Thr *sequence = parameter;
    Vector3 position;
    Bt40BoutWork *work = ThrGetWork(sequence);
    ThrSetDebugId(ThrGetId(sequence));
    ThrResetLoopCount(sequence);
    do {
        ThrBeginStep(sequence);
        switch (ThrGetSeq(sequence)) {
        case 0:
            FTBL.SetObjectFlagByIndex(1, 1);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 1, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('J', 'O', 'P', '_'), 3, 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 1);
            ThrWaitFrames(sequence, 100, 1, 1);
            break;
        case 100:
            FTBL.EV_spmBeginSampleExecute(0);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EVT_AT_SetPos(BT40_BASE, -1, 257, 244, 134, 0);
            EVT_AT_SetAngY(BT40_BASE, -1, 240, 0);
            EVT_AT_SetPos(BT40_RYO, BT40_BASE, bt40ChallengeRyoPosition.x, bt40ChallengeRyoPosition.y, bt40ChallengeRyoPosition.z, 0);
            EVT_AT_SetAngY(BT40_RYO, BT40_BASE, 0, 0);
            EVT_AT_SetMot(BT40_RYO, 0x29c3, 0, 1, 0x40000000, 0);
            EVT_AT_SetPos(BT40_JOY, BT40_BASE, bt40ChallengeJoyPosition.x, bt40ChallengeJoyPosition.y, bt40ChallengeJoyPosition.z, 0);
            EVT_AT_SetAngY(BT40_JOY, BT40_BASE, 180, 0);
            EVT_AT_SetMot(BT40_JOY, 0x29c2, 0, 1, 0x40000000, 0);
            EVT_AT_SetVoice("0340C005", 0);
            EVT_AT_SetVoice("0340C006", 30);
            EVT_AT_SetVoice("0340A010", 100);
            EVT_AT_SetCam(9100, BT40_BASE, BT40_BASE, 0, 0, 0);
            EVT_AT_SetCam(9101, BT40_BASE, BT40_BASE, 0, 0, 110);
            ThrWaitFrames(sequence, 101, 1, 1);
            break;
        case 101:
            FTBL.GetCharaPosition(BT40_JOY, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_RYO), &position, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_RYO), 0, 3);
            FTBL.GetCharaPosition(BT40_RYO, 5, &position, 0x40000000);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_JOY), &position, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_JOY), 0, 3);
            ThrWaitFrames(sequence, 102, 1, 105);
            break;
        case 102:
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_RYO), &bt40LeavePosition, 0);
            ThrWaitFrames(sequence, 103, 1, 80);
            break;
        case 103:
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            ThrWaitFrames(sequence, 104, 1, 1);
            break;
        case 104:
            if (!FTBL.filmCheckFadeTrackColour()) {
                FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_RYO), 0, 0);
                FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BT40_JOY), 0, 0);
                ThrWaitFrames(sequence, 111, 1, 1);
            }
            break;
        case 111:
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(BT40_RYO), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(BT40_JOY), 0);
            work->active = 0;
            ThrKillOwn(sequence);
            break;
        default:
            ThrProcess(sequence);
            break;
        }
        ThrEndStep(sequence);
    } while (ThrIsContinue(sequence));

#else

    auto &w = *static_cast<CompiledSequenceWork *>(parameter);
    auto &owner = *static_cast<Bt40BoutWork *>(w.event);
    w.callbackFlag = 0;
    do {
        w.continueLoop = 0;
        switch (w.mode) {
        case 0:
            EV_SetObjectFlagByIndex(1, 1);
            for (auto name : {ryo, joy})
                EV_SetCharaControllerFlags(name, 1, NpcCharacterControllerState::Disabled);
            for (auto name : {ryo, joy}) {
                EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Disabled);
                EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Disabled);
            }
            for (auto name : {ryo, joy})
                SetPluralControlFor(ctrlGetCharaByName(name), 1);
            Wait(w, 2, 100, 1);
            break;
        case 100: {
            EV_spmBeginSampleExecute();
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EventSetPosition pos{0, base, shen_name{0xffffffffU}, {257, 244, 134}, 0};
            EVT_AT_SetPosRot(&pos);
            EventSetAngle angle{0, base, shen_name{0xffffffffU}, 240, 0};
            EVT_AT_SetAngY_Callback(&angle);
            const float keep = std::bit_cast<float>(0xffffffffU);
            pos = {0, ryo, base, {keep, keep, keep}, 0};
            EVT_AT_SetPosRot(&pos);
            angle = {0, ryo, base, keep, 0};
            EVT_AT_SetAngY_Callback(&angle);
            EventSetMotion motion{0, ryo, 10691, 0, 1, 0x40000000U, 0};
            EVT_AT_SetMot_Callback(&motion);
            pos = {0, joy, base, {0, 0, -2}, 0};
            EVT_AT_SetPosRot(&pos);
            angle = {0, joy, base, 180, 0};
            EVT_AT_SetAngY_Callback(&angle);
            motion = {0, joy, 10690, 0, 1, 0x40000000U, 0};
            EVT_AT_SetMot_Callback(&motion);
            EVT_AT_SetVoice("0340C005", 1, 0);   // @text EN: "Ryo." | JA: "涼。"
            EVT_AT_SetVoice("0340C006", 1, 30);  // @text EN: "You've got to hurry and save Wong!" | JA: "早くウォンを助けに行かないと！"
            EVT_AT_SetVoice("0340A010", 1, 100); // @text EN: "Yeah. Let's hurry." | JA: "ああ、急ごう！"
            EventSetCamera camera{0, 9100, base, base, 0, {}, 0, 0};
            EVT_AT_SetCam_Callback(&camera);
            camCtrlDisableFilmBars();
            EVT_AT_SetCam(9101, base, base, 0, 0, 110);
            Wait(w, 2, 101, 1);
            break;
        }
        case 101: {
            Vector3 p{};
            EV_GetCharaPosition(joy, 5, &p, EventTransformFlags::World);
            mtwkUpdateWithPosition(scenFindMotionwork(ryo), &p, 0);
            mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 3);
            EV_GetCharaPosition(ryo, 5, &p, EventTransformFlags::World);
            mtwkUpdateWithPosition(scenFindMotionwork(joy), &p, 0);
            mtwkUpdateWithPosition(scenFindMotionwork(joy), nullptr, 3);
            Wait(w, 2, 102, 105);
            break;
        }
        case 102:
            mtwkUpdateWithPosition(scenFindMotionwork(ryo), &leavePosition, 0);
            Wait(w, 2, 103, 80);
            break;
        case 103:
            spmFadeOut();
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            Wait(w, 2, 104, 1);
            break;
        case 104:
            if (!filmCheckFadeTrackColour()) {
                mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
                mtwkUpdateWithPosition(scenFindMotionwork(joy), nullptr, 0);
                Wait(w, 2, 111, 1);
            }
            break;
        case 111:
            for (auto name : {ryo, joy})
                SetPluralControlFor(ctrlGetCharaByName(name), 0);
            owner.active = 0;
            RetireCompiledSequenceLinks(&w);
            HLib::DestroyCurrentTask();
            break;
        default:
            UpdateCompiledSequenceWait(&w);
            break;
        }
    } while (w.continueLoop);

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace bt40
void BT40_init_func() {
    bt40::admittedCharacters = nullptr;
    bt40::completion = nullptr;
}
const ScriptAreaDefinition areaBT40ScriptDefinition{.areaId = SHEN_NAME(BT40), .field04 = 0, .init = BT40_init_func, .main = BT40_event_function};
} // namespace shenmue::s2
#endif
