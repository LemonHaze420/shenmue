#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/character.hpp"
#include "s2/face.hpp"
#include "s2/camera.hpp"
#include "s2/motion.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaLaneConversation(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 278.799988f, 100.0f, 88.0999985f, 0);
#else
    if (ycpaEvent == 7) {
        EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 278.799988f, 100.0f, 89.5999985f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 22.5f, 0);
#if defined(YCPA_GAMEJAM_SUB)
#else
    } else {
        EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 282.899994f, 100.0f, 108.099998f, 0);
        EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 122.5f, 0);
    }
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.600000024f, 0.0f, -0.600000024f, 0);
#else
    if (ycpaEvent == 7) {
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 278.8f, 100, 89.6f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 22.5f, 0);
    } else {
        EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 282.9f, 100, 108.1f, 0);
        EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 122.5f, 0);
    }
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, -0.6f, 0, -0.6f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 286.100006f, 100.0f, 92.0999985f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 292.5f, 0);
#if defined(YCPA_GAMEJAM_SUB)
#else
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 286.799988f, 100.0f, 92.9000015f, 1500);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 225.0f, 1500);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'W', '_'), 0xffffffffU, 286.399994f, 100.0f, 90.1999969f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'W', '_'), 0xffffffffU, 180.0f, 0);
#else
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 286.1f, 100, 92.1f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 292.5f, 0);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 286.8f, 100, 92.9f, 1800);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 225, 1800);
    EVT_AT_SetPos(YCPA_RYW, 0xffffffff, 286.4f, 100, 90.2f, 0);
    EVT_AT_SetAngY(YCPA_RYW, 0xffffffff, 0, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9998, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9991, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9997, 0.0f, 1.0f, 0x40000000, 660);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9990, 0.0f, 1.0f, 0x40000000, 660);
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9997, 950.0f, 1.0f, 0x40000000, 1500);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9990, 950.0f, 1.0f, 0x40000000, 1500);
#else
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9997, 950.0f, 1.0f, 0x60000000, 1500);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9990, 950.0f, 1.0f, 0x60000000, 1500);
#endif
#else
    EVT_AT_SetMot(YCPA_RYO, 9997, 0, 1, 0x40000000, 1060);
    EVT_AT_SetMot(YCPA_REN, 9990, 0, 1, 0x40000000, 1060);
    EVT_AT_SetMot(YCPA_RYO, 9997, 950, 1, 0x60000000, 1800);
    EVT_AT_SetMot(YCPA_REN, 9990, 950, 1, 0x60000000, 1800);
#endif
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10016, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10015, 0.0f, 0.400000006f, 0x40000000, 1320);
    EVT_AT_SetMot(SHEN_NAME4('K', 'Y', 'X', '_'), 10011, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('K', 'Y', 'X', '_'), 10010, 0.0f, 0.400000006f, 0x40000000, 1320);
#if defined(YCPA_GAMEJAM_SUB)
#else
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10048, 0.0f, 1.0f, 0x40000000, 1500);
    if (ycpaEvent == 7) {
#endif
#else
    EVT_AT_SetMot(YCPA_YUA, 10015, 0, 0.4f, 0, 1640);
    EVT_AT_SetMot(YCPA_RYW, 10011, 0, 1, 0x40000000, 0);
    EVT_AT_SetMot(YCPA_RYW, 10010, 0, 0.4f, 0, 1640);
    EVT_AT_SetMot(YCPA_YUA, 10048, 0, 1, 0x40000000, 1800);
    if (ycpaEvent == 7) {
#endif
    EVT_AT_SetCam(1500, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1501, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 240);
    EVT_AT_SetCam(1502, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 660);
    EVT_AT_SetCam(1503, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 1320);
    EVT_AT_SetCam(1504, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 1500);
#if defined(YCPA_GAMEJAM_SUB)
#else
    } else {
        EVT_AT_SetCam(1600, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
        EVT_AT_SetCam(1601, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 240);
        EVT_AT_SetCam(1602, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 660);
        EVT_AT_SetCam(1603, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 1320);
        EVT_AT_SetCam(1604, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 1500);
    }
#endif
    QueueEventMessage("…なあに？これ？＆汚らしいわねっ！", 60, 60);
    QueueEventMessage("これは、お目が高い。＆これはですな…", 120, 60);
    QueueEventMessage("遠く三龍神連峰の村に＆代々伝わる物でして…", 180, 60);
    QueueEventMessage("嫌だ！なにこれ！臭いわよ！", 240, 60);
    QueueEventMessage("おお、こいつはラジンヤモリを＆黒焼きにして、", 300, 60);
    QueueEventMessage("仙酒に３年漬けたものでしてな…", 360, 60);
    QueueEventMessage("じゃあ何っ？そっちの＆ネバネバしたやつっ！", 420, 60);
    QueueEventMessage("こいつは、新玉イボガエルから、", 480, 60);
    QueueEventMessage("１０年かけて抽出した＆エキスでして…", 540, 60);
    QueueEventMessage("あー、うざってえ！", 800, 60);
    QueueEventMessage("いつまでブラブラして＆やがんだ、あいつ！", 860, 60);
    QueueEventMessage("●青少しはじっとしてろ！", 1000, 60);
    QueueEventMessage("●青見つかったらおしまいだろ…", 1060, 60);
    QueueEventMessage("ちっ…", 1200, 60);
    QueueEventMessage("ああ、気持ち悪い！", 1320, 60);
    QueueEventMessage("おや吐き気ですか？＆それならこの薬はいかがです？", 1380, 60);
    QueueEventMessage("百子楼の中に入ったぞ！", 1500, 60);
    QueueEventMessage("●青ああ。行こう！", 1560, 60);
#if defined(YCPA_GAMEJAM_SUB)
#else
    EVT_AT_SetFaceLooks(SHEN_NAME4('Y', 'U', 'A', '_'), 2, 0, 1.0f, 0);
#endif
    return 1590;
#else
        EVT_AT_SetCam(1501, YCPA_YUAB, YCPA_YUAB, 0, 0, 300);
        EVT_AT_SetCam(1502, YCPA_RYOB, YCPA_RYOB, 0, 0, 1060);
        EVT_AT_SetCam(1503, YCPA_RYOB, YCPA_RYOB, 0, 0, 1500);
        EVT_AT_SetCam(1504, YCPA_RYOB, YCPA_RYOB, 0, 0, 1800);
    } else {
        EVT_AT_SetCam(1600, YCPA_RYOB, YCPA_RYOB, 0, 0, 0);
        EVT_AT_SetCam(1601, YCPA_YUAB, YCPA_YUAB, 0, 0, 300);
        EVT_AT_SetCam(1602, YCPA_RYOB, YCPA_RYOB, 0, 0, 1060);
        EVT_AT_SetCam(1603, YCPA_YUAB, YCPA_YUAB, 0, 0, 1500);
        EVT_AT_SetCam(1604, YCPA_RYOB, YCPA_RYOB, 0, 0, 1800);
#endif
}
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetVoice("0235C037", 0);
    EVT_AT_SetVoice("0235I001", 80);
    EVT_AT_SetVoice("0235I002", 180);
    EVT_AT_SetVoice("0235C038", 300);
    EVT_AT_SetVoice("0235C039", 380);
    EVT_AT_SetVoice("0235I003", 480);
    EVT_AT_SetVoice("0235I004", 600);
    EVT_AT_SetVoice("0235C040", 680);
    EVT_AT_SetVoice("0235I005", 760);
    EVT_AT_SetVoice("0235I006", 820);
    EVT_AT_SetVoice("0235C041", 920);
    EVT_AT_SetVoice("0235B057", 1060);
    EVT_AT_SetVoice("0235B058", 1180);
    EVT_AT_SetVoice("0235A038", 1260);
    EVT_AT_SetVoice("0235B059", 1320);
    EVT_AT_SetVoice("0235A039", 1340);
    EVT_AT_SetVoice("0235B060", 1400);
    EVT_AT_SetVoice("0235B061", 1420);
    EVT_AT_SetVoice("0235B056", 1460);
    EVT_AT_SetVoice("0235C042", 1500);
    EVT_AT_SetVoice("0235C043", 1560);
    EVT_AT_SetVoice("0235I007", 1640);
    EVT_AT_SetVoice("0235B062", 1860);
    EVT_AT_SetVoice("0235A040", 1900);
    EVT_AT_SetFaceLooks(YCPA_YUA, 2, 0, 1, 0);
    return 1930;
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaLaneConversation() {
    if (ycpaEvent == 7) {
        {
            EventSetPosition cue{
                .cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 278.8f, .y = 100.0f, .z = 89.6f}, .delay = 0.0f};
            EVT_AT_SetPosRot(&cue);
        }
    }
    if (ycpaEvent != 7) {
        {
            EventSetPosition cue{
                .cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 282.9f, .y = 100.0f, .z = 108.1f}, .delay = 0.0f};
            EVT_AT_SetPosRot(&cue);
        }
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = ycpaEvent == 7 ? 22.5f : 122.5f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .position = {.x = -0.6f, .y = 0.0f, .z = -0.6f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 286.1f, .y = 100.0f, .z = 92.1f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 292.5f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    EVT_AT_SetPos(
        SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(286.79999), .y = static_cast<float>(100.0), .z = static_cast<float>(92.900002)}, 1800);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_INVALID;
        cue->degrees = 225.0f;
        cue->delay = 1800.0f;
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYW, .parent = YCPA_INVALID, .position = {.x = 286.4f, .y = 100.0f, .z = 90.2f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYW, .parent = YCPA_INVALID, .degrees = 0.0f, .delay = 0.0f};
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
        EventSetMotion cue{.cleanup = 0, .character = YCPA_RYO, .animation = 9998, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9998);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_REN, .animation = 9991, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9991);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 9997;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 1060.0f;
    }
    (void)GetMotionFrameCount(9997);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 9990;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 1060.0f;
    }
    (void)GetMotionFrameCount(9990);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 9997;
        cue->frame = 950.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 1800.0f;
    }
    (void)GetMotionFrameCount(9997);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 9990;
        cue->frame = 950.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 1800.0f;
    }
    (void)GetMotionFrameCount(9990);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_YUA, .animation = 10016, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10016);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10015;
        cue->frame = 0.0f;
        cue->speed = 0.4f;
        cue->flags = 0;
        cue->delay = 1640.0f;
    }
    (void)GetMotionFrameCount(10015);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_RYW, .animation = 10011, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10011);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYW;
        cue->animation = 10010;
        cue->frame = 0.0f;
        cue->speed = 0.4f;
        cue->flags = 0;
        cue->delay = 1640.0f;
    }
    (void)GetMotionFrameCount(10010);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10048;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 1800.0f;
    }
    (void)GetMotionFrameCount(10048);
    if (ycpaEvent == 7) {
        {
            EventSetCamera cue{.cleanup = 0,
                .camera = 1500,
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
            cue->camera = 1501;
            cue->eye = YCPA_YUAB;
            cue->target = YCPA_YUAB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 300.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 1502;
            cue->eye = YCPA_RYOB;
            cue->target = YCPA_RYOB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1060.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 1503;
            cue->eye = YCPA_RYOB;
            cue->target = YCPA_RYOB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1500.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->camera = 1504;
            cue->delay = 1800.0f;
            cue->angle = 0.0f;
            cue->target = YCPA_RYOB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->eye = YCPA_RYOB;
            cue->cleanup = 1;
        }
    } else {
        {
            EventSetCamera cue{.cleanup = 0,
                .camera = 1600,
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
            cue->camera = 1601;
            cue->eye = YCPA_YUAB;
            cue->target = YCPA_YUAB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 300.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 1602;
            cue->eye = YCPA_RYOB;
            cue->target = YCPA_RYOB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1060.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->cleanup = 1;
            cue->camera = 1603;
            cue->eye = YCPA_YUAB;
            cue->target = YCPA_YUAB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->angle = 0.0f;
            cue->delay = 1500.0f;
        }
        {
            EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
            cue->camera = 1604;
            cue->delay = 1800.0f;
            cue->angle = 0.0f;
            cue->target = YCPA_RYOB;
            cue->context = 0;
            cue->reserved11[0] = std::byte{0};
            cue->reserved11[1] = std::byte{0};
            cue->reserved11[2] = std::byte{0};
            cue->eye = YCPA_RYOB;
            cue->cleanup = 1;
        }
    }
    EVT_AT_SetVoice("0235C037", 0); // @text EN: "What is this?\nIt looks so filthy!" | JA: "…なあに？　これ？\n汚らしいわねっ！"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 80.0f;
        std::memcpy(cue->voice, "0235I001", sizeof("0235I001"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 180.0f;
        std::memcpy(cue->voice, "0235I002", sizeof("0235I002"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 300.0f;
        std::memcpy(cue->voice, "0235C038", sizeof("0235C038"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 380.0f;
        std::memcpy(cue->voice, "0235C039", sizeof("0235C039"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 480.0f;
        std::memcpy(cue->voice, "0235I003", sizeof("0235I003"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 600.0f;
        std::memcpy(cue->voice, "0235I004", sizeof("0235I004"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 680.0f;
        std::memcpy(cue->voice, "0235C040", sizeof("0235C040"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 760.0f;
        std::memcpy(cue->voice, "0235I005", sizeof("0235I005"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 820.0f;
        std::memcpy(cue->voice, "0235I006", sizeof("0235I006"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 920.0f;
        std::memcpy(cue->voice, "0235C041", sizeof("0235C041"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1060.0f;
        std::memcpy(cue->voice, "0235B057", sizeof("0235B057"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1180.0f;
        std::memcpy(cue->voice, "0235B058", sizeof("0235B058"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1260.0f;
        std::memcpy(cue->voice, "0235A038", sizeof("0235A038"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1320.0f;
        std::memcpy(cue->voice, "0235B059", sizeof("0235B059"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1340.0f;
        std::memcpy(cue->voice, "0235A039", sizeof("0235A039"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1400.0f;
        std::memcpy(cue->voice, "0235B060", sizeof("0235B060"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1420.0f;
        std::memcpy(cue->voice, "0235B061", sizeof("0235B061"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1460.0f;
        std::memcpy(cue->voice, "0235B056", sizeof("0235B056"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1500.0f;
        std::memcpy(cue->voice, "0235C042", sizeof("0235C042"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1560.0f;
        std::memcpy(cue->voice, "0235C043", sizeof("0235C043"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1640.0f;
        std::memcpy(cue->voice, "0235I007", sizeof("0235I007"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1860.0f;
        std::memcpy(cue->voice, "0235B062", sizeof("0235B062"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1900.0f;
        std::memcpy(cue->voice, "0235A040", sizeof("0235A040"));
    }
    SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(YCPA_YUA), 2, 0, 1);
    return 1930;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif
