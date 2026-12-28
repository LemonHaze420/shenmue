#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/areas/ycpa_queued.hpp"
#include "s2/character.hpp"
#include "s2/camera.hpp"
#include "s2/hand.hpp"
#include "s2/motion.hpp"
#include "s2/sk_event.hpp"
#include "s2/elevator.hpp"
#include "s2/event_runtime.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_DEPARTURE)
#if defined(YCPA_GAMEJAM_SUB)
void YcpaDepartureFailed(void *data) {
    YcpaWork *work = data;
    int frames = 0;
    switch ((short)work->state) {
    case 0:
        frames = YcpaElevatorDeparture();
        work->state++;
        break;
    case 1:
        frames = YcpaDepartureSuccess(work);
        break;
    case 4:
        frames = YcpaDepartureRetry(work);
        break;
    }
    if (frames > 0)
        FTBL.HLib_SetupTaskDelay(frames);
}
#endif
int YcpaElevatorDeparture(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int time = 840;
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 256.100006f, 121.599998f, 205.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 270.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.5f, 0.0f, 0.600000024f, 0);
#else
    int time = 890;
    EVT_AT_CharaDisp(YCPA_YUA, 0, 0);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 256.1f, 121.6f, 205.0f, 0);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 270.0f, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, -0.5f, 0, 0.6f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 266.5f, 121.599998f, 207.899994f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 270.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('B', 'A', '6', '_'), 0xffffffffU, 265.600006f, 121.599998f, 206.899994f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('B', 'A', '6', '_'), 0xffffffffU, 202.5f, 0);
#else
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 266.5f, 121.6f, 207.9f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 270.0f, 0);
    EVT_AT_SetPos(YCPA_BA6, 0xffffffff, 265.6f, 121.6f, 206.9f, 0);
    EVT_AT_SetAngY(YCPA_BA6, 0xffffffff, 202.5f, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9996, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9989, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10006, 30.0f, 1.0f, 0x60000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10005, 0.0f, 1.0f, 0x20000000, 540);
#else
    {
        int elevatorTime;
        EVT_AT_SetMot(YCPA_YUA, 10005, 0, 0.7f, 0x20000000, elevatorTime = 640);
#endif
    EVT_AT_SetMot(SHEN_NAME4('B', 'A', '6', '_'), 9986, 30.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('B', 'A', '6', '_'), 9985, 0.0f, 1.0f, 0x40000000, 540);
#else
        EVT_AT_SetMot(YCPA_BA6, 9985, 0, 1, 0x40000000, elevatorTime);
#endif
    EVT_AT_SetCam(1000, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1001, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 180);
    EVT_AT_SetCam(1002, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 420);
    EVT_AT_SetCam(1003, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 540);
    EVT_AT_SetCam(1004, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 720);
    QueueEventMessage("あなたのところ、＆最近流行ってないようねぇ。", 0, 60);
    QueueEventMessage("す、すみません！", 60, 60);
    QueueEventMessage("２、３日中には必ず＆お支払いますから…", 120, 60);
    QueueEventMessage("あ〜ら、そんなつもりで＆言ったんじゃないの。", 180, 60);
    QueueEventMessage("客商売も大変ねってことよ。", 240, 60);
    QueueEventMessage("は〜っ！＆ご心配いただいて恐縮です…", 300, 60);
    QueueEventMessage("●青……", 420, 60);
    QueueEventMessage("…ったく。何をペチャクチャ＆しゃべってんだよ。", 480, 60);
    QueueEventMessage("じゃ、斗牛様には＆私から伝えておくわ。", 540, 60);
    QueueEventMessage("はいっ、よろしくお願いします…", 600, 60);
    QueueEventMessage("やっと、終わったみてえだな。", 720, 60);
    QueueEventMessage("●青…ん？", 780, 60);
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 266.799988f, 121.599998f, 203.399994f, time + 840);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 0.0f, time + 840);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.100000001f, 0.0f, -1.0f, time + 840);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, time + 840);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 268.799988f, 121.599998f, 204.300003f, time);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 270.0f, time);
#else
        EVT_AT_SetCam(1001, YCPA_YUAB, YCPA_YUAB, 0, 0, 230);
        EVT_AT_SetCam(1002, YCPA_RYOB, YCPA_RYOB, 0, 0, 520);
        EVT_AT_SetCam(1003, YCPA_RYOB, YCPA_RYOB, 0, 0, elevatorTime);
        EVT_AT_SetCam(1004, YCPA_RYOB, YCPA_RYOB, 0, 0, 800);
        EVT_AT_SetVoice("0235C020", 0);
        EVT_AT_SetVoice("0235H001", 100);
        EVT_AT_SetVoice("0235H002", 140);
        EVT_AT_SetVoice("0235C021", 230);
        EVT_AT_SetVoice("0235C022", 300);
        EVT_AT_SetVoice("0235C026", 380);
        EVT_AT_SetVoice("0235H003", 420);
        EVT_AT_SetVoice("0235B027", 520);
        EVT_AT_SetVoice("0235C023", elevatorTime);
        EVT_AT_SetVoice("0235H004", 720);
        EVT_AT_SetVoice("0235B028", 800);
        EVT_AT_SetVoice("0235A004", 860);
    }
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 266.8f, 121.6f, 203.4f, time + 890);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, time + 890);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, -0.1f, 0, -1, time + 890);
    EVT_AT_SetAngY(YCPA_REN, YCPA_RYO, 0, time + 890);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 268.8f, 121.6f, 204.3f, time);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 270, time);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, time);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, time);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, time);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, time);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9994, 0.0f, 1.0f, 0x40000000, time + 840);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9987, 0.0f, 1.0f, 0x40000000, time + 840);
#else
    EVT_AT_SetMot(YCPA_RYO, 9994, 0, 1, 0x40000000, time + 890);
    EVT_AT_SetMot(YCPA_REN, 9987, 0, 1, 0x40000000, time + 890);
#endif
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10004, 0.0f, 1.0f, 0x40000000, time);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10004, 450.0f, 1.0f, 0, time + 400);
    EVT_AT_SetCam(1010, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, time);
    EVT_AT_SetCam(1011, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, time + 210);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1012, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, time + 840);
    QueueEventMessage("●青またエレベーターに乗るのか…", 1240, 60);
    QueueEventMessage("追うぞ！", time + 460, 60);
    QueueEventMessage("●青ああ！", time + 520, 60);
    QueueEventMessage("１階まで降りたな", time + 940, 60);
    QueueEventMessage("●青ああ、行こう", time + 1000, 60);
