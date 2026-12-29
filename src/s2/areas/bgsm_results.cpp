#include "s2/areas/area_bgsm.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/flag.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/motion_work.hpp"
#include "s2/map_control.hpp"
#include "s2/ui.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSayDice(void *data) {
    BgsmWork *work = data;
    int die = 0;
    do {
        switch (work->dice[die]) {
        case 1:
            BgsmAppendVoice(1, "026");
            break;
        case 2:
            BgsmAppendVoice(1, "027");
            break;
        case 3:
            BgsmAppendVoice(1, "028");
            break;
        case 4:
            BgsmAppendVoice(1, "029");
            break;
        case 5:
            BgsmAppendVoice(1, "030");
            break;
        case 6:
            BgsmAppendVoice(1, "031");
            break;
        }
        ++die;
    } while (die < 3);
    FTBL.HLib_SetCurrentTaskTo(BgsmJudgeCombination);
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmSayDice(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    static constexpr const char *voices[]{"026", "027", "028", "029", "030", "031"};
    for (std::uint8_t die : work.dice)
        if (die >= 1 && die <= 6)
            BgsmAppendVoice(1, voices[die - 1]);
    HLib::SetCurrentTaskTo(BgsmJudgeCombination);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(BgsmWaitVoice, 6, 0x0b, sizeof(BgsmVoiceWork), BGSM_TASK);
    BgsmVoiceWork *voice = static_cast<BgsmVoiceWork *>(HLib::GetTaskParameter(task));
    voice->parent = work.self;
    voice->delay = 8;
    voice->index = 0;
    voice->reserved10 = 0;
    voice->conversationFrames = 0;
    // This producer deliberately leaves the voice flags at +0x18 unwritten.
    bgsmVoices[bgsmVoiceCount][0] = 0;
    bgsmVoiceCount = 0;
    if (voice->parent)
        HLib::SetupTimedTask(voice->parent, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmJudgeCombination(void *data) {
    BgsmWork *work = data;
    if (work->dice[0] + work->dice[1] + work->dice[2] < 11)
        work->result = 8;
    else
        work->result = 16;
    if (work->dice[0] == work->dice[1] && work->dice[1] == work->dice[2] && (work->combinations & 1)) {
        work->result |= 1;
        work->pairFace = work->dice[1];
    }
    if ((work->dice[0] == work->dice[1] || work->dice[1] == work->dice[2] || work->dice[0] == work->dice[2]) && (work->combinations & 2)) {
        if (work->dice[0] == work->dice[1])
            work->pairFace = work->dice[0];
        else if (work->dice[1] == work->dice[2])
            work->pairFace = work->dice[1];
        else
            work->pairFace = work->dice[2];
        work->result |= 2;
    }
    if ((unsigned int)(work->dice[0] + work->dice[1] + work->dice[2]) - 10 < 2 && (work->combinations & 32))
        work->result |= 32;
    if (work->dice[0] != work->dice[1] && work->dice[1] != work->dice[2] && work->dice[0] != work->dice[2] &&
        work->dice[2] * 2 - work->dice[0] - work->dice[1] == 3 && (work->combinations & 4))
        work->result |= 4;
    FTBL.HLib_SetCurrentTaskTo(BgsmSayCombination);
}
#else
void BgsmJudgeCombination(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    const std::int32_t a = work.dice[0], b = work.dice[1], c = work.dice[2];
    const std::uint32_t sum = a + b + c;
    work.result = sum > 10 ? 16 : 8;
    if (a == b && b == c && (work.combinations & 1)) {
        work.result |= 1;
        work.pairFace = static_cast<std::int8_t>(b);
    }
    if ((a == b || b == c || a == c) && (work.combinations & 2)) {
        work.pairFace = static_cast<std::int8_t>(a == b ? a : (b == c ? b : c));
        work.result |= 2;
    }
    if (sum - 10 <= 1 && (work.combinations & 32))
        work.result |= 32;
    if (a != b && b != c && a != c && 2 * c - a - b == 3 && (work.combinations & 4))
        work.result |= 4;
    HLib::SetCurrentTaskTo(BgsmSayCombination);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSayCombination(void *data) {
    BgsmWork *work = data;
    if (work->result & 1) {
        BgsmAppendVoice(1, "033");
        EVT_AT_SetSound(1226, 10);
    } else if (work->result & 2)
        BgsmAppendVoice(1, "072");
    else if (work->result & 4)
        BgsmAppendVoice(1, "032");
    else if (work->result & 32)
        BgsmAppendVoice(1, "074");
    if (work->result & 8)
        BgsmAppendVoice(1, "034");
    else
        BgsmAppendVoice(1, "035");
    FTBL.HLib_SetCurrentTaskTo(BgsmJudge);
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmSayCombination(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    if (work.result & 1) {
        BgsmAppendVoice(1, "033");
        EVT_AT_SetSound(1226, 10);
    } else if (work.result & 2)
        BgsmAppendVoice(1, "072");
    else if (work.result & 4)
        BgsmAppendVoice(1, "032");
    else if (work.result & 32)
        BgsmAppendVoice(1, "074");
    BgsmAppendVoice(1, (work.result & 8) ? "034" : "035");
    HLib::SetCurrentTaskTo(BgsmJudge);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmJudge(void *data) {
    BgsmWork *work = data;
    EVT_AT_CharaDisp(SHEN_NAME4('D', 'I', 'C', '1'), 0, 1);
    EVT_AT_CharaDisp(SHEN_NAME4('D', 'I', 'C', '2'), 0, 1);
    EVT_AT_CharaDisp(SHEN_NAME4('D', 'I', 'C', '3'), 0, 1);
    EVT_AT_CharaDisp(BGSM_CASH, 0, 1);
    if (g_currentMap != BGSM_AREA)
        FTBL.EV_SetPlayerFlag(12, bgsmPlayedFlags[bgsmOpponentIndex], 1);
    EVT_AT_SetPoint(work->opponent, BGSM_RYO, 5, 3, 0, 0, 0, 0x20000000);
    EVT_AT_SetPoint(BGSM_RYO, work->opponent, 5, 3, 0, 0, 0, 0x20000000);
    if ((1 << (unsigned short)work->choice) & work->result) {
        switch ((unsigned short)work->choice) {
        case 0:
            if (work->chosenFace != -1) {
                if (work->chosenFace != work->dice[1])
                    goto inner_loss;
                FTBL.HLib_SetCurrentTaskTo(BgsmSpecificTriple);
            } else
                FTBL.HLib_SetCurrentTaskTo(BgsmTriple);
            break;
        case 2:
            FTBL.HLib_SetCurrentTaskTo(BgsmSequence);
            break;
        case 1:
            if (work->chosenFace == -1)
                return;
            if (work->chosenFace == work->pairFace) {
                FTBL.HLib_SetCurrentTaskTo(BgsmSpecificPair);
                return;
            }
        inner_loss:
            FTBL.HLib_SetCurrentTaskTo(BgsmLose);
            break;
        case 5:
            FTBL.HLib_SetCurrentTaskTo(BgsmMiddle);
            break;
        case 3:
        case 4:
            FTBL.HLib_SetCurrentTaskTo(BgsmNormalWin);
            break;
        }
    } else
        FTBL.HLib_SetCurrentTaskTo(BgsmLose);
}
#else
void BgsmJudge(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    for (shen_name die : BGSM_DICE)
        EV_DisableCharacterDisplay(die);
    EV_DisableCharacterDisplay(BGSM_CASH);
    if (g_currentMap.name != BGSM_AREA.name)
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, static_cast<std::int16_t>(BGSM_PLAYED_FLAGS[bgsmOpponentIndex]), 1);
    EventSetPoint point{.character = work.opponent,
        .target = BGSM_RYO,
        .targetBone = 5,
        .trackingMode = 3,
        .positionMode = 0,
        .duration = 0,
        .flags = 0x20000000U,
        .frame = 0,
        .cleanup = 0,
        .delay = 0};
    EVT_AT_SetPoint_Callback(&point);
    point.character = BGSM_RYO;
    point.target = work.opponent;
    EVT_AT_SetPoint_Callback(&point);
    if (!(work.result & (1U << (static_cast<std::uint16_t>(work.choice) & 31)))) {
        HLib::SetCurrentTaskTo(BgsmLose);
        return;
    }
    switch (work.choice) {
    case 0:
        if (work.chosenFace == -1)
            HLib::SetCurrentTaskTo(BgsmTriple);
        else
            HLib::SetCurrentTaskTo(work.chosenFace == work.dice[1] ? BgsmSpecificTriple : BgsmLose);
        break;
    case 1:
        if (work.chosenFace != -1)
            HLib::SetCurrentTaskTo(work.chosenFace == work.pairFace ? BgsmSpecificPair : BgsmLose);
        break;
    case 2:
        HLib::SetCurrentTaskTo(BgsmSequence);
        break;
    case 3:
    case 4:
        HLib::SetCurrentTaskTo(BgsmNormalWin);
        break;
    case 5:
        HLib::SetCurrentTaskTo(BgsmMiddle);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmTriple(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmLoseMotions), 0, 1, 0x50000000, 0);
    BgsmAppendVoice(1, "065");
    BgsmAppendVoice(1, "066");
    EVT_AT_SetSound(1225, 10);
    EVT_AT_SetSound(1226, 40);
    EVT_AT_SetSound(347, 50);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 30, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmTriple(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_LOSE_MOTIONS[bgsmOpponentPose]);
    BgsmAppendVoice(1, "065");
    BgsmAppendVoice(1, "066");
    EVT_AT_SetSound(1225, 10);
    EVT_AT_SetSound(1226, 40);
    EVT_AT_SetSound(347, 50);
    AddThisToCashOrSegaCoins(30 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSpecificTriple(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmLoseMotions), 0, 1, 0x50000000, 0);
    if (FTBL.shenGetRandomInt32(2))
        BgsmAppendVoice(1, "069");
    else
        BgsmAppendVoice(1, "070");
    BgsmAppendVoice(1, "071");
    EVT_AT_SetSound(1225, 20);
    EVT_AT_SetSound(1225, 40);
    EVT_AT_SetSound(346, 40);
    EVT_AT_SetFaceLooks(work->opponent, 2, 16, 1, 0);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 200, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmSpecificTriple(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_LOSE_MOTIONS[bgsmOpponentPose]);
    BgsmAppendVoice(1, shenGetRandomInt32(2) ? "069" : "070");
    BgsmAppendVoice(1, "071");
    EVT_AT_SetSound(1225, 20);
    EVT_AT_SetSound(1225, 40);
    EVT_AT_SetSound(346, 40);
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Difficulty, 16, 1);
    AddThisToCashOrSegaCoins(200 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSequence(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmHappyMotions), 0, 1, 0x50000000, 0);
    if (FTBL.shenGetRandomInt32(2))
        BgsmAppendVoice(1, "036");
    else
        BgsmAppendVoice(1, "037");
    EVT_AT_SetSound(1225, 20);
    EVT_AT_SetFaceLooks(work->opponent, 10, 16, 1, 0);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 8, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmSequence(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_HAPPY_MOTIONS[bgsmOpponentPose]);
    BgsmAppendVoice(1, shenGetRandomInt32(2) ? "036" : "037");
    EVT_AT_SetSound(1225, 20);
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Pitiable, 16, 1);
    AddThisToCashOrSegaCoins(8 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmMiddle(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmLoseMotions), 0, 1, 0x50000000, 0);
    EVT_AT_SetSound(1225, 20);
    if (FTBL.shenGetRandomInt32(2))
        BgsmAppendVoice(1, "067");
    else
        BgsmAppendVoice(1, "068");
    EVT_AT_SetFaceLooks(work->opponent, 10, 16, 1, 0);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 4, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmMiddle(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_LOSE_MOTIONS[bgsmOpponentPose]);
    EVT_AT_SetSound(1225, 20);
    BgsmAppendVoice(1, shenGetRandomInt32(2) ? "067" : "068");
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Pitiable, 16, 1);
    AddThisToCashOrSegaCoins(4 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSpecificPair(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmLoseMotions), 0, 1, 0x50000000, 0);
    if (FTBL.shenGetRandomInt32(2))
        BgsmAppendVoice(1, "038");
    else
        BgsmAppendVoice(1, "039");
    BgsmAppendVoice(1, "040");
    EVT_AT_SetFaceLooks(work->opponent, 10, 16, 1, 0);
    EVT_AT_SetSound(1226, 10);
    EVT_AT_SetSound(1225, 20);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 12, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmSpecificPair(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_LOSE_MOTIONS[bgsmOpponentPose]);
    BgsmAppendVoice(1, shenGetRandomInt32(2) ? "038" : "039");
    BgsmAppendVoice(1, "040");
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Pitiable, 16, 1);
    EVT_AT_SetSound(1226, 10);
    EVT_AT_SetSound(1225, 20);
    AddThisToCashOrSegaCoins(12 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmNormalWin(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmLoseMotions), 0, 1, 0x50000000, 0);
    EVT_AT_SetFaceLooks(work->opponent, 10, 16, 1, 0);
    switch (FTBL.shenGetRandomInt32(5)) {
    case 0:
        BgsmAppendVoice(1, "041");
        break;
    case 1:
        BgsmAppendVoice(1, "042");
        break;
    case 2:
        BgsmAppendVoice(1, "043");
        break;
    case 3:
        BgsmAppendVoice(1, "044");
        break;
    case 4:
        BgsmAppendVoice(1, "045");
        break;
    }
    EVT_AT_SetSound(1225, 10);
    FTBL.AddThisToCashOrSegaCoins(work->wager * 2, MONEY_CASH);
    FTBL.HLib_SetCurrentTaskTo(BgsmWin);
    BgsmCheckTime();
    BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmNormalWin(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    BgsmMotion(work.opponent, BGSM_LOSE_MOTIONS[bgsmOpponentPose]);
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Pitiable, 16, 1);
    static constexpr const char *voices[]{"041", "042", "043", "044", "045"};
    BgsmAppendVoice(1, voices[shenGetRandomInt32(5)]);
    EVT_AT_SetSound(1225, 10);
    AddThisToCashOrSegaCoins(2 * work.wager, ECashOrCoins::Cash2);
    HLib::SetCurrentTaskTo(shenGetMinutesUntilNextFrameMinute() ? BgsmWin : BgsmSleep);
    BgsmQueueVoices(work.self);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmWin(void *data) {
    BgsmWork *work = data;
    if (FTBL.GetShouldRenderIcons(0))
        return;
    switch (FTBL.shenGetRandomInt32(3)) {
    case 0:
        BgsmAppendVoice(1, "050");
        break;
    case 1:
        BgsmAppendVoice(1, "051");
        break;
    case 2:
        BgsmAppendVoice(1, "052");
        break;
    }
    if (bgsmStartingCash > FTBL.GetPlayerStat(2)) {
        if (FTBL.shenGetRandomInt32(2))
            BgsmAppendVoice(1, "055");
        else
            BgsmAppendVoice(1, "056");
    }
    if (bgsmStartingCash < FTBL.GetPlayerStat(2)) {
        if (FTBL.shenGetRandomInt32(2))
            BgsmAppendVoice(1, "053");
        else
            BgsmAppendVoice(1, "054");
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    BgsmCheckMoney(work);
    BgsmQueueVoices(work->self, 8, 0x20000000, 0);
#else
    if (BgsmCheckMoney(work))
        BgsmQueueVoices(work->self, 8, 0, 0);
    else
        BgsmQueueVoices(work->self, 8, 0x20000000, 0);
#endif
}
#else
void BgsmWin(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    if (GetShouldRenderIcons(RenderIconSlot::Any))
        return;
    static constexpr const char *voices[]{"050", "051", "052"};
    BgsmAppendVoice(1, voices[shenGetRandomInt32(3)]);
    if (bgsmStartingCash > static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)))
        BgsmAppendVoice(1, shenGetRandomInt32(2) ? "055" : "056");
    if (bgsmStartingCash < static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)))
        BgsmAppendVoice(1, shenGetRandomInt32(2) ? "053" : "054");
    const bool insufficient = BgsmCheckMoney(work);
    BgsmQueueVoices(work.self, insufficient ? 0 : 0x20000000U);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmLose(void *data) {
    BgsmWork *work = data;
    EVT_AT_SetCam(4600, BGSM_BASE, BGSM_BASE, 0, 0, 0);
    EVT_AT_SetFaceLooks(work->opponent, 3, 16, 1, 0);
    switch (FTBL.shenGetRandomInt32(4)) {
    case 0:
        BgsmAppendVoice(1, "046");
        break;
    case 1:
        BgsmAppendVoice(1, "047");
        break;
    case 2:
        BgsmAppendVoice(1, "048");
        break;
    case 3:
        BgsmAppendVoice(1, "049");
        break;
    }
    if (!BgsmCheckTime()) {
        switch (FTBL.shenGetRandomInt32(3)) {
        case 0:
            BgsmAppendVoice(1, "050");
            break;
        case 1:
            BgsmAppendVoice(1, "051");
            break;
        case 2:
            BgsmAppendVoice(1, "052");
            break;
        }
        if (bgsmStartingCash > FTBL.GetPlayerStat(2)) {
            if (FTBL.shenGetRandomInt32(2))
                BgsmAppendVoice(1, "059");
            else
                BgsmAppendVoice(1, "060");
        }
        if (bgsmStartingCash < FTBL.GetPlayerStat(2)) {
            if (FTBL.shenGetRandomInt32(2))
                BgsmAppendVoice(1, "057");
            else
                BgsmAppendVoice(1, "058");
        }
        EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmHappyMotions), 0, 1, 0x50000000, 0);
        EVT_AT_SetSound(1702, 10);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        BgsmCheckMoney(work);
        BgsmQueueVoices(work->self, 8, 0x20000000, 0);
