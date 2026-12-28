#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/camera.hpp"
#include "s2/motion.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaDiscovery(void) {
    int (*placements[3])(void) = {YcpaPlaceDiscoveryLeft, YcpaPlaceDiscoveryRight, 0};
    Vector3 original;
    Vector3i originalAngle, baseAngle;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 corner;
    Vector3i cornerAngle;
    Vector3 grip;
    Vector3i gripAngle;
#endif
    int reverse = 0;
    unsigned int motionFlags = 0;
    int cameraFlags = 0;
    int i, attempt, found;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 1, 0);
#endif
    FTBL.GetCharaPosition(YCPA_YUA, 0xffffffff, &original, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_YUA, &originalAngle, 0x40000000);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetCharaControllerFlags(YCPA_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_YUA, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_RYO, 3, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 3, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_YUA, 3, 1);
    corner.x = 251.7f;
    corner.y = 100;
    corner.z = 203;
    cornerAngle.x = 0;
    cornerAngle.y = 0x3000;
    cornerAngle.z = 0;
    if (FTBL.ComputeAngle(&corner, 3.0f, 0, 0x8000, &original)) {
        FTBL.EV_AT_SetPos(YCPA_YUA, 0x78000000, &corner);
        FTBL.EV_AT_SetAngY_0(YCPA_YUA, 0x78000000, &cornerAngle, 0);
    }