#else
    EVT_AT_SetCam(1012, YCPA_RYOB, YCPA_RYOB, 0, 0, time + 890);
    EVT_AT_SetVoice("0235C027", time);
    EVT_AT_SetVoice("0235A017", time + 400);
    EVT_AT_SetVoice("0235B029", time + 480);
    EVT_AT_SetVoice("0235A005", time + 520);
    EVT_AT_SetVoice("0235C028", time + 580);
    EVT_AT_SetVoice("0235B044", time + 950);
    EVT_AT_SetVoice("0235B030", time + 990);
    EVT_AT_SetVoice("0235A018", time + 1070);
    EVT_AT_CharaDisp(YCPA_YUA, time + 740, 1);
#endif
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 2, time + 210);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 3, time + 240);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 4, time + 270);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 5, time + 300);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 6, time + 330);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(YCPA_GAMEJAM_SUB)
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 5, time + 660);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 4, time + 690);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 3, time + 720);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 2, time + 750);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 1, time + 780);
#else
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 5, time + 690);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 4, time + 720);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 3, time + 750);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 2, time + 780);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '8'), 1, time + 810);
#endif
    QueueYcpaSetDoorMotion(SHEN_NAME4('R', '5', '9', '8'), 61648, time + 360);
    QueueYcpaSetDoorMotion(SHEN_NAME4('R', '5', '9', '8'), 61647, time + 600);
    return time + 970;
#else
    QueueYcpaSetLevel(YCPA_R598, 5, time + 740);
    QueueYcpaSetLevel(YCPA_R598, 4, time + 770);
    QueueYcpaSetLevel(YCPA_R598, 3, time + 800);
    QueueYcpaSetLevel(YCPA_R598, 2, time + 830);
    QueueYcpaSetLevel(YCPA_R598, 1, time + 860);
    QueueYcpaSetLamp(YCPA_R598, 1, 1, time + 180);
    QueueYcpaSetLamp(YCPA_R598, 1, 0, time + 420);
    QueueYcpaSetLamp(YCPA_R598, 2, 1, time + 180);
    QueueYcpaSetLamp(YCPA_R598, 2, 0, time + 360);
    QueueYcpaSetLamp(YCPA_R598, 3, 1, time + 580);
    QueueYcpaSetLamp(YCPA_R598, 3, 0, time + 890);
    QueueYcpaSetDoorMotion(YCPA_R598, 0xf0d0, time + 360);
    QueueYcpaSetDoorMotion(YCPA_R598, 0xf0cf, time + 650);
    EVT_AT_SetSound(0x4b6, time + 330);
    EVT_AT_SetSound(0x4d3, time + 360);
    EVT_AT_SetSound(0x4b6, time + 625);
    EVT_AT_SetSound(0x4bc, time + 645);
    time += 1080;
    return time;
