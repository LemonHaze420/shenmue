#include "s2/areas/area_kew0.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/advice.hpp"
#include "s2/author.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/fight.hpp"
#include "s2/field_collision.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/fight_stage.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include <cstring>
namespace shenmue::s2 {
namespace {
void KeikaBattleCallback(void *);
void KeikaSequenceCallback(void *);
void KeikaAuthorCallback(void *);
void KeikaAuthorLoopCallback(void *);
void KeikaMainCallback(void *);
void InitializeKeikaEvent(Kew0EventWork *);
void CleanupKeikaEvent(Kew0EventWork *);
void QueueKeikaAuthorLoop(Kew0AuthorWork *);
void BeginKeikaAuthorCharacters();
void EndKeikaAuthorCharacters();
void FreezeKeikaCharactersForAuthor();
void PrepareKeikaCharactersForFight();
void KeikaAdmissionNullsub() {
}
void AdvanceKeikaSequence(CompiledSequenceWork *work, std::uint16_t next) {
    work->previousMode = work->mode;
    work->mode = next;
    work->continueAfterWait = 1;
    work->continueLoop = 1;
}
void WaitKeikaSequence(CompiledSequenceWork *work, std::uint16_t mode, std::uint16_t next, std::int32_t delay, std::int32_t continueAfter) {
    work->mode = mode;
    work->nextMode = next;
    work->delay = delay;
    work->continueAfterWait = continueAfter;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_KEW0_PART == 0
void RunKeikaEvent(unsigned int argument)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Kew0Main(g_entryPoint);
#else
    Kew0Main(argument);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KEW0_PART == 1
void QueueKeikaAuthor(shen_name author)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KeikaAuthorCallback, 4, 11, sizeof(Kew0AuthorWork), KEW0_TASK);
    Kew0AuthorWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->state = 1;
    work->author = author;
    SetKeikaAuthorLighting();
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(KeikaAuthorCallback, 4, 0x0b, sizeof(Kew0AuthorWork), KEW0_TASK);
    Kew0AuthorWork *const work = static_cast<Kew0AuthorWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->state = 1;
    work->author = author;
    DateTime time;
    shenGetCurrentDateTime(time);
    if (time.hour < 19) {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
    } else {
        EV_lightLoad(KEW0_LIGHT);
        PushGlobalLightingProgram();
    }
#endif
}

void KeikaAuthorCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Kew0AuthorWork *work = data;
    switch (work->state) {
    case 1: QueueKeikaAuthorLoop(work); break;
    case 3: CleanupKeikaAuthor(work); break;
    }
#else
    Kew0AuthorWork *const work = static_cast<Kew0AuthorWork *>(data);
    if (work->state == 1)
        QueueKeikaAuthorLoop(work);
    else if (work->state == 3) {
        DeleteMotion(static_cast<std::int32_t>(work->motion));
        HLib::DestroyTask(work->task);
    }
#endif
}

void QueueKeikaAuthorLoop(Kew0AuthorWork *parent)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KeikaAuthorLoopCallback, 4, 11, sizeof(Kew0AuthorLoopWork), KEW0_TASK);
    Kew0AuthorLoopWork *work = FTBL.HLib_GetTaskParameter(task);
    work->parent = parent;
    work->unused = 0;
    FTBL.EV_LoadAudio("0067A000", 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->parent->author == KEW0_INTRO)
#endif
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    else
        FTBL.SetScreenFilmFade(10, 255, 0, 0, 0, 0, 0, 0, 0);
#endif
    BeginKeikaAuthorCharacters();
    FTBL.EV_authSceneCtrl(parent->author);
    parent->state = 2;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(KeikaAuthorLoopCallback, 4, 0x0b, sizeof(Kew0AuthorLoopWork), KEW0_TASK);
    Kew0AuthorLoopWork *const work = static_cast<Kew0AuthorLoopWork *>(HLib::GetTaskParameter(task));
    work->parent = parent;
    work->unused08 = 0;
    EV_LoadAudio("0067A000", 0);
    SetScreenFilmFade(parent->author.name == KEW0_INTRO.name ? 30 : 10, 255, 0, 0, 0, 0, 0, 0, 0);
    parent->savedPostFx = static_cast<std::int32_t>(GetPostFxBankValue(3));
    SelectPostFxBank(3, 0);
    BeginKeikaAuthorCharacters();
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(parent->author.name));
    parent->state = 2;
#endif
}

void KeikaAuthorLoopCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Kew0AuthorLoopWork *work = data;
    int frame = FTBL.EV_authSceneCtrl(-6);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!work->unused)
#else
    if (!frame)
#endif
        BeginKeikaAuthorCharacters();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->parent->author == KEW0_INTRO && FTBL.EV_authSceneCtrl(-5) - frame == 30)
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#else
    if (work->parent->author == KEW0_LEARN) {
        switch (frame) {
        case 103: FTBL.ProcessAicaCommand(0x1200a0, 0); break;
        case 105: FTBL.QueueExtraTelop("斜行", 0); break;
        case 110: FTBL.EV_LoadAudio("0067A000", 0); break;
        }
    }
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
        EndKeikaAuthorCharacters();
        work->parent->state = 3;
        FTBL.HLib_DestroyCurrentTask();
    }
