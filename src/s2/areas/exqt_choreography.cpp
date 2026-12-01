#include "s2/areas/area_exqt.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_dgct.hpp"
#include "s2/camera.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/player.hpp"
#include "s2/step_event.hpp"

namespace shenmue::s2::areas {
namespace {
void QueueCoinAttachment(bool release) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 11, sizeof(EventCling), EXQT_TASK);
    RegisterEventTask(task);
    EventCling &work = *static_cast<EventCling *>(HLib::GetTaskParameter(task));
    work.cleanup = 1;
    work.target = EXQT_COIN;
    if (release) {
        work.character = shen_name{0};
        work.mode = 1;
        work.delay = 120;
    } else {
        work.character = EXQT_RYO;
        work.bone = 14;
        work.position = exciteCoinPosition;
        work.rotation = exciteCoinRotation;
        work.mode = 0;
        work.delay = 60;
    }
}
} // namespace
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_CHOREOGRAPHY == 1
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void StartExciteIntro(void)
#else
void StartExciteIntro(int continued)
#endif
#else
void StartExciteIntro(bool continued)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const char *voice;
    int count = (continued & 1) ? 3 : 2;
    int base = (continued << 1) & 2;
    int choice = FTBL.shenGetRandomInt32(count) + base;
    switch (choice) {
    case 0:
        EVT_AT_SetVoice("0116A024", 1);
        break;
    case 1:
        EVT_AT_SetVoice("0116A029", 1);
        break;
    case 2:
        EVT_AT_SetVoice("0116A016", 1);
        break;
    case 3:
        EVT_AT_SetVoice("0116A017", 1);
        break;
    case 4:
        EVT_AT_SetVoice("0116A019", 1);
        break;
    }
