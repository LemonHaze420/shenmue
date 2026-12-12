#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/author.hpp"
#include "s2/battle_qte.hpp"
#include "s2/character.hpp"
#include "s2/hand.hpp"
#include "s2/camera.hpp"
#include "s2/motion.hpp"
#include "s2/sk_event.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_PURSUIT)
int YcpaDoorInterruption(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    HLibTask *task;
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 290.899994f, 100.0f, 74.0999985f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.5f, 0.0f, 0.400000006f, 0);
#else
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 0, 1, 0);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 290.9f, 100, 74.1f, 0);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, 0.5f, 0, 0.4f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 286.899994f, 100.0f, 67.5999985f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('O', 'B', '4', '_'), 0xffffffffU, 286.0f, 100.0f, 67.4000015f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('O', 'B', '4', '_'), 0xffffffffU, 247.5f, 0);
#else
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 286.9f, 100, 67.6f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 0, 0);
    EVT_AT_SetPos(YCPA_OB4, 0xffffffff, 286, 100, 67.4f, 0);
    EVT_AT_SetAngY(YCPA_OB4, 0xffffffff, 247.5f, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9996, 0.0f, 1.0f, 0x60000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9989, 0.0f, 1.0f, 0x60000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10016, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('O', 'B', '4', '_'), 9986, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetCam(1700, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1701, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 180);
    QueueEventMessage("この前、おたくで買った＆冷蔵庫調子わるいんだけど…", 0, 60);
    QueueEventMessage("そ、それは申し訳ありません。＆すぐに取り替えさせて頂きます！", 60, 60);
    QueueEventMessage("もちろん、お代は頂きません！", 120, 60);
    QueueEventMessage("あらそう。じゃあ後で＆お願いしようかしら。", 180, 60);
    QueueEventMessage("はい！…ところでどのあたりが＆壊れたんでしょうか？", 240, 60);
    QueueEventMessage("そうね…色が気に入らないわね。", 300, 60);
    QueueEventMessage("色…ですか？", 360, 60);
    QueueEventMessage("私の部屋には、紫が似合うのよねぇ。", 420, 60);
    FTBL.EV_authSceneCtrl(0xfffffff8);
#if defined(YCPA_GAMEJAM_SUB)
#else
    FTBL.EV_authSceneCtrl(0xfffffff5);
#endif
    task = FTBL.HLib_GetCurrentTask();
#if defined(YCPA_GAMEJAM_SUB)
    QueueSkAuthorStart(task, SHEN_NAME4('D', 'N', 'S', 'T'), 0, 0, 540);
#else
    QueueSkAuthorStart(task, SHEN_NAME4('D', 'N', 'S', 'T'), YcpaAuthPursuitCallback, 0, 540);
#endif
#else
    EVT_AT_SetCam(1701, YCPA_YUAB, YCPA_YUAB, 0, 0, 320);
    EVT_AT_SetVoice("0235C014", 0);
    EVT_AT_SetVoice("0235G001", 120);
    EVT_AT_SetVoice("0235G002", 180);
    EVT_AT_SetVoice("0235G003", 240);
    EVT_AT_SetVoice("0235C015", 320);
    EVT_AT_SetVoice("0235G004", 420);
    EVT_AT_SetVoice("0235C016", 550);
    EVT_AT_SetVoice("0235G005", 630);
    EVT_AT_SetVoice("0235C017", 720);
    EVT_AT_SetVoice("0235G006", 820);
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(-11);
    QueueSkAuthorStart(FTBL.HLib_GetCurrentTask(), SHEN_NAME4('D', 'N', 'S', 'T'), YcpaAuthPursuitCallback, 0, 860);
#endif
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaDoorInterruption() {
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(RYO_)), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(RYO_)), 0, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(REN_)), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(REN_)), 0, 1, 0);
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 290.9f, .y = 100.0f, .z = 74.1f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .position = {.x = 0.5f, .y = 0.0f, .z = 0.4f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 286.9f, .y = 100.0f, .z = 67.6f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_OB4, .parent = YCPA_INVALID, .position = {.x = 286.0f, .y = 100.0f, .z = 67.4f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_OB4, .parent = YCPA_INVALID, .degrees = 247.5f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYOB, .parent = YCPA_RYO, .position = {.x = 0.0f, .y = 0.0f, .z = 0.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYOB, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUAB, .parent = YCPA_YUA, .position = {.x = 0.0f, .y = 0.0f, .z = 0.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUAB, .parent = YCPA_YUA, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_RYO,
            .animation = 9996,
            .frame = 0.0f,
            .speed = 1.0f,
            .flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9996);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_REN,
            .animation = 9989,
            .frame = 0.0f,
            .speed = 1.0f,
            .flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9989);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_YUA, .animation = 10016, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10016);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_OB4, .animation = 9986, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9986);
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 1700,
            .eye = YCPA_RYOB,
            .target = YCPA_RYOB,
            .context = 0,
            .reserved11 = {std::byte{0}, std::byte{0}, std::byte{0}},
            .angle = 0.0f,
            .delay = 0.0f};
        EVT_AT_SetCam_Callback(&cue);
    }
    camCtrlDisableFilmBars();
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1701;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 320.0f;
    }
    EVT_AT_SetVoice("0235C014", 0); // @text EN: "That fridge I bought here,\nit's not working right." | JA: "この前、おたくで買った\n冷蔵庫、調子わるいんだけど…"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 120.0f;
        std::memcpy(cue->voice, "0235G001", sizeof("0235G001"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 180.0f;
        std::memcpy(cue->voice, "0235G002", sizeof("0235G002"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 240.0f;
        std::memcpy(cue->voice, "0235G003", sizeof("0235G003"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 320.0f;
        std::memcpy(cue->voice, "0235C015", sizeof("0235C015"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 420.0f;
        std::memcpy(cue->voice, "0235G004", sizeof("0235G004"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 550.0f;
        std::memcpy(cue->voice, "0235C016", sizeof("0235C016"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 630.0f;
        std::memcpy(cue->voice, "0235G005", sizeof("0235G005"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 720.0f;
        std::memcpy(cue->voice, "0235C017", sizeof("0235C017"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 820.0f;
        std::memcpy(cue->voice, "0235G006", sizeof("0235G006"));
    }
    EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    QueueSkAuthorStart(HLib::GetCurrentTask(), SHEN_NAME(DNST), YcpaAuthPursuitCallback, nullptr, 860);
    return 0;
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_PURSUIT)
#if !defined(YCPA_GAMEJAM_SUB)
void YcpaAuthPursuitCallback(void *unused) {
    int frame = FTBL.EV_authSceneCtrl(-6);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int end = FTBL.EV_authSceneCtrl(-5);
    if (frame == end - 30)
        FTBL.SetShowQteFlagForButtonType(16, 24, 2);
#else
    if (frame == 540)
        FTBL.qteBattleUtil(3, 0, 0, 0, 0);
    else if (frame > 540) {
        int result = FTBL.qteBattleUtil(4, 0, 0, 0, 0);
        if (result) {
            if (result == 1)
                ycpaPursuitSucceeded = 1;
            else
                FTBL.EV_authSceneCtrl(-4);
#endif
    ycpaEvent = 10;
    ycpaPhase = 1;
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
}
#endif
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaAuthPursuitCallback(void *) {
    const std::int64_t frame = EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame);
    if (frame == 540) {
        qteBattleUtil(BattleQteMode::Start);
        return;
    }
    if (frame <= 540)
        return;
    const std::int64_t result = qteBattleUtil(BattleQteMode::GetResult);
    if (!result)
        return;
    if (result == 1)
        ycpaPursuitSucceeded = 1;
    else
        EV_authSceneCtrl(AuthSceneCtrl::RefreshAndEnqueue);
    ycpaEvent = 10;
    ycpaPhase = 1;
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_RETURN)
int YcpaRestartReturn(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    ycpaEvent = 11;
#else
    ycpaEvent = 12;
#endif
#else
    ycpaEvent = 12;
#endif
    ycpaPhase = 1;
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaStreetQteSuccess() {
    ycpaEvent = 12;
    ycpaPhase = 1;
    return 0;
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_RETURN)
int YcpaQueueReturn(void) {
    QueueSkAuthorStart(FTBL.HLib_GetCurrentTask(), SHEN_NAME4('N', 'F', 'O', 'K'), 0, 0, 0);
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaQueueReturn() {
    QueueSkAuthorStart(HLib::GetCurrentTask(), SHEN_NAME(NFOK), nullptr, nullptr, 0);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_PURSUIT)
#if !defined(YCPA_GAMEJAM_SUB)
int YcpaQueuePursuit(YcpaWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if ((FTBL.GetCurrentQteStatus() & 0xfff) == 16) {
        FTBL.EV_authSceneCtrl(-7);
        FTBL.EV_authSceneCtrl(-10);
#else
    FTBL.EV_authSceneCtrl(-8);
    FTBL.EV_authSceneCtrl(-11);
    if (ycpaPursuitSucceeded) {
#endif
        QueueSkAuthorStart(FTBL.HLib_GetCurrentTask(), SHEN_NAME4('D', 'N', 'O', 'K'), 0, 0, 0);
        work->finished = 1;
    } else
        work->finished = 0;
    return 0;
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaQueuePursuit(YcpaWork &work) {
    EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    if (ycpaPursuitSucceeded) {
        QueueSkAuthorStart(HLib::GetCurrentTask(), SHEN_NAME(DNOK), nullptr, nullptr, 0);
        work.finished = 1;
    } else
        work.finished = 0;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif
