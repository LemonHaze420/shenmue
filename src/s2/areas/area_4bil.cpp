#include "s2/areas/area_4bil.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/pause.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"

namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)}, ren{SHEN_NAME(REN_)}, base{SHEN_NAME(BASE)};
constexpr shen_name characters[]{ren, shen_name{0xffffffffU}};
constexpr Vector3 renRouteOrigin{320.5f, 100.0f, 446.5f};
constexpr std::uint32_t runState = make_shen_name('R', 'U', 'N', ' ');
constexpr Vector3 renRouteTarget{325.79998779296875f, 101.5999984741211f, 458.100006103515625f};
constexpr Vector3 trigger{327.0f, 100.0f, 459.0f};
constexpr Vector3 basePosition{318.0f, 100.0f, 444.79998779296875f};
constexpr Vector3 renStart{282.0f, 100.0f, 475.0f};
constexpr Vector3i renRotation{0, 32768, 0};



struct RenRouteStorage {
    NpcRouteNode node{offsetof(RenRouteStorage, points), 14, offsetof(RenRouteStorage, lengths), {}, {}, offsetof(RenRouteStorage, laneBounds),
        offsetof(RenRouteStorage, auxiliary), SHEN_NAME(REN3), 0};
    Vector3 points[14]{{282.688995361328125f, 0, 477.486724853515625f}, {283.3759765625f, 0, 481.99114990234375f},
        {284.062957763671875f, 0, 486.495574951171875f}, {289.635284423828125f, 0, 487.029998779296875f}, {302.077606201171875f, 0, 487.106353759765625f},
        {310.474273681640625f, 0, 484.892303466796875f}, {313.069610595703125f, 0, 476.723236083984375f}, {316.42828369140625f, 0, 467.867095947265625f},
        {323.06927490234375f, 0, 463.66802978515625f}, {327.649261474609375f, 0, 459.39263916015625f}, {327.878265380859375f, 0, 451.758026123046875f},
        {327.725616455078125f, 0, 446.642822265625f}, {322.992950439453125f, 0, 446.2611083984375f}, {318.260284423828125f, 0, 445.87939453125f}};
    float lengths[12]{75.618194580078125f, 4.16205120086669921875f, 5.9547328948974609375f, 10.46894741058349609375f, 8.61643695831298828125f,
        8.11046886444091796875f, 8.72388172149658203125f, 7.5309619903564453125f, 6.376817226409912109375f, 6.653209209442138671875f, 4.859306812286376953125f,
        4.161384105682373046875f};
    float laneBounds[22]{2.7f, 3.0f, 1.8f, 2.4f, 2.2f, 2.5f, 0.8f, 1.6f, 1.4f, 3.0f, 3.0f, 1.5f, 3.0f, 1.3f, 0.8f, 1.7f, 0.2f, 0.4f, 0.3f, 0.4f, 0.8f, 1.1f};
    std::int32_t auxiliary[3]{};
};
RenRouteStorage renRoute;
std::int32_t routeSelection{}, triggerDelay{};
std::uint32_t state{}, savedState{};
std::int32_t authorDelay{};
bool authorWaitRequested{};
using Stage = std::int32_t (*)();
Stage nextStage{};
std::int32_t StartGreeting(), ContinueGreeting(), FinishConversation(), StartAmbush(), StartLateGreeting(), StartFenceRun(), FinishFenceJump();

MotionWork *MotionFor(shen_name character) {
    return FindMotionWork(ctrlGetScenarioChara(character));
}
void Camera(std::int32_t index, std::int32_t delay = 0) {
    EVT_AT_SetCam(index, base, base, 0.0f, 0, delay);
    if (!delay)
        camCtrlDisableFilmBars();
}
void BeginAuthorWait(Stage following) {
    authorWaitRequested = true;
    nextStage = following;
}

void Setup4Bil();
void Update4Bil(void *);
void LockPlayer();
void HideRen();
void StartRenRoute();
bool CheckRunTrigger();
bool CheckWaitTrigger();
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void Update4Bil(void *data)
#else
void Update4Bil(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    switch (bilControl.state) {
    case SHEN_NAME4('I', 'N', 'I', 'T'):
        FTBL.EV_SetPlayerFlag(12, 1006, 1);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        FTBL.EV_NPC_NewLoadSw_0(1);
        StartRenRoute();
        FTBL.EV_mtwkSetEnabled(FTBL.scenFindMotionwork(BIL_REN), 1);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BIL_REN), 0, 0);
        bilControl.state = SHEN_NAME4('R', 'U', 'N', ' ');
        break;
    case SHEN_NAME4('R', 'U', 'N', ' '):
        if (CheckRunTrigger()) {
            LockPlayer();
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            bilControl.state = SHEN_NAME4('W', 'F', 'A', 'D');
        }
        if (!FTBL.npcGetFlagFor(BIL_REN)) {
            FTBL.GetCharaUnknownStatus(0, BIL_REN, 0xffffffffU);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_REN), 0);
            bilControl.state = SHEN_NAME4('W', 'A', 'I', 'T');
        }
        break;
    case SHEN_NAME4('W', 'A', 'I', '0'):
        FTBL.SetPlayerControlEnabled(1);
        FTBL.FinishLoading();
        HideRen();
        FTBL.EV_NPC_NewLoadSw_0(1);
        bilControl.state = SHEN_NAME4('W', 'A', 'I', 'T');
        break;
    case SHEN_NAME4('W', 'A', 'I', 'T'):
        if (CheckWaitTrigger()) {
            LockPlayer();
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            bilControl.state = SHEN_NAME4('W', 'F', 'A', 'D');
        }
        break;
    case SHEN_NAME4('W', 'F', 'A', 'D'):
        if (!FTBL.filmCheckFadeTrackColour()) {
            FTBL.GetCharaUnknownStatus(0, BIL_REN, 0xffffffffU);
            FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_REN), 0);
            FTBL.EV_EnableCharacterDisplay(BIL_REN);
            FTBL.EV_NPC_NewLoadSw_0(0);
            FTBL.EV_ResetFreeTalkFlags();
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            bilControl.state = SHEN_NAME4('S', 'T', 'R', 'T');
        }
        break;
    case SHEN_NAME4('S', 'T', 'R', 'T'): {
        register shen_name character __asm__("r9");
        FTBL.SetLoadingBusy();
        FTBL.EV_EnableCharacterDisplay(character = BIL_RYO);
        {
            void (*enableDisplay)(shen_name) = FTBL.EV_EnableCharacterDisplay;
            register shen_name displayed __asm__("r4") = BIL_REN;
            enableDisplay(displayed);
        }
        FTBL.EV_SetCharaControllerFlags(character, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
        FTBL.EV_SetCharaControllerFlags(character = BIL_REN, 2, 0);
        FTBL.EV_SetCharaControllerFlags(character, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.shenToggleAreaFlags(0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_REN), 0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, bilPackage, 0, 0);
        FTBL.EV_SetPlayerFlag(12, 1006, 0);
        FTBL.HLib_SetupTaskDelay(bilControl.nextStage());
        break;
    }
    case SHEN_NAME4('F', 'A', 'D', 'E'):
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.spmFadeOut(0);
        bilControl.state = SHEN_NAME4('E', 'X', 'I', 'T');
        break;
    case SHEN_NAME4('E', 'X', 'I', 'T'):
        if (!FTBL.filmCheckFadeTrackColour())
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('C', 'B', '0', '0'), 0);
        break;
    }
#else
    authorWaitRequested = false;
    switch (state) {
    case SHEN_NAME(WAIT):
        if (CheckWaitTrigger()) {
            LockPlayer();
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            state = SHEN_NAME(WFAD);
        }
        break;
    case SHEN_NAME(INIT):
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 1);
        SetPlayerControlEnabled(1);
        FinishLoading();
        EV_NPC_NewLoadSw(1);
        StartRenRoute();
        mtwkSetEnabled(MotionFor(ren), 1);
        mtwkSetExtraFlag(MotionFor(ren), 0, 0);
        state = runState;
        break;
    case SHEN_NAME(EXIT):
        if (!filmCheckFadeTrackColour())
            EV_scenQueueLoad(g_actNumber, SHEN_NAME(CB00), 0);
        break;
    case SHEN_NAME(STRT): {
        nullsub();
        EV_EnableCharacterDisplay(ryo);
        EV_EnableCharacterDisplay(ren);
        EV_SetCharaControllerFlags(ryo, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(ryo, 3, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(ren, 2, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(ren, 3, NpcCharacterControllerState::Disabled);
        shenToggleAreaFlags(0);
        mtwkSetRequestedRootMode(MotionFor(ren), 0);
        EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("4BIL"), 0);
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
        const std::int32_t delay = nextStage();
        if (authorWaitRequested) {
            savedState = state;
            state = SHEN_NAME(WTPA);
            authorDelay = delay;
        } else
            HLib::SetupTaskDelay(delay);
        break;
    }
    case SHEN_NAME(FADE):
        SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        state = SHEN_NAME(EXIT);
        break;
    case runState:
        if (CheckRunTrigger()) {
            LockPlayer();
            SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            state = SHEN_NAME(WFAD);
        }
        if (!IsNpcRouteActive(ren)) {
            ReleaseNpcRouteControl(nullptr, ren, -1);
            mtwkSetRequestedRootMode(MotionFor(ren), 0);
            state = SHEN_NAME(WAIT);
        }
        break;
    case SHEN_NAME(WAI0):
        SetPlayerControlEnabled(1);
        FinishLoading();
        HideRen();
        EV_NPC_NewLoadSw(1);
        state = SHEN_NAME(WAIT);
        break;
    case SHEN_NAME(WTPA):
        if (authGetFinished()) {
            EV_CleanupMapControlTask();
            SetScreenFilmFade(10, 0, 0, 0, 0, 255, 0, 0, 0);
            spmFadeOut();
            state = SHEN_NAME(EXIT);
        } else if (authorDelay-- <= 0)
            state = savedState;
        break;
    case SHEN_NAME(WFAD):
        if (!filmCheckFadeTrackColour()) {
            ReleaseNpcRouteControl(nullptr, ren, -1);
            mtwkSetRequestedRootMode(MotionFor(ren), 0);
            EV_EnableCharacterDisplay(ren);
            EV_NPC_NewLoadSw(0);
            EV_ResetFreeTalkFlags();
            SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
            state = SHEN_NAME(STRT);
        }
        break;
    default:
        break;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Setup4Bil(void)
#else
void Setup4Bil()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetPlayerControlEnabled(0);
    FTBL.SetLoadingBusy();
    FTBL.CreateEventCharacter(3, 0, BIL_BASE);
    FTBL.EV_AT_SetPos(BIL_BASE, 0x78000000, &basePosition);
    FTBL.EV_AT_SetAngY_0(BIL_BASE, 0x38000000, &baseRotation, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, bilPackage, 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0063");
    routeSelection = 0;
    if (FTBL.EV_GetPlayerFlag(11, 311)) {
        bilControl.state = SHEN_NAME4('S', 'T', 'R', 'T');
        bilControl.triggerDelay = -1;
        bilControl.nextStage = StartGreeting;
    } else if (FTBL.EV_GetShenmueFlag(0x375) || FTBL.EV_GetShenmueFlag(0x377)) {
        routeSelection = 1;
        bilControl.state = SHEN_NAME4('W', 'A', 'I', '0');
        bilControl.triggerDelay = -1;
    } else if (FTBL.EV_GetPlayerFlag(11, 1425)) {
        bilControl.state = SHEN_NAME4('W', 'A', 'I', '0');
        bilControl.triggerDelay = -1;
    } else {
        bilControl.state = SHEN_NAME4('I', 'N', 'I', 'T');
        bilControl.triggerDelay = 120;
    }
    FTBL.EV_SetPlayerFlag(12, 1425, 1);
#else
    SetPlayerControlEnabled(0);
    nullsub();
    CreateEventCharacter(CharacterCreationHighModel, nullptr, base);
    EV_AT_SetPos(base, EventTransformFlags::World | EventTransformFlags::AllAxes, basePosition);
    EV_AT_SetAngY(base, EventTransformFlags::AllAxes, Vector3i{});
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("4BIL"), 0);
    EV_FreeAuthorPak(1, "0063");
    routeSelection = 0;
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 311)) {
        state = SHEN_NAME(STRT);
        nextStage = StartGreeting;
        triggerDelay = -1;
    } else if (EV_GetShenmueFlag(0x375) || EV_GetShenmueFlag(0x377)) {
        routeSelection = 1;
        state = SHEN_NAME(WAI0);
        triggerDelay = -1;
    } else if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1425)) {
        state = SHEN_NAME(WAI0);
        triggerDelay = -1;
    } else {
        state = SHEN_NAME(INIT);
        triggerDelay = 120;
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1425, 1);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void Cleanup4Bil(void) {
    FTBL.EV_FreeAuthorPak(0, "0063");
    FTBL.SetScenarioCharacterKillMode(BIL_BASE, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void LockPlayer(void)
#else
void LockPlayer()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetPlayerControlEnabled(0);
    FTBL.shenToggleAreaFlags(2);
    EnableAuthoredCharacterFlagsAndDisplay(BIL_RYO);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
#else
    SetPlayerControlEnabled(0);
    shenToggleAreaFlags(2);
    EV_EnableCharacterDisplay(ryo);
    EV_EnsureCharacterDraw(ryo);
    EV_SetCharaControllerFlags(ryo, 2, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(ryo, 3, NpcCharacterControllerState::Disabled);
    EV_SetRefBoardParamsFor(ryo, 1);
    EV_SetCharacterAlphaEnabled(ryo, false);
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void HideRen(void)
#else
void HideRen()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {320.0f, 100.0f, 445.0f};
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_REN), 0);
    FTBL.EV_AT_SetPos(BIL_REN, 0x78000000, &position);
    FTBL.EV_DisableCharacterDisplay(BIL_REN);
#else
    mtwkSetRequestedRootMode(MotionFor(ren), 0);
    EV_AT_SetPos(ren, EventTransformFlags::World | EventTransformFlags::AllAxes, {320.0f, 100.0f, 445.0f});
    EV_DisableCharacterDisplay(ren);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void StartRenRoute(void)
#else
void StartRenRoute()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.AT_SetLocalBaseChara(BIL_REN, 0xffffffffU);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_REN), 0);
    FTBL.EV_EnableCharacterDisplay(BIL_REN);
    FTBL.EV_AT_SetPos(BIL_REN, 0x38000000, &renStart);
    FTBL.EV_AT_SetAngY_0(BIL_REN, 0x38000000, &renRotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BIL_REN), 0xf006, 0);
    FTBL.InitializeNpcMovement(BIL_REN, &renRoute, &renRouteOrigin, renRouteYaw);
    FTBL.SetNpcMotionTransition(0, BIL_REN, 1);
    FTBL.SetNpcFlag(0, BIL_REN, 0, 2);
    FTBL.SetNpcFlag(0, BIL_REN, 0, 4);
#else
    AT_SetLocalBaseChara(ren, shen_name{0xffffffffU});
    mtwkSetRequestedRootMode(MotionFor(ren), 0);
    EV_EnableCharacterDisplay(ren);
    EV_AT_SetPos(ren, EventTransformFlags::AllAxes, renStart);
    EV_AT_SetAngY(ren, EventTransformFlags::AllAxes, renRotation);
    mtwkRequestMotion(MotionFor(ren), 0xf006, MotionRegion::LowerBody);
    BindNpcScriptRoute(ren, &renRoute.node, &renRouteOrigin, 0x4000);
    if (NpcRouteStateContext *context = FindNpcRouteStateContext(ren))
        SetNpcRouteMotionState(*context, 1, false);
    SetNpcScriptRouteFlags(nullptr, ren, 0, 2);
    SetNpcScriptRouteFlags(nullptr, ren, 0, 4);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int CheckRunTrigger(void)
#else
bool CheckRunTrigger()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    FTBL.GetCharaPosition(BIL_RYO, 0xffffffffU, &position, 0x40000000);
    if (position.x > 326.0f && position.x < 329.0f && position.z < 458.0f && position.z > 445.0f) {
        bilControl.nextStage = StartFenceRun;
        return 1;
    }
    return 0;
#else
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    if (position.x <= 326.0f || position.x >= 329.0f || position.z >= 458.0f || position.z <= 445.0f)
        return false;
    nextStage = StartFenceRun;
    return true;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int CheckWaitTrigger(void)
#else
bool CheckWaitTrigger()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position;
    if (bilControl.triggerDelay > 0)
        --bilControl.triggerDelay;
    if (FTBL.ryoNotBusy()) {
        SHENMUE_EVENT_BOUNDARY();
        FTBL.GetCharaPosition(BIL_RYO, 0xffffffffU, &position, 0x40000000);
        if (routeSelection) {
            if (!FTBL.EV_GetShenmueFlag(0x379))
                return 0;
            if (position.x > 309.0f && position.x < 350.0f && position.z > 458.0f && position.z < 478.0f) {
                bilControl.nextStage = StartGreeting;
                return 1;
            }
            return 0;
        }
        if (bilControl.triggerDelay > 0) {
            if (CheckRunTrigger())
                return 1;
            return 0;
        }
        if (bilControl.triggerDelay == 0) {
            if (position.x > 326.0f && position.x < 329.0f && position.z < 455.0f && position.z > 445.0f) {
                bilControl.nextStage = StartLateGreeting;
                return 1;
            }
            FTBL.EV_SetPlayerFlag(12, 1006, 0);
            return 0;
        }
        if (FTBL.ComputeAngle(&trigger, 3.0f, 0, 0x8000, &position)) {
            bilControl.nextStage = StartAmbush;
            return 1;
        }
        return 0;
    }
    return 0;
#else
    if (triggerDelay > 0)
        --triggerDelay;
    if (!ryoNotBusy())
        return false;
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    if (routeSelection) {
        if (EV_GetShenmueFlag(0x379) && position.x > 309.0f && position.x < 350.0f && position.z > 458.0f && position.z < 478.0f) {
            nextStage = StartGreeting;
            return true;
        }
        return false;
    }
    if (triggerDelay > 0)
        return CheckRunTrigger();
    if (triggerDelay == 0) {
        if (position.x > 326.0f && position.x < 329.0f && position.z < 455.0f && position.z > 445.0f) {
            nextStage = StartLateGreeting;
            return true;
        }
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1006, 0);
        return false;
    }
    if (!ComputeAngle(trigger, 3.0f, 0, 0x8000, position))
        return false;
    nextStage = StartAmbush;
    return true;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int StartGreeting(void)
#else
std::int32_t StartGreeting()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.AT_SetLocalBaseChara(BIL_RYO, BIL_BASE);
    FTBL.AT_SetLocalBaseChara(BIL_REN, BIL_BASE);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 1);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.0f, 0.0f, 20.6f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 0.0f, 0);
    EVT_AT_SetMot(BIL_RYO, 0xf005, 0.0f, 1.0f, 0, 0);
    EVT_AT_SetMot(BIL_RYO, 0xf003, 0.0f, 1.0f, 0, 120);
    EVT_AT_SetCam(1, BIL_BASE, BIL_BASE, 0, 0, 0);
    EVT_AT_SetVoice("0063A012", 150);
    bilControl.nextStage = ContinueGreeting;
    return 150;
#else
    AT_SetLocalBaseChara(ryo, base);
    AT_SetLocalBaseChara(ren, base);
    mtwkSetRequestedRootMode(MotionFor(ryo), 1);
    EVT_AT_SetPos(ryo, base, {9.0f, 0.0f, 20.6000003814697265625f}, 0);
    EVT_AT_SetAngY(ryo, base, 0, 0);
    EVT_AT_SetMot(ryo, 0xf005, 0, 1, 0, 0);
    EVT_AT_SetMot(ryo, 0xf003, 0, 1, 0, 120);
    Camera(1);
    EVT_AT_SetVoice("0063A012", 1, 150); // @text EN: "Up ahead is Lucky Plaza." | JA: "この先が、ラッキープラザか…"
    BeginAuthorWait(ContinueGreeting);
    return 150;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int ContinueGreeting(void)
