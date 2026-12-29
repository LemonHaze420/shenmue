#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/area_jukebox.hpp"
void AreaCleanup(int afternoon);
void WES1CleanupNullsub(int afternoon);
void WES1MainloopCallback(void *taskData);
void WES1CheckAuthor(void);
enum { WES1_JUKEBOX_TASK = SHEN_NAME4('j', 'u', 'k', 'b') };
#else
#include "s2/areas/area_wes1.hpp"
#include "s2/areas/area_jukebox.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"

#endif
#include "s2/events/event_api.h"

#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
inline constexpr shen_name WES1_JUKEBOX_TASK{SHEN_NAME(jukb)};

void WES1MainloopCallback(void *) {
    if (!ryoNotBusy())
        return;
    std::uint64_t authorParameter = 0x1b00000000ULL;
    if (shenGetMinutesUntilNextFrameMinute())
        return;
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1809))
        return;
    if (EV_pakUtils(PakCategory::Package, PakPackageOp::IsLoaded, reinterpret_cast<std::uintptr_t>("KHIN"), 0))
        return;
    SetPlayerControlEnabled(0);
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    const char *const directory = Filepath_Gen(FilepathGenMode::PackDirectory);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(directory), reinterpret_cast<std::uintptr_t>("KHIN"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    EV_pakUtils(PakCategory::Task, PakTaskOp::LoadNamed, reinterpret_cast<std::uintptr_t>("KHIN"), 0);
    ExecuteCurrAreaMainFunc("KHIN.EV3", reinterpret_cast<std::uintptr_t>(&authorParameter));
}
} // namespace

void AreaWES1Init() {
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
#endif
#else
void AreaWES1Main(std::uint32_t) {
#endif
    FTBL.HLib_EnqueueTaskWithoutParameter(WES1MainloopCallback, 4, 0x0b, AREA_JUKEBOX_TASK_TOKEN);
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(255))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    (void)EV_GetShenmueFlag(0xff);
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.SetObjectFlagByIndex(2, 0);
#endif
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x0c, 0);
    FTBL.AssignLightParams(1, 1);
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(0);
    FTBL.SetupLightConfig();
    (void)FTBL.CheckIsArgEquZero(1, 1);
    FTBL.EV_setHoldStatesFlags(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.DebugLogToFileRemoved("----- PlayerSleepModeOFF -----\n");
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, WES1_JUKEBOX_TASK);
#else
    HLib::EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, static_cast<std::int32_t>(WES1_JUKEBOX_TASK.name));
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon)
{
    WES1CleanupNullsub(afternoon);
}

void WES1CleanupNullsub(int afternoon)
{
}

void WES1MainloopCallback(void *taskData)
{
    if (FTBL.ryoNotBusy())
        WES1CheckAuthor();
}

void WES1CheckAuthor(void)
{
    struct {int mode, author;} authorParameter;
    authorParameter.mode=0;authorParameter.author=27;
    if (FTBL.shenGetMinutesUntilNextFrameMinute())
        return;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (!FTBL.EV_GetPlayerFlag(11, 1809))
        return;
#endif
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, "KHIN", 0, 0))
        return;
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (int)"KHIN", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "KHIN", 0, 0);
    FTBL.ExecuteCurrAreaMainFunc("KHIN.EV3", &authorParameter);
}
#else
void AreaWES1Cleanup(std::int32_t, std::uint32_t) {
}

const GameplayAreaDefinition areaWES1GameplayDefinition{
    .areaId = SHEN_NAME(WES1),
    .padding04 = 0,
    .init = &AreaWES1Init,
    .main = &AreaWES1Main,
    .cleanup = &AreaWES1Cleanup,
};

} // namespace shenmue::s2::areas

#endif
