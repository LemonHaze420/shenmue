#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define YCPA_BRIEF_105_PLAYER_Z 92.9000015f
#else
#define YCPA_BRIEF_105_PLAYER_Z 91.5f
#endif
#define YCPA_BRIEF_ACTOR_VALUES \
    269.200012f, 100.0f, 203.699997f, 90.0f, \
    270.0f, 100.0f, 202.800003f, 135.0f, \
    250.899994f, 100.099998f, 200.0f, 0.0f, \
    251.800003f, 100.099998f, 200.0f, 22.5f, \
    200.5f, 100.0f, 181.800003f, 45.0f, \
    201.199997f, 100.0f, 180.600006f, 45.0f, \
    182.300003f, 100.0f, 130.699997f, 270.0f, \
    201.199997f, 100.0f, 180.600006f, 45.0f, \
    221.5f, 100.0f, 113.0f, 247.5f, \
    201.199997f, 100.0f, 180.600006f, 45.0f, \
    292.100006f, 100.0f, YCPA_BRIEF_105_PLAYER_Z, 337.5f, \
    201.199997f, 100.0f, 180.600006f, 45.0f, \
    295.899994f, 114.400002f, 100.400002f, 0.0f, \
    201.199997f, 100.0f, 180.600006f, 45.0f,

#if defined(YCPA_GAMEJAM_SUB)
#define YCPA_BRIEF_ROUTE_START_VALUES                                                                                                                          \
    267.0f, 100.0f, 204.5f, 90.0f, 259.0f, 100.0f, 204.199997f, 180.0f, -1.0f, -1.0f, -1.0f, 0.0f, 251.800003f, 100.0f, 193.5f, 67.5f, 247.899994f, 100.0f,    \
        191.899994f, 90.0f, -1.0f, -1.0f, -1.0f, 0.0f
#else
#define YCPA_BRIEF_ROUTE_START_VALUES                                                                                                                          \
    261.0f, 100.0f, 204.5f, 90.0f, 251.800003f, 100.0f, 202.600006f, 45.0f, -1.0f, -1.0f, -1.0f, 0.0f, 248.300003f, 100.0f, 192.5f, 90.0f, 230.899994f,        \
        100.0f, 190.600006f, 90.0f, -1.0f, -1.0f, -1.0f, 0.0f
#endif

#define YCPA_BRIEF_ROUTE_VALUES                                                                                                                                \
    YCPA_BRIEF_ROUTE_START_VALUES, 192.199997f, 100.0f, 179.5f, 22.5f, 187.5f, 100.0f, 173.199997f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f, 188.399994f, 100.0f,      \
        127.699997f, 320.0f, 195.399994f, 100.0f, 121.300003f, 340.0f, -1.0f, -1.0f, -1.0f, 0.0f, 230.0f, 100.0f, 114.099998f, 270.0f, 240.5f, 100.0f,         \
        114.400002f, 300.0f, -1.0f, -1.0f, -1.0f, 0.0f, 292.5f, 100.0f, 82.8000031f, 0.0f, 291.700012f, 100.0f, 73.1999969f, 30.0f, -1.0f, -1.0f, -1.0f, 0.0f, \
        292.899994f, 114.400002f, 93.9000015f, 0.0f, 293.0f, 114.400002f, 80.4000015f, 0.0f, -1.0f, -1.0f, -1.0f, 0.0f,

#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
typedef struct YcpaPose {Vector3 position;float yaw;} YcpaPose;
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/camera.hpp"
#include "s2/event_movement.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
namespace shenmue::s2::areas {
namespace {
constexpr Vector4 actorPositions[14]{YCPA_BRIEF_ACTOR_VALUES};
constexpr EventMovementWaypoint yuanRoute[21]{YCPA_BRIEF_ROUTE_VALUES};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void IdleMotion(shen_name character, std::uint32_t animation) {
    EventSetMotion cue{.cleanup = 0, .character = character, .animation = animation, .frame = 0, .speed = 1, .flags = YCPA_MOTION_NO_BLEND, .delay = 0};
    EVT_AT_SetMot_Callback(&cue);
    (void)GetMotionFrameCount(static_cast<std::uint16_t>(animation));
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaBriefConversation(int event) {
 YcpaPose actors[7][2]={YCPA_BRIEF_ACTOR_VALUES};
 YcpaPose route[21]={YCPA_BRIEF_ROUTE_VALUES};
 unsigned int animations[6]={10048,10048,10048,10048,10048,10048};
 int index=event-100;
 EVT_AT_MenCtrl(30,255,0,0,0,0,0,0,0,0);
 FTBL.EV_AT_SetPos(YCPA_RYO,0x78000000,&actors[index][0].position);
 FTBL.EV_AT_SetPos(YCPA_REN,0x78000000,&actors[index][1].position);
 FTBL.EV_AT_SetPos(YCPA_YUA,0x78000000,&route[index*3].position);
 EVT_AT_SetAngY(YCPA_RYO,0xffffffff,actors[index][0].yaw+180,0);
 EVT_AT_SetPos(YCPA_REN,YCPA_RYO,-1,0,-0.5f,0);
 EVT_AT_SetAngY(YCPA_REN,YCPA_RYO,227.5f,0);
 EVT_AT_SetAngY(YCPA_YUA,0xffffffff,route[index*3].yaw,0);
 FTBL.AT_SetLocalBaseChara(YCPA_YUAB,YCPA_YUA);
 EVT_AT_SetPos(YCPA_RYOB,YCPA_RYO,0,0,0,0);
 EVT_AT_SetAngY(YCPA_RYOB,YCPA_RYO,0,0);
 EVT_AT_SetPos(YCPA_RENB,YCPA_REN,0,0,0,0);
 EVT_AT_SetAngY(YCPA_RENB,YCPA_REN,0,0);
 EVT_AT_SetPos(YCPA_YUAB,YCPA_YUA,0,0,0,0);
 EVT_AT_SetAngY(YCPA_YUAB,YCPA_YUA,0,0);
 EVT_AT_SetMot(YCPA_RYO,10000,0,1,0x40000000,0);
 EVT_AT_SetMot(YCPA_REN,9989,0,1,0x40000000,0);
#if defined(YCPA_GAMEJAM_SUB)
 EVT_MV_MoveMain_Enqueue(0, YCPA_YUA, (EventMoveWaypoint *)&route[index * 3] + 1, animations, 1.0f, 0x880000, 0);
#else
 EVT_AT_SetMot(YCPA_YUA,10048,0,1,0x40000000,0);
#endif
 EVT_AT_SetCam(3000,YCPA_RENB,YCPA_YUAB,0,0,0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
 if(FTBL.shenGetRandomInt32(2)) {
  QueueEventMessage("あんなところにいやがる。行くぞ！",0,60);
  QueueEventMessage("●青ああ",60,60);
 }else {
  QueueEventMessage("おい、あれだ。見失うんじゃねえぞ！",0,60);
  QueueEventMessage("●青ああ、行こう",60,60);
 }
 return 120;
#else
switch (FTBL.shenGetRandomInt32(3)) {
case 0:
    EVT_AT_SetVoice("0235B031", 20);
    EVT_AT_SetVoice("0235A005", 100);
    break;
case 1:
    EVT_AT_SetVoice("0235B032", 20);
    EVT_AT_SetVoice("0235A019", 100);
    break;
case 2:
    EVT_AT_SetVoice("0235B033", 0);
    EVT_AT_SetVoice("0235A020", 100);
    break;
}
return 140;
#endif
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
std::int32_t YcpaBriefConversation() {
    const std::int32_t index = ycpaEvent - 100;
    YcpaFilm(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    const Vector4 &player = actorPositions[index * 2];
    const Vector4 &companion = actorPositions[index * 2 + 1];
    EV_AT_SetPos(YCPA_RYO, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{.x = player.x, .y = player.y, .z = player.z});
    EV_AT_SetPos(YCPA_REN, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{.x = companion.x, .y = companion.y, .z = companion.z});
    EV_AT_SetPos(YCPA_YUA, EventTransformFlags::World | EventTransformFlags::AllAxes, yuanRoute[index * 3].position);
    EVT_AT_SetAngY(YCPA_RYO, YCPA_INVALID, player.w + 180.0f, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_RYO, Vector3{.x = -1, .y = 0, .z = -0.5f}, 0);
    EVT_AT_SetAngY(YCPA_REN, YCPA_RYO, 227.5f, 0);
    EVT_AT_SetAngY(YCPA_YUA, YCPA_INVALID, yuanRoute[index * 3].yawDegrees, 0);
    AT_SetLocalBaseChara(YCPA_YUAB, YCPA_YUA);
    EVT_AT_SetPos(YCPA_RYOB, YCPA_RYO, Vector3{.x = 0, .y = 0, .z = 0}, 0);
    EVT_AT_SetAngY(YCPA_RYOB, YCPA_RYO, 0, 0);
    EVT_AT_SetPos(YCPA_RENB, YCPA_REN, Vector3{.x = 0, .y = 0, .z = 0}, 0);
    EVT_AT_SetAngY(YCPA_RENB, YCPA_REN, 0, 0);
    EVT_AT_SetPos(YCPA_YUAB, YCPA_YUA, Vector3{.x = 0, .y = 0, .z = 0}, 0);
    EVT_AT_SetAngY(YCPA_YUAB, YCPA_YUA, 0, 0);
    IdleMotion(YCPA_RYO, 10000);
    IdleMotion(YCPA_REN, 9989);
    IdleMotion(YCPA_YUA, 10048);
    YcpaCamera(3000, YCPA_RENB, YCPA_YUAB, 0, 0, 0);
    const std::int32_t choice = shenGetRandomInt32(3);
    if (!choice) {
        EVT_AT_SetVoice("0235B031", 20); // @text EN: "There she is!\nCome on!" | JA: "あんなとこにいやがる。行くぞ！"
        EVT_AT_SetVoice("0235A005", 100); // @text EN: "Yeah." | JA: "ああ。"
    } else if (choice == 1) {
        EVT_AT_SetVoice("0235B032", 20); // @text EN: "There's Yuan.\nKeep your eyes on her!" | JA: "おい、あれだ。\n見失うんじゃねえぞ！"
        EVT_AT_SetVoice("0235A019", 100); // @text EN: "Yeah.\nLet's go." | JA: "ああ。行こう。"
    } else if (choice == 2) {
        EVT_AT_SetVoice("0235B033", 0); // @text EN: "There she is.\nDon't get too close." | JA: "…いやがった。\n近づきすぎんなよ。"
        EVT_AT_SetVoice("0235A020", 100); // @text EN: "I know.\nLet's go." | JA: "わかってる。行こう。"
    }
    return 140;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif
