#include "s2/areas/area_khin.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/khin_tables.hpp"
#include "s2/character.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/hand.hpp"
#include "s2/inventory.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/screen_film.hpp"
#include "s2/step_event.hpp"

namespace shenmue::s2 {
namespace {
void KhinGiveItemCallback(void *);
void KhinGiveSecondItemCallback(void *);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinPurchaseCallback(void *data) {
    KhinWork *work = (KhinWork *)data;
    HLibTask *task;
    int delay = 0, time;
    shen_name item;
    float reflector[4] = {1, .3f, .3f, .3f};
    Vector3 halfScale = {.5f, .5f, .5f};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 position;
    Vector3i rotation;
    FTBL.DebugLogToFileRemoved(">>> step = [%d]\n", work->state);
#else
    Vector3 position;
    Vector3i rotation;
    Vector3 unitScale;
#endif
    switch (work->state) {
    case 0:

        work->row = &khinCharacters[khinSelector];
        FTBL.CheckWarmStartNpcRoute(work->row->character);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KHIN_RYO), 0xf003, 0);
        work->state = 1;
        break;

    case 1:

        if (!FTBL.ForceLoadNpc(work->row->character))
            break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        switch (khinSelector) {
        case 1:
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 20:
        case 21:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 50, 0);
            break;
        case 0:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, .15f, 0, 0, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 50, 0);
            break;
        case 3:
        case 4:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, .15f, 0, 0, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 60, 0);
            break;
        case 11:
        case 15:
        case 19:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 20, 0);
            break;
        }
#endif
        EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        FTBL.SetScenarioReflectorBoardValues(KHIN_RYO, reflector);
        FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 1);
        FTBL.SetRefBoardParamsForCharaById(KHIN_HAND, 1);
        FTBL.SetScenarioReflectorBoardValues(work->row->character, reflector);
        FTBL.SetRefBoardParamsForCharaById(work->row->character, 1);
        FTBL.SetRefBoardParamsForCharaById(KHIN_RYO, 1);
        FTBL.SetRefBoardParamsForCharaById(KHIN_HAND, 1);
        FTBL.SetRefBoardParamsForCharaById(work->row->character, 1);
        FTBL.EV_SetCharacterAlphaEnabled(KHIN_RYO, 0);
        FTBL.EV_SetCharacterAlphaEnabled(work->row->character, 0);
        if (khinSelector == 22) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            rotation.x = rotation.y = rotation.z = 0;
            position.x = 263.5f;
            position.y = 101;
            position.z = 403.5f;
#else
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            rotation.x = rotation.z = 0;
            rotation.y = 54613;
            position.x = 257.9f;
            position.y = 101;
            position.z = 404.4f;
#endif
            FTBL.EV_AT_SetPos(KHIN_RYO, 0x38000000, &position);
            FTBL.EV_AT_SetAngY_0(KHIN_RYO, 0x38000000, &rotation, 0);
        }
        EVT_AT_SetPos(work->row->character, KHIN_RYO, -.77f, 0, .5f, 0);
        EVT_AT_SetAngY(work->row->character, KHIN_RYO, 300, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, 0, 0, 0x80000000);
#endif
        FTBL.EV_EnsureCharacterDraw(KHIN_HAND);
        EVT_AT_SetPos(KHIN_HAND, KHIN_RYO, 0, 1.4f, 0, 0);
        EVT_AT_SetAngY(KHIN_HAND, KHIN_RYO, 145, 0);
        EVT_AT_CharaDisp(KHIN_HAND, 0, 1);
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(KHIN_HAND));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KHIN_HAND), 1, 0, 0);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(KHIN_HAND), 0, 21, &khinHandRotation);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KHIN_HAND), 0, khinHandCommand, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.mtwkSetMotionworkScale3(work->row->firstItem, &halfScale);
        EVT_AT_SetPos(work->row->firstItem, KHIN_HAND, .158f, -.12f, -.425f, 0);
        EVT_AT_SetAngY(work->row->firstItem, KHIN_HAND, 0, 0);
