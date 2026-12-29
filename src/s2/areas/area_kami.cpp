#include "s2/areas/area_kami.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_sleep_dc.h"
#include "s2/event_utility_dc.h"
#include "s2/areas/area_loop_dc.h"
#else
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/face.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/hlib.hpp"
#include "s2/load_title.hpp"
#include "s2/model_component.hpp"
#include "s2/motion.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <array>
#include <bit>

namespace shenmue::s2::areas {
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
typedef struct KamiRuntime {
    HLibTask *parent, *self;
    KamiAuthorRequest request;
} KamiRuntime;
static shen_name characters[] = {KAMI_BARBER, KAMI_INVALID};
static KamiRuntime kami;
void KAMIDispatchRazorRepeat(void);
void KAMIDispatchRazorIntroduction(void);
void KAMIRestoreAudioCallback(void *data);
void KAMIDispatchSuccess(void);
void KAMIDispatchFailure(void);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KAMICompleteSuccessfulGameplay(void);
#endif
#else
namespace {
struct KamiRuntime {
    HLib::Task *parent;
    HLib::Task *self;
    KamiAuthorRequest request;
};
static_assert(sizeof(KamiRuntime) == 48);
static_assert(offsetof(KamiRuntime, request) == 16);
KamiRuntime kami;
const shen_name characters[2]{KAMI_BARBER, KAMI_INVALID};
std::int32_t barberHand[57]{0, 0, -5461, 0, -2366, -1092, 0, -182, 1092, 0, -546, -6735, 0, 0, -4004, 0, 0, -2912, 0, -182, 1274, 0, 0, -13289, 0, 0, -5279, 0,
    0, -8009, 0, 0, 1456, 0, 182, -8738, 0, 0, -6007, 0, 0, -8738, 0, 182, 1638, 0, -728, -5279, 0, -1274, -6735, 0, -910, -8738, 0, 0, 1638};
void KAMIDebugNullsub() {
}
void DisablePluralControl() {
    SetPluralControlFor(ctrlGetScenarioChara(KAMI_PLAYER), 0);
    SetPluralControlFor(ctrlGetScenarioChara(KAMI_BARBER), 0);
}
void DisableControllers(shen_name character) {
    EV_EnableCharacterDisplay(character);
    EV_SetCharaControllerFlags(character, UpdateHeight, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
    EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    mtwkSetExtraFlag(scenFindMotionwork(character), 6, 2);
    EV_SetCharacterAlphaEnabled(character, false);
}
void EnablePlayerControllers() {
    EV_SetCharaControllerFlags(KAMI_PLAYER, UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(KAMI_PLAYER, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(KAMI_PLAYER, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 6, 0);
    EV_SetCharacterAlphaEnabled(KAMI_PLAYER, true);
}
void RetireCharacters() {
    for (const shen_name *character = characters; character->name != KAMI_INVALID.name; ++character) {
        if (ctrlGetScenarioChara(*character)) {
            EV_npcLockUnlock(*character);
            EV_npcFree(*character);
        }
    }
}
void ResetFaceModels() {
    SetHighModelXYZ(ctrlGetScenarioChara(KAMI_BARBER), 0, 0, 0);
    SetHighModelXYZ(ctrlGetScenarioChara(KAMI_BARBER), 0, 1, 0);
    SetFaceFlagsForChara_0(ctrlGetScenarioChara(KAMI_PLAYER), FacialNodeOriginal);
    SetFaceFlagsForChara_0(ctrlGetScenarioChara(KAMI_BARBER), FacialNodeOriginal);
}
void RevealScene() {
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
void DispatchAuthor() {
    ExecuteCurrAreaMainFunc_Wrapper(3, reinterpret_cast<std::uintptr_t>(&kami.request));
}
} // namespace
// @verified - p
void AreaKAMIInit() {
    kami = {};
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaKAMIMain(const int *argument) {
    FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetRenderClockAndCompassTo(1);
#endif
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    kami.self = FTBL.HLib_EnqueueTaskWithoutParameter(KAMIInitializeCallback, 4, 11, KAMI_TASK);
#else
    kami.self = FTBL.HLib_EnqueueTaskWithoutParameter(KAMIInitializeCallback, 5, 11, KAMI_TASK);
#endif
    kami.request.state = 0;
    kami.parent = FTBL.HLib_GetCurrentTask();
    kami.request.command = -1;
    if (!*argument)
        kami.request.nextState = 6;
    else
        kami.request.nextState = 4;
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KAMI", 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "KAMI", 0, 0);
    FTBL.HLib_SetupTimedTask(kami.self, 0);
    Queue_EVT_UTL_LoadNPCChara_3(characters, kami.self);
}
#else
// @verified - p
void AreaKAMIMain(std::uintptr_t parameter) {
    SetPlayerControlEnabled(0);
    shenSetClockAndCompassRenderTo(1);
    SetScreenFilmFade(0, 0, 0, 0, 0, 255, 0, 0, 0);
    kami.self = HLib::EnqueueTaskWithoutParameter(KAMIInitializeCallback, 5, 0x0b, static_cast<std::int32_t>(KAMI_TASK.name));
    kami.request.state = 0;
    kami.parent = HLib::GetCurrentTask();
    kami.request.command = -1;
    kami.request.nextState = *reinterpret_cast<const std::int32_t *>(parameter) != 0 ? 4 : 6;
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KAMI"), 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("KAMI"), 0);
    HLib::SetupTimedTask(kami.self, 0);
    AssignGenericNpcLoadContext(characters, kami.self);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (kami.self)
        HLib::SetupTimedTask(kami.self, 0);
    HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_1, 6, 0x0b, static_cast<std::int32_t>(KAMI_LOAD_TASK.name));
}
#endif

// @verified - p
void KAMIInitializeCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    if (kami.request.state == 0) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetLoadingBusy();
        FTBL.SetRenderClockAndCompassTo(1);
#endif
        FTBL.SetPlayerControlEnabled(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
#endif
        FTBL.EV_FreeAuthorPak(1, "0027");
        FTBL.EV_SetNewSceneIndex();
        FTBL.EV_LoadCutsceneFromCurrentScene("0027A000");
        FTBL.EV_LoadAudio("0027A000", 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_spmBeginSampleExecute(0);
#endif
        kami.request.state = kami.request.nextState;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.CheckIsArgEquZero(1, 1);
#endif
    }
    FTBL.HLib_SetCurrentTaskTo(KAMIStateCallback);
#else
    if (kami.request.state == 0) {
        KAMIDebugNullsub();
        shenSetClockAndCompassRenderTo(1);
        SetPlayerControlEnabled(0);
        DisablePluralControl();
        EV_FreeAuthorPak(1, "0027");
        EV_SetNewSceneIndex();
        EV_LoadCutsceneFromCurrentScene("0027A000");
        EV_LoadAudio("0027A000", 0);
        EV_spmBeginSampleExecute();
        kami.request.state = kami.request.nextState;
    }
    HLib::SetCurrentTaskTo(KAMIStateCallback);
#endif
}

// @verified - p
void KAMIStateCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 barberPosition = {218.42f, 104.5f, 175.06999f};
    Vector3i barberRotation = {0, 18021, 0};
    Vector3 razorPosition = {.113f, .03f, -.033f};
    Vector3i razorRotation = {18204, 31493, 5825};
    Vector3 reserved;
    Vector3 playerPosition = {217.55f, 104.52f, 175.04f};
    Vector3i playerRotation = {0, 0x4000, 0};
    float reflector[4] = {1.0f, .3f, .3f, .3f};
    switch (kami.request.state) {
    case 4:
        KAMIDispatchRazorRepeat();
        break;
    case 5:
        KAMIBeginRazorRepeat();
        break;
    case 6:
        KAMIDispatchRazorIntroduction();
        break;
    case 7:
        KAMIBeginRazorIntroduction();
        break;
    case 10:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
#endif
        FTBL.SetPlayerControlEnabled(0);
        FTBL.EV_EnableCharacterDisplay(KAMI_PLAYER);
        FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 1, 0);
        FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 2, 0);
        FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 6, 2);
        FTBL.EV_SetCharacterAlphaEnabled(KAMI_PLAYER, 0);
        FTBL.EV_AT_SetPos(KAMI_PLAYER, KAMI_WORLD, &playerPosition);
        FTBL.EV_AT_SetAngY_0(KAMI_PLAYER, KAMI_WORLD, &playerRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 17, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KAMI_PLAYER), 0x7f03, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 13, 0);
        FTBL.SetScenarioReflectorBoardValues(KAMI_PLAYER, reflector);
        FTBL.SetRefBoardParamsForCharaById(KAMI_PLAYER, 1);
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 1);
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 4, 30, 1.0f);
        FTBL.EV_EnableCharacterDisplay(KAMI_BARBER);
        FTBL.EV_SetCharaControllerFlags(KAMI_BARBER, 1, 0);
        FTBL.EV_SetCharaControllerFlags(KAMI_BARBER, 2, 0);
        FTBL.EV_SetCharaControllerFlags(KAMI_BARBER, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 6, 2);
        FTBL.EV_SetCharacterAlphaEnabled(KAMI_BARBER, 0);
        FTBL.SetScenarioReflectorBoardValues(KAMI_BARBER, reflector);
        FTBL.SetRefBoardParamsForCharaById(KAMI_BARBER, 1);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, 1, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, areaLoopHandPoses[4], 0);
        FTBL.EV_AT_SetPos(KAMI_BARBER, KAMI_WORLD, &barberPosition);
        FTBL.EV_AT_SetAngY_0(KAMI_BARBER, KAMI_WORLD, &barberRotation, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 17, 0);
        FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_BARBER), 1);
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(KAMI_BARBER), 1, 1, 1.0f);
        FTBL.AttachScenarioCharacter(KAMI_RAZOR, KAMI_BARBER, 14, &razorPosition, &razorRotation);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KAMI_BARBER), 0x1003, 0);
        FTBL.mtwkSetLayerLoopStartTime(FTBL.scenFindMotionwork(KAMI_BARBER), 80.0f, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KAMI_BARBER), 2.0f, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 13, 0);
        kami.request.timer = (FTBL.GetMotionFrameCount(0x1003) - 70) / 2;
        FTBL.EVS_LoopCamera(200, 0, 0);
        kami.request.state = 3;
        kami.request.nextState = 11;
        kami.request.qteContinuation = 15;
        kami.request.failureState = 16;
        FTBL.SetShowQteFlagForButtonType(256, (short)(kami.request.timer + 80), 5);
        break;
    case 11:
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KAMI_BARBER), 0x1002, 0);
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_BARBER), 13, 0);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(KAMI_BARBER), 1.0f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        kami.request.timer = 90;
#else
        kami.request.timer = 200;
#endif
        kami.request.state = 3;
        kami.request.nextState = 15;
        FTBL.EVS_LoopCamera(210, 0, 0);
        break;
    case 16:
        KAMIDispatchFailure();
        break;
    case 15:
        KAMIDispatchSuccess();
        break;
    case 18:
        KAMIRestoreSuccessfulGameplay();
        break;
    case 19:
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        KAMICompleteSuccessfulGameplay();
        break;
    case 20:
#endif
        KAMIRestoreFailedGameplay();
        break;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 20:
#else
    case 21:
#endif
        KAMIFinish();
        break;
    case 17:
        if (kami.request.command == -1)
            kami.request.state = kami.request.nextState;
        break;
    case 2:
        if (--kami.request.timer <= 0)
            kami.request.state = kami.request.nextState;
        break;
    case 3:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (--kami.request.timer <= 0) {
#else
        if (--kami.request.timer <= 0)
#endif
            kami.request.state = kami.request.nextState;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (kami.request.nextState != 11) {
                HLibTask *task;
                FTBL.spmFadeOut(60);
                task = FTBL.HLib_EnqueueTaskWithoutParameter(KAMIRestoreAudioCallback, 4, 11, KAMI_FADE_TASK);
                FTBL.HLib_SetupTimedTask(task, 121);
            }
        }
