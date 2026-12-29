#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#include "s2/areas/area_entities.hpp"
#define FIND_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define FIND_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#if SHENMUE_TARGET_S2_DC_EU
enum { FIND_ACCEPT = 25, FIND_DECLINE = 26 };
#else
enum { FIND_ACCEPT = 157, FIND_DECLINE = 153 };
#endif
struct FindState {
    int placement, camera, farSign, accepted;
};
static struct FindState findState;
#define findPlacement findState.placement
#define findCamera findState.camera
#define findFarSign findState.farSign
#define findAccepted findState.accepted
static AreaEntityPlacement findPlacements[22] = {
#include "s2/areas/area_entity_placements.inc"
};
void FINDBeginSignSearchCallback(void *data);
void FINDDescribeSignCallback(void *data);
void FINDOfferSignCallback(void *data);
void FINDWaitChoiceCallback(void *data);
void FINDFinishChoiceCallback(void *data);
void FINDEnterChawanCallback(void *data);
#else
#include "s2/areas/area_find.hpp"
#include "s2/scene_data.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/map_assets.hpp"
#include "s2/math.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"

#include <algorithm>
#include <array>
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
std::array<AreaEntityPlacement, 22> findPlacements;
std::int32_t findPlacement;
std::int32_t findCamera;
std::int32_t findFarSign;
std::uint64_t findAccepted;
} // namespace