#else
        if (BgsmCheckMoney(work))
            BgsmQueueVoices(work->self, 8, 0, 0);
        else
            BgsmQueueVoices(work->self, 8, 0x20000000, 0);
#endif
    } else
        BgsmQueueVoices(work->self, 8, 0, 0);
}
#else
void BgsmLose(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmCamera(4600);
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(work.opponent), FacialExpressionId::Smile, 16, 1);
    static constexpr const char *lossVoices[]{"046", "047", "048", "049"};
    BgsmAppendVoice(1, lossVoices[shenGetRandomInt32(4)]);
    if (!shenGetMinutesUntilNextFrameMinute()) {
        HLib::SetCurrentTaskTo(BgsmSleep);
        BgsmQueueVoices(work.self);
        return;
    }
    static constexpr const char *voices[]{"050", "051", "052"};
    BgsmAppendVoice(1, voices[shenGetRandomInt32(3)]);
    if (bgsmStartingCash > static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)))
        BgsmAppendVoice(1, shenGetRandomInt32(2) ? "059" : "060");
    if (bgsmStartingCash < static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)))
        BgsmAppendVoice(1, shenGetRandomInt32(2) ? "057" : "058");
    BgsmMotion(work.opponent, BGSM_HAPPY_MOTIONS[bgsmOpponentPose]);
    EVT_AT_SetSound(1702, 10);
    const bool insufficient = BgsmCheckMoney(work);
    BgsmQueueVoices(work.self, insufficient ? 0 : 0x20000000U);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