#endif
        if (!FTBL.GetShouldRenderIcons(3)) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.GetCurrentQteStatus() != 0xa000) {
#else
            if (FTBL.GetCurrentQteStatus() == 0xa000)
                kami.request.state = kami.request.nextState;
            else
#endif
                kami.request.state = kami.request.failureState;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                break;
            }
            {
                HLibTask *task;
                kami.request.state = kami.request.qteContinuation;
                FTBL.spmFadeOut(60);
                task = FTBL.HLib_EnqueueTaskWithoutParameter(KAMIRestoreAudioCallback, 4, 11, KAMI_FADE_TASK);
                FTBL.HLib_SetupTimedTask(task, 121);
            }
#endif
        }
        break;
    case 1:
        if (FTBL.ForceLoadNpc(KAMI_BARBER))
            kami.request.state = kami.request.nextState;
        break;
    }
#else
    switch (kami.request.state) {
    case 1:
        if (EV_ForceLoadNpc(KAMI_BARBER))
            kami.request.state = kami.request.nextState;
        return;
    case 2:
        if (--kami.request.timer <= 0)
            kami.request.state = kami.request.nextState;
        return;
    case 3:
        if (--kami.request.timer <= 0)
            kami.request.state = kami.request.nextState;
        if (!GetShouldRenderIcons(RenderIconSlot::Qte))
            kami.request.state = static_cast<std::int16_t>(EV_GetCurrentQteStatus()) == -24576 ? kami.request.nextState : kami.request.failureState;
        return;
    case 4:
        SetPlayerControlEnabled(0);
        kami.request.command = 0;
        DispatchAuthor();
        kami.request.state = 17;
        kami.request.nextState = 5;
        return;
    case 5:
        KAMIBeginRazorRepeat();
        return;
    case 6:
        SetPlayerControlEnabled(0);
        kami.request.command = 1;
        DispatchAuthor();
        kami.request.state = 17;
        kami.request.nextState = 7;
        return;
    case 7:
        KAMIBeginRazorIntroduction();
        return;
    case 10: {
        DisablePluralControl();
        SetPlayerControlEnabled(0);
        DisableControllers(KAMI_PLAYER);
        EV_AT_SetPos(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{217.55f, 104.52f, 175.03999f});
        EV_AT_SetAngY(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 0x4000, 0});
        mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 17, 0);
        mtwkRequestMotion(scenFindMotionwork(KAMI_PLAYER), KAMI_PLAYER_SEATED_MOTION, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(KAMI_PLAYER), 71, 0, MotionRegion::LowerBody);
        mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 13, 0);
        const Vector4 reflector{1, .30000001f, .30000001f, .30000001f};
        SetReflectorBoardValues(ctrlGetScenarioChara(KAMI_PLAYER), reflector);
        EV_SetRefBoardParamsFor(KAMI_PLAYER, 1);
        SetFaceFlagsForChara_0(ctrlGetScenarioChara(KAMI_PLAYER), FacialNodeReplacement);
        SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(KAMI_PLAYER), 4, 30, 1);
        DisableControllers(KAMI_BARBER);
        SetReflectorBoardValues(ctrlGetScenarioChara(KAMI_BARBER), reflector);
        EV_SetRefBoardParamsFor(KAMI_BARBER, 1);
        SetHighModelXYZ(ctrlGetScenarioChara(KAMI_BARBER), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(KAMI_BARBER), 0, 1, 0);
        ApplyCharacterHandPoseCommand(ctrlGetScenarioChara(KAMI_BARBER), 0, reinterpret_cast<std::byte *>(barberHand), 0);
        EV_AT_SetPos(KAMI_BARBER, EventTransformFlags::World | EventTransformFlags::AllAxes,
            Vector3{std::bit_cast<float>(0x435a6b85U), std::bit_cast<float>(0x42d10000U), 175.06999f});
        EV_AT_SetAngY(KAMI_BARBER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 18021, 0});
        mtwkSetExtraFlag(scenFindMotionwork(KAMI_BARBER), 17, 0);
        SetFaceFlagsForChara_0(ctrlGetScenarioChara(KAMI_BARBER), FacialNodeReplacement);
        SetHighModelAndFaceFlagsForChara(ctrlGetScenarioChara(KAMI_BARBER), 1, 1, 1);
        SetFixoDataForMotionWork(ctrlGetScenarioChara(KAMI_RAZOR), ctrlGetScenarioChara(KAMI_BARBER), 14,
            Vector3{std::bit_cast<float>(0x3de76c8bU), std::bit_cast<float>(0x3cf5c28fU), -.033f}, std::array<std::int32_t, 3>{18204, 31493, 5825});
        mtwkRequestMotion(scenFindMotionwork(KAMI_BARBER), KAMI_RAZOR_APPROACH_MOTION, MotionRegion::LowerBody);
        mtwkSetLayerLoopStartTime(scenFindMotionwork(KAMI_BARBER), 80, MotionRegion::LowerBody);
        mtwkSetSpeed(scenFindMotionwork(KAMI_BARBER), 2, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(KAMI_BARBER), 71, 0, MotionRegion::LowerBody);
        mtwkSetExtraFlag(scenFindMotionwork(KAMI_BARBER), 13, 0);
        kami.request.timer = (GetMotionFrameCount(KAMI_RAZOR_APPROACH_MOTION) - 70) / 2;
        EVS_LoopCamera(200, {}, {});
        kami.request.state = 3;
        kami.request.nextState = 11;
        kami.request.qteContinuation = 15;
        kami.request.failureState = 16;
        SetShowQteFlagForButtonType(256, static_cast<std::int16_t>(static_cast<std::uint16_t>(kami.request.timer) + 80U), 5);
        return;
    }
    case 11:
        mtwkRequestMotion(scenFindMotionwork(KAMI_BARBER), KAMI_RAZOR_HOLD_MOTION, MotionRegion::LowerBody);
        mtwkSetRegionFlag(scenFindMotionwork(KAMI_BARBER), 71, 0, MotionRegion::LowerBody);
        mtwkSetExtraFlag(scenFindMotionwork(KAMI_BARBER), 13, 0);
        mtwkSetSpeed(scenFindMotionwork(KAMI_BARBER), 1, MotionRegion::LowerBody);
        kami.request.timer = 200;
        kami.request.state = 3;
        kami.request.nextState = 15;
        EVS_LoopCamera(210, {}, {});
        return;
    case 15:
    case 16: {
        const std::uint8_t failed = kami.request.state == 16;
        camCtrlSetFlags();
        ResetCharaFixo(ctrlGetScenarioChara(KAMI_RAZOR));
        kami.request.command = failed ? 4 : 5;
        SetPlayerControlEnabled(0);
        DispatchAuthor();
        kami.request.state = 17;
        kami.request.nextState = failed ? 20 : 18;
        EV_stepSetFlags(failed, EV_GetShenmueFlag(0x1f) != 0 ? 0x1f : 0x37);
        break;
    }
    case 17:
        if (kami.request.command == -1)
            kami.request.state = kami.request.nextState;
        break;
    case 18:
        KAMIRestoreSuccessfulGameplay();
        break;
    case 19:
        SetPlayerControlEnabled(1);
        FinishLoading();
        shenSetClockAndCompassRenderTo(0);
        SetPluralControlFor(ctrlGetScenarioChara(KAMI_PLAYER), 1);
        EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KAMI"), 0);
        HLib::DestroyTask(kami.self);
        break;
    case 20:
        KAMIRestoreFailedGameplay();
        break;
    case 21:
        KAMIFinish();
        break;
    default:
        return;
    }
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void KAMIDispatchRazorRepeat(void) {
    FTBL.SetPlayerControlEnabled(0);
    kami.request.command = 0;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
    kami.request.nextState = 5;
}
#endif