#else
        if (khinSelector == 22) {
            unitScale.x = 1;
            unitScale.y = 1;
            unitScale.z = 1;
            FTBL.mtwkSetMotionworkScale3(work->row->firstItem, &unitScale);
        } else
            FTBL.mtwkSetMotionworkScale3(work->row->firstItem, &halfScale);
        if (khinSelector == 14 || khinSelector == 16 || khinSelector == 17 || khinSelector == 15) {
            EVT_AT_SetPos(work->row->firstItem, KHIN_HAND, .158f, -.12f, -.425f, 0);
            EVT_AT_SetAng(work->row->firstItem, KHIN_HAND, 300, 0, 0, 0);
        } else {
            EVT_AT_SetPos(work->row->firstItem, KHIN_HAND, .158f, -.12f, -.425f, 0);
            EVT_AT_SetAngY(work->row->firstItem, KHIN_HAND, 0, 0);
        }
#endif
        EVT_AT_CharaDisp(work->row->firstItem, 0, 1);
        if (work->row->secondItem) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.mtwkSetMotionworkScale3(work->row->secondItem, &halfScale);
            EVT_AT_SetPos(work->row->secondItem, KHIN_HAND, .158f, -.12f, -.425f, 0);
            EVT_AT_SetAngY(work->row->secondItem, KHIN_HAND, 0, 0);
#else
            EVT_AT_SetPos(work->row->secondItem, KHIN_HAND, .158f, -.12f, -.425f, 0);
            EVT_AT_SetAng(work->row->secondItem, KHIN_HAND, 300, 0, 0, 0);
            FTBL.mtwkSetMotionworkScale3(work->row->secondItem, &halfScale);
#endif
            EVT_AT_CharaDisp(work->row->secondItem, 0, 1);
        }
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(KHIN_RYO));
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(work->row->character));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetFaceLooks(KHIN_RYO, 13, 10, 1, 0);
#endif
        EVT_AT_SetFaceLooks(work->row->character, 13, 10, 1, 0);
        work->state = 2;
        break;

    case 2:
        time = 0;
        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, time);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0xa0000000U);
#endif
        EVT_AT_SetCam(3000, KHIN_RYO, KHIN_RYO, 0, 0, time);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[0], time, 1);
        time += 40;
#else
        EVT_AT_SetVoice(work->row->voices[0], time);
        time += 130;
#endif
        EVT_AT_SetMot(KHIN_RYO, 0xf022, 0, 1, 0x80000000U, time);
        EVT_AT_SetCam(3010, KHIN_RYO, KHIN_RYO, 0, 0, time);
        KhinPraise(work);
        EVT_AT_SetPoint(KHIN_RYO, work->row->character, 5, 1, 0, time, 0, 0x20000000U);
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0x20000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        time += 40;
#else
        time += 50;
#endif
        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][1], 0, 1, 0x80000000U, time);
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, time);
        EVT_AT_SetMot(KHIN_RYO, 0x2b87, 110, 1, 0x40000000U, time);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[4], time, 1);
#else
        EVT_AT_SetVoice(work->row->voices[4], time);
#endif
        EVT_AT_SetPoint(KHIN_RYO, work->row->character, 5, 1, 0, time, 0, 0x20000000U);
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0x10000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time + 40, 0, 0x20000000U);
#endif
        EVT_AT_SetCam(3015, KHIN_RYO, KHIN_RYO, 0, 0, time);
        time += 80;
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, time);
        EVT_AT_CharaDisp(KHIN_HAND, time, 0);
        EVT_AT_CharaDisp(KHIN_RYO, time, 1);
        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, time);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0x20000000U);
