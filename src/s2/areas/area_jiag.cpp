#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/areas/common/et_abort.h"
void JiagAbort(void *data);
#endif
#define JIAG_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define KEK SHEN_NAME4('K', 'E', 'K', '_')
#define RIK SHEN_NAME4('R', 'I', 'K', '_')
#define KHO SHEN_NAME4('K', 'H', 'O', '_')
#define III SHEN_NAME4('I', 'I', 'I', '_')
#define VUN SHEN_NAME4('V', 'U', 'N', '_')
#define RNT SHEN_NAME4('R', 'N', 'T', '_')
#define IKO SHEN_NAME4('I', 'K', 'O', '_')
static int battleWon, jiagReserved;
static HLibTask *eventTask;
static char savedBgm[16], savedSbt[16];
static int savedSoundProgramIndex;
static unsigned int battleWaitFrames;
static shen_name JIAG_CHARACTERS[] = {KEK, RIK, KHO, III, VUN, RNT, IKO, 0xffffffff};
static Vector3 jiagReturnPosition = {67.419998f, 102.480003f, 300.25f};
static Vector3i jiagReturnRotation = {0, 6342, 0};
void JIAGPrepareEvent(void);
void JIAGReleaseEvent(void);
void JIAGPositionBattleCharacters(void);
void JIAGPlayPreAuthorCallback(void *);
void JIAGWaitPreAuthorCallback(void *);
void JIAGStartBattleCallback(void *);
void JIAGWaitBattleCallback(void *);
void JIAGPlayWinAuthorCallback(void *);
void JIAGRetryCallback(void *);
void JIAGRetryReturnCallback(void *);
void JIAGWaitWinAuthorCallback(void *);
void JIAGFinishCallback(void *);
#define JIAG_START_AUTHOR SHEN_NAME4('S', 'T', 'R', 'T')
#define JIAG_WIN_AUTHOR SHEN_NAME4('W', 'I', 'N', '_')
#else
#include "s2/areas/area_jiag.hpp"
#include "s2/pak.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fight.hpp"
#include "s2/fight_stage.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/load_title.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pause.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/sound_program.hpp"
#include <array>
#include <cstring>
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
std::int32_t battleWon;
HLib::Task *eventTask;
std::int64_t savedSoundProgramIndex;
std::array<char, 16> savedBgm, savedSbt;
DateTime savedDate;
std::uint32_t battleWaitFrames;
struct BattlePlacement {
    shen_name character;
    float yaw;
    std::uint32_t motion;
    std::int32_t resetMotionRegion;
};
static_assert(sizeof(BattlePlacement) == 16);
constexpr BattlePlacement battlePlacements[5]{
#include "jiag_placements.inc"
};
constexpr shen_name battleOpponents[4]{JIAG_CHARACTERS[1], JIAG_CHARACTERS[2], JIAG_CHARACTERS[3], JIAG_CHARACTERS[4]};
constexpr std::uint8_t battleStyles[4]{3, 4, 5, 3};
constexpr shen_name inactiveCharacters[3]{JIAG_CHARACTERS[5], JIAG_CHARACTERS[6], JIAG_CHARACTERS[0]};
constexpr shen_name retiredOpponents[6]{JIAG_CHARACTERS[1], JIAG_CHARACTERS[2], JIAG_CHARACTERS[3], JIAG_CHARACTERS[4], JIAG_CHARACTERS[5], JIAG_CHARACTERS[6]};
void EnableNightPluralControl() {
    if (!EV_GetShenmueFlag(0xff))
        return;
    SetPluralControlFor(ctrlGetScenarioChara(JIAG_PLAYER), 1);
    for (const shen_name character : JIAG_CHARACTERS) {
        if (character.name == JIAG_INVALID.name)
            break;
        SetPluralControlFor(ctrlGetScenarioChara(character), 1);
    }
}
void DebugJiagEntry() {}
} // namespace
// @verified - p
void AreaJIAGInit() {
    battleWon = 0;
    eventTask = nullptr;
    savedSoundProgramIndex = 0;
    savedBgm.fill(0);
    savedSbt.fill(0);
    battleWaitFrames = 0;
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) AreaMain(int parameter)
#else
void AreaJIAGMain(std::uintptr_t)
#endif
{
    JIAGPrepareEvent();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "JIAGEYA", 0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    eventTask = FTBL.HLib_EnqueueTaskWithoutParameter(JIAGPlayPreAuthorCallback, 4, 11, SHEN_NAME4('m', 'a', 'i', 'n'));
    EVT_UTL_SaveDateTime();
    Queue_EVT_UTL_LoadNPCChara_3(JIAG_CHARACTERS, eventTask);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    QueueEventAbort(3, JiagAbort, 0, 18000);
#endif
#else
    eventTask = HLib::EnqueueTaskWithoutParameter(JIAGPlayPreAuthorCallback, 4, 0x0b, static_cast<std::int32_t>(JIAG_TASK.name));
    shenGetCurrentDateTime(savedDate);
    AssignAreaNpcLoadContext(JIAG_CHARACTERS, eventTask);
    g_usingCustomAuthorCharacterList = 0;
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    if (eventTask)
        HLib::SetupTimedTask(eventTask, 0);
    HLib::EnqueueTaskWithoutParameter(EVT_UTL_LoadNPCChara_Callback_2, 6, 0x0b, static_cast<std::int32_t>(JIAG_LOAD_TASK.name));
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void JIAGPrepareEvent() {
    FTBL.SetPlayerControlEnabled(0);
    mtwkRequestMotion(scenFindMotionwork(JIAG_PLAYER), 0xf003, MotionRegion::LowerBody);
    battleWon = 1;
    eventTask = nullptr;
    savedSoundProgramIndex = GetSelectedSoundSceneIndex();
    std::memcpy(savedBgm.data(), GetCurrentBgm(), savedBgm.size());
    std::memcpy(savedSbt.data(), shenGetCurrentSbt(), savedSbt.size());
    FTBL.EV_LoadCutsceneFromCurrentScene("0030A000");
    FTBL.EV_FreeAuthorPak(1, "0030");
    DebugJiagEntry();
    SetScenarioFollowCharacter({});
    ReleaseNpcScriptRouteOwner();
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGPlayPreAuthorCallback(void *data)
#else
void JIAGPlayPreAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SetEventAbortFlags(3, 4);
    FTBL.EV_LoadAudio("0030A000", 0);
    FTBL.EV_spmBeginSampleExecute(0);
#endif
#endif
    FTBL.EV_authSceneCtrl(JIAG_START_AUTHOR);
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.camCtrlSetFarDistance(50.0f);
#endif
#else
    camCtrlSetFarDistance(50.0f);
#endif
    FTBL.HLib_SetCurrentTaskTo(JIAGWaitPreAuthorCallback);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGWaitPreAuthorCallback(void *data)
#else
void JIAGWaitPreAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int total, current;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetShenmueFlag(255)) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KEK), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RIK), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KHO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(III), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(VUN), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RNT), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(IKO), 1);
    }
