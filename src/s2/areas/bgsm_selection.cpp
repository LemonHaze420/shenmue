#include "s2/areas/area_bgsm.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/conversation.hpp"
#include "s2/game_runtime.hpp"
#include "s2/scene_data.hpp"
#include "s2/input.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <cstring>
#include <cmath>
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSelectSet(void *data) {
    BgsmWork *work = data;
    Vector3 position = {-.01f, .064f, .075f};
    Vector3i rotation = {0, 36864, 36864};
    HLibTask *task;
    BgsmSelectionWork *selection;
    EVT_AT_CharaDisp(BGSM_CASH, 0, 0);
    Queue_EVT_AT_Cling(BGSM_CASH, BGSM_HAND_BASE, 14, &position, &rotation, 0, 0);
    task = FTBL.HLib_EnqueueTaskWithParameter(BgsmSelectMove, 4, 11, sizeof(BgsmSelectionWork), BGSM_TASK);
    selection = FTBL.HLib_GetTaskParameter(task);
    selection->index = 0;
    selection->requested = 0;
#if defined(SHENMUE_TARGET_S2_DC_US)
    selection->state = 0;
    selection->board = work->board;
#elif defined(SHENMUE_TARGET_S2_DC_EU)
    selection->state = 2;
    selection->board = work->board;
#else
    selection->state = 2;
#endif
    work->selection = task;
    work->elapsed = 0;
    FTBL.CheckHelpIcon(1, 0, 0);
    FTBL.CheckHelpIcon(32, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#else
    EVT_AT_SetMot(work->opponent, *(bgsmOpponentPose + bgsmTalkMotions), 0, 1, 0x40000000, 0);
#endif
    Queue_EVT_AT_CtrlHandUp_1(BGSM_HAND, 0, bgsmBetHand, 0, 0);
    EVT_AT_SetPos(BGSM_HAND_BASE, bgsmSpots[selection->index], 0, 0, 0, 0);
    EVT_AT_SetAng(BGSM_HAND_BASE, bgsmSpots[selection->index], 0, 30, 0, 0);
    EVT_AT_SetPos(BGSM_CAMERA_BASE, BGSM_HAND_BASE, 0, 0, 0, 0);
    EVT_AT_SetAng(BGSM_CAMERA_BASE, BGSM_HAND_BASE, 0, 0, 0, 0);
    EVT_AT_CharaDisp(BGSM_RYO, 0, 1);
    EVT_AT_CharaDisp(BGSM_HAND, 0, 0);
    EVT_AT_SetCam(4400, BGSM_CAMERA_BASE, BGSM_CAMERA_BASE, 0, 0, 0);
    FTBL.HLib_SetCurrentTaskTo(BgsmSelectBet);
}
#else
void BgsmSelectSet(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    EV_EnableCharacterDisplay(BGSM_CASH);
    EventCling cling{.cleanup = 0,
        .target = BGSM_CASH,
        .character = BGSM_HAND_BASE,
        .bone = 14,
        .position = {-.01f, .064f, .075f},
        .rotation = {0, 36864, 36864},
        .mode = 0,
        .delay = 0};
    EVT_AT_Cling(&cling);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(BgsmSelectMove, 4, 0x0b, sizeof(BgsmSelectionWork), BGSM_TASK);
    BgsmSelectionWork *selection = static_cast<BgsmSelectionWork *>(HLib::GetTaskParameter(task));
    selection->index = 0;
    selection->requested = 0;
    selection->state = 2;
    selection->board = work.board;
    work.selection = task;
    work.elapsed = 0;
    CheckHelpIcon(1, 0, CheckHelpIconOp::Set);
    CheckHelpIcon(32, 0, CheckHelpIconOp::Set);
    BgsmMotion(work.opponent, BGSM_TALK_MOTIONS[bgsmOpponentPose], 0x40000000U);
    BgsmHand(BGSM_HAND, bgsmBetHand, 0);
    BgsmPosition(BGSM_HAND_BASE, BGSM_SPOTS[selection->index], {});
    BgsmRawAngle(BGSM_HAND_BASE, BGSM_SPOTS[selection->index], {0, 5461, 0});
    BgsmPosition(BGSM_CAMERA_BASE, BGSM_HAND_BASE, {});
    BgsmRawAngle(BGSM_CAMERA_BASE, BGSM_HAND_BASE, {});
    EV_DisableCharacterDisplay(BGSM_RYO);
    EV_EnableCharacterDisplay(BGSM_HAND);
    BgsmCamera(4400, BGSM_CAMERA_BASE);
    HLib::SetCurrentTaskTo(BgsmSelectBet);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSelectBet(void *data) {
    BgsmWork *work = data;
    const BgsmChoice *tables[7] = {bgsmChoices0, bgsmChoices1, bgsmChoices2, bgsmChoices3, bgsmChoices4, bgsmChoices5, bgsmChoices6};
    BgsmSelectionWork *selection = FTBL.HLib_GetTaskParameter(work->selection);
    const BgsmChoice *choice = tables[work->board];
    int input;
    choice += selection->index;
    if (work->elapsed++ > 10800) {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
        FTBL.ctrlStopSubtitles();
#else
#endif
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.HLib_DestroyTaskInternal(work->selection);
        EVT_AT_SetCam(2017, BGSM_BASE, BGSM_BASE, 0, 0, 0);
        BgsmPlayVoice(0, "008", 0);
        EVT_AT_CharaDisp(BGSM_HAND, 0, 1);
        EVT_AT_CharaDisp(BGSM_RYO, 0, 0);
        EVT_AT_StartMoneyCount(work->wager, 40);
        FTBL.HLib_SetCurrentTaskTo(BgsmStop);
        FTBL.HLib_SetupTaskDelay(80);
        return;
    }
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'B', 'A'));
    input = FTBL.EVT_GetControllerInput(0, 1);
    switch (input) {
    case 0x1000:
        if (choice->up != -1) {
            selection->index = choice->up;
            selection->requested = -1;
            selection->state = 0;
        }
        return;
    case 0x2000:
        if (choice->down != -1) {
            selection->index = choice->down;
            selection->requested = -1;
            selection->state = 0;
        }
        return;
    case 0x4000:
        if (choice->left != -1) {
            selection->index = choice->left;
            selection->requested = -1;
            selection->state = 0;
        }
        return;
    case 0x8000:
        if (choice->right != -1) {
            selection->index = choice->right;
            selection->requested = -1;
            selection->state = 0;
        }
        return;
    case 0x400:
        if (selection->state != 2)
            return;
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
        FTBL.ctrlStopSubtitles();
#else
#endif
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.CheckHelpIcon(1, 0, 0);
        Queue_EVT_AT_CtrlHandUp_1(BGSM_HAND, 0, bgsmReleaseHand, 8, 0);
        Queue_EVT_AT_Cling(BGSM_CASH, 0, 0, 0, 0, 0, 1);
        if (FTBL.shenGetRandomInt32(2))
            BgsmAppendVoice(0, "006");
        else
            BgsmAppendVoice(0, "007");
        switch (FTBL.shenGetRandomInt32(3)) {
        case 0:
            BgsmAppendVoice(1, "021");
            break;
        case 1:
            BgsmAppendVoice(1, "022");
            break;
        case 2:
            BgsmAppendVoice(1, "023");
            break;
        }
        work->choice = choice->combination;
        work->chosenFace = choice->face;
        work->elapsed = 0;
        FTBL.HLib_EnqueueTaskWithoutParameter(BgsmFallMoney, 4, 11, SHEN_NAME4('m', 'o', 'n', 'y'));
        FTBL.HLib_DestroyTaskInternal(work->selection);
        FTBL.HLib_SetCurrentTaskTo(BgsmShakePot);
        BgsmQueueVoices(work->self, 8, 0x20000000, 0);
        return;
    default:
        return;
    }
}
#else
void BgsmSelectBet(void *data) {
    BgsmWork &work = *static_cast<BgsmWork *>(data);
    BgsmSelectionWork &selection = *static_cast<BgsmSelectionWork *>(HLib::GetTaskParameter(work.selection));
    const BgsmChoice &choice = BGSM_CHOICES[work.board][selection.index];
    if (work.elapsed++ > 10800) {
        ctrlStopSubtitles();
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        HLib::DestroyTaskInternal(work.selection);
        BgsmCamera(2017);
        BgsmPlayVoice(0, "008");
        EV_DisableCharacterDisplay(BGSM_HAND);
        EV_EnableCharacterDisplay(BGSM_RYO);
        HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_StartMoneyCount_Callback, 6, 0x0b, sizeof(EventMoneyCount), BGSM_TASK);
        RegisterEventTask(task);
        EventMoneyCount *cash = static_cast<EventMoneyCount *>(HLib::GetTaskParameter(task));
        cash->cleanup = 1;
        cash->cash = work.wager;
        cash->delay = 40;
        HLib::SetCurrentTaskTo(BgsmStop);
        HLib::SetupTaskDelay(80);
        return;
    }
    GetBattleDataConfig(0, BGSM_BATTLE_INPUT);
    const std::uint16_t input = static_cast<std::uint16_t>(EVT_GetControllerInput(0, INPUT_PRESSED));
    std::int8_t next;
    switch (input) {
    case 0x400:
        if (selection.state != 2)
            return;
        ctrlStopSubtitles();
        CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
        CheckHelpIcon(1, 0, CheckHelpIconOp::Set);
        BgsmHand(BGSM_HAND, bgsmReleaseHand, 8);
        {
            EventCling cling{.cleanup = 0, .target = BGSM_CASH, .character = {}, .bone = 0, .position = {}, .rotation = {}, .mode = 1, .delay = 0};
            EVT_AT_Cling(&cling);
        }
        BgsmAppendVoice(0, shenGetRandomInt32(2) ? "006" : "007");
        {
            static constexpr const char *voices[]{"021", "022", "023"};
            BgsmAppendVoice(1, voices[shenGetRandomInt32(3)]);
        }
        work.choice = choice.combination;
        work.chosenFace = choice.face;
        work.elapsed = 0;
        HLib::EnqueueTaskWithoutParameter(BgsmFallMoney, 4, 0x0b, static_cast<std::int32_t>(BGSM_MONEY_TASK.name));
        HLib::DestroyTaskInternal(work.selection);
        HLib::SetCurrentTaskTo(BgsmShakePot);
        BgsmQueueVoices(work.self, 0x20000000U);
        return;
    case 0x1000:
        next = choice.up;
        break;
    case 0x2000:
        next = choice.down;
        break;
    case 0x4000:
        next = choice.left;
        break;
    case 0x8000:
        next = choice.right;
        break;
    default:
        return;
    }
    if (next != -1) {
        selection.index = next;
        selection.state = 0;
        selection.requested = -1;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmFallMoney(void *data) {
    Vector3 position;
    Vector3i rotation;
    FTBL.AT_SetLocalBaseChara(BGSM_CASH, BGSM_BASE);
    FTBL.GetCharaPosition(BGSM_CASH, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(BGSM_CASH, &rotation, 0);
    rotation.x = BgsmEaseShort(rotation.x, 32768, .1f);
    rotation.z = BgsmEaseShort(rotation.z, 0, .1f);
    position.y -= .007f;
    if (position.y < .76f) {
        EVT_AT_SetSound(256, 0);
        position.y = .76f;
        FTBL.HLib_DestroyCurrentTask();
    }
    FTBL.EV_AT_SetPos(BGSM_CASH, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(BGSM_CASH, 0x38000000, &rotation, 0);
}
#else
void BgsmFallMoney(void *) {
    AT_SetLocalBaseChara(BGSM_CASH, BGSM_BASE);
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(BGSM_CASH, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    GetScenarioCharacterEulerAngles(BGSM_CASH, &rotation, EventTransformFlags::Local);
    rotation.x = static_cast<std::int32_t>((static_cast<std::uint16_t>(rotation.x) + 32768) * 0.1 + 32768);
    rotation.z = static_cast<std::int32_t>(static_cast<std::int16_t>(rotation.z) * 0.1);
    position.y -= .007f;
    if (position.y < .76f) {
        Loop3DSoundEffect(0x100);
        position.y = .76f;
        HLib::DestroyCurrentTask();
    }
    EV_AT_SetPos(BGSM_CASH, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(BGSM_CASH, EventTransformFlags::AllAxes, rotation);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int BgsmEaseShort(int from, int to, float amount) {
    return (short)((short)(from - to) * amount + to);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSelectMove(void *data) {
    BgsmSelectionWork *work = data;
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
    Vector3 position, target;
#else
#endif
    switch (work->state) {
#if defined(SHENMUE_TARGET_S2_DC_US)
    case 0: {
        const BgsmChoice *tables[7] = {bgsmChoices0, bgsmChoices1, bgsmChoices2, bgsmChoices3, bgsmChoices4, bgsmChoices5, bgsmChoices6};
        const BgsmChoice *choice = tables[work->board];
        char message[16], number[2];
        choice += work->index;
        strcpy(message, bgsmChoiceDescriptions[choice->combination]);
        if (choice->face != -1) {
            if (choice->combination == 0)
                strcpy(message, bgsmChoiceDescriptions[7]);
            else
                strcpy(message, bgsmChoiceDescriptions[6]);
            number[0] = choice->face + '0';
            number[1] = 0;
            strcat(message, number);
        }
        FTBL.ctrlStopSubtitles();
        FTBL.dbgPrintEventMessage(message);
        ++work->state;
        break;
    }
#elif defined(SHENMUE_TARGET_S2_DC_EU)
    case 0: {
        const BgsmChoice *tables[7] = {bgsmChoices0, bgsmChoices1, bgsmChoices2, bgsmChoices3, bgsmChoices4, bgsmChoices5, bgsmChoices6};
        const BgsmChoice *choice = tables[work->board];
        char message[32];
        choice += work->index;
        if (choice->face != -1) {
            short length;
            if (choice->combination == 0)
                strcpy(message, bgsmChoiceDescriptions[7]);
            else
                strcpy(message, bgsmChoiceDescriptions[6]);
            length = strlen(message);
            FTBL.DebugLogToFileRemoved("%d\n", length);
            message[length] = choice->face + '0';
            message[length + 1] = 0;
        } else
            strcpy(message, bgsmChoiceDescriptions[choice->combination]);
        FTBL.ctrlStopSubtitles();
        FTBL.dbgPrintEventMessage(message);
        ++work->state;
        break;
    }
#else
    case 0:
        ++work->state;
        break;
#endif
    case 1: {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#else
        Vector3 position, target;
#endif
        FTBL.GetCharaPosition(BGSM_HAND_BASE, -1, &position, 0x40000000);
        FTBL.GetCharaPosition(bgsmSpots[work->index], -1, &target, 0x40000000);
        position.y = target.y;
        if (FTBL.CalculatePlanarDistanceBetweenPoints(&position, &target) > .01f) {
            position.x += (target.x - position.x) * .3f;
            position.z += (target.z - position.z) * .3f;
            FTBL.EV_AT_SetPos(BGSM_HAND_BASE, 0x78000000, &position);
        } else
            ++work->state;
        EVT_AT_SetPos(BGSM_CAMERA_BASE, BGSM_HAND_BASE, 0, 0, 0, 0);
        break;
    }
    }
}
#else
void BgsmSelectMove(void *data) {
    BgsmSelectionWork &work = *static_cast<BgsmSelectionWork *>(data);
    if (work.state) {
        if (work.state != 1)
            return;
        Vector3 position, target;
        EV_GetCharaPosition(BGSM_HAND_BASE, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        EV_GetCharaPosition(BGSM_SPOTS[work.index], CHARACTER_TRANSLATION_ROOT, &target, EventTransformFlags::World);
        position.y = target.y;
        const float dx = position.x - target.x, dz = position.z - target.z;
        if (std::sqrt(dx * dx + dz * dz) <= .01f)
            ++work.state;
        else {
            position.x += (target.x - position.x) * .3f;
            position.z += (target.z - position.z) * .3f;
            EV_AT_SetPos(BGSM_HAND_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        }
        BgsmPosition(BGSM_CAMERA_BASE, BGSM_HAND_BASE, {});
        return;
    }
    const BgsmChoice &choice = BGSM_CHOICES[work.board][work.index];
    if (choice.face == -1) {
        const std::string_view label = GetLocalizedSceneText(BGSM_LABELS[choice.combination]);
        std::strcpy(bgsmMessage, label.empty() ? "" : label.data());
    } else {
        const std::string_view label = GetLocalizedSceneText(choice.combination ?
                "UIBOSYIDPO" :
                "UIBOSYIDWS"); // @text UIBOSYIDPO EN: "Yidian Pair of" | JA: "三～十" ; UIBOSYIDWS EN: "Yidian Wai Sik of" | JA: "三～十"
        std::strcpy(bgsmMessage, label.empty() ? "" : label.data());
        std::strcat(bgsmMessage, " ");
        const std::string_view number = GetLocalizedSceneText(BGSM_NUMBER_LABELS[choice.face]);
        std::strcat(bgsmMessage, number.empty() ? "" : number.data());
    }
    if (((ResetSceneTextLanguage() - 1) & 0xfffffffbU) != 0) {
        ctrlStopSubtitles();
        MapControlData *control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        SCEN_ShowEventMessage(control->scenarioTask, 0, bgsmMessage);
    }
    ++work.state;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
