#include "s2/areas/area_sfiz.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_qf00.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/event_voice.hpp"
#include "s2/extra_telop.hpp"
#include "s2/face.hpp"
#include "s2/fight.hpp"
#include "s2/game_runtime.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/particle_effects.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include "s2/world_render.hpp"
#include <cstring>

namespace shenmue::s2 {
namespace {
std::int32_t streetMotion{}, demonstrationMotion{}, izumiMotion{}, admissionUnused{};
Vector3 demonstrationCameraTarget{};
Vector3i demonstrationCameraRotation{};
void IzumiMainCallback(void *);
void EndIzumiBattleCallback(void *);
void SfizAdmissionNullsub();
void HideIzumiActors();
void SetupIzumiMap(float);
void EileenAuthorLightCallback(void *);
void IzumiQteAuthorCallback(void *);
void UpdateDemonstrationCamera();
std::int32_t LoadIzumiResources(IzumiEventWork *work);
std::int32_t OfferIzumiBattle(IzumiEventWork *work);
std::int32_t AcceptIzumiAuthoredFight(IzumiEventWork *work);
std::int32_t PayIzumiDemonstration(IzumiEventWork *work);
std::int32_t InsufficientIzumiCash(IzumiEventWork *work);
std::int32_t DeclineIzumiBattle(IzumiEventWork *work);
std::int32_t IzumiDemonstration(IzumiEventWork *work);
void IzumiBattleQte(IzumiEventWork *work);
std::int32_t FightIzumi(IzumiEventWork *work);
std::int32_t StartIzumiAuthor(IzumiEventWork *work);
std::int32_t IzumiVictoryAuthor(IzumiEventWork *work);
std::int32_t IzumiVictoryReply(IzumiEventWork *work);
void IzumiDefeatDialogue();
void EileenDefeatDialogue();
std::int32_t IzumiDefeat(IzumiEventWork *work);
std::int32_t IzumiDefeatReply(IzumiEventWork *work);
void QueueIzumiBattle(void *);
void InitializeIzumi();
void StartIzumi(std::uintptr_t);
#else
static void *motions[3];
static int reservedMotion[2];
static Vector3 demonstrationCameraTarget;
static Vector3i demonstrationCameraRotation;
static shen_name characters[] = {SFIZ_RYO, SFIZ_IZUMI, SFIZ_EILEEN, SFIZ_SF9, SFIZ_SFA,
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SFIZ_SFB,
#endif
    SFIZ_BOOKIE, SFIZ_INVALID};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int particleHandle = -1;
static Vector3 fightCamera = {207.2f, 109.3f, 92}, fightTarget = {207.2f, 108.1f, 87.5f};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void SfizAdmissionNullsub() {
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void IzumiQteAuthorCallback(void *) {
    if (EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame) == 200)
        ResumeParticleEffect(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle));
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t DeclineIzumiBattle(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B003", 1, 0); // @text EN: "Come again." | JA: "じゃあ、また来てくれよな。"
    EVT_AT_MenCtrl({.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 60});
    work->state = IzumiEventState::End;
    return 90;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void IzumiBattleQte(IzumiEventWork *work) {
    if (work->frame == 1) {
        if (!(EV_vfBattleUtil(FightBattleUtilOp::ActorField, SFIZ_IZUMI, 13) & 1))
            return;
        std::int32_t chance;
        if (GetFightCharacterFlag(0, ctrlGetCharaByName(SFIZ_IZUMI), 0) < 70)
            chance = 10;
        else if (GetFightCharacterFlag(0, ctrlGetCharaByName(SFIZ_IZUMI), 0) < 140)
            chance = 25;
        else
            chance = GetFightCharacterFlag(0, ctrlGetCharaByName(SFIZ_IZUMI), 0) < 250 ? 40 : 100;
        const std::uint32_t opponentFlags = EV_vfBattleUtil(FightBattleUtilOp::ActorField, SFIZ_IZUMI, 0);
        if (((EV_vfBattleUtil(FightBattleUtilOp::ActorField, SFIZ_RYO, 0) | opponentFlags) & 0x7d010) || (GetFightTaskFlags() & 0x10) ||
            shenGetRandomInt32(chance))
            return;
        qteBattleUtil(BattleQteMode::Load);
        qteBattleUtil(BattleQteMode::Queue);
        qteBattleUtil(BattleQteMode::Start);
        ++work->frame;
    } else if (work->frame == 2) {
        const std::int32_t result = static_cast<std::int32_t>(qteBattleUtil(BattleQteMode::GetResult));
        if (!result)
            return;
        if (result == 1) {
            vfmDispatchControl(FightControlOp::QueuedAction, SFIZ_RYO, 0x80000df, 1);
            work->frame = 1;
        } else if (GetFightCharacterFlag(0, ctrlGetCharaByName(SFIZ_RYO), 0) <= 90) {
            check_dead_status(1);
            SetIsSkySetup(0);
            EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
            hmdlSetFlagsFor(ctrlGetCharaByName(SFIZ_IZUMI), 0, 0, 0);
            hmdlSetFlagsFor(ctrlGetCharaByName(SFIZ_IZUMI), 0, 0, 0);
            QueueExtraTelop("IIIIIIIIII", 0x030000c0);
            EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
            QueueSkAuthorStart(work->task, static_cast<std::int32_t>(SFIZ_IZUMI_QTE.name), IzumiQteAuthorCallback, nullptr, 0);
            work->state = IzumiEventState::Defeat;
        } else {
            vfmDispatchControl(FightControlOp::QueuedAction, SFIZ_IZUMI, 0x8000a53, 1);
            HLib::SetupTaskDelay(15);
            ++work->frame;
        }
        qteBattleUtil(BattleQteMode::RetireAndFree);
    } else if (work->frame == 3) {
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{4}, 1);
        QueueExtraTelop("IIIIIIIIII", 0);
        ++work->frame;
    } else if (work->frame == 4) {
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{4}, 0);
        work->frame = 1;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t IzumiVictoryReply(IzumiEventWork *work) {
    if (work->frame == 1) {
        PlaySkSecondPrefixVoice(0, "B008");
        EventSetCamera camera{
            .cleanup = 0, .camera = 3000, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
        EVT_AT_SetCam_Callback(&camera);
        camCtrlDisableFilmBars();
        ++work->frame;
        return 120;
    }
    if (work->frame == 2) {
        work->frame = 3;
        AddInventoryItem(26, 1, 1);
        return 120;
    }
    if (work->frame == 3) {
        if (work->opponent.name == SFIZ_EILEEN.name) {
            EventSetCamera camera{
                .cleanup = 0, .camera = 3000, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
            EVT_AT_SetCam_Callback(&camera);
            camCtrlDisableFilmBars();
        }
        PlaySkSecondPrefixVoice(1, "B003");
        work->state = IzumiEventState::End;
        work->frame = 0;
        EVT_AT_MenCtrl({.cleanup = 1,
            .frames = 30,
            .startAlpha = 0,
            .startRed = 0,
            .startGreen = 0,
            .startBlue = 0,
            .targetAlpha = 255,
            .targetRed = 0,
            .targetGreen = 0,
            .targetBlue = 0,
            .delay = 60});
        return 90;
    }
    if (work->frame)
        return 0;
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    SetupIzumiMap(0);
    HideIzumiActors();
    EV_EnsureCharacterDraw(SFIZ_RYO);
    EV_EnableCharacterDisplay(SFIZ_RYO);
    EV_EnsureCharacterDraw(SFIZ_BOOKIE);
    EV_EnableCharacterDisplay(SFIZ_BOOKIE);
    PlaySkSecondPrefixVoice(0, "B007");
    EVT_AT_SetPos(SFIZ_RYO, EVENT_CHARACTER_INVALID, SFIZ_CONVERSATION_PLAYER_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_RYO, EVENT_CHARACTER_INVALID, 337.5f, 0);
    EVT_AT_SetPos(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, SFIZ_BOOKIE_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, 135, 0);
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000U, 0);
    EventSetCamera camera{
        .cleanup = 0, .camera = 3100, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    work->frame = work->opponent.name == SFIZ_IZUMI.name ? 1 : 3;
    return 50;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void IzumiDefeatDialogue() {
    EV_authSceneCtrl(AuthSceneCtrl::ShowFilmBars);
    if (areas::qf00FloorFbx2Placement.particleHandle != -1) {
        SuspendParticleEffect(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle));
        FreeParticleEffect(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle));
        areas::qf00FloorFbx2Placement.particleHandle = -1;
    }
    SetIsSkySetup(1);
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(SFIZ_IZUMI), Smile, 0, 1);
    EVT_AT_SetPos(SFIZ_IZUMI, EVENT_CHARACTER_INVALID, SFIZ_IZUMI_DEFEAT_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_IZUMI, EVENT_CHARACTER_INVALID, 180, 0);
    hmdlSetFlagsFor(ctrlGetCharaByName(SFIZ_IZUMI), 0, 8, 0);
    hmdlSetFlagsFor(ctrlGetCharaByName(SFIZ_IZUMI), 0, 8, 0);
    if (shenGetRandomInt32(2)) {
        const std::int32_t choice = shenGetRandomInt32(50);
        EventSetCamera camera{.cleanup = 0,
            .camera = choice ? 2500 : 2501,
            .eye = EVENT_CHARACTER_INVALID,
            .target = EVENT_CHARACTER_INVALID,
            .context = 0,
            .angle = 0,
            .delay = 0};
        EVT_AT_SetCam_Callback(&camera);
        camCtrlDisableFilmBars();
        EVT_AT_SetMot(SFIZ_IZUMI, 11651, 0, 1, 0x40000000U, 0);
    } else {
        EventSetCamera camera{
            .cleanup = 0, .camera = 2502, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
        EVT_AT_SetCam_Callback(&camera);
        camCtrlDisableFilmBars();
        EVT_AT_SetMot(SFIZ_IZUMI, 11652, 0, 1, 0x40000000U, 0);
    }
    AppendSkPendingVoice(1, SFIZ_IZUMI_DEFEAT_VOICES[shenGetRandomInt32(7)]);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void EileenDefeatDialogue() {
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(SFIZ_EILEEN), Normal, 0, 1);
    EVT_AT_SetMot(SFIZ_EILEEN, 11587, 0, 0.5f, 0x40000000U, 0);
    EVT_AT_SetPos(SFIZ_EILEEN, EVENT_CHARACTER_INVALID, SFIZ_EILEEN_DEFEAT_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_EILEEN, EVENT_CHARACTER_INVALID, 180, 0);
    EVT_AT_SetAngY(SFIZ_EILEEN, EVENT_CHARACTER_INVALID, 337.5f, 0);
    const std::int32_t choice = shenGetRandomInt32(2);
    EventSetCamera camera{
        .cleanup = 0, .camera = choice ? 2000 : 2010, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    AppendSkPendingVoice(0, SFIZ_EILEEN_DEFEAT_VOICES[shenGetRandomInt32(8)]);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t IzumiDefeat(IzumiEventWork *work) {
    if (!work->frame) {
        SetupIzumiMap(0);
        EV_DisableCharacterDisplay(SFIZ_RYO);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetHighModelXYZ(ctrlGetCharaByName(work->opponent), 1, 0, 0);
        SetHighModelXYZ(ctrlGetCharaByName(work->opponent), 1, 1, 0);
        if (work->opponent.name == SFIZ_IZUMI.name)
            IzumiDefeatDialogue();
        else
            EileenDefeatDialogue();
        ++work->frame;
        QueueSkPendingVoiceWait(work->task);
        return 0;
    }
    std::int32_t delay = 0;
    if (work->frame == 1) {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), EVENT_CHARACTER_TASK);
        RegisterEventTask(task);
        StepObjectDisplayWork *const display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task));
        display->cleanup = 1;
        display->character = SFIZ_RYO;
        display->delay = 60.0f;
        EventFilmControl film{.cleanup = 0,
            .frames = 60,
            .startAlpha = 255,
            .startRed = 0,
            .startGreen = 0,
            .startBlue = 0,
            .targetAlpha = 0,
            .targetRed = 0,
            .targetGreen = 0,
            .targetBlue = 0,
            .delay = 0};
        EVT_AT_MenCtrl_Callback(&film);
        ++work->frame;
        delay = 60;
    } else if (work->frame != 2)
        return 0;
    work->state = IzumiEventState::DefeatReply;
    work->frame = 0;
    return delay;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t IzumiDefeatReply(IzumiEventWork *work) {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EVT_AT_MenCtrl({.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 150});
    HideIzumiActors();
    EV_EnsureCharacterDraw(SFIZ_RYO);
    EV_EnableCharacterDisplay(SFIZ_RYO);
    EV_EnsureCharacterDraw(SFIZ_BOOKIE);
    EV_EnableCharacterDisplay(SFIZ_BOOKIE);
    PlaySkSecondPrefixVoice(0, "B006");
    EventSetCamera camera{
        .cleanup = 0, .camera = 3000, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(SFIZ_RYO, EVENT_CHARACTER_INVALID, SFIZ_CONVERSATION_PLAYER_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_RYO, EVENT_CHARACTER_INVALID, 337.5f, 0);
    EVT_AT_SetPos(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, SFIZ_BOOKIE_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, 135, 0);
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000U, 0);
    work->state = IzumiEventState::End;
    return 180;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeIzumi() {
    areas::qf00FloorFbx2Placement.particleHandle = -1;
    streetMotion = demonstrationMotion = izumiMotion = admissionUnused = 0;
    demonstrationCameraTarget = {};
    demonstrationCameraRotation = {};
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void StartIzumi(void *unused) {
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 207.7f, 107.1f, 94.2f, 0);
    EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 22.5f, 0);
#else
#endif
    QueueClearNpcs(QueueIzumiBattle, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLoadingBusy();
#endif
}
#else
void StartIzumi(std::uintptr_t) {
    SetPlayerControlEnabled(0);
    SetPlayerControlEnabled(0);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_NPCClear_Callback, 6, 0x0b, sizeof(StepNpcClearWork), EVENT_CHARACTER_TASK);
    RegisterEventTask(task);
    StepNpcClearWork *const work = static_cast<StepNpcClearWork *>(HLib::GetTaskParameter(task));
    work->callback = QueueIzumiBattle;
    work->callbackData = nullptr;
    work->reserved10 = 0;
    work->state = 0;
    work->delay = 3.0f;
    SfizAdmissionNullsub();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueIzumiBattle(void *unused) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(IzumiMainCallback, 5, 11, sizeof(IzumiEventWork), TASK_EVNT);
    IzumiEventWork *work = FTBL.HLib_GetTaskParameter(task);
    work->opponent = 0;
    work->phase.value = 0;
    work->characters = 0;
    work->task = task;
    work->phase.part.state = 0;
    work->phase.part.frame = 0;
    if (FTBL.EV_GetShenmueFlag(995))
        work->opponent = SFIZ_EILEEN;
    else
        work->opponent = SFIZ_IZUMI;
    work->characters = Queue_EVT_AT_ReadChr(task, characters);
    QueueEventAbort(3, EndIzumiBattleCallback, work, 100000);
}
#else
void QueueIzumiBattle(void *) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(IzumiMainCallback, 5, 0x0b, sizeof(IzumiEventWork), EVENT_CHARACTER_TASK);
    IzumiEventWork *const work = static_cast<IzumiEventWork *>(HLib::GetTaskParameter(task));
    work->opponent = shen_name{};
    work->state = IzumiEventState::Load;
    work->frame = 0;
    work->characters = nullptr;
    work->task = task;
    work->state = IzumiEventState::Load;
    work->frame = 0;
    work->opponent = EV_GetShenmueFlag(995) ? SFIZ_EILEEN : SFIZ_IZUMI;
    work->characters = Queue_EVT_AT_ReadChr(task, SFIZ_CHARACTERS);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int LoadIzumiResources(IzumiEventWork *work) {
    const char *path;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    register Vector3 *velocityPointer __asm__("r10");
    register Vector3 *variancePointer __asm__("r9");
    Vector3 position, volume, velocity, variance;
    float height, rate;
#endif
    FTBL.EV_SetNewSceneIndex();
    path = FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, path, "SFIZ", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "SFIZ", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "SFIZ", 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.qteBattleUtil(8, 15, 6, 20, 0);
    FTBL.qteBattleUtil(9, 1536, 2304, 0, 0);
    FTBL.qteBattleUtil(10, 0, 0, 0, 0);
    FTBL.qteBattleUtil(1, 0, 0, 0, 0);
    FTBL.qteBattleUtil(0, 0, 0, 0, 0);
#endif
    FTBL.EV_FreeAuthorPak(1, "0187");
    FTBL.EV_FreeAuthorPak(1, "0188");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    motions[0] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "STREET.MOT");
    motions[1] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "ZAKO.MOT");
    motions[2] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "SARAH.MOT");
#else
    SetSkVoicePrefix(0, "0187");
    SetSkVoicePrefix(1, "0188");
    motions[0] = (void *)-1;
    motions[1] = (void *)-1;
    motions[2] = (void *)-1;
    FTBL.EV_SetPlayerFlag(12, 1021, 1);
#endif
    FTBL.CreateEventCharacter(3, 0, SFIZ_BASE);
    FTBL.CreateEventCharacter(3, 0, SFIZ_A015);
    FTBL.CreateEventCharacter(3, 0, SFIZ_A016);
    SetEventAbortFlags(3, 4);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(work->opponent));
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SFIZ_RYO), 0);
    height = 106;
    rate = .4f;
    position.x = 207.4f;
    position.y = 108.8f;
    position.z = 92.9f;
    volume.x = 2.5f;
    volume.y = .02f;
    volume.z = 2.5f;
    velocityPointer = &velocity;
    velocityPointer->x = .01f;
    velocity.y = .015f;
    velocity.z = .01f;
    variancePointer = &variance;
    variancePointer->x = .01f;
    variance.y = .005f;
    variance.z = .01f;
    {
        int *handle = &particleHandle;
        *handle = FTBL.CreateFallingParticleEffect(&position, &volume, 600, rate, 0, "misc", "SHENLEAF.pvr", height);
        FTBL.SetParticleEffectSize(3, *handle, .05f, .05f);
        FTBL.SetParticleEffectVelocity(3, *handle, velocityPointer, variancePointer);
    }
#endif
    work->phase.part.state = 1;
    return 0;
}
#else
std::int32_t LoadIzumiResources(IzumiEventWork *work) {
    EV_SetNewSceneIndex();
    const char *const path = Filepath_Gen(FilepathGenMode::SceneDirectory);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(path), reinterpret_cast<std::uintptr_t>("SFIZ"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("SFIZ"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("SFIZ"), 0);
    qteBattleUtil(BattleQteMode::SetWait, 15, 6, 20, 0);
    qteBattleUtil(BattleQteMode::SetFirstCommands, 1536, 2304, 0, 0);
    qteBattleUtil(BattleQteMode::SetLastCommands, 0, 0, 0, 0);
    qteBattleUtil(BattleQteMode::ResetStates, 0, 0, 0, 0);
    qteBattleUtil(BattleQteMode::Load, 0, 0, 0, 0);
    EV_FreeAuthorPak(1, "0187");
    EV_FreeAuthorPak(1, "0188");
    std::strcpy(skVoicePrefixes[0], "0187");
    std::strcpy(skVoicePrefixes[1], "0188");
    streetMotion = demonstrationMotion = izumiMotion = -1;
    EV_SetPlayerFlag(static_cast<PlayerFlagWriteMode>(0x0c), 1021, 1);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, SFIZ_BASE);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, SFIZ_A015);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, SFIZ_A016);
    SetLowQualityHands(ctrlGetCharaByName(work->opponent));
    SetPluralControlFor(ctrlGetCharaByName(SFIZ_RYO), 0);
    areas::qf00FloorFbx2Placement.particleHandle =
        static_cast<std::int32_t>(CreateFallingParticleEffect(SFIZ_LEAF_POSITION, SFIZ_LEAF_VOLUME, 600, 0.4f, shen_name{}, "misc", "SHENLEAF.pvr", 106.0f));
    SetParticleEffectSize(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle), 0.05f, 0.05f);
    SetParticleEffectVelocity(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle), SFIZ_LEAF_VELOCITY, SFIZ_LEAF_VARIANCE);
    work->state = IzumiEventState::Offer;
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int FinishIzumiBattle(IzumiEventWork *work) {
    FTBL.spmFadeOut(1);
    FTBL.HLib_SetCurrentTaskTo(EndIzumiBattleCallback);
    return 30;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void EndIzumiBattleCallback(void *data) {
    IzumiEventWork *work = data;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SetupIzumiMap();
#else
    EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 203.8f, 103.95f, 89.5f, 0);
    EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 0, 0);
#endif
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 206.5f, 107.1f, 97.3f, 0);
    EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 180, 0);
#else
    EVT_AT_CharaDisp(SFIZ_RYO, 0, 0);
    FTBL.EV_authSceneCtrl(-10);
#endif
    FTBL.EV_FreeAuthorPak(0, "0187");
    FTBL.EV_FreeAuthorPak(0, "0188");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DeleteMotion(motions[0]);
    FTBL.DeleteMotion(motions[1]);
    FTBL.DeleteMotion(motions[2]);
#else
    if (particleHandle != -1) {
        FTBL.SuspendParticleEffect(3, particleHandle);
        FTBL.FreeParticleEffect(3, particleHandle);
        particleHandle = -1;
    }
    if (motions[0] != (void *)-1)
        FTBL.DeleteMotion(motions[0]);
    if (motions[1] != (void *)-1)
        FTBL.DeleteMotion(motions[1]);
    if (motions[2] != (void *)-1)
        FTBL.DeleteMotion(motions[2]);
#endif
    ET_AT_KillWork(work->characters);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetPlayerFlag(12, 1021, 0);
#endif
    FTBL.SetScenarioCharacterKillMode(SFIZ_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(SFIZ_A015, 1);
    FTBL.SetScenarioCharacterKillMode(SFIZ_A016, 1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "SFIZ", 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    FTBL.scenFreeEvent("SFIZ.EV3");
    CancelEventAbort(3);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.LoadCutsceneAndSoundProgramForArea();
#else
    SetupIzumiMap();
#endif
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_NPC_NewLoadSw_0(1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SFIZ_RYO), 1);
    FTBL.FinishLoading();
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
#else
void EndIzumiBattleCallback(void *parameter) {
    IzumiEventWork *const work = static_cast<IzumiEventWork *>(parameter);
    EVT_AT_SetPos(SFIZ_RYO, EVENT_CHARACTER_INVALID, SFIZ_EXIT_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_RYO, EVENT_CHARACTER_INVALID, 0, 0);
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EV_EnableCharacterDisplay(SFIZ_RYO);
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    EV_FreeAuthorPak(0, "0187");
    EV_FreeAuthorPak(0, "0188");
    if (areas::qf00FloorFbx2Placement.particleHandle != -1) {
        SuspendParticleEffect(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle));
        FreeParticleEffect(3, static_cast<std::uint32_t>(areas::qf00FloorFbx2Placement.particleHandle));
        areas::qf00FloorFbx2Placement.particleHandle = -1;
    }
    if (streetMotion != -1)
        DeleteMotion(streetMotion);
    if (demonstrationMotion != -1)
        DeleteMotion(demonstrationMotion);
    if (izumiMotion != -1)
        DeleteMotion(izumiMotion);
    ET_AT_KillWork(work->characters);
    EV_SetPlayerFlag(static_cast<PlayerFlagWriteMode>(0x0c), 1021, 0);
    SetCharaKill(SFIZ_BASE, 1);
    SetCharaKill(SFIZ_A015, 1);
    SetCharaKill(SFIZ_A016, 1);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("SFIZ"), 0);
    sbtLoadProgram();
    EV_spmBeginSampleExecute();
    scenFreeEvent("SFIZ.EV3");
    SetupIzumiMap(1);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_NPC_NewLoadSw(1);
    SetPluralControlFor(ctrlGetCharaByName(SFIZ_RYO), 1);
    FinishLoading();
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void IzumiMainCallback(void *data) {
    IzumiEventWork *work = data;
    int frames = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    switch (work->phase.part.state) {
    case 0:
        frames = LoadIzumiResources(work);
        break;
    case 1:
        frames = OfferIzumiBattle(work);
        break;
    case 3:
        frames = AcceptIzumiAuthoredFight(work);
        break;
    case 4:
        frames = PayIzumiDemonstration(work);
        break;
    case 2:
        frames = InsufficientIzumiCash(work);
        break;
    case 5:
        frames = IzumiDemonstration(work);
        break;
    case 6:
        frames = FightIzumi(work);
        break;
    case 7:
        frames = StartIzumiAuthor(work);
        break;
    case 8:
        frames = IzumiVictoryAuthor(work);
        break;
    case 9:
        break;
    case 10:
        break;
    case 11:
        frames = FinishIzumiBattle(work);
        break;
    default:
        break;
    }
#else
    switch (work->phase.part.state) {
    case 0:
        frames = LoadIzumiResources(work);
        break;
    case 1:
        frames = OfferIzumiBattle(work);
        break;
    case 4:
        frames = AcceptIzumiAuthoredFight(work);
        break;
    case 5:
        frames = PayIzumiDemonstration(work);
        break;
    case 2:
        frames = InsufficientIzumiCash(work);
        break;
    case 3:
        frames = DeclineIzumiBattle(work);
        break;
    case 6:
        frames = IzumiDemonstration(work);
        break;
    case 7:
        frames = FightIzumi(work);
        break;
    case 8:
        frames = StartIzumiAuthor(work);
        break;
    case 9:
        frames = IzumiVictoryAuthor(work);
        break;
    case 10:
        frames = IzumiVictoryReply(work);
        break;
    case 11:
        frames = IzumiDefeat(work);
        break;
    case 12:
        frames = IzumiDefeatReply(work);
        break;
    case 13:
        frames = FinishIzumiBattle(work);
        break;
    default:
        break;
    }
#endif
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
#else
void IzumiMainCallback(void *parameter) {
    IzumiEventWork *const work = static_cast<IzumiEventWork *>(parameter);
    std::int32_t delay;
    switch (work->state) {
    case IzumiEventState::Load:
        delay = LoadIzumiResources(work);
        break;
    case IzumiEventState::Offer:
        delay = OfferIzumiBattle(work);
        break;
    case IzumiEventState::InsufficientCash:
        delay = InsufficientIzumiCash(work);
        break;
    case IzumiEventState::Decline:
        delay = DeclineIzumiBattle(work);
        break;
    case IzumiEventState::AcceptAuthoredFight:
        delay = AcceptIzumiAuthoredFight(work);
        break;
    case IzumiEventState::PayDemonstration:
        delay = PayIzumiDemonstration(work);
        break;
    case IzumiEventState::Demonstration:
        delay = IzumiDemonstration(work);
        break;
    case IzumiEventState::Fight:
        delay = FightIzumi(work);
        break;
    case IzumiEventState::StartAuthor:
        delay = StartIzumiAuthor(work);
        break;
    case IzumiEventState::VictoryAuthor:
        delay = IzumiVictoryAuthor(work);
        break;
    case IzumiEventState::VictoryReply:
        delay = IzumiVictoryReply(work);
        break;
    case IzumiEventState::Defeat:
        delay = IzumiDefeat(work);
        break;
    case IzumiEventState::DefeatReply:
        delay = IzumiDefeatReply(work);
        break;
    case IzumiEventState::End:
        spmFadeOut();
        HLib::SetCurrentTaskTo(EndIzumiBattleCallback);
        HLib::SetupTaskDelay(30);
        return;
    default:
        return;
    }
    if (delay > 0)
        HLib::SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int OfferIzumiBattle(IzumiEventWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int choice;
    if (!work->phase.part.frame) {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EVT_AT_SetVoice("0188B001", 0);
        QueueSkChoiceWait(work->task, 65535, 382, 162, SFIZ_CANCEL_CHOICE, SFIZ_CANCEL_CHOICE, 32767, 0);
        ++work->phase.part.frame;
        return 0;
    }
    choice = FTBL.shenGetCtrlSpeakIconFlag();
    if (FTBL.GetPlayerStat(2) >= 20) {
        if (choice == 382)
            work->phase.part.state = 3;
        else if (choice == 162)
            work->phase.part.state = 4;
        else
            work->phase.part.state = 2;
    } else
        work->phase.part.state = 2;
    work->phase.part.frame = 0;
    return 0;
#else
    int delay = 0, choice;
    if (!work->phase.part.frame) {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        EVT_AT_CharaDraw(SFIZ_BOOKIE, 0, 0);
        EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 207.7f, 107.1f, 94.2f, 0);
        EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 337.5f, 0);
        EVT_AT_SetPos(SFIZ_BOOKIE, SFIZ_INVALID, 208.5f, 107.1f, 92.9f, 0);
        EVT_AT_SetAngY(SFIZ_BOOKIE, SFIZ_INVALID, 135, 0);
        EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000, 0);
        EVT_AT_SetCam(1000, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        EVT_AT_SetVoice("0188B001", 0);
        if (FTBL.GetPlayerStat(2) < 20) {
            delay = 140;
            work->phase.part.state = 2;
        } else
            QueueSkChoiceWait(work->task, 65535, 382, 162, SFIZ_CANCEL_CHOICE, SFIZ_CANCEL_CHOICE, 32767, 100);
        ++work->phase.part.frame;
    } else {
        choice = FTBL.shenGetCtrlSpeakIconFlag();
        if (choice == 382)
            work->phase.part.state = 4;
        else if (choice == 162)
            work->phase.part.state = 5;
        else
            work->phase.part.state = 3;
        work->phase.part.frame = 0;
    }
    return delay;
#endif
}
#else
std::int32_t OfferIzumiBattle(IzumiEventWork *work) {
    if (work->frame) {
        const std::int16_t choice = static_cast<std::int16_t>(shenGetCtrlSpeakIconFlag());
        work->state = choice == 382 ? IzumiEventState::AcceptAuthoredFight : choice == 162 ? IzumiEventState::PayDemonstration : IzumiEventState::Decline;
        work->frame = 0;
        return 0;
    }
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EV_EnsureCharacterDraw(SFIZ_BOOKIE);
    EV_EnableCharacterDisplay(SFIZ_BOOKIE);
    EVT_AT_SetPos(SFIZ_RYO, EVENT_CHARACTER_INVALID, SFIZ_CONVERSATION_PLAYER_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_RYO, EVENT_CHARACTER_INVALID, 337.5f, 0);
    EVT_AT_SetPos(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, SFIZ_BOOKIE_POSITION, 0);
    EVT_AT_SetAngY(SFIZ_BOOKIE, EVENT_CHARACTER_INVALID, 135.0f, 0);
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000U, 0);
    EventSetCamera camera{
        .cleanup = 0, .camera = 1000, .eye = EVENT_CHARACTER_INVALID, .target = EVENT_CHARACTER_INVALID, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    EVT_AT_SetVoice("0188B001", 1, 0); // @text EN: "Oh? Watching?\nOr are you participating?" | JA: "お？　兄ちゃん、見てくのか？\nそれとも、やる方かい？"
    if (static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) >= 20) {
        QueueSkChoiceWait(work->task, 0, 382, 162, 34, 34, 0, 100);
        ++work->frame;
        return 0;
    }
    ++work->frame;
    work->state = IzumiEventState::InsufficientCash;
    return 140;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int AcceptIzumiAuthoredFight(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B005", 0);
    FTBL.AddThisToCashOrSegaCoins(-20, MONEY_CASH);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 120);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->phase.part.state = 7;