#else
std::int32_t ContinueGreeting()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.0f, 0.0f, 16.1f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 0.0f, 0);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 6.5f, 0.0f, 2.0f, 0);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 270.0f, 0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BIL_RYO), &renRouteTarget, 0);
    EVT_AT_SetMot(BIL_RYO, 0xf003, 0.0f, 1.0f, 0, 0);
    EVT_AT_SetMot(BIL_REN, 0x11c2, 75.0f, 1.0f, 0, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 45.0f, 75);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 8.4f, 0.0f, 2.0f, 75);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 270.0f, 75);
    EVT_AT_SetMot(BIL_RYO, 0x11c3, 265.0f, 1.0f, 0x40000000U, 75);
    EVT_AT_SetMot(BIL_REN, 0x11c2, 125.0f, 1.0f, 0, 75);
    EVT_AT_SetPoint(BIL_RYO, BIL_REN, 5, 0, 0, 75, 115, 0x80000000U);
    EVT_AT_SetVoice("0063A013", 75);
    EVT_AT_SetVoice("0063A014", 90);
    EVT_AT_SetVoice("0063B013", 110);
    EVT_AT_SetCam(2, BIL_BASE, BIL_BASE, 0, 0, 0);
    EVT_AT_SetCam(3, BIL_BASE, BIL_BASE, 0, 0, 75);
    bilControl.nextStage = FinishConversation;
    return 115;
#else
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    EVT_AT_SetPos(ryo, base, {9.0f, 0.0f, 16.1000003814697265625f}, 0);
    EVT_AT_SetAngY(ryo, base, 0, 0);
    EVT_AT_SetPos(ren, base, {6.5f, 0, 2}, 0);
    EVT_AT_SetAngY(ren, base, 270, 0);
    mtwkUpdateWithPosition(MotionFor(ryo), &renRouteTarget, 0);
    EVT_AT_SetMot(ryo, 0xf003, 0, 1, 0, 0);
    EVT_AT_SetMot(ren, 0x11c2, 75, 1, 0, 0);
    EVT_AT_SetAngY(ryo, base, 45, 75);
    EVT_AT_SetPos(ren, base, {8.3999996185302734375f, 0, 2}, 75);
    EVT_AT_SetAngY(ren, base, 270, 75);
    EVT_AT_SetMot(ryo, 0x11c3, 265, 1, 0x40000000U, 75);
    EVT_AT_SetMot(ren, 0x11c2, 125, 1, 0, 75);
    EVT_AT_SetPoint(ryo, ren, 5, 0, 0, 75, 115, 0x80000000U);
    EVT_AT_SetVoice("0063A013", 1, 75);
    EVT_AT_SetVoice("0063A014", 1, 90); // @text EN: "Ren!" | JA: "…レン！！"
    EVT_AT_SetVoice("0063B013", 1, 110); // @text EN: "Damn!" | JA: "やべっ…"
    Camera(2);
    Camera(3, 75);
    BeginAuthorWait(FinishConversation);
    return 115;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int FinishConversation(void)
#else
std::int32_t FinishConversation()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.5f, 0.0f, 18.5f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 0.0f, 0);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 9.3f, 0.0f, 2.0f, 0);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 270.0f, 0);
    EVT_AT_SetMot(BIL_RYO, 0x11c6, 0.0f, 1.0f, 0x40000000U, 0);
    EVT_AT_SetMot(BIL_REN, 0x11c2, 165.0f, 1.0f, 0, 0);
    EVT_AT_SetVoice("0063A015", 35);
    EVT_AT_SetCam(4, BIL_BASE, BIL_BASE, 0, 0, 0);
    bilControl.nextStage = StartFenceRun;
    return 50;
#else
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    EVT_AT_SetPos(ryo, base, {9.5f, 0, 18.5f}, 0);
    EVT_AT_SetAngY(ryo, base, 0, 0);
    EVT_AT_SetPos(ren, base, {9.30000019073486328125f, 0, 2}, 0);
    EVT_AT_SetAngY(ren, base, 270, 0);
    EVT_AT_SetMot(ryo, 0x11c6, 0, 1, 0x40000000U, 0);
    EVT_AT_SetMot(ren, 0x11c2, 165, 1, 0, 0);
    EVT_AT_SetVoice("0063A015", 1, 35); // @text EN: "Wait!!" | JA: "待て！！"
    Camera(4);
    BeginAuthorWait(StartFenceRun);
    return 50;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int StartAmbush(void)