#endif
        EVT_AT_SetCam(3020, KHIN_HAND, KHIN_HAND, 0, 0, time);
        EVT_AT_CharaDisp(work->row->firstItem, time, 0);
        task = FTBL.HLib_EnqueueTaskWithoutParameter(KhinGiveItemCallback, 4, 0x0b, KHIN_TASK);
        FTBL.HLib_SetupTimedTask(task, time);
        if (work->row->secondItem) {
            time += 110;
            EVT_AT_SetCam(3015, KHIN_RYO, KHIN_RYO, 0, 0, time);
            EVT_AT_CharaDisp(KHIN_RYO, time, 0);
            EVT_AT_CharaDisp(KHIN_HAND, time, 1);
            EVT_AT_CharaDisp(work->row->firstItem, time, 1);
            EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][1], 0, 1, 0x80000000U, time);
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, time);
            EVT_AT_SetMot(KHIN_RYO, 0x2b87, 110, 1, 0x40000000U, time);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[6], time, 1);
#else
            EVT_AT_SetVoice(work->row->voices[6], time);
#endif
            EVT_AT_SetPoint(KHIN_RYO, work->row->character, 5, 1, 0, time, 0, 0x20000000U);
            EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0x10000000U);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time + 40, 0, 0x20000000U);
#endif
            time += 80;
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, time);
            EVT_AT_CharaDisp(KHIN_HAND, time, 0);
            EVT_AT_CharaDisp(KHIN_RYO, time, 1);
            EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, time);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetPoint(work->row->character, KHIN_RYO, 5, 1, 0, time, 0, 0x20000000U);
#endif
            EVT_AT_SetCam(3020, KHIN_HAND, KHIN_HAND, 0, 0, time);
            EVT_AT_CharaDisp(work->row->secondItem, time, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            task = FTBL.HLib_EnqueueTaskWithoutParameter(KhinGiveItemCallback, 4, 0x0b, KHIN_TASK);
#else
            task = FTBL.HLib_EnqueueTaskWithoutParameter(KhinGiveSecondItemCallback, 4, 0x0b, KHIN_TASK);
#endif
            FTBL.HLib_SetupTimedTask(task, time);
            time += 110;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        } else
            time = 270;
#else
        } else
            time = 370;
#endif
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, time);
        EVT_AT_SetMot(KHIN_RYO, 0x2b89, 0, 1, 0x40000000U, time);
        EVT_AT_SetMot(work->row->character, khinMotions[work->row->motion][0], 0, 1, 0x40000000U, time);
        EVT_AT_SetCam(3030, KHIN_RYO, KHIN_RYO, 0, 0, time);
        EVT_AT_CharaDisp(KHIN_HAND, time, 1);
        item = work->row->secondItem;
        if (item)
            EVT_AT_CharaDisp(item, time, 1);
        else
            EVT_AT_CharaDisp(work->row->firstItem, time, 1);
        EVT_AT_CharaDisp(KHIN_RYO, time, 0);
        EVT_AT_CharaDisp(work->row->character, time, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[5], time, 1);
#else
        EVT_AT_SetVoice(work->row->voices[5], time);