#else
    work->phase.part.state = 8;
#endif
    return 150;
}
#else
std::int32_t AcceptIzumiAuthoredFight(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B005", 1, 0); // @text EN: "Okay.\nIt's $20 to participate." | JA: "そうか。じゃあ、\n参加料は２０ドルだ。"
    AddThisToCashOrSegaCoins(-20, ECashOrCoins::Cash2);
    EVT_AT_MenCtrl({.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 120});
    work->state = IzumiEventState::StartAuthor;
    return 150;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int PayIzumiDemonstration(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B002", 0);
    FTBL.AddThisToCashOrSegaCoins(-20, MONEY_CASH);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 120);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->phase.part.state = 5;
#else
    work->phase.part.state = 6;
#endif
    return 150;
}
#else
std::int32_t PayIzumiDemonstration(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B002", 1, 0); // @text EN: "Really=@it's $20 to watch." | JA: "そうかい。\nじゃあ、観戦料２０ドルだ。"
    AddThisToCashOrSegaCoins(-20, ECashOrCoins::Cash2);
    EVT_AT_MenCtrl({.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 120});
    work->state = IzumiEventState::Demonstration;
    return 150;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int InsufficientIzumiCash(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188A001", 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetVoice("0188B004", 0);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 150);
    work->phase.part.state = 11;
    return 180;
#else
    EVT_AT_SetVoice("0188B004", 60);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 120);
    work->phase.part.state = 13;
    return 150;
#endif
}
#else
std::int32_t InsufficientIzumiCash(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188A001", 1, 0);  // @text EN: "I don't have the money." | JA: "今は持ち合わせが…"
    EVT_AT_SetVoice("0188B004", 1, 60); // @text EN: "Well, forget it then." | JA: "じゃ、あきらめるんだな。"
    EVT_AT_MenCtrl({.cleanup = 1,
        .frames = 30,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 120});
    work->state = IzumiEventState::End;
    return 150;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int DeclineIzumiBattle(IzumiEventWork *work) {
    EVT_AT_SetVoice("0188B003", 0);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 60);
    work->phase.part.state = 13;
    return 90;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int StartIzumiAuthor(IzumiEventWork *work) {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_authSceneCtrl(-16);
#endif
    if (work->opponent == SFIZ_IZUMI) {
        FTBL.EV_LoadCutsceneFromCurrentScene("0188E000");
        FTBL.EV_LoadAudio("0188E000", 0);
        QueueSkAuthorStart(work->task, SFIZ_IZUMI_START, 0, 0, 0);
    } else {
        FTBL.EV_LoadCutsceneFromCurrentScene("0187E010");
        FTBL.EV_LoadAudio("0187E010", 0);
        QueueSkAuthorStart(work->task, SFIZ_EILEEN_START, EileenAuthorLightCallback, 0, 0);
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_CharaDisp(SFIZ_BOOKIE, 0, 1);
#endif
    FTBL.EV_spmBeginSampleExecute(1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->phase.part.state = 6;
#else
    work->phase.part.state = 7;
#endif
    return 0;
}
#else
std::int32_t StartIzumiAuthor(IzumiEventWork *work) {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (work->opponent.name == SFIZ_IZUMI.name) {
        EV_LoadCutsceneFromCurrentScene("0188E000");
        EV_LoadAudio("0188E000", 0);
        if (IsAuthorStateFlagSet(38))
            EV_SetAuthorActiveTo(1);
        SetAuthorStateFlag(38, 1);
        QueueSkAuthorStart(work->task, static_cast<std::int32_t>(SFIZ_IZUMI_START.name), nullptr, nullptr, 0);
    } else {
        EV_LoadCutsceneFromCurrentScene("0187E010");
        EV_LoadAudio("0187E010", 0);
        if (IsAuthorStateFlagSet(37))
            EV_SetAuthorActiveTo(1);
        SetAuthorStateFlag(37, 1);
        QueueSkAuthorStart(work->task, static_cast<std::int32_t>(SFIZ_EILEEN_START.name), EileenAuthorLightCallback, nullptr, 0);
    }
    EV_DisableCharacterDisplay(SFIZ_BOOKIE);
    EV_spmBeginSampleExecute();
    work->state = IzumiEventState::Fight;
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int IzumiVictoryAuthor(IzumiEventWork *work) {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (work->opponent == SFIZ_IZUMI) {
        FTBL.EV_LoadAudio("0188E000", 2);
        QueueSkAuthorStart(work->task, SFIZ_IZUMI_WIN, 0, 0, 0);
    } else {
        FTBL.EV_LoadAudio("0187E010", 2);
        QueueSkAuthorStart(work->task, SFIZ_EILEEN_WIN, 0, 0, 0);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->phase.part.state = 11;
#else
    work->phase.part.state = 10;
#endif
    return 0;
}
#else
std::int32_t IzumiVictoryAuthor(IzumiEventWork *work) {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    const bool izumi = work->opponent.name == SFIZ_IZUMI.name;
    EV_LoadAudio(izumi ? "0188E000" : "0187E010", 2);
    QueueSkAuthorStart(work->task, static_cast<std::int32_t>((izumi ? SFIZ_IZUMI_WIN : SFIZ_EILEEN_WIN).name), nullptr, nullptr, 0);
    work->state = IzumiEventState::VictoryReply;
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int IzumiDefeat(IzumiEventWork *work) {
    int delay = 0;
    switch (work->phase.part.frame) {
    case 0:
        SetupIzumiMap();
        EVT_AT_CharaDisp(SFIZ_RYO, 0, 1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(work->opponent), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(work->opponent), 1, 1, 0);
        if (work->opponent == SFIZ_IZUMI)
            IzumiDefeatDialogue();
        else
            EileenDefeatDialogue();
        work->phase.part.frame++;
        QueueSkPendingVoiceWait(work->task, 0, 0, 30);
        goto done;
    case 1:
        EVT_AT_CharaDisp(SFIZ_RYO, 60, 0);
        EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, 0);
        work->phase.part.frame++;
        delay = 60;
        break;
    case 2:
        break;
    default:
        goto done;
    }
    work->phase.part.frame = 0;
    work->phase.part.state = 12;
done:
    return delay;
}
void IzumiDefeatDialogue(void) {
    const char *voices[] = {"C004", "C005", "C006", "C007", "C008", "C009", "C010"};
    FTBL.EV_authSceneCtrl(-7);
    if (particleHandle != -1) {
        FTBL.SuspendParticleEffect(3, particleHandle);
        FTBL.FreeParticleEffect(3, particleHandle);
        particleHandle = -1;
    }
    FTBL.SetIsSkySetup(1);
    EVT_AT_SetFaceLooks(SFIZ_IZUMI, 3, 0, 1, 0);
    EVT_AT_SetPos(SFIZ_IZUMI, SFIZ_INVALID, 206.9f, 107.1f, 86.4f, 0);
    EVT_AT_SetAngY(SFIZ_IZUMI, SFIZ_INVALID, 180, 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 8, 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 8, 0);
    if (FTBL.shenGetRandomInt32(2)) {
        if (FTBL.shenGetRandomInt32(50))
            EVT_AT_SetCam(2500, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        else
            EVT_AT_SetCam(2501, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        EVT_AT_SetMot(SFIZ_IZUMI, 11651, 0, 1, 0x40000000, 0);
    } else {
        EVT_AT_SetCam(2502, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        EVT_AT_SetMot(SFIZ_IZUMI, 11652, 0, 1, 0x40000000, 0);
    }
    AppendSkPendingVoice(1, voices[FTBL.shenGetRandomInt32(7)]);
}
void EileenDefeatDialogue(void) {
    const char *voices[] = {"B025", "B026", "B027", "B028", "B029", "B030", "B031", "B032"};
    EVT_AT_SetFaceLooks(SFIZ_EILEEN, 0, 0, 1, 0);
    EVT_AT_SetMot(SFIZ_EILEEN, 11587, 0, .5f, 0x40000000, 0);
    EVT_AT_SetPos(SFIZ_EILEEN, SFIZ_INVALID, 206.9f, 107, 86.4f, 0);
    EVT_AT_SetAngY(SFIZ_EILEEN, SFIZ_INVALID, 180, 0);
    EVT_AT_SetAngY(SFIZ_EILEEN, SFIZ_INVALID, 337.5f, 0);
    if (FTBL.shenGetRandomInt32(2))
        EVT_AT_SetCam(2000, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
    else
        EVT_AT_SetCam(2010, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
    AppendSkPendingVoice(0, voices[FTBL.shenGetRandomInt32(8)]);
}
int IzumiVictoryReply(IzumiEventWork *work) {
    int delay = 0;
    switch (work->phase.part.frame) {
    case 0:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        SetupIzumiMap();
        HideIzumiActors();
        EVT_AT_CharaDraw(SFIZ_RYO, 0, 0);
        EVT_AT_CharaDraw(SFIZ_BOOKIE, 0, 0);
        PlaySkPrefixVoice(1, "B007", 0);
        EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 207.7f, 107.1f, 94.2f, 0);
        EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 337.5f, 0);
        EVT_AT_SetPos(SFIZ_BOOKIE, SFIZ_INVALID, 208.5f, 107.1f, 92.9f, 0);
        EVT_AT_SetAngY(SFIZ_BOOKIE, SFIZ_INVALID, 135, 0);
        EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000, 0);
        EVT_AT_SetCam(3100, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        if (work->opponent == SFIZ_IZUMI)
            work->phase.part.frame++;
        else
            work->phase.part.frame = 3;
        delay = 50;
        break;
    case 1:
        PlaySkPrefixVoice(1, "B008", 0);
        EVT_AT_SetCam(3000, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        work->phase.part.frame++;
        delay = 120;
        break;
    case 2:
        work->phase.part.frame++;
        FTBL.AddInventoryItem(26, 1, 1);
        delay = 120;
        break;
    case 3:
        if (work->opponent == SFIZ_EILEEN)
            EVT_AT_SetCam(3000, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
        PlaySkPrefixVoice(1, "B003", 0);
        work->phase.part.frame = 0;
        work->phase.part.state = 13;
        delay = 90;
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 60);
        break;
    }
    return delay;
}
int IzumiDefeatReply(IzumiEventWork *work) {
    int delay = 180;
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, delay - 30);
    HideIzumiActors();
    EVT_AT_CharaDraw(SFIZ_RYO, 0, 0);
    EVT_AT_CharaDraw(SFIZ_BOOKIE, 0, 0);
    PlaySkPrefixVoice(1, "B006", 0);
    EVT_AT_SetCam(3000, SFIZ_INVALID, SFIZ_INVALID, 0, 0, 0);
    EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 207.7f, 107.1f, 94.2f, 0);
    EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 337.5f, 0);
    EVT_AT_SetPos(SFIZ_BOOKIE, SFIZ_INVALID, 208.5f, 107.1f, 92.9f, 0);
    EVT_AT_SetAngY(SFIZ_BOOKIE, SFIZ_INVALID, 135, 0);
    EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000, 0);
    EVT_AT_SetMot(SFIZ_BOOKIE, 11593, 0, 1, 0x40000000, 0);
    work->phase.part.state = 13;
    return delay;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int IzumiDemonstration(IzumiEventWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!work->phase.part.frame) {
        shen_name demonstrators[] = {SFIZ_SF9, SFIZ_SFA, SFIZ_SFB};
        shen_name opponent;
        int choice;
        short rotation[3];
        choice = FTBL.shenGetRandomInt32(500);
        if (choice == 499)
            opponent = SFIZ_IZUMI;
        else
            opponent = demonstrators[choice % 3];
        HideIzumiActors();
        EVT_AT_CharaDraw(work->opponent, 0, 0);
        EVT_AT_CharaDraw(opponent, 0, 0);
        FTBL.shenStartFGST(10, 10, 0, 0);
        FTBL.EV_vfBattleUtil(3, 4, 1);
        FTBL.EV_vfBattleUtil(3, 2, 1);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_EILEEN), 0, 1, 0, 500, 19);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(opponent), 0, 1, 1, 500, 34);
        EVT_AT_SetPos(SFIZ_EILEEN, SFIZ_INVALID, 207.3f, 107.1f, 85.8f, 0);
        EVT_AT_SetAngY(SFIZ_EILEEN, SFIZ_INVALID, 180, 0);
        EVT_AT_SetPos(opponent, SFIZ_INVALID, 207.3f, 107.1f, 88.6f, 0);
        EVT_AT_SetAngY(opponent, SFIZ_INVALID, 0, 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_EILEEN), 0, 0x10000, 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(opponent), 0, 0x10000, 0);
        FTBL.vfCopyPosFromEntity(0, 0, 207.3f, 87.2f, 4);
        FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.camCtrlGetTargetPosition(&demonstrationCameraTarget);
        FTBL.camCtrlGetRot(rotation);
        demonstrationCameraRotation.x = rotation[0];
        demonstrationCameraRotation.y = rotation[1];
        demonstrationCameraRotation.z = rotation[2];
        FTBL.camCtrlSetState(9);
        ++work->phase.part.frame;
    } else {
        UpdateDemonstrationCamera();
        FTBL.GetBattleDataConfig(0, SFIZ_CAMERA_BUTTON);
        if (FTBL.GetBattleDataConfig(1, SFIZ_CAMERA_BUTTON) && FTBL.GetBattleDataConfig(2, SFIZ_CAMERA_BUTTON)) {
            FTBL.check_dead_status(1);
            work->phase.part.frame = 0;
            work->phase.part.state = 11;
        }
    }
#else
    if (!work->phase.part.frame) {
        Vector3 eye = {206.9f, 107.9f, 93.6f};
        short rotation[3];
        shen_name demonstrators[] = {SFIZ_SF9, SFIZ_SFA};
        int choice = FTBL.shenGetRandomInt32(20);
        shen_name opponent;
        FTBL.EV_LoadCutsceneFromCurrentScene("0187E010");
        FTBL.EV_LoadAudio("0187E010", 1);
        if (choice == 19) {
            opponent = SFIZ_IZUMI;
            motions[2] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "SARAH.MOT");
        } else {
            motions[1] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "ZAKO.MOT");
            opponent = demonstrators[choice % 2];
        }
        motions[0] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "STREET.MOT");
        HideIzumiActors();
        EVT_AT_CharaDraw(SFIZ_EILEEN, 0, 0);
        EVT_AT_CharaDraw(opponent, 0, 0);
        EVT_AT_SetPos(SFIZ_EILEEN, SFIZ_INVALID, 208.5f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(SFIZ_EILEEN, SFIZ_INVALID, 90, 0);
        EVT_AT_SetPos(opponent, SFIZ_INVALID, 205.8f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(opponent, SFIZ_INVALID, 270, 0);
        EVT_AT_SetMot(SFIZ_EILEEN, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(opponent, 0xf003, 0, 1, 0x40000000, 0);
        FTBL.shenStartFGST(10, 10, 0, 0);
        FTBL.EV_vfBattleUtil(3, 4, 1);
        FTBL.EV_vfBattleUtil(3, 2, 1);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_EILEEN), 0, 1, 0, 500, 19);
        if (opponent == SFIZ_IZUMI)
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 1, 1, 500, 48);
        else
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(opponent), 0, 1, 1, 500, 34);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_EILEEN), 0, 0x10000, 0);
        FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(opponent), 0, 0x10000, 0);
        FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        demonstrationCameraTarget.x = 206.8f;
        demonstrationCameraTarget.y = 108.1f;
        demonstrationCameraTarget.z = 89.7f;
        FTBL.camCtrlSetState(9);
        FTBL.camCtrlSetTargetPosition(&demonstrationCameraTarget);
        FTBL.camCtrlSetNextPosition(&eye);
        FTBL.camCtrlSetPerspective(0x2aaa);
        FTBL.camCtrlGetRot(rotation);
        demonstrationCameraRotation.x = rotation[0];
        demonstrationCameraRotation.y = rotation[1];
        demonstrationCameraRotation.z = rotation[2];
        FTBL.CheckHelpIcon(192, 0, 0);
        work->phase.part.frame++;
    } else {
        if (work->phase.part.frame++ > 10800) {
            FTBL.CheckHelpIcon(0, 0, 0);
            FTBL.check_dead_status(1);
            work->phase.part.frame = 0;
            work->phase.part.state = 13;
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        }
        UpdateDemonstrationCamera();
        FTBL.GetBattleDataConfig(0, SFIZ_CAMERA_BUTTON);
        if (FTBL.GetBattleDataConfig(1, SFIZ_CAMERA_BUTTON) && FTBL.GetBattleDataConfig(2, SFIZ_CAMERA_BUTTON)) {
            FTBL.CheckHelpIcon(0, 0, 0);
            FTBL.check_dead_status(1);
            work->phase.part.frame = 0;
            work->phase.part.state = 13;
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        }
    }
