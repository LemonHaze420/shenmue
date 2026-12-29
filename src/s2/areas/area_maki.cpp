#include "s2/areas/area_maki.hpp"
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_MAKI_CORE_DATA)
static int makiSelectedFirewood;
static Vector3 makiSavedPosition;
static Vector3i makiSavedRotation;
static int makiRetainedSelection;
static int makiSavedCameraContext;
static MakiSearchTarget makiFirewoodTargets[30];
static int makiSavedRootMode, makiSavedBlendFrames;
MakiRuntime makiRuntime;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/maki_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/memo.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/search.hpp"
#include "s2/screen_film.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include <cstring>

namespace shenmue::s2::areas {
MakiRuntime makiRuntime;
SearchTarget makiFirewoodTargets[30];
std::int32_t makiSelectedFirewood, makiSavedCameraContext, makiPreviousDeposit, makiSavedRootMode, makiSavedBlendFrames;
Vector3 makiSavedPosition;
Vector3i makiSavedRotation;
namespace {

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void InitializeMakiEvent() {
    std::memset(&makiRuntime, 0, sizeof(makiRuntime));
    makiSavedCameraContext = 0;
    std::memset(makiFirewoodTargets, 0, sizeof(makiFirewoodTargets));
    makiPreviousDeposit = -1;
    makiSavedPosition = {.x = 0, .y = 0, .z = 0};
    makiSavedRotation = {.x = 0, .y = 0, .z = 0};
    makiLighterColour = {.x = 0, .y = 0, .z = 0, .w = 0};
    makiLighterParameters = {.x = 0, .y = 0, .z = 0};
    makiLighterOffset = {.x = 0, .y = 0, .z = 0};
    makiSelectedFirewood = 0;
    makiSavedRootMode = 0;
    makiSavedBlendFrames = 0;
    makiLighterPhase = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_EXIT)
void MakiExit(void) {
    int i;
    int parameters[2];
    *makiRuntime.result = -1;
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(MAKI_RYO), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MAKI_RYO), 0, 0);
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(MAKI_SHENHUA), 59, 1))
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MAKI_SHENHUA), 0, 0);
    FTBL.clmdUtil(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 0);
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MAKI_RYO), 73, 0, 4);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MAKI_RYO), 73, 0, 3);
    for (i = 0; makiFirewoodPlacements[i].type != 3; ++i)
        FTBL.SetScenarioCharacterKillMode(makiFirewoodTargets[i].name, 1);
    FTBL.npcUpdateFlags(MAKI_SHENHUA);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_RYO), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 0, 1, 0);
    MakiCleanupLighter();
    ET_AT_KillWork(makiRuntime.characters);
    FTBL.CheckHelpIcon(0, 0, 0);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_FreeAuthorPak(0, "0518");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, (void *)"MAKI", 0, 0);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
    do {
        parameters[0] = 0;
        parameters[1] = 0;
        FTBL.camCtrlUtil(17, (int)parameters);
    } while (0);
    FTBL.EV_HLKillOtherHierarchyTask(makiRuntime.lightTask);
    FTBL.EV_HLKillOtherHierarchyTask(makiRuntime.mainTask);
    FTBL.FinishLoading();
    FTBL.EV_SetCanDoAreaJumpTo(1);
}
#endif
#else
void MakiExit() {
    using enum CameraState;
    *makiRuntime.result = -1;
    if (mtwkSetExtraFlag(scenFindMotionwork(MAKI_RYO), 59, 1))
        mtwkUpdateWithPosition(scenFindMotionwork(MAKI_RYO), nullptr, 0);
    if (mtwkSetExtraFlag(scenFindMotionwork(MAKI_SHENHUA), 59, 1))
        mtwkUpdateWithPosition(scenFindMotionwork(MAKI_SHENHUA), nullptr, 0);
    clmdUtil(ctrlGetScenarioChara(MAKI_SHENHUA), 0);
    EV_EventSetUpHelpIcon_0(0, 0);
    mtwkSetRegionFlag(scenFindMotionwork(MAKI_RYO), 73, 0, MotionRegion::LeftArm);
    mtwkSetRegionFlag(scenFindMotionwork(MAKI_RYO), 73, 0, MotionRegion::RightArm);
    for (std::int32_t i = 0; makiFirewoodPlacements[i].type != 3; ++i)
        SetCharaKill(makiFirewoodTargets[i].name, 1);
    EV_npcUpdateFlags(MAKI_SHENHUA);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_RYO), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_RYO), 0, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_SHENHUA), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_SHENHUA), 0, 1, 0);
    ResetScenarioCharacterAttachment(MAKI_LIGHTER);
    EV_DisableCharacterDisplay(MAKI_LIGHTER);
    SetLightEntryIndex(14, 0);
    ET_AT_KillWork(makiRuntime.characters);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    SetPlayerControlEnabled(0);
    EV_FreeAuthorPak(0, "0518");
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("MAKI"), 0);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
    const CameraUtilityParameters parameters{.first = 0, .second = 0};
    camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(makiRuntime.lightTask);
    HLib::EV_HLKillOtherHierarchyTask(makiRuntime.mainTask);
    FinishLoading();
    EV_SetCanDoAreaJumpTo(1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_BEGIN_WALK)
