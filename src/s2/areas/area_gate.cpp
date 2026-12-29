#include "s2/areas/area_gate.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/area_loop_dc.h"
#include "s2/areas/common/et_abort.h"
#else
#include "s2/areas/area_gate_data.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/map_control.hpp"
#include "s2/matrix_stack.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"
#include "common/math.hpp"
#include <array>
#include <cstring>

namespace shenmue::s2 {
namespace gate_event {
#endif

#if defined(SHENMUE_EVENT_OVERLAY)

static shen_name primary = GATE_INVALID, secondary = GATE_INVALID;
static shen_name allCharacters[] = {GATE_REN, GATE_KT1, GATE_KU6, GATE_KK6, GATE_KK3, GATE_KT3, GATE_KK1, GATE_INVALID};
static shen_name guards1[] = {GATE_KT1, GATE_KU6, GATE_INVALID}, guards2[] = {GATE_KK6, GATE_KK3, GATE_INVALID}, guards3[] = {GATE_KT3, GATE_KK1, GATE_INVALID};
static shen_name entrance1[] = {GATE_REN, GATE_KT1, GATE_KU6, GATE_INVALID}, entrance2[] = {GATE_REN, GATE_KK6, GATE_KK3, GATE_INVALID},
                 entrance3[] = {GATE_REN, GATE_KT3, GATE_KK1, GATE_INVALID};
static shen_name renOnly[] = {GATE_REN, GATE_INVALID};
static shen_name *guardSequences[3][2] = {{guards3, guards1}, {guards1, guards2}, {guards3, guards2}};
static Vector3i savedRotation = {0, 0, 0};
static shen_name authorSequences[3][3] = {{GATE_AUT2, GATE_AUT3, GATE_AUT1}, {GATE_AUT3, GATE_AUT4, GATE_AUT1}, {GATE_AUT2, GATE_AUT4, GATE_AUT1}};
static float placement[16];
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static short savedWeather;
#endif
Vector3 savedPosition;
void Cleanup(GateEventWork *work);
void SetOffsets(float *out, float x, float y, float z);
void ReleaseCharacters(const shen_name *names);
void Setup(GateEventWork *work);
unsigned char GateIndex(GateEventWork *work);
void Visibility(shen_name author);
void Placement(shen_name author, const Vector3 *position, int yaw);
#else
constexpr shen_name ryo{SHEN_NAME(RYO_)}, ren{SHEN_NAME(REN_)}, keep{SHEN_NAME(KEEP)}, keep2{SHEN_NAME(KEP2)};
constexpr shen_name invalid{0xffffffffU};
constexpr std::array<shen_name, 4> entrance1{ren, SHEN_NAME(KT1_), SHEN_NAME(KU6_), invalid};
constexpr std::array<shen_name, 4> entrance2{ren, SHEN_NAME(KK6_), SHEN_NAME(KK3_), invalid};
constexpr std::array<shen_name, 4> entrance3{ren, SHEN_NAME(KT3_), SHEN_NAME(KK1_), invalid};
constexpr std::array<shen_name, 8> allCharacters{
    ren, SHEN_NAME(KT1_), SHEN_NAME(KU6_), SHEN_NAME(KK6_), SHEN_NAME(KK3_), SHEN_NAME(KT3_), SHEN_NAME(KK1_), invalid};
constexpr std::array<shen_name, 2> renOnly{ren, invalid};
constexpr std::array<shen_name, 3> guards1{SHEN_NAME(KT1_), SHEN_NAME(KU6_), invalid};
constexpr std::array<shen_name, 3> guards2{SHEN_NAME(KK6_), SHEN_NAME(KK3_), invalid};
constexpr std::array<shen_name, 3> guards3{SHEN_NAME(KT3_), SHEN_NAME(KK1_), invalid};
shen_name primary = invalid, secondary = invalid;
Matrix4x4 placement{};
Vector3 savedPosition{};
Vector3i savedRotation{};
std::int16_t savedWeather{};
const shen_name *EntryCharacters(std::uint32_t entry) {
    switch (entry) {
    case 483:
        return entrance1.data();
    case 484:
        return entrance2.data();
    case 485:
        return entrance3.data();
    default:
        return nullptr;
    }
}

void ReleaseCharacters(const shen_name *names);
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) GATE_main_func(int argument) {
    HLibTask *task;
    GateEventWork *work;
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetRenderClockAndCompassTo(1);
    FTBL.SetLoadingBusy();
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GATE_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GATE_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GATE_RYO), 1, areaLoopHandPoses[11], 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GATE_RYO), 0, areaLoopHandPoses[11], 0);
#endif
    task = FTBL.HLib_EnqueueTaskWithParameter(GateEventCallback, 4, 11, sizeof(GateEventWork), GATE_NAME('g', 'a', 't', 'e'));
    work = (GateEventWork *)FTBL.HLib_GetTaskParameter(task);
    memset(work, 0, sizeof(GateEventWork));
    work->task = task;
    work->state = 1;
    work->entry = argument;
    FTBL.CreateEventCharacter(3, 0, GATE_KEEP);
    FTBL.CreateEventCharacter(3, 0, GATE_KEEP2);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "GATE", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0253");
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_LoadCutsceneFromCurrentScene("0253E000");
    FTBL.EventSystemNullsub();
    switch (work->entry) {
    case 483:
        Queue_EVT_UTL_LoadNPCChara_3(entrance1, work->task);
        break;
    case 484:
        Queue_EVT_UTL_LoadNPCChara_3(entrance2, work->task);
        break;
    case 485:
        Queue_EVT_UTL_LoadNPCChara_3(entrance3, work->task);
        break;
    }
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GATE_RYO), 0xf003, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup(GateEventWork *work)
#else
void Cleanup(GateEventWork &work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    char reserved[12];
    FTBL.EV_FreeAuthorPak(0, "0253");
    FTBL.SetScenarioCharacterKillMode(GATE_KEEP, 1);
    FTBL.SetScenarioCharacterKillMode(GATE_KEEP2, 1);
    EVT_UTL_FreeNPCChara(allCharacters);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_LoadAudio(FTBL.shenGetCurrentSbt(), FTBL.GetSelectedSoundSceneIndex());
    FTBL.EV_authSceneCtrl(-10);
    FTBL.camCtrlUtil(15, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "GATE", 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.scenFreeEvent("GATE.EV3");
#else
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.FinishLoading();
#endif
    FTBL.HLib_DestroyTask(work->task);
#else
    using enum CameraState;
    EV_FreeAuthorPak(0, "0253");
    ctrlSetKillAndIncrementCounter(ctrlGetCharaByName(keep), 1);
    ctrlSetKillAndIncrementCounter(ctrlGetCharaByName(keep2), 1);
    ReleaseCharacters(allCharacters.data());
    EV_NPC_NewLoadSw(1);
    sbtLoadProgram();
    EV_LoadAudio(shenGetCurrentSbt(), GetSelectedSoundSceneIndex());
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    camCtrlUtil(CameraUtilityMode::ResetPlayerDistance, 0);
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("GATE"), 0);
    shenSetClockAndCompassRenderTo(0);
    FinishLoading();
    HLib::DestroyTask(work.task);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void SetOffsets(float *out, float x, float y, float z) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
#endif

void ReleaseCharacters(const shen_name *names) {
#if defined(SHENMUE_EVENT_OVERLAY)
    while (*names != GATE_INVALID) {
        if (FTBL.DoesScenarioCharacterExist(*names))
            FTBL.npcLockUnlock(*names);
        names++;
    }
#else
    for (; names->name != invalid.name; ++names)
        if (ctrlGetScenarioChara(*names)) {
            EV_npcLockUnlock(*names);
            EV_npcFree(*names);
        }
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
void Position(shen_name character, shen_name base, const Vector3 &position) {
    EventSetPosition request{0, character, base, position, 0};
    EVT_AT_SetPosRot(&request);
}

void Angle(shen_name character, shen_name base, float degrees) {
    EventSetAngle request{0, character, base, degrees, 0};
    EVT_AT_SetAngY_Callback(&request);
}

void Camera(int id) {
    EventSetCamera request{0, id, keep, keep, 0, {}, 0, 0};
    EVT_AT_SetCam_Callback(&request);
}

void GravityOff(shen_name character) {
    EV_SetCharaControllerFlags(character, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, 3, NpcCharacterControllerState::Disabled);
}

void Author(std::uint32_t id) {
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(id));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Setup(GateEventWork *work)
#else
void Setup(GateEventWork &work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    float x, y, z;
    switch (work->entry) {
    case 483:
        FTBL.DebugLogToFileRemoved("GATE KEEPER 1\n");
        primary = GATE_KT1;
        secondary = GATE_KU6;
        x = .1f;
        y = -.05f;
        z = 0.0f;
        SetOffsets(work->offsets, x, y, z);
        SetOffsets(work->offsets + 3, x, y, z);
        EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 191.5f, 100.0f, 163.0f, 0);
        EVT_AT_SetAngY(GATE_KEEP, GATE_INVALID, 0.0f, 0);
        work->voices[0] = "0253A001";
        work->durations[0] = 40;
        work->cameras[0] = 0;
        work->voices[1] = "0253B001";
        work->durations[1] = 100;
        if (FTBL.EV_GetShenmueFlag(0x120))
            work->cameras[1] = 1030;
        else
            work->cameras[1] = 1010;
        work->voices[2] = 0;
        work->durations[2] = 0;
        work->cameras[2] = 0;
        break;
    case 484:
        FTBL.DebugLogToFileRemoved("GATE KEEPER 2\n");
        primary = GATE_KK6;
        secondary = GATE_KK3;
        x = .1f;
        y = -.05f;
        z = 0.0f;
        SetOffsets(work->offsets, x, y, z);
        SetOffsets(work->offsets + 3, x, y, z);
        EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 244.2f, 100.0f, 187.9f, 0);
        EVT_AT_SetAngY(GATE_KEEP, GATE_INVALID, 0.0f, 0);
        work->voices[0] = "0253A002";
        work->durations[0] = 40;
        work->cameras[0] = 0;
        work->voices[1] = "0253C001";
        work->durations[1] = 100;
        if (FTBL.EV_GetShenmueFlag(0x120))
            work->cameras[1] = 1030;
        else
            work->cameras[1] = 1010;
        work->voices[2] = 0;
        work->durations[2] = 0;
        work->cameras[2] = 0;
        break;
    case 485:
        FTBL.DebugLogToFileRemoved("GATE KEEPER 3\n");
        primary = GATE_KT3;
        secondary = GATE_KK1;
        x = .1f;
        y = -.05f;
        z = 0.0f;
        SetOffsets(work->offsets, x, y, z);
        SetOffsets(work->offsets + 3, x, y, z);
        EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 241.8f, 100.0f, 115.3f, 0);
        EVT_AT_SetAngY(GATE_KEEP, GATE_INVALID, 180.0f, 0);
        work->voices[0] = "0253A003";
        work->durations[0] = 40;
        work->cameras[0] = 0;
        work->voices[1] = "0253D001";
        work->durations[1] = 100;
        if (FTBL.EV_GetShenmueFlag(0x120))
            work->cameras[1] = 1030;
        else
            work->cameras[1] = 1010;
        work->voices[2] = 0;
        work->durations[2] = 0;
        work->cameras[2] = 0;
        break;
    default:
        FTBL.DebugLogToFileRemoved("ERROR ERROR %d", work->entry);
        break;
    }