#endif
    total = FTBL.EV_authSceneCtrl(-5);
    current = FTBL.EV_authSceneCtrl(-6);
    if (total - current == 30)
#else
    EnableNightPluralControl();
    const std::int32_t frame = EV_authSceneCtrl(AuthSceneCtrl::GetCurrentFrame);
    if (EV_authSceneCtrl(AuthSceneCtrl::GetFramesRemaining) - frame == 30)
#endif
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (!FTBL.EV_authSceneCtrl(-1)) {
        FTBL.SetScreenFilmFade(0, 255, 0, 0, 0, 255, 0, 0, 0);
        JIAGPositionBattleCharacters();
        FTBL.HLib_SetCurrentTaskTo(JIAGStartBattleCallback);
    }
}
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void JIAGPositionBattleCharacters() {
    for (const BattlePlacement &placement : battlePlacements) {
        mtwkRequestMotion(scenFindMotionwork(placement.character), placement.motion, MotionRegion::LowerBody);
        if (placement.resetMotionRegion)
            mtwkSetRegionFlag(scenFindMotionwork(placement.character), 69, 0, MotionRegion::LowerBody);
        const std::uint16_t yaw = static_cast<std::uint16_t>(static_cast<std::int32_t>((placement.yaw * 8192.0f) / 45.0f));
        EV_AT_SetAngY(placement.character, EventTransformFlags::AllAxes, Vector3i{0, yaw, 0});
    }
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGStartBattleCallback(void *data)
#else
void JIAGStartBattleCallback(void *)
#endif
{
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.EV_LoadAudio("0030A000", 1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EVS_LoopCamera(0, JIAG_PLAYER, JIAG_PLAYER);
    FTBL.shenStartFGST(10, 10, 0, 0);
    FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 0, 0, 0, 0, 0);
    FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(RIK), 0, 1, 1, 120, 3);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(RIK), 0, 0x400000, 128);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(RIK), 0, 0x200000, 2048);
    FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(KHO), 0, 1, 1, 120, 4);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(KHO), 0, 0x400000, 128);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(KHO), 0, 0x200000, 2048);
    FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(III), 0, 1, 1, 120, 5);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(III), 0, 0x400000, 128);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(III), 0, 0x200000, 2048);
    FTBL.shenInitFightData(FTBL.ctrlGetCharaByName(VUN), 0, 1, 1, 120, 3);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(VUN), 0, 0x400000, 128);
    FTBL.j_vfUpdateFlagsFor(FTBL.ctrlGetCharaByName(VUN), 0, 0x200000, 2048);
    FTBL.EV_DisableCharacterDisplay(RNT);
    FTBL.EV_DisableCharacterDisplay(IKO);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_DisableCharacterDisplay(KEK);