#endif
        EVT_AT_MenCtrl(10, 0, 0, 0, 0, 255, 0, 0, 0, time + 70);
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, 0, 0, 0, time + 80);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, time + 80);
        delay = time + 80;
        work->state = 3;
        break;
    case 3:
        FTBL.HLib_SetCurrentTaskTo(KhinPurchaseExitCallback);
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
void KhinPurchaseCallback(void *data) {
    KhinWork &work = *static_cast<KhinWork *>(data);
    if (work.state == 0) {
        work.row = &khinCharacters[khinSelector];
        EV_CheckWarmStartNpcRoute(work.row->character);
        mtwkRequestMotion(scenFindMotionwork(KHIN_RYO), 0xf003, MotionRegion::LowerBody);
        work.state = 1;
        return;
    }
    if (work.state == 1) {
        if (!EV_ForceLoadNpc(work.row->character))
            return;
        switch (khinSelector) {
        case 0:
        case 3:
        case 4:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {.15f, 0, 0}, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, khinSelector == 0 ? 50.0f : 60.0f, 0);
            break;
        case 11:
        case 15:
        case 19:
            EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 0);
            EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 20, 0);
            break;
        default:
            if (khinSelector <= 21) {
                EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 0);
                EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 50, 0);
            }
            break;
        }
        EVT_AT_MenCtrl({.frames = 16, .startAlpha = 255});
        SetScenarioReflectorBoardValues(KHIN_RYO, &khinReflector);
        EV_SetRefBoardParamsFor(KHIN_RYO, 1);
        EV_SetRefBoardParamsFor(KHIN_HAND, 1);
        SetScenarioReflectorBoardValues(work.row->character, &khinReflector);
        EV_SetRefBoardParamsFor(work.row->character, 1);
        EV_SetRefBoardParamsFor(KHIN_RYO, 1);
        EV_SetRefBoardParamsFor(KHIN_HAND, 1);
        EV_SetRefBoardParamsFor(work.row->character, 1);
        EV_SetCharacterAlphaEnabled(KHIN_RYO, false);
        EV_SetCharacterAlphaEnabled(work.row->character, false);
        if (khinSelector == 22) {
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            EV_AT_SetPos(KHIN_RYO, EventTransformFlags::AllAxes, {257.9f, 101.0f, 404.4f});
            EV_AT_SetAngY(KHIN_RYO, EventTransformFlags::AllAxes, {0, 54613, 0});
        }
        EVT_AT_SetPos(work.row->character, KHIN_RYO, {-.77f, 0, .5f}, 0);
        EVT_AT_SetAngY(work.row->character, KHIN_RYO, 300, 0);
        EV_EnsureCharacterDraw(KHIN_HAND);
        EVT_AT_SetPos(KHIN_HAND, KHIN_RYO, {0, 1.4f, 0}, 0);
        EVT_AT_SetAngY(KHIN_HAND, KHIN_RYO, 145, 0);
        EV_DisableCharacterDisplay(KHIN_HAND);
        SetLowQualityHands(ctrlGetScenarioChara(KHIN_HAND));
        SetHighModelXYZ(ctrlGetScenarioChara(KHIN_HAND), 1, 0, 0);
        const Vector3i handRotation{18258, 2476, 5540};
        ApplyCharacterHandRotation(ctrlGetScenarioChara(KHIN_HAND), 0, 21, &handRotation);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(KHIN_HAND), 0, reinterpret_cast<std::byte *>(khinHandCommand), 0);
        const Vector3 scale = khinSelector == 22 ? Vector3{1, 1, 1} : Vector3{.5f, .5f, .5f};
        mtwkSetMotionworkScale3(work.row->firstItem, &scale);
        EVT_AT_SetPos(work.row->firstItem, KHIN_HAND, khinItemOffset, 0);
        if (khinSelector - 14 <= 3)
            EVT_AT_SetAng_Enqueue(work.row->firstItem, KHIN_HAND, 300, 0, 0, 0);
        else
            EVT_AT_SetAngY(work.row->firstItem, KHIN_HAND, 0, 0);
        EV_DisableCharacterDisplay(work.row->firstItem);
        if (work.row->secondItem.name) {
            EVT_AT_SetPos(work.row->secondItem, KHIN_HAND, khinItemOffset, 0);
            EVT_AT_SetAng_Enqueue(work.row->secondItem, KHIN_HAND, 300, 0, 0, 0);
            const Vector3 secondScale{.5f, .5f, .5f};
            mtwkSetMotionworkScale3(work.row->secondItem, &secondScale);
            EV_DisableCharacterDisplay(work.row->secondItem);
        }
        (void)FindMotionWork(ctrlGetScenarioChara(KHIN_RYO));
        (void)FindMotionWork(ctrlGetScenarioChara(work.row->character));
        SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(work.row->character), Scheme, 10, 1);
        work.state = 2;
        return;
    }
    if (work.state == 4) {
        HLib::SetCurrentTaskTo(KhinPurchaseExitCallback);
        return;
    }
    if (work.state != 2)
        return;
    const KhinCharacterRow &row = *work.row;
    EVT_AT_SetMot(row.character, khinMotions[row.motion][0], 0, 1, 0x40000000U, 0);
    EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 0, 0, 0xa0000000U);
    EVT_AT_SetCam(3000, KHIN_RYO, KHIN_RYO, 0, 0, 0);
    EVT_AT_SetVoice(row.voices[0], 1, 0);
    EVT_AT_SetMot(KHIN_RYO, 0xf022, 0, 1, 0x80000000U, 130);
    EVT_AT_SetCam(3010, KHIN_RYO, KHIN_RYO, 0, 0, 130);
    const std::uint8_t random = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(3)));
    EVT_AT_SetVoice(row.voices[random == 0 ? 1 : random == 1 ? 2 : 3], 1, 130);
    EVT_AT_SetPoint(KHIN_RYO, row.character, 5, 1, 0, 130, 0, 0x20000000U);
    EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 130, 0, 0x20000000U);
    EVT_AT_SetMot(row.character, khinMotions[row.motion][1], 0, 1, 0x80000000U, 180);
    EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 180);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, 180);
    EVT_AT_SetMot(KHIN_RYO, 0x2b87, 110, 1, 0x40000000U, 180);
    EVT_AT_SetVoice(row.voices[4], 1, 180);
    EVT_AT_SetPoint(KHIN_RYO, row.character, 5, 1, 0, 180, 0, 0x20000000U);
    EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 180, 0, 0x10000000U);
    EVT_AT_SetCam(3015, KHIN_RYO, KHIN_RYO, 0, 0, 180);
    EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 260);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, 260);
    EVT_AT_ObjectDisp_1(KHIN_HAND, 260, 0);
    EVT_AT_ObjectDisp_1(KHIN_RYO, 260, 1);
    EVT_AT_SetMot(row.character, khinMotions[row.motion][0], 0, 1, 0x40000000U, 260);
    EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 260, 0, 0x20000000U);
    EVT_AT_SetCam(3020, KHIN_HAND, KHIN_HAND, 0, 0, 260);
    EVT_AT_ObjectDisp_1(row.firstItem, 260, 0);
    HLib::Task *first = HLib::EnqueueTaskWithoutParameter(KhinGiveItemCallback, 4, 0x0b, static_cast<std::int32_t>(KHIN_TASK.name));
    HLib::SetupTimedTask(first, 260);
    std::int32_t end = 370;
    if (row.secondItem.name) {
        EVT_AT_SetCam(3015, KHIN_RYO, KHIN_RYO, 0, 0, 370);
        EVT_AT_ObjectDisp_1(KHIN_RYO, 370, 0);
        EVT_AT_ObjectDisp_1(KHIN_HAND, 370, 1);
        EVT_AT_ObjectDisp_1(row.firstItem, 370, 1);
        EVT_AT_SetMot(row.character, khinMotions[row.motion][1], 0, 1, 0x80000000U, 370);
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 370);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, 370);
        EVT_AT_SetMot(KHIN_RYO, 0x2b87, 110, 1, 0x40000000U, 370);
        EVT_AT_SetVoice(row.voices[6], 1, 370);
        EVT_AT_SetPoint(KHIN_RYO, row.character, 5, 1, 0, 370, 0, 0x20000000U);
        EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 370, 0, 0x10000000U);
        EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, 450);
        EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, 450);
        EVT_AT_ObjectDisp_1(KHIN_HAND, 450, 0);
        EVT_AT_ObjectDisp_1(KHIN_RYO, 450, 1);
        EVT_AT_SetMot(row.character, khinMotions[row.motion][0], 0, 1, 0x40000000U, 450);
        EVT_AT_SetPoint(row.character, KHIN_RYO, 5, 1, 0, 450, 0, 0x20000000U);
        EVT_AT_SetCam(3020, KHIN_HAND, KHIN_HAND, 0, 0, 450);
        EVT_AT_ObjectDisp_1(row.secondItem, 450, 0);
        HLib::Task *second = HLib::EnqueueTaskWithoutParameter(KhinGiveSecondItemCallback, 4, 0x0b, static_cast<std::int32_t>(KHIN_TASK.name));
        HLib::SetupTimedTask(second, 450);
        end = 560;
    }
    EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, end);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, 90, end);
    EVT_AT_SetMot(KHIN_RYO, 0x2b89, 0, 1, 0x40000000U, end);
    EVT_AT_SetMot(row.character, khinMotions[row.motion][0], 0, 1, 0x40000000U, end);
    EVT_AT_SetCam(3030, KHIN_RYO, KHIN_RYO, 0, 0, end);
    EVT_AT_ObjectDisp_1(KHIN_HAND, end, 1);
    EVT_AT_ObjectDisp_1(row.secondItem.name ? row.secondItem : row.firstItem, end, 1);
    EVT_AT_ObjectDisp_1(KHIN_RYO, end, 0);
    EVT_AT_ObjectDisp_1(row.character, end, 0);
    EVT_AT_SetVoice(row.voices[5], 1, end);
    EVT_AT_MenCtrl({.frames = 10, .targetAlpha = 255, .delay = static_cast<float>(end + 70)});
    EVT_AT_SetPos(KHIN_RYO, KHIN_RYO, {0, 0, 0}, end + 80);
    EVT_AT_SetAngY(KHIN_RYO, KHIN_RYO, -90, end + 80);
    work.state = 4;
    HLib::SetupTaskDelay(end + 80);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinPraise(KhinWork *work) {
    unsigned char response = (unsigned char)FTBL.GetRandomNumberInRange(3.0f);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    switch (response) {
    case 0:
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[1], 40, 1);
        break;
    case 1:
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[2], 40, 1);
        break;
    default:
        EVT_RepeatCall(KhinQueueMessage, (void *)work->row->voices[3], 40, 1);
        break;
    }
