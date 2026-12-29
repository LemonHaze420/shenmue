#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/tglb_event.hpp"
#include "s2/tglb_author.hpp"
#include "s2/tglb_effects.hpp"
#if defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
static unsigned int tglbSavedEntryPoint;
static int tglbQteBattleState, tglbAuthorRetryActive, tglbQteAttempts, tglbQteDirection, tglbQteSuccesses, tglbQteFailures;
static float tglbAuthorTransform[16];
static int tglbWaitCounter;
static HLibTask *togyuBattleVoiceTask;
static int togyuMotionVoiceIndex, togyuVictorySmokeId;
static void *tglbCurrentSound;
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
static HLibTask *tglbSmokeTask;
#endif
const char tglbPackage[] = "TGLB";
#endif
#else
#include "s2/debug.hpp"
#include "s2/tglb_event.hpp"
#include "s2/tglb_author.hpp"
#include "s2/tglb_effects.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/extra_telop.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/lighting.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/pak.hpp"
#include "s2/particle_effects.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include <cstring>

namespace shenmue::s2 {
namespace {
std::int32_t qteBattleState, qteDirection, qteAttempts, qteSuccesses, qteFailures, authorRetryActive, waitCounter;
Matrix4x4 qteAuthorTransform;
SoundEffectHandle *currentSound;
std::array<std::array<std::int32_t, 3>, 19> idleHandCommands = togyuIdleHandCommands;

void EVT_Togyu_Main_Callback(void *data);
void EVT_BattleEntry_Callback(void *data);
void EVT_BattlePreEvent_Callback(void *data);
void EVT_BattleStart_Callback(void *data);
void EVT_BattleStart2_Callback(void *data);
void EVT_BattleWait_Callback(void *data);
void EVT_BattleWait2_Callback(void *data);
void EVT_BattleLose_Callback(void *data);
void EVT_ButtiAuthor_Callback(void *data);
void EVT_ButtiAuthor2_Callback(void *data);
void EVT_ButtiAuthor3_Callback(void *data);
void EVT_QteBattle_Callback(void *data);
void EVT_QteBattle2_Callback(void *data);
void EVT_QteBattleSuccessPA_Callback(void *data);
void EVT_QteBattleSuccessPA2_Callback(void *data);
void EVT_QteBattleFailPA_Callback(void *data);
void EVT_QteBattleFailPAAuthWait_Callback(void *data);
void EVT_QteBattleFailPA1_Callback(void *data);
void EVT_SyueiAuthor_Callback(void *data);
void EVT_SyueiAuthor0_Callback(void *data);
void EVT_SyueiAuthor1_Callback(void *data);
void EVT_SyueiAuthor2_Callback(void *data);
void EVT_SyueiAuthor3_Callback(void *data);
void EVT_GaimonQte_Callback(void *data);
void EVT_WonAuthor_Callback(void *data);
void EVT_WonAuthor2_Callback(void *data);
void EVT_WonAuthor3_Callback(void *data);
void EVT_LoseAuthor_Callback(void *data);
void EVT_LoseAuthor2_Callback(void *data);
void EVT_VictoryAuthor_Callback(void *data);
void EVT_VictoryAuthor2_Callback(void *data);
void EVT_VictoryAuthor3_Callback(void *data);

void TGLB_SetupCutscene(TogyuEventWork *work);
void TGLB_IncreaseQteDifficulty();
std::int64_t GetTogyuGateQteResult();
void TGLB_ClearSpectatorLooks();
void QueueTogyuOtherLooks();
void PublishTogyuAuthorTransform();
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void __attribute__((section(".text.entry"))) RunTglb(unsigned int argument) {
    HLibTask *task;
    TglbWork *work;
    tglbSavedEntryPoint = g_entryPoint;
    if (FTBL.EV_GetShenmueFlag(0x3f8))
        FTBL.EV_stepSetFlags(0x3f8, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(EVT_Togyu_Main_Callback, 5, 11, sizeof(TglbWork), TGLB_TASK);
    work = InitializeTglbWork(task);
    work->task = task;
    work->smokeId = -1;
    togyuVictorySmokeId = -1;
    work->characters = Queue_EVT_AT_ReadChr(task, tglbCharacters);
    TGLB_SetupCutscene(work);
    EventDebugRegister(3, TglbCleanupCallback, work, 36000);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_main_func(std::uintptr_t) {
    if (EV_GetShenmueFlag(TOGYU_RETRY_FLAG))
        EV_stepSetFlags(0, TOGYU_RETRY_FLAG);
    SetPlayerControlEnabled(0);
    SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_Togyu_Main_Callback, 5, 0x0b, sizeof(TogyuEventWork), TOGYU_EVENT_TOKEN);
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->phase = 0;
    work->nextState = 0;
    work->selectedOpponent = 0;
    work->opponents[0] = TOGYU_NAME;
    work->opponents[1] = TOGYU_INVALID;
    work->area = TGLB_AREA;
    const std::uint64_t initialMotionStorage = 96;
    std::memcpy(reinterpret_cast<std::byte *>(work) + offsetof(TogyuEventWork, initialMotionStorage), &initialMotionStorage, sizeof(initialMotionStorage));
    work->laterPhase = 0;
    work->savedNpcBatchCount = GetNpcBatchCountOverride(40);
    qteDirection = 0;
    work->task = task;
    work->smokeId = -1;
    togyuVictorySmokeId = -1;
    work->characters = Queue_EVT_AT_ReadChr(task, togyuCharacterNames.data());
    authorRetryActive = 0;
    TGLB_SetupCutscene(work);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void TGLB_SetupCutscene(TglbWork *work) {
    work->motionHandles[0] = 0;
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, tglbPackage, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, tglbPackage, 0, 0);
    FTBL.CreateEventCharacter(3, 0, TGLB_BASE);
    FTBL.EV_FreeAuthorPak(1, "0275");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0275A000");
    FTBL.QueueExtraTelop("外門頂肘", 99);
    FTBL.qteBattleUtil(0, 0, 0, 0, 0);
    FTBL.vfmDispatchControl(20, 0, 0, 1);
    FTBL.SetMapControlStatusFlag(0, 1);
    FTBL.SetNewWindPhaseAndSpeed(32768, .25f);
    FTBL.EV_EventSetUpHelpIcon_0(20, 0);
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.FinishLoading();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_SetupCutscene(TogyuEventWork *work) {
    work->motionHandles[0] = 0;
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>(togyuPackage), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>(togyuPackage), 0);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, TOGYU_BASE);
    EV_FreeAuthorPak(1, togyuAuthorBank);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene(togyuAudioBank);
    QueueExtraTelop(togyuSetupTelop, 99);
    qteBattleUtil(BattleQteMode::Load);
    vfmDispatchControl(FightControlOp::GaugeResources, shen_name{}, 0, 1);
    SetMapControlStatusFlag(0, 1);
    SetNewWindPhaseAndSpeed(32768, 0.25f);
    EV_EventSetUpHelpIcon_0(HELP_TOPIC_FREE_BATTLE, 0);
    shenSetClockAndCompassRenderTo(1);
    FinishLoading();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void TGLB_ArrangeSpectators(void) {
    FTBL.EV_AT_SetPos(SHEN_NAME4('J', 'O', 'P', '_'), 0x78000000, &tglbJopPosition);
    FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'G', 'T', '_'), 0x78000000, &tglbSgtPosition);
    FTBL.EV_AT_SetPos(SHEN_NAME4('a', '5', '3', '2'), 0x78000000, &tglbSgtPosition);
    FTBL.EV_AT_SetPos(SHEN_NAME4('W', 'O', 'N', '_'), 0x78000000, &tglbWonPosition);
    FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), 0x78000000, &tglbRenPosition);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('J', 'O', 'P', '_'), 0x78000000, &tglbJopRotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'G', 'T', '_'), 0x78000000, &tglbSgtRotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '5', '3', '2'), 0x78000000, &tglbSpectatorRotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('W', 'O', 'N', '_'), 0x78000000, &tglbWonRotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'E', 'N', '_'), 0x78000000, &tglbRenRotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 0x6017, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 0x6018, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 0x601b, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0x6019, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 71, 0, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 71, 0, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 71, 0, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 71, 0, 0);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_ArrangeSpectators() {
    for (std::size_t i = 0; i < togyuArrangementCharacters.size(); ++i)
        EV_AT_SetPos(togyuArrangementCharacters[i], EventTransformFlags::World | EventTransformFlags::AllAxes, togyuArrangementPositions[i]);
    for (std::size_t i = 0; i < togyuArrangementCharacters.size(); ++i)
        EV_AT_SetAngY(togyuArrangementCharacters[i], EventTransformFlags::World | EventTransformFlags::AllAxes, togyuArrangementRotations[i]);
    for (std::size_t i = 0; i < togyuArrangementMotionCharacters.size(); ++i)
        mtwkRequestMotion(scenFindMotionwork(togyuArrangementMotionCharacters[i]), togyuArrangementMotions[i], MotionRegion::LowerBody);
    for (shen_name name : togyuArrangementMotionCharacters)
        mtwkSetRegionFlag(scenFindMotionwork(name), 71, 0, MotionRegion::LowerBody);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void TGLB_ArrangeCharacters(TglbWork *work) {
    shen_name opponent = work->opponents[work->selectedOpponent];
    SetTglbCharacterHidden(SHEN_NAME4('S', 'Y', 'E', '_'), 1);
    SetTglbCharacterHidden(SHEN_NAME4('S', 'R', 'Y', '_'), 1);
    SetTglbCharacterHidden(opponent, 0);
    FTBL.AT_SetLocalBaseChara(TGLB_RYO, 0xffffffffu);
    FTBL.AT_SetLocalBaseChara(TGLB_TGY, 0xffffffffu);
    FTBL.EV_AT_SetPos(TGLB_RYO, 0x78000000, &tglbRyoPosition);
    FTBL.EV_AT_SetPos(TGLB_TGY, 0x78000000, &tglbOpponentPosition);
    FTBL.EV_AT_SetAngY_0(TGLB_RYO, 0x78000000, &tglbRyoRotation, 0);
    FTBL.EV_AT_SetAngY_0(TGLB_TGY, 0x78000000, &tglbOpponentRotation, 0);
    TGLB_ArrangeSpectators();
    FTBL.SetScenarioCharacterType(opponent, 7);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_ArrangeCharacters(TogyuEventWork *work) {
    const shen_name opponent = work->opponents[work->selectedOpponent];
    EV_DisableCharacterDisplay(TOGYU_SYE);
    EV_ToggleCharacterFlag(TOGYU_SYE);
    EV_DisableCharacterDisplay(TOGYU_SRY);
    EV_ToggleCharacterFlag(TOGYU_SRY);
    EV_EnableCharacterDisplay(opponent);
    EV_EnsureCharacterDraw(opponent);
    AT_SetLocalBaseChara(TOGYU_RYO, TOGYU_INVALID);
    AT_SetLocalBaseChara(TOGYU_NAME, TOGYU_INVALID);
    EV_AT_SetPos(TOGYU_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, togyuRyoPosition);
    EV_AT_SetPos(TOGYU_NAME, EventTransformFlags::World | EventTransformFlags::AllAxes, togyuOpponentPosition);
    EV_AT_SetAngY(TOGYU_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, togyuRyoRotation);
    EV_AT_SetAngY(TOGYU_NAME, EventTransformFlags::World | EventTransformFlags::AllAxes, togyuOpponentRotation);
    TGLB_ArrangeSpectators();
    SetScenarioCharacterType(opponent, CharacterTypeModelShadow);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
TglbWork *InitializeTglbWork(HLibTask *task) {
    TglbWork *work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->phase = 0;
    work->nextState = 0;
    work->selectedOpponent = 0;
    work->opponents[0] = TGLB_TGY;
    work->opponents[1] = 0xffffffffu;
    work->area = TGLB_NAME;
    work->initialMotionStorage = 96;
    work->motionHandles[0] = 0;
    work->laterPhase = 0;
    work->savedNpcBatchCount = FTBL.GetNpcBatchCountOverride(40);
    tglbQteDirection = 0;
    return work;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void TglbCleanupCallback(void *data) {
    TGLB_Cleanup(data);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void TGLB_Cleanup(TglbWork *work) {
    int i;
    FTBL.EV_authSceneCtrl(-10);
    EventDebugUnregister(3);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TGLB_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(TGLB_TGY));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')));
    ET_AT_KillWork(work->characters);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScenarioCharacterKillMode(TGLB_BASE, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(TGLB_RYO), 71, 0, 0);
    FreeTogyuSmoke(work);
    FTBL.qteBattleUtil(12, 0, 0, 0, 0);
    if (FTBL.vfmDispatchControl(20, 0, 0, -1))
        FTBL.vfmDispatchControl(20, 0, 0, 0);
    for (i = 0; work->motionHandles[i]; ++i)
        FTBL.DeleteMotion((void *)work->motionHandles[i]);
    FTBL.EV_FreeAuthorPak(0, "0275");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, tglbPackage, 0, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('0', '2', '7', '6'), 2);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_Cleanup(TogyuEventWork *work) {

    (void)IsAuthorMultichannelAudioEnabled();
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    for (shen_name name : togyuHandCharacters)
        hndlSetFlags(ctrlGetScenarioChara(name));
    ET_AT_KillWork(work->characters);
    SetPlayerControlEnabled(0);
    SetCharaKill(TOGYU_BASE, 1);
    mtwkSetRegionFlag(scenFindMotionwork(TOGYU_RYO), 71, 0, MotionRegion::LowerBody);
    if (work->smokeId != -1) {
        SuspendParticleEffect(0, work->smokeId);
        FreeParticleEffect(0, work->smokeId);
        work->smokeId = -1;
    }
    qteBattleUtil(BattleQteMode::FreeSprites);
    if (vfmDispatchControl(FightControlOp::GaugeResources, shen_name{}, 0, -1))
        vfmDispatchControl(FightControlOp::GaugeResources, shen_name{}, 0, 0);
    const std::uint32_t *motion = work->motionHandles.data();
    while (*motion) {
        DeleteMotion(static_cast<std::int32_t>(*motion));
        ++motion;
    }
    EV_FreeAuthorPak(0, togyuAuthorBank);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>(togyuPackage), 0);
    sbtLoadProgram();
    shenSetClockAndCompassRenderTo(0);
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_scenQueueLoad(g_actNumber, TOGYU_EXIT_SCENE, 2);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void SetTglbCharacterHidden(shen_name character, int hidden) {
    if (hidden) {
        FTBL.EV_DisableCharacterDisplay(character);
        FTBL.EV_ToggleCharacterFlag(character);
    } else {
        FTBL.EV_EnableCharacterDisplay(character);
        FTBL.EV_EnsureCharacterDraw(character);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
void EVT_Togyu_Main_Callback(void *data) {
    TglbWork *work = data;
    shen_name opponent = work->opponents[work->selectedOpponent];
    switch (work->phase) {
    case 0:
        EventDebugCheck(3, 4);
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')));
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')));
        FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1, 0, 0);
        FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1, 0, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1, areaLoopHandPoses[0], 1);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0, areaLoopHandPoses[0], 1);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')), 1, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')), 1, 0, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')), 1, areaLoopHandPoses[0], 1);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'G', 'Y', '_')), 0, areaLoopHandPoses[0], 1);
        FTBL.ST_LoadTitleFade();
        tglbCurrentSound = 0;
        work->phase = 1;
        break;
    case 1: {
        HLibTask *task;
        TglbSmokeWork *smoke;
        int hp;
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.EV_LoadAudio("0275A000", 0);
        FTBL.BeginSecondarySampleExecution(0);
        if (!tglbCurrentSound) {
            tglbCurrentSound = ((TglbAllocateMaterialSound)FTBL.AllocateMaterialSoundEffect)(3465);
            if (tglbCurrentSound)
                FTBL.ExecuteAicaCommand_Wrapper(tglbCurrentSound, 0xa6, 127);
        }
        TGLB_ArrangeCharacters(work);
        work->phase = 2;
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
        if (tglbSmokeTask)
            FTBL.HLib_DestroyTaskInternal(tglbSmokeTask);
        tglbSmokeTask = FTBL.HLib_EnqueueTaskWithParameter(TogyuSmokeControlCallback, 6, 11, sizeof(TglbSmokeWork), SHEN_NAME4('S', 'M', 'O', 'K'));
        smoke = FTBL.HLib_GetTaskParameter(tglbSmokeTask);
#else
        task = FTBL.HLib_EnqueueTaskWithParameter(TogyuSmokeControlCallback, 6, 11, sizeof(TglbSmokeWork), TGLB_TASK);
        smoke = FTBL.HLib_GetTaskParameter(task);
#endif
        smoke->event = work;
        smoke->mode = 0;
        FTBL.LoadBlurModelForCharacter_0(TGLB_RYO, "RYO_B.MT7", 1);
        FTBL.LoadBlurModelForCharacter_0(opponent, "TGY_B.MT7", 1);
        FTBL.shenStartFGST(10, 10, 0, 0);
        FTBL.vfmDispatchControl(2, 0, tglbPackage, 1);
        FTBL.EV_vfBattleUtil(3, 8, 1);
        hp = FTBL.vfmDispatchControl(14, 142, 0, -1) * 100 + 300;
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(TGLB_RYO), 0, 0, 0, hp, 0);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(opponent), 0, 1, 1, 800, 8);
        FTBL.vfCopyPosFromEntity(0, 0, 256.32000732421875f, 135.17999267578125f, 5);
        FTBL.EV_vfBattleUtil(3, 0x100, 1);
        FTBL.EV_vfBattleUtil(1, 2, 1);
        FTBL.EV_vfBattleUtil(3, 0x1000, 1);
        break;
    }
    case 2:
        work->phase = 3;
        break;
    case 3:
        FTBL.HLib_SetCurrentTaskTo(EVT_BattleEntry_Callback);
        work->phase = 4;
        break;
    case 4:
        if (work->nextState == 3)
            work->phase = 5;
        else if (work->nextState == 2)
            work->phase = 6;
        else
            work->phase = 6;
        break;
    case 5:
        work->phase = 9;
        break;
    case 6: {
        int delay = GetTglbRetryDelay(work);
        FTBL.HLib_SetupTaskDelay(delay);
        work->phase = 7;
        break;
    }
    case 7:
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '2'));
        FTBL.HLib_SetupTaskDelay(60);
        work->phase = 8;
        break;
    case 8:
        FTBL.ST_LoadTitleFade();
        work->phase = 1;
        work->nextState = 0;
        work->laterPhase = 0;
        break;
    case 9:
        TGLB_Cleanup(work);
        break;
    }
    FTBL.DebugLogToFileRemoved("TGY %d\n", work->phase);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_Togyu_Main_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    const shen_name opponent = work->opponents[work->selectedOpponent];
    switch (work->phase) {
    case 0:
        for (shen_name name : togyuHandCharacters)
            SetLowQualityHands(ctrlGetScenarioChara(name));
        (void)FindMotionWork(ctrlGetScenarioChara(TOGYU_RYO));
        (void)FindMotionWork(ctrlGetScenarioChara(TOGYU_NAME));
        for (shen_name name : togyuFighters) {
            SetHighModelXYZ(ctrlGetScenarioChara(name), 1, 1, 0);
            SetHighModelXYZ(ctrlGetScenarioChara(name), 1, 0, 0);
            ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(name), 1, reinterpret_cast<std::byte *>(idleHandCommands.data()), 1);
            ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(name), 0, reinterpret_cast<std::byte *>(idleHandCommands.data()), 1);
        }
        ST_LoadTitleFade();
        currentSound = nullptr;
        work->phase = 1;
        break;
    case 1:
        EV_spmBeginSampleExecute();
        EV_LoadAudio(togyuAudioBank, 0);
        BeginSecondarySampleExecution(0);
        if (!currentSound) {
            currentSound = AllocateMaterialSoundHandle(TOGYU_MAIN_SOUND);
            if (currentSound)
                ExecuteMaterialSoundHandleCommand(currentSound, 0xa6, 127);
        }
        TGLB_ArrangeCharacters(work);
        work->phase = 2;
        if (togyuSmokeTask)
            HLib::DestroyTaskInternal(togyuSmokeTask);
        QueueTogyuSmokeControl(work);
        LoadBlurModelForCharacter(TOGYU_RYO, "RYO_B.MT7", 1);
        LoadBlurModelForCharacter(opponent, "TGY_B.MT7", 1);
        shenStartFGST(10, 10, 0, 0);
        vfmDispatchControl(FightControlOp::Package, shen_name{}, reinterpret_cast<std::uintptr_t>(togyuPackage), 1);
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{8}, 1);
        {
            const std::int32_t hp = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_HEALTH_NIBBLE}, 0, -1));
            shenInitFightData(ctrlGetScenarioChara(TOGYU_RYO), nullptr, 0, 0, static_cast<std::uint16_t>(100 * (hp + 3)), 0);
        }
        shenInitFightData(ctrlGetScenarioChara(opponent), nullptr, 1, 1, 800, 8);
        vfCopyPosFromEntity(0, nullptr, togyuFightRingCentre.x, togyuFightRingCentre.y, togyuFightRingRadius);
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x100}, 1);
        EV_vfBattleUtil(FightBattleUtilOp::CombatCameraFlags, shen_name{2}, 1);
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x1000}, 1);
        break;
    case 2:
        work->phase = 3;
        break;
    case 3:
        HLib::SetCurrentTaskTo(EVT_BattleEntry_Callback);
        work->phase = 4;
        break;
    case 4:
        work->phase = work->nextState == 3 ? 5 : 6;
        break;
    case 5:
        work->phase = 9;
        break;
    case 6:
        HLib::SetupTaskDelay(30);
        work->phase = 7;
        break;
    case 7:
        Queue_ST_LoadTitleFadeIn(TOGYU_RETRY_TITLE);
        HLib::SetupTaskDelay(60);
        work->phase = 8;
        break;
    case 8: {
        ST_LoadTitleFade();
        const std::uint64_t phaseAndResult = 1;
        std::memcpy(reinterpret_cast<std::byte *>(work) + offsetof(TogyuEventWork, phase), &phaseAndResult, sizeof(phaseAndResult));
        work->laterPhase = 0;
        break;
    }
    case 9:
        TGLB_Cleanup(work);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
