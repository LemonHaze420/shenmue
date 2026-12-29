#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_hpam.hpp"
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_hpam.hpp"
#include "s2/pak.hpp"
#include "s2/areas/area_hpam_data.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/conversation.hpp"
#include "s2/event_call.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/game_runtime.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/math.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/screen_film.hpp"
#include "s2/sk_event.hpp"
#include "s2/sound_program.hpp"
#include "s2/step_event.hpp"
#include "s2/ui.hpp"
#include "common/math.hpp"
#include <bit>

namespace shenmue::s2 {
namespace map_stand {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr Vector3 playerOffset{-.664900004863739f, 0, -.06469999998807907f};
void Gravity(bool enabled) {
    auto state = enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled;
    EV_SetCharaControllerFlags(ryo, 2, state);
    EV_SetCharaControllerFlags(ryo, 3, state);
}
void Camera(std::int32_t id, shen_name eye, shen_name target) {
    EventSetCamera request{0, id, eye, target, 0, {}, 0, 0};
    EVT_AT_SetCam_Callback(&request);
}
void Position(shen_name stand) {
    EventSetPosition request{0, ryo, stand, playerOffset, 0};
    EVT_AT_SetPosRot(&request);
}
void Film(int frames, int alpha) {
    EventFilmControl request{0, frames, alpha, 0, 0, 0, 0, 0, 0, 0, 0};
    EVT_AT_MenCtrl_Callback(&request);
}
void FadeOut(int delay) {
    EVT_AT_MenCtrl({1, 16, 0, 0, 0, 0, 255, 0, 0, 0, static_cast<float>(delay)});
}
void Choice() {
    std::int16_t choices[]{-1, 40, 41, -1};
    SetupControlSpeakAndUI(choices, 600, -1, 2);
}
void OwnsMapVoice() {
    const std::uint8_t value = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(4)));
    const char *voice = value == 0 ? "0099A037" : value == 1 ? "0099A038" : value == 2 ? "0099A039" : "0099A040"; // @text 0099A037 EN: "I already have one." | JA: "もう持っていたな。" ; 0099A038 EN: "I have one." | JA: "これはもう持ってるな。" ; 0099A039 EN: "I have it.\nDon't need another." | JA: "これは持ってる。いらないな…" ; 0099A040 EN: "I have this one." | JA: "これは持っていたな。"
    EVT_AT_SetVoice(voice, 55);
}
void Identify(MapStandEventWork &work) {
    std::uint32_t flag = 0;
    switch (work.stand.name) {
    case 0x30304450U:
    case 0x31304450U:
    case 0x32304450U:
    case 0x33304450U:
        work.item = 6012;
        work.map = SHEN_NAME(PAR0);
        flag = 0x5f;
        break;
    case 0x30314450U:
    case 0x31324450U:
    case 0x33314450U:
    case 0x39304450U:
        work.item = 6008;
        work.map = SHEN_NAME(PWK0);
        flag = 0x1e7;
        break;
    case 0x30324450U:
    case 0x33324450U:
    case 0x35314450U:
    case 0x36314450U:
        work.item = 6010;
        work.map = SHEN_NAME(PWN0);
        flag = 0x1e9;
        break;
    case 0x30334450U:
    case 0x32314450U:
    case 0x34314450U:
    case 0x37314450U:
        work.item = 6009;
        work.map = SHEN_NAME(PWT0);
        flag = 0x1eb;
        break;
    case 0x31314450U:
    case 0x34324450U:
    case 0x38314450U:
        work.item = 6007;
        work.map = SHEN_NAME(PWR0);
        flag = 0x1ea;
        break;
    case 0x31334450U:
    case 0x38324450U:
    case 0x39324450U:
        work.item = 6027;
        work.map = SHEN_NAME(PWB0);
        break;
    case 0x32324450U:
    case 0x35324450U:
    case 0x38304450U:
    case 0x39314450U:
        work.item = 6006;
        work.map = SHEN_NAME(PWE0);
        flag = 0x1e8;
        break;
    case 0x32334450U:
    case 0x35304450U:
        work.item = 6013;
        work.map = SHEN_NAME(PAR3);
        flag = 0x5f;
        break;
    case 0x34304450U:
        work.item = 6015;
        work.map = SHEN_NAME(PAK0);
        flag = 0x5f;
        break;
    case 0x36304450U:
    case 0x36324450U:
    case 0x37304450U:
    case 0x37324450U:
        work.item = 6011;
        work.map = SHEN_NAME(PWS0);
        flag = 0xb1;
        break;
    }
    if (flag)
        EV_stepSetFlags(0, flag);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 6
void MapStandDescribe(MapStandEventWork *work, int mode) {
    unsigned int reply = 0;
    switch (mode) {
    case 0:
        if ((unsigned char)FTBL.GetRandomNumberInRange(2) == 0)
            work->conversation = FTBL.EV_PlayDialogue("0099A003");
        else
            work->conversation = FTBL.EV_PlayDialogue("0099A004");
        break;
    case 1:
        if ((unsigned char)FTBL.GetRandomNumberInRange(2) == 0)
            FTBL.EV_PlayDialogue("0099A001");
        else
            FTBL.EV_PlayDialogue("0099A002");
        break;
    case 2:
        FTBL.EV_PlayDialogue("0099A033");
        break;
    case 3:
        switch (work->stand) {
        case SHEN_NAME4('P', 'D', '0', '0'):
        case SHEN_NAME4('P', 'D', '0', '1'):
        case SHEN_NAME4('P', 'D', '0', '2'):
        case SHEN_NAME4('P', 'D', '0', '3'):
            EVT_AT_SetVoice("0099A024", 0);
            reply = 1;
            break;
        case SHEN_NAME4('P', 'D', '0', '4'):
            EVT_AT_SetVoice("0099A027", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '0', '5'):
        case SHEN_NAME4('P', 'D', '3', '2'):
            EVT_AT_SetVoice("0099A027", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '0', '6'):
            EVT_AT_SetVoice("0099A007", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '0', '7'):
            EVT_AT_SetVoice("0099A024", 0);
            reply = 1;
            break;
        case SHEN_NAME4('P', 'D', '0', '8'):
            EVT_AT_SetVoice("0099A012", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '0', '9'):
            EVT_AT_SetVoice("0099A008", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '6'):
            EVT_AT_SetVoice("0099A007", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '0'):
            EVT_AT_SetVoice("0099A005", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '1'):
            EVT_AT_SetVoice("0099A011", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '2'):
            EVT_AT_SetVoice("0099A009", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '3'):
            EVT_AT_SetVoice("0099A008", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '4'):
            EVT_AT_SetVoice("0099A024", 0);
            reply = 1;
            break;
        case SHEN_NAME4('P', 'D', '1', '5'):
        case SHEN_NAME4('P', 'D', '1', '6'):
            EVT_AT_SetVoice("0099A010", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '7'):
            EVT_AT_SetVoice("0099A009", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '8'):
            EVT_AT_SetVoice("0099A011", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '1', '9'):
            EVT_AT_SetVoice("0099A012", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '0'):
            EVT_AT_SetVoice("0099A010", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '1'):
            EVT_AT_SetVoice("0099A008", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '2'):
            EVT_AT_SetVoice("0099A012", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '3'):
            EVT_AT_SetVoice("0099A010", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '4'):
            EVT_AT_SetVoice("0099A011", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '5'):
            EVT_AT_SetVoice("0099A005", 0);
            reply = 1;
            break;
        case SHEN_NAME4('P', 'D', '2', '7'):
            EVT_AT_SetVoice("0099A007", 0);
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '2', '8'):
        case SHEN_NAME4('P', 'D', '2', '9'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetVoice("0099A027", 0);
#else
            EVT_AT_SetVoice("0099A049", 0);
#endif
            reply = 2;
            break;
        case SHEN_NAME4('P', 'D', '3', '1'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            EVT_AT_SetVoice("0099A024", 0);
#else
            EVT_AT_SetVoice("0099A049", 0);
#endif
            reply = 1;
            break;
        case SHEN_NAME4('P', 'D', '3', '0'):
            EVT_AT_SetVoice("0099A009", 0);
            reply = 2;
            break;
        default:
            FTBL.EventAssertNullsub("./src/et_HPAM.c", HPAM_STAND_ASSERT_LINE);
            break;
        }
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_HPAM.c", HPAM_MODE_ASSERT_LINE);
        break;
    }
    if (work->mode != 2) {
        switch (reply) {
        case 0:
            break;
        case 1:
            if ((unsigned char)FTBL.GetRandomNumberInRange(2) == 0)
                EVT_AT_SetVoice("0099A025", 55);
            else
                EVT_AT_SetVoice("0099A026", 55);
            break;
        case 2:
            if ((unsigned char)FTBL.GetRandomNumberInRange(2) == 0)
                EVT_AT_SetVoice("0099A028", 55);
            else
                EVT_AT_SetVoice("0099A029", 55);
            break;
        case 3:
            if ((unsigned char)FTBL.GetRandomNumberInRange(2) == 0)
                EVT_AT_SetVoice("0099A031", 55);
            else
                EVT_AT_SetVoice("0099A032", 55);
            break;
        default:
            FTBL.EventAssertNullsub("./src/et_HPAM.c", HPAM_REPLY_ASSERT_LINE);
            break;
        }
    } else {
        switch ((unsigned char)FTBL.GetRandomNumberInRange(4)) {
        case 0:
            EVT_AT_SetVoice("0099A037", 55);
            break;
        case 1:
            EVT_AT_SetVoice("0099A038", 55);
            break;
        case 2:
            EVT_AT_SetVoice("0099A039", 55);
            break;
        default:
            EVT_AT_SetVoice("0099A040", 55);
            return;
        }
    }
}
#endif
#else
void Describe(MapStandEventWork &work, int mode) {
    int reply = 0;
    const char *voice = nullptr;
    if (mode == 0)
        work.conversation = EV_PlayDialogue(static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2))) == 0 ?
                "0099A003" :
                "0099A004"); // @text 0099A003 EN: "I'll get it later." | JA: "金がないな…\nあとにするか。" ; 0099A004 EN: "Not enough to buy one." | JA: "今は持ち合わせがないか…"
    else if (mode == 1)
        EV_PlayDialogue(static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2))) == 0 ?
                "0099A001" :
                "0099A002"); // @text 0099A001 EN: "Huh?\nA map=@" | JA: "ん？　地図か…" ; 0099A002 EN: "Maps." | JA: "地図を売ってるな…"
    else if (mode == 2)
        EV_PlayDialogue("0099A033"); // @text EN: "Maybe later." | JA: "あとにしよう…"
    else if (mode == 3) {
        switch (work.stand.name) {
        case 0x30304450U:
        case 0x31304450U:
        case 0x32304450U:
        case 0x33304450U:
        case 0x34314450U:
        case 0x37304450U:
            voice = "0099A024"; // @text EN: "This area." | JA: "このあたりの地図か…"
            reply = 1;
            break;
        case 0x30314450U:
            voice = "0099A005"; // @text EN: "A map of this area=@" | JA: "この街の地図か…"
            reply = 2;
            break;
        case 0x30324450U:
        case 0x33324450U:
        case 0x35314450U:
        case 0x36314450U:
            voice = "0099A010"; // @text EN: "Lucky Charm Qr." | JA: "福仙街の地図か…"
            reply = 2;
            break;
        case 0x30334450U:
        case 0x32314450U:
        case 0x37314450U:
            voice = "0099A009"; // @text EN: "Wise Men's Qr." | JA: "太老街の地図か…"
            reply = 2;
            break;
        case 0x31314450U:
        case 0x34324450U:
        case 0x38314450U:
            voice = "0099A011"; // @text EN: "White Dynasty Qr." | JA: "白秦街の地図か…"
            reply = 2;
            break;
        case 0x31324450U:
        case 0x33314450U:
        case 0x39304450U:
            voice = "0099A008"; // @text EN: "South Carmain Qr." | JA: "紅南街の地図か…"
            reply = 2;
            break;
        case 0x31334450U:
            voice = "0099A049"; // @text EN: "Scarlet Hills." | JA: "紅華台の地図か…"
            reply = 1;
            break;
        case 0x32324450U:
        case 0x38304450U:
        case 0x39314450U:
            voice = "0099A012"; // @text EN: "Golden Qr." | JA: "詠黄街の地図か…"
            reply = 2;
            break;
        case 0x32334450U:
        case 0x34304450U:
        case 0x35304450U:
            voice = "0099A027"; // @text EN: "The area ahead of here." | JA: "この先の地図か…"
            reply = 2;
            break;
        case 0x35324450U:
            voice = "0099A005"; // @text EN: "A map of this area=@" | JA: "この街の地図か…"
            reply = 1;
            break;
        case 0x36304450U:
        case 0x36324450U:
        case 0x37324450U:
            voice = "0099A007"; // @text EN: "Green Market Qr." | JA: "菜珍街の地図か…"
            reply = 2;
            break;
        case 0x38324450U:
        case 0x39324450U:
            voice = "0099A049"; // @text EN: "Scarlet Hills." | JA: "紅華台の地図か…"
            reply = 2;
            break;
        }
        if (voice)
            EVT_AT_SetVoice(voice, 0);
    }
    if (work.mode == 2) {
        OwnsMapVoice();
        return;
    }
    if (reply == 1)
        voice = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2))) == 0 ?
            "0099A025" :
            "0099A026"; // @text 0099A025 EN: "Good." | JA: "役に立ちそうだ。" ; 0099A026 EN: "It'll be useful." | JA: "これで迷わなくてすむな。"
    else if (reply == 2)
        voice = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2))) == 0 ?
            "0099A028" :
            "0099A029"; // @text 0099A028 EN: "I'll get it." | JA: "持っておこう。" ; 0099A029 EN: "It'll come in handy." | JA: "あとで使えるな。"
    else if (reply == 3)
        voice = static_cast<std::uint8_t>(static_cast<std::int64_t>(GetRandomNumberInRange(2))) == 0 ?
            "0099A031" :
            "0099A032"; // @text 0099A031 EN: "I'll need it." | JA: "使えそうだな。" ; 0099A032 EN: "Good." | JA: "助かるな…"
    else
        return;
    EVT_AT_SetVoice(voice, 55);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 2
void MapStandGiveMap(void *item) {
    FTBL.AddInventoryItem(*(int *)item, 1, 1);
}
#endif
#else
void GiveMap(void *item) {
    AddInventoryItem(*static_cast<std::uint32_t *>(item), 1, 1);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

void QueueDisplay(shen_name character, int mode, int delay) {
    auto *task = HLib::EnqueueTaskWithParameter(EVT_AT_ObjectDisp_Callback, 6, 0x0b, sizeof(StepObjectDisplayWork), AREA_EVENT_TASK);
    RegisterEventTask(task);
    *static_cast<StepObjectDisplayWork *>(HLib::GetTaskParameter(task)) = {1, character, mode, static_cast<float>(delay)};
}
void QueueCling(const EventCling &request) {
    auto *task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 0x0b, sizeof(EventCling), AREA_EVENT_TASK);
    RegisterEventTask(task);
    *static_cast<EventCling *>(HLib::GetTaskParameter(task)) = request;
}
void QueueMessage(const char *text, int frames, int delay) {
    auto *task = HLib::EnqueueTaskWithParameter(SkEventMessageBeginCallback, 6, 0x0b, sizeof(SkEventMessageWork), AREA_EVENT_TASK);
    HLib::SetupTimedTask(task, delay);
    auto *work = static_cast<SkEventMessageWork *>(HLib::GetTaskParameter(task));
    work->message = text;
    work->frames = frames;
}
bool HasCash(const MapStandEventWork &work) {
    return GetPlayerStat(PlayerStatsId::Cash) >= static_cast<std::uint32_t>(work.cost);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 1
int MapStandIntro(MapStandEventWork *work) {
    short choices[4];
    Vector3 player, stand;
    Vector3i rotation;
    switch (work->phase) {
    case 0:
        EVT_AT_SetMot(MAP_STAND_RYO, 0xf005, 0, 1, 0x40000000U, 0);
        EVT_AT_SetMot(MAP_STAND_RYO, 0xf002, 0, 1, 0x40000000U, 10);
        FTBL.GetCharaPosition(MAP_STAND_RYO, 0xffffffffU, &player, 0x40000000);
        FTBL.GetCharaPosition(work->stand, 0xffffffffU, &stand, 0x40000000);
        stand.x -= player.x;
        stand.z -= player.z;
        rotation.y = FTBL.InverseFixedAtan2(stand.x, stand.z) & 0xffff;
        rotation.z = 0;
        rotation.x = 0;
        FTBL.EV_AT_SetAngY_0(MAP_STAND_RYO, 0x78000000, &rotation, 0);
        work->conversation = FTBL.EV_PlayDialogue("0099A001");
        EVT_AT_CharaDisp(MAP_STAND_RYO, 0, 1);
        EVT_AT_SetCam(2000, MAP_STAND_RYO, work->stand, 0, 0, 0);
        choices[0] = -1;
        choices[3] = -1;
        choices[1] = 40;
        choices[2] = 41;
        FTBL.SetupControlSpeakAndUI(choices, 600, 0xffff, 2);
        work->phase++;
        break;
    case 1:
        if (FTBL.GetShouldRenderIcons(2))
            break;
        if (FTBL.shenGetCtrlSpeakIconFlag() == 40) {
            if (FTBL.GetPlayerStat(2) < work->cost) {
                EVT_AT_StartMoneyCount(0, 0);
                QueueEventMessage("お金が足りないか", 60, 0);
                QueueEventMessage("", 10, 90);
                work->mode = 99;
                return 120;
            } else {
                work->mode = 1;
                work->phase = 0;
                work->initialChoice = 1;
                EVT_AT_MenCtrl(20, 0, 0, 0, 0, 255, 0, 0, 0, 0);
                return 20;
            }
        } else
            work->mode = 99;
        break;
    }
    return 0;
}
#endif
#else
int Intro(MapStandEventWork &work) {
    if (!work.phase) {
        EventSetMotion motion{0, ryo, 0xf005, 0, 1, 0x40000000U, 0};
        EVT_AT_SetMot_Callback(&motion);
        EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0x40000000U, 10);
        Vector3 player{}, stand{};
        EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &player, EventTransformFlags::World);
        EV_GetCharaPosition(work.stand, CHARACTER_TRANSLATION_ROOT, &stand, EventTransformFlags::World);
        EV_AT_SetAngY(ryo, EventTransformFlags::World | EventTransformFlags::AllAxes, {0, InverseFixedAtan2(stand.x - player.x, stand.z - player.z), 0});
        work.conversation = EV_PlayDialogue("0099A001");
        DisableScenarioCharacterDisplay(ryo);
        Camera(2000, ryo, work.stand);
        camCtrlDisableFilmBars();
        Choice();
        ++work.phase;
        return 0;
    }
    if (work.phase != 1 || GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return 0;
    if (shenGetCtrlSpeakIconFlag() != 40) {
        work.mode = 99;
        return 0;
    }
    if (HasCash(work)) {
        work.mode = 1;
        work.phase = 0;
        work.initialChoice = 1;
        EventFilmControl request{0, 20, 0, 0, 0, 0, 255, 0, 0, 0, 0};
        EVT_AT_MenCtrl_Callback(&request);
        return 20;
    }
    AddThisToCashOrSegaCoins(0, ECashOrCoins::Cash2);
    QueueMessage("お金が足りないか", 0, 60);
    QueueMessage("", 90, 10);
    work.mode = 99;
    return 120;
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_AREA_MAP_STAND_PART == 3
const MapStandHandPose mapStandRestingHand = {{1456, 3640, 46606, 58256, 63534, 64809, 2912, 909, 2002, 727, 64080, 46422, 0, 64809, 46240, 0, 364, 49699, 0, 0,
    0, 0, 0, 48060, 0, 0, 47878, 0, 0, 50427, 0, 0, 0, 0, 0, 48970, 0, 0, 47332, 0, 0, 51155, 0, 0, 0, 0, 0, 46058, 0, 0, 47150, 0, 64444, 52611, 0, 0, 64990}};
const MapStandHandPose mapStandBuyingHand = {{0, 0, 2730, 0, 0, 546, 0, 0, 1820, 0, 0, 60804, 0, 0, 62260, 0, 546, 56982, 0, 0, 364, 0, 0, 62806, 0, 364, 63534,
    0, 0, 56072, 0, 0, 0, 0, 0, 63352, 0, 0, 64809, 0, 64444, 55344, 0, 0, 0, 0, 0, 62806, 0, 0, 546, 0, 0, 54434, 0, 0, 0}};
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 5
int MapStandBuy(MapStandEventWork *work) {
    short choices[4];
    Vector3 firstPosition = {.102f, -.041f, -.145f};
    Vector3i firstRotation = {348, 22935, 13482};
    Vector3 secondPosition = {.071f, .007f, -.162f};
    Vector3i secondRotation = {62608, 23298, 9113};
    Vector3 standPosition;
    MapStandHandPose restingHand;
    Vector3i handRotation;
    MapStandHandPose buyingHand;
    switch (work->phase) {
    case 10:
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MAP_STAND_RYO), 0);
        EVT_AT_SetMot(MAP_STAND_RYO, 0xf002, 0, 1, 0x40000000U, 0);
        FTBL.SetRefBoardParamsForCharaById(MAP_STAND_RYO, 1);
        EVT_AT_SetPos(MAP_STAND_RYO, work->stand, -.6649f, 0, -.0647f, 0);
        EVT_AT_SetAng(MAP_STAND_RYO, work->stand, 0, 270, 0, 0);
        EVT_AT_SetCam(1220, work->stand, work->stand, 0, 0, 0);
        if (FTBL.SetPlayerGameFlags(4, -1)) {
            restingHand = mapStandRestingHand;
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAP_STAND_RYO), 1, 1, 0);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MAP_STAND_RYO), 1, &restingHand, 0);
        }
        FTBL.HLib_SetupTaskDelay(16);
        work->phase = 0;
        return 0;
    case 0:
        if (FTBL.GetPlayerStat(2) < work->cost) {
            EVT_AT_StartMoneyCount(0, 0);
            MapStandDescribe(work, 0);
            goto failure;
        }
        MapStandDescribe(work, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        work->phase++;
        return 40;
    case 1:
#endif
        if (!work->initialChoice) {
            choices[0] = -1;
            choices[3] = -1;
            choices[1] = 40;
            choices[2] = 41;
            FTBL.SetupControlSpeakAndUI(choices, 600, 0xffff, 2);
            goto advance;
        } else {
            EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
            work->phase = 2;
            goto zero;
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 1: {
#else
    case 2: {
#endif
        register int pending __asm__("r8") = FTBL.GetShouldRenderIcons(2);
        SHENMUE_EVENT_OPAQUE(pending);
        if (pending)
            goto zero;
        if (FTBL.shenGetCtrlSpeakIconFlag() == 40) {
            if (FTBL.GetPlayerStat(2) >= work->cost)
                goto advance;
            EVT_AT_StartMoneyCount(0, 0);
            MapStandDescribe(work, 0);
            EVT_AT_MenCtrl(16, 0, 0, 0, pending, 255, pending, pending, pending, 104);
        failure:
            work->mode = 99;
            return 120;
        advance:
            work->phase++;
            return 0;
        } else {
            work->mode = 99;
            MapStandDescribe(work, 2);
            EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 14);
            return 30;
        }
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 2:
#endif
    case 3: {
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(MAP_STAND_RYO), 1, 0, 0);
        handRotation.x = 61529;
        handRotation.y = 2501;
        handRotation.z = 364;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(MAP_STAND_RYO), 0, 21, &handRotation);
        buyingHand = mapStandBuyingHand;
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(MAP_STAND_RYO), 0, &buyingHand, 100);
        FTBL.GetCharaPosition(work->stand, 0xffffffffU, &standPosition, 0x40000000);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MAP_STAND_RYO), &standPosition, 0);
        FTBL.SetRefBoardParamsForCharaById(work->map, 1);
        EVT_AT_StartMoneyCount(-work->cost, 0);
        if (work->item != -1)
            EVT_RepeatCall(MapStandGiveMap, &work->item, 120, 1);
        MapStandDescribe(work, 3);
        EVT_AT_CharaDisp(MAP_STAND_RYO, 0, 0);
        EVT_AT_CharaDisp(work->map, 86, 0);
        EVT_AT_CharaDisp(work->map, 257, 1);
        Queue_EVT_AT_Cling(work->map, MAP_STAND_RYO, 14, &firstPosition, &firstRotation, 86, 0);
        Queue_EVT_AT_Cling(work->map, MAP_STAND_RYO, 14, &secondPosition, &secondRotation, 110, 0);
        Queue_EVT_AT_Cling(work->map, 0, 0, 0, 0, 257, 1);
        EVT_AT_SetPos(MAP_STAND_RYO, work->stand, -.6649f, 0, -.0647f, 0);
        EVT_AT_SetAngY(MAP_STAND_RYO, work->stand, 270, 0);
        EVT_AT_SetMot(MAP_STAND_RYO, 0x1541, 0, 1, 0x40000000U, 1);
        EVT_AT_SetMot(MAP_STAND_RYO, 0x1541, 112, 0, 0x40000000U, 110);
        EVT_AT_SetMot(MAP_STAND_RYO, 0x1541, 150, 1, 0x40000000U, 220);
        EVT_AT_SetCam(2010, work->stand, work->stand, 0, 0, 0);
        EVT_AT_SetCam(2020, work->stand, work->stand, 0, 0, 110);
        EVT_AT_SetCam(2030, work->stand, work->stand, 0, 0, 220);
        work->mode = 99;
        EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 270);
        return 286;
    }
    default:
        FTBL.EventAssertNullsub("./src/et_HPAM.c", HPAM_BUY_ASSERT_LINE);
        return 0;
    }
zero:
    return 0;
}
#endif
#else
int Buy(MapStandEventWork &work) {
    switch (work.phase) {
    case 10:
        mtwkSetRequestedRootMode(scenFindMotionwork(ryo), 0);
        EVT_AT_SetMot(ryo, 0xf002, 0, 1, 0x40000000U, 0);
        EV_SetRefBoardParamsFor(ryo, 1);
        Position(work.stand);
        EVT_AT_SetAng_Enqueue(ryo, work.stand, 0, 270, 0, 0);
        Camera(1220, work.stand, work.stand);
        camCtrlDisableFilmBars();
        if (SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(~std::uintptr_t{}))) {
            SetHighModelXYZ(ctrlGetCharaByName(ryo), 1, 1, 0);
            ApplyCharacterHandPoseCommand(ctrlGetCharaByName(ryo), 1, reinterpret_cast<std::byte *>(restingHand.data()), 0);
        }
        HLib::SetupTaskDelay(16);
        work.phase = 0;
        return 0;
    case 0:
        if (!HasCash(work)) {
            AddThisToCashOrSegaCoins(0, ECashOrCoins::Cash2);
            Describe(work, 0);
            work.mode = 99;
            return 120;
        }
        Describe(work, 1);
        ++work.phase;
        return 40;
    case 1:
        if (work.initialChoice) {
            Film(30, 255);
            work.phase = 2;
            return 0;
        }
        Choice();
        ++work.phase;
        return 0;
    case 2:
        if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
            return 0;
        if (shenGetCtrlSpeakIconFlag() != 40) {
            work.mode = 99;
            EV_PlayDialogue("0099A033");
            FadeOut(14);
            return 30;
        }
        if (!HasCash(work)) {
            AddThisToCashOrSegaCoins(0, ECashOrCoins::Cash2);
            Describe(work, 0);
            FadeOut(104);
            work.mode = 99;
            return 120;
        }
        ++work.phase;
        return 0;
    case 3: {
        auto *character = ctrlGetCharaByName(ryo);
        SetHighModelXYZ(character, 1, 0, 0);
        const Vector3i rotation{61529, 2501, 364};
        ApplyCharacterHandRotation(character, 0, 21, &rotation);
        ApplyCharacterHandPoseCommand(character, 0, reinterpret_cast<std::byte *>(buyingHand.data()), 100);
        Vector3 position{};
        EV_GetCharaPosition(work.stand, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        mtwkUpdateWithPosition(scenFindMotionwork(ryo), &position, 0);
        EV_SetRefBoardParamsFor(work.map, 1);
        AddThisToCashOrSegaCoins(-work.cost, ECashOrCoins::Cash2);
        if (work.item != -1)
            QueueEventRepeatedFunction(GiveMap, &work.item, 120, 1);
        Describe(work, 3);
        EnableScenarioCharacterDisplay(ryo);
        QueueDisplay(work.map, 0, 86);
        QueueDisplay(work.map, 1, 257);
        QueueCling({1, work.map, ryo, 14, {.10199999809265137f, -.04100000113248825f, -.14499999582767487f}, {348, 22935, 13482}, 0, 86});
        QueueCling({1, work.map, ryo, 14, {.07100000232458115f, .007000000216066837f, -.16200000047683716f}, {62608, 23298, 9113}, 0, 110});
        QueueCling({1, work.map, {}, 0, {}, {}, 1, 257});
        Position(work.stand);
        EventSetAngle angle{0, ryo, work.stand, 270, 0};
        EVT_AT_SetAngY_Callback(&angle);
        EVT_AT_SetMot(ryo, 0x1541, 0, 1, 0x40000000U, 1);
        EVT_AT_SetMot(ryo, 0x1541, 112, 0, 0x40000000U, 110);
        EVT_AT_SetMot(ryo, 0x1541, 150, 1, 0x40000000U, 220);
        Camera(2010, work.stand, work.stand);
        camCtrlDisableFilmBars();
        EVT_AT_SetCam(2020, work.stand, work.stand, 0, 0, 110);
        EVT_AT_SetCam(2030, work.stand, work.stand, 0, 0, 220);
        work.mode = 99;
        FadeOut(270);
        return 286;
    }
    default:
        return 0;
    }
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 5
int MapStandOwned(MapStandEventWork *work) {
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(MAP_STAND_RYO), 0);
    EVT_AT_SetMot(MAP_STAND_RYO, 0xf002, 0, 1, 0x40000000U, 0);
    EVT_AT_SetCam(2010, work->stand, work->stand, 0, 0, 0);
    EVT_AT_SetPos(MAP_STAND_RYO, work->stand, -.6649f, 0, -.0647f, 0);
    EVT_AT_SetAng(MAP_STAND_RYO, work->stand, 0, 270, 0, 0);
    MapStandDescribe(work, 3);
    work->mode = 99;
    EVT_AT_MenCtrl(16, 0, 0, 0, 0, 255, 0, 0, 0, 83);
    return 100;
}
#endif
#else
int Owned(MapStandEventWork &work) {
    mtwkSetRequestedRootMode(scenFindMotionwork(ryo), 0);
    EventSetMotion motion{0, ryo, 0xf002, 0, 1, 0x40000000U, 0};
    EVT_AT_SetMot_Callback(&motion);
    Camera(2010, work.stand, work.stand);
    camCtrlDisableFilmBars();
    Position(work.stand);
    EventSetRawAngle angle{0, ryo, work.stand, {0, 49152, 0}, 0};
    EVT_AT_SetAng_Callback(&angle);
    Describe(work, 3);
    work.mode = 99;
    FadeOut(120);
    return 140;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace map_stand
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 4
void HPAM_main_func(unsigned int request) {
    unsigned int *input = (unsigned int *)request;
    int index = request % 100;
    int divisor;
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(MapStandEventCallback, 5, 11, sizeof(MapStandEventWork), TASK_EVNT);
    MapStandEventWork *work = FTBL.HLib_GetTaskParameter(task);
    float reflector[4];
    work->task = task;
    work->mode = input[1];
    divisor = 10;
    work->phase = divisor;
    work->map = 0;
    work->initialChoice = 0;
    if (request < 99) {
        {
            int high = (index / 10) * 0x10000;
            register int low __asm__("r1") = (index % 10) * 0x1000000;
            low += SHEN_NAME4('P', 'D', '0', '0');
            SHENMUE_EVENT_OPAQUE(low);
            work->stand = high + low;
        }
    } else
        work->stand = input[0];

    switch (work->stand) {
    case SHEN_NAME4('P', 'D', '0', '0'):
    case SHEN_NAME4('P', 'D', '0', '1'):
    case SHEN_NAME4('P', 'D', '0', '2'):
    case SHEN_NAME4('P', 'D', '0', '3'):
        FTBL.EV_stepSetFlags(95, 0);
        work->item = 6012;
        work->map = SHEN_NAME4('P', 'A', 'R', '0');
        break;
    case SHEN_NAME4('P', 'D', '0', '4'):
        FTBL.EV_stepSetFlags(95, 0);
        work->item = 6015;
        work->map = SHEN_NAME4('P', 'A', 'K', '0');
        break;
    case SHEN_NAME4('P', 'D', '3', '2'):
    case SHEN_NAME4('P', 'D', '0', '5'):
        FTBL.EV_stepSetFlags(95, 0);
        work->item = 6013;
        work->map = SHEN_NAME4('P', 'A', 'R', '3');
        break;
    case SHEN_NAME4('P', 'D', '0', '6'):
    case SHEN_NAME4('P', 'D', '2', '6'):
    case SHEN_NAME4('P', 'D', '0', '7'):
    case SHEN_NAME4('P', 'D', '2', '7'):
        FTBL.EV_stepSetFlags(177, 0);
        work->item = 6011;
        work->map = SHEN_NAME4('P', 'W', 'S', '0');
        break;
    case SHEN_NAME4('P', 'D', '2', '2'):
    case SHEN_NAME4('P', 'D', '2', '5'):
    case SHEN_NAME4('P', 'D', '0', '8'):
    case SHEN_NAME4('P', 'D', '1', '9'):
        FTBL.EV_stepSetFlags(488, 0);
        work->item = 6006;
        work->map = SHEN_NAME4('P', 'W', 'E', '0');
        break;
    case SHEN_NAME4('P', 'D', '1', '0'):
    case SHEN_NAME4('P', 'D', '2', '1'):
    case SHEN_NAME4('P', 'D', '1', '3'):
    case SHEN_NAME4('P', 'D', '0', '9'):
        FTBL.EV_stepSetFlags(487, 0);
        work->item = 6008;
        work->map = SHEN_NAME4('P', 'W', 'K', '0');
        break;
    case SHEN_NAME4('P', 'D', '1', '1'):
    case SHEN_NAME4('P', 'D', '2', '4'):
    case SHEN_NAME4('P', 'D', '1', '8'):
        FTBL.EV_stepSetFlags(490, 0);
        work->item = 6007;
        work->map = SHEN_NAME4('P', 'W', 'R', '0');
        break;
    case SHEN_NAME4('P', 'D', '2', '0'):
    case SHEN_NAME4('P', 'D', '2', '3'):
    case SHEN_NAME4('P', 'D', '1', '5'):
    case SHEN_NAME4('P', 'D', '1', '6'):
        FTBL.EV_stepSetFlags(489, 0);
        work->item = 6010;
        work->map = SHEN_NAME4('P', 'W', 'N', '0');
        break;
    case SHEN_NAME4('P', 'D', '3', '0'):
    case SHEN_NAME4('P', 'D', '1', '2'):
    case SHEN_NAME4('P', 'D', '1', '4'):
    case SHEN_NAME4('P', 'D', '1', '7'):
        FTBL.EV_stepSetFlags(491, 0);
        work->item = 6009;
        work->map = SHEN_NAME4('P', 'W', 'T', '0');
        break;
    case SHEN_NAME4('P', 'D', '3', '1'):
    case SHEN_NAME4('P', 'D', '2', '8'):
    case SHEN_NAME4('P', 'D', '2', '9'):
        work->item = 6027;
        work->map = SHEN_NAME4('P', 'W', 'B', '0');
        break;
    default:
        FTBL.EventAssertNullsub("./src/et_HPAM.c", 247);
        break;
    }
    if (work->item != -1 && FTBL.GetItemState(work->item))
        work->mode = 2;
    work->cost = 10;
    reflector[0] = 1;
    reflector[1] = 1;
    reflector[2] = 1;
    reflector[3] = 1;
    FTBL.SetScenarioReflectorBoardValues(MAP_STAND_RYO, reflector);
    FTBL.SetRefBoardParamsForCharaById(MAP_STAND_RYO, 1);
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_EventSetUpHelpIcon_0(117, 0);
    FTBL.SetPlayerControlEnabled(0);
    EVT_AT_MenCtrl(16, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    if (1) {
        FTBL.HLib_SetupTaskDelay(-1);
    }
    FTBL.EV_SetCharaControllerFlags(MAP_STAND_RYO, 2, 0);
    FTBL.EV_SetCharaControllerFlags(MAP_STAND_RYO, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "HPAM", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0099");
    FTBL.EV_LoadCutsceneFromCurrentScene("0099E000.smp");
    EventDebugRegister(3, MapStandExitCallback, work, 2000000000);
    EventDebugCheck(3, 4);
}
#endif
#else
void HPAM_main_func(std::uintptr_t request) {
    using namespace map_stand;
    auto *input = reinterpret_cast<const std::uint32_t *>(request);
    auto *task = HLib::EnqueueTaskWithParameter(MapStandEventCallback, 5, 0x0b, sizeof(MapStandEventWork), AREA_EVENT_TASK);
    auto *work = static_cast<MapStandEventWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->mode = static_cast<std::int32_t>(input[1]);
    work->phase = 10;
    work->map = {};
    work->initialChoice = 0;
    if (request >= 99)
        work->stand = shen_name{input[0]};
    else {
        const auto n = static_cast<std::uint32_t>(request % 100);
        work->stand = shen_name{0x30304450U + (n % 10) * 0x01000000U + (n / 10) * 0x00010000U};
    }
    Identify(*work);
    if (work->item != -1 && GetItemState(work->item))
        work->mode = 2;
    work->cost = 10;
    const Vector4 light{1, 1, 1, 1};
    SetScenarioReflectorBoardValues(ryo, &light);
    EV_SetRefBoardParamsFor(ryo, 1);
    EV_SetNewSceneIndex();
    EV_EventSetUpHelpIcon_0(0x75, 0);
    SetPlayerControlEnabled(0);
    Film(16, 255);
    HLib::SetupTaskDelay(-1);
    Gravity(false);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("HPAM"), 0);
    EV_FreeAuthorPak(1, "0099");
    EV_LoadCutsceneFromCurrentScene("0099E000.smp");
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 4
void MapStandEventCallback(void *data) {
    MapStandEventWork *work = data;
    int delay;
    int (*function)(MapStandEventWork *);
    switch ((unsigned)work->mode) {
    case 0:
        function = MapStandIntro;
        break;
    case 1:
        function = MapStandBuy;
        break;
    case 2:
        function = MapStandOwned;
        break;
    case 99:
        goto end;
    default:
        return;
    }
    delay = function(work);
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
    return;
end:
    FTBL.HLib_SetCurrentTaskTo(MapStandExitCallback);
}
#endif
#else
void MapStandEventCallback(void *parameter) {
    auto &work = *static_cast<MapStandEventWork *>(parameter);
    int delay = 0;
    switch (work.mode) {
    case 0:
        delay = map_stand::Intro(work);
        break;
    case 1:
        delay = map_stand::Buy(work);
        break;
    case 2:
        delay = map_stand::Owned(work);
        break;
    case 99:
        HLib::SetCurrentTaskTo(MapStandExitCallback);
        return;
    default:
        return;
    }
    if (delay)
        HLib::SetupTaskDelay(delay);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_AREA_MAP_STAND_PART == 6
void MapStandExitCallback(void *data) {
    MapStandEventWork *work = data;
    FTBL.LoadCutsceneAndSoundProgramForArea();
    EVT_AT_MenCtrl(8, 255, 0, 0, 0, 0, 0, 0, 0, 0);
    EventDebugUnregister(3);
    EVT_AT_CharaDisp(MAP_STAND_RYO, 0, 0);
    FTBL.SetRefBoardParamsForCharaById(MAP_STAND_RYO, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(MAP_STAND_RYO), 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(MAP_STAND_RYO));
#endif
    if (work->map)
        FTBL.SetRefBoardParamsForCharaById(work->map, 0);
    FTBL.EV_SetCharaControllerFlags(MAP_STAND_RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(MAP_STAND_RYO, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.EV_FreeAuthorPak(0, "0099");
    FTBL.EVS_LoopCamera(0, 0, 0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "HPAM", 0, 0);
}
#endif
#else
void MapStandExitCallback(void *parameter) {
    using enum CameraState;
    using namespace map_stand;
    auto &work = *static_cast<MapStandEventWork *>(parameter);
    sbtLoadProgram();
    Film(8, 255);
    EnableScenarioCharacterDisplay(ryo);
    EV_SetRefBoardParamsFor(ryo, 0);
    mtwkUpdateWithPosition(scenFindMotionwork(ryo), nullptr, 0);
    hndlSetFlags(ctrlGetCharaByName(ryo));
    if (work.map.name)
        EV_SetRefBoardParamsFor(work.map, 0);
    Gravity(true);
    EV_NPC_NewLoadSw(1);
    EV_FreeAuthorPak(0, "0099");
    EVS_LoopCamera(0, {}, {});
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    HLib::ResolveDeferredCallback(HLib::GetCurrentParentTask());
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work.task);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("HPAM"), 0);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition areaHPAMScriptDefinition{.areaId = SHEN_NAME(HPAM), .field04 = 0, .init = nullptr, .main = HPAM_main_func};
} // namespace shenmue::s2
#endif
