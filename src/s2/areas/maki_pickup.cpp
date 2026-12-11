#include "s2/areas/area_maki.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/maki_tables.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/motion_work.hpp"
#include "s2/step_event.hpp"
#include "s2/qte_hand_poses.hpp"

namespace shenmue::s2::areas {
namespace {

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
template <class Work> Work &QueueMakiAction(HLib::TaskCallback callback) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(callback, 6, 0x0b, sizeof(Work), EVENT_CHARACTER_TASK);
    RegisterEventTask(task);
    return *static_cast<Work *>(HLib::GetTaskParameter(task));
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiDetachLog(shen_name character, float delay) {
    EventCling &work = QueueMakiAction<EventCling>(EVT_AT_Cling);
    work.cleanup = 1;
    work.target = character;
    work.character = shen_name{};
    work.mode = 1;
    work.delay = delay;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiAttachPickupLog(shen_name character, float x, float z, float delay) {
    EventCling &work = QueueMakiAction<EventCling>(EVT_AT_Cling);
    work.cleanup = 1;
    work.target = character;
    work.character = MAKI_RYO;
    work.bone = 14;
    work.position.x = x;
    work.position.y = 0;
    work.position.z = z;
    work.rotation.x = 45056;
    work.rotation.y = 57344;
    work.rotation.z = 0;
    work.mode = 0;
    work.delay = delay;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiShowPickupLog(shen_name character, float delay) {
    StepObjectDisplayWork &work = QueueMakiAction<StepObjectDisplayWork>(EVT_AT_ObjectDisp_Callback);
    work.cleanup = 1;
    work.character = character;
    work.mode = 0;
    work.delay = delay;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiScheduleLocalBase(shen_name character, std::uint32_t delay) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(MakiSetLocalBaseCallback, 6, 0x0b, sizeof(MakiLocalBaseWork), EVENT_CHARACTER_TASK);
    HLib::SetupTimedTask(task, delay);
    MakiLocalBaseWork &work = *static_cast<MakiLocalBaseWork *>(HLib::GetTaskParameter(task));
    work.cleanup = 1;
    work.character = character;
    work.base = MAKI_CLING;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiSetPickupCamera(std::int32_t camera, shen_name character, const Vector3 &position) {
    EventSetCamera cameraWork{.cleanup = 0, .camera = camera, .eye = character, .target = character, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&cameraWork);
    camCtrlDisableFilmBars();
    EventSetPosition positionWork{.cleanup = 0, .character = MAKI_RYO, .parent = character, .position = position, .delay = 0};
    EVT_AT_SetPosRot(&positionWork);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void MakiQueuePickupFade(float delay) {
    EventFilmControl &work = QueueMakiAction<EventFilmControl>(EVT_AT_MenCtrl_Callback);
    work.cleanup = 1;
    work.frames = 30;
    work.startAlpha = 0;
    work.startRed = 0;
    work.startGreen = 0;
    work.startBlue = 0;
    work.targetAlpha = 255;
    work.targetRed = 0;
    work.targetGreen = 0;
    work.targetBlue = 0;
    work.delay = delay;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_ATTACH_LIGHTER)
void MakiAttachLighter(int delay) {
    Vector3 position = {.128f, .046f, -.024f};
    Vector3i rotation = {61440, 14927, 57344};
    Queue_EVT_AT_Cling(MAKI_LIGHTER, MAKI_RYO, 14, &position, &rotation, delay, 0);
    Queue_EVT_AT_CtrlHandUp_1(MAKI_RYO, 0, (void *)makiLighterHandCommand, 0, 0);
}
#endif
#else
void MakiAttachLighter(std::int32_t delay) {
    const Vector3 position{.x = .12800001f, .y = .046f, .z = -.024f};
    if (delay) {
        EventCling &work = QueueMakiAction<EventCling>(EVT_AT_Cling);
        work.cleanup = 1;
        work.target = MAKI_LIGHTER;
        work.character = MAKI_RYO;
        work.bone = 14;
        work.position = position;
        work.rotation.x = 61440;
        work.rotation.y = 14927;
        work.rotation.z = 57344;
        work.mode = 0;
        work.delay = static_cast<float>(delay);
    } else {
        EventCling work{.cleanup = 0,
            .target = MAKI_LIGHTER,
            .character = MAKI_RYO,
            .bone = 14,
            .position = position,
            .rotation = {.x = 61440, .y = 14927, .z = 57344},
            .mode = 0,
            .delay = 0};
        EVT_AT_Cling(&work);
    }
    ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(MAKI_RYO), 0, reinterpret_cast<std::byte *>(makiLighterHandCommand), 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_PICK_SINGLE_LOG)
int MakiPickSingleLog(shen_name name) {
    EVT_AT_SetCam(1000, name, name, 0, 0, 0);
    EVT_AT_SetPos(MAKI_RYO, name, 0, 0, -.7f, 0);
    EVT_AT_SetMot(MAKI_RYO, 0x4002, 40, 1, 0x44000000, 0);
    return 35;
}
#endif
#else
std::int32_t MakiPickSingleLog(shen_name character) {
    MakiSetPickupCamera(1000, character, {.x = 0, .y = 0, .z = -.7f});
    EVT_AT_SetMot(MAKI_RYO, 0x4002, 40, 1, 0x44000000U, 0);
    return 35;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_PICK_ONE_LOG)
int MakiPickOneLog(shen_name name) {
    Vector3 position = {.1f, 0, 0};
    Vector3i rotation = {45056, 57344, 0};
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 80);
    EVT_AT_SetCam(1001, name, name, 0, 0, 0);
    EVT_AT_SetPos(MAKI_RYO, name, 0, 0, -1.2f, 0);
    if (makiRuntime.heldCount - 1 > 2) {
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 40, 1, 0x44000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 320, 1, 0x40000000, 110);
    } else {
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 40, 1, 0x44000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 320, 1, 0x40000000, 110);
    }
    EVT_AT_SetSound(1426, 80);
    Queue_EVT_AT_Cling(MAKI_LIGHTER, 0, 0, 0, 0, 40, 1);
    MakiAttachLighter(90);
    MakiQueueLocalBase(MAKI_SMALL_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_SMALL_LOG, MAKI_CLING, 110);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, MAKI_RYO, 14, &position, &rotation, 85, 0);
    EVT_AT_CharaDisp(MAKI_SMALL_LOG, 85, 0);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, 0, 0, 0, 0, 110, 1);
    return 110;
}
#endif
#else
std::int32_t MakiPickOneLog(shen_name character) {
    MakiQueuePickupFade(80);
    MakiSetPickupCamera(1001, character, {.x = 0, .y = 0, .z = -1.2f});
    const std::uint32_t motion = makiRuntime.heldCount - 1 <= 2 ? 0x400c : 0x4007;
    EVT_AT_SetMot(MAKI_RYO, motion, 40, 1, 0x44000000U, 0);
    EVT_AT_SetMot(MAKI_RYO, motion, 320, 1, 0x40000000U, 110);
    EVT_AT_SetSound(1426, 80);
    MakiDetachLog(MAKI_LIGHTER, 40);
    MakiAttachLighter(90);
    AT_SetLocalBaseChara(MAKI_SMALL_LOG, EVENT_CHARACTER_INVALID);
    MakiScheduleLocalBase(MAKI_SMALL_LOG, 110);
    MakiAttachPickupLog(MAKI_SMALL_LOG, .1f, 0, 85);
    MakiShowPickupLog(MAKI_SMALL_LOG, 85);
    MakiDetachLog(MAKI_SMALL_LOG, 110);
    return 110;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_PICK_TWO_LOGS)
int MakiPickTwoLogs(shen_name name) {
    Vector3 position = {.07f, 0, -.02f};
    Vector3i rotation = {45056, 57344, 0};
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 150);
    EVT_AT_SetCam(1002, name, name, 0, 0, 0);
    EVT_AT_SetPos(MAKI_RYO, name, 0, 0, -1.2f, 0);
    if (makiRuntime.heldCount - 5 > 2) {
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 40, 1, 0x44000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 320, 1, 0x40000000, 210);
    } else {
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 40, 1, 0x44000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 320, 1, 0x40000000, 210);
    }
    Queue_EVT_AT_Cling(MAKI_LIGHTER, 0, 0, 0, 0, 40, 1);
    MakiAttachLighter(190);
    EVT_AT_SetSound(1426, 80);
    EVT_AT_SetSound(1426, 160);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, MAKI_RYO, 14, &position, &rotation, 85, 0);
    Queue_EVT_AT_Cling(MAKI_MIDDLE_LOG, MAKI_RYO, 14, &position, &rotation, 155, 0);
    EVT_AT_CharaDisp(MAKI_SMALL_LOG, 85, 0);
    EVT_AT_CharaDisp(MAKI_MIDDLE_LOG, 155, 0);
    MakiQueueLocalBase(MAKI_SMALL_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_MIDDLE_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_SMALL_LOG, MAKI_CLING, 125);
    MakiQueueLocalBase(MAKI_MIDDLE_LOG, MAKI_CLING, 195);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, 0, 0, 0, 0, 125, 1);
    Queue_EVT_AT_Cling(MAKI_MIDDLE_LOG, 0, 0, 0, 0, 195, 1);
    return 210;
}
#endif
#else
std::int32_t MakiPickTwoLogs(shen_name character) {
    MakiQueuePickupFade(150);
    MakiSetPickupCamera(1002, character, {.x = 0, .y = 0, .z = -1.2f});
    const std::uint32_t motion = makiRuntime.heldCount - 5 <= 2 ? 0x400c : 0x4007;
    EVT_AT_SetMot(MAKI_RYO, motion, 40, 1, 0x44000000U, 0);
    EVT_AT_SetMot(MAKI_RYO, motion, 320, 1, 0x40000000U, 210);
    MakiDetachLog(MAKI_LIGHTER, 40);
    MakiAttachLighter(190);
    EVT_AT_SetSound(1426, 80);
    EVT_AT_SetSound(1426, 160);
    MakiAttachPickupLog(MAKI_SMALL_LOG, .07f, -.02f, 85);
    MakiAttachPickupLog(MAKI_MIDDLE_LOG, .07f, -.02f, 155);
    MakiShowPickupLog(MAKI_SMALL_LOG, 85);
    MakiShowPickupLog(MAKI_MIDDLE_LOG, 155);
    AT_SetLocalBaseChara(MAKI_SMALL_LOG, EVENT_CHARACTER_INVALID);
    AT_SetLocalBaseChara(MAKI_MIDDLE_LOG, EVENT_CHARACTER_INVALID);
    MakiScheduleLocalBase(MAKI_SMALL_LOG, 125);
    MakiScheduleLocalBase(MAKI_MIDDLE_LOG, 195);
    MakiDetachLog(MAKI_SMALL_LOG, 125);
    MakiDetachLog(MAKI_MIDDLE_LOG, 195);
    return 210;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_PICK_THREE_LOGS)
int MakiPickThreeLogs(shen_name name) {
    Vector3 position = {.07f, 0, -.02f};
    Vector3i rotation = {45056, 57344, 0};
    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, 270);
    EVT_AT_SetCam(1003, name, name, 0, 0, 0);
    EVT_AT_SetPos(MAKI_RYO, name, 0, 0, -1.2f, 0);
    if (makiRuntime.heldCount - 10 > 2) {
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x4007, 320, 1, 0x40000000, 330);
    } else {
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 0, 1, 0x40000000, 0);
        EVT_AT_SetMot(MAKI_RYO, 0x400c, 320, 1, 0x40000000, 330);
    }
    Queue_EVT_AT_Cling(MAKI_LIGHTER, 0, 0, 0, 0, 80, 1);
    MakiAttachLighter(330);
    EVT_AT_SetSound(1426, 130);
    EVT_AT_SetSound(1426, 190);
    EVT_AT_SetSound(1426, 270);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, MAKI_RYO, 14, &position, &rotation, 125, 0);
    Queue_EVT_AT_Cling(MAKI_MIDDLE_LOG, MAKI_RYO, 14, &position, &rotation, 195, 0);
    Queue_EVT_AT_Cling(MAKI_LARGE_LOG, MAKI_RYO, 14, &position, &rotation, 275, 0);
    EVT_AT_CharaDisp(MAKI_SMALL_LOG, 125, 0);
    EVT_AT_CharaDisp(MAKI_MIDDLE_LOG, 195, 0);
    EVT_AT_CharaDisp(MAKI_LARGE_LOG, 275, 0);
    MakiQueueLocalBase(MAKI_SMALL_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_MIDDLE_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_LARGE_LOG, 0xffffffff, 0);
    MakiQueueLocalBase(MAKI_SMALL_LOG, MAKI_CLING, 165);
    MakiQueueLocalBase(MAKI_MIDDLE_LOG, MAKI_CLING, 235);
    MakiQueueLocalBase(MAKI_LARGE_LOG, MAKI_CLING, 300);
    Queue_EVT_AT_Cling(MAKI_SMALL_LOG, 0, 0, 0, 0, 165, 1);
    Queue_EVT_AT_Cling(MAKI_MIDDLE_LOG, 0, 0, 0, 0, 235, 1);
    Queue_EVT_AT_Cling(MAKI_LARGE_LOG, 0, 0, 0, 0, 300, 1);
    return 330;
}
#endif
#else
std::int32_t MakiPickThreeLogs(shen_name character) {
    MakiQueuePickupFade(270);
    MakiSetPickupCamera(1003, character, {.x = 0, .y = 0, .z = -1.2f});
    const std::uint32_t motion = makiRuntime.heldCount - 10 <= 2 ? 0x400c : 0x4007;
    EVT_AT_SetMot(MAKI_RYO, motion, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(MAKI_RYO, motion, 320, 1, 0x40000000U, 330);
    MakiDetachLog(MAKI_LIGHTER, 80);
    MakiAttachLighter(330);
    EVT_AT_SetSound(1426, 130);
    EVT_AT_SetSound(1426, 190);
    EVT_AT_SetSound(1426, 270);
    MakiAttachPickupLog(MAKI_SMALL_LOG, .07f, -.02f, 125);
    MakiAttachPickupLog(MAKI_MIDDLE_LOG, .07f, -.02f, 195);
    MakiAttachPickupLog(MAKI_LARGE_LOG, .07f, -.02f, 275);
    MakiShowPickupLog(MAKI_SMALL_LOG, 125);
    MakiShowPickupLog(MAKI_MIDDLE_LOG, 195);
    MakiShowPickupLog(MAKI_LARGE_LOG, 275);
    AT_SetLocalBaseChara(MAKI_SMALL_LOG, EVENT_CHARACTER_INVALID);
    AT_SetLocalBaseChara(MAKI_MIDDLE_LOG, EVENT_CHARACTER_INVALID);
    AT_SetLocalBaseChara(MAKI_LARGE_LOG, EVENT_CHARACTER_INVALID);
    MakiScheduleLocalBase(MAKI_SMALL_LOG, 165);
    MakiScheduleLocalBase(MAKI_MIDDLE_LOG, 235);
    MakiScheduleLocalBase(MAKI_LARGE_LOG, 300);
    MakiDetachLog(MAKI_SMALL_LOG, 165);
    MakiDetachLog(MAKI_MIDDLE_LOG, 235);
    MakiDetachLog(MAKI_LARGE_LOG, 300);
    return 330;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_MAKI_REFRESH_HELD_LOGS)
void MakiRefreshHeldLogs(void) {
    Vector3 positions[16] = {
        {0.100000001f, 0.0f, 0.0199999996f},
        {0.0599999987f, 0.0f, 0.0199999996f},
        {0.100000001f, 0.0f, 0.0500000007f},
        {0.0700000003f, 0.0f, 0.0500000007f},
        {0.129999995f, 0.0f, 0.0500000007f},
        {0.0399999991f, 0.0f, 0.0500000007f},
        {0.100000001f, 0.0f, 0.0700000003f},
        {0.0599999987f, 0.0f, 0.0799999982f},
        {0.0199999996f, 0.0f, 0.0799999982f},
        {0.140000001f, 0.0f, 0.0799999982f},
        {0.0900000036f, 0.0f, 0.100000001f},
        {0.0500000007f, 0.0f, 0.100000001f},
        {0.109999999f, 0.0f, 0.100000001f},
        {0.0199999996f, 0.0f, 0.109999999f},
        {0.100000001f, 0.0f, 0.119999997f},
        {0.0700000003f, 0.0f, 0.119999997f},
    };
    Vector3 angles[16] = {
        {62.0f, 90.0f, 120.0f},
        {67.5f, 90.0f, 112.5f},
        {76.0f, 90.0f, 121.300003f},
        {61.2999992f, 90.0f, 116.300003f},
        {71.3000031f, 69.9000015f, 126.300003f},
        {81.4000015f, 74.9000015f, 126.300003f},
        {61.4000015f, 84.9000015f, 106.300003f},
        {61.2999992f, 89.9000015f, 111.300003f},
        {61.2999992f, 99.9000015f, 116.300003f},
        {66.3000031f, 74.9000015f, 126.300003f},
        {66.3000031f, 74.9000015f, 116.300003f},
        {66.3000031f, 87.9000015f, 121.199997f},
        {315.0f, 75.0f, 0.0f},
        {339.899994f, 85.0f, 35.0f},
        {305.0f, 80.0f, 0.0f},
        {310.0f, 90.0f, 0.0f},
    };
    int i;
    for (i = 0; i < 16; ++i)
        FTBL.EV_DisableCharacterDisplay(makiRuntime.heldCharacters[i]);
    if (makiRuntime.heldCount > 1) {
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(MAKI_RYO), 0x4004, 4);
        for (i = 0; i < makiRuntime.heldCount; ++i) {
            Vector3i rotation;
            rotation.x = (int)(angles[i].x * 8192 / 45) & 0xffff;
            rotation.y = (int)(angles[i].y * 8192 / 45) & 0xffff;
            rotation.z = (int)(angles[i].z * 8192 / 45) & 0xffff;
            FTBL.EV_EnableCharacterDisplay(makiRuntime.heldCharacters[i]);
            Queue_EVT_AT_Cling(makiRuntime.heldCharacters[i], MAKI_RYO, 21, &positions[i], &rotation, 0, 0);
        }
        Queue_EVT_AT_CtrlHandUp_1(MAKI_RYO, 1, (void *)makiCarryHandCommand, 0, 0);
    } else {
        if (makiRuntime.heldCount == 1) {
            Vector3 position = {.1f, 0, .02f};
            Vector3i rotation = {15746, 40960, 29400};
            FTBL.EV_EnableCharacterDisplay(makiRuntime.heldCharacters[0]);
            Queue_EVT_AT_Cling(makiRuntime.heldCharacters[0], MAKI_RYO, 21, &position, &rotation, 0, 0);
            Queue_EVT_AT_CtrlHandUp_1(MAKI_RYO, 1, (void *)makiSingleLogHandCommand, 0, 0);
        } else {
            Queue_EVT_AT_CtrlHandUp_1(MAKI_RYO, 1, (void *)areaLoopHandPoses[11], 0, 0);
            return;
        }
    }
}
#endif
#else
void MakiRefreshHeldLogs() {
    for (shen_name *character = makiRuntime.heldCharacters; character < makiRuntime.heldCharacters + 16; ++character)
        EV_DisableCharacterDisplay(*character);
    if (makiRuntime.heldCount <= 1) {
        std::byte *command;
        if (makiRuntime.heldCount == 1) {
            EV_EnableCharacterDisplay(makiRuntime.heldCharacters[0]);
            EventCling work{.cleanup = 0,
                .target = makiRuntime.heldCharacters[0],
                .character = MAKI_RYO,
                .bone = 21,
                .position = {.x = .1f, .y = 0, .z = .02f},
                .rotation = {.x = 15746, .y = 40960, .z = 29400},
                .mode = 0,
                .delay = 0};
            EVT_AT_Cling(&work);
            command = reinterpret_cast<std::byte *>(makiSingleLogHandCommand);
        } else
            command = reinterpret_cast<std::byte *>(crateGripHandPose);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(MAKI_RYO), 1, command, 0);
    } else {
        mtwkRequestMotion(scenFindMotionwork(MAKI_RYO), 0x4004, MotionRegion::LeftArm);
        for (std::int32_t i = 0; i < makiRuntime.heldCount; ++i) {
            const Vector3 &angles = makiHeldLogAngles[i];
            EV_EnableCharacterDisplay(makiRuntime.heldCharacters[i]);
            EventCling work{.cleanup = 0,
                .target = makiRuntime.heldCharacters[i],
                .character = MAKI_RYO,
                .bone = 21,
                .position = makiHeldLogPositions[i],
                .rotation = {.x = static_cast<std::int32_t>(angles.x * 8192.0f / 45.0f),
                    .y = static_cast<std::int32_t>(angles.y * 8192.0f / 45.0f),
                    .z = static_cast<std::int32_t>(angles.z * 8192.0f / 45.0f)},
                .mode = 0,
                .delay = 0};
            EVT_AT_Cling(&work);
        }
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(MAKI_RYO), 1, reinterpret_cast<std::byte *>(makiCarryHandCommand), 0);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas

#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_MAKI_QUEUE_LOCAL_BASE)
void MakiQueueLocalBase(shen_name name, shen_name base, int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MakiSetLocalBaseCallback, 6, 11, sizeof(MakiLocalBaseWork), TASK_EVNT);
        MakiLocalBaseWork *work;
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->character = name;
        work->base = base;
    } else {
        MakiLocalBaseWork work;
        work.cleanup = 0;
        work.character = name;
        work.base = base;
        MakiSetLocalBaseCallback(&work);
    }
}
#endif