int GetTglbRetryDelay(TglbWork *work) {
    return 30;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleEntry_Callback(void *data) {
    TglbWork *work = data;
    shen_name opponent = work->opponents[work->selectedOpponent];
    EVT_AT_SetPos(TGLB_RYO, 0xffffffffu, 252.4f, 244, 136.68f, 0);
    EVT_AT_SetAngY(TGLB_RYO, 0xffffffffu, 270, 0);
    EVT_AT_SetPos(opponent, 0xffffffffu, 256.76f, 244, 137.4f, 0);
    EVT_AT_SetAngY(opponent, 0xffffffffu, 90, 0);
    EVT_AT_SetMot(TGLB_RYO, 6880, 0, 1, 0, 0);
    EVT_AT_SetMot(TGLB_TGY, 6880, 0, 1, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 0, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 0, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 0, 0, 0);
    FTBL.SetCharacterFaceParameters(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 0, 1, 0);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 4, 1);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 4, 1);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 4, 1);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 4, 1);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 4, 1);
    FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 4, 1);
    FTBL.HLib_SetCurrentTaskTo(EVT_BattlePreEvent_Callback);
    FTBL.HLib_SetupTaskDelay(1);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleEntry_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    const shen_name opponent = work->opponents[work->selectedOpponent];
    EventSetPosition position{0, TOGYU_RYO, TOGYU_INVALID, togyuRyoPosition, 0};
    EVT_AT_SetPosRot(&position);
    EventSetAngle angle{0, TOGYU_RYO, TOGYU_INVALID, 270, 0};
    EVT_AT_SetAngY_Callback(&angle);
    position.character = opponent;
    position.position = togyuOpponentPosition;
    EVT_AT_SetPosRot(&position);
    angle.character = opponent;
    angle.degrees = 90;
    EVT_AT_SetAngY_Callback(&angle);
    EventSetMotion motion{0, TOGYU_RYO, TOGYU_ENTRY_MOTION, 0, 1, 0, 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(TOGYU_ENTRY_MOTION);
    motion.character = TOGYU_NAME;
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(TOGYU_ENTRY_MOTION);
    for (shen_name name : togyuSpectators)
        (void)FindMotionWork(ctrlGetScenarioChara(name));
    for (shen_name name : togyuSpectators) {
        SetHighModelXYZ(ctrlGetScenarioChara(name), 0, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(name), 0, 1, 0);
    }
    for (shen_name name : togyuSpectators)
        SetClothFlag(ctrlGetScenarioChara(name), 4, 1);
    HLib::SetCurrentTaskTo(EVT_BattlePreEvent_Callback);
    HLib::SetupTaskDelay(1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattlePreEvent_Callback(void *data) {
    EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 5);
    EVT_AT_SetMot(TGLB_RYO, 306, 0, 1, 0, 0);
    EVT_AT_SetMot(TGLB_TGY, 2070, 0, 1, 0x20000000, 0);
    EVT_AT_SetCam(5020, 0xffffffffu, 0xffffffffu, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(EVT_BattleStart_Callback);
    FTBL.HLib_SetupTaskDelay(60);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattlePreEvent_Callback(void *) {
    HLib::Task *const film = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 0x0b, sizeof(EventFilmControl), TOGYU_EVENT_TOKEN);
    RegisterEventTask(film);
    EventFilmControl *const fade = static_cast<EventFilmControl *>(HLib::GetTaskParameter(film));
    *fade = EventFilmControl{1, 30, 255, 0, 0, 0, 0, 0, 0, 0, 5};
    EventSetMotion motion{0, TOGYU_RYO, TOGYU_RYO_FIGHT_MOTION, 0, 1, 0, 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(TOGYU_RYO_FIGHT_MOTION);
    motion.character = TOGYU_NAME;
    motion.animation = TOGYU_OPPONENT_FIGHT_MOTION;
    motion.flags = 0x20000000U;
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(TOGYU_OPPONENT_FIGHT_MOTION);
    EventSetCamera camera{0, TOGYU_BATTLE_CAMERA, TOGYU_INVALID, TOGYU_INVALID, 0, {}, 0, 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    HLib::SetCurrentTaskTo(EVT_BattleStart_Callback);
    HLib::SetupTaskDelay(60);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleStart_Callback(void *data) {
    int reset;
    FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
    togyuBattleVoiceTask = QueueTogyuBattleVoiceControl();
    FTBL.HLib_SetCurrentTaskTo(EVT_BattleStart2_Callback);
    reset = 0;
    tglbQteBattleState = reset;
    tglbAuthorRetryActive = reset;
    tglbWaitCounter = reset;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleStart_Callback(void *) {
    vfmQueueFightStart(2, 99, 1, 0, -1);
    togyuBattleVoiceTask = QueueTogyuBattleVoiceControl();
    HLib::SetCurrentTaskTo(EVT_BattleStart2_Callback);
    qteBattleState = 0;
    waitCounter = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleStart2_Callback(void *data) {
    FTBL.EV_vfBattleUtil(4, 1, 0);
    FTBL.HLib_SetCurrentTaskTo(EVT_BattleWait_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleStart2_Callback(void *) {
    EV_vfBattleUtil(FightBattleUtilOp::FightModeFlags, shen_name{1}, 0);
    HLib::SetCurrentTaskTo(EVT_BattleWait_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleWait_Callback(void *data) {
    TglbWork *work = data;
    shen_name opponent = work->opponents[work->selectedOpponent];
    Vector3 position;
    if (!FTBL.IsFightActive()) {
        if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(TGLB_RYO)) == 2) {
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetCurrentTaskTo(EVT_BattleLose_Callback);
            return;
        }
        FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(EVT_BattleWait2_Callback);
        return;
    }
    if (togyuBattleVoiceTask) {
        if (FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(opponent), 0)) {
            if (FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(TGLB_RYO), 0) && !(FTBL.GetFightStateFlags() & 0x80000))
                goto updateLooks;
        }
        FTBL.HLib_DestroyTaskInternal(togyuBattleVoiceTask);
        FTBL.SetFlagForTaskData();
        togyuBattleVoiceTask = 0;
    }
updateLooks:
    if (tglbWaitCounter > 20) {
        FTBL.GetCharaPosition(TGLB_RYO, 5, &position, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), &position, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), &position, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), &position, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), &position, 0);
        tglbWaitCounter = 0;
    }
    ++tglbWaitCounter;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleWait_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    const shen_name opponent = work->opponents[work->selectedOpponent];
    if (IsFightActive()) {
        if (togyuBattleVoiceTask &&
            (!GetFightCharacterFlag(0, ctrlGetScenarioChara(opponent), 0) || !GetFightCharacterFlag(0, ctrlGetScenarioChara(TOGYU_RYO), 0) ||
                (GetFightTaskFlags() & 0x80000))) {
            HLib::DestroyTaskInternal(togyuBattleVoiceTask);
            BeginFightDialogueRetirement();
            togyuBattleVoiceTask = nullptr;
        }
        if (waitCounter > 20) {
            Vector3 position;
            EV_GetCharaPosition(TOGYU_RYO, 5, &position, EventTransformFlags::World);
            for (shen_name name : togyuLookCharacters)
                mtwkUpdateWithPosition(scenFindMotionwork(name), &position, 0);
            waitCounter = 0;
        }
        ++waitCounter;
    } else if (GetBtlStatus(ctrlGetScenarioChara(TOGYU_RYO)) == TOGYU_BATTLE_LOSS) {
        spmFadeOut();
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        HLib::SetCurrentTaskTo(EVT_BattleLose_Callback);
    } else {
        SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        HLib::SetCurrentTaskTo(EVT_BattleWait2_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleWait2_Callback(void *data) {
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 0, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 0, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 0, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 0, 3);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 0, 3);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 0, 3);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0, 3);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 4, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 4, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 4, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 4, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 4, 0);
        FTBL.SetClothFlag(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 4, 0);
        FTBL.HLib_SetCurrentTaskTo(EVT_ButtiAuthor_Callback);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleWait2_Callback(void *) {
    if (!filmCheckFadeTrackColour()) {
        TGLB_ClearSpectatorLooks();
        for (shen_name name : togyuSpectators)
            SetClothFlag(ctrlGetScenarioChara(name), 4, 0);
        HLib::SetCurrentTaskTo(EVT_ButtiAuthor_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_BattleLose_Callback(void *data) {
    TglbWork *work = data;
    int value = FTBL.vfmDispatchControl(14, 78, 0, -1);
    if (value > 0)
        --value;
    FTBL.vfmDispatchControl(14, 78, (void *)value, 1);
    value = FTBL.vfmDispatchControl(14, 142, 0, -1);
    if (value < 15)
        ++value;
    FTBL.vfmDispatchControl(14, 142, (void *)value, 1);
    FTBL.HLib_SetCurrentTaskTo(EVT_Togyu_Main_Callback);
    *(unsigned int *)work->reserved88 = 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_BattleLose_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    std::int32_t value = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, 0, -1));
    if (value > 0)
        --value;
    vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, static_cast<std::uintptr_t>(value), 1);
    value = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_HEALTH_NIBBLE}, 0, -1));
    if (value < 15)
        ++value;
    vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_HEALTH_NIBBLE}, static_cast<std::uintptr_t>(value), 1);
    HLib::SetCurrentTaskTo(EVT_Togyu_Main_Callback);
    const std::uint32_t zero = 0;
    std::memcpy(work->reserved090.data(), &zero, sizeof(zero));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_ButtiAuthor_Callback(void *data) {
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(-14);
    FTBL.EV_authSceneCtrl(-7);
    QueueTglbAuthorMain(TGLB_AU0);
    FTBL.HLib_SetCurrentTaskTo(EVT_ButtiAuthor2_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_ButtiAuthor_Callback(void *) {
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::SetCharaHQFlags);
    EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
    if (authorRetryActive > 0)
        EV_SetAuthorActiveTo(1);
    QueueTglbAuthorMain(TGLB_AUTHOR_AU_0);
    HLib::SetCurrentTaskTo(EVT_ButtiAuthor2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_ButtiAuthor2_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_ButtiAuthor3_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_ButtiAuthor2_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::SetCurrentTaskTo(EVT_ButtiAuthor3_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_ButtiAuthor3_Callback(void *data) {
    int active = FTBL.EV_authSceneCtrl(-1);
    if (!active) {
        FTBL.DebugLogToFileRemoved("BUTTI AUTH END");
        FTBL.EV_authSceneCtrl(-10);
        tglbQteAttempts = active;
        tglbQteDirection = active;
        tglbQteSuccesses = active;
        tglbQteFailures = active;
        FTBL.HLib_SetCurrentTaskTo(EVT_QteBattle2_Callback);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_ButtiAuthor3_Callback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
        qteAttempts = 0;
        qteDirection = 0;
        qteSuccesses = 0;
        qteFailures = 0;
        HLib::SetCurrentTaskTo(EVT_QteBattle2_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void EVT_OtherLooks_Callback(void *data) {
    Vector3 position;
    FTBL.GetCharaPosition(TGLB_RYO, 5, &position, 0x40000000);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), &position, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), &position, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), &position, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), &position, 0);
    FTBL.HLib_DestroyCurrentTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_OtherLooks_Callback(void *) {
    Vector3 position;
    EV_GetCharaPosition(TOGYU_RYO, 5, &position, EventTransformFlags::World);
    for (shen_name name : togyuLookCharacters)
        mtwkUpdateWithPosition(scenFindMotionwork(name), &position, 0);
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_BATTLE)
void TGLB_ClearSpectatorLooks(void) {
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'G', 'T', '_')), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('W', 'O', 'N', '_')), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('J', 'O', 'P', '_')), 0, 3);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0, 3);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_ClearSpectatorLooks() {
    for (shen_name name : togyuLookCharacters)
        mtwkUpdateWithPosition(scenFindMotionwork(name), nullptr, 0);
    for (shen_name name : togyuLookCharacters)
        mtwkUpdateWithPosition(scenFindMotionwork(name), nullptr, 3);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattle_Callback(void *data) {
    Vector3 right = {255.87f, 244, 134.48f};
    Vector3 left = {255.87f, 244, 134.48f};
    Vector3 *position;
    int angle;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(EVT_OtherLooks_Callback, 6, 11, TGLB_TASK);
    FTBL.HLib_SetupTimedTask(task, 1);
    if (tglbQteDirection) {
        position = &right;
        angle = 49152;
    } else {
        position = &left;
        angle = 16384;
    }
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(SHEN_NAME4('A', 'U', '_', '3'));
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(position);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(angle);
    FTBL.Matrix4x4_GetTransformMatrix(tglbAuthorTransform);
    FTBL.Author_SetPlacementMatrix(tglbAuthorTransform);
    FTBL.PopCurrentMatrix(0);
    tglbQteBattleState = 0;
    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattle2_Callback);
    FTBL.HLib_SetupTaskDelay(45);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattle_Callback(void *) {
    QueueTogyuOtherLooks();
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(TOGYU_AUTHOR_AU_3.name));
    PublishTogyuAuthorTransform();
    qteBattleState = 0;
    HLib::SetCurrentTaskTo(EVT_QteBattle2_Callback);
    HLib::SetupTaskDelay(45);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattle2_Callback(void *data) {
    TglbWork *work = data;
    int value = 0;
    switch (tglbQteBattleState) {
    case 0:
        FTBL.EV_authSceneCtrl(-2);
        tglbQteBattleState = 4;
        break;
    case 4:
        switch (tglbQteSuccesses) {
        case 0:
            value = GetTglbQteWaitFrames(14, 2);
            break;
        case 1:
            value = GetTglbQteWaitFrames(14, 3);
            break;
        case 2:
            value = GetTglbQteWaitFrames(14, 4);
            break;
        }
        FTBL.qteBattleUtil(8, 20, 6, value, 0);
        FTBL.DebugLogToFileRemoved("QteWait : %d\n", value);
        switch (tglbQteSuccesses) {
        case 0:
            FTBL.qteBattleUtil(9, 64, 2048, 0, 0);
            break;
        case 1:
            FTBL.qteBattleUtil(9, 64, 64, 2048, 0);
            break;
        case 2:
            FTBL.qteBattleUtil(9, 16, 64, 1, 2048);
            FTBL.qteBattleUtil(10, 0, 0, 0, 0);
            break;
        }
        FTBL.qteBattleUtil(1, 3, 0, 0, 0);
        FTBL.qteBattleUtil(2, 0, 0, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        tglbQteBattleState = 5;
        break;
    case 5:
        value = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
        if (value) {
            FTBL.qteBattleUtil(11, 0, 0, 0, 0);
            if (value == 1) {
                work->nextState = 3;
                ++tglbQteSuccesses;
                if (tglbQteSuccesses == 3) {
                    work->nextState = 3;
                    FTBL.HLib_SetCurrentTaskTo(EVT_SyueiAuthor_Callback);
                } else
                    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleSuccessPA_Callback);
            } else {
                work->nextState = 2;
                ++tglbQteFailures;
                if (tglbQteFailures == 1) {
                    TGLB_IncreaseQteDifficulty(14);
                    work->nextState = 2;
                    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleFailPA_Callback);
                } else
                    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleFailPA_Callback);
            }
            ++tglbQteAttempts;
        }
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattle2_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    switch (qteBattleState) {
    case 0:
        EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
        qteBattleState = 4;
        return;
    case 4: {
        std::int32_t frames = 0;
        if (qteSuccesses >= 0 && qteSuccesses <= 2) {
            const std::int32_t value =
                static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, 0, -1));
            frames = togyuQteWaitFrames[qteSuccesses][value == 0 ? 0 : value == 1 ? 1 : 2];
        }
        qteBattleUtil(BattleQteMode::SetWait, 20, 6, frames);
        EV_debug_log("TGLB\\eTGLB_et_tgy_battle.c", 1075, "QteWait : %d\n", frames);
        switch (qteSuccesses) {
        case 0:
            qteBattleUtil(BattleQteMode::SetFirstCommands, 64, 2048, 0, 0);
            break;
        case 1:
            qteBattleUtil(BattleQteMode::SetFirstCommands, 64, 64, 2048, 0);
            break;
        case 2:
            qteBattleUtil(BattleQteMode::SetFirstCommands, 16, 64, 1, 2048);
            qteBattleUtil(BattleQteMode::SetLastCommands, 0, 0, 0, 0);
            break;
        default:
            break;
        }
        qteBattleUtil(BattleQteMode::ResetStates, 3);
        qteBattleUtil(BattleQteMode::Queue);
        qteBattleUtil(BattleQteMode::Start);
        qteBattleState = 5;
        return;
    }
    case 5: {
        const std::int64_t result = qteBattleUtil(BattleQteMode::GetResult);
        if (!result)
            break;
        qteBattleUtil(BattleQteMode::Retire);
        if (result == 1) {
            work->nextState = 3;
            ++qteSuccesses;
            if (qteSuccesses == 3) {
                work->nextState = 3;
                HLib::SetCurrentTaskTo(EVT_SyueiAuthor_Callback);
            } else
                HLib::SetCurrentTaskTo(EVT_QteBattleSuccessPA_Callback);
        } else {
            work->nextState = 2;
            ++qteFailures;
            if (qteFailures == 1) {
                TGLB_IncreaseQteDifficulty();
                work->nextState = 2;
            }
            HLib::SetCurrentTaskTo(EVT_QteBattleFailPA_Callback);
        }
        ++qteAttempts;
        break;
    }
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleSuccessPA_Callback(void *data) {
    Vector3 right = {255.87f, 244, 134.48f};
    Vector3 left = {255.87f, 244, 134.48f};
    Vector3 *position;
    int angle;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(EVT_OtherLooks_Callback, 6, 11, TGLB_TASK);
    FTBL.HLib_SetupTimedTask(task, 1);
    if (tglbQteDirection) {
        position = &right;
        angle = 49152;
    } else {
        position = &left;
        angle = 16384;
    }
    FTBL.EV_authSceneCtrl(-4);
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(SHEN_NAME4('A', 'U', '_', '4'));
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(position);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(angle);
    FTBL.Matrix4x4_GetTransformMatrix(tglbAuthorTransform);
    FTBL.Author_SetPlacementMatrix(tglbAuthorTransform);
    FTBL.PopCurrentMatrix(0);
    if (tglbQteAttempts == 1) {
        EVT_AT_SetVoice("0275A014", 0);
        EVT_AT_SetVoice("0275E017", 10);
        EVT_AT_SetVoice("0275E018", 35);
        EVT_AT_SetVoice("0275E019", 110);
    } else {
        EVT_AT_SetVoice("0275A015", 0);
        EVT_AT_SetVoice("0275E020", 15);
        EVT_AT_SetVoice("0275E021", 50);
        EVT_AT_SetVoice("0275E022", 140);
    }
    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleSuccessPA2_Callback);
    FTBL.HLib_SetupTaskDelay(108);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattleSuccessPA_Callback(void *) {
    QueueTogyuOtherLooks();
    EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(TOGYU_AUTHOR_AU_4.name));
    PublishTogyuAuthorTransform();
    const std::array<const char *, 4> &voices = qteAttempts == 1 ? togyuFirstSuccessVoices : togyuLaterSuccessVoices;
    const std::array<std::int32_t, 3> &delays = qteAttempts == 1 ? togyuFirstSuccessVoiceDelays : togyuLaterSuccessVoiceDelays;
    EV_PlayDialogue(voices[0]);
    for (std::size_t i = 0; i < delays.size(); ++i)
        EVT_AT_SetVoice(voices[i + 1], 1, delays[i]);
    HLib::SetCurrentTaskTo(EVT_QteBattleSuccessPA2_Callback);
    HLib::SetupTaskDelay(108);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleSuccessPA2_Callback(void *data) {
    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattle_Callback);
    if (tglbQteDirection == 0)
        tglbQteDirection = 1;
    else
        tglbQteDirection = 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattleSuccessPA2_Callback(void *) {
    HLib::SetCurrentTaskTo(EVT_QteBattle_Callback);
    qteDirection = qteDirection == 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleFailPA_Callback(void *data) {
    Vector3 right = {255.87f, 244, 134.48f};
    Vector3 left = {255.87f, 244, 134.48f};
    Vector3 *position;
    int angle;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(EVT_OtherLooks_Callback, 6, 11, TGLB_TASK);
    FTBL.HLib_SetupTimedTask(task, 1);
    if (tglbQteDirection) {
        position = &right;
        angle = 49152;
    } else {
        position = &left;
        angle = 16384;
    }
    FTBL.EV_authSceneCtrl(-4);
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(SHEN_NAME4('A', 'U', '_', '5'));
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    FTBL.matrix_stack_TranslateVector(position);
    FTBL.Matrix4x4_RotateAroundY_Wrapper(angle);
    FTBL.Matrix4x4_GetTransformMatrix(tglbAuthorTransform);
    FTBL.Author_SetPlacementMatrix(tglbAuthorTransform);
    FTBL.PopCurrentMatrix(0);
    TGLB_ClearSpectatorLooks();
    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleFailPA1_Callback);
    FTBL.HLib_SetupTaskDelay(270);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattleFailPA_Callback(void *) {
    QueueTogyuOtherLooks();
    EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    if (authorRetryActive > 0)
        EV_SetAuthorActiveTo(1);
    authorRetryActive = 1;
    EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(TOGYU_AUTHOR_AU_5.name));
    PublishTogyuAuthorTransform();
    TGLB_ClearSpectatorLooks();
    HLib::SetCurrentTaskTo(EVT_QteBattleFailPAAuthWait_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleFailPA1_Callback(void *data) {
    FTBL.spmFadeOut(0);
    FTBL.HLib_SetCurrentTaskTo(EVT_Togyu_Main_Callback);
    FTBL.HLib_SetupTaskDelay(30);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattleFailPA1_Callback(void *) {
    spmFadeOut();
    HLib::SetCurrentTaskTo(EVT_Togyu_Main_Callback);
    HLib::SetupTaskDelay(30);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleFailPAAuthWait_Callback(void *data) {
    if (!FTBL.EV_authSceneCtrl(-1) && !FTBL.filmCheckFadeTrackColour()) {
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '2'));
        FTBL.HLib_SetCurrentTaskTo(EVT_QteBattleRetry_Callback);
        FTBL.HLib_SetupTaskDelay(90);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_QteBattleFailPAAuthWait_Callback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        if (static_cast<std::uint32_t>(GetAuthorFlags()))
            SetScreenFilmFade(1, 0, 0, 0, 0, 255, 0, 0, 0);
        HLib::SetCurrentTaskTo(EVT_QteBattleFailPA1_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_QteBattleRetry_Callback(void *data) {
    FTBL.ST_LoadTitleFade();
    FTBL.SetScreenFilmFade(20, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_LoadAudio("0275A000", 0);
    FTBL.BeginSecondarySampleExecution(0);
    tglbQteDirection = 0;
    tglbQteSuccesses = 0;
    tglbQteFailures = 0;
    FTBL.HLib_SetCurrentTaskTo(EVT_QteBattle_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_SyueiAuthor_Callback(void *data) {
    if (!FTBL.cvsHasValidConverseData(0)) {
        TGLB_ClearSpectatorLooks();
        SuspendTogyuSmoke(data);
        FTBL.SetNewWindPhaseAndSpeed(32768, .05f);
        FTBL.HLib_SetCurrentTaskTo(EVT_SyueiAuthor0_Callback);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_SyueiAuthor_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    if (!cvsHasValidConverseData(nullptr)) {
        TGLB_ClearSpectatorLooks();
        SuspendTogyuSmoke(work, 0);
        SetNewWindPhaseAndSpeed(32768, 0.05f);
        HLib::SetCurrentTaskTo(EVT_SyueiAuthor0_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_SyueiAuthor0_Callback(void *data) {
    FTBL.HLib_SetCurrentTaskTo(EVT_SyueiAuthor1_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_SyueiAuthor0_Callback(void *) {
    HLib::SetCurrentTaskTo(EVT_SyueiAuthor1_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_SyueiAuthor1_Callback(void *data) {
    FTBL.EV_authSceneCtrl(-11);
    SetTglbCharacterHidden(SHEN_NAME4('S', 'Y', 'E', '_'), 0);
    FTBL.EV_authSceneCtrl(-7);
    FTBL.EV_authSceneCtrl(-14);
    FTBL.EV_authSceneCtrl(TGLB_AU8);
    FTBL.HLib_SetCurrentTaskTo(EVT_SyueiAuthor2_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_SyueiAuthor1_Callback(void *) {
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    EV_EnableCharacterDisplay(TOGYU_SYE);
    EV_EnsureCharacterDraw(TOGYU_SYE);
    EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
    EV_authSceneCtrl(AuthSceneCtrl::SetCharaHQFlags);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(TGLB_AUTHOR_AU_8.name));
    HLib::SetCurrentTaskTo(EVT_SyueiAuthor2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_SyueiAuthor2_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_SyueiAuthor3_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_SyueiAuthor2_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::SetCurrentTaskTo(EVT_SyueiAuthor3_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_SyueiAuthor3_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1)) {
        switch (FTBL.EV_authSceneCtrl(-6)) {
        case 242:
            FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, tglbPackage, 0, 0);
            FTBL.EV_lightLoad(SHEN_NAME4('l', '5', '0', '1'));
            FTBL.ExecuteAicaCommand_Wrapper(tglbCurrentSound, 0xa6, 0);
            break;
        case 510:
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
            UpdateTogyuSmoke(data);
            FTBL.ExecuteAicaCommand_Wrapper(tglbCurrentSound, 0xa6, 127);
            break;
        case 990:
            FTBL.SetNewWindPhaseAndSpeed(32768, .25f);
            tglbQteBattleState = 0;
            FTBL.HLib_SetCurrentTaskTo(EVT_GaimonQte_Callback);
            SetTglbCharacterHidden(SHEN_NAME4('S', 'Y', 'E', '_'), 1);
            break;
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_SyueiAuthor3_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        return;
    const std::int32_t frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    switch (frame) {
    case 242:
        EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>(togyuPackage), 0);
        LGHT_Parser_Internal(TOGYU_LIGHT.name);
        ExecuteMaterialSoundHandleCommand(currentSound, 0xa6, 0);
        break;
    case 510:
        ReinitializeLights(1);
        SetLightFlagForIndex(0, 2);
        SetLightEntryIndex(0, 1);
        UpdateTogyuSmoke(work);
        ExecuteMaterialSoundHandleCommand(currentSound, 0xa6, 127);
        break;
    case 990:
        SetNewWindPhaseAndSpeed(32768, 0.25f);
        qteBattleState = 0;
        HLib::SetCurrentTaskTo(EVT_GaimonQte_Callback);
        EV_DisableCharacterDisplay(TOGYU_SYE);
        EV_ToggleCharacterFlag(TOGYU_SYE);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_GaimonQte_Callback(void *data) {
    TglbWork *work = data;
    int result = GetTogyuGateQteResult();
    if (result) {
        if (result == 1) {
            work->nextState = 3;
            FTBL.HLib_SetCurrentTaskTo(EVT_WonAuthor_Callback);
        } else {
            TGLB_IncreaseQteDifficulty(14);
            work->nextState = 2;
            FTBL.HLib_SetCurrentTaskTo(EVT_LoseAuthor_Callback);
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_GaimonQte_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    const std::int64_t result = GetTogyuGateQteResult();
    if (!result)
        return;
    if (result == 1) {
        work->nextState = 3;
        HLib::SetCurrentTaskTo(EVT_WonAuthor_Callback);
    } else {
        TGLB_IncreaseQteDifficulty();
        work->nextState = 2;
        HLib::SetCurrentTaskTo(EVT_LoseAuthor_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_WonAuthor_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.EV_authSceneCtrl(-4);
    if (tglbCurrentSound) {
        FTBL.StopMaterialSoundEffect(tglbCurrentSound);
        tglbCurrentSound = 0;
    }
    if (togyuVictorySmokeId == -1)
        togyuVictorySmokeId = CreateTogyuVictorySmoke();
    ConfigureTogyuVictorySmoke();
    FTBL.EV_authSceneCtrl(-11);
    FTBL.EV_authSceneCtrl(-14);
    QueueTglbAuthorMain(TGLB_AU1);
    FTBL.HLib_SetCurrentTaskTo(EVT_WonAuthor2_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_WonAuthor_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    if (currentSound) {
        FreeMaterialSoundHandle(currentSound);
        currentSound = nullptr;
    }
    if (togyuVictorySmokeId == -1)
        togyuVictorySmokeId = CreateTogyuVictorySmoke();
    ConfigureTogyuVictorySmoke();
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::SetCharaHQFlags);
    QueueTglbAuthorMain(TGLB_AUTHOR_AU_1);
    HLib::SetCurrentTaskTo(EVT_WonAuthor2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_WonAuthor2_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_WonAuthor3_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_WonAuthor2_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::SetCurrentTaskTo(EVT_WonAuthor3_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_WonAuthor3_Callback(void *data) {
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FreeTogyuVictorySmoke(data);
        FTBL.HLib_SetCurrentTaskTo(EVT_VictoryAuthor_Callback);
        return;
    }
    switch (FTBL.EV_authSceneCtrl(-6)) {
    case 1:
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'Y', 'E', '_')), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('J', 'O', 'P', '_')), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('W', 'O', 'N', '_')), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'G', 'T', '_')), 0, 1, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'R', 'Y', '_')), 0, 1, 0);
        break;
    case 220:
        SuspendTogyuSmoke(data);
        ConfigureTogyuVictorySmoke();
        FTBL.ResumeParticleEffect(0, togyuVictorySmokeId);
        FTBL.SetParticleEffectBirthRate(0, togyuVictorySmokeId, .1f);
        break;
    case 223:
    case 372:
        break;
    case 350:
        ConfigureTogyuVictorySmoke();
        FTBL.ResumeParticleEffect(0, togyuVictorySmokeId);
        break;
    case 361:
        FTBL.SetParticleEffectVelocity(0, togyuVictorySmokeId, &tglbVictoryFastVelocity, &tglbVictoryFastVariance);
        FTBL.SetParticleEffectVelocity(0, togyuVictorySmokeId, &tglbVictorySlowVelocity, &tglbVictorySlowVariance);
        FTBL.SetParticleEffectBirthRate(0, togyuVictorySmokeId, .1f);
        break;
    case 232:
    case 470:
        FTBL.SuspendParticleEffect(0, togyuVictorySmokeId);
        break;
    case 500:
        UpdateTogyuSmoke(data);
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_WonAuthor3_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        if (togyuVictorySmokeId != -1) {
            SuspendParticleEffect(0, togyuVictorySmokeId);
            FreeParticleEffect(0, togyuVictorySmokeId);
            togyuVictorySmokeId = -1;
        }
        HLib::SetCurrentTaskTo(EVT_VictoryAuthor_Callback);
        return;
    }
    switch (static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame))) {
    case 1:
        for (shen_name name : togyuSpectators) {
            SetHighModelXYZ(ctrlGetScenarioChara(name), 0, 0, 0);
            SetHighModelXYZ(ctrlGetScenarioChara(name), 0, 1, 0);
        }
        break;
    case 220:
        SuspendTogyuSmoke(work, 0);
        ConfigureTogyuVictorySmoke();
        ResumeParticleEffect(0, togyuVictorySmokeId);
        SetParticleEffectBirthRate(0, togyuVictorySmokeId, 0.1f);
        break;
    case 232:
    case 470:
        SuspendParticleEffect(0, togyuVictorySmokeId);
        break;
    case 350:
        ConfigureTogyuVictorySmoke();
        ResumeParticleEffect(0, togyuVictorySmokeId);
        break;
    case 361:
        SetParticleEffectVelocity(0, togyuVictorySmokeId, victorySmokeRiseVelocity, victorySmokeVerticalVariance);
        SetParticleEffectVelocity(0, togyuVictorySmokeId, victorySmokeSlowVelocity, victorySmokeVerticalVariance);
        SetParticleEffectBirthRate(0, togyuVictorySmokeId, 0.1f);
        break;
    case 500:
        UpdateTogyuSmoke(work);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_LoseAuthor_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.EV_authSceneCtrl(-4);
    FTBL.EV_authSceneCtrl(-10);
    FTBL.EV_authSceneCtrl(-14);
    QueueTglbAuthorMain(TGLB_AU2);
    FTBL.HLib_SetCurrentTaskTo(EVT_LoseAuthor2_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_LoseAuthor_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::SetCharaHQFlags);
    QueueTglbAuthorMain(TGLB_AUTHOR_AU_2);
    HLib::SetCurrentTaskTo(EVT_LoseAuthor2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_LoseAuthor2_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScenarioCharacterType(TGLB_TGY, 7);
        FTBL.HLib_SetCurrentTaskTo(EVT_VictoryAuthor3_Callback);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_LoseAuthor2_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        SetScenarioCharacterType(TOGYU_NAME, CharacterTypeModelShadow);
        HLib::SetCurrentTaskTo(EVT_VictoryAuthor3_Callback);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_VictoryAuthor3_Callback(void *data) {
    if (!FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_Togyu_Main_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_VictoryAuthor3_Callback(void *) {
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::SetCurrentTaskTo(EVT_Togyu_Main_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void TGLB_IncreaseQteDifficulty(unsigned int nibble) {
    int value = FTBL.vfmDispatchControl(14, 78, 0, -1);
    if (value < 2)
        FTBL.vfmDispatchControl(14, nibble | 0x40, (void *)(value + 1), 1);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_IncreaseQteDifficulty() {
    const std::int32_t value = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, 0, -1));
    if (value < 2)
        vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, static_cast<std::uintptr_t>(value + 1), 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
int GetTglbQteWaitFrames(unsigned int nibble, int stage) {
    switch (stage) {
    case 1:
    case 2:
        switch (FTBL.vfmDispatchControl(14, nibble | 0x40, 0, -1)) {
        case 0:
            return 16;
        case 1:
            return 20;
        default:
            return 24;
        }
    case 3:
        switch (FTBL.vfmDispatchControl(14, nibble | 0x40, 0, -1)) {
        case 0:
            return 24;
        case 1:
            return 30;
        default:
            return 36;
        }
    case 4:
        switch (FTBL.vfmDispatchControl(14, nibble | 0x40, 0, -1)) {
        case 0:
            return 32;
        case 1:
            return 40;
        default:
            return 48;
        }
    default:
        switch (FTBL.vfmDispatchControl(14, nibble | 0x40, 0, -1)) {
        case 0:
            return 40;
        case 1:
            return 50;
        default:
            return 60;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
int GetTogyuGateQteResult(void) {
    int result = 0;
    switch (tglbQteBattleState) {
    case 0:
        tglbQteBattleState = 4;
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("QteWait : %d\n", GetTglbQteWaitFrames(14, 2));
        FTBL.qteBattleUtil(8, 20, 6, GetTglbQteWaitFrames(14, 2), 0);
        FTBL.qteBattleUtil(9, 4, 1280, 0, 0);
        FTBL.qteBattleUtil(1, 3, 0, 0, 0);
        FTBL.qteBattleUtil(2, 0, 0, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        tglbQteBattleState = 5;
        break;
    case 5:
        result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
        if (result)
            FTBL.qteBattleUtil(11, 0, 0, 0, 0);
        break;
    }
    return result;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
std::int64_t GetTogyuGateQteResult() {
    switch (qteBattleState) {
    case 0:
        qteBattleState = 4;
        return 0;
    case 4: {
        std::int32_t value = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, 0, -1));
        std::int32_t frames = togyuQteWaitFrames[0][value == 0 ? 0 : value == 1 ? 1 : 2];
        EV_debug_log("TGLB\\eTGLB_et_tgy_battle.c", 1650, "QteWait : %d\n", frames);
        value = static_cast<std::int32_t>(vfmDispatchControl(FightControlOp::MotionNibble, shen_name{TOGYU_QTE_DIFFICULTY_NIBBLE}, 0, -1));
        frames = togyuQteWaitFrames[0][value == 0 ? 0 : value == 1 ? 1 : 2];
        qteBattleUtil(BattleQteMode::SetWait, 20, 6, frames);
        qteBattleUtil(BattleQteMode::SetFirstCommands, 4, 1280);
        qteBattleUtil(BattleQteMode::ResetStates, 3);
        qteBattleUtil(BattleQteMode::Queue);
        qteBattleUtil(BattleQteMode::Start);
        qteBattleState = 5;
        break;
    }
    case 5: {
        const std::int64_t result = qteBattleUtil(BattleQteMode::GetResult);
        if (result)
            qteBattleUtil(BattleQteMode::Retire);
        return result;
    }
    default:
        break;
    }
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_VictoryAuthor_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.EV_authSceneCtrl(-4);
    togyuVictorySmokeId = -1;
    SuspendTogyuSmoke(data);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_LoadAudio("0275A000", 1);
    SetTglbCharacterHidden(SHEN_NAME4('S', 'R', 'Y', '_'), 0);
    FTBL.EV_authSceneCtrl(-10);
    FTBL.EV_authSceneCtrl(-14);
    QueueTglbAuthorMain(TGLB_AU7);
    FTBL.HLib_SetCurrentTaskTo(EVT_VictoryAuthor2_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_VictoryAuthor_Callback(void *data) {
    TogyuEventWork *const work = static_cast<TogyuEventWork *>(data);
    ResetAuthorAudioState();

    (void)IsAuthorMultichannelAudioEnabled();
    (void)IsAuthorMultichannelAudioEnabled();
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    togyuVictorySmokeId = -1;
    SuspendTogyuSmoke(work, 0);
    EV_spmBeginSampleExecute();
    (void)IsAuthorMultichannelAudioEnabled();
    EV_LoadAudio(togyuAudioBank, 1);
    EV_EnableCharacterDisplay(TOGYU_SRY);
    EV_EnsureCharacterDraw(TOGYU_SRY);
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    EV_authSceneCtrl(AuthSceneCtrl::SetCharaHQFlags);
    QueueTglbAuthorMain(TGLB_AUTHOR_AU_7);
    HLib::SetCurrentTaskTo(EVT_VictoryAuthor2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_VictoryAuthor2_Callback(void *data) {
    if (FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_VictoryAuthorEnd_Callback);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void EVT_VictoryAuthor2_Callback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::SetCurrentTaskTo(EVT_VictoryAuthor3_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_QTE)
void EVT_VictoryAuthorEnd_Callback(void *data) {
    if (!FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_SetCurrentTaskTo(EVT_Togyu_Main_Callback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void TGLB_init_func() {
    qteBattleState = 0;
    qteAttempts = 0;
    qteDirection = 0;
    qteSuccesses = 0;
    qteFailures = 0;
    qteAuthorTransform = {};
    waitCounter = 0;
    togyuBattleVoiceTask = nullptr;
    togyuMotionVoiceIndex = 0;
    togyuVictorySmokeId = 0;
    currentSound = nullptr;
    togyuSmokeTask = nullptr;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueTogyuOtherLooks() {
    HLib::Task *const task = HLib::EnqueueTaskWithoutParameter(EVT_OtherLooks_Callback, 6, 0x0b, static_cast<std::int32_t>(TOGYU_EVENT_TOKEN.name));
    HLib::SetupTimedTask(task, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void PublishTogyuAuthorTransform() {
    const std::uint16_t yaw = qteDirection ? 49152 : 16384;
    Matrix4x4_Push();
    workTransformMatrix = transformMatrix_prePass;
    Matrix4x4::preTranslate(togyuAuthorPosition.x, togyuAuthorPosition.y, togyuAuthorPosition.z);
    Matrix4x4::RotateAroundY_Wrapper(yaw);
    qteAuthorTransform = workTransformMatrix;
    Author_SetPlacementMatrix(&qteAuthorTransform);
    Matrix4x4::Pop();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_TGLB_LIFECYCLE)
shen_name tglbCharacters[9] = {SHEN_NAME4('R', 'Y', 'O', '_'), SHEN_NAME4('S', 'Y', 'E', '_'), SHEN_NAME4('T', 'G', 'Y', '_'), SHEN_NAME4('R', 'E', 'N', '_'),
    SHEN_NAME4('J', 'O', 'P', '_'), SHEN_NAME4('W', 'O', 'N', '_'), SHEN_NAME4('S', 'G', 'T', '_'), SHEN_NAME4('S', 'R', 'Y', '_'), 0xffffffff};
Vector3 tglbRyoPosition = {252.399994f, 244.0f, 136.679993f};
Vector3 tglbOpponentPosition = {256.76001f, 244.0f, 137.399994f};
Vector3 tglbJopPosition = {247.759995f, 244.0f, 131.029999f};
Vector3 tglbSgtPosition = {248.190002f, 244.0f, 131.300003f};
Vector3 tglbWonPosition = {247.929993f, 244.0f, 132.130005f};
Vector3 tglbRenPosition = {263.269989f, 244.0f, 131.570007f};
Vector3 tglbArenaPosition6 = {247.520004f, 244.0f, 136.809998f};
Vector3 tglbArenaPosition7 = {261.290009f, 244.0f, 131.149994f};
Vector3 tglbArenaPosition8 = {261.970001f, 244.0f, 134.610001f};
Vector3i tglbRyoRotation = {0, 49152, 0};
Vector3i tglbOpponentRotation = {0, 16384, 0};
Vector3i tglbJopRotation = {0, 45511, 0};
Vector3i tglbSgtRotation = {0, 43690, 0};
Vector3i tglbSpectatorRotation = {0, 10922, 0};
Vector3i tglbWonRotation = {0, 49152, 0};
Vector3i tglbRenRotation = {0, 22755, 0};
Vector3i tglbArenaRotation7 = {0, 54613, 0};
Vector3i tglbArenaRotation8 = {0, 21845, 0};
Vector3i tglbArenaRotation9 = {0, 24576, 0};
Vector3 tglbVictoryVelocity = {0.0f, 0.00300000003f, 0.0f};
Vector3 tglbVictoryVariance = {0.0700000003f, 0.00300000003f, 0.0700000003f};
Vector3 tglbVictoryFastVelocity = {0.0f, 0.00300000003f, 0.0f};
Vector3 tglbVictoryFastVariance = {0.0f, 0.00200000009f, 0.0f};
Vector3 tglbVictorySlowVelocity = {0.0f, 0.00100000005f, 0.0f};
Vector3 tglbVictorySlowVariance = {0.0f, 0.00200000009f, 0.0f};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

const ScriptAreaDefinition tglbScriptDefinition{.areaId = TGLB_AREA, .field04 = 0, .init = TGLB_init_func, .main = TGLB_main_func};

} // namespace shenmue::s2

#endif