#else
    switch (response) {
    case 0:
        EVT_AT_SetVoice(work->row->voices[1], 130);
        break;
    case 1:
        EVT_AT_SetVoice(work->row->voices[2], 130);
        break;
    default:
        EVT_AT_SetVoice(work->row->voices[3], 130);
        break;
    }
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void KhinGiveItemCallback(void *data) {
    FTBL.AddInventoryItem(khinItems[khinSelector], 1, 1);
    FTBL.HLib_DestroyCurrentTask();
}
#else
void KhinGiveItemCallback(void *) {
    AddInventoryItem(khinItems[khinSelector], 1, 1);
    HLib::DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KhinGiveSecondItemCallback(void *data) {
    if (khinSelector == 18)
        FTBL.AddInventoryItem(0x1095, 1, 1);
    if (khinSelector == 20)
        FTBL.AddInventoryItem(0x1096, 1, 1);
    if (khinSelector == 21)
        FTBL.AddInventoryItem(0x1097, 1, 1);
    if (khinSelector == 19)
        FTBL.AddInventoryItem(0x1094, 1, 1);
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#else
void KhinGiveSecondItemCallback(void *) {
    if (khinSelector == 18)
        AddInventoryItem(0x1095, 1, 1);
    if (khinSelector == 20)
        AddInventoryItem(0x1096, 1, 1);
    if (khinSelector == 21)
        AddInventoryItem(0x1097, 1, 1);
    if (khinSelector == 19)
        AddInventoryItem(0x1094, 1, 1);
    HLib::DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