#endif

    FTBL.EV_ToggleCharacterFlag(RNT);
    FTBL.EV_ToggleCharacterFlag(IKO);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_ToggleCharacterFlag(KEK);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 1);
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.vfCopyPosFromEntity(0, 0, 78.0f, 296.0f, 8.5f);
#else
    FTBL.vfCopyPosFromEntity(0, 0, 78.300003f, 296.200012f, 8.0f);
#endif
    FTBL.EV_vfBattleUtil(3, 0x100, 1);
    FTBL.EV_vfBattleUtil(3, 0x4000, 1);
    FTBL.EV_vfBattleUtil(1, 2, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_vfBattleUtil(3, 0x800, 1);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_vfBattleUtil(3, 0x80000, 1);
#endif

    FTBL.vfmQueueFightStart(6, 2, 1.0f, 1, -1);
#else
    EVS_LoopCamera(0, JIAG_PLAYER, JIAG_PLAYER);
    shenStartFGST(10, 10, 0, 0);
    shenInitFightData(ctrlGetScenarioChara(JIAG_PLAYER), nullptr, 0, 0, 0, 0);
    for (std::size_t index = 0; index < 4; ++index) {
        shenInitFightData(ctrlGetScenarioChara(battleOpponents[index]), nullptr, 1, 1, 120, battleStyles[index]);
        vfUpdateFlagsFor(ctrlGetScenarioChara(battleOpponents[index]), 0, 0x400000, 128);
        vfUpdateFlagsFor(ctrlGetScenarioChara(battleOpponents[index]), 0, 0x200000, 2048);
    }
    for (const shen_name character : inactiveCharacters)
        FTBL.EV_DisableCharacterDisplay(character);
    for (const shen_name character : inactiveCharacters)
        EV_ToggleCharacterFlag(character);
    SetPluralControlFor(ctrlGetScenarioChara(JIAG_PLAYER), 1);
    vfCopyPosFromEntity(0, nullptr, 78.30000305175781f, 296.20001220703125f, 8.0f);
    EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x100}, 1);
    EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x4000}, 1);
    EV_vfBattleUtil(FightBattleUtilOp::FightModeFlags, shen_name{2}, 1);
    EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x800}, 1);
    EV_vfBattleUtil(FightBattleUtilOp::StageBattleFlags, shen_name{0x80000}, 1);
    vfmQueueFightStart(6, 2, 1.0f, 1, -1);