#endif
cameras:
    EVT_AT_SetCam(8000, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(8010, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 100);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_KsIcon_Enqueue(0xffff, 74, 75, 0xffff, 300, 75, 2, 100);
#else
    if (continued & 1)
        EVT_AT_KsIcon_Enqueue(0xffff, 37, EXQT_CHOICE_CONTINUE_DECLINE, 0xffff, 300, EXQT_CHOICE_CONTINUE_DECLINE, 2, 100);
    else
        EVT_AT_KsIcon_Enqueue(0xffff, EXQT_CHOICE_START, EXQT_CHOICE_DECLINE, 0xffff, 300, EXQT_CHOICE_DECLINE, 2, 100);
#endif
#else
    const char *voices[]{"0116A024", "0116A029", "0116A016", "0116A017", "0116A019"}; // @text 0116A024 EN: "It's $5." | JA: "１回５ドルか…" ; 0116A029 EN: "Excite QTE.\n$5 for one play." | JA: "エキサイトＱＴＥ…\n１回５ドル…" ; 0116A016 EN: "Should I continue?" | JA: "どうしようか…" ; 0116A017 EN: "I'll play some more." | JA: "もう少し遊ぶか。" ; 0116A019 EN: "I guess I'll continue." | JA: "続けてみるか。"
    const std::int32_t choice = shenGetRandomInt32(continued ? 3 : 2) + (continued ? 2 : 0);
    if (choice >= 0 && choice < 5)
        EVT_AT_SetVoice(voices[choice], 1, 1);
    EVT_AT_SetCam(8000, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(8010, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 100);
    HLib::Task *task = HLib::EnqueueTaskWithParameter(EVT_AT_KsIcon_Callback, 6, 11, sizeof(EventChoiceIcon), EXQT_TASK);
    RegisterEventTask(task);
    EventChoiceIcon &work = *static_cast<EventChoiceIcon *>(HLib::GetTaskParameter(task));
    work.cleanup = 1;
    work.choices[0] = -1;
    work.choices[1] = continued ? 37 : 36;
    work.choices[2] = continued ? 34 : 23;
    work.choices[3] = -1;
    work.timeout = 300;
    work.defaultChoice = continued ? 34 : 23;
    work.mode = 2;
    work.delay = 100;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void StartExcitePaidIntro(void)
#else
void StartExcitePaidIntro(int continued)
#endif
#else
void StartExcitePaidIntro(bool continued)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const char *voice;
    int choice;
#endif
    EVT_AT_SetCam(8020, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(9030, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 117);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {
        int base = (continued & 1) ? 3 : 0;
        choice = FTBL.shenGetRandomInt32((continued & 1) ? 2 : 3) + base;
    }
    switch (choice) {
    case 0:
        EVT_AT_SetVoice("0116A003", 1);
        break;
    case 1:
        EVT_AT_SetVoice("0116A004", 1);
        break;
    case 2:
        EVT_AT_SetVoice("0116A005", 1);
        break;
    case 3:
        EVT_AT_SetVoice("0116A017", 1);
        break;
    case 4:
        EVT_AT_SetVoice("0116A018", 1);
        break;
    }
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
motion:
#endif
    EVT_AT_SetMot(EXQT_RYO, 5249, 0.0f, 1.0f, 0x80000000U, -1);
    EVT_AT_SetMot(EXQT_RYO, 5251, 10.0f, 1.0f, 0x40000000U, 117);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Queue_EVT_AT_CtrlHandUp_1(EXQT_RYO, 0, exciteCoinHandPose, 1, 1);
    Queue_EVT_AT_Cling(EXQT_COIN, EXQT_RYO, 14, &exciteCoinPosition, &exciteCoinRotation, 60, 0);
    Queue_EVT_AT_Cling(EXQT_COIN, 0, 0, 0, 0, 120, 1);
    EVT_AT_SetPos(EXQT_COIN, EXQT_INVALID, 1000.0f, 1000.0f, 1000.0f, 121);
    EVT_AT_SetAngY(EXQT_COIN, EXQT_INVALID, 0.0f, 121);
#endif
    EVT_AT_StartMoneyCount(-5, EXQT_MONEY_DELAY);
    EVT_AT_SetSound(381, 55);
    EVT_AT_SetSound(380, 125);
#else
    EVT_AT_SetCam(8020, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(9030, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 117);
    const char *voices[]{"0116A003", "0116A004", "0116A005", "0116A017", "0116A018"}; // @text 0116A003 EN: "I'll try it." | JA: "やってみるか。" ; 0116A004 EN: "I guess I'll play." | JA: "遊んでいくか。" ; 0116A005 EN: "I'll have some fun." | JA: "遊んでみるか。" ; 0116A017 EN: "I'll play some more." | JA: "もう少し遊ぶか。" ; 0116A018 EN: "I'll try again." | JA: "もう１回やってみるか。"
    const std::int32_t choice = shenGetRandomInt32(continued ? 2 : 3) + (continued ? 3 : 0);
    if (choice >= 0 && choice < 5)
        EVT_AT_SetVoice(voices[choice], 1, 1);
    EVT_AT_SetMot(EXQT_RYO, 5249, 0, 1, 0x80000000U, -1);
    EVT_AT_SetMot(EXQT_RYO, 5251, 10, 1, 0x40000000U, 117);
    Queue_EVT_AT_CtrlHandUp_1(EXQT_RYO, 0, reinterpret_cast<std::byte *>(exciteCoinHandPose), 1, 1);
    QueueCoinAttachment(false);
    QueueCoinAttachment(true);
    EVT_AT_SetPos(EXQT_COIN, EXQT_INVALID, {1000, 1000, 1000}, 121);
    EVT_AT_SetAngY(EXQT_COIN, EXQT_INVALID, 0, 121);
    PATI_StartMoneyCount(static_cast<std::uint32_t>(-5), 120);
    EVT_AT_SetSound(381, 55);
    EVT_AT_SetSound(380, 125);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void StartExciteFreeIntro(void)
#else
void StartExciteFreeIntro()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_AT_SetCam(9030, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 0);
    EVT_AT_SetMot(EXQT_RYO, 5251, 10.0f, 1.0f, 0x40000000U, 0);
#else
    EventSetCamera camera{.cleanup = 0, .camera = 9030, .eye = EXQT_MACHINE, .target = EXQT_MACHINE, .context = 0, .angle = 0, .delay = 0};
    EVT_AT_SetCam_Callback(&camera);
    camCtrlDisableFilmBars();
    EventSetMotion motion{.cleanup = 0, .character = EXQT_RYO, .animation = 5251, .frame = 10, .speed = 1, .flags = 0x40000000U, .delay = 0};
    EVT_AT_SetMot_Callback(&motion);
    GetMotionFrameCount(5251);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void ExciteLostLife(int finalLife)
#else
void ExciteLostLife(bool finalLife)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    register int zero __asm__("r10") = 0;
    if (finalLife) {
        EVT_AT_SetCam(7055, EXQT_MACHINE, EXQT_MACHINE, 0, zero, -1);
        EVT_AT_SetMot(EXQT_RYO, 5252, 0.0f, 1.0f, 0x80000000U, -1);
    } else {
        EVT_AT_SetCam(8050, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
        EVT_AT_CharaDisp(EXQT_MACHINE, 0, 1);
        EVT_AT_CharaDisp(EXQT_MACHINE, 55, 0);
    }
    switch (FTBL.shenGetRandomInt32(EXQT_LOSS_VOICE_COUNT)) {
    case 0:
        EVT_AT_SetVoice("0116A012", zero);
        break;
    case 1:
        EVT_AT_SetVoice("0116A013", zero);
        break;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 2:
        EVT_AT_SetVoice("0116A031", zero);
        break;
#endif
    }
#else
    if (finalLife) {
        EVT_AT_SetCam(7055, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
        EVT_AT_SetMot(EXQT_RYO, 5252, 0, 1, 0x80000000U, -1);
    } else {
        EVT_AT_SetCam(8050, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
        EV_DisableCharacterDisplay(EXQT_MACHINE);
        EVT_AT_ObjectDisp_1(EXQT_MACHINE, 55, 0);
    }
    const char *voices[]{"0116A012", "0116A013", "0116A031"}; // @text 0116A012 EN: " " | JA: "あっ…" ; 0116A013 EN: "Damn!" | JA: "くそっ…" ; 0116A031 EN: " " | JA: "くっ…"
    const std::int32_t choice = shenGetRandomInt32(3);
    if (choice >= 0 && choice < 3)
        EVT_AT_SetVoice(voices[choice], 1, 0);
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_EXQT_CHOREOGRAPHY == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void ExciteHighScoreReaction(void)
#else
void ExciteHighScoreReaction()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_AT_SetCam(7060, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(7065, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 30);
    EVT_AT_SetMot(EXQT_RYO, 5250, 0.0f, 1.0f, 0x80000000U, -1);
#else
    EVT_AT_SetCam(7060, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(7065, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 30);
    EVT_AT_SetMot(EXQT_RYO, 5250, 0, 1, 0x80000000U, -1);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ExciteFinishedReaction(void)
#else
void ExciteFinishedReaction(int score, int best)
#endif
#else
void ExciteFinishedReaction(std::int32_t score, std::int32_t best)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int zero = 0;
#else
    register int zero __asm__("r10") = 0;
    const char *voice;
#endif
    EVT_AT_SetCam(8070, EXQT_MACHINE, EXQT_MACHINE, 0, zero, -1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetPlayerFlag(11, 1014)) {
        if (score >= best && score >= 50000)
            EVT_AT_SetVoice("0116A035", 1);
        else if (score >= best || score >= 50000)
            EVT_AT_SetVoice("0116A014", 1);
        else
            EVT_AT_SetVoice("0116A015", 1);
    } else {
#endif
        switch (FTBL.shenGetRandomInt32(2)) {
        case 0:
            EVT_AT_SetVoice("0116A014", zero);
            break;
        case 1:
            EVT_AT_SetVoice("0116A015", zero);
            break;
        }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
#endif
#else
    EVT_AT_SetCam(8070, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1014)) {
        const std::int32_t choice = shenGetRandomInt32(2);
        if (choice == 0)
            EVT_AT_SetVoice("0116A014", 1, 0); // @text EN: "It's over." | JA: "終わったか…"
        else if (choice == 1)
            EVT_AT_SetVoice("0116A015", 1, 0); // @text EN: "It's over already." | JA: "もう終わりか…"
    } else if (score < best && score < 50000)
        EVT_AT_SetVoice("0116A015", 1, 1); // @text EN: "It's over already." | JA: "もう終わりか…"
    else if (score >= best && score >= 50000)
        EVT_AT_SetVoice("0116A035", 1, 1); // @text EN: "It felt good." | JA: "手ごたえあったな。"
    else
        EVT_AT_SetVoice("0116A014", 1, 1); // @text EN: "It's over." | JA: "終わったか…"
#endif
}

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void StartGameCenterIntro() {
    EVT_AT_SetCam(7000, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(7010, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 100);
}
void StartGameCenterPaidIntro() {
    EVT_AT_SetCam(7020, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    EVT_AT_SetCam(7030, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 125);
    EVT_AT_SetCam(7040, EXQT_MACHINE, EXQT_MACHINE, 0, 0, 155);
    EVT_AT_SetMot(EXQT_RYO, 5249, 0, 1, 0x80000000U, -1);
    EVT_AT_SetMot(EXQT_RYO, 5251, 0, 1, 0x80000000U, 125);
    PATI_StartMoneyCount(static_cast<std::uint32_t>(-100), 10);
}
void GameCenterLostLife(bool finalLife) {
    EVT_AT_SetCam(finalLife ? 7055 : 7050, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
    if (finalLife)
        EVT_AT_SetMot(EXQT_RYO, 5252, 0, 1, 0x80000000U, -1);
}
void FinishGameCenterQte() {
    EVT_AT_SetCam(7070, EXQT_MACHINE, EXQT_MACHINE, 0, 0, -1);
}
} // namespace shenmue::s2::areas

#endif