#endif
}
#if defined(YCPA_GAMEJAM_SUB)
int YcpaDepartureSuccess(YcpaWork *work) {
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 269.100006f, 121.599998f, 204.600006f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 270.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10004, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetCam(1800, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
    EVT_AT_SetCam(1801, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 210);
    FTBL.SetAnimatedObjectState(YCPA_R594, 1);
    work->state++;
    return 180;
}
int YcpaDepartureRetry(YcpaWork *work) {
    EVT_AT_SetCam(1802, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 20);
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 267.600006f, 121.599998f, 203.699997f, 20);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 270.0f, 20);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.100000001f, 0.0f, -1.0f, 20);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 20);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9994, 0.0f, 1.0f, 0x40000000, 20);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9987, 0.0f, 1.0f, 0x40000000, 20);
    QueueEventMessage("●青４階で降りたな…", 170, 60);
    QueueEventMessage("おい！早く追うぞ！", 230, 60);
    QueueEventMessage("●青ああ！", 290, 60);
    work->state = 0;
    FTBL.HLib_SetCurrentTaskTo(YcpaRootCallback);
    return 320;
}
#endif
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaElevatorDeparture() {
    EV_EnableCharacterDisplay(SHEN_NAME(YUA_));
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 256.1f, .y = 121.6f, .z = 205.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = 270.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .position = {.x = -0.5f, .y = 0.0f, .z = 0.6f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 266.5f, .y = 121.6f, .z = 207.9f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 270.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_BA6, .parent = YCPA_INVALID, .position = {.x = 265.6f, .y = 121.6f, .z = 206.9f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_BA6, .parent = YCPA_INVALID, .degrees = 202.5f, .delay = 0.0f};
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
        EventSetMotion cue{.cleanup = 0, .character = YCPA_RYO, .animation = 9996, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9996);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_REN, .animation = 9989, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9989);
    {
        EventSetMotion cue{.cleanup = 0,
            .character = YCPA_YUA,
            .animation = 10006,
            .frame = 30.0f,
            .speed = 1.0f,
            .flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED,
            .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10006);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10005;
        cue->frame = 0.0f;
        cue->speed = 0.7f;
        cue->flags = YCPA_MOTION_MIRRORED;
        cue->delay = 640.0f;
    }
    (void)GetMotionFrameCount(10005);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_BA6, .animation = 9986, .frame = 30.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(9986);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_BA6;
        cue->animation = 9985;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 640.0f;
    }
    (void)GetMotionFrameCount(9985);
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 1000,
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
        cue->camera = 1001;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 230.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1002;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 520.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1003;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 640.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1004;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 800.0f;
    }
    EVT_AT_SetVoice("0235C020", 0); // @text EN: "This place isn't popular these days,\nam I right?" | JA: "あなたのところ、\n最近はやってないようねぇ。"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 100.0f;
        std::memcpy(cue->voice, "0235H001", sizeof("0235H001"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 140.0f;
        std::memcpy(cue->voice, "0235H002", sizeof("0235H002"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 230.0f;
        std::memcpy(cue->voice, "0235C021", sizeof("0235C021"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 300.0f;
        std::memcpy(cue->voice, "0235C022", sizeof("0235C022"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 380.0f;
        std::memcpy(cue->voice, "0235C026", sizeof("0235C026"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 420.0f;
        std::memcpy(cue->voice, "0235H003", sizeof("0235H003"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 520.0f;
        std::memcpy(cue->voice, "0235B027", sizeof("0235B027"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 640.0f;
        std::memcpy(cue->voice, "0235C023", sizeof("0235C023"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 720.0f;
        std::memcpy(cue->voice, "0235H004", sizeof("0235H004"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 800.0f;
        std::memcpy(cue->voice, "0235B028", sizeof("0235B028"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 860.0f;
        std::memcpy(cue->voice, "0235A004", sizeof("0235A004"));
    }
    EVT_AT_SetPos(
        SHEN_NAME(RYO_), YCPA_INVALID, Vector3{.x = static_cast<float>(266.79999), .y = static_cast<float>(121.6), .z = static_cast<float>(203.39999)}, 1780);
    EVT_AT_SetAngY(SHEN_NAME(RYO_), YCPA_INVALID, static_cast<float>(0.0), 1780);
    EVT_AT_SetPos(SHEN_NAME(REN_), SHEN_NAME(RYO_), Vector3{.x = static_cast<float>(-0.1), .y = static_cast<float>(0.0), .z = static_cast<float>(-1.0)}, 1780);
    EVT_AT_SetAngY(SHEN_NAME(REN_), SHEN_NAME(RYO_), static_cast<float>(0.0), 1780);
    EVT_AT_SetPos(
        SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(268.79999), .y = static_cast<float>(121.6), .z = static_cast<float>(204.3)}, 890);
    EVT_AT_SetAngY(SHEN_NAME(YUA_), YCPA_INVALID, static_cast<float>(270.0), 890);
    EVT_AT_SetPos(SHEN_NAME(RYOB), SHEN_NAME(RYO_), Vector3{.x = static_cast<float>(0.0), .y = static_cast<float>(0.0), .z = static_cast<float>(0.0)}, 890);
    EVT_AT_SetAngY(SHEN_NAME(RYOB), SHEN_NAME(RYO_), static_cast<float>(0.0), 890);
    EVT_AT_SetPos(SHEN_NAME(YUAB), SHEN_NAME(YUA_), Vector3{.x = static_cast<float>(0.0), .y = static_cast<float>(0.0), .z = static_cast<float>(0.0)}, 890);
    EVT_AT_SetAngY(SHEN_NAME(YUAB), SHEN_NAME(YUA_), static_cast<float>(0.0), 890);
    (void)EVT_AT_SetMot(SHEN_NAME(RYO_), 9994, static_cast<float>(0.0), static_cast<float>(1.0), 0x40000000U, 1780);
    (void)EVT_AT_SetMot(SHEN_NAME(REN_), 9987, static_cast<float>(0.0), static_cast<float>(1.0), 0x40000000U, 1780);
    (void)EVT_AT_SetMot(SHEN_NAME(YUA_), 10004, static_cast<float>(0.0), static_cast<float>(1.0), 0x40000000U, 890);
    (void)EVT_AT_SetMot(SHEN_NAME(YUA_), 10004, static_cast<float>(450.0), static_cast<float>(1.0), 0x0U, 1290);
    YcpaCamera(1010, SHEN_NAME(RYOB), SHEN_NAME(RYOB), 0, 0, 890);
    YcpaCamera(1011, SHEN_NAME(YUAB), SHEN_NAME(YUAB), 0, 0, 1100);
    YcpaCamera(1012, SHEN_NAME(RYOB), SHEN_NAME(RYOB), 0, 0, 1780);
    EVT_AT_SetVoice("0235C027", 890);
    EVT_AT_SetVoice("0235A017", 1290); // @text EN: "She's using the elevator again." | JA: "また、エレベータに乗るのか…"
    EVT_AT_SetVoice("0235B029", 1370); // @text EN: "After her!" | JA: "追うぞ！"
    EVT_AT_SetVoice("0235A005", 1410); // @text EN: "Yeah." | JA: "ああ。"
    EVT_AT_SetVoice("0235C028", 1470); // @text EN: "Ah, yes=@" | JA: "ポチッと…"
    EVT_AT_SetVoice("0235B044", 1840);
    EVT_AT_SetVoice("0235B030", 1880); // @text EN: "She got off on the first floor." | JA: "１階で降りたみてぇだな。"
    EVT_AT_SetVoice("0235A018", 1960); // @text EN: "We'll go down too." | JA: "俺たちも降りよう。"
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->mode = 1;
        cue->delay = 1630.0f;
    }
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 2, 1100);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 3, 1130);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 4, 1160);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 5, 1190);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 6, 1220);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 5, 1630);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 4, 1660);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 3, 1690);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 2, 1720);
    (void)QueueYcpaSetLevel(SHEN_NAME(R598), 1, 1750);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 1, 1, 1070);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 1, 0, 1310);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 2, 1, 1070);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 2, 0, 1250);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 3, 1, 1470);
    (void)QueueYcpaSetLamp(SHEN_NAME(R598), 3, 0, 1780);
    (void)QueueYcpaSetDoorMotion(SHEN_NAME(R598), 61648, 1250);
    (void)QueueYcpaSetDoorMotion(SHEN_NAME(R598), 61647, 1540);
    (void)EVT_AT_SetSound(0x4B6u, 1220);
    (void)EVT_AT_SetSound(0x4D3u, 1250);
    (void)EVT_AT_SetSound(0x4B6u, 1515);
    (void)EVT_AT_SetSound(0x4BCu, 1535);
    return 1970;
}
#endif



#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_DEPARTURE)
int YcpaStreetCorner(YcpaWork *work) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 177.5f, 100.0f, 137.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 178.0f, 100.0f, 138.0f, 1050);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 0.0f, 1050);
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 178.0f, 100.0f, 138.0f, 1140);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 0.0f, 1140);
#else
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 177.899994f, 100.0f, 135.699997f, 1070);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 90.0f, 1070);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.5f, 0.0f, 0.400000006f, 0);
#else
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_RYO), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_REN), 0, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(YCPA_YUA), 0, 1, 0);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 177.5f, 100, 137, 0);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 0);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 178, 100, 138, 1000);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 0, 1000);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 177.9f, 100, 135.7f, 1050);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 90, 1050);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, 0.5f, 0, 0.4f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), 0xffffffffU, 0.5f, 0.0f, 0.400000006f, 1050);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), 0xffffffffU, 0.0f, 1050);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 168.699997f, 100.0f, 130.399994f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 45.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 168.399994f, 100.0f, 131.399994f, 1050);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 75.0f, 1050);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 166.300003f, 100.0f, 130.800003f, 1070);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 67.5f, 1070);
    EVT_AT_SetPos(SHEN_NAME4('T', 'B', '3', '_'), 0xffffffffU, 168.699997f, 100.0f, 128.600006f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('T', 'B', '3', '_'), 0xffffffffU, 90.0f, 0);
#else
    EVT_AT_SetPos(YCPA_REN, 0xffffffff, 0.5f, 0, 0.4f, 1000);
    EVT_AT_SetAngY(YCPA_REN, 0xffffffff, 0, 1000);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 168.7f, 100, 130.4f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 45, 0);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 168.4f, 100, 131.4f, 1000);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 75, 1000);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 166.3f, 100, 130.8f, 1020);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 67.5f, 1020);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 168.3f, 100, 131.7f, 1000);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 67.5f, 1000);
    EVT_AT_SetPos(YCPA_TB3, 0xffffffff, 168.7f, 100, 128.6f, 0);
    EVT_AT_SetAngY(YCPA_TB3, 0xffffffff, 90, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), SHEN_NAME4('Y', 'U', 'A', '_'), -90.0f, 720);
#else
    EVT_AT_SetAngY(YCPA_YUA, YCPA_YUA, -90, 820);
#endif
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9996, 0.0f, 1.0f, 0x60000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 10044, 0.0f, 1.0f, 0x60000000, 1050);
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 10044, 25.0f, 0.0f, 0x64000000, 1140);
#else
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 10050, 0.0f, 1.0f, 0x40000000, 1070);
#endif
#else
    EVT_AT_SetMot(YCPA_RYO, 10044, 0, 1, 0x60000000, 1000);
    EVT_AT_SetMot(YCPA_RYO, 10050, 0, 1, 0x40000000, 1050);
#endif
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9989, 0.0f, 1.0f, 0x60000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 10039, 0.0f, 1.0f, 0x60000000, 1050);
#else
    EVT_AT_SetMot(YCPA_REN, 10039, 0, 1, 0x60000000, 1020);
#endif
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10008, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10007, 0.0f, 0.899999976f, 0x60000000, 720);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10048, 0.0f, 1.0f, 0x40000000, 1050);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10007, 110.0f, 0.800000012f, 0x60000000, 1070);
#else
    EVT_AT_SetMot(YCPA_YUA, 10007, 0, 0.9f, 0x60000000, 820);
    EVT_AT_SetMot(YCPA_YUA, 10048, 0, 1, 0x40000000, 1000);
    EVT_AT_SetMot(YCPA_YUA, 10007, 110, 0.6f, 0x60000000, 1020);
#endif
    EVT_AT_SetMot(SHEN_NAME4('T', 'B', '3', '_'), 10003, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('T', 'B', '3', '_'), 10002, 0.0f, 1.0f, 0, 720);
#else
    EVT_AT_SetMot(YCPA_TB3, 10002, 0, 1, 0, 820);
#endif
    EVT_AT_SetCam(1100, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1101, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 180);
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetCam(1102, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 480);
#else
    EVT_AT_SetCam(1108, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 300);
    EVT_AT_SetCam(1102, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 420);
#endif
    EVT_AT_SetCam(1103, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 720);
    EVT_AT_SetCam(1104, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 900);
    EVT_AT_SetCam(1105, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 1050);
    EVT_AT_SetCam(1106, 0xffffffffU, 0xffffffffU, 0, 0, 1070);
#if defined(YCPA_GAMEJAM_SUB)
    EVT_AT_SetCam(1107, 0xffffffffU, 0xffffffffU, 0, 0, 1140);
#endif
    QueueEventMessage("この間頼んどいた、ナイフは入ったのかしら？", 0, 60);
    QueueEventMessage("ハイハイ、もちろんです。", 60, 60);
    QueueEventMessage("先ほど、お部屋の方に＆お届けしておきました", 120, 60);
    QueueEventMessage("あらぁ、気が利くわね。＆ありがと。", 180, 60);
    QueueEventMessage("いつもごひいきにして＆頂いてますから、", 240, 60);
    QueueEventMessage("それくらいのことは当然です。", 300, 60);
    QueueEventMessage("ナイフ集めが趣味かよ…", 420, 60);
    QueueEventMessage("オカマのクセによぉ。", 480, 60);
    QueueEventMessage("●青おい、聞こえるぞ…！", 540, 60);
    QueueEventMessage("あー、わかってるよ。", 600, 60);
    QueueEventMessage("また寄るわね。", 720, 60);
    QueueEventMessage("まいど！ありがとうございます！", 780, 60);
    QueueEventMessage("おら！行くぞ！", 900, 60);
    QueueEventMessage("●青ああ。", 960, 60);
    QueueEventMessage("こっちじゃなかったわ。", 1070, 60);
#if defined(YCPA_GAMEJAM_SUB)
    QueueEventMessage("やべっ！", 1140, 60);
    QueueSkQteWait(&work->qteElapsed, 4, 20, 20, YcpaRestartReturn, 0, 1150);
#else
    QueueSkQteWait(&work->qteElapsed, 64, 30, 20, YcpaRestartReturn, 0, 1090);
#endif
#else
    EVT_AT_SetCam(1101, YCPA_YUAB, YCPA_YUAB, 0, 0, 240);
    EVT_AT_SetCam(1108, YCPA_YUAB, YCPA_YUAB, 0, 0, 320);
    EVT_AT_SetCam(1102, YCPA_RYOB, YCPA_RYOB, 0, 0, 560);
    EVT_AT_SetCam(1103, YCPA_RYOB, YCPA_RYOB, 0, 0, 820);
    EVT_AT_SetCam(1104, YCPA_RYOB, YCPA_RYOB, 0, 0, 940);
    EVT_AT_SetCam(1105, YCPA_RYOB, YCPA_RYOB, 0, 0, 1000);
    EVT_AT_SetCam(1106, 0xffffffff, 0xffffffff, 0, 0, 1020);
    EVT_AT_SetVoice("0235C009", 0);
    EVT_AT_SetVoice("0235F001", 80);
    EVT_AT_SetVoice("0235F002", 140);
    EVT_AT_SetVoice("0235C010", 240);
    EVT_AT_SetVoice("0235F003", 320);
    EVT_AT_SetVoice("0235C011", 440);
    EVT_AT_SetVoice("0235B011", 560);
    EVT_AT_SetVoice("0235B012", 640);
    EVT_AT_SetVoice("0235A009", 700);
    EVT_AT_SetVoice("0235B013", 760);
    EVT_AT_SetVoice("0235C012", 820);
    EVT_AT_SetVoice("0235F004", 860);
    EVT_AT_SetVoice("0235B014", 940);
    EVT_AT_SetVoice("0235A005", 970);
    EVT_AT_SetVoice("0235C013", 1020);
    QueueSkQteWait(&work->qteElapsed, 64, 30, 20, YcpaRestartReturn, 0, 1060);
