#include "s2/areas/area_uede.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/motion.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include <cstring>
namespace shenmue::s2::areas {
std::int32_t uedeOpponentIndex, uedeOpponentPose, uedeStartingCash, uedeInfoPlayed, uedeWinStreak, uedeDiceSpeaker, uedeVoiceCount;
char uedeVoicePrefixes[4][16], uedeVoices[16][12];
shen_name uedeCharacterList[]{UEDE_RYO, UEDE_INVALID, UEDE_INVALID, UEDE_INVALID};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeUede() {
    uedeCharacterList[0] = UEDE_RYO;
    uedeCharacterList[1] = UEDE_INVALID;
    uedeCharacterList[2] = UEDE_INVALID;
    uedeCharacterList[3] = UEDE_INVALID;
    uedeOpponentPose = 0;
    uedeOpponentIndex = 0;
    uedeDiceSpeaker = 0;
    uedeStartingCash = 0;
    uedeInfoPlayed = 0;
    uedeWinStreak = 0;
    uedeVoiceCount = 0;
    std::memset(uedeVoicePrefixes, 0, sizeof(uedeVoicePrefixes));
    std::memset(uedeVoices, 0, sizeof(uedeVoices));
}
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_ENTRY
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) RunUede(unsigned int argument) {
    HLibTask *task;
    UedeWork *work;
    uedeOpponentIndex = argument;
    FTBL.SetPlayerControlEnabled(0);
    EVT_AT_MenCtrl(1, 0, 0, 0, 0, 255, 0, 0, 0, 1);
    task = FTBL.HLib_EnqueueTaskWithParameter(UedeInitializeCharacters, 4, 11, 168, UEDE_TASK);
    work = FTBL.HLib_GetTaskParameter(task);
    work->self = task;
    work->state = 0;
    uedeInfoPlayed = 0;
    uedeWinStreak = 0;
    UedeSelectOpponent(work);
    uedeCharacterList[1] = work->opponent;
    uedeCharacterList[2] = work->previousBase;
    uedeCharacterList[3] = 0xffffffff;
    work->characters = Queue_EVT_AT_ReadChr(task, uedeCharacterList);
    EventDebugRegister(3, UedeAbort, work, 3000000);
}
#else
void RunUede(std::uintptr_t argument) {
    uedeOpponentIndex = static_cast<std::int32_t>(argument);
    SetPlayerControlEnabled(0);
    HLib::Task *filmTask = HLib::EnqueueTaskWithParameter(EVT_AT_MenCtrl_Callback, 6, 0x0b, sizeof(EventFilmControl), UEDE_TASK);
    RegisterEventTask(filmTask);
    EventFilmControl *film = static_cast<EventFilmControl *>(HLib::GetTaskParameter(filmTask));
    *film = {.cleanup = 1,
        .frames = 1,
        .startAlpha = 0,
        .startRed = 0,
        .startGreen = 0,
        .startBlue = 0,
        .targetAlpha = 255,
        .targetRed = 0,
        .targetGreen = 0,
        .targetBlue = 0,
        .delay = 1};
    HLib::Task *task = HLib::EnqueueTaskWithParameter(UedeInitializeCharacters, 4, 0x0b, sizeof(UedeWork), UEDE_TASK);
    UedeWork *work = static_cast<UedeWork *>(HLib::GetTaskParameter(task));
    uedeInfoPlayed = 0;
    uedeWinStreak = 0;
    work->self = task;
    work->state = 0;
    if (g_currentMap.name == UEDE_AREA.name) {
        work->opponent = uedeOpponents[6];
        uedeOpponentIndex = 8;
    } else
        work->opponent = uedeOpponents[uedeOpponentIndex];
    work->previousBase = UEDE_INVALID;
    work->audio = "01020000";
    uedeCharacterList[1] = work->opponent;
    uedeCharacterList[2] = work->previousBase;
    uedeCharacterList[3] = UEDE_INVALID;
    work->characters = Queue_EVT_AT_ReadChr(task, uedeCharacterList);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_RESOURCES
#if defined(SHENMUE_EVENT_OVERLAY)
void UedePrepareResources(UedeWork *work) {
    FTBL.FinishLoading();
    FTBL.EV_EventSetUpHelpIcon_0(0x47, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "UEDE", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "UEDE", 0, 0);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene(work->audio);
    FTBL.EV_LoadAudio(work->audio, 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0102");
    switch (g_currentMap) {
    case SHEN_NAME4('A', 'K', 'T', '0'):
    case SHEN_NAME4('A', 'K', 'T', '1'):
    case SHEN_NAME4('A', 'K', 'T', '2'):
    case SHEN_NAME4('A', 'K', 'T', '3'):
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(UEDE_RYO), 0);
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(work->opponent), 0);
        break;
    }
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(UEDE_RYO));
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(work->opponent));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(UEDE_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(UEDE_RYO), 1, 1, 0);
    Queue_EVT_AT_CtrlHandUp_1(UEDE_RYO, 0, (void *)openHandPoseCommand, 8, 0);
    Queue_EVT_AT_CtrlHandUp_1(UEDE_RYO, 1, (void *)openHandPoseCommand, 8, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(work->opponent), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(work->opponent), 1, 1, 0);
    Queue_EVT_AT_CtrlHandUp_1(work->opponent, 0, (void *)uedeCupHandPose, 8, 0);
    Queue_EVT_AT_CtrlHandUp_1(work->opponent, 1, (void *)uedeCupHandPose, 8, 0);
    work->played = 0;
    work->repeat = 0;
    uedeStartingCash = FTBL.GetPlayerStat(2);
    if (FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(work->opponent)) == 6)
        uedeOpponentPose = 1;
    else
        uedeOpponentPose = 0;
    UedeSetVoicePrefix(0, "0102A");
    switch (work->opponent) {
    case SHEN_NAME4('S', 'N', 'N', '_'):
        UedeSetVoicePrefix(1, "0102B");
        break;
    case SHEN_NAME4('S', 'Y', 'Y', '_'):
        UedeSetVoicePrefix(1, "0102C");
        break;
    case SHEN_NAME4('E', 'M', 'I', '_'):
        UedeSetVoicePrefix(1, "0102D");
        break;
    case SHEN_NAME4('S', 'S', 'A', '_'):
        UedeSetVoicePrefix(1, "0102E");
        break;
    case SHEN_NAME4('A', 'H', 'E', '_'):
        UedeSetVoicePrefix(1, "0102F");
        break;
    case SHEN_NAME4('K', 'C', 'H', '_'):
        UedeSetVoicePrefix(1, "0102G");
        break;
    case SHEN_NAME4('K', 'K', 'K', '_'):
        UedeSetVoicePrefix(1, "0102H");
        break;
    case SHEN_NAME4('D', 'S', '2', '_'):
        UedeSetVoicePrefix(1, "0102I");
        break;
    }
}
#else
void UedePrepareResources(UedeWork &work) {
    FinishLoading();
    EV_EventSetUpHelpIcon_0(0x47, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("UEDE"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("UEDE"), 0);
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene(work.audio);
    EV_LoadAudio(work.audio, 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0102");
    if (((g_currentMap.name - SHEN_NAME(AKT0)) & 0xfcffffffU) == 0) {
        charaSetDisplayEnabledFlag(ctrlGetCharaByName(UEDE_RYO), 0);
        charaSetDisplayEnabledFlag(ctrlGetCharaByName(work.opponent), 0);
    }
    SetLowQualityHands(ctrlGetCharaByName(UEDE_RYO));
    SetLowQualityHands(ctrlGetCharaByName(work.opponent));
    SetHighModelXYZ(ctrlGetCharaByName(UEDE_RYO), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(UEDE_RYO), 1, 1, 0);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(UEDE_RYO), 0, reinterpret_cast<std::byte *>(openHandPoseCommand), 8);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(UEDE_RYO), 1, reinterpret_cast<std::byte *>(openHandPoseCommand), 8);
    SetHighModelXYZ(ctrlGetCharaByName(work.opponent), 1, 0, 0);
    SetHighModelXYZ(ctrlGetCharaByName(work.opponent), 1, 1, 0);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(work.opponent), 0, reinterpret_cast<std::byte *>(uedeCupHandPose), 8);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(work.opponent), 1, reinterpret_cast<std::byte *>(uedeCupHandPose), 8);
    work.played = 0;
    uedeStartingCash = static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash));
    uedeOpponentPose = mtwkGetRigBoneId(scenFindMotionwork(work.opponent)) == 6;
    std::strcpy(uedeVoicePrefixes[0], "0102A");
    switch (work.opponent.name) {
    case SHEN_NAME(AHE_):
        std::strcpy(uedeVoicePrefixes[1], "0102F");
        break;
    case SHEN_NAME(SSA_):
        std::strcpy(uedeVoicePrefixes[1], "0102E");
        break;
    case SHEN_NAME(SNN_):
        std::strcpy(uedeVoicePrefixes[1], "0102B");
        break;
    case SHEN_NAME(SYY_):
        std::strcpy(uedeVoicePrefixes[1], "0102C");
        break;
    case SHEN_NAME(EMI_):
        std::strcpy(uedeVoicePrefixes[1], "0102D");
        break;
    case SHEN_NAME(KCH_):
        std::strcpy(uedeVoicePrefixes[1], "0102G");
        break;
    case SHEN_NAME(KKK_):
        std::strcpy(uedeVoicePrefixes[1], "0102H");
        break;
    case SHEN_NAME(DS2_):
        std::strcpy(uedeVoicePrefixes[1], "0102I");
        break;
    default:
        break;
    }
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_UEDE_PART == UEDE_PART_RESOURCES
void UedeSelectOpponent(UedeWork *work) {
    if (g_currentMap == UEDE_AREA) {
        uedeOpponentIndex = 8;
        work->opponent = SHEN_NAME4('K', 'K', 'K', '_');
    } else
        work->opponent = uedeOpponentDefinitions[uedeOpponentIndex].opponent;
    work->previousBase = uedeOpponentDefinitions[uedeOpponentIndex].previousBase;
    work->audio = uedeOpponentDefinitions[uedeOpponentIndex].audio;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_RESOURCES
#if defined(SHENMUE_EVENT_OVERLAY)
void UedeInitializeCharacters(void *data) {
    UedeWork *work = data;
    Vector3 position, scale;
    float angle;
    UedePrepareResources(work);
    FTBL.CreateEventCharacter(3, 0, UEDE_BASE);
    FTBL.CreateEventCharacter(3, 0, UEDE_CAMERA);
    position = wanChaiBS[uedeOpponentIndex].position;
    angle = wanChaiBS[uedeOpponentIndex].angleY;
    work->maximumBet = wanChaiBS[uedeOpponentIndex].secondDigits;
    work->minimumBet = wanChaiBS[uedeOpponentIndex].firstDigits;
    EVT_AT_SetPos(UEDE_BASE, 0xffffffff, position.x, position.y, position.z, 0);
    EVT_AT_SetAngY(UEDE_BASE, 0xffffffff, angle, 0);
    FTBL.npcSetAreaName(UEDE_REGION, &position, 2.0f, 1);
    EVT_AT_SetPos(UEDE_RYO, UEDE_BASE, 0.0f, 0.0f, 1.3f, 0);
    EVT_AT_SetAngY(UEDE_RYO, UEDE_BASE, 0.0f, 0);
    EVT_AT_SetPos(work->opponent, UEDE_BASE, 0.0f, 0.0f, -0.9f, 0);
    EVT_AT_SetAngY(work->opponent, UEDE_BASE, 200.0f, 0);
    EVT_AT_SetPos(UEDE_POT, UEDE_BASE, -0.12f, 0.755f, 0.07f, 0);
    EVT_AT_SetAngY(UEDE_POT, UEDE_BASE, 0.0f, 0);
    EVT_AT_SetPos(UEDE_CAMERA, UEDE_BASE, 0.0f, 0.0f, 1.3f, 0);
    EVT_AT_SetAngY(UEDE_CAMERA, UEDE_BASE, 0.0f, 0);
    EVT_AT_SetMot(work->opponent, *(uedeOpponentPose + uedeIdleMotions), 0.0f, 1.0f, 0x40000000, 0);
    if (FTBL.DoesScenarioCharacterExist(UEDE_TABLE)) {
        scale.x = 0.5f;
        scale.y = 1.0f;
        scale.z = 0.5f;
        FTBL.mtwkSetMotionworkScale3(UEDE_TABLE, &scale);
        EVT_AT_SetPos(UEDE_TABLE, UEDE_BASE, -0.1f, 0.0f, 0.0f, 0);
        EVT_AT_SetAngY(UEDE_TABLE, UEDE_BASE, 0.0f, 0);
        FTBL.AT_SetLocalBaseChara(UEDE_TABLE, UEDE_BASE);
    }
    FTBL.AT_SetLocalBaseChara(UEDE_DICE1, UEDE_BASE);
    FTBL.AT_SetLocalBaseChara(UEDE_DICE2, UEDE_BASE);
    if (g_currentMap != UEDE_AREA)
        FTBL.EV_DisableCharacterDisplay(UEDE_POT);
    if (FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(work->opponent)) == 6)
        uedeOpponentPose = 1;
    else
        uedeOpponentPose = 0;
    FTBL.EV_NPC_NewLoadSw_0(1);
    if (g_currentMap == SHEN_NAME4('A', 'K', 'T', '0') || g_currentMap == SHEN_NAME4('A', 'K', 'T', '2')) {
        FTBL.HLib_SetCurrentTaskTo(UedeIntroductionCamera);
        QueueSkNpcWait(work->self);
    } else {
        FTBL.HLib_SetCurrentTaskTo(UedeTalk);
        QueueSkNpcWait(work->self);
    }
}
#else
void UedeInitializeCharacters(void *data) {
    UedeWork &work = *static_cast<UedeWork *>(data);
    SetLoadingDrawFlags(3);
    UedePrepareResources(work);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, UEDE_BASE);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, UEDE_CAMERA);
    const UedeVenue &venue = uedeVenues[uedeOpponentIndex];
    work.maximumBet = venue.maximumBet;
    work.minimumBet = venue.minimumBet;
    EventSetPosition basePosition{.character = UEDE_BASE, .parent = UEDE_INVALID, .position = venue.position};
    EVT_AT_SetPosRot(&basePosition);
    EventSetAngle baseAngle{.character = UEDE_BASE, .parent = UEDE_INVALID, .degrees = venue.angle};
    EVT_AT_SetAngY_Callback(&baseAngle);
    npcSetAreaName(UEDE_REGION, &venue.position, 2, 1);
    EventSetPosition ryoPosition{.character = UEDE_RYO, .parent = UEDE_BASE, .position = {0, 0, 1.3f}};
    EVT_AT_SetPosRot(&ryoPosition);
    EventSetAngle ryoAngle{.character = UEDE_RYO, .parent = UEDE_BASE};
    EVT_AT_SetAngY_Callback(&ryoAngle);
    EventSetPosition opponentPosition{.character = work.opponent, .parent = UEDE_BASE, .position = {0, 0, -.9f}};
    EVT_AT_SetPosRot(&opponentPosition);
    EventSetAngle opponentAngle{.character = work.opponent, .parent = UEDE_BASE, .degrees = 200};
    EVT_AT_SetAngY_Callback(&opponentAngle);
    EventSetPosition potPosition{.character = UEDE_POT, .parent = UEDE_BASE, .position = {-.12f, .755f, .07f}};
    EVT_AT_SetPosRot(&potPosition);
    EventSetAngle potAngle{.character = UEDE_POT, .parent = UEDE_BASE};
    EVT_AT_SetAngY_Callback(&potAngle);
    EventSetPosition cameraPosition{.character = UEDE_CAMERA, .parent = UEDE_BASE, .position = {0, 0, 1.3f}};
    EVT_AT_SetPosRot(&cameraPosition);
    EventSetAngle cameraAngle{.character = UEDE_CAMERA, .parent = UEDE_BASE};
    EVT_AT_SetAngY_Callback(&cameraAngle);
    EventSetMotion motion{.character = work.opponent, .animation = uedeIdleMotions[uedeOpponentPose], .speed = 1, .flags = 0x40000000U};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(static_cast<std::uint16_t>(motion.animation));
    if (DoesScenarioCharacterExist(UEDE_TABLE)) {
        const Vector3 scale{.5f, 1, .5f};
        mtwkSetMotionworkScale3(UEDE_TABLE, &scale);
        EventSetPosition tablePosition{.character = UEDE_TABLE, .parent = UEDE_BASE, .position = {-.1f, 0, 0}};
        EVT_AT_SetPosRot(&tablePosition);
        EventSetAngle tableAngle{.character = UEDE_TABLE, .parent = UEDE_BASE};
        EVT_AT_SetAngY_Callback(&tableAngle);
        AT_SetLocalBaseChara(UEDE_TABLE, UEDE_BASE);
    }
    AT_SetLocalBaseChara(UEDE_DICE[0], UEDE_BASE);
    AT_SetLocalBaseChara(UEDE_DICE[1], UEDE_BASE);
    if (g_currentMap.name != UEDE_AREA.name)
        EV_DisableCharacterDisplay(UEDE_POT);
    uedeOpponentPose = mtwkGetRigBoneId(scenFindMotionwork(work.opponent)) == 6;
    EV_NPC_NewLoadSw(1);
    HLib::SetCurrentTaskTo(UedeWaitLoading);
    QueueSkNpcWait(work.self);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void UedeWaitLoading(void *) {
    HLib::SetCurrentTaskTo(((g_currentMap.name - SHEN_NAME(AKT0)) & 0xfdffffffU) != 0 ? UedeTalk : UedeIntroductionCamera);
    ResetLoadingDrawState();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_RESOURCES
#if defined(SHENMUE_EVENT_OVERLAY)
void UedeIntroductionCamera(void *data) {
    EVT_AT_CharaDisp(UEDE_RYO, 0, 1);
    EVT_AT_CharaDisp(UEDE_RYO, 430, 0);
    EVT_AT_SetCam(2000, UEDE_BASE, UEDE_BASE, 0, 0, 0);
    EVT_AT_SetCam(2001, UEDE_BASE, UEDE_BASE, 0, 0, 250);
    EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(UedeTalk);
    FTBL.HLib_SetupTaskDelay(430);
}
#else
void UedeIntroductionCamera(void *) {
    EV_DisableCharacterDisplay(UEDE_RYO);
    HLib::Task *displayTask = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), UEDE_TASK);
    RegisterEventTask(displayTask);
    StepObjectDisplayWork *display = static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(displayTask));
    display->cleanup = 1;
    display->character = UEDE_RYO;
    display->delay = 430;
    EventSetCamera camera{.camera = 2000, .eye = UEDE_BASE, .target = UEDE_BASE};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    HLib::Task *cameraTask = HLib::EnqueueTaskWithParameter(EVT_AT_SetCam_Callback, 6, 0x0b, sizeof(EventSetCamera), UEDE_TASK);
    RegisterEventTask(cameraTask);
    EventSetCamera *queued = static_cast<EventSetCamera *>(HLib::GetTaskParameter(cameraTask));
    queued->cleanup = 1;
    queued->camera = 2001;
    queued->eye = UEDE_BASE;
    queued->target = UEDE_BASE;
    queued->context = 0;
    queued->angle = 0;
    queued->delay = 250;
    EventFilmControl film{.frames = 30, .startAlpha = 255};
    EVT_AT_MenCtrl_Callback(&film);
    HLib::SetCurrentTaskTo(UedeTalk);
    HLib::SetupTaskDelay(430);
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_UEDE_PART == UEDE_PART_RESOURCES
void UedeAbort(void *data) {
    UedeEnd(data);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_STOP
#if defined(SHENMUE_EVENT_OVERLAY)
void UedeStop(void *data) {
    if (g_currentMap == UEDE_AREA)
        FTBL.HLib_SetCurrentTaskTo(UedeTalk);
    else if (UedeCheckMob()) {
        FTBL.spmFadeOut(0);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetCurrentTaskTo(UedeEnd);
        FTBL.HLib_SetupTaskDelay(30);
    } else {
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(0);
        FTBL.HLib_SetCurrentTaskTo(UedeEnd);
        FTBL.HLib_SetupTaskDelay(30);
    }
}
#else
void UedeStop(void *) {
    if (g_currentMap.name == UEDE_AREA.name)
        HLib::SetCurrentTaskTo(UedeTalk);
    else {
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        HLib::SetCurrentTaskTo(UedeEnd);
        HLib::SetupTaskDelay(30);
    }
}
#endif
#endif
// @verified - p
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_UEDE_PART == UEDE_PART_CLEANUP
#if defined(SHENMUE_EVENT_OVERLAY)
void UedeEnd(void *data) {
    UedeWork *work = data;
    switch (g_currentMap) {
    case SHEN_NAME4('A', 'K', 'T', '0'):
    case SHEN_NAME4('A', 'K', 'T', '1'):
    case SHEN_NAME4('A', 'K', 'T', '2'):
    case SHEN_NAME4('A', 'K', 'T', '3'):
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(UEDE_RYO), 1);
        FTBL.charaSetDisplayEnabledFlag(FTBL.ctrlGetCharaByName(work->opponent), 1);
        break;
    }
    FTBL.npcSetAreaName(UEDE_REGION, 0, 0.0f, 0);
    EVT_AT_SetPoint(UEDE_RYO, 0, 0, 3, 0, 0, 0, 0x10000000);
    EVT_AT_SetPoint(work->opponent, 0, 0, 3, 0, 0, 0, 0x10000000);
    FTBL.EV_FreeAuthorPak(0, "0102");
    FTBL.SetScenarioCharacterKillMode(UEDE_BASE, 1);
    FTBL.SetScenarioCharacterKillMode(UEDE_CAMERA, 1);
    FTBL.AT_SetLocalBaseChara(UEDE_DICE1, 0xffffffff);
    FTBL.AT_SetLocalBaseChara(UEDE_DICE2, 0xffffffff);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(UEDE_RYO));
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(work->opponent));
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_spmBeginSampleExecute(0);
    UedeQueueMob(0xffffffff, 0);
    ET_AT_KillWork(work->characters);
    FTBL.EV_HLKillOtherHierarchyTask(work->self);
    EventDebugUnregister(3);
    UedeDiceNullsub();
    UedePlacementNullsub();
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "UEDE", 0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
}
#else
void UedeEnd(void *data) {
    UedeWork &work = *static_cast<UedeWork *>(data);
    if (((g_currentMap.name - SHEN_NAME(AKT0)) & 0xfcffffffU) == 0) {
        charaSetDisplayEnabledFlag(ctrlGetCharaByName(UEDE_RYO), 1);
        charaSetDisplayEnabledFlag(ctrlGetCharaByName(work.opponent), 1);
    }
    npcSetAreaName(UEDE_REGION, nullptr, 0, 0);
    EventSetPoint ryoPoint{.character = UEDE_RYO, .trackingMode = 3, .flags = 0x10000000U};
    EVT_AT_SetPoint_Callback(&ryoPoint);
    EventSetPoint opponentPoint{.character = work.opponent, .trackingMode = 3, .flags = 0x10000000U};
    EVT_AT_SetPoint_Callback(&opponentPoint);
    EV_FreeAuthorPak(0, "0102");
    SetCharaKill(UEDE_BASE, 1);
    SetCharaKill(UEDE_CAMERA, 1);
    AT_SetLocalBaseChara(UEDE_DICE[0], UEDE_INVALID);
    AT_SetLocalBaseChara(UEDE_DICE[1], UEDE_INVALID);
    EV_EventSetUpHelpIcon_0(0, 0);
    hndlSetFlags(ctrlGetCharaByName(UEDE_RYO));
    hndlSetFlags(ctrlGetCharaByName(work.opponent));
    sbtLoadProgram();
    EV_spmBeginSampleExecute();
    ET_AT_KillWork(work.characters);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.self);
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("UEDE"), 0);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    EV_NPC_NewLoadSw(1);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition uedeScriptDefinition{.areaId = UEDE_AREA, .field04 = 0, .init = InitializeUede, .main = RunUede};
} // namespace shenmue::s2::areas
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_UEDE_PART == UEDE_PART_ENTRY
UedeOpponentDefinition uedeOpponentDefinitions[9] = {{SHEN_NAME4('A', 'H', 'E', '_'), 0xffffffff, uedeAudio},
    {SHEN_NAME4('S', 'S', 'A', '_'), 0xffffffff, uedeAudio}, {SHEN_NAME4('S', 'N', 'N', '_'), 0xffffffff, uedeAudio},
    {SHEN_NAME4('S', 'Y', 'Y', '_'), 0xffffffff, uedeAudio}, {SHEN_NAME4('E', 'M', 'I', '_'), 0xffffffff, uedeAudio},
    {SHEN_NAME4('K', 'C', 'H', '_'), 0xffffffff, uedeAudio}, {SHEN_NAME4('K', 'K', 'K', '_'), 0xffffffff, uedeAudio},
    {SHEN_NAME4('D', 'S', '2', '_'), 0xffffffff, uedeAudio}, {SHEN_NAME4('K', 'Y', 'O', '_'), 0xffffffff, uedeAudio}};
shen_name uedeCharacterList[4] = {UEDE_RYO, 0xffffffff, 0xffffffff, 0xffffffff};
#endif
