#include "s2/areas/area_khin.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/khin_tables.hpp"
#include "s2/camera.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/save.hpp"

namespace shenmue::s2 {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int KhinXhgDeposit(KhinWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    HLibTask *award;
    int coins;
    Vector3 offset;
    Vector3i rotation;
#else
    HLibTask *award = 0;
    unsigned int selected = 0;
    shen_name model = 0;
    EventFunctionTable *api = &FTBL;
    int coins;

#endif
    FTBL.EV_SetPlayerFlag(12, 1809, 0);
    EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    EVT_AT_SetCam(4050, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    EVT_AT_SetPos(work->row->character, KHIN_INVALID, 117.34f, 100.71f, 112.78f, 0);
    EVT_AT_SetAngY(work->row->character, KHIN_INVALID, 90, 0);
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 115.79f, 100.74f, 112.7f, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
    EVT_AT_SetPoint(KHIN_RYO, work->row->character, 22, 1, 0, 0, 0, 0x20000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, .1f, 0x40000000U, 0);
#else
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, 0);
#endif
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x80000000U, 100);
    EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[1], 60, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
    EVT_AT_SetVoice(work->row->voices[1], 60);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    coins = api->GetPlayerStat(8);
    if (coins > 2999 && !api->GetItemState(4248)) {
        selected = 1;
        model = SHEN_NAME4('K', 'H', '2', '0');
    }
    if (coins > 9999 && !FTBL.GetItemState(4249)) {
        selected = 2;
        model = SHEN_NAME4('K', 'H', '2', '1');
    }
    if (coins > 49999 && !FTBL.GetItemState(4250)) {
        selected = 4;
        model = SHEN_NAME4('K', 'H', '2', '2');
    }
    if (coins > 199999 && !FTBL.GetItemState(4251)) {
        selected = 8;
        model = SHEN_NAME4('K', 'H', '2', '3');
    }
    if (coins > 499999 && !FTBL.GetItemState(4252)) {
        selected = 16;
        model = SHEN_NAME4('K', 'H', '2', '4');
    }
    if (coins > 999999 && !FTBL.GetItemState(4253)) {
        selected = 32;
        model = SHEN_NAME4('K', 'H', '2', '5');
    }
    if (selected) {
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        coins = FTBL.GetPlayerStat(8);
        if (coins >= 30) {
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[4], 180, 1);
            EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 180);
            EVT_AT_SetCam(4051, KHIN_RYO, KHIN_RYO, 0, 0, 180);
            EVT_AT_SetCam(4053, KHIN_RYO, KHIN_RYO, 0, 0, 260);
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);
            rotation.x = 16384;
            rotation.y = 42780;
            rotation.z = 0;
            offset.x = .153f;
            offset.y = .033f;
            offset.z = -.079f;
            Queue_EVT_AT_Cling(SHEN_NAME4('K', 'H', '2', '0'), work->row->character, 14, &offset, &rotation, 320, 0);
            EVT_AT_SetPos(SHEN_NAME4('K', 'H', '2', '0'), KHIN_INVALID, 116.44f, 101.51f, 112.78f, 400);
            EVT_AT_SetAngY(SHEN_NAME4('K', 'H', '2', '0'), KHIN_INVALID, 270, 400);
            Queue_EVT_AT_Cling(SHEN_NAME4('K', 'H', '2', '0'), 0, 0, 0, 0, 400, 1);
            EVT_AT_SetCam(4052, KHIN_RYO, KHIN_RYO, 0, 0, 400);
            award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward3000Callback, 4, 11, KHIN_TASK);
            FTBL.HLib_SetupTimedTask(award, 400);
            EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 544);
            return 560;
        } else {
            EVT_AT_SetCam(4055, KHIN_RYO, KHIN_RYO, 0, 0, 180);
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[2], 180, 1);
            EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
            return 300;
        }