#else
    Kew0AuthorLoopWork *const work = static_cast<Kew0AuthorLoopWork *>(data);
    const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (!frame)
        BeginKeikaAuthorCharacters();
    if (work->parent->author.name == KEW0_LEARN.name) {
        if (frame == 103)
            ExecuteAicaCommand(0x1200a0, 0, 0);
        else if (frame == 105)
            QueueExtraTelop("EEEE", 0);
        else if (frame == 110)
            EV_LoadAudio("0067A000", 0);
    }
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SelectPostFxBank(3, work->parent->savedPostFx);
        EndKeikaAuthorCharacters();
        work->parent->state = 3;
        HLib::DestroyCurrentTask();
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void SetKeikaAuthorLighting(void)
{
    Kew0DateTime time;
    FTBL.GetCurrentDateTime((DateTime *)&time);
    if (time.hour > 18) {
        FTBL.EV_lightLoad(KEW0_LIGHT);
        FTBL.PushGlobalLightingProgram();
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupKeikaAuthor(Kew0AuthorWork *work)
{
    FTBL.DeleteMotion((void *)work->motion);
    FTBL.HLib_DestroyTask(work->task);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BeginKeikaAuthorCharacters(void)
#else
void BeginKeikaAuthorCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    BeginKeikaAuthorCharacter(KEW0_RYO);
    BeginKeikaAuthorCharacter(KEW0_KEK);
    BeginKeikaAuthorCharacter(KEW0_IKO);
    BeginKeikaAuthorCharacter(KEW0_MOK);
    BeginKeikaAuthorProp(KEW0_PROP);
#else
    for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_IKO, KEW0_MOK}) {
        mtwkSetExtraFlag(scenFindMotionwork(name), 6, 2);
        EV_SetCharacterAlphaEnabled(name, false);
    }
    EV_SetCharacterAlphaEnabled(KEW0_PROP, false);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void EndKeikaAuthorCharacters(void)
#else
void EndKeikaAuthorCharacters()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EndKeikaAuthorCharacter(KEW0_RYO);
    EndKeikaAuthorCharacter(KEW0_KEK);
    EndKeikaAuthorCharacter(KEW0_IKO);
    EndKeikaAuthorCharacter(KEW0_MOK);
    EndKeikaAuthorProp(KEW0_PROP);
#else
    for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_IKO, KEW0_MOK})
        mtwkSetExtraFlag(scenFindMotionwork(name), 6, 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void BeginKeikaAuthorCharacter(shen_name name)
{
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 2);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void EndKeikaAuthorCharacter(shen_name name)
{
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(name), 6, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BeginKeikaAuthorProp(shen_name name)
{
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void EndKeikaAuthorProp(shen_name name)
{
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_KEW0_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
const shen_name kew0Characters[] = {KEW0_RYO, KEW0_KEK, KEW0_IKO, KEW0_MOK, 0xffffffff};
Vector3 kew0RyoPosition = {74.9000015f, 102.5f, 292.899994f};
Vector3 kew0MokPosition = {74.0999985f, 102.5f, 295.5f};
Vector3 kew0KekPosition = {73.5800018f, 102.5f, 289.630005f};
Vector3 kew0IkoPosition = {69.5999985f, 102.5f, 295.399994f};
int kew0RyoYaw = 32768;
int kew0MokYaw = 0;
int kew0KekYaw = 32768;
int kew0IkoYaw = 58254;
Vector3 kew0PropAttachmentPosition = {0, 0, 0};
Vector3i kew0PropRotation = {0, 0, 49152};
unsigned char kew0LcdBitmap[194] = {6, 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 14, 3, 192, 127, 128, 4, 146, 2, 64, 64, 64, 4, 146, 2, 64, 64, 32, 4, 146, 2, 64, 79, 32, 2, 100, 30, 120, 79, 32, 2, 100, 16, 8, 64, 32, 1, 8, 16, 8, 64, 64, 1, 8, 16, 8, 79, 32, 0, 144, 30, 120, 73, 32, 0, 144, 2, 64, 79, 32, 0, 144, 2, 64, 64, 32, 0, 144, 2, 64, 64, 64, 0, 240, 3, 192, 127, 128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
#else
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Kew0Main(unsigned int argument)
#else
void Kew0Main(std::uintptr_t argument)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task;
    Kew0EventWork *work;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(KeikaMainCallback, 4, 11, sizeof(Kew0EventWork), KEW0_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->entry = argument;
    work->state = 0;
    work->retained10 = 0;
    work->lcdSequence = 0;
    work->adviceShown = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, kew0Characters);
    InitializeKeikaEvent(work);
    EventDebugRegister(3, CleanupKeikaCallback, work, 36000);
    FTBL.DebugLogToFileRemoved("gw : %x\n", work);
    FTBL.DebugLogToFileRemoved("htask : %x\n", work->task);
    FTBL.DebugLogToFileRemoved("End of initialyze\n");
#else
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(KeikaMainCallback, 4, 0x0b, sizeof(Kew0EventWork), KEW0_TASK);
    Kew0EventWork *const work = static_cast<Kew0EventWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->entry = static_cast<std::int32_t>(argument);
    work->state = 0;
    work->reserved18 = 0;
    work->lcdSequence = nullptr;
    work->adviceShown = 0;
    work->characters = Queue_EVT_AT_ReadChr(task, KEW0_CHARACTERS);
    InitializeKeikaEvent(work);
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
void InitializeKeikaEvent(Kew0EventWork *work)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.IsFightActive())
        FTBL.check_dead_status(1);
    work->motions[0] = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"KEW0", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
#endif
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KEW0", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KEW0", 0, 0);
    FTBL.CreateEventCharacter(3, 0, KEW0_BASE);
    FTBL.EV_FreeAuthorPak(1, "0067");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0067A000");
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetWeatherUpdateEnabledTo(1);
    FTBL.RefreshWeatherForCurrentTime(0);
    FTBL.UpdateWeather();
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(1);
#else
    if (IsFightActive())
        check_dead_status(1);
    work->motions[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("KEW0"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KEW0"), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, KEW0_BASE);
    EV_FreeAuthorPak(1, "0067");
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0067A000");
    SetMapControlStatusFlag(0, 1);
    SetWeatherUpdateEnabledTo(1);
    RefreshWeatherForCurrentTime(0);
    UpdateWeather();
    FinishLoading();
    shenSetClockAndCompassRenderTo(1);
#endif
}

void PrepareKeikaCharacter(shen_name name)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    float reflector[4] = {1, .3f, .3f, .3f};
    FTBL.SetScenarioReflectorBoardValues(name, reflector);
    FTBL.SetRefBoardParamsForCharaById(name, 1);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(name), 1);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(name));
#else
    SetScenarioReflectorBoardValues(name, &KEW0_REFLECTOR);
    EV_SetRefBoardParamsFor(name, 1);
    mtwkSetRequestedRootMode(scenFindMotionwork(name), 1);
    SetLowQualityHands(ctrlGetCharaByName(name));
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void CleanupKeikaCallback(void *data)
{
    CleanupKeikaEvent(data);
}
#endif

void CleanupKeikaEvent(Kew0EventWork *work)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    EventDebugUnregister(3);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.flddSetPointFlagOnGrid(KEW0_LIGHT, 1);
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('K', 'E', 'W', '0'), 0);
#endif
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(KEW0_BASE, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KEW0_RYO), 71, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(KEW0_RYO), 1);
#endif
    for (i = 0; work->motions[i]; ++i)
        FTBL.DeleteMotion((void *)work->motions[i]);
    FTBL.EV_FreeAuthorPak(0, "0067");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KEW0", 0, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'K', '0', '0'), 97);