// @verified - p
void AreaFINDInit() {
    findPlacement = 0;
    findCamera = 0;
    findFarSign = 0;
    findAccepted = 0;
    std::copy_n(AREA_ENTITY_PLACEMENTS, findPlacements.size(), findPlacements.begin());
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaMain(int placement) {
    int yaw;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(FIND_PLAYER), 0xf003, 0);
    FTBL.EV_FreeAuthorPak(1, "0038");
    FTBL.HLib_EnqueueTaskWithoutParameter(FINDBeginSignSearchCallback, 4, 11, SHEN_NAME4('f', 'i', 'n', 'd'));
    FTBL.CreateEventCharacter(3, 0, FIND_BASE);
    yaw = findPlacements[placement].yaw;
    findPlacements[placement].position.x += FTBL.CalculateFixedSine(yaw) * 0.4f;
    findPlacements[placement].position.z += FTBL.CalculateFixedCosine(yaw) * 0.4f;
    FTBL.EV_AT_SetPos(FIND_BASE, 0x38000000, &findPlacements[placement].position);
    findPlacement = placement;
    findFarSign = 1;
    findAccepted = 1;
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDBeginSignSearchCallback(void *data)
#else
void FINDBeginSignSearchCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    Vector3i rotation;
    float x, z;
    const Vector3 *target;
#else
    scenCvsCtrlFree(nullptr);
#endif
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "FINDCHAW", 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.GetCharaPosition(FIND_PLAYER, -1, &position, 0x40000000);
    target = &findPlacements[findPlacement].position;
    x = target->x - position.x;
    z = target->z - position.z;
    FTBL.DebugLogToFileRemoved("%f : %f\n", 4.840000152587891f, x * x + z * z);
    if (x * x + z * z < 4.840000152587891f) {
        findFarSign = 0;
        findCamera = 2000;
    } else {
#else
    Vector3 playerPosition;
    EV_GetCharaPosition(FIND_PLAYER, CHARACTER_TRANSLATION_ROOT, &playerPosition, EventTransformFlags::World);
    const float x = findPlacements[findPlacement].position.x - playerPosition.x;
    const float z = findPlacements[findPlacement].position.z - playerPosition.z;
    if (x * x + z * z >= 4.8400002f) {
#endif
        findFarSign = 1;
        findCamera = 1000;
#if !defined(SHENMUE_EVENT_OVERLAY)
    }
    else {
        findCamera = 2000;
        findFarSign = 0;
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    rotation.x = 0;
    rotation.y = FTBL.InverseFixedAtan2(x, z) & 65535;
    rotation.z = 0;
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(FIND_PLAYER), 71, 0, 0);
    FTBL.EV_AT_SetAngY_0(FIND_PLAYER, 0x38000000, &rotation, 0);
    FTBL.EVS_LoopCamera(findCamera, FIND_PLAYER, FIND_BASE);
#else
    const Vector3i rotation{0, static_cast<std::uint16_t>(InverseFixedAtan2(x, z)), 0};
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(FIND_PLAYER)), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetAngY(FIND_PLAYER, EventTransformFlags::AllAxes, rotation, nullptr);
    EVS_LoopCamera(findCamera, FIND_PLAYER, FIND_BASE);
#endif
    FTBL.EV_PlayDialogue("0038A027");
    FTBL.HLib_SetCurrentTaskTo(FINDDescribeSignCallback);
    FTBL.HLib_SetupTaskDelay(30);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDDescribeSignCallback(void *data)
#else
void FINDDescribeSignCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (findFarSign)
        FTBL.EV_PlayDialogue("0038A028");
    else
        FTBL.EV_PlayDialogue("0038A030");
    FTBL.EVS_LoopCamera(findCamera + 1, FIND_PLAYER, FIND_BASE);
#else
    FTBL.EV_PlayDialogue(findFarSign ? "0038A028" : "0038A030");
    EVS_LoopCamera(findCamera + 1, FIND_PLAYER, FIND_BASE);
#endif
    FTBL.HLib_SetCurrentTaskTo(FINDOfferSignCallback);
    FTBL.HLib_SetupTaskDelay(60);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDOfferSignCallback(void *data)
#else
void FINDOfferSignCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.camCtrlCheckIsEventCam() && !FTBL.cvsHasValidConverseData(0)) {
        short choices[4] = {-1, FIND_ACCEPT, FIND_DECLINE, -1};
        FTBL.SetupControlSpeakAndUI(choices, 600, 65535, 2);
#else
    if (!camCtrlCheckIsEventCam() && !FTBL.cvsHasValidConverseData(nullptr)) {
        std::int16_t choices[4]{-1, 25, 26, -1};
        SetupControlSpeakAndUI(choices, 600, -1, 2);
#endif
        FTBL.HLib_SetCurrentTaskTo(FINDWaitChoiceCallback);
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDWaitChoiceCallback(void *data)
#else
void FINDWaitChoiceCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.GetShouldRenderIcons(2)) {
        if (FTBL.shenGetCtrlSpeakIconFlag() == FIND_ACCEPT) {
            FTBL.EV_PlayDialogue("0038A032");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            FTBL.EV_EventSetUpHelpIcon_0(67, 0);
#endif
            findAccepted = 1;
        } else {
            FTBL.EV_PlayDialogue("0038A033");
            findAccepted = 0;
        }
        FTBL.HLib_SetCurrentTaskTo(FINDFinishChoiceCallback);
#else
    if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
        return;
    if (shenGetCtrlSpeakIconFlag() == 25) {
        FTBL.EV_PlayDialogue("0038A032");
        FTBL.EV_EventSetUpHelpIcon_0(0x43, 0);
        findAccepted = (findAccepted & 0xffffffff00000000ULL) | 1;
    } else {
        FTBL.EV_PlayDialogue("0038A033");
        findAccepted &= 0xffffffff00000000ULL;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_SetCurrentTaskTo(FINDFinishChoiceCallback);
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDFinishChoiceCallback(void *data)
#else
void FINDFinishChoiceCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.cvsHasValidConverseData(0)) {
        FTBL.SetScenarioCharacterKillMode(FIND_BASE, 1);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "FINDCHAW", 0, 0);
        FTBL.EV_FreeAuthorPak(0, "0038");
        if (findAccepted) {
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.spmFadeOut(0);
            FTBL.HLib_SetCurrentTaskTo(FINDEnterChawanCallback);
        } else {
            FTBL.EV_NPC_NewLoadSw_0(1);
            FTBL.EV_EnableCharacterDisplay(FIND_PLAYER);
            FTBL.SetPlayerControlEnabled(1);
            FTBL.camCtrlSetState(0);
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.HLib_DestroyCurrentTask();
        }
#else
    using enum CameraState;
    if (FTBL.cvsHasValidConverseData(nullptr))
        return;
    SetCharaKill(FIND_BASE, 1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "FINDCHAW", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0038");
    if (findAccepted) {
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        FTBL.HLib_SetCurrentTaskTo(FINDEnterChawanCallback);
    } else {
        FTBL.EV_NPC_NewLoadSw_0(1);
        FTBL.EV_EnableCharacterDisplay(FIND_PLAYER);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.camCtrlSetState(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.HLib_DestroyCurrentTask();
#endif
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void FINDEnterChawanCallback(void *data)
#else
void FINDEnterChawanCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (!FTBL.filmCheckFadeTrackColour()) {
        FTBL.EV_EnableCharacterDisplay(FIND_PLAYER);
        FTBL.HLib_DestroyCurrentTask();
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (int)"CHAWAN", 0);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.ExecuteCurrAreaMainFunc("CHAW.EV3", (void *)(findPlacement + 22));
    }
#else
    if (FTBL.filmCheckFadeTrackColour())
        return;
    FTBL.EV_EnableCharacterDisplay(FIND_PLAYER);
    FTBL.HLib_DestroyCurrentTask();
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(Filepath_Gen(FilepathGenMode::PackDirectory)),
                reinterpret_cast<std::uintptr_t>("CHAWAN"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    ExecuteCurrAreaMainFunc(FIND_CHAWAN_SLOT, static_cast<std::uintptr_t>(findPlacement + 22));
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void AreaFINDMain(std::uintptr_t argument) {
    const std::int32_t placementIndex = static_cast<std::int32_t>(argument);
    FTBL.SetPlayerControlEnabled(0);
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(FIND_PLAYER)), 0xf003, MotionRegion::LowerBody);
    FTBL.EV_FreeAuthorPak(1, "0038");
    HLib::EnqueueTaskWithoutParameter(FINDBeginSignSearchCallback, 4, 0x0b, static_cast<std::int32_t>(FIND_TASK.name));
    CreateEventCharacter(CharacterCreationHighModel, nullptr, FIND_BASE);
    AreaEntityPlacement &placement = findPlacements[placementIndex];
    const std::uint16_t yaw = static_cast<std::uint16_t>(placement.yaw);
    placement.position.x += sin_fixed16(static_cast<std::int16_t>(yaw)) * 0.40000001f;
    placement.position.z += sin_fixed16(static_cast<std::int16_t>(fixed16_cosine_angle(yaw))) * 0.40000001f;
    EV_AT_SetPos(FIND_BASE, EventTransformFlags::AllAxes, placement.position);
    findPlacement = placementIndex;
    findFarSign = 1;
    findAccepted = (findAccepted & 0xffffffff00000000ULL) | 1;
}

const ScriptAreaDefinition areaFINDScriptDefinition{.areaId = AREA_FIND, .field04 = 0, .init = AreaFINDInit, .main = AreaFINDMain};

} // namespace shenmue::s2::areas

#endif