void MakiBeginWalk(void) {
    int frames = 0;
    switch (makiRuntime.phase) {
    case 0:
        EVT_AT_SetPos(MAKI_RYO, -1, 157.1f, 100, 389.4f, 0);
        EVT_AT_SetAngY(MAKI_RYO, -1, 315, 0);
        EVT_AT_SetPos(MAKI_SHENHUA, -1, 154.9f, 100, 393.5f, 0);
        EVT_AT_SetAngY(MAKI_SHENHUA, -1, 0, 0);
        EVT_AT_SetMot(MAKI_RYO, 0xf005, 0, 1, 0, 0);
        EVT_AT_SetMot(MAKI_SHENHUA, 0x4008, 0, 1, 0x40000000, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MAKI_RYO), 0x4004, 3);
        MakiAttachLighter(0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MAKI_RYO), .1f, 3);
        FTBL.camCtrlSetState(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        ++makiRuntime.phase;
        frames = 30;
        break;
    case 1: {
        struct {
            int mode, context;
        } parameters = {1, 1};
        FTBL.camCtrlUtil(17, (int)&parameters);
        EVT_AT_SetMot(MAKI_RYO, 0xf002, 0, 1, 0, 30);
        ++makiRuntime.phase;
        frames = 30;
        break;
    }
    case 2:
        makiRuntime.state = 1;
        makiRuntime.phase = 0;
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_SetCurrentTaskTo(MakiMainCallback);
        break;
    }
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
#endif
#else
void MakiBeginWalk() {
    using enum CameraState;
    switch (makiRuntime.phase) {
    case 0:
        EVT_AT_SetPos(MAKI_RYO, EVENT_CHARACTER_INVALID, {.x = 157.1f, .y = 100, .z = 389.4f}, 0);
        EVT_AT_SetAngY(MAKI_RYO, EVENT_CHARACTER_INVALID, 315, 0);
        EVT_AT_SetPos(MAKI_SHENHUA, EVENT_CHARACTER_INVALID, {.x = 154.9f, .y = 100, .z = 393.5f}, 0);
        EVT_AT_SetAngY(MAKI_SHENHUA, EVENT_CHARACTER_INVALID, 0, 0);
        EVT_AT_SetMot(MAKI_RYO, 0xf005, 0, 1, 0, 0);
        EVT_AT_SetMot(MAKI_SHENHUA, 0x4008, 0, 1, 0x40000000U, 0);
        mtwkRequestMotion(scenFindMotionwork(MAKI_RYO), 0x4004, MotionRegion::RightArm);
        MakiAttachLighter(0);
        mtwkSetSpeed(scenFindMotionwork(MAKI_RYO), .1f, MotionRegion::LeftArm);
        camCtrlSetState(Init);
        camCtrlSetFovTransitionTo(true);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        ++makiRuntime.phase;
        HLib::SetupTaskDelay(30);
        break;
    case 1: {
        const CameraUtilityParameters parameters{.first = 1, .second = 1};
        camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
        EVT_AT_SetMot(MAKI_RYO, 0xf002, 0, 1, 0, 30);
        ++makiRuntime.phase;
        HLib::SetupTaskDelay(30);
        break;
    }
    case 2:
        makiRuntime.state = 1;
        makiRuntime.phase = 0;
        SetPlayerControlEnabled(1);
        HLib::SetCurrentTaskTo(MakiMainCallback);
        break;
    default:
        break;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_FIND_FIREWOOD)
void MakiFindFirewood(void) {
    MakiDateTime time;
    Vector3 position;
    Vector3 centre = {154.8f, 100, 392.2f};
    shen_name name;
    if (makiRuntime.phase == 1) {
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        makiRuntime.phase = 0;
    }
    FTBL.GetCurrentDateTime((DateTime *)&time);
    if ((time.hour > 20 && time.minute > 29) || time.hour > 21)
        makiRuntime.state = 5;
    FTBL.GetCharaPosition(MAKI_RYO, -1, &position, 0);
    if (FTBL.ComputeAngle(&position, 2.8f, 0, 0x8000, &centre)) {
        if (time.hour == 21 && time.minute > 19)
            makiRuntime.state = 5;
        else
            makiRuntime.state = 3;
    }
    name = ((shen_name(*)(unsigned int))FTBL.srchGetTargetName)(0);
    if (name && (char)name == 'L' && (char)(name >> 8) == 'K') {
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
        if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
            if (makiRuntime.heldCount < 7)
                makiRuntime.state = 2;
            else {
                const char *first[2] = {0, 0};
                first[0] = "0518A040";
                first[1] = "0518A041";
                {
                    const char *second[2] = {0, 0};
                    second[0] = "0518A042";
                    second[1] = "0518A043";
                    FTBL.srchReset();
                    EVT_AT_SetVoice(first[FTBL.shenGetRandomInt32(2)], 0);
                    EVT_AT_SetVoice(second[FTBL.shenGetRandomInt32(2)], 40);
                    makiRuntime.phase = 1;
                    FTBL.SetPlayerControlEnabled(0);
                    FTBL.HLib_SetupTaskDelay(120);
                }
            }
        }
    }
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MAKI_RYO), .1f, 4);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MAKI_RYO), .1f, 3);
}
#endif
#else
void MakiFindFirewood() {
    using enum CameraState;
    if (makiRuntime.phase == 1) {
        camCtrlSetState(Init);
        SetPlayerControlEnabled(1);
        makiRuntime.phase = 0;
    }
    DateTime time;
    shenGetCurrentDateTime(time);
    if (time.hour >= 21 && (time.minute >= 30 || time.hour > 21))
        makiRuntime.state = 5;
    Vector3 position;
    EV_GetCharaPosition(MAKI_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    if (ComputeAngle(position, 2.8f, 0, 0x8000, {.x = 154.8f, .y = 100, .z = 392.2f})) {
        if (time.hour != 21)
            makiRuntime.state = 3;
        else {
            makiRuntime.state = 5;
            if (time.minute < 20)
                makiRuntime.state = 3;
        }
    }
    const shen_name focus = srchGetTargetName(0);
    if (focus.name == 0x4b4c) {
        const shen_name button{SHEN_NAME(BTEV)};
        GetBattleDataConfig(0, button);
        if (GetBattleDataConfig(1, button) && GetBattleDataConfig(2, button)) {
            if (makiRuntime.heldCount >= 7) {
                const char *first[]{"0518A040", "0518A041"}; // @text 0518A040 EN: "There's some here." | JA: "ここにもあるな…" ; 0518A041 EN: "Firewood=@" | JA: "…たき木だ。"
                const char *second[]{"0518A042", "0518A043"}; // @text 0518A042 EN: "I can't hold any more." | JA: "でも、これ以上は持ちきれないな。" ; 0518A043 EN: "I should go and put these down\nbefore I gather more." | JA: "いったん木を置いてこないと、\n拾えないな。"
                srchReset();
                EVT_AT_SetVoice(first[shenGetRandomInt32(2)], 0);
                EVT_AT_SetVoice(second[shenGetRandomInt32(2)], 40);
                makiRuntime.phase = 1;
                SetPlayerControlEnabled(0);
                HLib::SetupTaskDelay(120);
            } else
                makiRuntime.state = 2;
        }
    }
    mtwkSetSpeed(scenFindMotionwork(MAKI_RYO), .1f, MotionRegion::RightArm);
    mtwkSetSpeed(scenFindMotionwork(MAKI_RYO), .1f, MotionRegion::LeftArm);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_RUN)
void RunMakiEvent(int *result) {
    Vector3 scale = {1, 1, 1};
    int i;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_SetCanDoAreaJumpTo(0);
    FTBL.CheckHelpIcon(1, 0, 0);
    FTBL.EV_EventSetUpHelpIcon_0(5, 0);
    FTBL.UnknownCharaFunc(MAKI_SHENHUA);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 0, 1, 0);
    makiRuntime.state = 0;
    makiRuntime.heldCount = 0;
    makiRuntime.depositedCount = 0;
    makiRuntime.phase = 0;
    makiRuntime.result = result;
    makiRetainedSelection = 0;
    for (i = 0; makiFirewoodPlacements[i].type != 3; ++i) {
        const char *models[3] = {"KRC1IK5G", "KRC1IK6G", "KRC1IK7G"};
        shen_name name = SHEN_NAME4('L', 'K', '0', '0') + (i << 24);
        FTBL.CreateEventCharacter(3, (void *)models[makiFirewoodPlacements[i].type], name);
        FTBL.EV_AT_SetPos(name, 0x38000000, &makiFirewoodPlacements[i].position);
        FTBL.EV_AT_SetAngY_0(name, 0x38000000, &makiFirewoodPlacements[i].rotation, 0);
        FTBL.mtwkSetMotionworkScale3(name, &scale);
        FTBL.EV_EnableCharacterDisplay(name);
        makiFirewoodTargets[i].name = name;
        makiFirewoodTargets[i].type = 8;
        makiFirewoodTargets[i].flags = 0;
        makiFirewoodTargets[i].position = makiFirewoodPlacements[i].position;
        makiFirewoodTargets[i].radius = .5f;
        makiFirewoodTargets[i].direction = 0;
        makiFirewoodTargets[i].angle = 0;
    }
    makiFirewoodTargets[i].name = 0;
    {
        Vector3 position = {0, 0, 0};
        Vector3i rotation = {0, 0, 0};
        Queue_EVT_AT_Cling(MAKI_CLING, MAKI_RYO, 21, &position, &rotation, 0, 0);
        for (i = 0; i < 16; ++i) {
            makiRuntime.heldCharacters[i] = makiHeldLogs[i];
            EVT_AT_SetPos(makiHeldLogs[i], MAKI_CLING, 0, .08f, .2f, 0);
            EVT_AT_SetAng(makiRuntime.heldCharacters[i], MAKI_CLING, 0, 135, 0, 0);
        }
        FTBL.AT_SetLocalBaseChara(MAKI_SMALL_LOG, MAKI_CLING);
        FTBL.AT_SetLocalBaseChara(MAKI_MIDDLE_LOG, MAKI_CLING);
        FTBL.AT_SetLocalBaseChara(MAKI_LARGE_LOG, MAKI_CLING);
        FTBL.mtwkSetMotionworkScale3(MAKI_SMALL_LOG, &scale);
        FTBL.mtwkSetMotionworkScale3(MAKI_MIDDLE_LOG, &scale);
        FTBL.mtwkSetMotionworkScale3(MAKI_LARGE_LOG, &scale);
        FTBL.srchSetTarget(2, makiFirewoodTargets);
        FTBL.EV_FreeAuthorPak(1, "0518");
        makiRuntime.mainTask = FTBL.HLib_EnqueueTaskWithoutParameter(MakiMainCallback, 4, 11, MAKI_TASK);
        makiRuntime.lightTask = QueueMakiLighterLight();
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, (void *)"MAKI", 0, 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, (void *)"MAKI", 0, 0);
        FTBL.clmdUtil(FTBL.ctrlGetCharaByName(MAKI_SHENHUA), 15);
        makiRuntime.characters = Queue_EVT_AT_ReadChr(makiRuntime.mainTask, (shen_name *)makiEventCharacterNames);
    }
}
#endif
#else
void RunMakiEvent(std::uintptr_t argument) {
    SetPlayerControlEnabled(0);
    EV_SetCanDoAreaJumpTo(0);
    CheckHelpIcon(1, 0, CheckHelpIconOp::Set);
    EV_EventSetUpHelpIcon_0(5, 0);
    EV_npcUnknownFunc(MAKI_SHENHUA);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_RYO), 1, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_RYO), 1, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_SHENHUA), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(MAKI_SHENHUA), 0, 1, 0);
    makiRuntime.result = reinterpret_cast<std::int32_t *>(argument);
    makiRuntime.state = 0;
    makiRuntime.heldCount = 0;
    makiRuntime.depositedCount = 0;
    makiRuntime.phase = 0;
    const char *models[]{"KRC1IK5G", "KRC1IK6G", "KRC1IK7G"};
    std::int32_t index = 0;
    shen_name character{SHEN_NAME(LK00)};
    for (; makiFirewoodPlacements[index].type != 3; ++index, character.name += 0x01000000U) {
        const MakiFirewoodPlacement &placement = makiFirewoodPlacements[index];
        CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>(models[placement.type]), character);
        EV_AT_SetPos(character, EventTransformFlags::AllAxes, placement.position);
        EV_AT_SetAngY(character, EventTransformFlags::AllAxes, placement.rotation);
        const Vector3 scale{.x = 1, .y = 1, .z = 1};
        mtwkSetMotionworkScale3(character, &scale);
        EV_EnableCharacterDisplay(character);
        SearchTarget &target = makiFirewoodTargets[index];
        target.position.x = placement.position.x;
        target.position.y = placement.position.y;
        target.position.z = placement.position.z;
        target.name = character;
        target.flags = 8;
        target.lockonAngle = .5f;
    }
    makiFirewoodTargets[index].name = shen_name{};
    EventCling cling{.cleanup = 0,
        .target = MAKI_CLING,
        .character = MAKI_RYO,
        .bone = 21,
        .position = {.x = 0, .y = 0, .z = 0},
        .rotation = {.x = 0, .y = 0, .z = 0},
        .mode = 0,
        .delay = 0};
    EVT_AT_Cling(&cling);
    for (std::int32_t i = 0; i < 16; ++i) {
        makiRuntime.heldCharacters[i] = makiHeldLogs[i];
        EVT_AT_SetPos(makiRuntime.heldCharacters[i], MAKI_CLING, {.x = 0, .y = .08f, .z = .2f}, 0);
        EventSetRawAngle angle{
            .cleanup = 0, .character = makiRuntime.heldCharacters[i], .parent = MAKI_CLING, .rotation = {.x = 0, .y = 24576, .z = 0}, .delay = 0};
        EVT_AT_SetAng_Callback(&angle);
    }
    AT_SetLocalBaseChara(MAKI_SMALL_LOG, MAKI_CLING);
    AT_SetLocalBaseChara(MAKI_MIDDLE_LOG, MAKI_CLING);
    AT_SetLocalBaseChara(MAKI_LARGE_LOG, MAKI_CLING);
    const Vector3 scale{.x = 1, .y = 1, .z = 1};
    mtwkSetMotionworkScale3(MAKI_SMALL_LOG, &scale);
    mtwkSetMotionworkScale3(MAKI_MIDDLE_LOG, &scale);
    mtwkSetMotionworkScale3(MAKI_LARGE_LOG, &scale);
    srchSetTarget(2, makiFirewoodTargets);
    EV_FreeAuthorPak(1, "0518");
    makiRuntime.mainTask = HLib::EnqueueTaskWithoutParameter(MakiMainCallback, 4, 0x0b, static_cast<std::int32_t>(MAKI_TASK.name));
    makiRuntime.lightTask = QueueMakiLighterLight();
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("MAKI"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("MAKI"), 0);
    clmdUtil(ctrlGetScenarioChara(MAKI_SHENHUA), 15);
    makiRuntime.characters = Queue_EVT_AT_ReadChr(makiRuntime.mainTask, makiReadCharacters);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_MAIN_CALLBACK)