#else
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
#endif
#else
    using enum CameraState;
    flddSetPointFlagOnGrid(KEW0_LIGHT, 1);
    flddSetPointFlagOnGrid(AREA_KEW0, 0);
    ET_AT_KillWork(work->characters);
    SetPlayerControlEnabled(0);
    SetCharaKill(KEW0_BASE, 1);
    mtwkSetRegionFlag(scenFindMotionwork(KEW0_RYO), 71, 0, MotionRegion::LowerBody);
    mtwkSetRequestedRootMode(scenFindMotionwork(KEW0_RYO), 1);
    for (const std::uint32_t *motion = work->motions; *motion; ++motion)
        DeleteMotion(static_cast<std::int32_t>(*motion));
    EV_FreeAuthorPak(0, "0067");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KEW0"), 0);
    sbtLoadProgram();
    shenSetClockAndCompassRenderTo(0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_NPC_NewLoadSw(1);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    SetPlayerControlEnabled(1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
#endif
}

void KeikaMainCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Kew0EventWork *work = data;
    switch (work->state) {
    case 0:
        FTBL.SetPlayerControlEnabled(0);
        FTBL.DebugLogToFileRemoved("MODE_INIT2\n");
        work->state = 1;
        break;
    case 1:
        PrepareKeikaCharacter(KEW0_RYO);
        PrepareKeikaCharacter(KEW0_KEK);
        PrepareKeikaCharacter(KEW0_MOK);
        PrepareKeikaCharacter(KEW0_IKO);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KEW0", 0, 0);
        FTBL.LoadBlurModelForCharacter_0(KEW0_RYO, "RYO_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(KEW0_KEK, "KEK_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(KEW0_MOK, 0, 1);
        FTBL.SetLoadingBusy();
        FTBL.EV_EventSetUpHelpIcon_0(20, 0);
        work->sequence = ThrCreate(KeikaSequenceCallback, SHEN_NAME4('S', 'E', 'Q', 'P'), work);
        work->sequenceActive = 1;
        FTBL.DebugLogToFileRemoved("MODE_MAIN\n");
        work->state = 2;
        break;
    case 2:
        if (!work->sequenceActive) {
            FTBL.DebugLogToFileRemoved("MODE_MAIN2\n");
            work->state = 3;
        }
        break;
    case 3:
        FTBL.DebugLogToFileRemoved("MODE_EXIT\n");
        work->state = 4;
        break;
    case 4:
        FTBL.FinishLoading();
        FTBL.DebugLogToFileRemoved("MODE_EXIT2\n");
        work->state = 5;
        break;
    case 5:
        CleanupKeikaEvent(work);
        break;
    default:
        FTBL.DebugLogToFileRemoved("mode error ! : %d\n", work->state);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_keika.c", 409);
#else
        FTBL.EventAssertNullsub("./src/et_keika.c", 418);
#endif
        break;
    }
#else
    Kew0EventWork *const work = static_cast<Kew0EventWork *>(data);
    switch (work->state) {
    case 0:
        SetPlayerControlEnabled(0);
        work->state = 1;
        break;
    case 1:
        for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_MOK, KEW0_IKO})
            PrepareKeikaCharacter(name);
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KEW0"), 0);
        LoadBlurModelForCharacter(KEW0_RYO, "RYO_B.MT7", 1);
        LoadBlurModelForCharacter(KEW0_KEK, "KEK_B.MT7", 1);
        LoadBlurModelForCharacter(KEW0_MOK, nullptr, 1);
        KeikaAdmissionNullsub();
        EV_EventSetUpHelpIcon_0(20, 0);
        work->sequence = QueueCompiledSequence(KeikaSequenceCallback, KEW0_SEQUENCE, work);
        work->sequenceActive = 1;
        work->state = 2;
        break;
    case 2:
        if (!work->sequenceActive)
            work->state = 3;
        break;
    case 3:
        work->state = 4;
        break;
    case 4:
        FinishLoading();
        work->state = 5;
        break;
    case 5:
        CleanupKeikaEvent(work);
        break;
    default:
        break;
    }
#endif
}

void KeikaSequenceCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Thr *thr = data;
    Kew0EventWork *work = ThrGetWork(thr);
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            work->learnedResult = 0;
            if (!work->lcdSequence)
                work->lcdSequence = ThrMakeChild(thr, TrainingLcdSequence, SHEN_NAME4('D', 'L', 'C', 'D'), work, 1);
            if (work->entry == 99)
                ThrChangeSeq(thr, 104, 1);
            else
                ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FreezeKeikaCharactersForAuthor();
            QueueKeikaAuthor(KEW0_INTRO);
            ThrWaitAuthor(thr, 101, 0);
            break;
        case 101:
            PrepareKeikaCharactersForFight();
            ThrWaitFrames(thr, 104, 1, 32);
            break;
        case 104:
            ThrMakeChild(thr, KeikaBattleCallback, SHEN_NAME4('K', 'E', 'B', 'T'), work, 0);
            ThrWaitChildExit(thr, 105, 1, 0);
            break;
        case 105:
            ThrChangeSeq(thr, 106, 1);
            break;
        case 106:
            switch (work->fightResult) {
            case 0:
                FreezeKeikaCharactersForAuthor();
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_authSceneCtrl(-11);
#endif
                QueueKeikaAuthor(KEW0_LEARN);
                FTBL.EV_stepSetFlags(178, 0);
                work->learnedResult = 3;
                break;
            case 1:
                FreezeKeikaCharactersForAuthor();
                QueueKeikaAuthor(KEW0_WIN);
                FTBL.EV_stepSetFlags(178, 1);
                work->learnedResult = 0;
                break;
            case 2:
                FreezeKeikaCharactersForAuthor();
                QueueKeikaAuthor(KEW0_LOSE);
                FTBL.EV_stepSetFlags(178, 2);
                work->learnedResult = 0;
                break;
            }
            ThrWaitAuthor(thr, 107, 0);
            break;
        case 107:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EV_authSceneCtrl(-10);
#endif
            PrepareKeikaCharactersForFight();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            switch (work->fightResult) {
            case 0:
            case 1:
                FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
                break;
            }