#endif
    FTBL.HLib_SetCurrentTaskTo(JIAGWaitBattleCallback);
    battleWaitFrames = 0;
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGWaitBattleCallback(void *data)
#else
void JIAGWaitBattleCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    battleWaitFrames++;
    if (!FTBL.IsFightActive()) {
        FTBL.EV_LoadAudio("0030A000", 2);
        FTBL.EV_SetCharaControllerFlags(RIK, 2, 0);
        FTBL.EV_SetCharaControllerFlags(RIK, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(KHO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(KHO, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(III, 2, 0);
        FTBL.EV_SetCharaControllerFlags(III, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(VUN, 2, 0);
        FTBL.EV_SetCharaControllerFlags(VUN, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(RNT, 2, 0);
        FTBL.EV_SetCharaControllerFlags(RNT, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(IKO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(IKO, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharacterAlphaEnabled(RIK, 0);
        FTBL.EV_SetCharacterAlphaEnabled(KHO, 0);
        FTBL.EV_SetCharacterAlphaEnabled(III, 0);
        FTBL.EV_SetCharacterAlphaEnabled(VUN, 0);
        FTBL.EV_SetCharacterAlphaEnabled(RNT, 0);
        FTBL.EV_SetCharacterAlphaEnabled(IKO, 0);
        SHENMUE_EVENT_BOUNDARY();
        if (FTBL.GetBtlStatus(FTBL.ctrlGetCharaByName(JIAG_PLAYER)) == 3) {
            battleWon = 1;
            FTBL.HLib_SetCurrentTaskTo(JIAGPlayWinAuthorCallback);
        } else {
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.spmFadeOut(0);
#endif
            battleWon = 0;
            FTBL.HLib_SetCurrentTaskTo(JIAGRetryCallback);
        }
#else
    ++battleWaitFrames;
    if (IsFightActive())
        return;
    FTBL.EV_LoadAudio("0030A000", 2);
    for (const shen_name character : retiredOpponents) {
        EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    for (const shen_name character : retiredOpponents)
        EV_SetCharacterAlphaEnabled(character, false);
    if (GetBtlStatus(ctrlGetScenarioChara(JIAG_PLAYER)) == 3) {
        battleWon = 1;
        FTBL.HLib_SetCurrentTaskTo(JIAGPlayWinAuthorCallback);
    } else {
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        spmFadeOut();
        battleWon = 0;
        FTBL.HLib_SetCurrentTaskTo(JIAGRetryCallback);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGPlayWinAuthorCallback(void *data)
#else
void JIAGPlayWinAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnableCharacterDisplay(RNT);
    FTBL.EV_EnableCharacterDisplay(IKO);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(KEK);
#endif

    FTBL.EV_EnsureCharacterDraw(RNT);
    FTBL.EV_EnsureCharacterDraw(IKO);

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnsureCharacterDraw(KEK);
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 0);
#endif
#else
    for (const shen_name character : inactiveCharacters)
        FTBL.EV_EnableCharacterDisplay(character);
    for (const shen_name character : inactiveCharacters)
        FTBL.EV_EnsureCharacterDraw(character);
    SetPluralControlFor(ctrlGetScenarioChara(JIAG_PLAYER), 0);
#endif
    FTBL.EV_authSceneCtrl(JIAG_WIN_AUTHOR);
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.camCtrlSetFarDistance(40.0f);
#endif
#else
    camCtrlSetFarDistance(40.0f);
#endif
    FTBL.HLib_SetCurrentTaskTo(JIAGWaitWinAuthorCallback);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGRetryCallback(void *data)
#else
void JIAGRetryCallback(void *)
#endif
{
    if (!FTBL.filmCheckFadeTrackColour()) {
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_EnableCharacterDisplay(RNT);
        FTBL.EV_EnableCharacterDisplay(IKO);
        FTBL.EV_EnsureCharacterDraw(RNT);
        FTBL.EV_EnsureCharacterDraw(IKO);
        EVT_UTL_RestoreDateTime();
        FTBL.EV_authSceneCtrl(-16);
        FTBL.HLib_SetCurrentTaskTo(JIAGPlayPreAuthorCallback);
#else
        FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('R', 'T', 'R', '2'));
        FTBL.HLib_SetCurrentTaskTo(JIAGRetryReturnCallback);
        FTBL.HLib_SetupTaskDelay(120);
#endif
#else
        Queue_ST_LoadTitleFadeIn(JIAG_RETRY_TITLE);
        FTBL.HLib_SetCurrentTaskTo(JIAGRetryReturnCallback);
        FTBL.HLib_SetupTaskDelay(120);
#endif
    }
}
#if !defined(SHENMUE_EVENT_OVERLAY) || !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGRetryReturnCallback(void *data)
#else
void JIAGRetryReturnCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_EnableCharacterDisplay(KEK);
    FTBL.EV_EnableCharacterDisplay(RNT);
    FTBL.EV_EnableCharacterDisplay(IKO);
    FTBL.EV_EnsureCharacterDraw(KEK);
    FTBL.EV_EnsureCharacterDraw(RNT);
    FTBL.EV_EnsureCharacterDraw(IKO);
    FTBL.ST_LoadTitleFade();
    EVT_UTL_RestoreDateTime();
#else
    FTBL.EV_EnableCharacterDisplay(JIAG_CHARACTERS[0]);
    FTBL.EV_EnableCharacterDisplay(JIAG_CHARACTERS[5]);
    FTBL.EV_EnableCharacterDisplay(JIAG_CHARACTERS[6]);
    FTBL.EV_EnsureCharacterDraw(JIAG_CHARACTERS[0]);
    FTBL.EV_EnsureCharacterDraw(JIAG_CHARACTERS[5]);
    FTBL.EV_EnsureCharacterDraw(JIAG_CHARACTERS[6]);
    ST_LoadTitleFade();
    SetCurrentDateTimeTo(savedDate);
#endif
    FTBL.EV_authSceneCtrl(-16);
    FTBL.HLib_SetCurrentTaskTo(JIAGPlayPreAuthorCallback);
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGWaitWinAuthorCallback(void *data)
#else
void JIAGWaitWinAuthorCallback(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetShenmueFlag(255)) {
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KEK), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RIK), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(KHO), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(III), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(VUN), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(RNT), 1);
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(IKO), 1);
    }
#endif
#else
    EnableNightPluralControl();
#endif
    if (!FTBL.EV_authSceneCtrl(-1)) {
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetPluralControlFor(FTBL.ctrlGetCharaByName(JIAG_PLAYER), 0);
#endif
#else
        SetPluralControlFor(ctrlGetScenarioChara(JIAG_PLAYER), 0);
#endif
        FTBL.HLib_SetCurrentTaskTo(JIAGFinishCallback);
    }
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGFinishCallback(void *data)
#else
void JIAGFinishCallback(void *)
#endif
{
    if (!FTBL.filmCheckFadeTrackColour())
        JIAGReleaseEvent();
}
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGPrepareEvent(void) {
    char *source;
    int i;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(JIAG_PLAYER), 0xf003, 0);
    eventTask = 0;
    battleWon = 1;
    jiagReserved = 0;
    {
        int *index = &savedSoundProgramIndex;
        *index = FTBL.GetSelectedSoundSceneIndex();
        SHENMUE_EVENT_OPAQUE(index);
    }
    source = (char *)FTBL.GetCurrentBgm();
    for (i = 0; i < 16; i++)
        savedBgm[i] = source[i];
    source = (char *)FTBL.shenGetCurrentSbt();
    for (i = 0; i < 16; i++)
        savedSbt[i] = source[i];
    FTBL.EV_LoadCutsceneFromCurrentScene("0030A000");
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_LoadAudio("0030A000", 0);
#endif
    FTBL.EV_FreeAuthorPak(1, "0030");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetLoadingBusy();
    FTBL.SetScenarioFollowCharacter(0);
    FTBL.EventFunction870(0);
#endif
}
#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGReleaseEvent(void)
#else
void JIAGReleaseEvent()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.FinishLoading();
#endif
    EVT_UTL_FreeNPCChara(JIAG_CHARACTERS);
#else
    using enum CameraState;
    FinishLoading();
    for (const shen_name character : JIAG_CHARACTERS) {
        if (character.name == JIAG_INVALID.name)
            break;
        if (ctrlGetScenarioChara(character)) {
            EV_npcLockUnlock(character);
            EV_npcFree(character);
        }
    }
#endif
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "JIAGEYA", 0, 0);
    FTBL.EV_FreeAuthorPak(0, "0030");
#if defined(SHENMUE_EVENT_OVERLAY)
    if (battleWon)
        FTBL.EV_stepSetFlags(35, 0);
    else
        FTBL.EV_stepSetFlags(35, 1);
#else
    EV_stepSetFlags(battleWon == 0, 0x23);
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_AT_SetPos(JIAG_PLAYER, 0x78000000, &jiagReturnPosition);
    FTBL.EV_AT_SetAngY_0(JIAG_PLAYER, 0x38000000, &jiagReturnRotation, 0);
#else
    EV_AT_SetPos(JIAG_PLAYER, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3{67.41999816894531f, 102.4800033569336f, 300.25f});
    EV_AT_SetAngY(JIAG_PLAYER, EventTransformFlags::AllAxes, Vector3i{0, 6342, 0});
#endif
    FTBL.SetPlayerControlEnabled(1);
    FTBL.camCtrlSetState(0);
    FTBL.camCtrlSetFovTransitionTo(1);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_LoadCutsceneFromCurrentScene(savedBgm);
    FTBL.EV_LoadAudio(savedSbt, savedSoundProgramIndex);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.spmFadeOut(0);
#else
    FTBL.EV_spmBeginSampleExecute(0);
#endif
    FTBL.EV_HLKillOtherHierarchyTask(eventTask);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    CancelEventAbort(3);
#endif
#else
    FTBL.EV_LoadCutsceneFromCurrentScene(savedBgm.data());
    FTBL.EV_LoadAudio(savedSbt.data(), savedSoundProgramIndex);
    EV_spmBeginSampleExecute();
    CleanupMapControlCharacters();
    HLib::EV_HLKillOtherHierarchyTask(eventTask);
#endif
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void JiagAbort(void *data) {
    JIAGReleaseEvent();
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void JIAGPositionBattleCharacters(void) {
    Vector3i rotation = {0, 0, 0};
    struct BattlePlacement {
        shen_name name;
        float yaw;
        unsigned int motion;
        int reset;
    };
    struct BattlePlacement placements[] = {
#include "s2/areas/jiag_placements.inc"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ,
        {RNT, 50.9000015f, 3640, 1},
        {IKO, 85.5f, 3644, 1}
#endif
    };
    int i;
    for (i = 0; i < (int)(sizeof(placements) / sizeof(placements[0])); i++) {
        struct BattlePlacement *placement = &placements[i];
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(placement->name), placement->motion, 0);
        if (placement->reset)
            FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(placement->name), 69, 0, 0);
        rotation.y = (int)((placement->yaw * 8192) / 45) & 65535;
        FTBL.EV_AT_SetAngY_0(placement->name, 0x38000000, &rotation, 0);
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

const ScriptAreaDefinition areaJIAGScriptDefinition{.areaId = AREA_JIAG, .field04 = 0, .init = AreaJIAGInit, .main = AreaJIAGMain};
} // namespace shenmue::s2::areas

#endif