#else
    Vector3 position{};
    float degrees = 0;
    const char *reply = nullptr;
    switch (work.entry) {
    case 483:
        primary = SHEN_NAME(KT1_);
        secondary = SHEN_NAME(KU6_);
        position = {191.5f, 100, 163};
        work.voices[0] = "0253A001";
        reply = "0253B001"; // @text EN: "You don't belong here!\nGet lost!" | JA: "ここはおまえの来る所じゃねぇ…\n消えな！"
        break;
    case 484:
        primary = SHEN_NAME(KK6_);
        secondary = SHEN_NAME(KK3_);
        position = {244.2f, 100, 187.8999939f};
        work.voices[0] = "0253A002";
        reply = "0253C001"; // @text EN: "I'm not letting any outsiders in here!\nGo home!" | JA: "よそ者を通すわけにはいかねぇ！\n…帰れ！"
        break;
    case 485:
        primary = SHEN_NAME(KT3_);
        secondary = SHEN_NAME(KK1_);
        position = {241.8f, 100, 115.3f};
        degrees = 180;
        work.voices[0] = "0253A003";
        reply = "0253D001"; // @text EN: "Can't allow anyone through.\nJust get outta here!" | JA: "誰も通すわけにはいかん。\nとっとと失せろ！"
        break;
    default:
        return;
    }
    work.offsets[0] = work.offsets[3] = .1f;
    work.offsets[1] = work.offsets[4] = -.050000001f;
    work.offsets[2] = work.offsets[5] = 0;
    Position(keep, invalid, position);
    Angle(keep, invalid, degrees);
    work.voices[1] = reply;
    work.voices[2] = nullptr;
    work.durations[0] = 40;
    work.durations[1] = 100;
    work.durations[2] = 0;
    work.cameras[0] = 0;
    work.cameras[1] = EV_GetShenmueFlag(0x120) ? 1030 : 1010;
    work.cameras[2] = 0;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void GateEventCallback(void *data) {
    GateEventWork *work = (GateEventWork *)data;
    int delay = 0;
    int i = 0;
    int reserved[3] = {0, 0, 0};
    Vector3i rotation;
    Vector3 position;
    Vector3i angles;
    switch (work->state) {
    case 0:
    default:
        FTBL.DebugLogToFileRemoved(".");
        break;
    case 1:
        FTBL.DebugLogToFileRemoved("START KEEPER\n");
        Setup(work);
        FTBL.EV_SetCharaControllerFlags(primary, 2, 0);
        FTBL.EV_SetCharaControllerFlags(primary, 3, 0);
        FTBL.EV_SetCharaControllerFlags(secondary, 2, 0);
        FTBL.EV_SetCharaControllerFlags(secondary, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.AT_SetLocalBaseChara(GATE_RYO, GATE_KEEP);
        FTBL.AT_SetLocalBaseChara(primary, GATE_KEEP);
        FTBL.AT_SetLocalBaseChara(secondary, GATE_KEEP);
        EVT_AT_SetPos(GATE_KEEP2, GATE_KEEP, 0.0f, 0.0f, 1.8f, 0);
        EVT_AT_SetAngY(GATE_KEEP2, GATE_KEEP, 0.0f, 0);
        EVT_AT_SetPos(GATE_RYO, GATE_KEEP, 0.0f, 0.0f, 3.0f, 0);
        EVT_AT_SetAngY(GATE_RYO, GATE_KEEP, 0.0f, 0);
        EVT_AT_CharaDisp(GATE_RYO, 0, 0);
        EVT_AT_SetCam(1000, GATE_KEEP, GATE_KEEP, 0, 0, 0);
        FTBL.GetCharaPosition(GATE_KEEP2, GATE_INVALID, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(GATE_KEEP2, &angles, 0x40000000);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(GATE_RYO), &position, angles.y, 0, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GATE_RYO), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(GATE_RYO), 13, 0);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work->state = 4;
        break;
    case 4:
        FTBL.DebugLogToFileRemoved("KATANA FURIT\n");
        EVT_AT_SetPos(primary, GATE_KEEP, -.9131550193f, 0.0f, .6000000238f, 0);
        EVT_AT_SetPos(secondary, GATE_KEEP, .9131550193f, 0.0f, .5788000226f, 0);
        EVT_AT_SetMot(primary, 9608, 80.0f, 1.0f, 0, 0);
        EVT_AT_SetMot(secondary, 9605, 80.0f, 1.0f, 0, 0);
        EVT_AT_SetAng(primary, primary, 0, 90.0f, 0, 0);
        EVT_AT_SetAng(secondary, secondary, 0, 90.0f, 0, 0);
        delay += 30;
        EVT_AT_SetPoint(primary, GATE_RYO, 5, 1, 0, 0, 0, 0x20000000U);
        EVT_AT_SetPoint(secondary, GATE_RYO, 5, 1, 0, 0, 0, 0x20000000U);
        work->state = 6;
        break;
    case 6: {
        FTBL.DebugLogToFileRemoved("NPC MESSAGE\n");
        while (work->durations[i]) {
            if (work->voices[i])
                EVT_AT_SetVoice(work->voices[i], delay);
            if (work->cameras[i]) {
                switch (work->entry) {
                case 483:
                    EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 191.5f, 100.0f, 162.0f, delay);
                    break;
                case 484:
                    EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 244.2f, 100.0f, 186.9f, delay);
                    break;
                case 485:
                    EVT_AT_SetPos(GATE_KEEP, GATE_INVALID, 241.8f, 100.0f, 116.5f, delay);
                    break;
                }
                EVT_AT_SetCam(work->cameras[i], GATE_KEEP, GATE_KEEP, 0, 0, delay);
            }
            delay += work->durations[i];
            i++;
        }
        if (FTBL.EV_GetShenmueFlag(0x120)) {
            work->state = 13;
            FTBL.EV_stepSetFlags(0x120, 0);
        } else
            work->state = 7;
        break;
    }
    case 7:
        FTBL.DebugLogToFileRemoved("AKIRAME RYO\n");
        EVT_AT_SetCam(1020, GATE_KEEP, GATE_KEEP, 0, 0, 0);
        EVT_AT_SetMot(GATE_RYO, 9603, 0.0f, 1.0f, 0x40000000U, 0);
        if (FTBL.EV_GetShenmueFlag(499)) {
            EVT_AT_SetVoice("0253A005", delay + 30);
            FTBL.EV_stepSetFlags(499, 0);
        }
        if (FTBL.EV_GetShenmueFlag(498)) {
            EVT_AT_SetVoice("0253A004", delay + 30);
            FTBL.EV_stepSetFlags(498, 0);
        }
        EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 120);
        delay += 150;
        work->state = 9;
        break;
    case 13:
        FTBL.DebugLogToFileRemoved("GATE REN AUTH\n");
        FTBL.AT_SetLocalBaseChara(GATE_RYO, GATE_INVALID);
        FTBL.AT_SetLocalBaseChara(primary, GATE_INVALID);
        FTBL.AT_SetLocalBaseChara(secondary, GATE_INVALID);
        FTBL.GetCharaPosition(GATE_RYO, GATE_INVALID, &savedPosition, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(GATE_RYO, &savedRotation, 0x40000000);
        Visibility(GATE_AUT0);
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_authSceneCtrl(-11);
        FTBL.EV_authSceneCtrl(GATE_AUT0);
        Placement(GATE_AUT0, &savedPosition, savedRotation.y);
        delay = 0;
        work->state = 14;
        break;
    case 14:
        if (FTBL.EV_authSceneCtrl(-1))
            break;
        switch (work->entry) {
        case 483:
            EVT_UTL_FreeNPCChara(entrance1);
            break;
        case 484:
            EVT_UTL_FreeNPCChara(entrance2);
            break;
        case 485:
            EVT_UTL_FreeNPCChara(entrance3);
            break;
        }
        Queue_EVT_UTL_LoadNPCChara_3(guardSequences[GateIndex(work)][0], work->task);
        work->state = 15;
        break;
    case 15:
        FTBL.DebugLogToFileRemoved("GATE REN AUTH 1\n");
        FTBL.HLib_EnqueueTaskWithoutParameter(GateAuthorWhiteCallback, 4, 11, GATE_NAME('w', 'h', 'i', 't'));
        Visibility(authorSequences[GateIndex(work)][0]);
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_authSceneCtrl(-11);
        FTBL.EV_authSceneCtrl(authorSequences[GateIndex(work)][0]);
        FTBL.SetIsSkySetup(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        savedWeather = (short)FTBL.GetCurrentWeather();
        if (savedWeather == 2)
            FTBL.UpdateWeatherForMinute(1, 0, 0, 0.0f);
#endif
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        if (g_currentMap != GATE_NAME('Q', '3', '0', '0'))
            FTBL.SetObjectFlagByIndex(5, 0);
        Placement(authorSequences[GateIndex(work)][0], 0, 0);
        delay = 0;
        work->state = 16;
        break;
    case 16:
        if (FTBL.EV_authSceneCtrl(-1))
            break;
        EVT_UTL_FreeNPCChara(guardSequences[GateIndex(work)][0]);
        Queue_EVT_UTL_LoadNPCChara_3(guardSequences[GateIndex(work)][1], work->task);
        work->state = 17;
        break;
    case 17:
        FTBL.DebugLogToFileRemoved("GATE REN AUTH 2\n");
        FTBL.HLib_EnqueueTaskWithoutParameter(GateAuthorWhiteCallback, 4, 11, GATE_NAME('w', 'h', 'i', 't'));
        Visibility(authorSequences[GateIndex(work)][1]);
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_authSceneCtrl(-11);
        FTBL.EV_authSceneCtrl(authorSequences[GateIndex(work)][1]);
        FTBL.SetIsSkySetup(0);
        FTBL.SetObjectFlagByIndex(0, 0);
        FTBL.SetObjectFlagByIndex(1, 0);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        if (g_currentMap != GATE_NAME('Q', '3', '0', '0'))
            FTBL.SetObjectFlagByIndex(5, 0);
        Placement(authorSequences[GateIndex(work)][1], 0, 0);
        delay = 0;
        work->state = 18;
        break;
    case 18:
        if (FTBL.EV_authSceneCtrl(-1))
            break;
        EVT_UTL_FreeNPCChara(guardSequences[GateIndex(work)][1]);
        Queue_EVT_UTL_LoadNPCChara_3(renOnly, work->task);
        work->state = 19;
        break;
    case 19:
        FTBL.DebugLogToFileRemoved("GATE REN AUTH 4\n");
        Visibility(GATE_AUT1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (savedWeather == 2) {
            FTBL.GetWeatherRainPressure();
            FTBL.FreeWAIR();
            FTBL.UpdateWeather();
        }
#endif
        FTBL.SetIsSkySetup(1);
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_authSceneCtrl(-11);
        FTBL.EV_authSceneCtrl(GATE_AUT1);
        Placement(GATE_AUT1, &savedPosition, savedRotation.y);
        delay = 0;
        work->state = 21;
        break;
    case 21:
        if (FTBL.EV_authSceneCtrl(-1))
            break;
        FTBL.DebugLogToFileRemoved("GATE REN AUTH END\n");
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.GetScenarioCharacterEulerAngles(GATE_RYO, &rotation, 0x42000000);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GATE_RYO), 0xf003, 0);
        FTBL.EV_AT_SetAngY_0(GATE_RYO, 0x78000000, &rotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(GATE_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GATE_RYO), 71, 0, 0);
        work->state = 0;
        Cleanup(work);
        break;
    case 9:
        FTBL.AT_SetLocalBaseChara(GATE_RYO, GATE_INVALID);
        FTBL.AT_SetLocalBaseChara(primary, GATE_INVALID);
        FTBL.AT_SetLocalBaseChara(secondary, GATE_INVALID);
        FTBL.DebugLogToFileRemoved("END KEEPER\n");
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.GetScenarioCharacterEulerAngles(GATE_RYO, &rotation, 0x40000000);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GATE_RYO), 0xf003, 0);
        FTBL.EV_AT_SetAngY_0(GATE_RYO, 0x78000000, &rotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(GATE_RYO), 17, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(GATE_RYO), 71, 0, 0);
        work->state = 0;
        Cleanup(work);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}