#endif
            FTBL.ProcessAicaCommand(0xaa0, 30);
            ThrWaitFrames(thr, 110, 1, 2);
            break;
        case 110:
            ThrChangeSeq(thr, 111, 1);
            break;
        case 111:
            FTBL.SetMoveLearningEntry(1, 3, 14, 12);
            if (work->learnedResult != -1) {
                if (work->learnedResult == 3) {
                    FTBL.SetMoveLearningEntry(0, 3, 14, 12);
                    FTBL.SetNewEwzoTypeForMoveLearned(0, 3, 14);
                } else if (!work->learnedResult) {
                    FTBL.SetMoveLearningEntry(0, 3, 14, 1);
                    FTBL.SetNewEwzoTypeForMoveLearned(2, 3, 14);
                }
                work->learnedFrames = 150;
                ThrChangeSeq(thr, 112, 1);
            } else
                ThrChangeSeq(thr, 113, 1);
            break;
        case 112:
            --work->learnedFrames;
            if (FTBL.GetCurrentControlInput(1) == 512 || !work->learnedFrames) {
                FTBL.SetNewEwzoTypeForMoveLearned(1, 0, 0);
                ThrChangeSeq(thr, 113, 1);
            }
            break;
        case 113:
            ThrChangeSeq(thr, 114, 1);
            break;
        case 114:
            if (work->lcdSequence) {
                ThrKillChild(thr, SHEN_NAME4('D', 'L', 'C', 'D'), 1);
                work->lcdSequence = 0;
                FTBL.lcdmInit(0);
                FTBL.CheckHelpIcon(0x800, 0x800, 2);
            }
            work->sequenceActive = 0;
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    CompiledSequenceWork *const work = static_cast<CompiledSequenceWork *>(data);
    Kew0EventWork *const event = static_cast<Kew0EventWork *>(work->event);
    work->callbackFlag = 0;
    do {
        work->continueLoop = 0;
        switch (work->mode) {
        case 0:
            event->learnedResult = 0;
            if (!event->lcdSequence) {
                CompiledSequenceWork *const child = QueueCompiledSequence(CompiledLcdCountdownCallback, KEW0_LCD_SEQUENCE, event);
                if (!work->children[1])
                    work->children[1] = child;
                child->parent = work;
                child->childSlot = 1;
                child->reference = work->reference + 1;
                work->timer = 1;
                const std::uint32_t zero = 0;
                std::memcpy(work->parameters + 4, &zero, sizeof(zero));
                event->lcdSequence = child;
            }
            AdvanceKeikaSequence(work, event->entry == 99 ? 104 : 100);
            break;
        case 100:
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FreezeKeikaCharactersForAuthor();
            QueueKeikaAuthor(KEW0_INTRO);
            WaitKeikaSequence(work, 13, 101, 5, 0);
            break;
        case 101:
            PrepareKeikaCharactersForFight();
            WaitKeikaSequence(work, 2, 104, 32, 1);
            break;
        case 104: {
            CompiledSequenceWork *const child = QueueCompiledSequence(KeikaBattleCallback, KEW0_BATTLE_SEQUENCE, event);
            if (!work->children[0])
                work->children[0] = child;
            child->parent = work;
            child->childSlot = 0;
            child->reference = work->reference + 1;
            work->timer = 0;
            const std::uint32_t zero = 0;
            std::memcpy(work->parameters, &zero, sizeof(zero));
            work->waitChildIndex = 0;
            work->mode = 10;
            work->nextMode = 105;
            work->continueAfterWait = 1;
            break;
        }
        case 105:
            AdvanceKeikaSequence(work, 106);
            break;
        case 106:
            if (event->fightResult == 1 || event->fightResult == 2) {
                FreezeKeikaCharactersForAuthor();
                QueueKeikaAuthor(event->fightResult == 1 ? KEW0_WIN : KEW0_LOSE);
                EV_stepSetFlags(event->fightResult, 178);
                event->learnedResult = 0;
            } else if (!event->fightResult) {
                FreezeKeikaCharactersForAuthor();
                EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
                QueueKeikaAuthor(KEW0_LEARN);
                EV_stepSetFlags(0, 178);
                event->learnedResult = 3;
            }
            WaitKeikaSequence(work, 13, 107, 5, 0);
            break;
        case 107:
            EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
            PrepareKeikaCharactersForFight();
            ExecuteAicaCommand(0xaa0, 30, 0);
            WaitKeikaSequence(work, 2, 110, 2, 1);
            break;
        case 110:
            AdvanceKeikaSequence(work, 111);
            break;
        case 111:
            SetMoveProficiency(1, 3, 14, 12);
            if (event->learnedResult == -1) {
                AdvanceKeikaSequence(work, 113);
                break;
            }
            if (event->learnedResult == 3) {
                SetMoveProficiency(0, 3, 14, 12);
                SetNewEwzoTypeForMoveLearned(0, 3, 14);
            } else if (!event->learnedResult) {
                SetMoveProficiency(0, 3, 14, 1);
                SetNewEwzoTypeForMoveLearned(2, 3, 14);
            }
            event->learnedFrames = 150;
            AdvanceKeikaSequence(work, 112);
            break;
        case 112:
            event->learnedFrames = static_cast<std::int16_t>(static_cast<std::uint16_t>(event->learnedFrames) - 1U);
            if (static_cast<std::int16_t>(GetCurrentControlInput(INPUT_PRESSED)) != 512 && event->learnedFrames)
                break;
            SetNewEwzoTypeForMoveLearned(1, 0, 0);
            AdvanceKeikaSequence(work, 113);
            break;
        case 113:
            AdvanceKeikaSequence(work, 114);
            break;
        case 114:
            if (event->lcdSequence) {
                CompiledSequenceWork *const child = work->children[1];
                if (child && child->task) {
                    RetireCompiledSequenceLinks(child);
                    HLib::DestroyTaskInternal(child->task);
                }
                event->lcdSequence = nullptr;
                LcdmInit(0);
                CheckHelpIcon(2048, 2048, CheckHelpIconOp::Remove);
            }
            event->sequenceActive = 0;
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

#if defined(SHENMUE_EVENT_OVERLAY)
void SetKeikaCharacterYaw(shen_name name, int yaw)
{
    Vector3i rotation;
    rotation.x = 0;
    rotation.y = yaw;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(name, 0x38000000, &rotation, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetKeikaAngryA(void)
{
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KEW0_KEK), 0, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_KEK), 6593, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetKeikaAngryB(void)
{
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_KEK), 6594, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetKeikaAngryC(void)
{
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_KEK), 6595, 0);
}
#endif

void KeikaBattleCallback(void *data)
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 cameraPosition, cameraTarget, position;
    Thr *thr = data;
    Kew0EventWork *work = ThrGetWork(thr);
    int *buffer = ThrGetBuffer1Address(thr, 0);
    ThrSetDebugId(ThrGetId(thr));
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            cameraPosition.x = 72.235f;
            cameraPosition.y = 103.9506f;
            cameraPosition.z = 290.49091f;
            cameraTarget.x = 74.893898f;
            cameraTarget.y = 103.415f;
            cameraTarget.z = 292.72119f;
            FTBL.camCtrlSetState(9);
            FTBL.camCtrlSetNextPosition(&cameraPosition);
            FTBL.camCtrlSetTargetPosition(&cameraTarget);
            FTBL.EV_LoadAudio("0067A000", 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.flddSetPointFlagOnGrid(KEW0_LIGHT, 0);
            FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('K', 'E', 'W', '0'), 1);
#endif
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.EV_EnableCharacterDisplay(KEW0_RYO);
            FTBL.EV_EnableCharacterDisplay(KEW0_KEK);
            FTBL.EV_EnableCharacterDisplay(KEW0_IKO);
            FTBL.EV_EnableCharacterDisplay(KEW0_MOK);
            ThrChangeSeq(thr, 100, 1);
            break;
        case 100:
            *buffer = 0;
            FTBL.SetMoveLearningEntry(0, 3, 14, 12);
            do {
                FTBL.EV_SetCharaControllerFlags(KEW0_RYO, 1, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_MOK, 1, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_RYO, 2, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_RYO, 3, 1);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(KEW0_MOK, 2, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_MOK, 3, 1);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(KEW0_KEK, 2, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_KEK, 3, 1);
            } while (0);
            do {
                FTBL.EV_SetCharaControllerFlags(KEW0_IKO, 2, 1);
                FTBL.EV_SetCharaControllerFlags(KEW0_IKO, 3, 1);
            } while (0);
            FTBL.EV_AT_SetPos(KEW0_RYO, 0x78000000, (Vector3 *)&kew0RyoPosition);
            FTBL.EV_AT_SetPos(KEW0_MOK, 0x78000000, (Vector3 *)&kew0MokPosition);
            FTBL.EV_AT_SetPos(KEW0_KEK, 0x78000000, (Vector3 *)&kew0KekPosition);
            FTBL.EV_AT_SetPos(KEW0_IKO, 0x78000000, (Vector3 *)&kew0IkoPosition);
            SetKeikaCharacterYaw(KEW0_RYO, kew0RyoYaw);
            SetKeikaCharacterYaw(KEW0_MOK, kew0MokYaw);
            SetKeikaCharacterYaw(KEW0_KEK, kew0KekYaw);
            SetKeikaCharacterYaw(KEW0_IKO, kew0IkoYaw);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_RYO), 0xf003, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_MOK), 0xf003, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_KEK), 6594, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_IKO), 6596, 0);
            FTBL.AttachScenarioCharacter(KEW0_PROP, KEW0_IKO, 14, &kew0PropAttachmentPosition, (Vector3i *)&kew0PropRotation);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KEW0_IKO), 66, 0, 0);
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KEW0_KEK), 6, 2);
            ThrWaitFrames(thr, 101, 1, 2);
            break;
        case 101:
            FTBL.shenStartFGST(10, 10, 0, 0);
            FTBL.vfmDispatchControl(2, 0, "KEW0", 1);
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(KEW0_RYO), 0, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(KEW0_MOK), 0, 1, 1, 400, 22);
#else
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(KEW0_MOK), 0, 1, 1, 800, 22);
#endif
            FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(KEW0_RYO), 0, 1024, 78);
            FTBL.vfCopyPosFromEntity(0, 0, 74.4f, 294.33f, 3.8f);
            FTBL.EV_vfBattleUtil(3, 256, 1);
            FTBL.EV_vfBattleUtil(1, 1, 1);
            FTBL.EV_vfBattleUtil(1, 2, 1);
            FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
            work->dialogueFrames = 90;
            work->dialogueIndex = 0;
            work->targetFrames = 0;
            ThrWaitFrames(thr, 102, 1, 5);
            break;
        case 102:
            if (FTBL.GetFightRuntime(FTBL.ctrlGetCharaByName(KEW0_RYO)) & 0x400) {
                work->fightResult = 0;
                TrainingSetLcd((int *)&work->lcdFrames, kew0LcdBitmap);
                if (!work->entry) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    work->battleFrames = 25;
#else
                    work->battleFrames = 35;
#endif
                    work->battlePhase = 0;
                    ThrChangeSeq(thr, 105, 1);
                } else {
                    FTBL.check_dead_status(1);
                    ThrChangeSeq(thr, 107, 1);
                }
                break;
            }
            if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(KEW0_RYO)) == 3) {
                work->fightResult = 1;
                FTBL.check_dead_status(1);
                ThrChangeSeq(thr, 107, 1);
                break;
            }
            if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(KEW0_RYO)) == 2) {
                work->fightResult = 2;
                FTBL.check_dead_status(1);
                ThrChangeSeq(thr, 107, 1);
                break;
            }
            if (!--work->dialogueFrames) {
                switch (work->dialogueIndex) {
                case 0: FTBL.EV_PlayDialogue("0067B020"); SetKeikaAngryC(); break;
                case 1: FTBL.EV_PlayDialogue("0067B021"); SetKeikaAngryA(); break;
                case 2: FTBL.EV_PlayDialogue("0067B022"); SetKeikaAngryB(); break;
                case 3: FTBL.EV_PlayDialogue("0067B023"); SetKeikaAngryC(); break;
                case 4: FTBL.EV_PlayDialogue("0067B024"); SetKeikaAngryA(); break;
                case 5: FTBL.EV_PlayDialogue("0067B025"); SetKeikaAngryB(); break;
                case 6: FTBL.EV_PlayDialogue("0067B026"); SetKeikaAngryC(); break;
                }
                if (++work->dialogueIndex == 6 && !work->adviceShown) {
                    work->adviceShown = 1;
                    FTBL.QueueFightAdviceControl(14);
                }
                if (work->dialogueIndex > 6)
                    work->dialogueIndex = 0;
                work->dialogueFrames = FTBL.shenGetRandomInt32(150) + 120;
            }
            if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(KEW0_KEK), 0) == 6593) {
                if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KEW0_KEK), 65, 1, 0)) {
                    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KEW0_KEK), 6595, 0);
                    FTBL.SetMotionLayerFrameRange(FTBL.scenFindMotionwork(KEW0_KEK), 60, 60, -1, 0);
                    work->targetFrames = 21;
                } else
                    work->targetFrames = 0;
            }
            if (work->targetFrames > 20) {
                if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(KEW0_KEK), 0) != 6593) {
                    FTBL.GetCharaPosition(KEW0_RYO, 5, &position, 0x40000000);
                    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KEW0_KEK), &position, 0);
                }
                FTBL.GetCharaPosition(KEW0_MOK, 5, &position, 0x40000000);
                FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KEW0_IKO), &position, 0);
                work->targetFrames = 0;
            }
            ++work->targetFrames;
            break;
        case 105:
            if (!work->battlePhase && !--work->battleFrames) {
                FTBL.EV_vfBattleUtil(4, 1, 1);
                FTBL.vfmDispatchControl(7, KEW0_RYO, (void *)0x08000e6f, 1);
                FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KEW0_KEK), .25f, 0);
                FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KEW0_IKO), .25f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                work->battleFrames = 160;