void MakiMainCallback(void *data) {
    int frames = 0;
    switch (makiRuntime.state) {
    case 0:
        MakiBeginWalk();
        break;
    case 1:
        MakiFindFirewood();
        break;
    case 2:
        frames = MakiCollectFirewood();
        break;
    case 3:
        frames = MakiReturnToCampfire();
        break;
    case 4:
        frames = MakiFinishCollecting();
        break;
    case 5:
        frames = MakiNightfall();
        break;
    case 6:
        MakiExit();
        break;
    }
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
#endif
#else
void MakiMainCallback(void *) {
    std::int32_t delay = 0;
    switch (makiRuntime.state) {
    case 0:
        MakiBeginWalk();
        return;
    case 1:
        MakiFindFirewood();
        return;
    case 2:
        delay = MakiCollectFirewood();
        break;
    case 3:
        delay = MakiReturnToCampfire();
        break;
    case 4:
        delay = MakiFinishCollecting();
        break;
    case 5:
        delay = MakiNightfall();
        break;
    case 6:
        MakiExit();
        return;
    default:
        return;
    }
    if (delay > 0)
        HLib::SetupTaskDelay(delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_LOCK_PLAYER_FOR_SEQUENCE)
void MakiLockPlayerForSequence(void) {
    do {
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_refreshPadControlData(0, 1);
        FTBL.EV_SetMemoStateTo(1);
        FTBL.EV_SetCharaControllerFlags(MAKI_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(MAKI_RYO, 3, 0);
        makiSavedCameraContext = ((int (*)(int, int))FTBL.camCtrlUtil)(16, 0);
    } while (0);
    FTBL.EV_EnableCharacterDisplay(MAKI_RYO);
    {
        register int *savedRootMode __asm__("r10") = &makiSavedRootMode;
        SHENMUE_EVENT_OPAQUE(savedRootMode);
        *savedRootMode = FTBL.GetMotionTrackedRootMode(FTBL.scenFindMotionwork(MAKI_RYO));
    }
    makiSavedBlendFrames = (int)((float (*)(const MotionWork *, unsigned int))FTBL.GetMotionTransitionFramesRemaining)(FTBL.scenFindMotionwork(MAKI_RYO), 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MAKI_RYO), 3);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MAKI_RYO), 7, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MAKI_RYO), 73, 0, 4);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(MAKI_RYO), 73, 0, 3);
}
#endif
#else
void MakiLockPlayerForSequence() {
    SetPlayerControlEnabled(0);
    RefreshPadControlData(0, 1);
    RequestMemoClose();
    EV_SetCharaControllerFlags(MAKI_RYO, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(MAKI_RYO, 3, NpcCharacterControllerState::Disabled);
    makiSavedCameraContext = static_cast<std::int32_t>(camCtrlUtil(CameraUtilityMode::GetContext, 0));
    EV_EnableCharacterDisplay(MAKI_RYO);
    makiSavedRootMode = static_cast<std::int32_t>(mtwkGetTrackedRootMode(scenFindMotionwork(MAKI_RYO)));
    makiSavedBlendFrames = static_cast<std::int32_t>(mtwkGetTransitionFramesRemaining(scenFindMotionwork(MAKI_RYO), MotionRegion::LowerBody));
    mtwkSetRequestedRootMode(scenFindMotionwork(MAKI_RYO), 3);
    mtwkSetFrameTime(scenFindMotionwork(MAKI_RYO), 7, MotionRegion::LowerBody);
    mtwkSetRegionFlag(scenFindMotionwork(MAKI_RYO), 73, 0, MotionRegion::LeftArm);
    mtwkSetRegionFlag(scenFindMotionwork(MAKI_RYO), 73, 0, MotionRegion::RightArm);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_RESTORE_PLAYER_AFTER_SEQUENCE)
void MakiRestorePlayerAfterSequence(void) {
    do {
        struct {
            int mode, context;
        } parameters = {1, makiSavedCameraContext};
        FTBL.camCtrlUtil(17, (int)&parameters);
    } while (0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MAKI_RYO), makiSavedRootMode);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(MAKI_RYO), makiSavedBlendFrames, 0);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MAKI_RYO), .1f, 4);
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(MAKI_RYO), .1f, 3);
    FTBL.EV_SetCharaControllerFlags(MAKI_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(MAKI_RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.SetPlayerControlEnabled(1);
}
#endif
#else
void MakiRestorePlayerAfterSequence() {
    using enum CameraState;
    const CameraUtilityParameters parameters{.first = 1, .second = static_cast<std::uint32_t>(makiSavedCameraContext)};
    camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    mtwkSetRequestedRootMode(scenFindMotionwork(MAKI_RYO), makiSavedRootMode);
    mtwkSetFrameTime(scenFindMotionwork(MAKI_RYO), makiSavedBlendFrames, MotionRegion::LowerBody);
    mtwkSetSpeed(scenFindMotionwork(MAKI_RYO), .1f, MotionRegion::RightArm);
    mtwkSetSpeed(scenFindMotionwork(MAKI_RYO), .1f, MotionRegion::LeftArm);
    EV_SetCharaControllerFlags(MAKI_RYO, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(MAKI_RYO, 3, NpcCharacterControllerState::Enabled);
    SetPlayerControlEnabled(1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition makiScriptDefinition{.areaId = MAKI_AREA, .field04 = 0, .init = InitializeMakiEvent, .main = RunMakiEvent};
} // namespace shenmue::s2::areas

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_MAKI_ENTRY)
void MakiEntry(int *result) {
    RunMakiEvent(result);
}
#endif
