#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#define WSYE_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define WSYE_DOOR SHEN_NAME4('R', '1', '2', '1')
#define WSYE_PROP_FIRST SHEN_NAME4('M', '8', '0', '1')
#define WSYE_PROP_SECOND SHEN_NAME4('M', '9', '0', '2')
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int wsyeSelection = 2;
#endif
void WsyeInitializeAuthorCallback(void *data);
void WsyeStartFirstAuthorCallback(void);
void WsyeStartSecondAuthorCallback(void);
void WsyeCompleteAuthorCallback(void);
#else
#include "s2/areas/area_wsye.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sl_event.hpp"
#include "s2/snapshot.hpp"
#include "s2/ui.hpp"
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2 {
std::int32_t wsyeSelection{2};
// @verified - p
void WsyeInit() {
    wsyeSelection = 2;
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) WsyeMain(unsigned int argument)
#else
void WsyeMain(std::uintptr_t argument)
#endif
{
    FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!*(int *)argument)
        FTBL.HLib_EnqueueTaskWithoutParameter(WsyeInitializeAuthorCallback, 4, 13, SHEN_NAME4('i', 'n', 'n', '2'));
    else {
        FTBL.DebugLogToFileRemoved("ERROR  :  015E\n");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_auth_hourai.c", 86);
#else
        FTBL.EventAssertNullsub("./src/et_auth_hourai.c", 87);
#endif
    }
#else
    if (!*reinterpret_cast<const std::uint32_t *>(argument))
        (void)HLib::EnqueueTaskWithoutParameter(WsyeInitializeAuthorCallback, 4, 0x0d, static_cast<std::int32_t>(WSYE_TASK.name));
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void PlaceWsyeCharacter(shen_name character, const Vector3 *position, int yaw) {
    Vector3i rotation;
    rotation.x = 0;
    rotation.y = yaw;
    rotation.z = 0;
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(character), 71, 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(character), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(character), 0, 0);
    FTBL.EV_AT_SetPos(character, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(character, 0x38000000, &rotation, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PlaceWsyeCharacterPoint(shen_name character, float x, float y, float z, int yaw) {
    Vector3 position = {x, y, z};
    PlaceWsyeCharacter(character, &position, yaw);
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void WsyeInitializeAuthorCallback(void *data)
#else
void WsyeInitializeAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadCutsceneFromCurrentScene("0015A020");
#endif
    FTBL.EV_FreeAuthorPak(1, "0015");
#if defined(SHENMUE_EVENT_OVERLAY)
    QueueSleepPackageActors(0, 0, WsyeStartFirstAuthorCallback);
#else
    slEventData.nextCallback = WsyeStartFirstAuthorCallback;
    slEventData.pendingMask = 0;
    slEventData.packageName[0] = 0;
    slEventData.characters[0] = shen_name{};
    HLib::SetCurrentTaskTo(SlPackageWaitCallback);
#endif
    FTBL.SetDoorSubjectEnabled(WSYE_DOOR, 0);
    FTBL.SetDisplayFlagForProp(WSYE_PROP_FIRST, 0);
    FTBL.SetDisplayFlagForProp(WSYE_PROP_SECOND, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(1, &wsyeSelection);
#endif
#else
    (void)ExecuteCurrAreaMainFunc_Wrapper(1, reinterpret_cast<std::uintptr_t>(&wsyeSelection));
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void WsyeStartFirstAuthorCallback(void)
#else
void WsyeStartFirstAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('A', 'U', 'T', '0')};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueRandomSleepAuthor(authors, 1, WsyeStartSecondAuthorCallback, 1);
#else
    QueueRandomSleepAuthor(authors, 1, WsyeStartSecondAuthorCallback, 129);
#endif
#else
    constexpr shen_name authors[]{WSYE_AUTHOR_FIRST};
    slEventData.nextCallback = WsyeStartSecondAuthorCallback;
    slEventData.authorFlags = 129;
    slCurrentAuthor = authors[shenGetRandomInt32(1)];
    if (slEventData.authorFlags & 1U)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (!(slEventData.authorFlags & 0x40U)) {
        slEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        (void)EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    if (slEventData.authorFlags & 0x20U)
        (void)EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    else
        (void)EV_authSceneCtrl((slEventData.authorFlags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor : static_cast<AuthSceneCtrl>(-16));
    (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(slCurrentAuthor.name));
    HLib::SetCurrentTaskTo(SlAuthorWaitCallback);
    if (slCurrentAuthor.name == SL_SNAPSHOT_AUTHOR.name)
        snapAssignFrmCntFlags(136, 120);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void WsyeStartSecondAuthorCallback(void)
#else
void WsyeStartSecondAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    shen_name authors[] = {SHEN_NAME4('A', 'U', 'T', '1')};
    FTBL.EV_stepSetFlags(614, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueRandomSleepAuthor(authors, 1, WsyeCompleteAuthorCallback, 2);
#else
    QueueRandomSleepAuthor(authors, 1, WsyeCompleteAuthorCallback, 130);
#endif
#else
    constexpr shen_name authors[]{WSYE_AUTHOR_SECOND};
    EV_stepSetFlags(0, 0x266);
    slEventData.authorFlags = 130;
    slEventData.nextCallback = WsyeCompleteAuthorCallback;
    slCurrentAuthor = authors[shenGetRandomInt32(1)];
    if (slEventData.authorFlags & 1U)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if (!(slEventData.authorFlags & 0x40U)) {
        slEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        (void)EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    if (slEventData.authorFlags & 0x20U)
        (void)EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    else
        (void)EV_authSceneCtrl((slEventData.authorFlags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor : static_cast<AuthSceneCtrl>(-16));
    (void)EV_authSceneCtrl(static_cast<AuthSceneCtrl>(slCurrentAuthor.name));
    HLib::SetCurrentTaskTo(SlAuthorWaitCallback);
    if (slCurrentAuthor.name == SL_SNAPSHOT_AUTHOR.name)
        snapAssignFrmCntFlags(136, 120);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void PlaceWsyePlayer(const Vector3 &position) {
    constexpr Vector3i rotation{0, 1226, 0};
    (void)mtwkSetRegionFlag(scenFindMotionwork(WSYE_PLAYER), 71, 0, MotionRegion::LowerBody);
    (void)mtwkSetRequestedRootMode(scenFindMotionwork(WSYE_PLAYER), 0);
    (void)mtwkSetFrameTime(scenFindMotionwork(WSYE_PLAYER), 0, MotionRegion::LowerBody);
    EV_AT_SetPos(WSYE_PLAYER, EventTransformFlags::AllAxes, position);
    (void)EV_AT_SetAngY(WSYE_PLAYER, EventTransformFlags::AllAxes, rotation, nullptr);
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void WsyeCompleteAuthorCallback(void)
#else
void WsyeCompleteAuthorCallback(void *)
#endif
{
#if !defined(SHENMUE_EVENT_OVERLAY)
    using enum CameraState;
    constexpr Vector3 position{61.16F, 101.35F, 121.58F};
#endif
    FTBL.SetDoorSubjectEnabled(WSYE_DOOR, 1);
    FTBL.SetDisplayFlagForProp(WSYE_PROP_SECOND, 1);
    FTBL.SetDisplayFlagForProp(WSYE_PROP_FIRST, 1);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    PlaceWsyeCharacterPoint(WSYE_PLAYER, 61.16f, 101.35f, 121.58f, 1226);
#else
    PlaceWsyePlayer(position);
#endif
    FTBL.EV_SetCharaControllerFlags(WSYE_PLAYER, 2, 1);
    FTBL.EV_SetCharaControllerFlags(WSYE_PLAYER, 3, 1);
#if defined(SHENMUE_EVENT_OVERLAY)
    SHENMUE_EVENT_BOUNDARY();
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.SetPlayerControlEnabled(1);
    FTBL.HLib_DestroyCurrentTask();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.DebugLogToFileRemoved("__ 方来旅社最初のオーサ終了 __\n");
#endif
    FTBL.EV_FreeAuthorPak(0, "0015");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "WSYE", 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadCutsceneFromCurrentScene("WSY0");
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
}
#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition wsyeScriptDefinition{.areaId = AREA_WSYE, .field04 = 0, .init = WsyeInit, .main = WsyeMain};
} // namespace shenmue::s2

#endif
