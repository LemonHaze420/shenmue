#include "s2/areas/area_4nin.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/load_title.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/hlib.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/math.hpp"
#include "s2/memo.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/scene_data.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include <cstddef>

namespace shenmue::s2::areas {
namespace {
#endif
struct ChaseContext {
    shen_name character;
    unsigned int state;
    Vector3 position;
    Vector3i rotation;
    float normalSpeed, nearSpeed;
    int pointCount, cursor;
#if defined(SHENMUE_EVENT_OVERLAY)
    unsigned int phase;
#else
    std::int64_t phase;
#endif
};
#if !defined(SHENMUE_EVENT_OVERLAY)
static_assert(offsetof(ChaseContext, position) == 8);
static_assert(offsetof(ChaseContext, normalSpeed) == 0x20);
static_assert(offsetof(ChaseContext, phase) == 0x30);
static_assert(sizeof(ChaseContext) == 0x38);
#else
typedef char ChaseContextSize[(sizeof(ChaseContext) == 52) ? 1 : -1];
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
static const float chaseScale[4] = {.85f, .85f, .85f, 1.0f};
#define SHENMUE_AREA_4NIN_CLJ_POINTS
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_CLJ_POINTS
#define SHENMUE_AREA_4NIN_REN_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_REN_ROUTE
static int renAuxiliary[6] = {0};
static ChaseRoute renRoute = {renPoints, 26, renLengths, {0}, {0}, renLanes, renAuxiliary, 0x314e4552U, 0};
#define SHENMUE_AREA_4NIN_SAM_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_SAM_ROUTE
static int samAuxiliary[3] = {0};
static ChaseRoute samRoute = {samPoints, 12, samLengths, {0}, {0}, samLanes, samAuxiliary, 0x4d4d4153U, 0};
#define SHENMUE_AREA_4NIN_LLY_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_LLY_ROUTE
static int llyAuxiliary[7] = {0};
static ChaseRoute llyRoute = {llyPoints, 31, llyLengths, {0}, {0}, llyLanes, llyAuxiliary, 0x594c414cU, 0};
static Vector3 cljRoutePoints[13] = {{199.90542602539062f, 0.0f, 417.82366943359375f}, {207.35260009765625f, 0.0f, 416.1684265136719f},
    {214.79977416992188f, 0.0f, 414.51318359375f}, {220.85818481445312f, 0.0f, 401.0722351074219f}, {221.0061798095703f, 0.0f, 381.1312255859375f},
    {221.7391357421875f, 0.0f, 328.6161193847656f}, {225.63121032714844f, 0.0f, 325.2008056640625f}, {233.7857208251953f, 0.0f, 325.0539245605469f},
    {241.388671875f, 0.0f, 315.9464111328125f}, {252.47738647460938f, 0.0f, 304.45184326171875f}, {260.40838623046875f, 0.0f, 303.9377136230469f},
    {264.1535949707031f, 0.0f, 303.97442626953125f}, {267.8988037109375f, 0.0f, 304.0111389160156f}};
static float cljLengths[11] = {141.1116485595703f, 8.07741641998291f, 13.52163314819336f, 23.782251358032227f, 38.48170852661133f, 12.378488540649414f,
    7.566470146179199f, 11.342653274536133f, 13.479217529296875f, 8.096562385559082f, 4.385264873504639f};
static float cljLanes[20] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
static int cljAuxiliary[3] = {0};
static ChaseRoute cljRoute = {cljRoutePoints, 13, cljLengths, {0}, {0}, cljLanes, cljAuxiliary, 0x4a4c4f43U, 0};
static shen_name npcNames[] = {
    SHEN_NAME4('R', 'E', 'N', '_'), SHEN_NAME4('S', 'A', 'M', '_'), SHEN_NAME4('L', 'L', 'Y', '_'), SHEN_NAME4('C', 'L', 'J', '_'), 0xffffffffU};
static Vector3 routeFacingTarget = {232.0f, 100.25f, 431.5f};
static Vector3 samSleepPosition = {237.5f, 98.30000305175781f, 461.8999938964844f};
static Vector3i samSleepRotation = {0, 32768, 0};
static Vector3 renOrigin = {283.0f, 100.0f, 487.0f};
static Vector3i renOriginRotation = {0, 0, 0};
static Vector3 samOrigin = {233.3000030517578f, 101.56999969482422f, 457.6499938964844f};
static Vector3i samOriginRotation = {0, 32768, 0};
static Vector3 samFinishPosition = {237.5f, 98.30000305175781f, 461.8999938964844f};
static Vector3i samFinishRotation = {0, 32768, 0};
static Vector3 llyOrigin = {252.0f, 100.2239990234375f, 364.5f};
static Vector3i llyOriginRotation = {0, 32768, 0};
static Vector3 llySleepPosition = {252.4499969482422f, 100.2239990234375f, 366.9200134277344f};
static Vector3i llySleepRotation = {0, 49152, 0};
static Vector3 cljSleepPosition = {255.9241943359375f, 100.2239990234375f, 305.4206848144531f};
static Vector3i cljSleepRotation = {0, 57344, 0};
static Vector3 dummyPosition = {256.0f, 100.2239990234375f, 305.75f};
static Vector3i dummyRotation = {0, 0, 0};
static Vector3 cljCapturePosition = {256.0f, 100.2239990234375f, 305.0f};
static Vector3 ryoReturnPosition = {256.5f, 100.2239990234375f, 304.5f};
static Vector3i ryoReturnRotation = {0, 16384, 0};
static Vector3 samFencePosition = {233.3000030517578f, 101.56999969482422f, 455.79998779296875f};
static Vector3i samFenceRotation = {0, 32768, 0};
static Vector3 samLandingPosition = {233.0f, 98.31999969482422f, 463.5f};
static Vector3i samLandingRotation = {0, 49152, 0};
static Vector3 samTransitionPosition = {237.3000030517578f, 98.32499694824219f, 463.1000061035156f};
static Vector3i samTransitionRotation = {0, 49152, 0};
static Vector3 llyTransitionPosition = {253.5f, 100.2239990234375f, 365.9200134277344f};
static Vector3i llyTransitionRotation = {0, 17294, 0};
static Vector3 cljExtraPosition = {254.0f, 100.2239990234375f, 306.79998779296875f};
static Vector3i cljExtraRotation = {0, 57344, 0};
static unsigned int mainState, prelude;
static ChaseContext renChase, samChase, llyChase, cljChase;
static int reservedFlags0, reservedFlags1;
static Vector3 playerPosition;
static int subState, authorFlag;
static signed char renGrace;
static int escaped;

#else
struct RenRouteStorage {
    NpcRouteNode node{offsetof(RenRouteStorage, points), 26, offsetof(RenRouteStorage, lengths), {}, {}, offsetof(RenRouteStorage, lanes),
        offsetof(RenRouteStorage, auxiliary), shen_name{827213138U}, 0};
#define SHENMUE_AREA_4NIN_REN_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_REN_ROUTE
    std::uint8_t auxiliary[24]{};
};
RenRouteStorage renRoute;
struct SamRouteStorage {
    NpcRouteNode node{offsetof(SamRouteStorage, points), 12, offsetof(SamRouteStorage, lengths), {}, {}, offsetof(SamRouteStorage, lanes),
        offsetof(SamRouteStorage, auxiliary), shen_name{1296908627U}, 0};
#define SHENMUE_AREA_4NIN_SAM_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_SAM_ROUTE
    std::uint8_t auxiliary[10]{};
};
SamRouteStorage samRoute;
struct LlyRouteStorage {
    NpcRouteNode node{offsetof(LlyRouteStorage, points), 31, offsetof(LlyRouteStorage, lengths), {}, {}, offsetof(LlyRouteStorage, lanes),
        offsetof(LlyRouteStorage, auxiliary), shen_name{1498169676U}, 0};
#define SHENMUE_AREA_4NIN_LLY_ROUTE
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_LLY_ROUTE
    std::uint8_t auxiliary[29]{};
};
LlyRouteStorage llyRoute;
constexpr Vector3 p9cc138{256.5f, 100.2239990234375f, 304.5f};
constexpr Vector3i p9cc178{0, 49152, 0};
constexpr Vector3i p9cc260{0, 32768, 0};
constexpr Vector3 p9cc270{237.3000030517578f, 98.32499694824219f, 463.1000061035156f};
constexpr Vector3 p9cc280{254.0f, 100.2239990234375f, 306.79998779296875f};
constexpr Vector3 p9cc2d8{252.4499969482422f, 100.2239990234375f, 366.9200134277344f};
constexpr Vector3i p9cc428{0, 32768, 0};
constexpr Vector3 p9cc580{256.0f, 100.2239990234375f, 305.75f};
constexpr Vector3 p9cc590{233.3000030517578f, 101.56999969482422f, 455.79998779296875f};
constexpr Vector3 p9cc5a0{233.0f, 98.31999969482422f, 463.5f};
constexpr Vector3 p9cc5b0{283.0f, 100.0f, 487.0f};
constexpr Vector3 p9cc5c0{232.0f, 100.25f, 431.5f};
constexpr Vector3i p9cc688{0, 16384, 0};
constexpr Vector3 p9cc698{256.0f, 100.2239990234375f, 305.0f};
constexpr Vector3 p9cc790{252.0f, 100.2239990234375f, 364.5f};
constexpr Vector3 p9cc7a0{255.9241943359375f, 100.2239990234375f, 305.4206848144531f};
constexpr Vector3 p9cc928{253.5f, 100.2239990234375f, 365.9200134277344f};
constexpr Vector3 p9cc990{237.5f, 98.30000305175781f, 461.8999938964844f};
constexpr Vector3i p9cc9a0{0, 57344, 0};
constexpr Vector3i p9cc9b0{0, 57344, 0};
constexpr Vector3i p9cc9c0{0, 49152, 0};
#define SHENMUE_AREA_4NIN_CLJ_POINTS
#include "s2/areas/area_4nin_routes.inc"
#undef SHENMUE_AREA_4NIN_CLJ_POINTS

constexpr shen_name ryo{SHEN_NAME(RYO_)}, ren{SHEN_NAME(REN_)}, sam{SHEN_NAME(SAM_)}, lly{SHEN_NAME(LLY_)}, clj{SHEN_NAME(CLJ_)}, a014{SHEN_NAME(a014)},
    dummy{SHEN_NAME(DUMY)};
constexpr shen_name npcNames[]{ren, sam, lly, clj, shen_name{0xffffffffU}};
constexpr shen_name allNames[]{ryo, ren, sam, lly, clj};
constexpr std::uint32_t Init = SHEN_NAME(INIT), Run = make_shen_name('R', 'U', 'N', ' '), Start = SHEN_NAME(STRT), Auth = SHEN_NAME(AUTH),
                        Exit = SHEN_NAME(EXIT), Idle = SHEN_NAME(IDLE), Sleep = SHEN_NAME(SLEP), Goal = SHEN_NAME(GOAL), Capture = SHEN_NAME(CAPT),
                        Finish = make_shen_name('F', 'I', 'N', ' '), Fence = SHEN_NAME(FENC), Battle = SHEN_NAME(BATL), Exit2 = SHEN_NAME(EXT2);
ChaseContext renChase{}, samChase{}, llyChase{}, cljChase{};
Vector3 playerPosition{};
std::uint32_t mainState{}, subState{};
std::int32_t authorFlag{}, renGrace{}, prelude{}, escaped{};

MotionWork *MotionFor(shen_name name);
void Film(std::uint32_t frames, std::uint8_t start, std::uint8_t target);
void Play(shen_name name, std::uint16_t motion);
void Place(shen_name name, const Vector3 &position, const Vector3i &rotation);
void Controllers(shen_name name, bool enabled);
void RetireNpc(shen_name name);
void Hide(shen_name name);
void AuthName(shen_name name);
void Package(std::int32_t mode, const char *name, std::int32_t category);
void LoadAuthor(const char *name);
void ResetCharacter(shen_name name);
void RetireInteractions();
float DistanceSquared(const Vector3 &position);
void FaceTarget(shen_name name, const Vector3 &target);
bool UpdatePace(ChaseContext &context);
void UpdateRouteCapture(ChaseContext &context);
void AdmitRoute(ChaseContext &context, const NpcRouteNode &route, const Vector3 &origin, std::int32_t yaw, bool clearSecond);
void ReadTransform(ChaseContext &context);
void SamExtra();
void LlyExtra();
void CljExtra();
struct MessageWork {
    const char *text;
    std::int32_t frames;
};
void WaitMessage(void *data);
void PrintMessage(void *data);
void UpdateRen(void *);
void StartBattle(ChaseContext &context);
void BeginCapture(ChaseContext &context, bool transition);
void UpdateSam(void *);
void UpdateLly(void *);
void SetupCoolJAuthor();
void UpdateCoolJAuthor(void *);
void SteerClj();
void UpdateClj(void *);
void SetupChasePositions();
void StartChase();
void StartAuthors();
void NightAuthorModels(std::int32_t frame, bool second);
void UpdateMain(void *);
void Initialize4Nin();
void ChaseModuleNoOp();
void Start4Nin(std::uintptr_t);
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
MotionWork *MotionFor(shen_name name) {
    return FindMotionWork(ctrlGetScenarioChara(name));
}
void Film(std::uint32_t frames, std::uint8_t start, std::uint8_t target) {
    SetScreenFilmFade(frames, start, 0, 0, 0, target, 0, 0, 0);
}
void Play(shen_name name, std::uint16_t motion) {
    mtwkRequestMotion(MotionFor(name), motion, MotionRegion::LowerBody);
}
void Place(shen_name name, const Vector3 &position, const Vector3i &rotation) {
    EV_AT_SetPos(name, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(name, EventTransformFlags::AllAxes, rotation);
}
void Controllers(shen_name name, bool enabled) {
    const auto state = enabled ? NpcCharacterControllerState::Enabled : NpcCharacterControllerState::Disabled;
    EV_SetCharaControllerFlags(name, 2, state);
    EV_SetCharaControllerFlags(name, 3, state);
}
void RetireNpc(shen_name name) {
    PlaceNpcAtAreaPoint(name, shen_name{}, nullptr, 0);
    EV_npcLockUnlock(name);
    EV_npcFree(name);
}
void Hide(shen_name name) {
    EV_DisableCharacterDisplay(name);
    EV_ToggleCharacterFlag(name);
}
void AuthName(shen_name name) {
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(name.name));
}
void Package(std::int32_t mode, const char *name, std::int32_t category = 0) {
    EV_pakUtils(category, mode, reinterpret_cast<std::uintptr_t>(name), 0);
}
void LoadAuthor(const char *name) {
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::SceneDirectory)),
        reinterpret_cast<std::uintptr_t>(name));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
}
void AdmitRoute(ChaseContext &context, const NpcRouteNode &route, const Vector3 &origin, std::int32_t yaw, bool clearSecond) {
    FaceTarget(context.character, p9cc5c0);
    BindNpcScriptRoute(context.character, &route, &origin, yaw);
    if (auto *live = FindNpcRouteStateContext(context.character))
        SetNpcRouteMotionState(*live, 1, false);
    if (clearSecond)
        SetNpcScriptRouteFlags(nullptr, context.character, 0, 2);
    SetNpcScriptRouteFlags(nullptr, context.character, 0, 4);
    context.state = Run;
}
void ReadTransform(ChaseContext &context) {
    EV_GetCharaPosition(context.character, CHARACTER_TRANSLATION_ROOT, &context.position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(context.character, &context.rotation, EventTransformFlags::World);
}
void WaitMessage(void *data) {
    auto &work = *static_cast<MessageWork *>(data);
    if (work.frames-- == 1) {
        ctrlStopSubtitles();
        HLib::DestroyCurrentTask();
    }
}
void PrintMessage(void *data) {
    dbgPrintEventMessage(static_cast<MessageWork *>(data)->text);
    HLib::SetCurrentTaskTo(WaitMessage);
}
void StartBattle(ChaseContext &context) {
    if (filmCheckFadeTrackColour())
        return;
    shenToggleAreaFlags(0);
    Play(ryo, 0xf003);
    shenLoadEventFrom("4BTL.EV3", EventFunctionType::Event3);
    ExecuteAreaMainFunction("4BTL.EV3", static_cast<std::uintptr_t>(context.phase));
    context.state = Idle;
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
}
void BeginCapture(ChaseContext &context, bool transition) {
    RetireInteractions();
    SetPlayerControlEnabled(0);
    shenToggleAreaFlags(2);
    if (transition)
        mtwkCopyTransition(MotionFor(context.character), nullptr, 0, 1, 0);
    subState = 0;
    context.state = Capture;
    Film(15, 0, 255);
}
void NightAuthorModels(std::int32_t frame, bool second) {
    if (!EV_GetShenmueFlag(0xff))
        return;
    for (shen_name name : allNames) {
        auto *character = ctrlGetScenarioChara(name);
        SetPluralControlFor(character, 1);
        SetScenarioCharacterType(name, CharacterTypeDefault);
        SetHighModelXYZ(character, 0, 0, 0);
        if (name.name != ryo.name || !second || frame < 1297)
            SetHighModelXYZ(character, 0, 1, 0);
    }
}
void ChaseModuleNoOp() {
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Run4Nin(void) {
    HLibTask *task;
    FTBL.EventSystemNullsub();
    Initialize4Nin();
    Setup4Nin();
    task = FTBL.HLib_EnqueueTaskWithoutParameter(UpdateMain, 6, 11, SHEN_NAME4('4', 'n', 'i', 'n'));
    EVT_UTL_SetNPCLowQualityHands(0);
    Queue_EVT_UTL_LoadNPCChara_3(npcNames, task);
}
#else
void Start4Nin(std::uintptr_t) {
    ChaseModuleNoOp();
    mainState = Init;
    subState = 0;
    authorFlag = 0;
    renGrace = 90;
    SetPlayerControlEnabled(0);
    Film(0, 255, 255);
    FinishLoading();
    ReleaseNpcScriptRouteOwner();
    SetScenarioFollowCharacter(shen_name{});
    if (g_currentMap.name == SHEN_NAME(4NIN)) {
        EV_SetObjectFlagByIndex(14, 0);
        SetWeatherUpdateEnabledTo(1);
        RefreshWeatherForCurrentTime(0);
        EV_UpdateWeather();
    }
    auto *owner = HLib::EnqueueTaskWithoutParameter(UpdateMain, 6, 11, static_cast<std::int32_t>(SHEN_NAME(4nin)));
    SetGenericNpcLowQualityHands(false);
    Queue_EVT_UTL_LoadNPCChara(npcNames, owner);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateMain(void *data) {
    EventDateTime time;
    Vector3 position;
    Vector3i rotation;
    if (FTBL.EV_GetShenmueFlag(0x375) || FTBL.EV_GetShenmueFlag(0x377)) {
        if (FTBL.EV_GetPlayerFlag(11, 306)) {
            mainState = SHEN_NAME4('E', 'X', 'I', 'T');
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('R', 'E', 'N', '_'), 0, 0, 0);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('L', 'L', 'Y', '_'), 0, 0, 0);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('C', 'L', 'J', '_'), 0, 0, 0);
            FTBL.npcLockUnlock(SHEN_NAME4('R', 'E', 'N', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('L', 'L', 'Y', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('C', 'L', 'J', '_'));
            FTBL.npcFree(SHEN_NAME4('R', 'E', 'N', '_'));
            FTBL.npcFree(SHEN_NAME4('L', 'L', 'Y', '_'));
            FTBL.npcFree(SHEN_NAME4('C', 'L', 'J', '_'));
        } else {
            mainState = SHEN_NAME4('E', 'X', 'I', 'T');
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('R', 'E', 'N', '_'), 0, 0, 0);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('S', 'A', 'M', '_'), 0, 0, 0);
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('C', 'L', 'J', '_'), 0, 0, 0);
            FTBL.npcLockUnlock(SHEN_NAME4('R', 'E', 'N', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('S', 'A', 'M', '_'));
            FTBL.npcLockUnlock(SHEN_NAME4('C', 'L', 'J', '_'));
            FTBL.npcFree(SHEN_NAME4('R', 'E', 'N', '_'));
            FTBL.npcFree(SHEN_NAME4('S', 'A', 'M', '_'));
            FTBL.npcFree(SHEN_NAME4('C', 'L', 'J', '_'));
        }
    }
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, &playerPosition, 0);
    switch (mainState) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        FTBL.UnknownCharaFunc(SHEN_NAME4('R', 'E', 'N', '_'));
        FTBL.UnknownCharaFunc(SHEN_NAME4('S', 'A', 'M', '_'));
        FTBL.UnknownCharaFunc(SHEN_NAME4('L', 'L', 'Y', '_'));
        FTBL.UnknownCharaFunc(SHEN_NAME4('C', 'L', 'J', '_'));
        subState = 0;
        if (FTBL.EV_GetShenmueFlag(0x7f)) {
            FTBL.EV_SetPlayerFlag(12, 1425, 0);
            FTBL.EV_SetPlayerFlag(12, 1006, 1);
            FTBL.npcResetDateTimeIfNeeded();
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"PREAUTH", 0);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')));
            FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')));
            FTBL.EV_FreeAuthorPak(1, "0061");
            FTBL.EV_LoadCutsceneFromCurrentScene("0061A000");
            FTBL.MapModelSlotCacheUtil(4);
            FTBL.EV_authSceneCtrl(SHEN_NAME4('P', 'R', 'E', '1'));
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 1);
            mainState = SHEN_NAME4('A', 'U', 'T', 'H');
            prelude = 1;
        } else {
            FTBL.SetPlayerControlEnabled(1);
            FTBL.EV_SetPlayerFlag(12, 1425, 1);
            StartChase();
            mainState = SHEN_NAME4('R', 'U', 'N', ' ');
            subState = SHEN_NAME4('R', 'U', 'N', ' ');
            prelude = 0;
        }
        break;
    case SHEN_NAME4('A', 'U', 'T', 'H'):
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_authSceneCtrl(SHEN_NAME4('P', 'R', 'E', '2'));
            FTBL.camCtrlSetFarDistance(150.0f);
            FTBL.EV_SetPlayerFlag(12, 0x8b4, 1);
            mainState = SHEN_NAME4('S', 'T', 'R', 'T');
            break;
        }
        switch (FTBL.EV_authSceneCtrl(-6)) {
        case 151:
            FTBL.EV_SetPlayerFlag(12, 0x8b4, 1);
            break;
        case 350:
            FTBL.camCtrlSetFarDistance(100.0f);
            break;
        case 390:
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('L', 'L', 'Y', '_'));
            break;
        case 405:
            FTBL.camCtrlSetFarDistance(80.0f);
            break;
        case 410:
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('S', 'A', 'M', '_'));
            break;
        }
        if (FTBL.EV_GetShenmueFlag(0xff)) {
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 1);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 1);
            FTBL.SetScenarioCharacterType(SHEN_NAME4('R', 'Y', 'O', '_'), 0);
            FTBL.SetScenarioCharacterType(SHEN_NAME4('R', 'E', 'N', '_'), 0);
            FTBL.SetScenarioCharacterType(SHEN_NAME4('S', 'A', 'M', '_'), 0);
            FTBL.SetScenarioCharacterType(SHEN_NAME4('L', 'L', 'Y', '_'), 0);
            FTBL.SetScenarioCharacterType(SHEN_NAME4('C', 'L', 'J', '_'), 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 1, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 0, 0, 0);
            FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 0, 1, 0);
        }
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'):
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '0', '1', '4'));
            FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('a', '0', '1', '4'));
            FTBL.EV_FreeAuthorPak(0, "0061");
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "PREAUTH", 0, 0);
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')));
            FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')));
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 0);
            FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 0);
            FTBL.EV_stepSetFlags(0x7f, 0);
            FTBL.GetCurrentDateTime((DateTime *)&time);
            FTBL.npcAdvanceTime(time.hour, time.minute);
            position.x = 195.4f;
            position.y = 98.87f;
            position.z = 414.8f;
            rotation.x = 0;
            rotation.y = 43690;
            rotation.z = 0;
            FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &position);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &rotation, 0);
            StartChase();
            FTBL.EV_LoadAudio("0061A000", 1);
            FTBL.EV_spmBeginSampleExecute(0);
            mainState = SHEN_NAME4('R', 'U', 'N', ' ');
            subState = SHEN_NAME4('R', 'U', 'N', ' ');
            FTBL.MapModelSlotCacheUtil(5);
            FTBL.EV_SetPlayerFlag(12, 0x8b4, 0);
        } else {
            switch (FTBL.EV_authSceneCtrl(-6)) {
            case 406:
                FTBL.camCtrlSetFarDistance(60.0f);
                break;
            case 776:
                FTBL.EV_SetPlayerFlag(12, 0x8b4, 0);
                break;
            case 890:
                FTBL.camCtrlSetFarDistance(95.0f);
                break;
            case 1045:
                FTBL.EV_SetPlayerFlag(12, 0x8b4, 1);
                break;
            case 1273:
                FTBL.EV_SetPlayerFlag(12, 0x8b4, 0);
                break;
            }
            if (FTBL.EV_GetShenmueFlag(0xff)) {
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 1);
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 1);
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 1);
                FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 1);
                FTBL.SetScenarioCharacterType(SHEN_NAME4('R', 'Y', 'O', '_'), 0);
                FTBL.SetScenarioCharacterType(SHEN_NAME4('R', 'E', 'N', '_'), 0);
                FTBL.SetScenarioCharacterType(SHEN_NAME4('S', 'A', 'M', '_'), 0);
                FTBL.SetScenarioCharacterType(SHEN_NAME4('L', 'L', 'Y', '_'), 0);
                FTBL.SetScenarioCharacterType(SHEN_NAME4('C', 'L', 'J', '_'), 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0, 0, 0);
                if (FTBL.EV_authSceneCtrl(-6) < 1297)
                    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'Y', 'O', '_')), 0, 1, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('R', 'E', 'N', '_')), 0, 1, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('S', 'A', 'M', '_')), 0, 1, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 1, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 0, 0, 0);
                FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')), 0, 1, 0);
            }
        }
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        if (subState != SHEN_NAME4('R', 'U', 'N', ' ')) {
            if (subState == SHEN_NAME4('F', 'E', 'N', 'C'))
                StartAuthors();
            break;
        }
        CheckFence();
        if (playerPosition.x > 245.5f && playerPosition.x < 249.5f && playerPosition.z > 444.5f && playerPosition.z < 448.0f) {
            renChase.normalSpeed = .7f;
            renChase.nearSpeed = .7f;
        }
        if (playerPosition.x > 257.0f && playerPosition.x < 261.0f && playerPosition.z > 431.0f && playerPosition.z < 450.0f) {
            renChase.normalSpeed = 1.3f;
            renChase.nearSpeed = 1.3f;
        }
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        FTBL.EV_SetPlayerFlag(12, 1006, 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "CHASE4", 0, 0);
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
}
#else
void UpdateMain(void *) {
    const auto frame = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame));
    if (GetCurrentAuthorId().name == SHEN_NAME(PRE2)) {
        if (frame == 458)
            snapSetDesc(1);
        else if (frame == 480)
            snapSetDesc(0);
    }
    if (EV_GetShenmueFlag(0x375) || EV_GetShenmueFlag(0x377)) {
        mainState = Exit;
        const shen_name other = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 306) ? lly : sam;
        RetireNpc(ren);
        RetireNpc(other);
        RetireNpc(clj);
    }
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &playerPosition, EventTransformFlags::World);
    switch (mainState) {
    case Init:
        for (shen_name name : npcNames) {
            if (name.name == 0xffffffffU)
                break;
            EV_npcUnknownFunc(name);
        }
        subState = 0;
        if (EV_GetShenmueFlag(0x7f)) {
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1425, 0);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 1);
            npcResetDateTimeIfNeeded();
            Play(ryo, 0xf003);
            LoadAuthor("PREAUTH");
            for (shen_name name : npcNames) {
                if (name.name == 0xffffffffU)
                    break;
                SetLowQualityHands(ctrlGetScenarioChara(name));
            }
            EV_FreeAuthorPak(1, "0061");
            EV_LoadCutsceneFromCurrentScene("0061A000");
            camCtrlCacheUtil(4);
            AuthName(SHEN_NAME(PRE1));
            for (shen_name name : allNames)
                SetPluralControlFor(ctrlGetScenarioChara(name), 1);
            mainState = Auth;
            prelude = 1;
        } else {
            SetPlayerControlEnabled(1);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1425, 1);
            StartChase();
            mainState = Run;
            subState = Run;
            prelude = 0;
        }
        break;
    case Auth:
        if (EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            switch (frame) {
            case 151:
                EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 1);
                break;
            case 350:
                camCtrlSetFarDistance(100);
                break;
            case 390:
                EV_DisableCharacterDisplay(lly);
                break;
            case 405:
                camCtrlSetFarDistance(80);
                break;
            case 410:
                EV_DisableCharacterDisplay(sam);
                break;
            default:
                break;
            }
            NightAuthorModels(frame, false);
        } else {
            AuthName(SHEN_NAME(PRE2));
            camCtrlSetFarDistance(150);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 1);
            mainState = Start;
        }
        break;
    case Start:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            Hide(a014);
            EV_FreeAuthorPak(0, "0061");
            Package(6, "PREAUTH");
            for (shen_name name : npcNames) {
                if (name.name == 0xffffffffU)
                    break;
                hndlSetFlags(ctrlGetScenarioChara(name));
            }
            for (shen_name name : allNames)
                SetPluralControlFor(ctrlGetScenarioChara(name), 0);
            EV_stepSetFlags(0, 0x7f);
            DateTime time{};
            shenGetCurrentDateTime(time);
            npcAdvanceTime(time.hour, time.minute);
            Place(ryo, {195.4f, 98.87f, 414.8f}, {0, 43690, 0});
            StartChase();
            EV_LoadAudio("0061A000", 1);
            EV_spmBeginSampleExecute();
            mainState = Run;
            subState = Run;
            camCtrlCacheUtil(5);
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 0);
            Film(0, 0, 255);
            Film(30, 255, 0);
        } else {
            switch (frame) {
            case 406:
                camCtrlSetFarDistance(60);
                break;
            case 776:
            case 1273:
                EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 0);
                break;
            case 890:
                camCtrlSetFarDistance(95);
                break;
            case 1045:
                EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 0x8b4, 1);
                break;
            default:
                break;
            }
            NightAuthorModels(frame, true);
        }
        break;
    case Run:
        if (subState == Run) {
            if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 305) && !EV_GetShenmueFlag(0x2be)) {
                subState = Fence;
                authorFlag = 0;
                StartAuthors();
            }
            if (playerPosition.x > 245.5f && playerPosition.x < 249.5f && playerPosition.z > 444.5f && playerPosition.z < 448)
                renChase.normalSpeed = renChase.nearSpeed = .7f;
            if (playerPosition.x > 257 && playerPosition.x < 261 && playerPosition.z > 431 && playerPosition.z < 450)
                renChase.normalSpeed = renChase.nearSpeed = 1.3f;
        } else if (subState == Fence)
            StartAuthors();
        break;
    case Exit:
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
        Package(6, "CHASE4");
        HLib::DestroyCurrentTask();
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void StartChase(void) {
    SetupChasePositions();
    QueueChaseTasks();
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.EV_NPC_NewLoadSw_0(1);
}
#else
void StartChase() {
    SetupChasePositions();
    HLib::EnqueueTaskWithoutParameter(UpdateRen, 4, 11, static_cast<std::int32_t>(SHEN_NAME(tren)));
    renChase.character = ren;
    renChase.normalSpeed = 1.18f;
    renChase.nearSpeed = 1.2f;
    renChase.state = Init;
    renChase.phase = 0;
    HLib::EnqueueTaskWithoutParameter(UpdateSam, 4, 11, static_cast<std::int32_t>(SHEN_NAME(tsam)));
    samChase.character = sam;
    samChase.normalSpeed = 1;
    samChase.nearSpeed = 1.1f;
    samChase.state = Init;
    samChase.phase = 0;
    HLib::EnqueueTaskWithoutParameter(UpdateLly, 4, 11, static_cast<std::int32_t>(SHEN_NAME(tlly)));
    llyChase.character = lly;
    llyChase.normalSpeed = .83f;
    llyChase.nearSpeed = 1;
    llyChase.state = Init;
    llyChase.phase = 0;
    HLib::EnqueueTaskWithoutParameter(UpdateClj, 4, 11, static_cast<std::int32_t>(SHEN_NAME(tclj)));
    cljChase.character = clj;
    cljChase.normalSpeed = 1.15f;
    cljChase.nearSpeed = 1.25f;
    cljChase.state = Init;
    cljChase.phase = 0;
    SetPlayerControlEnabled(1);
    camCtrlSetState(CameraState::Init);
    camCtrlSetFovTransitionTo(true);
    EV_NPC_NewLoadSw(1);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Setup4Nin(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
    FTBL.FinishLoading();
    FTBL.EventFunction870(0);
    FTBL.SetScenarioFollowCharacter(0);
    if (g_currentMap == SHEN_NAME4('4', 'N', 'I', 'N')) {
        FTBL.SetObjectFlagByIndex(14, 0);
        FTBL.SetWeatherUpdateEnabledTo(1);
        FTBL.RefreshWeatherForCurrentTime(0);
        FTBL.UpdateWeather();
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupChasePositions(void) {
    Vector3 position;
    Vector3i rotation;
    position.x = 202;
    position.y = 98.87f;
    position.z = 420;
    rotation.x = 0;
    rotation.y = 43691;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'E', 'N', '_'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'E', 'N', '_'), 0x38000000, &rotation, 0);
    position.x = 203;
    position.y = 98.87f;
    position.z = 423;
    rotation.x = 0;
    rotation.y = 45512;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &rotation, 0);
    position.x = 201.5f;
    position.y = 98.87f;
    position.z = 415;
    rotation.x = 0;
    rotation.y = 43691;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'L', 'Y', '_'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'L', 'Y', '_'), 0x38000000, &rotation, 0);
    position.x = 210;
    position.y = 99.29f;
    position.z = 415;
    rotation.x = 0;
    rotation.y = 56543;
    rotation.z = 0;
    FTBL.EV_AT_SetPos(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'E', 'N', '_')), 0xf006, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0xf006, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 0xf006, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0xf006, 0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'E', 'N', '_'), 2, 1);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'E', 'N', '_'), 3, 1);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 2, 1);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 3, 1);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 2, 1);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 3, 1);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 2, 1);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 3, 1);
    } while (0);
}
#else
void SetupChasePositions() {
    Place(ren, {202, 98.87f, 420}, {0, 43691, 0});
    Place(sam, {203, 98.87f, 423}, {0, 45512, 0});
    Place(lly, {201.5f, 98.87f, 415}, {0, 43691, 0});
    Place(clj, {210, 99.29f, 415}, {0, 56543, 0});
    for (shen_name name : npcNames) {
        if (name.name == 0xffffffffU)
            break;
        Play(name, 0xf006);
        Controllers(name, true);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CheckFence(void) {
    if (!FTBL.EV_GetPlayerFlag(11, 305) && !FTBL.EV_GetShenmueFlag(0x2be)) {
        subState = SHEN_NAME4('F', 'E', 'N', 'C');
        authorFlag = 0;
        StartAuthors();
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void StartAuthors(void) {
    int active;
    switch (authorFlag) {
    case 0: {
        FTBL.SetPlayerControlEnabled(0);
        do {
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
        } while (0);
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_ResetFreeTalkFlags();
        FTBL.EV_FreeAuthorPak(1, "0061");
        FTBL.EV_authSceneCtrl(-8);
        FTBL.EV_authSceneCtrl(SHEN_NAME4('S', 'A', 'K', 'U'));
        authorFlag = 4;
        samChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
    } break;
    case 4:
        if (!(active = FTBL.EV_authSceneCtrl(-1))) {
            FTBL.EV_FreeAuthorPak(0, "0061");
            subState = active;
            authorFlag = active;
            do {
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 2, 0);
                FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 3, 0);
            } while (0);
            FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samSleepPosition);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samSleepRotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0x11c7, 0);
            samChase.state = SHEN_NAME4('B', 'A', 'T', 'L');
        }
        break;
    }
}
#else
void StartAuthors() {
    if (authorFlag == 0) {
        SetPlayerControlEnabled(0);
        Controllers(ryo, false);
        EV_NPC_NewLoadSw(0);
        EV_ResetFreeTalkFlags();
        EV_FreeAuthorPak(1, "0061");
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
        AuthName(SHEN_NAME(SAKU));
        authorFlag = 4;
        samChase.state = Sleep;
    } else if (authorFlag == 4 && !EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
        EV_FreeAuthorPak(0, "0061");
        subState = 0;
        authorFlag = 0;
        Controllers(sam, false);
        Place(sam, p9cc990, p9cc428);
        Play(sam, 0x11c7);
        samChase.state = Battle;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueChaseTasks(void) {
    FTBL.HLib_EnqueueTaskWithoutParameter(UpdateRen, 4, 11, SHEN_NAME4('t', 'r', 'e', 'n'));
    InitializeChaseContext(&renChase, SHEN_NAME4('R', 'E', 'N', '_'));
    renChase.normalSpeed = 1.18f;
    renChase.nearSpeed = 1.2f;
    FTBL.HLib_EnqueueTaskWithoutParameter(UpdateSam, 4, 11, SHEN_NAME4('t', 's', 'a', 'm'));
    InitializeChaseContext(&samChase, SHEN_NAME4('S', 'A', 'M', '_'));
    samChase.normalSpeed = 1;
    samChase.nearSpeed = 1.1f;
    FTBL.HLib_EnqueueTaskWithoutParameter(UpdateLly, 4, 11, SHEN_NAME4('t', 'l', 'l', 'y'));
    InitializeChaseContext(&llyChase, SHEN_NAME4('L', 'L', 'Y', '_'));
    llyChase.normalSpeed = .83f;
    llyChase.nearSpeed = 1;
    FTBL.HLib_EnqueueTaskWithoutParameter(UpdateClj, 4, 11, SHEN_NAME4('t', 'c', 'l', 'j'));
    InitializeChaseContext(&cljChase, SHEN_NAME4('C', 'L', 'J', '_'));
    cljChase.normalSpeed = 1.15f;
    cljChase.nearSpeed = 1.25f;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateRen(void *data) {
    if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('R', 'E', 'N', '_'))) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'E', 'N', '_'), 0xffffffffU, &renChase.position, 0);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('R', 'E', 'N', '_'), &renChase.rotation, 0);
    switch (renChase.state) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        ResetCharacter(SHEN_NAME4('R', 'E', 'N', '_'));
        renChase.pointCount = 17;
        renChase.cursor = 0;
        if (prelude) {
            renChase.state = SHEN_NAME4('S', 'T', 'R', 'T');
        } else
            renChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'):
        FaceTarget(SHEN_NAME4('R', 'E', 'N', '_'), &routeFacingTarget);
        BindRoute(SHEN_NAME4('R', 'E', 'N', '_'), &renRoute, &renOrigin, renOriginRotation.y);
        renChase.state = SHEN_NAME4('R', 'U', 'N', ' ');
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        UpdateRouteCapture(&renChase);
        FTBL.SetPlayerGameFlags(9, 1);
        break;
    case SHEN_NAME4('C', 'A', 'P', 'T'):
        QueueEventMessage("あばよ！", 0, 60);
        FTBL.SetNpcMotionTransition(0, SHEN_NAME4('R', 'E', 'N', '_'), 1);
        FTBL.SetPlayerControlEnabled(1);
        renChase.state = SHEN_NAME4('R', 'U', 'N', ' ');
        renChase.phase = 0;
        break;
    case SHEN_NAME4('G', 'O', 'A', 'L'):
        FTBL.SetPlayerGameFlags(9, 1);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'E', 'N', '_'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('R', 'E', 'N', '_'));
        renChase.state = SHEN_NAME4('F', 'I', 'N', ' ');
        break;
    case SHEN_NAME4('F', 'I', 'N', ' '): {
        int grace = renGrace;
        if (grace) {
            renGrace = grace - 1;
            FTBL.SetPlayerGameFlags(9, 1);
            break;
        }
    }
        FTBL.EV_SetPlayerFlag(12, 1425, 1);
    case SHEN_NAME4('I', 'D', 'L', 'E'):
        FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('R', 'E', 'N', '_'), 0, 0, 0);
        FTBL.npcLockUnlock(SHEN_NAME4('R', 'E', 'N', '_'));
        FTBL.npcFree(SHEN_NAME4('R', 'E', 'N', '_'));
        FTBL.HLib_DestroyCurrentTask();
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        if (!FTBL.npcGetFlagFor(SHEN_NAME4('R', 'E', 'N', '_')))
            FTBL.GetCharaUnknownStatus(0, SHEN_NAME4('R', 'E', 'N', '_'), -1);
        renChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        break;
    }
}
#else
void UpdateRen(void *) {
    auto &context = renChase;
    if (!DoesScenarioCharacterExist(ren) || EV_GetShenmueFlag(0x375) || EV_GetShenmueFlag(0x377)) {
        HLib::DestroyCurrentTask();
        return;
    }
    ReadTransform(context);
    switch (context.state) {
    case Init:
        ResetCharacter(ren);
        context.pointCount = 17;
        context.cursor = 0;
        context.state = prelude ? Start : Idle;
        break;
    case Start:
        AdmitRoute(context, renRoute.node, p9cc5b0, -1, true);
        break;
    case Run:
        UpdateRouteCapture(context);
        SetPlayerGameFlags(PlayerGameFlagMode::Bit30, reinterpret_cast<void *>(1));
        break;
    case Capture: {
        auto *owner = HLib::EnqueueTaskWithParameter(PrintMessage, 6, 11, sizeof(MessageWork), SHEN_NAME(EVNT));
        auto *work = static_cast<MessageWork *>(HLib::GetTaskParameter(owner));
        work->text = "あばよ！";
        work->frames = 60;
        if (auto *route = FindNpcRouteStateContext(ren))
            SetNpcRouteMotionState(*route, 1, false);
        SetPlayerControlEnabled(1);
        context.state = Run;
        context.phase = 0;
        break;
    }
    case Exit:
        if (!IsNpcRouteActive(ren))
            ReleaseNpcRouteControl(nullptr, ren, -1);
        context.state = Idle;
        break;
    case Goal:
        SetPlayerGameFlags(PlayerGameFlagMode::Bit30, reinterpret_cast<void *>(1));
        Hide(ren);
        context.state = Finish;
        break;
    case Finish:
        if (renGrace != 0) {
            --renGrace;
            SetPlayerGameFlags(PlayerGameFlagMode::Bit30, reinterpret_cast<void *>(1));
            break;
        }
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1425, 1);
        [[fallthrough]];
    case Idle:
        RetireNpc(ren);
        HLib::DestroyCurrentTask();
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateSam(void *data) {
    Vector3 position;
    if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('S', 'A', 'M', '_'))) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    FTBL.GetCharaPosition(SHEN_NAME4('S', 'A', 'M', '_'), 0xffffffffU, &samChase.position, 0);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('S', 'A', 'M', '_'), &samChase.rotation, 0);
    switch (samChase.state) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        ResetCharacter(SHEN_NAME4('S', 'A', 'M', '_'));
        samChase.pointCount = 6;
        samChase.cursor = 0;
        if (prelude) {
            samChase.state = SHEN_NAME4('S', 'T', 'R', 'T');
            samChase.phase = 0;
        } else if (FTBL.EV_GetShenmueFlag(0x81))
            samChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        else {
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('S', 'A', 'M', '_'), 0, 0, 0);
            FTBL.npcLockUnlock(SHEN_NAME4('S', 'A', 'M', '_'));
            FTBL.npcFree(SHEN_NAME4('S', 'A', 'M', '_'));
            FTBL.HLib_DestroyCurrentTask();
            samChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        }
        break;
    case SHEN_NAME4('I', 'D', 'L', 'E'):
        FTBL.EV_stepSetFlags(0x2be, 0);
        subState = 0;
        FTBL.HLib_DestroyCurrentTask();
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'):
        FaceTarget(SHEN_NAME4('S', 'A', 'M', '_'), &routeFacingTarget);
        BindRoute(SHEN_NAME4('S', 'A', 'M', '_'), &samRoute, &samOrigin, samOriginRotation.y);
        samChase.state = SHEN_NAME4('R', 'U', 'N', ' ');
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        UpdateRouteCapture(&samChase);
        break;
    case SHEN_NAME4('C', 'A', 'P', 'T'):
        if (!FTBL.filmCheckFadeTrackColour()) {
            FTBL.shenToggleAreaFlags(0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
            FTBL.LoadAreaFunc_Wrapper_0("4BTL.EV3", 0);
            FTBL.ExecuteCurrAreaMainFunc("4BTL.EV3", (void *)samChase.phase);
            samChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
            FTBL.EV_SetPlayerFlag(12, 1006, 0);
        }
        break;
    case SHEN_NAME4('G', 'O', 'A', 'L'):
        samChase.state = SHEN_NAME4('F', 'E', 'N', 'C');
        samChase.phase = 0;
        break;
    case SHEN_NAME4('F', 'E', 'N', 'C'):
        if (FTBL.ryoNotBusy() && GetProximityState(&samChase) == SHEN_NAME4('T', 'O', 'U', 'C') && samChase.phase > 2) {
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0, 0, 1, 0);
            FTBL.GetCharaPosition(SHEN_NAME4('S', 'A', 'M', '_'), 0xffffffffU, &position, 0);
            position.y = 98.32f;
            FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &position);
            samChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
            samChase.phase = 0;
            subState = 0;
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        } else
            SamExtra();
        break;
    case SHEN_NAME4('S', 'L', 'E', 'P'):
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 3, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samFinishPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samFinishRotation, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0x11c7, 0);
        samChase.state = SHEN_NAME4('F', 'I', 'N', ' ');
        break;
    case SHEN_NAME4('F', 'I', 'N', ' '):
        if (FTBL.ryoNotBusy() && GetProximityState(&samChase) == SHEN_NAME4('T', 'O', 'U', 'C')) {
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
            subState = 0;
            samChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
            samChase.phase = 1;
        }
        break;
    case SHEN_NAME4('B', 'A', 'T', 'L'):
        subState = 0;
        RetireInteractions();
        samChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
        samChase.phase = 1;
        FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        if (!FTBL.npcGetFlagFor(SHEN_NAME4('S', 'A', 'M', '_')))
            FTBL.GetCharaUnknownStatus(0, SHEN_NAME4('S', 'A', 'M', '_'), -1);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0, 0, 13, 0);
        samChase.state = SHEN_NAME4('E', 'X', 'T', '2');
        break;
    case SHEN_NAME4('E', 'X', 'T', '2'):
        FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('S', 'A', 'M', '_'), 0, 0, 0);
        FTBL.npcLockUnlock(SHEN_NAME4('S', 'A', 'M', '_'));
        FTBL.npcFree(SHEN_NAME4('S', 'A', 'M', '_'));
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
}
#else
void UpdateSam(void *) {
    auto &context = samChase;
    if (!DoesScenarioCharacterExist(sam) || EV_GetShenmueFlag(0x377)) {
        HLib::DestroyCurrentTask();
        return;
    }
    ReadTransform(context);
    switch (context.state) {
    case Init:
        ResetCharacter(sam);
        context.pointCount = 6;
        context.cursor = 0;
        if (prelude) {
            context.state = Start;
            context.phase = 0;
        } else if (EV_GetShenmueFlag(0x81))
            context.state = Sleep;
        else {
            RetireNpc(sam);
            HLib::DestroyCurrentTask();
            context.state = Idle;
        }
        break;
    case Start:
        AdmitRoute(context, samRoute.node, Vector3{233.3000030517578f, 101.56999969482422f, 457.6499938964844f}, 0x8000, true);
        break;
    case Run:
        UpdateRouteCapture(context);
        break;
    case Goal:
        context.state = Fence;
        context.phase = 0;
        break;
    case Sleep:
        Controllers(sam, false);
        Place(sam, p9cc990, p9cc428);
        Play(sam, 0x11c7);
        context.state = Finish;
        break;
    case Finish:
        if (ryoNotBusy() && DistanceSquared(context.position) < 4) {
            BeginCapture(context, false);
            context.phase = 1;
        }
        break;
    case Battle:
        subState = 0;
        RetireInteractions();
        context.phase = 1;
        context.state = Capture;
        Film(15, 0, 255);
        break;
    case Fence:
        if (ryoNotBusy() && DistanceSquared(context.position) < 4 && context.phase > 2) {
            BeginCapture(context, true);
            Vector3 position = context.position;
            position.y = 98.32f;
            EV_AT_SetPos(sam, EventTransformFlags::AllAxes, position);
            context.phase = 0;
        } else
            SamExtra();
        break;
    case Capture:
        StartBattle(context);
        break;
    case Exit:
        if (!IsNpcRouteActive(sam))
            ReleaseNpcRouteControl(nullptr, sam, -1);
        mtwkCopyTransition(MotionFor(sam), nullptr, 0, 13, 0);
        context.state = Exit2;
        break;
    case Exit2:
        RetireNpc(sam);
        HLib::DestroyCurrentTask();
        break;
    case Idle:
        EV_stepSetFlags(0, 0x2be);
        subState = 0;
        HLib::DestroyCurrentTask();
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateLly(void *data) {
    int nextPhase;
    ChaseContext *capture;
    ChaseContext *phaseRead;
    if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('L', 'L', 'Y', '_'))) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    FTBL.GetCharaPosition(SHEN_NAME4('L', 'L', 'Y', '_'), 0xffffffffU, &llyChase.position, 0);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('L', 'L', 'Y', '_'), &llyChase.rotation, 0);
    switch (llyChase.state) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        ResetCharacter(SHEN_NAME4('L', 'L', 'Y', '_'));
        llyChase.pointCount = 14;
        llyChase.cursor = 0;
        if (prelude) {
            llyChase.state = SHEN_NAME4('S', 'T', 'R', 'T');
            llyChase.phase = 2;
        } else if (FTBL.EV_GetShenmueFlag(0x82))
            llyChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        else {
            FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('L', 'L', 'Y', '_'), 0, 0, 0);
            FTBL.npcLockUnlock(SHEN_NAME4('L', 'L', 'Y', '_'));
            FTBL.npcFree(SHEN_NAME4('L', 'L', 'Y', '_'));
            FTBL.HLib_DestroyCurrentTask();
            llyChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        }
        break;
    case SHEN_NAME4('I', 'D', 'L', 'E'):
        subState = SHEN_NAME4('R', 'U', 'N', ' ');
        FTBL.HLib_DestroyCurrentTask();
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'):
        FaceTarget(SHEN_NAME4('L', 'L', 'Y', '_'), &routeFacingTarget);
        BindRoute(SHEN_NAME4('L', 'L', 'Y', '_'), &llyRoute, &llyOrigin, llyOriginRotation.y);
        llyChase.state = SHEN_NAME4('R', 'U', 'N', ' ');
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        UpdateRouteCapture(&llyChase);
        break;
    case SHEN_NAME4('C', 'A', 'P', 'T'):
        if (!FTBL.filmCheckFadeTrackColour()) {
            FTBL.shenToggleAreaFlags(0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
            FTBL.LoadAreaFunc_Wrapper_0("4BTL.EV3", 0);
            FTBL.ExecuteCurrAreaMainFunc("4BTL.EV3", (void *)llyChase.phase);
            llyChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
            FTBL.EV_SetPlayerFlag(12, 1006, 0);
        }
        break;
    case SHEN_NAME4('G', 'O', 'A', 'L'):
        if (FTBL.ryoNotBusy() && GetProximityState(&llyChase) == SHEN_NAME4('T', 'O', 'U', 'C')) {
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 0, 1, 0);
            subState = 0;
            llyChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
            if (llyChase.phase == 1) {
                if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 0) > 220.0f)
                    goto thirdPhase;
            }
            phaseRead = &llyChase;
            if (phaseRead->phase == 2) {
            thirdPhase:
                capture = &llyChase;
                nextPhase = 3;
            } else {
                nextPhase = 2;
                capture = &llyChase;
            }
            capture->phase = nextPhase;
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        } else
            LlyExtra();
        break;
    case SHEN_NAME4('S', 'L', 'E', 'P'):
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 3, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('L', 'L', 'Y', '_'), 0x38000000, &llySleepPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('L', 'L', 'Y', '_'), 0x38000000, &llySleepRotation, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 0x11c2, 0);
        FTBL.EV_SetPlayerFlag(12, 1006, 0);
        llyChase.state = SHEN_NAME4('F', 'I', 'N', ' ');
        break;
    case SHEN_NAME4('F', 'I', 'N', ' '):
        if (FTBL.ryoNotBusy() && GetProximityState(&llyChase) == SHEN_NAME4('T', 'O', 'U', 'C')) {
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
            subState = 0;
            llyChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
            llyChase.phase = 3;
        }
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        if (!FTBL.npcGetFlagFor(SHEN_NAME4('L', 'L', 'Y', '_')))
            FTBL.GetCharaUnknownStatus(0, SHEN_NAME4('L', 'L', 'Y', '_'), -1);
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 0, 0, 13, 0);
        llyChase.state = SHEN_NAME4('E', 'X', 'T', '2');
        break;
    case SHEN_NAME4('E', 'X', 'T', '2'):
        FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('L', 'L', 'Y', '_'), 0, 0, 0);
        FTBL.npcLockUnlock(SHEN_NAME4('L', 'L', 'Y', '_'));
        FTBL.npcFree(SHEN_NAME4('L', 'L', 'Y', '_'));
        FTBL.HLib_DestroyCurrentTask();
        break;
    }
}
#else
void UpdateLly(void *) {
    auto &context = llyChase;
    if (!DoesScenarioCharacterExist(lly) || EV_GetShenmueFlag(0x375)) {
        HLib::DestroyCurrentTask();
        return;
    }
    ReadTransform(context);
    switch (context.state) {
    case Init:
        ResetCharacter(lly);
        context.pointCount = 14;
        context.cursor = 0;
        if (prelude) {
            context.state = Start;
            context.phase = 2;
        } else if (EV_GetShenmueFlag(0x82))
            context.state = Sleep;
        else {
            RetireNpc(lly);
            HLib::DestroyCurrentTask();
            context.state = Idle;
        }
        break;
    case Start:
        AdmitRoute(context, llyRoute.node, p9cc790, 0x8000, false);
        break;
    case Run:
        UpdateRouteCapture(context);
        break;
    case Sleep:
        Controllers(lly, false);
        Place(lly, p9cc2d8, p9cc178);
        Play(lly, 0x11c2);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
        context.state = Finish;
        break;
    case Finish:
        if (ryoNotBusy() && DistanceSquared(context.position) < 4) {
            BeginCapture(context, false);
            context.phase = 3;
        }
        break;
    case Goal:
        if (ryoNotBusy() && DistanceSquared(context.position) < 4) {
            BeginCapture(context, true);
            if (context.phase == 1 && mtwkGetFrame(MotionFor(lly), MotionRegion::LowerBody) > 220)
                context.phase = 3;
            else
                context.phase = context.phase == 2 ? 3 : 2;
        } else
            LlyExtra();
        break;
    case Capture:
        StartBattle(context);
        break;
    case Exit:
        if (!IsNpcRouteActive(lly))
            ReleaseNpcRouteControl(nullptr, lly, -1);
        mtwkCopyTransition(MotionFor(lly), nullptr, 0, 13, 0);
        context.state = Exit2;
        break;
    case Exit2:
        RetireNpc(lly);
        HLib::DestroyCurrentTask();
        break;
    case Idle:
        subState = Run;
        HLib::DestroyCurrentTask();
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateClj(void *data) {
    Vector3 position;
    int afterSleep;
    if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('C', 'L', 'J', '_'))) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    FTBL.GetCharaPosition(SHEN_NAME4('C', 'L', 'J', '_'), 0xffffffffU, &cljChase.position, 0);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('C', 'L', 'J', '_'), &cljChase.rotation, 0);
    switch (cljChase.state) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        ResetCharacter(SHEN_NAME4('C', 'L', 'J', '_'));
        cljChase.pointCount = 7;
        cljChase.cursor = 1;
        escaped = 0;
        if (prelude) {
            cljChase.state = SHEN_NAME4('S', 'T', 'R', 'T');
        } else if (FTBL.EV_GetShenmueFlag(0x83))
            cljChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        else
            cljChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        break;
    case SHEN_NAME4('I', 'D', 'L', 'E'):
        subState = 0;
        FTBL.npcStartPlayEntityAtPos(SHEN_NAME4('C', 'L', 'J', '_'), 0, 0, 0);
        FTBL.npcLockUnlock(SHEN_NAME4('C', 'L', 'J', '_'));
        FTBL.npcFree(SHEN_NAME4('C', 'L', 'J', '_'));
        FTBL.HLib_DestroyCurrentTask();
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'):
        FaceTarget(SHEN_NAME4('C', 'L', 'J', '_'), (Vector3 *)&cljPoints[cljChase.cursor]);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 66, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0x11c9, 0);
        FTBL.mtwkSetLayerEndFrame(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 15.0f, 0);
        cljChase.state = SHEN_NAME4('R', 'U', 'N', ' ');
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        UpdatePace(&cljChase);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 66, 0, 0);
        SteerClj(&cljChase, (Vector3 *)&cljPoints[cljChase.cursor]);
        break;
    case SHEN_NAME4('C', 'A', 'P', 'T'):
        FTBL.EV_SetPlayerFlag(12, 1006, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 1);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(0);
        FTBL.CreateEventCharacter(3, 0, 0x594d5544);
        FTBL.EV_AT_SetPos(0x594d5544, 0x78000000, &dummyPosition);
        FTBL.EV_AT_SetAngY_0(0x594d5544, 0x38000000, &dummyRotation, 0);
        FTBL.HLib_SetCurrentTaskTo(UpdateCoolJAuthor);
        subState = 0;
        cljChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        afterSleep = escaped;
        switch (afterSleep) {
        case 0:
            cljChase.phase = afterSleep;
            break;
        default:
            cljChase.phase = 1;
            break;
        }
        break;
    case SHEN_NAME4('G', 'O', 'A', 'L'):
        if (FTBL.ryoNotBusy() && GetProximityState(&cljChase) == SHEN_NAME4('T', 'O', 'U', 'C')) {
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0, 0, 1, 0);
            subState = 0;
            cljChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
        } else
            CljExtra();
        break;
    case SHEN_NAME4('S', 'L', 'E', 'P'):
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 3, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljSleepPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljSleepRotation, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0x11cb, 0);
        cljChase.state = SHEN_NAME4('F', 'I', 'N', ' ');
        escaped = 1;
        break;
    case SHEN_NAME4('F', 'I', 'N', ' '):
        if (FTBL.ryoNotBusy()) {
            FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, &position, 0x40000000);
            if (FTBL.ComputeAngle(&cljCapturePosition, 5.0f, 0, 0x8000, &position)) {
                RetireInteractions();
                FTBL.SetPlayerControlEnabled(0);
                FTBL.shenToggleAreaFlags(2);
                subState = 0;
                cljChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
            }
        }
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        if (!FTBL.npcGetFlagFor(SHEN_NAME4('C', 'L', 'J', '_')))
            FTBL.GetCharaUnknownStatus(0, SHEN_NAME4('C', 'L', 'J', '_'), -1);
        cljChase.state = SHEN_NAME4('I', 'D', 'L', 'E');
        break;
    }
}
#else
void UpdateClj(void *) {
    auto &context = cljChase;
    if (!DoesScenarioCharacterExist(clj)) {
        HLib::DestroyCurrentTask();
        return;
    }
    ReadTransform(context);
    switch (context.state) {
    case Init:
        ResetCharacter(clj);
        context.pointCount = 7;
        context.cursor = 1;
        escaped = 0;
        context.state = prelude ? Start : EV_GetShenmueFlag(0x83) ? Sleep : Idle;
        break;
    case Start:
        FaceTarget(clj, cljPoints[context.cursor]);
        mtwkSetRegionFlag(MotionFor(clj), 66, 0, MotionRegion::LowerBody);
        Play(clj, 0x11c9);
        mtwkSetLayerEndFrame(MotionFor(clj), 15, MotionRegion::LowerBody);
        context.state = Run;
        break;
    case Run:
        UpdatePace(context);
        mtwkSetRegionFlag(MotionFor(clj), 66, 0, MotionRegion::LowerBody);
        SteerClj();
        break;
    case Goal:
        if (ryoNotBusy() && DistanceSquared(context.position) < 4) {
            RetireInteractions();
            SetPlayerControlEnabled(0);
            shenToggleAreaFlags(2);
            mtwkCopyTransition(MotionFor(clj), nullptr, 0, 1, 0);
            subState = 0;
            context.state = Capture;
        } else
            CljExtra();
        break;
    case Sleep:
        Controllers(clj, false);
        Place(clj, p9cc7a0, p9cc9b0);
        Play(clj, 0x11cb);
        context.state = Finish;
        escaped = 1;
        break;
    case Finish:
        if (ryoNotBusy()) {
            Vector3 position{};
            EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            if (ComputeAngle(p9cc698, 5, 0, 0x8000, position)) {
                RetireInteractions();
                SetPlayerControlEnabled(0);
                shenToggleAreaFlags(2);
                subState = 0;
                context.state = Capture;
            }
        }
        break;
    case Capture:
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
        mtwkSetRequestedRootMode(MotionFor(ryo), 1);
        Play(ryo, 0xf003);
        Film(30, 0, 255);
        spmFadeOut();
        CreateEventCharacter(CharacterCreationHighModel, nullptr, dummy);
        EV_AT_SetPos(dummy, EventTransformFlags::World | EventTransformFlags::AllAxes, p9cc580);
        EV_AT_SetAngY(dummy, EventTransformFlags::AllAxes, Vector3i{});
        HLib::SetCurrentTaskTo(UpdateCoolJAuthor);
        context.state = Idle;
        subState = 0;
        context.phase = escaped ? 1 : 0;
        break;
    case Exit:
        if (!IsNpcRouteActive(clj))
            ReleaseNpcRouteControl(nullptr, clj, -1);
        context.state = Idle;
        break;
    case Idle:
        subState = 0;
        RetireNpc(clj);
        HLib::DestroyCurrentTask();
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SetupCoolJAuthor(void) {
    FTBL.shenToggleAreaFlags(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0xf003, 0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.EV_LoadCutsceneFromCurrentScene("0062A000");
    FTBL.EV_LoadAudio("0062A000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.EV_FreeAuthorPak(1, "0062");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (unsigned int)"0062A", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(SHEN_NAME4('C', 'L', 'J', '_')));
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 3, 0);
    } while (0);
    FTBL.EV_SetCharacterAlphaEnabled(SHEN_NAME4('C', 'L', 'J', '_'), 0);
}
#else
void SetupCoolJAuthor() {
    shenToggleAreaFlags(0);
    Play(ryo, 0xf003);
    Play(clj, 0xf003);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    EV_LoadCutsceneFromCurrentScene("0062A000");
    EV_LoadAudio("0062A000", 0);
    EV_spmBeginSampleExecute();
    EV_FreeAuthorPak(1, "0062");
    LoadAuthor("0062A");
    SetLowQualityHands(ctrlGetScenarioChara(clj));
    Controllers(ryo, false);
    Controllers(clj, false);
    EV_SetCharacterAlphaEnabled(clj, false);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void EnableCoolJAuthor(void) {
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '0', '1', '4'));
    FTBL.EV_authSceneCtrl(SHEN_NAME4('C', 'O', 'L', 'J'));
    cljChase.phase = 4;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateCoolJAuthor(void *data) {
    switch (cljChase.phase) {
    case 0:
        if (!FTBL.filmCheckFadeTrackColour()) {
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            SetupCoolJAuthor();
            EnableCoolJAuthor();
        }
        break;
    case 1:
        if (!FTBL.filmCheckFadeTrackColour()) {
            SetupCoolJAuthor();
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
            FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "CHASE4", 0, 0);
            FTBL.EVS_LoopCamera(4, 0x594d5544, 0x594d5544);
            FTBL.EV_AT_SetPos(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljSleepPosition);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljSleepRotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0x11ca, 0);
            cljChase.phase = 2;
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
        }
        break;
    case 2:
        FTBL.EV_PlayDialogue("0062B016");
        FTBL.HLib_SetupTaskDelay(50);
        cljChase.phase = 3;
        break;
    case 3:
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('R', 'Y', 'O', '_'));
        EnableCoolJAuthor();
        break;
    case 4:
        if (!FTBL.EV_authSceneCtrl(-1)) {
            FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &ryoReturnPosition);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &ryoReturnRotation, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 0xf003, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0xf003, 0);
            FTBL.camCtrlSetState(0);
            FTBL.SetScenarioCharacterKillMode(0x594d5544, 1);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "0062A", 0, 0);
            FTBL.EV_FreeAuthorPak(0, "0062");
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '0', '1', '4'));
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('C', 'L', 'J', '_'));
            FTBL.EV_NPC_NewLoadSw_0(1);
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            cljChase.phase = 5;
        }
        break;
    case 5:
        FTBL.EV_stepSetFlags(0x83, 0);
        FTBL.EV_scenQueueLoad(g_actNumber, 0x32305241U | 0x1000000U, 0);
        break;
    }
}
#else
void UpdateCoolJAuthor(void *) {
    using enum CameraState;
    switch (cljChase.phase) {
    case 0:
        if (!filmCheckFadeTrackColour()) {
            Film(30, 255, 0);
            SetupCoolJAuthor();
            EV_EnableCharacterDisplay(a014);
            AuthName(SHEN_NAME(COLJ));
            cljChase.phase = 4;
        }
        break;
    case 1:
        if (!filmCheckFadeTrackColour()) {
            SetupCoolJAuthor();
            EV_DisableCharacterDisplay(ryo);
            Package(4, "CHASE4", 2);
            EVS_LoopCamera(4, dummy, dummy);
            Place(clj, p9cc7a0, p9cc9b0);
            Play(clj, 0x11ca);
            cljChase.phase = 2;
            Film(30, 255, 0);
            HLib::SetupTaskDelay(30);
        }
        break;
    case 2:
        EV_PlayDialogue("0062B016");
        HLib::SetupTaskDelay(50);
        cljChase.phase = 3;
        break;
    case 3:
        EV_EnableCharacterDisplay(ryo);
        EV_EnableCharacterDisplay(a014);
        AuthName(SHEN_NAME(COLJ));
        cljChase.phase = 4;
        break;
    case 4:
        if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded)) {
            Place(ryo, p9cc138, p9cc688);
            Play(ryo, 0xf003);
            Play(clj, 0xf003);
            camCtrlSetState(Init);
            SetCharaKill(dummy, 1);
            Package(6, "0062A");
            EV_FreeAuthorPak(0, "0062");
            EV_DisableCharacterDisplay(a014);
            EV_DisableCharacterDisplay(clj);
            EV_NPC_NewLoadSw(1);
            Film(30, 255, 0);
            cljChase.phase = 5;
        }
        break;
    case 5:
        EV_stepSetFlags(0, 0x83);
        EV_scenQueueLoad(g_actNumber, SHEN_NAME(AR02) | 0x1000000U, 0);
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BindRoute(shen_name character, void *route, Vector3 *origin, int yaw) {
    FTBL.InitializeNpcMovement(character, route, origin, yaw);
    FTBL.SetNpcMotionTransition(0, character, 1);
    if (character != SHEN_NAME4('L', 'L', 'Y', '_'))
        FTBL.SetNpcFlag(0, character, 0, 2);
    FTBL.SetNpcFlag(0, character, 0, 4);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateRouteCapture(ChaseContext *context) {
    if (UpdatePace(context) && context->character == SHEN_NAME4('L', 'L', 'Y', '_')) {
        int ready = 0;
        Vector3i rotation;
        int notBusy;
        do {
            notBusy = FTBL.ryoNotBusy();
        } while (0);
        if (!notBusy) {
            if (FTBL.GetShouldRenderIcons(1)) {
                FTBL.EV_refreshPadControlData(1, 1);
                ready = 1;
            } else if (FTBL.IsItemSelectable()) {
                FTBL.EV_SetMemoStateTo(1);
                ready = 1;
            } else if (FTBL.srchHasActiveLockonTarget()) {
                FTBL.srchReset();
                ready = 1;
            }
        } else
            ready = 1;
        FTBL.GetScenarioCharacterEulerAngles(context->character, &rotation, 0);
        if (ready) {
            FTBL.GetCharaUnknownStatus(0, context->character, rotation.y);
            RetireInteractions();
            FTBL.SetPlayerControlEnabled(0);
            FTBL.shenToggleAreaFlags(2);
            context->state = SHEN_NAME4('C', 'A', 'P', 'T');
            FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        }
    } else if (!FTBL.npcGetFlagFor(context->character)) {
        context->state = SHEN_NAME4('G', 'O', 'A', 'L');
        context->phase = 0;
    }
}
#else
void UpdateRouteCapture(ChaseContext &context) {
    if (UpdatePace(context) && context.character.name == lly.name) {
        bool ready = false;
        if (!ryoNotBusy()) {
            if (GetShouldRenderIcons(RenderIconSlot::ItemSelect)) {
                RefreshPadControlData(1, 1);
                ready = true;
            } else if (IsItemSelectable()) {
                RequestMemoClose();
                ready = true;
            } else if (srchHasActiveLockonTarget()) {
                srchReset();
                ready = true;
            }
        } else
            ready = true;
        if (CheckTextureData()) {
            RefreshPadControlData(7, 1);
            ready = true;
        }
        Vector3i rotation{};
        GetScenarioCharacterEulerAngles(context.character, &rotation, EventTransformFlags::World);
        if (ready) {
            ReleaseNpcRouteControl(nullptr, context.character, rotation.y);
            RetireInteractions();
            SetPlayerControlEnabled(0);
            shenToggleAreaFlags(2);
            context.state = Capture;
            Film(15, 0, 255);
        }
    } else if (!IsNpcRouteActive(context.character)) {
        context.state = Goal;
        context.phase = 0;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int UpdatePace(ChaseContext *context) {
    int state = GetProximityState(context);
    if (context->character != SHEN_NAME4('C', 'L', 'J', '_')) {
        switch (state) {
        case SHEN_NAME4('T', 'O', 'U', 'C'):
            FTBL.SetNpcMotionScale(0, context->character, 1.0f);
            return 1;
        case SHEN_NAME4('N', 'E', 'A', 'R'):
            FTBL.SetNpcMotionTransition(0, context->character, 1);
            FTBL.SetNpcMotionScale(0, context->character, context->nearSpeed);
            break;
        case SHEN_NAME4('F', 'A', 'R', '_'):
            FTBL.SetNpcMotionTransition(0, context->character, 0);
            FTBL.SetNpcMotionScale(0, context->character, context->normalSpeed);
            break;
        default:
            FTBL.SetNpcMotionTransition(0, context->character, 1);
            FTBL.SetNpcMotionScale(0, context->character, context->normalSpeed);
            break;
        }
    } else {
        switch (state) {
        case SHEN_NAME4('T', 'O', 'U', 'C'):
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(context->character), 1.0f, 0);
            return 1;
        case SHEN_NAME4('N', 'E', 'A', 'R'):
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(context->character), context->nearSpeed, 0);
            break;
        default:
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(context->character), context->normalSpeed, 0);
            break;
        }
    }
    return 0;
}
#else
bool UpdatePace(ChaseContext &context) {
    const float distance = DistanceSquared(context.position);
    const bool touching = distance < 4, near = distance<49, far = distance> 900;
    if (context.character.name == clj.name)
        mtwkSetSpeed(MotionFor(clj), touching ? 1 : near ? context.nearSpeed : context.normalSpeed, MotionRegion::LowerBody);
    else {
        if (!touching)
            if (auto *route = FindNpcRouteStateContext(context.character))
                SetNpcRouteMotionState(*route, near ? 1 : !far, false);
        SetNpcScriptRouteSpeed(nullptr, context.character, context.normalSpeed);
    }
    return touching;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
shen_name GetProximityState(ChaseContext *context) {
    float distance = DistanceSquared(&context->position, &playerPosition);
    if (distance < 4)
        return SHEN_NAME4('T', 'O', 'U', 'C');
    else if (distance < 49)
        return SHEN_NAME4('N', 'E', 'A', 'R');
    else if (distance > 900)
        return SHEN_NAME4('F', 'A', 'R', '_');
    else
        return SHEN_NAME4('N', 'O', 'R', 'M');
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
float DistanceSquared(Vector3 *first, Vector3 *second) {
    float x = first->x - second->x, z = first->z - second->z;
    return x * x + z * z;
}
#else
float DistanceSquared(const Vector3 &position) {
    const float x = position.x - playerPosition.x, z = position.z - playerPosition.z;
    return x * x + z * z;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int SteerClj(ChaseContext *context, Vector3 *target) {
    register ChaseContext *work __asm__("r9") = context;
    Vector3 *point;
    Vector3 direction;
    Vector3i rotation;
    int difference;
    int currentYaw;
    int yaw;
    int mask;
    float *z;
    point = target;
    if (DistanceSquared(point, &work->position) < 9.0f) {
        if (work->cursor == work->pointCount - 1) {
            work->state = SHEN_NAME4('G', 'O', 'A', 'L');
            return 1;
        }
        ++work->cursor;
    }
    direction.x = point->x - work->position.x;
    z = &direction.z;
    *z = point->z - work->position.z;
    __asm__("" : : "r"(point), "r"(z));
    rotation.x = 0;
    yaw = FTBL.InverseFixedAtan2(direction.x, *z);
    mask = 0xffff;
    yaw &= mask;
    rotation.y = yaw;
    rotation.z = 0;
    currentYaw = work->rotation.y;
    SHENMUE_EVENT_OPAQUE(currentYaw);
    difference = currentYaw;
    difference &= mask;
    difference -= yaw;
    difference &= mask;
    if ((unsigned int)(difference - 910) < 0xf8e4) {
        register int changed __asm__("r1");
        if (difference > 32768)
            changed = work->rotation.y + 546;
        else
            changed = work->rotation.y + 64990;
        rotation.y = changed;
    }
    FTBL.EV_AT_SetAngY_0(work->character, 0x38000000, &rotation, 0);
    return 0;
}
#else
void SteerClj() {
    auto &context = cljChase;
    const Vector3 &target = cljPoints[context.cursor];
    const float x = target.x - context.position.x, z = target.z - context.position.z;
    if (x * x + z * z < 9) {
        if (context.cursor == context.pointCount - 1) {
            context.state = Goal;
            return;
        }
        ++context.cursor;
    }
    const auto desired = FixedAtan2(-x, -z);
    const auto difference = static_cast<std::uint16_t>(context.rotation.y - desired);
    Vector3i rotation{0, desired, 0};
    if (static_cast<std::uint32_t>(difference - 910) <= 0xf8e3)
        rotation.y = context.rotation.y + (difference > 0x8000 ? 546 : 64990);
    EV_AT_SetAngY(clj, EventTransformFlags::AllAxes, rotation);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void FaceTarget(shen_name character, Vector3 *target) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(character, 0xffffffffU, &position, 0);
    position.x = target->x - position.x;
    position.z = target->z - position.z;
    rotation.x = 0;
    rotation.y = FTBL.InverseFixedAtan2(position.x, position.z) & 0xffff;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
}
#else
void FaceTarget(shen_name name, const Vector3 &target) {
    Vector3 position{};
    EV_GetCharaPosition(name, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    EV_AT_SetAngY(name, EventTransformFlags::AllAxes, Vector3i{0, FixedAtan2(position.x - target.x, position.z - target.z), 0});
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void ResetCharacter(shen_name character) {
    FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(character), 1);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(character), 0, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 66, 0, 0);
    FTBL.EV_SetCharacterAlphaEnabled(character, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 0);
}
#else
void ResetCharacter(shen_name name) {
    auto *work = MotionFor(name);
    mtwkSetEnabled(work, 1);
    mtwkSetExtraFlag(work, 0, 0);
    mtwkSetRegionFlag(work, 66, 0, MotionRegion::LowerBody);
    EV_SetCharacterAlphaEnabled(name, false);
    mtwkSetRequestedRootMode(work, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void SamExtra(void) {
    Vector3 position;
    switch (samChase.phase) {
    case 0:
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('S', 'A', 'M', '_'), 2, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samFencePosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samFenceRotation, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0x11c6, 0);
        FTBL.mtwkSetLayerLoopStartTime(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 30.0f, 0);
        FTBL.mtwkSetLayerEndFrame(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 377.0f, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1.0f, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0);
        samChase.phase = 2;
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 65, 1, 0)) {
            FTBL.EV_AT_SetPos(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samLandingPosition);
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('S', 'A', 'M', '_'), 0x38000000, &samLandingRotation, 0);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1.5f, 0);
            FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), &samTransitionPosition, samTransitionRotation.y, 0, 0);
            FTBL.SetMotionTimeRelated(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1, 5, 0x11c5);
            samChase.phase = 3;
        } else if (FTBL.GetMotionFrame(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0) > 240.0f) {
            position.x = 233.3f;
            position.y = 98.33f;
            position.z = 465.0f;
            if (FTBL.ComputeAngle(&position, 3.0f, 0, 0x8000, &playerPosition)) {
                RetireInteractions();
                FTBL.SetPlayerControlEnabled(0);
                FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
                samChase.state = SHEN_NAME4('C', 'A', 'P', 'T');
                samChase.phase = 0;
            }
        }
        break;
    case 3:
        if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 58, 1)) {
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 0x11c5, 0);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 1.0f, 0);
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 69, 0, 0);
            samChase.phase = 4;
        }
        break;
    case 4:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('S', 'A', 'M', '_')), 65, 1, 0)) {
            samChase.phase = 0;
            samChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        }
        break;
    }
}
#else
void SamExtra() {
    auto *work = MotionFor(sam);
    switch (samChase.phase) {
    case 0:
        EV_SetCharaControllerFlags(sam, 2, NpcCharacterControllerState::Disabled);
        Place(sam, p9cc590, p9cc260);
        Play(sam, 0x11c6);
        mtwkSetLayerLoopStartTime(work, 30, MotionRegion::LowerBody);
        mtwkSetLayerEndFrame(work, 377, MotionRegion::LowerBody);
        mtwkSetSpeed(work, 1, MotionRegion::LowerBody);
        mtwkSetRequestedRootMode(work, 0);
        samChase.phase = 2;
        break;
    case 2:
        if (mtwkSetRegionFlag(work, 65, 1, MotionRegion::LowerBody)) {
            Place(sam, p9cc5a0, p9cc9c0);
            mtwkSetRequestedRootMode(work, 1);
            mtwkSetSpeed(work, 1.5f, MotionRegion::LowerBody);
            mtwkCopyTransition(work, &p9cc270, 49152, 0, 0);
            mtwkSetTimeRelated(work, 1, 5, 4549);
            samChase.phase = 3;
        } else if (mtwkGetFrame(work, MotionRegion::LowerBody) > 240 && ComputeAngle(Vector3{233.3f, 98.33f, 465}, 3, 0, 0x8000, playerPosition)) {
            RetireInteractions();
            SetPlayerControlEnabled(0);
            Film(15, 0, 255);
            samChase.state = Capture;
            samChase.phase = 0;
        }
        break;
    case 3:
        if (!mtwkSetExtraFlag(work, 58, 1)) {
            Play(sam, 0x11c5);
            mtwkSetRequestedRootMode(work, 1);
            mtwkSetSpeed(work, 1, MotionRegion::LowerBody);
            mtwkSetRegionFlag(work, 69, 0, MotionRegion::LowerBody);
            samChase.phase = 4;
        }
        break;
    case 4:
        if (mtwkSetRegionFlag(work, 65, 1, MotionRegion::LowerBody)) {
            samChase.phase = 0;
            samChase.state = Sleep;
        }
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void LlyExtra(void) {
    switch (llyChase.phase) {
    case 0:
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), &llyTransitionPosition, llyTransitionRotation.y, 0, 0);
        FTBL.SetMotionTimeRelated(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 1, 5, 0x11c1);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 1);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 1.5f, 0);
        do {
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 2, 0);
            FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('L', 'L', 'Y', '_'), 3, 0);
        } while (0);
        llyChase.phase = 1;
        break;
    case 1:
        if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 58, 1)) {
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 1);
            FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 1.0f, 0);
            llyChase.phase = 2;
        }
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('L', 'L', 'Y', '_')), 65, 1, 0)) {
            llyChase.phase = 0;
            llyChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        }
        break;
    }
}
#else
void LlyExtra() {
    auto *work = MotionFor(lly);
    switch (llyChase.phase) {
    case 0:
        mtwkCopyTransition(work, &p9cc928, 17294, 0, 0);
        mtwkSetTimeRelated(work, 1, 5, 4545);
        mtwkSetRequestedRootMode(work, 1);
        mtwkSetSpeed(work, 1.5f, MotionRegion::LowerBody);
        Controllers(lly, false);
        llyChase.phase = 1;
        break;
    case 1:
        if (!mtwkSetExtraFlag(work, 58, 1)) {
            mtwkSetRequestedRootMode(work, 1);
            mtwkSetSpeed(work, 1, MotionRegion::LowerBody);
            llyChase.phase = 2;
        }
        break;
    case 2:
        if (mtwkSetRegionFlag(work, 65, 1, MotionRegion::LowerBody)) {
            llyChase.phase = 0;
            llyChase.state = Sleep;
        }
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void CljExtra(void) {
    switch (cljChase.phase) {
    case 0:
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'L', 'J', '_'), 3, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljExtraPosition);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('C', 'L', 'J', '_'), 0x38000000, &cljExtraRotation, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 0x11cc, 0);
        cljChase.phase = 2;
        break;
    case 1:
        if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 58, 1)) {
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 1);
            cljChase.phase = 2;
        }
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('C', 'L', 'J', '_')), 65, 1, 0)) {
            cljChase.phase = 0;
            cljChase.state = SHEN_NAME4('S', 'L', 'E', 'P');
        }
        break;
    }
}
#else
void CljExtra() {
    auto *work = MotionFor(clj);
    switch (cljChase.phase) {
    case 0:
        Controllers(clj, false);
        Place(clj, p9cc280, p9cc9a0);
        Play(clj, 0x11cc);
        cljChase.phase = 2;
        break;
    case 1:
        if (!mtwkSetExtraFlag(work, 58, 1)) {
            mtwkSetRequestedRootMode(work, 1);
            cljChase.phase = 2;
        }
        break;
    case 2:
        if (mtwkSetRegionFlag(work, 65, 1, MotionRegion::LowerBody)) {
            cljChase.phase = 0;
            cljChase.state = Sleep;
        }
        break;
    default:
        break;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void Initialize4Nin(void) {
    mainState = SHEN_NAME4('I', 'N', 'I', 'T');
    reservedFlags0 = 0;
    reservedFlags1 = 0;
    subState = 0;
    authorFlag = 0;
    renGrace = 90;
}
#else
void Initialize4Nin() {
    mainState = subState = 0;
    authorFlag = renGrace = prelude = escaped = 0;
    renChase = {};
    samChase = {};
    llyChase = {};
    cljChase = {};
    playerPosition = {};
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeChaseContext(ChaseContext *context, shen_name character) {
    context->character = character;
    context->state = SHEN_NAME4('I', 'N', 'I', 'T');
    context->phase = 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void RetireInteractions(void) {
    if (FTBL.GetShouldRenderIcons(1))
        FTBL.EV_refreshPadControlData(1, 1);
    if (FTBL.IsItemSelectable())
        FTBL.EV_SetMemoStateTo(1);
    if (FTBL.srchHasActiveLockonTarget())
        FTBL.srchReset();
}
#else
void RetireInteractions() {
    if (GetShouldRenderIcons(RenderIconSlot::ItemSelect))
        RefreshPadControlData(1, 1);
    if (IsItemSelectable())
        RequestMemoClose();
    if (srchHasActiveLockonTarget())
        srchReset();
    if (CheckTextureData() == 1)
        RefreshPadControlData(7, 1);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const ScriptAreaDefinition area4NinScriptDefinition{.areaId = SHEN_NAME(4NIN), .field04 = 0, .init = Initialize4Nin, .main = Start4Nin};
} // namespace shenmue::s2::areas
#endif