#else
    EVT_AT_SetVoice(work->row->voices[4], 180);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 180);
    EVT_AT_SetCam(4051, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetCam(4053, KHIN_RYO, KHIN_RYO, 0, 0, 260);
    EVT_AT_SetVoice(work->row->voices[7], 250);
    EVT_AT_SetVoice(work->row->voices[5], 350);
    {
        Vector3 offset;
        Vector3i rotation;
        rotation.x = 60074;
        rotation.y = 32768;
        rotation.z = 21845;
        offset.x = .24f;
        offset.y = -.009f;
        offset.z = -.089f;
        Queue_EVT_AT_Cling(model, work->row->character, 14, &offset, &rotation, 320, 0);
    }
    EVT_AT_SetPos(model, KHIN_INVALID, 116.44f, 101.51f, 112.78f, 400);
    EVT_AT_SetAng(model, KHIN_INVALID, 270, 90, 0, 400);
    Queue_EVT_AT_Cling(model, 0, 0, 0, 0, 400, 1);
    EVT_AT_SetCam(4052, KHIN_RYO, KHIN_RYO, 0, 0, 400);
    if (selected & 32)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward1000000Callback, 4, 11, KHIN_TASK);
    if (selected & 16)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward500000Callback, 4, 11, KHIN_TASK);
    if (selected & 8)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward200000Callback, 4, 11, KHIN_TASK);
    if (selected & 4)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward50000Callback, 4, 11, KHIN_TASK);
    if (selected & 2)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward10000Callback, 4, 11, KHIN_TASK);
    if (selected & 1)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward3000Callback, 4, 11, KHIN_TASK);
    FTBL.HLib_SetupTimedTask(award, 400);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 544);
    return 560;
}
else {

    EVT_AT_SetCam(4055, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetVoice(work->row->voices[2], 180);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
    return 300;
}
#endif
    }
#else
std::int32_t KhinXhgDeposit(KhinWork &work) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
    EVT_AT_SetCam(4050, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(work.row->character, KHIN_INVALID, {117.34f, 100.71f, 112.78f}, 0);
    EVT_AT_SetAngY(work.row->character, KHIN_INVALID, 90, 0);
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {115.79f, 100.74f, 112.7f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 22, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][2], 0, 1, 0x80000000U, 100);
    EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetVoice(work.row->voices[1], 1, 60);
    return 180;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    int KhinGstDeposit(KhinWork * work) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        HLibTask *award = 0;
        unsigned int selected = 0;
        shen_name model = 0;
        EventFunctionTable *api = &FTBL;
#endif
        int coins;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#endif
        FTBL.EV_SetPlayerFlag(12, 1809, 0);
        EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        EVT_AT_SetCam(4150, KHIN_RYO, KHIN_RYO, 0, 0, 0);
        EVT_AT_SetPos(work->row->character, KHIN_INVALID, 210.35f, 104, 86.6f, 0);
        EVT_AT_SetAngY(work->row->character, KHIN_INVALID, 90, 0);
        EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 208.7f, 103.95f, 86.4f, 0);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
        EVT_AT_SetPoint(KHIN_RYO, work->row->character, 22, 1, 0, 0, 0, 0x20000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x40000000U, 0);
#else
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x80000000U, 100);
#endif
        EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[1], 60, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
    EVT_AT_SetVoice(work->row->voices[1], 60);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        coins = api->GetPlayerStat(8);
        if (coins > 2999 && !api->GetItemState(4248)) {
            selected = 1;
            model = SHEN_NAME4('K', 'H', '2', '0');
        }
        if (coins > 9999 && !FTBL.GetItemState(4249)) {
            selected = 2;
            model = SHEN_NAME4('K', 'H', '2', '1');
        }
        if (coins > 49999 && !FTBL.GetItemState(4250)) {
            selected = 4;
            model = SHEN_NAME4('K', 'H', '2', '2');
        }
        if (coins > 199999 && !FTBL.GetItemState(4251)) {
            selected = 8;
            model = SHEN_NAME4('K', 'H', '2', '3');
        }
        if (coins > 499999 && !FTBL.GetItemState(4252)) {
            selected = 16;
            model = SHEN_NAME4('K', 'H', '2', '4');
        }
        if (coins > 999999 && !FTBL.GetItemState(4253)) {
            selected = 32;
            model = SHEN_NAME4('K', 'H', '2', '5');
        }
        if (selected) {
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            coins = FTBL.GetPlayerStat(8);
            if (coins >= 50) {
                if (!FTBL.GetItemState(4153)) {
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[3], 180, 1);
                    EVT_AT_SetCam(4151, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[9], 300, 1);
                    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x80000000, 240);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[6], 340, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[8], 380, 1);
                    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 564);
                    return 580;
                }
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[3], 180, 1);
                EVT_AT_SetCam(4151, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[9], 300, 1);

                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 384);
                return 400;
            } else if (coins >= 10) {
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[4], 180, 1);
                EVT_AT_SetCam(4151, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);

                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 384);
                return 400;
#else
    EVT_AT_SetVoice(work->row->voices[4], 180);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 260);
    EVT_AT_SetCam(4152, KHIN_RYO, KHIN_RYO, 0, 0, 260);
    EVT_AT_SetVoice(work->row->voices[7], 250);
    EVT_AT_SetVoice(work->row->voices[5], 290);
    {
        Vector3 offset;
        Vector3i rotation;
        rotation.x = 60074;
        rotation.y = 32768;
        rotation.z = 21845;
        offset.x = .24f;
        offset.y = -.009f;
        offset.z = -.089f;
        Queue_EVT_AT_Cling(model, work->row->character, 14, &offset, &rotation, 320, 0);
    }
    EVT_AT_SetPos(model, KHIN_INVALID, 209.34f, 104.71f, 86.6f, 400);
    EVT_AT_SetAng(model, KHIN_INVALID, 106.5f, 272, 163.7f, 400);
    Queue_EVT_AT_Cling(model, 0, 0, 0, 0, 400, 1);
    EVT_AT_SetCam(4153, KHIN_RYO, KHIN_RYO, 0, 0, 400);
    if (selected & 32)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward1000000Callback, 4, 11, KHIN_TASK);
    if (selected & 16)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward500000Callback, 4, 11, KHIN_TASK);
    if (selected & 8)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward200000Callback, 4, 11, KHIN_TASK);
    if (selected & 4)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward50000Callback, 4, 11, KHIN_TASK);
    if (selected & 2)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward10000Callback, 4, 11, KHIN_TASK);
    if (selected & 1)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward3000Callback, 4, 11, KHIN_TASK);
    FTBL.HLib_SetupTimedTask(award, 400);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 544);
    return 560;
#endif
            } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[2], 180, 1);
                EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x80000000, 130);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
                return 300;
            }
#else

    EVT_AT_SetCam(4151, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 180);
    EVT_AT_SetVoice(work->row->voices[2], 180);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
    return 300;
}
#endif
        }
#else
std::int32_t KhinGstDeposit(KhinWork &work) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
    EVT_AT_SetCam(4150, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(work.row->character, KHIN_INVALID, {210.35f, 104, 86.6f}, 0);
    EVT_AT_SetAngY(work.row->character, KHIN_INVALID, 90, 0);
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {208.7f, 103.95f, 86.4f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 22, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][2], 0, 1, 0x80000000U, 100);
    EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetVoice(work.row->voices[1], 1, 60);
    return 180;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
        int KhinAgnDeposit(KhinWork * work) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            HLibTask *award = 0;
            unsigned int selected = 0;
            shen_name model = 0;
            EventFunctionTable *api = &FTBL;
#endif
            int coins;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#endif
            FTBL.EV_SetPlayerFlag(12, 1809, 0);
            EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
            EVT_AT_SetCam(4250, KHIN_RYO, KHIN_RYO, 0, 0, 0);
            EVT_AT_SetPos(work->row->character, KHIN_INVALID, 287.6f, 100.1f, 192.7f, 0);
            EVT_AT_SetAngY(work->row->character, KHIN_INVALID, 270, 0);
            EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 289, 100, 192.8f, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
            EVT_AT_SetPoint(KHIN_RYO, work->row->character, 22, 1, 0, 0, 0, 0x20000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x40000000U, 0);
#else
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x80000000U, 100);
#endif
            EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[1], 60, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
    EVT_AT_SetVoice(work->row->voices[1], 60);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            coins = api->GetPlayerStat(8);
            if (coins > 2999 && !api->GetItemState(4248)) {
                selected = 1;
                model = SHEN_NAME4('K', 'H', '2', '0');
            }
            if (coins > 9999 && !FTBL.GetItemState(4249)) {
                selected = 2;
                model = SHEN_NAME4('K', 'H', '2', '1');
            }
            if (coins > 49999 && !FTBL.GetItemState(4250)) {
                selected = 4;
                model = SHEN_NAME4('K', 'H', '2', '2');
            }
            if (coins > 199999 && !FTBL.GetItemState(4251)) {
                selected = 8;
                model = SHEN_NAME4('K', 'H', '2', '3');
            }
            if (coins > 499999 && !FTBL.GetItemState(4252)) {
                selected = 16;
                model = SHEN_NAME4('K', 'H', '2', '4');
            }
            if (coins > 999999 && !FTBL.GetItemState(4253)) {
                selected = 32;
                model = SHEN_NAME4('K', 'H', '2', '5');
            }
            if (selected) {
#endif

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                coins = FTBL.GetPlayerStat(8);
                if (coins >= 50) {
                    if (!FTBL.GetItemState(4153)) {
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[3], 180, 1);
                        EVT_AT_SetCam(4251, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[9], 300, 1);
                        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][2], 0, 1, 0x80000000, 240);
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[6], 340, 1);
                        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[8], 380, 1);
                        EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 564);
                        return 580;
                    }
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[3], 180, 1);
                    EVT_AT_SetCam(4251, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[9], 300, 1);

                    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 384);
                    return 400;
                } else if (coins >= 10) {
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[4], 180, 1);
                    EVT_AT_SetCam(4251, KHIN_RYO, KHIN_RYO, 0, 0, 180);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[7], 220, 1);
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], 260, 1);

                    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 384);
                    return 400;
#else
    EVT_AT_SetVoice(work->row->voices[4], 180);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 180);
    EVT_AT_SetCam(4251, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetVoice(work->row->voices[7], 280);
    EVT_AT_SetVoice(work->row->voices[5], 380);
    {
        Vector3 offset;
        Vector3i rotation;
        rotation.x = 60074;
        rotation.y = 32768;
        rotation.z = 21845;
        offset.x = .24f;
        offset.y = -.009f;
        offset.z = -.089f;
        Queue_EVT_AT_Cling(model, work->row->character, 14, &offset, &rotation, 320, 0);
    }
    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000, 400);
    Queue_EVT_AT_Cling(model, 0, 0, 0, 0, 399, 1);
    EVT_AT_SetPos(model, KHIN_INVALID, 288.15f, 100.92f, 192.68f, 400);
    EVT_AT_SetAng(model, KHIN_INVALID, 90, 90, 180, 400);
    EVT_AT_SetCam(4253, KHIN_RYO, KHIN_RYO, 0, 0, 400);
    if (selected & 32)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward1000000Callback, 4, 11, KHIN_TASK);
    else if (selected & 16)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward500000Callback, 4, 11, KHIN_TASK);
    else if (selected & 8)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward200000Callback, 4, 11, KHIN_TASK);
    else if (selected & 4)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward50000Callback, 4, 11, KHIN_TASK);
    else if (selected & 2)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward10000Callback, 4, 11, KHIN_TASK);
    else if (selected & 1)
        award = FTBL.HLib_EnqueueTaskWithoutParameter(KhinTokenReward3000Callback, 4, 11, KHIN_TASK);
    FTBL.HLib_SetupTimedTask(award, 400);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 544);
    return 560;
#endif
                } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[2], 180, 1);
                    EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x80000000, 130);
                    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
                    return 300;
                }
#else

    EVT_AT_SetCam(4251, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetVoice(work->row->voices[2], 180);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000, 180);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 284);
    return 300;
}
#endif
            }
#else
std::int32_t KhinAgnDeposit(KhinWork &work) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_MenCtrl({.frames = 8, .startAlpha = 255});
    EVT_AT_SetCam(4250, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(work.row->character, KHIN_INVALID, {287.6f, 100.1f, 192.7f}, 0);
    EVT_AT_SetAngY(work.row->character, KHIN_INVALID, 270, 0);
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {289, 100, 192.8f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 22, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(work.row->character, khinMotions[work.row->motion][2], 0, 1, 0x80000000U, 100);
    EVT_AT_SetMot(KHIN_RYO, 0xf019, 0, 1, 0x40000000U, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetVoice(work.row->voices[1], 1, 60);
    return 180;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinXhgCancel(KhinWork * work) {
                EVT_AT_SetCam(4500, KHIN_RYO, KHIN_RYO, 0, 0, 0);
                EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 117.25f, 100.75f, 116.8f, 0);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
                EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000U, 0);
                EVT_AT_SetPoint(KHIN_RYO, work->row->character, 5, 1, 0, 0, 0, 0x20000000U);
                EVT_AT_SetMot(KHIN_RYO, 0xf023, 0, 1, 0x80000000U, 30);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 30, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 30);
#endif
                EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 65);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 45, 65);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 74);
                return 90;
            }
#else
std::int32_t KhinXhgCancel(KhinWork &work) {
    EVT_AT_SetCam(4500, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {117.25f, 100.75f, 116.8f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 5, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(KHIN_RYO, 0xf023, 0, 1, 0x80000000U, 30);
    EVT_AT_SetVoice(work.row->voices[0], 1, 30);
    EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 65);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 45, 65);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 74});
    return 90;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinGstCancel(KhinWork * work) {
                EVT_AT_SetCam(4600, KHIN_RYO, KHIN_RYO, 0, 0, 0);
                EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 205.7f, 103.95f, 90.4f, 0);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
                EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000U, 0);
                EVT_AT_SetPoint(KHIN_RYO, work->row->character, 5, 1, 0, 0, 0, 0x20000000U);
                EVT_AT_SetMot(KHIN_RYO, 0xf028, 0, 1, 0x80000000U, 30);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 30, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 30);
#endif
                EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 65);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 315, 65);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 74);
                return 90;
            }
#else
std::int32_t KhinGstCancel(KhinWork &work) {
    EVT_AT_SetCam(4600, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {205.7f, 103.95f, 90.4f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x40000000U, 0);
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 5, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(KHIN_RYO, 0xf028, 0, 1, 0x80000000U, 30);
    EVT_AT_SetVoice(work.row->voices[0], 1, 30);
    EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 65);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 315, 65);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 74});
    return 90;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinAgnCancel(KhinWork * work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                FTBL.EV_SetCharacterAlphaEnabled(KHIN_RYO, 1);
                EVT_AT_SetCam(4700, KHIN_RYO, KHIN_RYO, 0, 0, 0);
                EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000, 0);
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
#else
    EVT_AT_SetCam(4700, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    EVT_AT_SetPoint(KHIN_RYO, work->row->character, 22, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
    FTBL.DebugLogToFileRemoved("DoorLockQA22\n");
    EVT_AT_SetVoice(work->row->voices[0], 0);
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 44);
#endif
                return 60;
            }
#else
std::int32_t KhinAgnCancel(KhinWork &work) {
    EVT_AT_SetCam(4700, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPoint(KHIN_RYO, work.row->character, 22, 1, 0, 0, 0, 0x20000000U);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 44});
    return 60;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinXhgLeave(KhinWork * work) {
                FTBL.EV_SetPlayerFlag(12, 1809, 0);
                EVT_AT_SetCam(4510, KHIN_RYO, KHIN_RYO, 0, 0, 0);
                EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 116.25f, 100.75f, 116.8f, 0);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
#endif
                EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 0);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 34);
                return 50;
            }
#else
std::int32_t KhinXhgLeave(KhinWork &work) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_SetCam(4510, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {116.25f, 100.75f, 116.8f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 270, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 0);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 34});
    return 50;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinGstLeave(KhinWork * work) {
                FTBL.EV_SetPlayerFlag(12, 1809, 0);
                EVT_AT_SetCam(4610, KHIN_RYO, KHIN_RYO, 0, 0, 0);
                EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, 205.6f, 103.95f, 90.4f, 0);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
#endif
                EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 0);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 14);
                return 30;
            }
#else
std::int32_t KhinGstLeave(KhinWork &work) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_SetCam(4610, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    camCtrlDisableFilmBars();
    EVT_AT_SetPos(KHIN_RYO, KHIN_INVALID, {205.6f, 103.95f, 90.4f}, 0);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_INVALID, 90, 0);
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf005, 0, 1, 0x40000000U, 0);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 14});
    return 30;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinAgnLeave(KhinWork * work) {
                FTBL.EV_SetPlayerFlag(12, 1809, 0);
                EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
                EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 34);
                return 50;
            }
#else
std::int32_t KhinAgnLeave(KhinWork &) {
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1809, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
    EVT_AT_MenCtrl({.frames = 16, .targetAlpha = 255, .delay = 34});
    return 50;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
            int KhinTokensGreeting(KhinWork * work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], 0, 1);
#else
    EVT_AT_SetVoice(work->row->voices[0], 0);
#endif
                EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
                return 40;
            }
#else
std::int32_t KhinTokensGreeting(KhinWork &work) {
    EVT_AT_SetVoice(work.row->voices[0], 1, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf003, 0, 1, 0x80000000U, 0);
    return 40;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
        } // namespace shenmue::s2
#endif