unsigned char GateIndex(GateEventWork *work) {
    unsigned char result;
    if (primary == GATE_KT1)
        result = 2;
    else
        result = primary != GATE_KK6;
    return result;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Visibility(shen_name author)
#else
void Visibility(std::uint32_t author)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    FTBL.EV_DisableCharacterDisplay(GATE_RYO);
    switch (author) {
    case GATE_AUT0:
        FTBL.EV_EnableCharacterDisplay(primary);
        FTBL.EV_EnableCharacterDisplay(secondary);
        FTBL.EV_EnableCharacterDisplay(GATE_RYO);
        FTBL.EV_EnableCharacterDisplay(GATE_REN);
        break;
    case GATE_AUT1:
        FTBL.EV_EnableCharacterDisplay(GATE_RYO);
        FTBL.EV_EnableCharacterDisplay(GATE_REN);
        break;
    case GATE_AUT2:
        FTBL.EV_DisableCharacterDisplay(GATE_RYO);
        FTBL.EV_EnableCharacterDisplay(GATE_KT3);
        FTBL.EV_EnableCharacterDisplay(GATE_KK1);
        break;
    case GATE_AUT3:
        FTBL.EV_DisableCharacterDisplay(GATE_RYO);
        FTBL.EV_EnableCharacterDisplay(GATE_KT1);
        FTBL.EV_EnableCharacterDisplay(GATE_KU6);
        break;
    case GATE_AUT4:
        FTBL.EV_DisableCharacterDisplay(GATE_RYO);
        FTBL.EV_EnableCharacterDisplay(GATE_KK6);
        FTBL.EV_EnableCharacterDisplay(GATE_KK3);
        break;
    }
#else
    DisableScenarioCharacterDisplay(ryo);
    switch (author) {
    case SHEN_NAME(AUT0):
        EnableScenarioCharacterDisplay(primary);
        EnableScenarioCharacterDisplay(secondary);
        [[fallthrough]];
    case SHEN_NAME(AUT1):
        EnableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(ren);
        break;
    case SHEN_NAME(AUT2):
        DisableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(SHEN_NAME(KT3_));
        EnableScenarioCharacterDisplay(SHEN_NAME(KK1_));
        break;
    case SHEN_NAME(AUT3):
        DisableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(SHEN_NAME(KT1_));
        EnableScenarioCharacterDisplay(SHEN_NAME(KU6_));
        break;
    case SHEN_NAME(AUT4):
        DisableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(SHEN_NAME(KK6_));
        EnableScenarioCharacterDisplay(SHEN_NAME(KK3_));
        break;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Placement(shen_name author,const Vector3 *position,int yaw)
#else
void Placement(std::uint32_t author, const Vector3 *position, std::uint16_t yaw)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 local;
    FTBL.matrix_stack_Matrix4x4_Push(0);
    FTBL.matrix_stack_UnitCurrentMatrix();
    switch (author) {
    case GATE_AUT3:
        local.x = 191.5f;
        local.y = 100.0f;
        local.z = 162.0f;
        FTBL.matrix_stack_TranslateVector(&local);
        FTBL.Matrix4x4_RotateAroundY_Wrapper(0xc000);
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 3.2f;
        FTBL.matrix_stack_TranslateVector(&local);
        break;
    case GATE_AUT4:
        local.x = 244.2f;
        local.y = 100.0f;
        local.z = 186.9f;
        FTBL.matrix_stack_TranslateVector(&local);
        FTBL.Matrix4x4_RotateAroundY_Wrapper(0xc000);
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 3.2f;
        FTBL.matrix_stack_TranslateVector(&local);
        break;
    case GATE_AUT2:
        local.x = 241.8f;
        local.y = 100.0f;
        local.z = 116.5f;
        FTBL.matrix_stack_TranslateVector(&local);
        FTBL.Matrix4x4_RotateAroundY_Wrapper(0x4000);
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = 3.2f;
        FTBL.matrix_stack_TranslateVector(&local);
        break;
    default:
        FTBL.matrix_stack_TranslateVector(position);
        FTBL.Matrix4x4_RotateAroundY_Wrapper(yaw);
        break;
    }
    FTBL.Matrix4x4_GetTransformMatrix(placement);
    FTBL.Author_SetPlacementMatrix(placement);
    FTBL.PopCurrentMatrix(0);
#else
    Matrix4x4_PushActiveTransform();
    switch (author) {
    case SHEN_NAME(AUT2):
        Matrix4x4::preTranslate(241.8f, 100, 116.5f);
        ApplyShearToPrePassMatrix(shenmue::sin_fixed16(0x4000), shenmue::sin_fixed16(0));
        break;
    case SHEN_NAME(AUT3):
        Matrix4x4::preTranslate(191.5f, 100, 162);
        ApplyShearToPrePassMatrix(shenmue::sin_fixed16(-16384), shenmue::sin_fixed16(0));
        break;
    case SHEN_NAME(AUT4):
        Matrix4x4::preTranslate(244.2f, 100, 186.89999f);
        ApplyShearToPrePassMatrix(shenmue::sin_fixed16(-16384), shenmue::sin_fixed16(0));
        break;
    default:
        Matrix4x4::preTranslate(position->x, position->y, position->z);
        Matrix4x4::RotateAroundY_Wrapper(yaw);
        break;
    }
    if (author == SHEN_NAME(AUT2) || author == SHEN_NAME(AUT3) || author == SHEN_NAME(AUT4))
        Matrix4x4::preTranslate(0, 0, 3.2f);
    placement = workTransformMatrix;
    Author_SetPlacementMatrix(&placement);
    Matrix4x4::Pop();
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
void HideWorld() {
    SetIsSkySetup(0);
    for (int i = 0; i < 5; ++i)
        EV_SetObjectFlagByIndex(i, 0);
    if (g_currentMap.name != SHEN_NAME(Q300))
        EV_SetObjectFlagByIndex(5, 0);
}

void Detach() {
    AT_SetLocalBaseChara(ryo, invalid);
    AT_SetLocalBaseChara(primary, invalid);
    AT_SetLocalBaseChara(secondary, invalid);
}

void Restore(GateEventWork &work, std::uint32_t rotationFlags) {
    Vector3i rotation{};
    GetScenarioCharacterEulerAngles(ryo, &rotation, rotationFlags);
    auto *motion = scenFindMotionwork(ryo);
    mtwkRequestMotion(motion, 0xf003, MotionRegion::LowerBody);
    EV_AT_SetAngY(ryo, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    mtwkSetExtraFlag(motion, 17, 0);
    mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
    work.state = 0;
    Cleanup(work);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const shen_name *FirstGuards() {
    return primary.name == SHEN_NAME(KT1_) || primary.name == SHEN_NAME(KK6_) ? guards3.data() : guards1.data();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const shen_name *SecondGuards() {
    return primary.name == SHEN_NAME(KK6_) ? guards1.data() : guards2.data();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace gate_event
void GATE_init_func() {
    using namespace gate_event;
    primary = secondary = invalid;
    placement = {};
    savedPosition = {};
    savedRotation = {};
    savedWeather = 0;
}
void GATE_main_func(std::uintptr_t entry) {
    using namespace gate_event;
    SetPlayerControlEnabled(0);
    shenSetClockAndCompassRenderTo(1);
    nullsub();
    SetHighModelXYZ(ctrlGetCharaByName(ryo), 1, 1, 0);
    SetHighModelXYZ(ctrlGetCharaByName(ryo), 1, 0, 0);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(ryo), 1, reinterpret_cast<std::byte *>(handPose.data()), 0);
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(ryo), 0, reinterpret_cast<std::byte *>(handPose.data()), 0);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(GateEventCallback, 4, 0x0b, sizeof(GateEventWork), GATE_EVENT_TASK);
    GateEventWork *work = static_cast<GateEventWork *>(HLib::GetTaskParameter(task));
    std::memset(work, 0, sizeof(*work));
    work->task = task;
    work->state = 1;
    work->entry = static_cast<std::uint32_t>(entry);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, keep);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, keep2);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("GATE"), 0);
    EV_FreeAuthorPak(1, "0253");
    EV_SetNewSceneIndex();
    EV_LoadCutsceneFromCurrentScene("0253E000");
    nullsub();
    if (const shen_name *names = EntryCharacters(work->entry))
        Queue_EVT_UTL_LoadNPCChara_3(names, task);
    mtwkRequestMotion(scenFindMotionwork(ryo), 0xf003, MotionRegion::LowerBody);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void GateAuthorWhiteCallback(void *data)
#else
void GateAuthorWhiteCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_authSceneCtrl(-6) > 27) {
        FTBL.EV_authSceneCtrl(-2);
        FTBL.SetScreenFilmFade(15, 0, 255, 255, 255, 255, 255, 255, 255);
        FTBL.HLib_SetCurrentTaskTo(GateAuthorWhiteCompleteCallback);
        FTBL.HLib_SetupTaskDelay(15);
    }
#else
    if (EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame) < 28)
        return;
    EV_authSceneCtrl(AuthSceneCtrl::SetAuthorStopped);
    SetScreenFilmFade(15, 0, 255, 255, 255, 255, 255, 255, 255);
    HLib::SetCurrentTaskTo(GateAuthorWhiteCompleteCallback);
    HLib::SetupTaskDelay(15);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void GateAuthorWhiteCompleteCallback(void *data)
#else
void GateAuthorWhiteCompleteCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_authSceneCtrl(-3);
    FTBL.HLib_DestroyCurrentTask();
#else
    EV_authSceneCtrl(AuthSceneCtrl::ResetAuthorStopped);
    HLib::DestroyCurrentTask();
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
void GateEventCallback(void *parameter) {
    using namespace gate_event;
    auto &work = *static_cast<GateEventWork *>(parameter);
    switch (work.state) {
    case 1: {
        Setup(work);
        GravityOff(primary);
        GravityOff(secondary);
        AT_SetLocalBaseChara(ryo, keep);
        AT_SetLocalBaseChara(primary, keep);
        AT_SetLocalBaseChara(secondary, keep);
        Position(keep2, keep, {0, 0, 1.8f});
        Angle(keep2, keep, 0);
        Position(ryo, keep, {0, 0, 3});
        Angle(ryo, keep, 0);
        EnableScenarioCharacterDisplay(ryo);
        Camera(1000);
        camCtrlDisableFilmBars();
        Vector3 position{};
        Vector3i rotation{};
        EV_GetCharaPosition(keep2, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(keep2, &rotation, EventTransformFlags::World);
        auto *motion = scenFindMotionwork(ryo);
        mtwkCopyTransition(motion, &position, static_cast<std::uint16_t>(rotation.y), 0, 0);
        mtwkSetRegionFlag(motion, 71, 0, MotionRegion::LowerBody);
        mtwkSetExtraFlag(motion, 13, 0);
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        work.state = 4;
        return;
    }
    case 4:
        Position(primary, keep, {-.9131550193f, 0, .6000000238f});
        Position(secondary, keep, {.9131550193f, 0, .5788000226f});
        EVT_AT_SetMot(primary, 9608, 80, 1, 0, 0);
        EVT_AT_SetMot(secondary, 9605, 80, 1, 0, 0);
        EVT_AT_SetAng_Enqueue(primary, primary, 0, 90, 0, 0);
        EVT_AT_SetAng_Enqueue(secondary, secondary, 0, 90, 0, 0);
        EVT_AT_SetPoint(primary, ryo, 5, 1, 0, 0, 0, 0x20000000U);
        EVT_AT_SetPoint(secondary, ryo, 5, 1, 0, 0, 0, 0x20000000U);
        work.state = 6;
        HLib::SetupTaskDelay(30);
        return;
    case 6: {
        int delay = 0;
        for (int i = 0; work.durations[i]; ++i) {
            if (work.voices[i] && work.voices[i][0])
                EVT_AT_SetVoice(work.voices[i], delay);
            if (work.cameras[i]) {
                switch (work.entry) {
                case 483:
                    EVT_AT_SetPos(keep, invalid, {191.5f, 100, 162}, delay);
                    break;
                case 484:
                    EVT_AT_SetPos(keep, invalid, {244.2f, 100, 186.89999f}, delay);
                    break;
                case 485:
                    EVT_AT_SetPos(keep, invalid, {241.8f, 100, 116.5f}, delay);
                    break;
                }
                EVT_AT_SetCam(work.cameras[i], keep, keep, 0, 0, delay);
            }
            delay += work.durations[i];
        }
        if (EV_GetShenmueFlag(0x120)) {
            work.state = 13;
            EV_stepSetFlags(0, 0x120);
        } else
            work.state = 7;
        if (delay)
            HLib::SetupTaskDelay(delay);
        return;
    }
    case 7:
        Camera(1020);
        camCtrlDisableFilmBars();
        EVT_AT_SetMot(ryo, 9603, 0, 1, 0x40000000U, 0);
        if (EV_GetShenmueFlag(0x1f3)) {
            EVT_AT_SetVoice("0253A005", 30); // @text EN: "Not here.\nI'll try a different entrance." | JA: "ここはダメだ…\n他の入口へ行くか。"
            EV_stepSetFlags(0, 0x1f3);
        }
        if (EV_GetShenmueFlag(0x1f2)) {
            EVT_AT_SetVoice("0253A004", 30); // @text EN: "I have to look for a different way in=@" | JA: "他の入口を探すか…"
            EV_stepSetFlags(0, 0x1f2);
        }
        EVT_AT_MenCtrl({1, 30, 0, 0, 0, 0, 255, 0, 0, 0, 120});
        work.state = 9;
        HLib::SetupTaskDelay(150);
        return;
    case 9:
        Detach();
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        Restore(work, 0x40000000U);
        return;
    case 13:
        Detach();
        EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &savedPosition, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(ryo, &savedRotation, EventTransformFlags::World);
        DisableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(primary);
        EnableScenarioCharacterDisplay(secondary);
        EnableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(ren);
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        Author(SHEN_NAME(AUT0));
        Placement(SHEN_NAME(AUT0), &savedPosition, static_cast<std::uint16_t>(savedRotation.y));
        work.state = 14;
        return;
    case 14:
        if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            return;
        if (GetAuthorFlags()) {
            work.state = 22;
            return;
        }
        if (const auto *names = EntryCharacters(work.entry))
            ReleaseCharacters(names);
        Queue_EVT_UTL_LoadNPCChara_3(FirstGuards(), work.task);
        work.state = 15;
        return;
    case 15: {
        HLib::EnqueueTaskWithoutParameter(GateAuthorWhiteCallback, 4, 0x0b, static_cast<std::int32_t>(GATE_WHITE_TASK.name));
        const auto author = primary.name == SHEN_NAME(KT1_) || primary.name == SHEN_NAME(KK6_) ? SHEN_NAME(AUT2) : SHEN_NAME(AUT3);
        Visibility(author);
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        Author(author);
        SetIsSkySetup(0);
        savedWeather = static_cast<std::int16_t>(GetCurrentWeather());
        if (savedWeather == 2)
            EV_UpdateWeatherForMinute(1, 0, 0, 0);
        HideWorld();
        Placement(author, nullptr, 0);
        work.state = 16;
        return;
    }
    case 16:
        if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            return;
        if (GetAuthorFlags()) {
            work.state = 22;
            return;
        }
        ReleaseCharacters(FirstGuards());
        Queue_EVT_UTL_LoadNPCChara_3(SecondGuards(), work.task);
        work.state = 17;
        return;
    case 17: {
        HLib::EnqueueTaskWithoutParameter(GateAuthorWhiteCallback, 4, 0x0b, static_cast<std::int32_t>(GATE_WHITE_TASK.name));
        const auto author = primary.name == SHEN_NAME(KK6_) ? SHEN_NAME(AUT3) : SHEN_NAME(AUT4);
        Visibility(author);
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        Author(author);
        HideWorld();
        Placement(author, nullptr, 0);
        work.state = 18;
        return;
    }
    case 18:
        if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            return;
        ReleaseCharacters(SecondGuards());
        Queue_EVT_UTL_LoadNPCChara_3(renOnly.data(), work.task);
        work.state = 19;
        return;
    case 19:
        DisableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(ryo);
        EnableScenarioCharacterDisplay(ren);
        if (savedWeather == 2) {
            ResetWeatherOverrides();
            EV_FreeWAIR();
            EV_UpdateWeather();
        }
        SetIsSkySetup(1);
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        Author(SHEN_NAME(AUT1));
        Placement(SHEN_NAME(AUT1), &savedPosition, static_cast<std::uint16_t>(savedRotation.y));
        work.state = 21;
        return;
    case 21:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
            work.state = 22;
        return;
    case 22:
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        Restore(work, 0x42000000U);
        return;
    default:
        return;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition areaGATEScriptDefinition{.areaId = SHEN_NAME(GATE), .field04 = 0, .init = GATE_init_func, .main = GATE_main_func};
} // namespace shenmue::s2
#endif