#endif
    EVT_AT_SetPos(YCPA_BASE, YCPA_YUA, 0, 0, 0, 0);
    EVT_AT_SetAngY(YCPA_BASE, YCPA_YUA, 0, 0);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_BASE, &baseAngle, 0x40000000);
    found = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    for (i = 0; placements[i]; i++) {
        for (attempt = 0; attempt < 7; attempt++) {
            float angle = (float)(((attempt + 1) / 2) * (1 - 2 * (attempt % 2))) * 15.0f;
#else
    for (i = 0; !found && placements[i]; i++) {
        for (attempt = 0; attempt < 48; attempt++) {
            float angle = (float)(((attempt + 1) / 2) * (1 - 2 * (attempt % 2))) * 7.5f;
#endif
            EVT_AT_SetAngY(YCPA_BASE, YCPA_BASE, angle, 0);
            reverse = placements[i]();
            if (YcpaDiscoverySightLinesClear()) {
                found = 1;
                break;
            }
            FTBL.EV_AT_SetAngY_0(YCPA_BASE, 0x78000000, &baseAngle, 0);
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (found)
            break;
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!placements[i]) {
        ((void (*)(const char *, float, float, float, float))FTBL.DebugLogToFileRemoved)(
            "X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z, (float)originalAngle.y / 182.044449f);
#if defined(YCPA_GAMEJAM_SUB)
        FTBL.EventAssertNullsub("./src/et_yuan_pa.c", 820);
#else
        FTBL.EventAssertNullsub("./src/et_yuan_pa.c", 857);
#endif
    }
#else
    ((void (*)(const char *, float, float, float))FTBL.DebugLogToFileRemoved)("X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z);
#endif
    if (reverse) {
        motionFlags = 0x20000000;
        cameraFlags = 0x80000000;
    }
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 10001, 45.0f, 1.0f, motionFlags | 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 10032, 105.0f, 1.0f, motionFlags | 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10013, 300.0f, 1.0f, motionFlags | 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10013, 600.0f, 1.0f, motionFlags | 0x40000000, 420);
#else
    EVT_AT_SetMot(YCPA_YUA, 10013, 680, 1, motionFlags | 0x40000000, 520);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', '_'), 0.0f, 0);
    EVT_AT_SetCam(2000, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(2001, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'E', 'N', 'B'), 0, cameraFlags, 60);
#else
    EVT_AT_SetCam(2001, YCPA_RYOB, YCPA_RENB, 0, cameraFlags, 80);
#endif
    EVT_AT_SetCam(2002, SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 180);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(2003, SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', 'B'), 0, cameraFlags, 360);
    EVT_AT_SetCam(2004, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 460);
    EVT_AT_SetCam(2005, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, cameraFlags, 580);
    EVT_AT_SetCam(2006, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 640);
    QueueEventMessage("さっきから、私の後を＆つけているのはだれ！？", 0, 60);
    QueueEventMessage("●青しまった…！", 60, 60);
    QueueEventMessage("近づきすぎだ！このマヌケ！", 120, 60);
    QueueEventMessage("あーら…どこかで見た顔ねえ…", 180, 60);
    QueueEventMessage("…●青聞きたいことがある。", 240, 60);
    QueueEventMessage("あら、私の質問が先よ！", 300, 60);
    QueueEventMessage("おとなしく教えりゃ良いんだよ", 360, 60);
    QueueEventMessage("あんたたち、出てきなさい！", 460, 60);
    EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, 580);
    EVT_AT_MenCtrl(20, 255, 0, 0, 0, 150, 0, 0, 0, 640);
    EVT_AT_MenCtrl(90, 150, 0, 0, 0, 255, 0, 0, 0, 660);
    QueueEventMessage("くそっ…！", 580, 60);
    QueueEventMessage("私を尾行しようなんて、＆たいした度胸ねえ…", 640, 60);
    QueueEventMessage("ちっくしょう！てめえら！", 700, 60);
    QueueEventMessage("おいっ！？", 820, 60);
    EVT_AT_SetSound(2398, 710);
    EVT_AT_SetSound(2400, 715);
    EVT_AT_SetSound(2401, 730);
    EVT_AT_SetSound(2398, 745);
    EVT_AT_SetSound(2401, 750);
    EVT_AT_SetSound(2397, 760);
    EVT_AT_SetSound(2398, 780);
    EVT_AT_SetSound(2402, 790);
    EVT_AT_SetSound(2397, 790);
    EVT_AT_SetSound(2399, 800);
    EVT_AT_SetSound(2402, 790);
    EVT_AT_SetSound(2398, 800);
    EVT_AT_SetSound(2397, 790);
    EVT_AT_SetSound(2400, 800);
    EVT_AT_SetSound(2401, 815);
    EVT_AT_SetSound(2400, 830);
    EVT_AT_SetSound(2397, 840);
    EVT_AT_SetSound(2403, 710);
    EVT_AT_SetSound(2404, 745);
    EVT_AT_SetSound(2403, 780);
    EVT_AT_SetSound(2404, 810);
    QueueEventMessage("くそっ…！", 580, 60);
    return 880;
#else
    EVT_AT_SetCam(2003, YCPA_RENB, YCPA_RENB, 0, cameraFlags, 400);
    EVT_AT_SetCam(2004, YCPA_YUAB, YCPA_YUAB, 0, cameraFlags, 520);
    EVT_AT_SetVoice("0235C029", 0);
    EVT_AT_SetVoice("0235A031", 80);
    EVT_AT_SetVoice("0235B045", 110);
    EVT_AT_SetVoice("0235C030", 180);
    {
        register const char *voice __asm__("r4") = "0235A032";
        EVT_AT_SetVoice(voice, 280);
#endif
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetVoice("0235C031", 320);
    EVT_AT_SetVoice("0235B046", 400);
    EVT_AT_SetVoice("0235B047", 460);
    EVT_AT_SetVoice("0235C032", 520);
    {
        int time = 600;
        EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, time);
        EVT_AT_MenCtrl(20, 255, 0, 0, 0, 150, 0, 0, 0, 690);
        EVT_AT_MenCtrl(90, 150, 0, 0, 0, 255, 0, 0, 0, time + 110);
        EVT_AT_SetCam(2005, YCPA_RYOB, YCPA_RYOB, 0, cameraFlags, time + 30);
        EVT_AT_SetCam(2505, YCPA_YUAB, YCPA_YUAB, 0, cameraFlags, 690);
        EVT_AT_SetSound(0xcb1, time + 120);
        EVT_AT_SetVoice("0235A033", time + 30);
        EVT_AT_SetVoice("0235C033", 690);
        EVT_AT_SetVoice("0235B048", time + 190);
        EVT_AT_SetVoice("0235B049", 860);
        EVT_AT_SetVoice("0235A034", 880);
        EVT_AT_SetVoice("0235B050", time + 340);
        EVT_AT_SetSound(0x95e, time + 160);
        EVT_AT_SetSound(0x963, time + 195);
        EVT_AT_SetSound(0x960, time + 995);
        EVT_AT_SetSound(0x961, time + 205);
        EVT_AT_SetSound(0x95e, time + 205);
        EVT_AT_SetSound(0x964, time + 210);
        EVT_AT_SetSound(0x961, time + 215);
        EVT_AT_SetSound(0x95d, time + 230);
        EVT_AT_SetSound(0x95e, time + 230);
        EVT_AT_SetSound(0x963, time + 240);
        EVT_AT_SetSound(0x962, time + 245);
        EVT_AT_SetSound(0x95d, 860);
        EVT_AT_SetSound(0x962, time + 270);
        EVT_AT_SetSound(0x95d, 880);
        EVT_AT_SetSound(0x95f, time + 285);
        EVT_AT_SetSound(0x95e, time + 285);
        EVT_AT_SetSound(0x960, time + 305);
        EVT_AT_SetSound(0x964, time + 310);
        EVT_AT_SetSound(0x961, time + 310);
        EVT_AT_SetSound(0x960, time + 320);
        EVT_AT_SetSound(0x95d, time + 325);
        if (reverse) {
            corner.x = 0;
            corner.y = 0;
            corner.z = 0.05f;
            cornerAngle.x = 0;
            cornerAngle.y = 0;
            cornerAngle.z = 0xd000;
            Queue_EVT_AT_Cling(YCPA_TRSV, YCPA_YUA, 21, &corner, &cornerAngle, 520, 0);
            EVT_AT_CharaDisp(YCPA_TRSV, time + 90, 1);
            Queue_EVT_AT_Cling(YCPA_TRSV, 0, 0, 0, 0, time + 360, 1);
        } else {
            grip.x = 0;
            grip.y = 0;
            grip.z = -0.05f;
            gripAngle.x = 0;
            gripAngle.y = 0x8000;
            gripAngle.z = 0xd000;
            Queue_EVT_AT_Cling(YCPA_TRSV, YCPA_YUA, 14, &grip, &gripAngle, 520, 0);
            EVT_AT_CharaDisp(YCPA_TRSV, time + 90, 1);
            Queue_EVT_AT_Cling(YCPA_TRSV, 0, 0, 0, 0, time + 360, 1);
        }
        return time + 360;
    }
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaDiscovery() {
    const bool reverse = YcpaSelectDiscoveryPlacement(false);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_RYO,
            .animation = 10001,
            .frame = 45.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10001);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_REN,
            .animation = 10032,
            .frame = 105.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10032);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_YUA,
            .animation = 10013,
            .frame = 300.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10013);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10013;
        cue->frame = 680.0f;
        cue->speed = 1.0f;
        cue->flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND;
        cue->delay = 520.0f;
    }
    (void)GetMotionFrameCount(10013);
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
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .position = {.x = 0.0f, .y = 0.0f, .z = 0.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 2000,
            .eye = YCPA_YUAB,
            .target = YCPA_YUAB,
            .context = 0,
            .reserved11 = {std::byte{0}, std::byte{0}, std::byte{0}},
            .angle = reverse ? -0.0f : 0.0f,
            .delay = 0.0f};
        EVT_AT_SetCam_Callback(&cue);
    }
    camCtrlDisableFilmBars();
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2001;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RENB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 80.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2002;
        cue->eye = YCPA_RENB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 180.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2003;
        cue->eye = YCPA_RENB;
        cue->target = YCPA_RENB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 400.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2004;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 520.0f;
    }
    EVT_AT_SetVoice("0235C029", 0); // @text EN: "Who's been following me?" | JA: "さっきから、私の後を\nつけてるのは誰！？"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 80.0f;
        std::memcpy(cue->voice, "0235A031", sizeof("0235A031"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 110.0f;
        std::memcpy(cue->voice, "0235B045", sizeof("0235B045"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 180.0f;
        std::memcpy(cue->voice, "0235C030", sizeof("0235C030"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 280.0f;
        std::memcpy(cue->voice, "0235A032", sizeof("0235A032"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 320.0f;
        std::memcpy(cue->voice, "0235C031", sizeof("0235C031"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 400.0f;
        std::memcpy(cue->voice, "0235B046", sizeof("0235B046"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 460.0f;
        std::memcpy(cue->voice, "0235B047", sizeof("0235B047"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 520.0f;
        std::memcpy(cue->voice, "0235C032", sizeof("0235C032"));
    }
    YcpaFilm(60, 0, 0, 0, 0, 255, 0, 0, 0, 600);
    YcpaFilm(20, 255, 0, 0, 0, 150, 0, 0, 0, 690);
    YcpaFilm(90, 150, 0, 0, 0, 255, 0, 0, 0, 710);
    YcpaCamera(2005, SHEN_NAME(RYOB), SHEN_NAME(RYOB), 0, reverse ? -0.0f : 0.0f, 630);
    YcpaCamera(2505, SHEN_NAME(YUAB), SHEN_NAME(YUAB), 0, reverse ? -0.0f : 0.0f, 690);
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 3249;
        cue->delay = 720.0f;
    }
    EVT_AT_SetVoice("0235A033", 630); // @text EN: "Damn!" | JA: "くそっ…！"
    EVT_AT_SetVoice("0235C033", 690); // @text EN: "Some nerve you have.\nFollowing me like this." | JA: "私を尾行しようなんて、\nたいした度胸ねえ…"
    EVT_AT_SetVoice("0235B048", 790); // @text EN: "Damn you!" | JA: "ちっくしょう！　てめえら！"
    EVT_AT_SetVoice("0235B049", 860); // @text EN: " " | JA: "うん！"
    EVT_AT_SetVoice("0235A034", 880); // @text EN: " " | JA: "うわっ！"
    EVT_AT_SetVoice("0235B050", 940); // @text EN: "Hey!" | JA: "おいっ！？"
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 760.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2403;
        cue->delay = 795.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 1595.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 805.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 805.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2404;
        cue->delay = 810.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 815.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 830.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 830.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2403;
        cue->delay = 840.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2402;
        cue->delay = 845.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 860.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2402;
        cue->delay = 870.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 880.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2399;
        cue->delay = 885.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 885.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 905.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2404;
        cue->delay = 910.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 910.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 920.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 925.0f;
    }
    if (reverse) {
        {
            EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
            cue->position.x = 0.0f;
            cue->position.y = 0.0f;
            cue->cleanup = 1;
            cue->target = YCPA_TRSV;
            cue->character = YCPA_YUA;
            cue->mode = YCPA_ATTACH_OBJECT;
            cue->delay = 520.0f;
            cue->bone = 21;
            cue->position.z = 0.05f;
            cue->rotation.x = 0;
            cue->rotation.y = 0;
            cue->rotation.z = 53248;
        }
    } else {
        {
            EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
            cue->position.x = 0.0f;
            cue->position.y = 0.0f;
            cue->cleanup = 1;
            cue->target = YCPA_TRSV;
            cue->character = YCPA_YUA;
            cue->mode = YCPA_ATTACH_OBJECT;
            cue->delay = 520.0f;
            cue->bone = 14;
            cue->position.z = -0.05f;
            cue->rotation.x = 0;
            cue->rotation.y = 32768;
            cue->rotation.z = 53248;
        }
    }
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_TRSV;
        cue->mode = 1;
        cue->delay = 690.0f;
    }
    {
        EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
        cue->cleanup = 1;
        cue->target = YCPA_TRSV;
        cue->character = shen_name{};
        cue->mode = YCPA_DETACH_OBJECT;
        cue->delay = 960.0f;
    }
    return 960;
}
#endif



#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaDiscoveryAgain(void) {
    int (*placements[3])(void) = {YcpaPlaceDiscoveryLeft, YcpaPlaceDiscoveryRight, 0};
    Vector3 original;
    Vector3i originalAngle, baseAngle;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 corner;
    Vector3i cornerAngle;
    Vector3 grip;
    Vector3i gripAngle;
    int reverse = 0;
    unsigned int motionFlags = 0;
#endif
    int cameraFlags = 0;
    int i, attempt, found;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int (*placement)(void);
#else
    register int cornerTilt __asm__("r13") = 0;
    SHENMUE_EVENT_USE(cornerTilt);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 1, 1, 0);
    FTBL.EV_SetCharaControllerFlags(YCPA_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_YUA, 2, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_RYO, 3, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_REN, 3, 1);
    FTBL.EV_SetCharaControllerFlags(YCPA_YUA, 3, 1);
    FTBL.GetCharaPosition(YCPA_YUA, 0xffffffff, &original, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_YUA, &originalAngle, 0x40000000);
    corner.x = 251.7f;
    corner.y = 100;
    corner.z = 203;
    cornerAngle.x = cornerTilt;
    cornerAngle.y = 0x3000;
    cornerAngle.z = cornerTilt;
    if (FTBL.ComputeAngle(&corner, 3.0f, 0, 0x8000, &original)) {
        FTBL.EV_AT_SetPos(YCPA_YUA, 0x78000000, &corner);
        FTBL.EV_AT_SetAngY_0(YCPA_YUA, 0x78000000, &cornerAngle, 0);
    }
#endif
    EVT_AT_SetPos(YCPA_BASE, YCPA_YUA, 0, 0, 0, 0);
    EVT_AT_SetAngY(YCPA_BASE, YCPA_YUA, 180, 0);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_BASE, &baseAngle, 0x40000000);
    found = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    i = 0;
    placement = placements[0];
    while (placement) {
        for (attempt = 0; attempt < 7; attempt++) {
            float angle = (float)(((attempt + 1) / 2) * (1 - 2 * (attempt % 2))) * 15.0f;
#else
    for (i = 0; !found && placements[i]; i++) {
        for (attempt = 0; attempt < 48; attempt++) {
            float angle = (float)(((attempt + 1) / 2) * (1 - 2 * (attempt % 2))) * 7.5f;
#endif
            EVT_AT_SetAngY(YCPA_BASE, YCPA_BASE, angle, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            placements[i]();
#else
            reverse = placements[i]();
#endif
            if (YcpaDiscoverySightLinesClear()) {
                found = 1;
                break;
            }
            FTBL.EV_AT_SetAngY_0(YCPA_BASE, 0x78000000, &baseAngle, 0);
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (found)
            break;
        i++;
        placement = placements[i];
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!placements[i]) {
#endif
        ((void (*)(const char *, float, float, float, float))FTBL.DebugLogToFileRemoved)(
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            "X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z, (float)originalAngle.y / 182.044449f);
#if defined(YCPA_GAMEJAM_SUB)
        FTBL.EventAssertNullsub("./src/et_yuan_pa.c", 924);
#else
        FTBL.EventAssertNullsub("./src/et_yuan_pa.c", 961);
#endif
#else
        "X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z, (float)originalAngle.y / 182.04445f);
    if (reverse) {
        motionFlags = 0x20000000;
        cameraFlags = 0x80000000;
#endif
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 10001, 300.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 10032, 220.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10013, 380.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10013, 600.0f, 1.0f, 0x40000000, 600);
#else
    EVT_AT_SetMot(YCPA_RYO, 10001, 300, 1, motionFlags | 0x40000000, 0);
    SHENMUE_EVENT_CLOBBER("r13");
    EVT_AT_SetMot(YCPA_REN, 10032, 220, 1, motionFlags | 0x40000000, 0);
    EVT_AT_SetMot(YCPA_YUA, 10013, 380, 1, motionFlags | 0x40000000, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', '_'), 0.0f, 0);
    YcpaSetCharacterMidpoint(SHEN_NAME4('R', 'Y', 'O', '_'), SHEN_NAME4('R', 'E', 'N', '_'));
    EVT_AT_SetCam(2500, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(2501, SHEN_NAME4('D', 'U', 'M', '_'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 60);
    EVT_AT_SetCam(2502, SHEN_NAME4('R', 'E', 'N', 'B'), SHEN_NAME4('R', 'E', 'N', 'B'), 0, cameraFlags, 180);
    EVT_AT_SetCam(2503, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 280);
    EVT_AT_SetCam(2504, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, cameraFlags, 440);
    QueueEventMessage("あーら…どこかで見た顔ねえ…", 0, 60);
    QueueEventMessage("…●青聞きたいことがある。", 60, 60);
    QueueEventMessage("あら、私の質問が先よ！", 120, 60);
    QueueEventMessage("おとなしく教えりゃ良いんだよ", 180, 60);
    QueueEventMessage("あんたたち、出てきなさい！", 280, 60);
    EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, 380);
    EVT_AT_MenCtrl(20, 255, 0, 0, 0, 150, 0, 0, 0, 440);
    EVT_AT_MenCtrl(90, 150, 0, 0, 0, 255, 0, 0, 0, 460);
    QueueEventMessage("くそっ…！", 380, 60);
    QueueEventMessage("私を尾行しようなんて、＆たいした度胸ねえ…", 440, 60);
    QueueEventMessage("ちっくしょう！てめえら！", 500, 60);
    QueueEventMessage("おいっ！？", 620, 60);
    EVT_AT_SetSound(2398, 510);
    EVT_AT_SetSound(2400, 515);
    EVT_AT_SetSound(2401, 530);
    EVT_AT_SetSound(2398, 545);
    EVT_AT_SetSound(2401, 550);
    EVT_AT_SetSound(2397, 560);
    EVT_AT_SetSound(2398, 580);
    EVT_AT_SetSound(2402, 590);
    EVT_AT_SetSound(2397, 590);
    EVT_AT_SetSound(2399, 600);
    EVT_AT_SetSound(2402, 590);
    EVT_AT_SetSound(2398, 600);
    EVT_AT_SetSound(2397, 590);
    EVT_AT_SetSound(2400, 600);
    EVT_AT_SetSound(2401, 615);
    EVT_AT_SetSound(2400, 630);
    EVT_AT_SetSound(2397, 640);
    EVT_AT_SetSound(2403, 510);
    EVT_AT_SetSound(2404, 545);
    EVT_AT_SetSound(2403, 580);
    EVT_AT_SetSound(2404, 610);
    return 670;
#else
    EVT_AT_SetCam(2501, YCPA_RYOB, YCPA_RYOB, 0, cameraFlags, 100);
    EVT_AT_SetCam(2502, YCPA_RENB, YCPA_RENB, 0, cameraFlags, 220);
    EVT_AT_SetCam(2503, YCPA_YUAB, YCPA_YUAB, 0, cameraFlags, 340);
    EVT_AT_SetVoice("0235C030", 0);
    EVT_AT_SetVoice("0235A032", 100);
    EVT_AT_SetVoice("0235C031", 140);
    EVT_AT_SetVoice("0235B046", 220);
    {
        register const char *voice __asm__("r4") = "0235B047";
        EVT_AT_SetVoice(voice, 280);
#endif
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetVoice("0235C032", 340);
    {
        register int time __asm__("r13") = 420;
        EVT_AT_MenCtrl(60, 0, 0, 0, 0, 255, 0, 0, 0, time);
        EVT_AT_MenCtrl(20, 255, 0, 0, 0, 150, 0, 0, 0, 510);
        EVT_AT_MenCtrl(90, 150, 0, 0, 0, 255, 0, 0, 0, time + 110);
        {
            int cue;
            EVT_AT_SetCam(2005, YCPA_RYOB, YCPA_RYOB, 0, cameraFlags, cue = time + 30);
            EVT_AT_SetCam(2504, YCPA_YUAB, YCPA_YUAB, 0, cameraFlags, 510);
            EVT_AT_SetSound(0xcb1, time + 120);
            EVT_AT_SetVoice("0235A033", cue);
        }
        EVT_AT_SetVoice("0235C033", 510);
        EVT_AT_SetVoice("0235B048", time + 190);
        EVT_AT_SetVoice("0235B049", 680);
        EVT_AT_SetVoice("0235A034", 700);
        EVT_AT_SetVoice("0235B050", time + 340);
        EVT_AT_SetSound(0x95e, time + 160);
        EVT_AT_SetSound(0x963, time + 195);
        EVT_AT_SetSound(0x960, time + 995);
        {
            int sound = 0x961;
            int cue = time + 205;
            EVT_AT_SetSound(sound, cue);
            EVT_AT_SetSound(0x95e, cue);
        }
        EVT_AT_SetSound(0x964, time + 210);
        EVT_AT_SetSound(0x961, time + 215);
        {
            int sound = 0x95d;
            int cue = time + 230;
            EVT_AT_SetSound(sound, cue);
            EVT_AT_SetSound(0x95e, cue);
        }
        EVT_AT_SetSound(0x963, time + 240);
        EVT_AT_SetSound(0x962, time + 245);
        EVT_AT_SetSound(0x95d, 680);
        EVT_AT_SetSound(0x962, time + 270);
        EVT_AT_SetSound(0x95d, 700);
        {
            int cue = time + 285;
            EVT_AT_SetSound(0x95f, cue);
            EVT_AT_SetSound(0x95e, cue);
        }
        EVT_AT_SetSound(0x960, time + 305);
        {
            int cue = time + 310;
            EVT_AT_SetSound(0x964, cue);
            EVT_AT_SetSound(0x961, cue);
        }
        EVT_AT_SetSound(0x960, time + 320);
        EVT_AT_SetSound(0x95d, time + 325);
        if (reverse) {
            corner.x = 0;
            corner.y = 0;
            corner.z = 0.05f;
            cornerAngle.x = 0;
            cornerAngle.y = 0;
            cornerAngle.z = 0xd000;
            Queue_EVT_AT_Cling(YCPA_TRSV, YCPA_YUA, 21, &corner, &cornerAngle, 340, 0);
            EVT_AT_CharaDisp(YCPA_TRSV, 510, 1);
            Queue_EVT_AT_Cling(YCPA_TRSV, 0, 0, 0, 0, time + 360, 1);
        } else {
            grip.x = 0;
            grip.y = 0;
            grip.z = -0.05f;
            gripAngle.x = 0;
            gripAngle.y = 0x8000;
            gripAngle.z = 0xd000;
            Queue_EVT_AT_Cling(YCPA_TRSV, YCPA_YUA, 14, &grip, &gripAngle, 340, 0);
            EVT_AT_CharaDisp(YCPA_TRSV, time + 90, 1);
            Queue_EVT_AT_Cling(YCPA_TRSV, 0, 0, 0, 0, time + 360, 1);
        }
        return time + 360;
    }
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaDiscoveryAgain() {
    const bool reverse = YcpaSelectDiscoveryPlacement(true);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_RYO,
            .animation = 10001,
            .frame = 300.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10001);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_REN,
            .animation = 10032,
            .frame = 220.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10032);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_YUA,
            .animation = 10013,
            .frame = 380.0f,
            .speed = 1.0f,
            .flags = reverse ? YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED : YCPA_MOTION_NO_BLEND,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10013);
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
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .position = {.x = 0.0f, .y = 0.0f, .z = 0.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RENB, .parent = YCPA_REN, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    YcpaSetCharacterMidpoint(YCPA_RYO, YCPA_REN);
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 2500,
            .eye = YCPA_YUAB,
            .target = YCPA_YUAB,
            .context = 0,
            .reserved11 = {std::byte{0}, std::byte{0}, std::byte{0}},
            .angle = reverse ? -0.0f : 0.0f,
            .delay = 0.0f};
        EVT_AT_SetCam_Callback(&cue);
    }
    camCtrlDisableFilmBars();
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2501;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 100.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2502;
        cue->eye = YCPA_RENB;
        cue->target = YCPA_RENB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 220.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 2503;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = reverse ? -0.0f : 0.0f;
        cue->delay = 340.0f;
    }
    EVT_AT_SetVoice("0235C030", 0); // @text EN: "I've seen you somewhere=@" | JA: "あーら…どこかで見た顔ねえ…"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 100.0f;
        std::memcpy(cue->voice, "0235A032", sizeof("0235A032"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 140.0f;
        std::memcpy(cue->voice, "0235C031", sizeof("0235C031"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 220.0f;
        std::memcpy(cue->voice, "0235B046", sizeof("0235B046"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 280.0f;
        std::memcpy(cue->voice, "0235B047", sizeof("0235B047"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 340.0f;
        std::memcpy(cue->voice, "0235C032", sizeof("0235C032"));
    }
    YcpaFilm(60, 0, 0, 0, 0, 255, 0, 0, 0, 420);
    YcpaFilm(20, 255, 0, 0, 0, 150, 0, 0, 0, 510);
    YcpaFilm(90, 150, 0, 0, 0, 255, 0, 0, 0, 530);
    YcpaCamera(2005, SHEN_NAME(RYOB), SHEN_NAME(RYOB), 0, reverse ? -0.0f : 0.0f, 450);
    YcpaCamera(2504, SHEN_NAME(YUAB), SHEN_NAME(YUAB), 0, reverse ? -0.0f : 0.0f, 510);
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 3249;
        cue->delay = 540.0f;
    }
    EVT_AT_SetVoice("0235A033", 450); // @text EN: "Damn!" | JA: "くそっ…！"
    EVT_AT_SetVoice("0235C033", 510); // @text EN: "Some nerve you have.\nFollowing me like this." | JA: "私を尾行しようなんて、\nたいした度胸ねえ…"
    EVT_AT_SetVoice("0235B048", 610); // @text EN: "Damn you!" | JA: "ちっくしょう！　てめえら！"
    EVT_AT_SetVoice("0235B049", 680); // @text EN: " " | JA: "うん！"
    EVT_AT_SetVoice("0235A034", 700); // @text EN: " " | JA: "うわっ！"
    EVT_AT_SetVoice("0235B050", 760); // @text EN: "Hey!" | JA: "おいっ！？"
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 580.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2403;
        cue->delay = 615.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 1415.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 625.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 625.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2404;
        cue->delay = 630.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 635.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 650.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 650.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2403;
        cue->delay = 660.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2402;
        cue->delay = 665.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 680.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2402;
        cue->delay = 690.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 700.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2399;
        cue->delay = 705.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2398;
        cue->delay = 705.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 725.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2404;
        cue->delay = 730.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2401;
        cue->delay = 730.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2400;
        cue->delay = 740.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 2397;
        cue->delay = 745.0f;
    }
    if (reverse) {
        {
            EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
            cue->position.x = 0.0f;
            cue->position.y = 0.0f;
            cue->cleanup = 1;
            cue->target = YCPA_TRSV;
            cue->character = YCPA_YUA;
            cue->mode = YCPA_ATTACH_OBJECT;
            cue->delay = 340.0f;
            cue->bone = 21;
            cue->position.z = 0.05f;
            cue->rotation.x = 0;
            cue->rotation.y = 0;
            cue->rotation.z = 53248;
        }
    } else {
        {
            EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
            cue->position.x = 0.0f;
            cue->position.y = 0.0f;
            cue->cleanup = 1;
            cue->target = YCPA_TRSV;
            cue->character = YCPA_YUA;
            cue->mode = YCPA_ATTACH_OBJECT;
            cue->delay = 340.0f;
            cue->bone = 14;
            cue->position.z = -0.05f;
            cue->rotation.x = 0;
            cue->rotation.y = 32768;
            cue->rotation.z = 53248;
        }
    }
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_TRSV;
        cue->mode = 1;
        cue->delay = 510.0f;
    }
    {
        EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
        cue->cleanup = 1;
        cue->target = YCPA_TRSV;
        cue->character = shen_name{};
        cue->mode = YCPA_DETACH_OBJECT;
        cue->delay = 780.0f;
    }
    return 780;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)


} // namespace shenmue::s2::areas
#endif