#else
std::int32_t StartAmbush()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.AT_SetLocalBaseChara(BIL_RYO, BIL_BASE);
    FTBL.AT_SetLocalBaseChara(BIL_REN, BIL_BASE);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.0f, 0.0f, 17.0f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 90.0f, 0);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 6.0f, 0.0f, 2.0f, 0);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 270.0f, 0);
    EVT_AT_SetMot(BIL_RYO, 0x11c5, 51.0f, 1.0f, 0, 0);
    EVT_AT_SetMot(BIL_REN, 0x11c2, 0.0f, 1.0f, 0, 130);
    EVT_AT_SetCam(10, BIL_BASE, BIL_BASE, 0, 0, 0);
    bilControl.nextStage = ContinueGreeting;
    return 200;
#else
    AT_SetLocalBaseChara(ryo, base);
    AT_SetLocalBaseChara(ren, base);
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    EVT_AT_SetPos(ryo, base, {9, 0, 17}, 0);
    EVT_AT_SetAngY(ryo, base, 90, 0);
    EVT_AT_SetPos(ren, base, {6, 0, 2}, 0);
    EVT_AT_SetAngY(ren, base, 270, 0);
    EVT_AT_SetMot(ryo, 0x11c5, 51, 1, 0, 0);
    EVT_AT_SetMot(ren, 0x11c2, 0, 1, 0, 130);
    Camera(10);
    BeginAuthorWait(ContinueGreeting);
    return 200;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int StartLateGreeting(void)
#else
std::int32_t StartLateGreeting()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.AT_SetLocalBaseChara(BIL_RYO, BIL_BASE);
    FTBL.AT_SetLocalBaseChara(BIL_REN, BIL_BASE);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.5f, 0.0f, 12.0f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 45.0f, 0);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 6.0f, 0.0f, 2.0f, 0);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 270.0f, 0);
    EVT_AT_SetMot(BIL_REN, 0x11c2, 40.0f, 1.0f, 0, 0);
    EVT_AT_SetMot(BIL_RYO, 0x11c3, 257.0f, 1.0f, 0, 0);
    EVT_AT_SetVoice("0063A013", 0);
    EVT_AT_SetVoice("0063A014", 20);
    EVT_AT_SetVoice("0063B013", 40);
    bilControl.nextStage = FinishConversation;
    EVT_AT_SetCam(21, BIL_BASE, BIL_BASE, 0, 0, 0);
    EVT_AT_SetCam(22, BIL_BASE, BIL_BASE, 0, 0, 20);
    return 70;
#else
    AT_SetLocalBaseChara(ryo, base);
    AT_SetLocalBaseChara(ren, base);
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    EVT_AT_SetPos(ryo, base, {9.5f, 0, 12}, 0);
    EVT_AT_SetAngY(ryo, base, 45, 0);
    EVT_AT_SetPos(ren, base, {6, 0, 2}, 0);
    EVT_AT_SetAngY(ren, base, 270, 0);
    EVT_AT_SetMot(ren, 0x11c2, 40, 1, 0, 0);
    EVT_AT_SetMot(ryo, 0x11c3, 257, 1, 0, 0);
    EVT_AT_SetVoice("0063A013", 1, 0);
    EVT_AT_SetVoice("0063A014", 1, 20); // @text EN: "Ren!" | JA: "…レン！！"
    EVT_AT_SetVoice("0063B013", 1, 40); // @text EN: "Damn!" | JA: "やべっ…"
    BeginAuthorWait(FinishConversation);
    Camera(21);
    Camera(22, 20);
    return 70;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int StartFenceRun(void)
#else
std::int32_t StartFenceRun()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(BIL_REN), 0, 3, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(BIL_REN), 1, 3, 16);
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 9.5f, 0.0f, 2.5f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 80.0f, 0);
    EVT_AT_SetPos(BIL_REN, BIL_BASE, 2.0f, 0.1f, 0.6f, 0);
    EVT_AT_SetAngY(BIL_REN, BIL_BASE, 0.0f, 0);
    EVT_AT_SetMot(BIL_RYO, 0x11c6, 0.0f, 0.8f, 0, 0);
    EVT_AT_SetMot(BIL_REN, 0x11c1, 145.0f, 1.0f, 0, 0);
    EVT_AT_SetVoice("0063B014", 0);
    EVT_AT_SetCam(30, BIL_BASE, BIL_BASE, 0, 0, 0);
    bilControl.nextStage = FinishFenceJump;
    return 30;
#else
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    hmdlSetFlagsFor(ctrlGetScenarioChara(ren), 0, 3, 16);
    hmdlSetFlagsFor(ctrlGetScenarioChara(ren), 1, 3, 16);
    EVT_AT_SetPos(ryo, base, {9.5f, 0, 2.5f}, 0);
    EVT_AT_SetAngY(ryo, base, 80, 0);
    EVT_AT_SetPos(ren, base, {2, 0.100000001490116119384765625f, 0.60000002384185791015625f}, 0);
    EVT_AT_SetAngY(ren, base, 0, 0);
    EVT_AT_SetMot(ryo, 0x11c6, 0, 0.800000011920928955078125f, 0, 0);
    EVT_AT_SetMot(ren, 0x11c1, 145, 1, 0, 0);
    EVT_AT_SetVoice("0063B014", 1, 0); // @text EN: " " | JA: "おらよっと…"
    Camera(30);
    BeginAuthorWait(FinishFenceJump);
    return 30;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
int FinishFenceJump(void)
#else
std::int32_t FinishFenceJump()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    EVT_AT_SetPos(BIL_RYO, BIL_BASE, 2.0f, 0.0f, 0.75f, 0);
    EVT_AT_SetAngY(BIL_RYO, BIL_BASE, 0.0f, 0);
    FTBL.EV_DisableCharacterDisplay(BIL_REN);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BIL_RYO), 0);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(BIL_RYO), 0, 3, 16);
    FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(BIL_RYO), 1, 3, 16);
    EVT_AT_SetMot(BIL_RYO, 0x11c4, 105.0f, 1.5f, 0, 0);
    EVT_AT_SetVoice("0063A016", 0);
    EVT_AT_SetCam(40, BIL_BASE, BIL_BASE, 0, 0, 0);
    bilControl.nextStage = 0;
    bilControl.state = SHEN_NAME4('F', 'A', 'D', 'E');
    return 50;
#else
    EVT_AT_SetPos(ryo, base, {2, 0, 0.75f}, 0);
    EVT_AT_SetAngY(ryo, base, 0, 0);
    EV_DisableCharacterDisplay(ren);
    mtwkSetRequestedRootMode(MotionFor(ryo), 0);
    hmdlSetFlagsFor(ctrlGetScenarioChara(ryo), 0, 3, 16);
    hmdlSetFlagsFor(ctrlGetScenarioChara(ryo), 1, 3, 16);
    EVT_AT_SetMot(ryo, 0x11c4, 105, 1.5f, 0, 0);
    EVT_AT_SetVoice("0063A016", 1, 0);
    Camera(40);
    BeginAuthorWait(nullptr);
    state = SHEN_NAME(FADE);
    return 50;
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void Initialize4Bil() {
    routeSelection = 0;
    nextStage = nullptr;
    state = 0;
    triggerDelay = 0;
    savedState = 0;
    authorDelay = 0;
    authorWaitRequested = false;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) Start4Bil(void)
#else
void Start4Bil(std::uintptr_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *pHVar1;

    Setup4Bil();
    pHVar1 = FTBL.HLib_EnqueueTaskWithoutParameter(Update4Bil, '\x06', '\v', 0x6c696234);
    Queue_EVT_UTL_LoadNPCChara_3(0xc33d6ac, pHVar1);
    return;
#else
    Setup4Bil();
    HLib::Task *const task = HLib::EnqueueTaskWithoutParameter(Update4Bil, 6, 11, SHEN_NAME(4bil));
    Queue_EVT_UTL_LoadNPCChara_3(characters, task);
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition area4BilScriptDefinition{.areaId = SHEN_NAME(4BIL), .field04 = 0, .init = Initialize4Bil, .main = Start4Bil};
} // namespace shenmue::s2::areas

#endif