#endif
    return 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaStreetCorner(YcpaWork &work) {
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(RYO_)), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(RYO_)), 0, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(REN_)), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(REN_)), 0, 1, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(YUA_)), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(SHEN_NAME(YUA_)), 0, 1, 0);
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 177.5f, .y = 100.0f, .z = 137.0f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    EVT_AT_SetPos(SHEN_NAME(RYO_), YCPA_INVALID, Vector3{.x = static_cast<float>(178.0), .y = static_cast<float>(100.0), .z = static_cast<float>(138.0)}, 1000);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->parent = YCPA_INVALID;
        cue->degrees = 0.0f;
        cue->delay = 1000.0f;
    }
    EVT_AT_SetPos(
        SHEN_NAME(RYO_), YCPA_INVALID, Vector3{.x = static_cast<float>(177.89999), .y = static_cast<float>(100.0), .z = static_cast<float>(135.7)}, 1050);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->parent = YCPA_INVALID;
        cue->degrees = 90.0f;
        cue->delay = 1050.0f;
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .position = {.x = 0.5f, .y = 0.0f, .z = 0.4f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    EVT_AT_SetPos(
        SHEN_NAME(REN_), YCPA_INVALID, Vector3{.x = static_cast<float>(0.5), .y = static_cast<float>(0.0), .z = static_cast<float>(0.40000001)}, 1000);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->parent = YCPA_INVALID;
        cue->degrees = 0.0f;
        cue->delay = 1000.0f;
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 168.7f, .y = 100.0f, .z = 130.4f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 45.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    EVT_AT_SetPos(
        SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(168.39999), .y = static_cast<float>(100.0), .z = static_cast<float>(131.39999)}, 1000);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_INVALID;
        cue->degrees = 75.0f;
        cue->delay = 1000.0f;
    }
    EVT_AT_SetPos(SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(166.3), .y = static_cast<float>(100.0), .z = static_cast<float>(130.8)}, 1020);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_INVALID;
        cue->degrees = 67.5f;
        cue->delay = 1020.0f;
    }
    EVT_AT_SetPos(SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(168.3), .y = static_cast<float>(100.0), .z = static_cast<float>(131.7)}, 1000);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_INVALID;
        cue->degrees = 67.5f;
        cue->delay = 1000.0f;
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_TB3, .parent = YCPA_INVALID, .position = {.x = 168.7f, .y = 100.0f, .z = 128.6f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_TB3, .parent = YCPA_INVALID, .degrees = 90.0f, .delay = 0.0f};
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
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_YUA;
        cue->degrees = -90.0f;
        cue->delay = 820.0f;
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
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 10044;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 1000.0f;
    }
    (void)GetMotionFrameCount(10044);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 10050;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 1050.0f;
    }
    (void)GetMotionFrameCount(10050);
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
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 10039;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 1020.0f;
    }
    (void)GetMotionFrameCount(10039);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_YUA, .animation = 10008, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10008);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10007;
        cue->frame = 0.0f;
        cue->speed = 0.9f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 820.0f;
    }
    (void)GetMotionFrameCount(10007);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10048;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 1000.0f;
    }
    (void)GetMotionFrameCount(10048);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10007;
        cue->frame = 110.0f;
        cue->speed = 0.6f;
        cue->flags = YCPA_MOTION_NO_BLEND | YCPA_MOTION_MIRRORED;
        cue->delay = 1020.0f;
    }
    (void)GetMotionFrameCount(10007);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_TB3, .animation = 10003, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10003);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_TB3;
        cue->animation = 10002;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = 0;
        cue->delay = 820.0f;
    }
    (void)GetMotionFrameCount(10002);
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 1100,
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
        cue->camera = 1101;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 240.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1108;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 320.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1102;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 560.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1103;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 820.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1104;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 940.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1105;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 1000.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1106;
        cue->eye = YCPA_INVALID;
        cue->target = YCPA_INVALID;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 1020.0f;
    }
    EVT_AT_SetVoice("0235C009", 0); // @text EN: "So, did you get that knife I asked for?" | JA: "この間頼んどいた、\nナイフは入ったのかしら？"
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 80.0f;
        std::memcpy(cue->voice, "0235F001", sizeof("0235F001"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 140.0f;
        std::memcpy(cue->voice, "0235F002", sizeof("0235F002"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 240.0f;
        std::memcpy(cue->voice, "0235C010", sizeof("0235C010"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 320.0f;
        std::memcpy(cue->voice, "0235F003", sizeof("0235F003"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 440.0f;
        std::memcpy(cue->voice, "0235C011", sizeof("0235C011"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 560.0f;
        std::memcpy(cue->voice, "0235B011", sizeof("0235B011"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 640.0f;
        std::memcpy(cue->voice, "0235B012", sizeof("0235B012"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 700.0f;
        std::memcpy(cue->voice, "0235A009", sizeof("0235A009"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 760.0f;
        std::memcpy(cue->voice, "0235B013", sizeof("0235B013"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 820.0f;
        std::memcpy(cue->voice, "0235C012", sizeof("0235C012"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 860.0f;
        std::memcpy(cue->voice, "0235F004", sizeof("0235F004"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 940.0f;
        std::memcpy(cue->voice, "0235B014", sizeof("0235B014"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 970.0f;
        std::memcpy(cue->voice, "0235A005", sizeof("0235A005"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 1020.0f;
        std::memcpy(cue->voice, "0235C013", sizeof("0235C013"));
    }
    QueueSkQteWait(&work.qteElapsed, 64, 30, 20, YcpaStreetQteSuccess, nullptr, 1060);
    return 0;
}
#endif



#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_MARKET)
int YcpaMarketConversation(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_CharaDisp(SHEN_NAME4('K', 'Y', 'X', '_'), 0, 1);
    EVT_AT_CharaDisp(SHEN_NAME4('K', 'Y', 'X', '_'), 120, 0);
    EVT_AT_CharaDisp(SHEN_NAME4('K', 'Y', 'X', '_'), 270, 1);
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 193.399994f, 100.0f, 99.1999969f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 180.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.699999988f, 0.0f, -0.5f, 0);
#else
    Vector3 position;
    Vector3i rotation;
    EVT_AT_CharaDisp(YCPA_AM1, 0, 1);
    EVT_AT_CharaDisp(YCPA_AM1, 120, 0);
    EVT_AT_CharaDisp(YCPA_AM1, 280, 1);
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 193.4f, 100, 99.2f, 0);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 180, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, -0.7f, 0, -0.5f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 188.5f, 100.0f, 92.5999985f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 0.0f, 0);
#if defined(YCPA_GAMEJAM_SUB)
#else
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 200.5f, 100.0f, 97.0f, 940);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 270.0f, 940);
#endif
    EVT_AT_SetPos(SHEN_NAME4('K', 'Y', 'X', '_'), 0xffffffffU, 190.0f, 100.0f, 91.3000031f, 120);
    EVT_AT_SetAngY(SHEN_NAME4('K', 'Y', 'X', '_'), 0xffffffffU, 150.0f, 120);
#else
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 188.5f, 100, 92.6f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 0, 0);
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 197.5f, 100, 97, 860);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 270, 860);
    EVT_AT_SetPos(YCPA_AM1, 0xffffffff, 190, 100, 91.3f, 120);
    EVT_AT_SetAngY(YCPA_AM1, 0xffffffff, 150, 120);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9998, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9991, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9997, 0.0f, 1.10000002f, 0x40000000, 270);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9990, 0.0f, 1.10000002f, 0x40000000, 270);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9997, 950.0f, 1.0f, 0x40000000, 940);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9990, 950.0f, 1.0f, 0x40000000, 940);
#else
    EVT_AT_SetMot(YCPA_RYO, 9997, 0, 1.1f, 0x40000000, 280);
    EVT_AT_SetMot(YCPA_REN, 9990, 0, 1.1f, 0x40000000, 280);
    EVT_AT_SetMot(YCPA_RYO, 9997, 950, 1, 0x40000000, 860);
    EVT_AT_SetMot(YCPA_REN, 9990, 950, 1, 0x40000000, 860);
#endif
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10027, 0.0f, 1.0f, 0x40000000, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10028, 0.0f, 1.0f, 0x40000000, 820);
    EVT_AT_SetMot(SHEN_NAME4('K', 'Y', 'X', '_'), 10025, 0.0f, 0.800000012f, 0x40000000, 120);
#else
    EVT_AT_SetMot(YCPA_YUA, 10028, 0, 1, 0x40000000, 790);
    EVT_AT_SetMot(YCPA_AM1, 10051, 0, 0.7f, 0x40000000, 120);
#endif
    EVT_AT_SetCam(1400, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
    EVT_AT_SetCam(1401, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 90);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetCam(1402, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 270);
    EVT_AT_SetCam(1403, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 430);
    EVT_AT_SetCam(1404, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 820);
    EVT_AT_SetCam(1405, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 940);
    QueueEventMessage("ああ、おいしい…", 90, 60);
    QueueEventMessage("優雅なひとときって＆感じね…ふぅ…", 150, 60);
    QueueEventMessage("なんだぁ、ありゃ", 270, 60);
    QueueEventMessage("あーじれってぇ！＆もう、締め上げて吐かせようぜ！", 330, 90);
    QueueEventMessage("●青待て！もう少し様子を見よう。", 430, 60);
    QueueEventMessage("ちっ…", 500, 60);
    QueueEventMessage("●青だいたい、お前が尾行するって、＆言い出したんだぞ。", 600, 60);
    QueueEventMessage("あーそうかよ。", 750, 60);
    QueueEventMessage("ああ、おいしかった。", 820, 60);
    QueueEventMessage("●青よし、行くぞ！", 940, 60);
    QueueEventMessage("ああ…", 1000, 60);
    return 1030;
#else
    EVT_AT_SetCam(1402, YCPA_RYOB, YCPA_RYOB, 0, 0, 280);
    EVT_AT_SetCam(1403, YCPA_RYOB, YCPA_RYOB, 0, 0, 420);
    EVT_AT_SetCam(1404, YCPA_RYOB, YCPA_RYOB, 0, 0, 790);
    EVT_AT_SetCam(1405, YCPA_RYOB, YCPA_RYOB, 0, 0, 860);
    EVT_AT_SetVoice("0235C034", 90);
    EVT_AT_SetVoice("0235C035", 150);
    EVT_AT_SetVoice("0235B051", 280);
    EVT_AT_SetVoice("0235B052", 340);
    EVT_AT_SetVoice("0235A035", 420);
    EVT_AT_SetVoice("0235B053", 480);
    EVT_AT_SetVoice("0235A036", 520);
    EVT_AT_SetVoice("0235B054", 620);
    EVT_AT_SetVoice("0235B055", 660);
    EVT_AT_SetVoice("0235C036", 790);
    EVT_AT_SetVoice("0235A037", 860);
    EVT_AT_SetVoice("0235B039", 890);
    EVT_AT_SetVoice("0235B056", 900);
    position.x = 0.17f;
    position.y = -0.03f;
    position.z = -0.05f;
    rotation.x = 0;
    rotation.y = 0x4000;
    rotation.z = 0;
    Queue_EVT_AT_Cling(YCPA_CUP, YCPA_YUA, 14, &position, &rotation, 0, 0);
    EVT_AT_CharaDisp(YCPA_CUP, 790, 1);
    Queue_EVT_AT_Cling(YCPA_CUP, 0, 0, 0, 0, 900, 1);
    return 900;
#endif
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaMarketConversation() {
    EV_DisableCharacterDisplay(SHEN_NAME(AM1_));
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_AM1;
        cue->mode = 0;
        cue->delay = 120.0f;
    }
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_AM1;
        cue->mode = 1;
        cue->delay = 280.0f;
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 193.4f, .y = 100.0f, .z = 99.2f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = 180.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .position = {.x = -0.7f, .y = 0.0f, .z = -0.5f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_REN, .parent = YCPA_RYO, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 188.5f, .y = 100.0f, .z = 92.6f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 0.0f, .delay = 0.0f};
        EVT_AT_SetAngY_Callback(&cue);
    }
    EVT_AT_SetPos(SHEN_NAME(YUA_), YCPA_INVALID, Vector3{.x = static_cast<float>(197.5), .y = static_cast<float>(100.0), .z = static_cast<float>(97.0)}, 860);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->parent = YCPA_INVALID;
        cue->degrees = 270.0f;
        cue->delay = 860.0f;
    }
    EVT_AT_SetPos(
        SHEN_NAME(AM1_), YCPA_INVALID, Vector3{.x = static_cast<float>(190.0), .y = static_cast<float>(100.0), .z = static_cast<float>(91.300003)}, 120);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_AM1;
        cue->parent = YCPA_INVALID;
        cue->degrees = 150.0f;
        cue->delay = 120.0f;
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
        cue->speed = 1.1f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 280.0f;
    }
    (void)GetMotionFrameCount(9997);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 9990;
        cue->frame = 0.0f;
        cue->speed = 1.1f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 280.0f;
    }
    (void)GetMotionFrameCount(9990);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 9997;
        cue->frame = 950.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 860.0f;
    }
    (void)GetMotionFrameCount(9997);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 9990;
        cue->frame = 950.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 860.0f;
    }
    (void)GetMotionFrameCount(9990);
    {
        EventSetMotion cue{.cleanup = 0, .character = YCPA_YUA, .animation = 10027, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10027);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10028;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 790.0f;
    }
    (void)GetMotionFrameCount(10028);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_AM1;
        cue->animation = 10051;
        cue->frame = 0.0f;
        cue->speed = 0.7f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 120.0f;
    }
    (void)GetMotionFrameCount(10051);
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 1400,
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
        cue->camera = 1401;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 90.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1402;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 280.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1403;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 420.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1404;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 790.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1405;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 860.0f;
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 90.0f;
        std::memcpy(cue->voice, "0235C034", sizeof("0235C034"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 150.0f;
        std::memcpy(cue->voice, "0235C035", sizeof("0235C035"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 280.0f;
        std::memcpy(cue->voice, "0235B051", sizeof("0235B051"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 340.0f;
        std::memcpy(cue->voice, "0235B052", sizeof("0235B052"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 420.0f;
        std::memcpy(cue->voice, "0235A035", sizeof("0235A035"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 480.0f;
        std::memcpy(cue->voice, "0235B053", sizeof("0235B053"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 520.0f;
        std::memcpy(cue->voice, "0235A036", sizeof("0235A036"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 620.0f;
        std::memcpy(cue->voice, "0235B054", sizeof("0235B054"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 660.0f;
        std::memcpy(cue->voice, "0235B055", sizeof("0235B055"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 790.0f;
        std::memcpy(cue->voice, "0235C036", sizeof("0235C036"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 860.0f;
        std::memcpy(cue->voice, "0235A037", sizeof("0235A037"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 890.0f;
        std::memcpy(cue->voice, "0235B039", sizeof("0235B039"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 900.0f;
        std::memcpy(cue->voice, "0235B056", sizeof("0235B056"));
    }
    {
        EventCling cue{.cleanup = 0,
            .target = YCPA_CUP,
            .character = YCPA_YUA,
            .bone = 14,
            .position = {.x = 0.17f, .y = 0.0f, .z = -0.05f},
            .rotation = {.x = 0, .y = 16384, .z = 0},
            .mode = YCPA_ATTACH_OBJECT,
            .delay = 0.0f};
        EVT_AT_Cling(&cue);
    }
    {
        StepObjectDisplayWork *const cue = static_cast<StepObjectDisplayWork *>(YcpaQueueRecord(EVT_AT_ObjectDisp_Callback, sizeof(StepObjectDisplayWork)));
        cue->cleanup = 1;
        cue->character = YCPA_CUP;
        cue->mode = 1;
        cue->delay = 790.0f;
    }
    {
        EventCling *const cue = static_cast<EventCling *>(YcpaQueueRecord(EVT_AT_Cling, sizeof(EventCling)));
        cue->cleanup = 1;
        cue->target = YCPA_CUP;
        cue->character = shen_name{};
        cue->mode = YCPA_DETACH_OBJECT;
        cue->delay = 900.0f;
    }
    return 900;
}
#endif



#if defined(SHENMUE_EVENT_OVERLAY) && defined(YCPA_NATIVE_ARRIVAL)
int YcpaElevatorArrival(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 294.0f, 100.0f, 91.3000031f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 180.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.5f, 0.0f, 0.400000006f, 0);
#else
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 294, 100, 91.3f, 0);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 180, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, 0.5f, 0, 0.4f, 0);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 295.299988f, 100.0f, 100.400002f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', '_'), 0xffffffffU, 180.0f, 0);
#else
    EVT_AT_SetPos(YCPA_YUA, 0xffffffff, 295.3f, 100, 100.4f, 0);
    EVT_AT_SetAngY(YCPA_YUA, 0xffffffff, 180, 0);
#endif
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 0);
    EVT_AT_SetPos(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0.0f, 0.0f, 0);
    EVT_AT_SetAngY(SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', '_'), 0.0f, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9996, 0.0f, 1.0f, 0x60000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9989, 0.0f, 1.0f, 0x60000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10004, 0.0f, 1.0f, 0x40000000, 0);
    EVT_AT_SetMot(SHEN_NAME4('R', 'Y', 'O', '_'), 9994, 0.0f, 1.0f, 0x40000000, 780);
    EVT_AT_SetMot(SHEN_NAME4('R', 'E', 'N', '_'), 9987, 0.0f, 1.0f, 0x40000000, 780);
    EVT_AT_SetMot(SHEN_NAME4('Y', 'U', 'A', '_'), 10004, 450.0f, 1.0f, 0, 400);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 296.0f, 100.0f, 99.5999985f, 780);
    EVT_AT_SetAngY(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, 270.0f, 780);
    EVT_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), -0.100000001f, 0.0f, -1.0f, 780);
#else
    EVT_AT_SetPos(YCPA_RYO, 0xffffffff, 296, 100, 99.6f, 780);
    EVT_AT_SetAngY(YCPA_RYO, 0xffffffff, 270, 780);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, -0.1f, 0, -1, 780);
#endif
    EVT_AT_SetAngY(SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('R', 'Y', 'O', '_'), 0.0f, 780);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventMessage("●青４階で降りたな…", 880, 60);
    QueueEventMessage("おい！早く追うぞ！", 940, 60);
    QueueEventMessage("●青ああ！", 1000, 60);
#else
    EVT_AT_SetVoice("0235C044", 0);
    EVT_AT_SetVoice("0235C045", 570);
    EVT_AT_SetVoice("0235B063", 840);
    EVT_AT_SetVoice("0235A041", 880);
    EVT_AT_SetVoice("0235B064", 920);
    EVT_AT_SetVoice("0235A042", 980);
#endif
    EVT_AT_SetCam(1800, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 0);
    EVT_AT_SetCam(1801, SHEN_NAME4('Y', 'U', 'A', 'B'), SHEN_NAME4('Y', 'U', 'A', 'B'), 0, 0, 210);
    EVT_AT_SetCam(1802, SHEN_NAME4('R', 'Y', 'O', 'B'), SHEN_NAME4('R', 'Y', 'O', 'B'), 0, 0, 780);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 6, 0);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 5, 210);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 4, 240);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 3, 270);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 2, 300);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 1, 330);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 2, 660);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 3, 690);
    QueueYcpaSetLevel(SHEN_NAME4('R', '5', '9', '4'), 4, 720);
    QueueYcpaSetDoorMotion(SHEN_NAME4('R', '5', '9', '4'), 61648, 360);
    QueueYcpaSetDoorMotion(SHEN_NAME4('R', '5', '9', '4'), 61647, 600);
#else
    QueueYcpaSetLevel(YCPA_R594, 2, 690);
    QueueYcpaSetLevel(YCPA_R594, 3, 720);
    QueueYcpaSetLevel(YCPA_R594, 4, 750);
    QueueYcpaSetLamp(YCPA_R594, 0, 1, 190);
    QueueYcpaSetLamp(YCPA_R594, 0, 0, 420);
    QueueYcpaSetLamp(YCPA_R594, 3, 1, 190);
    QueueYcpaSetLamp(YCPA_R594, 3, 0, 330);
    QueueYcpaSetLamp(YCPA_R594, 2, 1, 570);
    QueueYcpaSetLamp(YCPA_R594, 2, 0, 780);
    QueueYcpaSetDoorMotion(YCPA_R594, 0xf0d0, 360);
    QueueYcpaSetDoorMotion(YCPA_R594, 0xf0cf, 600);
    EVT_AT_SetSound(0x4b6, 330);
    EVT_AT_SetSound(0x4d3, 360);
    EVT_AT_SetSound(0x4bc, 620);
    EVT_AT_SetSound(0x4b6, 620);
#endif
    return 970;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaElevatorArrival() {
    {
        EventSetPosition cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .position = {.x = 294.0f, .y = 100.0f, .z = 91.3f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_RYO, .parent = YCPA_INVALID, .degrees = 180.0f, .delay = 0.0f};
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
        EventSetPosition cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .position = {.x = 295.3f, .y = 100.0f, .z = 100.4f}, .delay = 0.0f};
        EVT_AT_SetPosRot(&cue);
    }
    {
        EventSetAngle cue{.cleanup = 0, .character = YCPA_YUA, .parent = YCPA_INVALID, .degrees = 180.0f, .delay = 0.0f};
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
        EventSetMotion cue{.cleanup = 0, .character = YCPA_YUA, .animation = 10004, .frame = 0.0f, .speed = 1.0f, .flags = YCPA_MOTION_NO_BLEND, .delay = 0.0f};
        EVT_AT_SetMot_Callback(&cue);
    }
    (void)GetMotionFrameCount(10004);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->animation = 9994;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 780.0f;
    }
    (void)GetMotionFrameCount(9994);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->animation = 9987;
        cue->frame = 0.0f;
        cue->speed = 1.0f;
        cue->flags = YCPA_MOTION_NO_BLEND;
        cue->delay = 780.0f;
    }
    (void)GetMotionFrameCount(9987);
    {
        EventSetMotion *const cue = static_cast<EventSetMotion *>(YcpaQueueRecord(EVT_AT_SetMot_Callback, sizeof(EventSetMotion)));
        cue->cleanup = 1;
        cue->character = YCPA_YUA;
        cue->animation = 10004;
        cue->frame = 450.0f;
        cue->speed = 1.0f;
        cue->flags = 0;
        cue->delay = 400.0f;
    }
    (void)GetMotionFrameCount(10004);
    EVT_AT_SetPos(
        SHEN_NAME(RYO_), YCPA_INVALID, Vector3{.x = static_cast<float>(296.0), .y = static_cast<float>(100.0), .z = static_cast<float>(99.599998)}, 780);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_RYO;
        cue->parent = YCPA_INVALID;
        cue->degrees = 270.0f;
        cue->delay = 780.0f;
    }
    EVT_AT_SetPos(SHEN_NAME(REN_), SHEN_NAME(RYO_), Vector3{.x = static_cast<float>(-0.1), .y = static_cast<float>(0.0), .z = static_cast<float>(-1.0)}, 780);
    {
        EventSetAngle *const cue = static_cast<EventSetAngle *>(YcpaQueueRecord(EVT_AT_SetAngY_Callback, sizeof(EventSetAngle)));
        cue->cleanup = 1;
        cue->character = YCPA_REN;
        cue->parent = YCPA_RYO;
        cue->degrees = 0.0f;
        cue->delay = 780.0f;
    }
    EVT_AT_SetVoice("0235C044", 0);
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 570.0f;
        std::memcpy(cue->voice, "0235C045", sizeof("0235C045"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 840.0f;
        std::memcpy(cue->voice, "0235B063", sizeof("0235B063"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 880.0f;
        std::memcpy(cue->voice, "0235A041", sizeof("0235A041"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 920.0f;
        std::memcpy(cue->voice, "0235B064", sizeof("0235B064"));
    }
    {
        EventSetVoice *const cue = static_cast<EventSetVoice *>(YcpaQueueRecord(EVT_AT_SetVoice_Callback, sizeof(EventSetVoice)));
        cue->cleanup = 1;
        cue->mode = YCPA_VOICE_FORCE_PLAYBACK;
        cue->delay = 980.0f;
        std::memcpy(cue->voice, "0235A042", sizeof("0235A042"));
    }
    {
        EventSetCamera cue{.cleanup = 0,
            .camera = 1800,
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
        cue->camera = 1801;
        cue->eye = YCPA_YUAB;
        cue->target = YCPA_YUAB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 210.0f;
    }
    {
        EventSetCamera *const cue = static_cast<EventSetCamera *>(YcpaQueueRecord(EVT_AT_SetCam_Callback, sizeof(EventSetCamera)));
        cue->cleanup = 1;
        cue->camera = 1802;
        cue->eye = YCPA_RYOB;
        cue->target = YCPA_RYOB;
        cue->context = 0;
        cue->reserved11[0] = std::byte{0};
        cue->reserved11[1] = std::byte{0};
        cue->reserved11[2] = std::byte{0};
        cue->angle = 0.0f;
        cue->delay = 780.0f;
    }
    SetCurrentElevatorFloor(SHEN_NAME(R594), 6);
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 5;
        cue->delay = 210;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 4;
        cue->delay = 240;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 3;
        cue->delay = 270;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 2;
        cue->delay = 300;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 1;
        cue->delay = 330;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 2;
        cue->delay = 690;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 3;
        cue->delay = 720;
    }
    {
        YcpaLevelWork *const cue = static_cast<YcpaLevelWork *>(YcpaQueueRecord(YcpaSetLevelCallback, sizeof(YcpaLevelWork)));
        cue->cleanup = 1;
        cue->elevator = YCPA_R594;
        cue->floor = 4;
        cue->delay = 750;
    }
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 0, 1, 190);
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 0, 0, 420);
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 3, 1, 190);
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 3, 0, 330);
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 2, 1, 570);
    (void)QueueYcpaSetLamp(SHEN_NAME(R594), 2, 0, 780);
    {
        YcpaDoorMotionWork *const cue = static_cast<YcpaDoorMotionWork *>(YcpaQueueRecord(YcpaSetDoorMotionCallback, sizeof(YcpaDoorMotionWork)));
        cue->cleanup = 1;
        cue->door = YCPA_R594;
        cue->animation = 61648;
        cue->delay = 360;
    }
    {
        YcpaDoorMotionWork *const cue = static_cast<YcpaDoorMotionWork *>(YcpaQueueRecord(YcpaSetDoorMotionCallback, sizeof(YcpaDoorMotionWork)));
        cue->cleanup = 1;
        cue->door = YCPA_R594;
        cue->animation = 61647;
        cue->delay = 600;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 1206;
        cue->delay = 330.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 1235;
        cue->delay = 360.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 1212;
        cue->delay = 620.0f;
    }
    {
        EventSetSound *const cue = static_cast<EventSetSound *>(YcpaQueueRecord(EVT_AT_SetSound_Callback, sizeof(EventSetSound)));
        cue->cleanup = 1;
        cue->sound = 1206;
        cue->delay = 620.0f;
    }
    return 970;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)


} // namespace shenmue::s2::areas
#endif