#endif
    return 0;
}
#else
std::int32_t IzumiDemonstration(IzumiEventWork *work) {
    using enum CameraState;
    const std::int16_t frame = work->frame;
    if (!frame) {
        const Vector3 eye{206.89999389648438f, 107.9000015258789f, 93.5999984741211f};
        const shen_name demonstrators[]{SFIZ_SF9, SFIZ_SFA};
        std::int32_t choice = shenGetRandomInt32(20);
        EV_LoadCutsceneFromCurrentScene("0187E010");
        EV_LoadAudio("0187E010", 1);
        shen_name opponent{static_cast<std::uint32_t>(choice)};
        if (choice == 19)
            izumiMotion = ReadMotiFromDirectory(g_actNumber, g_currentMap, "SARAH.MOT");
        else {
            demonstrationMotion = ReadMotiFromDirectory(g_actNumber, g_currentMap, "ZAKO.MOT");
            opponent = demonstrators[choice % 2];
            streetMotion = ReadMotiFromDirectory(g_actNumber, g_currentMap, "STREET.MOT");
            HideIzumiActors();
            EV_EnsureCharacterDraw(SFIZ_EILEEN);
            EV_EnableCharacterDisplay(SFIZ_EILEEN);
            EV_EnsureCharacterDraw(opponent);
            EV_EnableCharacterDisplay(opponent);
            EVT_AT_SetPos(SFIZ_EILEEN, EVENT_CHARACTER_INVALID, SFIZ_PLAYER_POSITION, 0);
            EVT_AT_SetAngY(SFIZ_EILEEN, EVENT_CHARACTER_INVALID, 90, 0);
            EVT_AT_SetPos(opponent, EVENT_CHARACTER_INVALID, SFIZ_OPPONENT_POSITION, 0);
            EVT_AT_SetAngY(opponent, EVENT_CHARACTER_INVALID, 270, 0);
            EVT_AT_SetMot(SFIZ_EILEEN, 0xf003, 0, 1, 0x40000000U, 0);
            EVT_AT_SetMot(opponent, 0xf003, 0, 1, 0x40000000U, 0);
            shenStartFGST(10, 10, 0, 0);
            EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{4}, 1);
            EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{2}, 1);
            DestroyElementByIndex(UIElement::StreetFighterHud);
            shenInitFightData(ctrlGetCharaByName(SFIZ_EILEEN), nullptr, 1, 0, 500, 19);
            if (opponent.name != SFIZ_IZUMI.name)
                shenInitFightData(ctrlGetCharaByName(opponent), nullptr, 1, 1, 500, 34);
        }
        if (choice == 19 || opponent.name == SFIZ_IZUMI.name)
            shenInitFightData(ctrlGetCharaByName(SFIZ_IZUMI), nullptr, 1, 1, 500, 48);
        vfUpdateFlagsFor(ctrlGetCharaByName(SFIZ_EILEEN), 0, 0x10000, 0);
        vfUpdateFlagsFor(ctrlGetCharaByName(opponent), 0, 0x10000, 0);
        vfmQueueFightStart(2, 99, 1.0f, 0, -1);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        demonstrationCameraTarget = {.x = 206.80000305175781f, .y = 108.0999984741211f, .z = 89.69999694824219f};
        camCtrlSetState(Event);
        camCtrlSetTargetPosition(demonstrationCameraTarget);
        camCtrlSetNextPosition(eye);
        camCtrlSetFov(0x2aaa);
        EulerRotation16 rotation;
        camCtrlGetRot(&rotation);
        demonstrationCameraRotation = {.x = rotation.pitch, .y = rotation.yaw, .z = rotation.roll};
        CheckHelpIcon(192, 0, CheckHelpIconOp::Set);
        ++work->frame;
        return 0;
    }
    work->frame = static_cast<std::int16_t>(frame + 1);
    if (frame > 10800) {
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        check_dead_status(1);
        work->state = IzumiEventState::End;
        work->frame = 0;
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    }
    UpdateDemonstrationCamera();
    GetBattleDataConfig(0, SFIZ_CAMERA_BUTTON);
    if (GetBattleDataConfig(1, SFIZ_CAMERA_BUTTON) && GetBattleDataConfig(2, SFIZ_CAMERA_BUTTON)) {
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        check_dead_status(1);
        work->state = IzumiEventState::End;
        work->frame = 0;
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    }
    return 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateDemonstrationCamera(void) {
    Vector3 current, target, delta;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int x, y, dx, dy;
    float speed;
#else
    int x, y, dx, dy, zoom, perspective, adjustment;
    unsigned short desired;
#endif
    x = FTBL.GetCurrentControlInput(5);
    y = FTBL.GetCurrentControlInput(6);
    FTBL.GetCurrentControlInput(4);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentControlInput(3);
#else
    zoom = FTBL.GetCurrentControlInput(3);
#endif
    dx = x - 128;
    dy = y - 128;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    delta.x = dx * 0.0078125f + dx * 0.0078125f;
    delta.y = dy * 0.0078125f + dy * 0.0078125f;
#else
    delta.x = dx * .0078125f + dx * .0078125f;
    delta.y = dy * .0078125f + dy * .0078125f;
#endif
    delta.z = 0;
    FTBL.ApplyScenarioTranslationAndRotation(&delta, &demonstrationCameraRotation, &delta);
    FTBL.camCtrlGetTargetPosition(&current);
    target.x = demonstrationCameraTarget.x + delta.x;
    target.y = demonstrationCameraTarget.y - delta.y;
    target.z = demonstrationCameraTarget.z + delta.z;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    current.x += (target.x - current.x) * 0.07f;
    current.y += (target.y - current.y) * 0.07f;
    current.z += (target.z - current.z) * 0.07f;
#else
    current.x += (target.x - current.x) * .04f;
    current.y += (target.y - current.y) * .04f;
    current.z += (target.z - current.z) * .04f;
#endif
    FTBL.camCtrlSetTargetPosition(&current);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    perspective = FTBL.camCtrlGetPerspective();
    desired = (unsigned short)((60 - zoom * .15686275f) * 8192 / 45);
    adjustment = (int)(((desired - perspective) / 182.04445f) * .04f * 8192 / 45);
    FTBL.camCtrlSetPerspective((short)(perspective + adjustment));
#endif
}
#else
void UpdateDemonstrationCamera() {
    const std::int32_t x = static_cast<std::int32_t>(GetCurrentControlInput(INPUT_RIGHT_X));
    const std::int32_t y = static_cast<std::int32_t>(GetCurrentControlInput(INPUT_RIGHT_Y));
    GetCurrentControlInput(INPUT_LEFT_TRIGGER);
    const std::int32_t zoom = static_cast<std::int32_t>(GetCurrentControlInput(INPUT_RIGHT_TRIGGER));
    Vector3 delta{((x - 128) * 0.0078125f) + ((x - 128) * 0.0078125f), ((y - 128) * 0.0078125f) + ((y - 128) * 0.0078125f), 0};
    scenApplyTransRot(&delta, &demonstrationCameraRotation, &delta);
    Vector3 target;
    camCtrlGetTargetPosition(&target);
    target.x += ((demonstrationCameraTarget.x + delta.x) - target.x) * 0.039999999f;
    target.z += ((demonstrationCameraTarget.z + delta.z) - target.z) * 0.039999999f;
    target.y += ((demonstrationCameraTarget.y - delta.y) - target.y) * 0.039999999f;
    camCtrlSetTargetPosition(target);
    const std::int16_t perspective = static_cast<std::int16_t>(camCtrlGetPerspective());
    camCtrlSetFov(static_cast<std::int16_t>(perspective -
        ((((((((60.0f - (static_cast<float>(zoom) * 0.15686275f)) * 8192.0f) / 45.0f) - perspective) / 182.04445f) * 0.039999999f) * -8192.0f) / 45.0f)));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int FightIzumi(IzumiEventWork *work) {
    int delay = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!work->phase.part.frame) {
        HideIzumiActors();
        EVT_AT_CharaDraw(work->opponent, 0, 0);
        if (work->opponent == SFIZ_IZUMI)
            FTBL.EV_LoadAudio("0188E000", 1);
        else
            FTBL.EV_LoadAudio("0187E010", 1);
        FTBL.shenStartFGST(10, 10, 0, 0);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_RYO), 0, 0, 0, 0, 0);
        if (work->opponent == SFIZ_IZUMI)
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 1, 1, 500, 48);
        else
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(work->opponent), 0, 1, 1, 500, 19);
        EVT_AT_SetPos(work->opponent, SFIZ_INVALID, 205.8f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(work->opponent, SFIZ_INVALID, 270, 0);
        EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 208.5f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 90, 0);
        FTBL.vfCopyPosFromEntity(0, 0, 207.14999f, 87.8f, 4);
        FTBL.EV_vfBattleUtil(3, 0x800, 1);
        FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        ++work->phase.part.frame;
    } else if (!FTBL.IsFightActive()) {
        if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(SFIZ_RYO)) == 3) {
            if (FTBL.EV_GetShenmueFlag(995))
                FTBL.EV_stepSetFlags(995, 0);
            else
                FTBL.EV_stepSetFlags(996, 0);
            work->phase.part.state = 8;
        } else
            work->phase.part.state = 11;
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        delay = 30;
    }
#else
    if (!work->phase.part.frame) {
        HideIzumiActors();
        SetupIzumiMap();
        EVT_AT_CharaDraw(work->opponent, 0, 0);
        if (work->opponent == SFIZ_IZUMI) {
            FTBL.EV_LoadAudio("0188E000", 1);
            motions[2] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "SARAH.MOT");
        } else {
            FTBL.EV_LoadAudio("0187E010", 1);
            motions[0] = FTBL.ReadMotiFromDirectory(g_actNumber, g_currentMap, "STREET.MOT");
        }
        FTBL.camCtrlSetState(9);
        FTBL.camCtrlSetNextPosition(&fightCamera);
        FTBL.camCtrlSetTargetPosition(&fightTarget);
        FTBL.shenStartFGST(10, 10, 0, 0);
        FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_RYO), 0, 0, 0, 0, 0);
        if (work->opponent == SFIZ_IZUMI)
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 1, 1, 500, 48);
        else
            FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(work->opponent), 0, 1, 1, 500, 19);
        EVT_AT_SetPos(work->opponent, SFIZ_INVALID, 205.8f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(work->opponent, SFIZ_INVALID, 270, 0);
        EVT_AT_SetPos(SFIZ_RYO, SFIZ_INVALID, 208.5f, 107.1f, 87.8f, 0);
        EVT_AT_SetAngY(SFIZ_RYO, SFIZ_INVALID, 90, 0);
        EVT_AT_SetMot(work->opponent, 0xf003, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000, 0);
        FTBL.vfCopyPosFromEntity(0, 0, 207.14999f, 87.8f, 4);
        FTBL.EV_vfBattleUtil(3, 0x800, 1);
        FTBL.vfmQueueFightStart(2, 99, 1, 0, -1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work->phase.part.frame++;
    } else {
        if (work->opponent == SFIZ_IZUMI)
            IzumiBattleQte(work);
        if (!FTBL.IsFightActive()) {
            if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(SFIZ_RYO)) == 3) {
                if (FTBL.EV_GetShenmueFlag(995))
                    FTBL.EV_stepSetFlags(995, 0);
                else
                    FTBL.EV_stepSetFlags(996, 0);
                work->phase.part.state = 9;
            } else
                work->phase.part.state = 11;
            work->phase.part.frame = 0;
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            delay = 30;
        }
    }
#endif
    return delay;
}
#else
std::int32_t FightIzumi(IzumiEventWork *work) {
    using enum CameraState;
    if (!work->frame) {
        HideIzumiActors();
        SetupIzumiMap(0);
        EV_EnsureCharacterDraw(work->opponent);
        EV_EnableCharacterDisplay(work->opponent);
        if (work->opponent.name == SFIZ_IZUMI.name) {
            EV_LoadAudio("0188E000", 1);
            izumiMotion = ReadMotiFromDirectory(g_actNumber, g_currentMap, "SARAH.MOT");
        } else {
            EV_LoadAudio("0187E010", 1);
            streetMotion = ReadMotiFromDirectory(g_actNumber, g_currentMap, "STREET.MOT");
        }
        camCtrlSetState(Event);
        camCtrlSetNextPosition(SFIZ_BATTLE_CAMERA);
        camCtrlSetTargetPosition(SFIZ_BATTLE_TARGET);
        shenStartFGST(10, 10, 0, 0);
        shenInitFightData(ctrlGetCharaByName(SFIZ_RYO), nullptr, 0, 0, 0, 0);
        shenInitFightData(ctrlGetCharaByName(work->opponent), nullptr, 1, 1, 500, work->opponent.name == SFIZ_IZUMI.name ? 48 : 19);
        EVT_AT_SetPos(work->opponent, EVENT_CHARACTER_INVALID, SFIZ_OPPONENT_POSITION, 0);
        EVT_AT_SetAngY(work->opponent, EVENT_CHARACTER_INVALID, 270, 0);
        EVT_AT_SetPos(SFIZ_RYO, EVENT_CHARACTER_INVALID, SFIZ_PLAYER_POSITION, 0);
        EVT_AT_SetAngY(SFIZ_RYO, EVENT_CHARACTER_INVALID, 90, 0);
        EVT_AT_SetMot(work->opponent, 0xf003, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(SFIZ_RYO, 0xf003, 0, 1, 0x40000000U, 0);
        vfCopyPosFromEntity(0, nullptr, 207.14999f, 87.800003f, 4.0f);
        EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x800}, 1);
        vfmQueueFightStart(2, 99, 1.0f, 0, -1);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        ++work->frame;
        return 0;
    }
    if (work->opponent.name == SFIZ_IZUMI.name)
        IzumiBattleQte(work);
    if (IsFightActive())
        return 0;
    if (GetBtlStatus(ctrlGetCharaByName(SFIZ_RYO)) == 3) {
        EV_stepSetFlags(0, EV_GetShenmueFlag(995) ? 995 : 996);
        work->state = IzumiEventState::VictoryAuthor;
    } else
        work->state = IzumiEventState::Defeat;
    work->frame = 0;
    SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    return 30;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void IzumiBattleQte(IzumiEventWork *work) {
    int chance, result;
    switch (work->phase.part.frame) {
    case 1: {
        int health;
        if (!(FTBL.EV_vfBattleUtil(2, SFIZ_IZUMI, 13) & 1))
            return;
        health = FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0);
        chance = 10;
        if (health > 69) {
            SHENMUE_EVENT_USE(SFIZ_IZUMI);
            health = FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0);
            SHENMUE_EVENT_USE(SFIZ_IZUMI);
            chance = 25;
            if (health > 139) {
                chance = 100;
                if (FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0) < 250)
                    chance = 40;
            }
        }
        if ((FTBL.EV_vfBattleUtil(2, SFIZ_RYO, 0) | FTBL.EV_vfBattleUtil(2, SFIZ_IZUMI, 0)) & 0x7d010)
            return;
        if (FTBL.GetFightStateFlags() & 16)
            return;
        if (FTBL.shenGetRandomInt32(chance))
            return;
        FTBL.qteBattleUtil(0, 0, 0, 0, 0);
        FTBL.qteBattleUtil(2, 0, 0, 0, 0);
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
        work->phase.part.frame++;
        break;
    }
    case 2:
        result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
        if (!result)
            return;
        if (result == 1) {
            FTBL.vfmDispatchControl(7, SFIZ_RYO, (void *)0x80000df, 1);
            work->phase.part.frame = 1;
        } else {
            SHENMUE_EVENT_BOUNDARY();
            if (FTBL.btlGetCharaFlag(0, FTBL.ctrlGetCharaByName(SFIZ_RYO), 0) >= 91) {
                FTBL.vfmDispatchControl(7, SFIZ_IZUMI, (void *)0x8000a53, 1);
                FTBL.HLib_SetupTaskDelay(15);
                work->phase.part.frame++;
            } else {
                FTBL.check_dead_status(1);
                FTBL.SetIsSkySetup(0);
                FTBL.EV_authSceneCtrl(-8);
                FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 0, 0);
                FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(SFIZ_IZUMI), 0, 0, 0);
                FTBL.QueueExtraTelop("絶震空桜花", 0xc0000003U);
                FTBL.EV_authSceneCtrl(-11);
                QueueSkAuthorStart(work->task, SHEN_NAME4('Z', 'E', 'T', 'U'), IzumiQteAuthorCallback, 0, 0);
                work->phase.part.state = 11;
                work->phase.part.frame = 0;
            }
        }
        FTBL.qteBattleUtil(5, 0, 0, 0, 0);
        return;
    case 3:
        FTBL.EV_vfBattleUtil(3, 4, 1);
        FTBL.QueueExtraTelop("絶震空桜花", 0);
        work->phase.part.frame++;
        break;
    case 4:
        FTBL.EV_vfBattleUtil(3, 4, 0);
        work->phase.part.frame = 1;
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void EileenAuthorLightCallback(void *unused) {
    Vector3 position;
    FTBL.GetCharaPosition(SFIZ_A015, 0xffffffffU, &position, 0);
    FTBL.SetLightRuntimePosition(64, &position);
    FTBL.GetCharaPosition(SFIZ_A016, 0xffffffffU, &position, 0);
    FTBL.SetLightRuntimePosition(63, &position);
}
#else
void EileenAuthorLightCallback(void *) {
    Vector3 position;
    EV_GetCharaPosition(SFIZ_A015, 0xffffffffU, &position, EventTransformFlags::Local);
    SetLightRuntimePosition(64, position);
    EV_GetCharaPosition(SFIZ_A016, 0xffffffffU, &position, EventTransformFlags::Local);
    SetLightRuntimePosition(63, position);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void IzumiQteAuthorCallback(void *unused) {
    if ((short)FTBL.EV_authSceneCtrl(-6) == 200)
        FTBL.ResumeParticleEffect(3, particleHandle);
}
void HideIzumiActors(void) {
    int i;
    for (i = 1; characters[i] != 0xffffffffU; ++i)
        EVT_AT_CharaDraw(characters[i], 0, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void SetupIzumiMap(void) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    float colour[4];
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(12, 0);
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.SetDefaultVS();
#endif
    FTBL.AssignLightParams(1, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetPlayerFlag(11, 1015)) {
        FTBL.DebugLogToFileRemoved("===  DISC_4 ====\n");
        FTBL.SetMapFieldDepthSlotEnabled(0, 3);
        FTBL.SetMapFieldDepthSlotEnabled(0, 5);
    }
#endif
    FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
    FTBL.AssignLightProgram(2);
    FTBL.AssignLightProgram(3);
    FTBL.AssignLightProgram(4);
    FTBL.AssignLightProgram(5);
    FTBL.AssignLightProgram(6);
    FTBL.SetupLightConfig();
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckIsArgEquZero(1, 1);
#else
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '0')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '1')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('D', 'R', 'T', '2')), 0);
    FTBL.ApplyCharacterGeometryLighting(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'I', 'T', 'L')), 0);
    colour[0] = 1;
    colour[1] = .8f;
    colour[2] = .8f;
    colour[3] = .8f;
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '1'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '3'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '5'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '7'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '9'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '1'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '3'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '5'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '7'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '9'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '2'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '4'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '6'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '0', '8'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '0'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '2'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '4'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '6'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '1', '8'), colour);
    FTBL.SetScenarioReflectorBoardValues(SHEN_NAME4('S', 'T', '2', '0'), colour);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SFIZ_RYO), 1);
#endif
}
#else
void SetupIzumiMap(float) {
    EV_SetWeatherInstruction(0x780, 0);
    EV_SetWeatherInstruction(0x0c, 0);
    EV_SetModelDataDefaultVertexShader();
    SetDefaultVS();
    EV_AssignLightParams(1, 1);
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1015)) {
        SetMapFieldDepthSlotEnabled(0, 3);
        SetMapFieldDepthSlotEnabled(0, 5);
    }
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    for (std::uint32_t index = 2; index <= 6; ++index)
        AssignLightProgram(index);
    SetupLightConfig();
    for (shen_name character : SFIZ_LIT_MODELS)
        ApplyCharacterGeometryLighting(ctrlGetCharaByName(character), 0);
    Vector4 colour = SFIZ_REFBOARD_COLOUR;
    for (shen_name character : SFIZ_REFBOARD_CHARACTERS)
        SetScenarioReflectorBoardValues(character, &colour);
    SetPluralControlFor(ctrlGetCharaByName(SFIZ_RYO), 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void HideIzumiActors(void) {
    int i;
    for (i = 1; characters[i] != 0xffffffffU; ++i)
        EVT_AT_CharaDraw(characters[i], 0, 1);
}
#endif
#else
void HideIzumiActors() {
    for (std::uint32_t index = 1; SFIZ_CHARACTERS[index].name != EVENT_CHARACTER_INVALID.name; ++index) {
        EV_ToggleCharacterFlag(SFIZ_CHARACTERS[index]);
        EV_DisableCharacterDisplay(SFIZ_CHARACTERS[index]);
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition areaSfizScriptDefinition{.areaId = SFIZ_AREA, .field04 = 0, .init = InitializeIzumi, .main = StartIzumi};
} // namespace shenmue::s2
#endif
