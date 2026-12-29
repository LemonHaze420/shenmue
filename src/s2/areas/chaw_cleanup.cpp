#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/duck_race.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/sound_program.hpp"
#include "s2/ui.hpp"
#include <cstring>
namespace shenmue::s2 {
namespace {

std::uint32_t chawDuckReplayAlignment;
shen_name ReadCleanupPlacementCharacter(std::int32_t index) {
    if (index < 22)
        return chawPlacements[index].character;
    if (index == 22)
        return chawMapProp;
    if (index == 23)
        return shen_name{static_cast<std::uint32_t>(duckRaceRuntime.finishTicks[5])};
    if (index == 24)
        return shen_name{chawDuckReplayAlignment};
    std::uint32_t word;
    const std::ptrdiff_t offset = static_cast<std::ptrdiff_t>(index) * 32 - 772;
    std::memcpy(&word, reinterpret_cast<const std::byte *>(duckRaceRuntime.replay.data()) + offset, sizeof(word));
    return shen_name{word};
}
} // namespace

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawCleanup(ChawEventWork *work, int restoreMedia) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    DateTime date;
#endif
    int cup;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime(&date);
    if (work->advanceTime)
        FTBL.npcAdvanceTime(date.hour, date.minute);
#endif
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(CHAW_RYO), 0xf003, 0);
    FTBL.scenCvsCtrlFree(0);
    FTBL.EV_FreeAuthorPak(0, "0038");
    FTBL.ctrlStopSubtitles();
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
    FTBL.CheckHelpIcon(0, 0, 0);
    ChawStoreSign(work);
    if (restoreMedia) {
        FTBL.EV_LoadCutsceneFromCurrentScene(work->savedBgm);
        FTBL.EV_LoadAudio(work->savedSbt, work->savedAudioScene);
        FTBL.EV_spmBeginSampleExecute(0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
    if (work->entry == 15 && (unsigned)work->progression <= 1) {
        Vector3 position;
        FTBL.GetCharaPosition(CHAW_RYO, -1, &position, 0);
        position.x -= 0.6f;
        position.z += 0.3f;
        FTBL.EV_AT_SetPos(CHAW_RYO, 0x38000000, &position);
    }
    if (work->entry == 9 && (unsigned)work->progression <= 1) {
        Vector3 position;
        FTBL.GetCharaPosition(CHAW_RYO, -1, &position, 0);
        position.z += 0.3f;
        FTBL.EV_AT_SetPos(CHAW_RYO, 0x38000000, &position);
#endif
    }
    FTBL.AT_SetLocalBaseChara(CHAW_RYO, -1);
    FTBL.AT_SetLocalBaseChara(0x31646e68, -1);
    FTBL.EV_ToggleCharacterFlag(0x31646e68);
    FTBL.EV_DisableCharacterDisplay(0x31646e68);
    cup = 0;
    {
        while (1) {
            shen_name name = work->cups[cup];
            int index = work->entry;
            if (index != 21) {
                shen_name original;
                if (g_actNumber != 2)
                    index = *(volatile int *)&work->entry + 16;
                original = chawPlacements[index].character + (cup << 24);
                if (FTBL.DoesScenarioCharacterExist(original)) {
                    Vector3 position;
                    FTBL.GetCharaPosition(name, -1, &position, 0x40000000);
                    FTBL.EV_AT_SetPos(original, 0x78000000, &position);
                    FTBL.EV_EnableCharacterDisplay(original);
                }
            }
            FTBL.AT_SetLocalBaseChara(name, -1);
            FTBL.SetScenarioCharacterKillMode(name, 1);
            ++cup;
            if (cup > 3)
                break;
        }
    }
    FTBL.SetScenarioCharacterKillMode(0x45534142, 1);
    if (work->lectureLoaded)
        EVT_UTL_FreeNPCChara(chawLectureCharacters);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetPlayerFlag(12, 0x3fd, 0);
    FTBL.SetRenderClockAndCompassTo(0);
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "CHAWAN", 0, 0);
    FTBL.EV_HLKillOtherHierarchyTask(work->task);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDebugUnregister(3);
#endif
    FTBL.SetRefBoardParamsForCharaById(CHAW_RYO, 1);
    do {
        FTBL.EV_SetCharaControllerFlags(CHAW_RYO, 2, 1);
        FTBL.EV_SetCharaControllerFlags(CHAW_RYO, 3, 1);
    } while (0);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.SetPlayerControlEnabled(1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.FinishLoading();
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
}
#else
void ChawCleanup(ChawEventWork *work, bool restoreMedia) {
    using enum CameraState;
    DateTime date;
    shenGetCurrentDateTime(date);
    if (work->advanceTime)
        npcAdvanceTime(date.hour, date.minute);
    mtwkRequestMotion(scenFindMotionwork(CHAW_RYO), 0xf003, MotionRegion::LowerBody);
    scenCvsCtrlFree(nullptr);
    EV_FreeAuthorPak(0, "0038");
    ctrlStopSubtitles();
    EV_EventSetUpHelpIcon_0(0, 0);
    CheckHelpIcon(0, 0, CheckHelpIconOp::Set);
    ChawStoreSign(work);
    if (restoreMedia) {
        EV_LoadCutsceneFromCurrentScene(work->savedBgm);
        EV_LoadAudio(work->savedSbt, work->savedAudioScene);
        EV_spmBeginSampleExecute();
    }
    if (work->entry == 15 && static_cast<std::uint32_t>(work->progression) <= 1) {
        Vector3 position;
        EV_GetCharaPosition(CHAW_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
        position.x -= 0.6f;
        position.z += 0.3f;
        EV_AT_SetPos(CHAW_RYO, EventTransformFlags::AllAxes, position);
    }
    if (work->entry == 9 && static_cast<std::uint32_t>(work->progression) <= 1) {
        Vector3 position;
        EV_GetCharaPosition(CHAW_RYO, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
        position.z += 0.3f;
        EV_AT_SetPos(CHAW_RYO, EventTransformFlags::AllAxes, position);
    }
    AT_SetLocalBaseChara(CHAW_RYO, CHAW_INVALID);
    AT_SetLocalBaseChara(CHAW_HAND, CHAW_INVALID);
    EV_ToggleCharacterFlag(CHAW_HAND);
    EV_DisableCharacterDisplay(CHAW_HAND);
    for (std::int32_t cup = 0; cup < 4; ++cup) {
        const shen_name name = work->cups[cup];
        if (work->entry != 21) {
            const std::int32_t index = work->entry + (g_actNumber != 2 ? 16 : 0);
            const shen_name original{ReadCleanupPlacementCharacter(index).name + (static_cast<std::uint32_t>(cup) << 24)};
            if (DoesScenarioCharacterExist(original)) {
                Vector3 position;
                EV_GetCharaPosition(name, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
                EV_AT_SetPos(original, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
                EV_EnableCharacterDisplay(original);
            }
        }
        AT_SetLocalBaseChara(name, CHAW_INVALID);
        SetCharaKill(name, 1);
    }
    SetCharaKill(CHAW_BASE, 1);
    if (work->lectureLoaded)
        for (const shen_name *name = CHAW_LECTURE_CHARACTERS; name->name != CHAW_INVALID.name; ++name)
            if (DoesScenarioCharacterExist(*name)) {
                EV_npcLockUnlock(*name);
                EV_npcFree(*name);
            }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1021, 0);
    shenSetClockAndCompassRenderTo(0);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Free, reinterpret_cast<std::uintptr_t>("CHAWAN"), 0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_SetRefBoardParamsFor(CHAW_RYO, 1);
    EV_SetCharaControllerFlags(CHAW_RYO, 2, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(CHAW_RYO, 3, NpcCharacterControllerState::Enabled);
    camCtrlSetState(Init);
    camCtrlSetFovTransitionTo(true);
    SetPlayerControlEnabled(1);
    FinishLoading();
    EV_NPC_NewLoadSw(1);
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