#else
                work->battleFrames = 90;
#endif
                ++work->battlePhase;
            }
            if (!--work->battleFrames) {
                FTBL.check_dead_status(1);
                ThrChangeSeq(thr, 107, 1);
            } else if (work->battleFrames == 10)
                FTBL.SetScreenFilmFade(10, 0, 0, 0, 0, 255, 0, 0, 0);
            break;
        case 106:
            if (!--work->battleFrames) {
                FTBL.check_dead_status(1);
                ThrChangeSeq(thr, 107, 1);
            }
            break;
        case 107:
            if (!FTBL.IsFightActive()) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#endif
                ThrChangeSeq(thr, 108, 1);
            }
            break;
        case 108:
            FTBL.ResetScenarioCharacterAttachment(KEW0_PROP);
            ThrChangeSeq(thr, 109, 1);
            break;
        case 109:
            FTBL.scenCvsCtrlFree(0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KEW0_KEK), 0, 0);
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(KEW0_IKO), 0, 0);
            FTBL.figpAssignModeFor(KEW0_RYO, 0);
            FTBL.figpAssignModeFor(KEW0_MOK, 0);
            ThrKillOwn(thr);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
#else
    using enum CameraState;
    CompiledSequenceWork *const work = static_cast<CompiledSequenceWork *>(data);
    Kew0EventWork *const event = static_cast<Kew0EventWork *>(work->event);
    work->callbackFlag = 0;
    do {
        work->continueLoop = 0;
        switch (work->mode) {
        case 0:
            camCtrlSetState(Event);
            camCtrlSetNextPosition(KEW0_CAMERA_POSITION);
            camCtrlSetTargetPosition(KEW0_CAMERA_TARGET);
            EV_LoadAudio("0067A000", 1);
            flddSetPointFlagOnGrid(KEW0_LIGHT, 0);
            flddSetPointFlagOnGrid(AREA_KEW0, 1);
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_IKO, KEW0_MOK})
                EV_EnableCharacterDisplay(name);
            AdvanceKeikaSequence(work, 100);
            break;
        case 100: {
            const std::uint32_t zero = 0;
            std::memcpy(reinterpret_cast<std::byte *>(work) + 0x1d0, &zero, sizeof(zero));
            SetMoveProficiency(0, 3, 14, 12);
            EV_SetCharaControllerFlags(KEW0_RYO, 1, NpcCharacterControllerState::Enabled);
            EV_SetCharaControllerFlags(KEW0_MOK, 1, NpcCharacterControllerState::Enabled);
            for (shen_name name : {KEW0_RYO, KEW0_MOK, KEW0_KEK, KEW0_IKO}) {
                EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Enabled);
                EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Enabled);
            }
            EV_AT_SetPos(KEW0_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, KEW0_RYO_POSITION);
            EV_AT_SetPos(KEW0_MOK, EventTransformFlags::World | EventTransformFlags::AllAxes, KEW0_MOK_POSITION);
            EV_AT_SetPos(KEW0_KEK, EventTransformFlags::World | EventTransformFlags::AllAxes, KEW0_KEK_POSITION);
            EV_AT_SetPos(KEW0_IKO, EventTransformFlags::World | EventTransformFlags::AllAxes, KEW0_IKO_POSITION);
            EV_AT_SetAngY(KEW0_RYO, EventTransformFlags::AllAxes, {0, 32768, 0});
            EV_AT_SetAngY(KEW0_MOK, EventTransformFlags::AllAxes, {0, kew0MokYaw, 0});
            EV_AT_SetAngY(KEW0_KEK, EventTransformFlags::AllAxes, {0, 32768, 0});
            EV_AT_SetAngY(KEW0_IKO, EventTransformFlags::AllAxes, {0, 58254, 0});
            mtwkRequestMotion(scenFindMotionwork(KEW0_RYO), KEW0_IDLE, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KEW0_MOK), KEW0_IDLE, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KEW0_KEK), KEW0_ANGRY_B, MotionRegion::LowerBody);
            mtwkRequestMotion(scenFindMotionwork(KEW0_IKO), KEW0_IKO_MOTION, MotionRegion::LowerBody);
            SetFixoDataForMotionWork(ctrlGetCharaByName(KEW0_PROP), ctrlGetCharaByName(KEW0_IKO), 14, kew0PropAttachmentPosition,
                {KEW0_PROP_ROTATION.x, KEW0_PROP_ROTATION.y, KEW0_PROP_ROTATION.z});
            mtwkSetRegionFlag(scenFindMotionwork(KEW0_IKO), 66, 0, MotionRegion::LowerBody);
            mtwkSetExtraFlag(scenFindMotionwork(KEW0_KEK), 6, 2);
            WaitKeikaSequence(work, 2, 101, 2, 1);
            break;
        }
        case 101: {
            shenStartFGST(10, 10, 0, 0);
            vfmDispatchControl(FightControlOp::Package, shen_name{}, reinterpret_cast<std::uintptr_t>("KEW0"), 1);
            shenInitFightData(ctrlGetCharaByName(KEW0_RYO), nullptr, 0, 0, 0, 0);
            shenInitFightData(ctrlGetCharaByName(KEW0_MOK), nullptr, 1, 1, 800, 22);
            vfUpdateFlagsFor(ctrlGetCharaByName(KEW0_RYO), 0, 1024, 78);
            vfCopyPosFromEntity(0, nullptr, 74.400002f, 294.32999f, 3.8f);
            EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{256}, 1);
            EV_vfBattleUtil(FightBattleUtilOp::CombatCameraFlags, shen_name{1}, 1);
            EV_vfBattleUtil(FightBattleUtilOp::CombatCameraFlags, shen_name{2}, 1);
            vfmQueueFightStart(2, 99, 1, 0, -1);
            const std::uint64_t timers = 90;
            std::memcpy(&event->dialogueFrames, &timers, sizeof(timers));
            event->dialogueIndex = 0;
            WaitKeikaSequence(work, 2, 102, 5, 1);
            break;
        }
        case 102:
            if (GetFightActorFlags(ctrlGetCharaByName(KEW0_RYO)) & 0x400U) {
                event->fightResult = 0;
                event->lcdBitmap = reinterpret_cast<const std::byte *>(KEW0_LCD_BITMAP);
                event->lcdFrames = 600;
                LcdmSelectMessage(1);
                LcdmInit(reinterpret_cast<std::uintptr_t>(event->lcdBitmap));
                if (event->entry) {
                    check_dead_status(1);
                    AdvanceKeikaSequence(work, 107);
                } else {
                    event->battleFrames = 35;
                    event->battlePhase = 0;
                    AdvanceKeikaSequence(work, 105);
                }
                break;
            }
            if (GetBtlStatus(ctrlGetCharaByName(KEW0_RYO)) == 3) {
                event->fightResult = 1;
                check_dead_status(1);
                AdvanceKeikaSequence(work, 107);
                break;
            }
            if (GetBtlStatus(ctrlGetCharaByName(KEW0_RYO)) == 2) {
                event->fightResult = 2;
                check_dead_status(1);
                AdvanceKeikaSequence(work, 107);
                break;
            }
            if (event->dialogueFrames-- == 1) {
                const char *voice = nullptr;
                std::uint16_t motion = 0;
                switch (event->dialogueIndex) {
                case 0:
                    voice = "0067B020";
                    motion = KEW0_ANGRY_C;
                    break;
                case 1:
                    voice = "0067B021";
                    motion = KEW0_ANGRY_A;
                    break;
                case 2:
                    voice = "0067B022";
                    motion = KEW0_ANGRY_B;
                    break;
                case 3:
                    voice = "0067B023";
                    motion = KEW0_ANGRY_C;
                    break;
                case 4:
                    voice = "0067B024";
                    motion = KEW0_ANGRY_A;
                    break;
                case 5:
                    voice = "0067B025";
                    motion = KEW0_ANGRY_B;
                    break;
                case 6:
                    voice = "0067B026";
                    motion = KEW0_ANGRY_C;
                    break;
                default:
                    break;
                }
                if (voice) {
                    EV_PlayDialogue(voice);
                    if (motion == KEW0_ANGRY_A)
                        mtwkUpdateWithPosition(scenFindMotionwork(KEW0_KEK), nullptr, 0);
                    mtwkRequestMotion(scenFindMotionwork(KEW0_KEK), motion, MotionRegion::LowerBody);
                }
                if (++event->dialogueIndex == 6 && !event->adviceShown) {
                    event->adviceShown = 1;
                    QueueFightAdviceControl(14);
                }
                if (event->dialogueIndex > 6)
                    event->dialogueIndex = 0;
                event->dialogueFrames = shenGetRandomInt32(150) + 120;
            }
            if (mtwkGetAnimationId(scenFindMotionwork(KEW0_KEK), MotionRegion::LowerBody) == KEW0_ANGRY_A) {
                if (mtwkSetRegionFlag(scenFindMotionwork(KEW0_KEK), 65, 1, MotionRegion::LowerBody)) {
                    mtwkRequestMotion(scenFindMotionwork(KEW0_KEK), KEW0_ANGRY_C, MotionRegion::LowerBody);
                    mtwkSetLayerFrameRange(scenFindMotionwork(KEW0_KEK), 60, 60, -1, MotionRegion::LowerBody);
                    event->targetFrames = 21;
                } else
                    event->targetFrames = 0;
            }
            if (event->targetFrames > 20) {
                Vector3 position;
                if (mtwkGetAnimationId(scenFindMotionwork(KEW0_KEK), MotionRegion::LowerBody) != KEW0_ANGRY_A) {
                    EV_GetCharaPosition(KEW0_RYO, 5, &position, EventTransformFlags::World);
                    mtwkUpdateWithPosition(scenFindMotionwork(KEW0_KEK), &position, 0);
                }
                EV_GetCharaPosition(KEW0_MOK, 5, &position, EventTransformFlags::World);
                mtwkUpdateWithPosition(scenFindMotionwork(KEW0_IKO), &position, 0);
                event->targetFrames = 0;
            }
            ++event->targetFrames;
            break;
        case 105:
            if (!event->battlePhase && event->battleFrames-- == 1) {
                EV_vfBattleUtil(FightBattleUtilOp::FightModeFlags, shen_name{1}, 1);
                vfmDispatchControl(FightControlOp::QueuedAction, KEW0_RYO, 0x08000e6fU, 1);
                mtwkSetSpeed(scenFindMotionwork(KEW0_KEK), .25f, MotionRegion::LowerBody);
                mtwkSetSpeed(scenFindMotionwork(KEW0_IKO), .25f, MotionRegion::LowerBody);
                ++event->battlePhase;
                event->battleFrames = 90;
            }
            if (event->battleFrames-- == 1) {
                check_dead_status(1);
                AdvanceKeikaSequence(work, 107);
            } else if (event->battleFrames == 10)
                SetScreenFilmFade(10, 0, 0, 0, 0, 255, 0, 0, 0);
            break;
        case 106:
            if (event->battleFrames-- == 1) {
                check_dead_status(1);
                AdvanceKeikaSequence(work, 107);
            }
            break;
        case 107:
            if (!IsFightActive()) {
                EV_EventSetUpHelpIcon_0(0, 0);
                AdvanceKeikaSequence(work, 108);
            }
            break;
        case 108:
            ResetCharaFixo(ctrlGetCharaByName(KEW0_PROP));
            AdvanceKeikaSequence(work, 109);
            break;
        case 109:
            scenCvsCtrlFree(0);
            mtwkUpdateWithPosition(scenFindMotionwork(KEW0_KEK), nullptr, 0);
            mtwkUpdateWithPosition(scenFindMotionwork(KEW0_IKO), nullptr, 0);
            figpAssignModeFor(KEW0_RYO, 0);
            figpAssignModeFor(KEW0_MOK, 0);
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