// @verified - p
void KAMIBeginRazorRepeat() {
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
#endif
    FTBL.EV_LoadAudio("0027A000", 1);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetPlayerControlEnabled(0);
    kami.request.savedSkip = FTBL.EV_authSceneCtrl(-12);
    FTBL.EV_authSceneCtrl(-11);
    kami.request.command = 2;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
    kami.request.nextState = 10;
#else
    DisablePluralControl();
    EV_LoadAudio("0027A000", 1);
    EV_spmBeginSampleExecute();
    SetPlayerControlEnabled(0);
    kami.request.savedSkip = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetSkipAuthorEnabled));
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    kami.request.command = 2;
    DispatchAuthor();
    kami.request.state = 17;
    kami.request.nextState = 10;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void KAMIDispatchRazorIntroduction(void) {
    FTBL.SetPlayerControlEnabled(0);
    kami.request.command = 1;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
    kami.request.nextState = 7;
}
#endif

// @verified - p
void KAMIBeginRazorIntroduction() {
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
#endif
    FTBL.EV_LoadAudio("0027A000", 1);
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetPlayerControlEnabled(0);
    kami.request.savedSkip = FTBL.EV_authSceneCtrl(-12);
    FTBL.EV_authSceneCtrl(-11);
    kami.request.command = 3;
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
    kami.request.nextState = 10;
#else
    DisablePluralControl();
    EV_LoadAudio("0027A000", 1);
    EV_spmBeginSampleExecute();
    SetPlayerControlEnabled(0);
    kami.request.savedSkip = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetSkipAuthorEnabled));
    EV_authSceneCtrl(AuthSceneCtrl::DisallowSkipAuthor);
    kami.request.command = 3;
    DispatchAuthor();
    kami.request.state = 17;
    kami.request.nextState = 10;
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void KAMIRestoreAudioCallback(void *data) {
    FTBL.DebugLogToFileRemoved("fade fade\n");
    FTBL.EV_LoadAudio("0027A000", 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_spmBeginSampleExecute(60);
    if (kami.request.savedSkip)
        FTBL.EV_authSceneCtrl(-10);
    else
        FTBL.EV_authSceneCtrl(-11);
#else
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    FTBL.HLib_DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KAMIDispatchSuccess(void) {
    FTBL.camCtrlSetFlags();
    FTBL.ResetScenarioCharacterAttachment(KAMI_RAZOR);
    kami.request.command = 5;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
    kami.request.nextState = 18;
    if (FTBL.EV_GetShenmueFlag(31))
        FTBL.EV_stepSetFlags(31, 0);
    else
        FTBL.EV_stepSetFlags(55, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KAMIDispatchFailure(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (kami.request.savedSkip)
        FTBL.EV_authSceneCtrl(-10);
    else
        FTBL.EV_authSceneCtrl(-11);
#endif
    FTBL.camCtrlSetFlags();
    FTBL.ResetScenarioCharacterAttachment(KAMI_RAZOR);
    kami.request.command = 4;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &kami.request);
    kami.request.state = 17;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    kami.request.nextState = 19;
#else
    kami.request.nextState = 20;
#endif
    if (FTBL.EV_GetShenmueFlag(31))
        FTBL.EV_stepSetFlags(31, 1);
    else
        FTBL.EV_stepSetFlags(55, 1);
}
#endif

// @verified - p
void KAMIRestoreSuccessfulGameplay() {
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 position1 = {217.4f, 104.5f, 175.8f};
#else
    Vector3 position1 = {217.2f, 104.5f, 175.75f};
#endif
    Vector3i rotation1 = {0, 40960, 0};
    Vector3 position2 = {224.5f, 104.5f, 174.9f};
    Vector3i rotation2 = {0, 49152, 0};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (kami.request.savedSkip)
        FTBL.EV_authSceneCtrl(-10);
    else
        FTBL.EV_authSceneCtrl(-11);
#endif
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, 1, 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 1, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(KAMI_PLAYER, 1);
    if (!FTBL.EV_GetPlayerFlag(11, 141)) {
        FTBL.EV_AT_SetPos(KAMI_PLAYER, KAMI_WORLD, &position2);
        FTBL.EV_AT_SetAngY_0(KAMI_PLAYER, KAMI_WORLD, &rotation2, 0);
    } else {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.DebugLogToFileRemoved("BUTOKU LAST ONE!!\n");
#endif
        FTBL.EV_AT_SetPos(KAMI_PLAYER, KAMI_WORLD, &position1);
        FTBL.EV_AT_SetAngY_0(KAMI_PLAYER, KAMI_WORLD, &rotation1, 0);
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KAMI_PLAYER), 0xf002, 0);
#endif
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 13, 0);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_FreeAuthorPak(0, "0027");
    EVT_UTL_FreeNPCChara(characters);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckIsArgEquZero(1, 0);
#endif
    if (!FTBL.EV_GetPlayerFlag(11, 141))
        FTBL.EnterDoorSubscene(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    kami.request.state = 19;
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPlayerControlEnabled(1);
#else
    FTBL.HLib_SetupTaskDelay(30);
    FTBL.EV_NPC_NewLoadSw_0(1);
#endif
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KAMI", 0, 0);
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_DestroyTaskInternal(kami.self);
#endif
#else
    using enum CameraState;
    EV_authSceneCtrl(AuthSceneCtrl::AllowSkipAuthor);
    ResetFaceModels();
    EnablePlayerControllers();
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 141)) {
        EV_AT_SetPos(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{217.1999969482422f, 104.5f, 175.75f});
        EV_AT_SetAngY(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 40960, 0});
    } else {
        EV_AT_SetPos(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{224.5f, 104.5f, 174.89999f});
        EV_AT_SetAngY(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 49152, 0});
    }
    mtwkRequestMotion(scenFindMotionwork(KAMI_PLAYER), 0xf002, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 17, 0);
    mtwkSetRegionFlag(scenFindMotionwork(KAMI_PLAYER), 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 13, 0);
    sbtLoadProgram();
    EV_FreeAuthorPak(0, "0027");
    RetireCharacters();
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 141))
        doorLoadAuthorWithAudio({});
    kami.request.state = 19;
    RevealScene();
    HLib::SetupTaskDelay(30);
    EV_NPC_NewLoadSw(1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void KAMICompleteSuccessfulGameplay(void) {
    FTBL.SetPlayerControlEnabled(1);
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 1);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KAMI", 0, 0);
    FTBL.HLib_DestroyTaskInternal(kami.self);
}
#endif
#endif