#if defined(SHENMUE_EVENT_OVERLAY)
void FreezeKeikaCharacter(shen_name name)
{
    FTBL.EV_SetCharaControllerFlags(name, 1, 0);
    FTBL.EV_SetCharaControllerFlags(name, 2, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(name), 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(name), 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareKeikaFightCharacter(shen_name name)
{
    float reflector[4] = {1, .3f, .3f, .3f};
    FTBL.EV_SetCharaControllerFlags(name, 2, 0);
    FTBL.EV_SetCharaControllerFlags(name, 3, 0);
    FTBL.EV_SetCharacterAlphaEnabled(name, 0);
    FTBL.SetScenarioReflectorBoardValues(name, reflector);
    FTBL.SetRefBoardParamsForCharaById(name, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void FreezeKeikaCharactersForAuthor(void)
#else
void FreezeKeikaCharactersForAuthor()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FreezeKeikaCharacter(KEW0_RYO);
    FreezeKeikaCharacter(KEW0_KEK);
    FreezeKeikaCharacter(KEW0_MOK);
    FreezeKeikaCharacter(KEW0_IKO);
#else
    for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_MOK, KEW0_IKO}) {
        EV_SetCharaControllerFlags(name, 1, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Disabled);
        mtwkUpdateWithPosition(scenFindMotionwork(name), nullptr, 0);
        mtwkSetRequestedRootMode(scenFindMotionwork(name), 0);
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void PrepareKeikaCharactersForFight(void)
#else
void PrepareKeikaCharactersForFight()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    PrepareKeikaFightCharacter(KEW0_RYO);
    PrepareKeikaFightCharacter(KEW0_KEK);
    PrepareKeikaFightCharacter(KEW0_MOK);
    PrepareKeikaFightCharacter(KEW0_IKO);
#else
    for (shen_name name : {KEW0_RYO, KEW0_KEK, KEW0_MOK, KEW0_IKO}) {
        EV_SetCharaControllerFlags(name, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(name, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharacterAlphaEnabled(name, false);
        SetScenarioReflectorBoardValues(name, &KEW0_REFLECTOR);
        EV_SetRefBoardParamsFor(name, 1);
    }
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void Kew0Init() {
}
const ScriptAreaDefinition kew0ScriptDefinition{.areaId = AREA_KEW0, .field04 = 0, .init = Kew0Init, .main = Kew0Main};
} // namespace shenmue::s2
#endif