// @verified - p
void KAMIRestoreFailedGameplay() {
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 position = {228.7f, 104.5f, 177.8f};
    Vector3i rotation = {0, 10693, 0};
    Vector3 reserved;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (kami.request.savedSkip)
        FTBL.EV_authSceneCtrl(-10);
    else
        FTBL.EV_authSceneCtrl(-11);
#endif
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0, 1, 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(KAMI_BARBER), 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(KAMI_PLAYER), 0xf002, 0);
#endif
    FTBL.EV_AT_SetPos(KAMI_PLAYER, KAMI_WORLD, &position);
    FTBL.EV_AT_SetAngY_0(KAMI_PLAYER, KAMI_WORLD, &rotation, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 17, 0);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 71, 0, 0);
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 13, 0);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 1, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(KAMI_PLAYER, 1);
    FTBL.EV_FreeAuthorPak(0, "0027");
    EVT_UTL_FreeNPCChara(characters);
    FTBL.LoadCutsceneAndSoundProgramForArea();
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 1, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 2, 1);
    FTBL.EV_SetCharaControllerFlags(KAMI_PLAYER, 3, 1);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(KAMI_PLAYER), 6, 0);
    FTBL.EV_SetCharacterAlphaEnabled(KAMI_PLAYER, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckIsArgEquZero(1, 0);
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "KAMI", 0, 0);
    FTBL.EnterDoorSubscene(0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.ExecuteCleanupFuncForAreaWithCachedScene_0(0, 1);
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
    KAMIFinish();
#else
    EV_authSceneCtrl(kami.request.savedSkip != 0 ? AuthSceneCtrl::AllowSkipAuthor : AuthSceneCtrl::DisallowSkipAuthor);
    ResetFaceModels();
    mtwkRequestMotion(scenFindMotionwork(KAMI_PLAYER), 0xf002, MotionRegion::LowerBody);
    EV_AT_SetPos(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes,
        Vector3{std::bit_cast<float>(0x4364b333U), std::bit_cast<float>(0x42d10000U), 177.8f});
    EV_AT_SetAngY(KAMI_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{0, 10693, 0});
    mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 17, 0);
    mtwkSetRegionFlag(scenFindMotionwork(KAMI_PLAYER), 71, 0, MotionRegion::LowerBody);
    mtwkSetExtraFlag(scenFindMotionwork(KAMI_PLAYER), 13, 0);
    EnablePlayerControllers();
    EV_FreeAuthorPak(0, "0027");
    RetireCharacters();
    sbtLoadProgram();
    EnablePlayerControllers();
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("KAMI"), 0);
    doorLoadAuthorWithAudio({});
    EV_NPC_NewLoadSw(1);
    KAMIFinish();
#endif
}

// @verified - p
void KAMIFinish() {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.ST_LoadTitleFade();
    FTBL.SetPlayerControlEnabled(1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.FinishLoading();
    FTBL.SetRenderClockAndCompassTo(0);
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KAMI_PLAYER), 1);
#endif
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.HLib_DestroyTaskInternal(kami.self);
#else
    using enum CameraState;
    RevealScene();
    ST_LoadTitleFade();
    SetPlayerControlEnabled(1);
    FinishLoading();
    shenSetClockAndCompassRenderTo(0);
    SetPluralControlFor(ctrlGetScenarioChara(KAMI_PLAYER), 1);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
    HLib::DestroyTask(kami.self);
#endif
}

#if !defined(SHENMUE_EVENT_OVERLAY)
const ScriptAreaDefinition areaKAMIScriptDefinition{.areaId = AREA_KAMI, .field04 = 0, .init = AreaKAMIInit, .main = AreaKAMIMain};
} // namespace shenmue::s2::areas
#endif
