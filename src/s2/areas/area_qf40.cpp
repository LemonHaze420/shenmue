#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
int qf40HurryFrames __attribute__((section(".bss")));
int qf40BattleState __attribute__((section(".bss")));
enum { QF40_JOY=SHEN_NAME4('J','O','P','_'), QF40_DOOR=SHEN_NAME4('R','3','4','2') };
void AreaCleanup(int afternoon);
void QF40LoadAudio(int afternoon);
void QF40MainloopNullsub(void *taskData);
void QF40CheckHurryCallback(void *taskData);
void QF40HurryWaitCallback(void *taskData);
void QF40HurryStartCallback(void *taskData);
void QF40StartStairAuthorCallback(void *taskData);
#else
#include "s2/areas/area_qf40.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/fog.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/scene_data.hpp"
#include "s2/screen_film.hpp"

#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
std::int32_t qf40HurryFrames{};
std::int32_t qf40BattleState{};
namespace {
void QF40MainloopNullsub(void *);
void QF40CheckHurryCallback(void *);
void QF40HurryWaitCallback(void *);
void QF40HurryStartCallback(void *);
void QF40StartStairAuthorCallback(void *);
}
void AreaQF40Init() {
    qf40HurryFrames = 0;
    qf40BattleState = 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#else
void AreaQF40Main(std::uint32_t) {
#endif
    FTBL.SetMapControlStatusFlag(0, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    (void)EV_GetShenmueFlag(0xff);
    AreaQF40Cleanup(0, 0);
#endif
    FTBL.HLib_EnqueueTaskWithoutParameter(QF40MainloopNullsub, 4, 0x0b, TASK_EVNT);
    qf40BattleState = 0;
    FTBL.HLib_EnqueueTaskWithoutParameter(QF40CheckHurryCallback, 4, 0x0b, TASK_EVNT);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaQF40Cleanup(std::int32_t, std::uint32_t) {
#endif
    FTBL.EV_SetWeatherInstruction(0x0f, 0);
    FTBL.EV_SetWeatherInstruction(0x780, 0);
    FTBL.EV_SetWeatherInstruction(0x1800, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.FreeWAIR();
    FTBL.UpdateWeatherForMinute(1, 0, 0, 0.0f);
    FTBL.UpdateWeather();
#else
    EV_FreeWAIR();
    EV_UpdateWeatherForMinute(1, 0, 0, 0.0f);
    EV_UpdateWeather();
#endif
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    (void)FTBL.CheckIsArgEquZero(1, 1);
    FTBL.SetAreaFogParams();
#if defined(SHENMUE_EVENT_OVERLAY)
    QF40LoadAudio(afternoon);
#endif
    FTBL.SetDoorSubjectEnabled(QF40_DOOR, 0);
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QF40LoadAudio(int afternoon) {
}
#else
namespace {
#endif
void QF40MainloopNullsub(void *taskData) {
}

void QF40CheckHurryCallback(void *taskData) {
    if (FTBL.ryoNotBusy() && FTBL.EV_GetShenmueFlag(0x16c)) {
        FTBL.HLib_SetCurrentTaskTo(QF40HurryWaitCallback);
        qf40HurryFrames = 5400;
    }
}

void QF40HurryWaitCallback(void *taskData) {
    if (FTBL.ryoNotBusy() && --qf40HurryFrames == 0) {
        FTBL.SetPlayerGameFlags(25, 1);
        FTBL.PTYCUtils(QF40_JOY, 3, 1);
        FTBL.SetPlayerControlEnabled(0);
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.shenToggleAreaFlags(1);
        FTBL.HLib_SetCurrentTaskTo(QF40HurryStartCallback);
    }
}

void QF40HurryStartCallback(void *taskData) {
    if (FTBL.filmCheckFadeTrackColour())
        return;
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"BT40", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
#else
    const char *const directory = Filepath_Gen(FilepathGenMode::SceneDirectory);
    EV_pakUtils(PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(directory), reinterpret_cast<std::uintptr_t>("BT40"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
#endif
    qf40BattleState = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, &qf40BattleState);
#else
    ExecuteCurrAreaMainFunc_Wrapper(3, reinterpret_cast<std::uintptr_t>(&qf40BattleState));
#endif
    FTBL.HLib_SetCurrentTaskTo(QF40StartStairAuthorCallback);
}

void QF40StartStairAuthorCallback(void *taskData) {
    if (qf40BattleState)
        return;
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_SCENE_DIRECTORY), (int)"0273A", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    FTBL.ExecuteCurrAreaMainFunc_Wrapper(3, (void *)1);
#else
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    const char *const directory = Filepath_Gen(FilepathGenMode::SceneDirectory);
    EV_pakUtils(
        PakCategory::Package, PakPackageOp::Load, reinterpret_cast<std::uintptr_t>(directory), reinterpret_cast<std::uintptr_t>("0273A"));
    EV_pakUtils(PakCategory::Package, PakPackageOp::FinishLoading, 0, 0);
    ExecuteCurrAreaMainFunc_Wrapper(3, 1);
#endif
    FTBL.HLib_DestroyCurrentTask();
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const GameplayAreaDefinition areaQF40GameplayDefinition{
    .areaId = SHEN_NAME(QF40),
    .padding04 = 0,
    .init = &AreaQF40Init,
    .main = &AreaQF40Main,
    .cleanup = &AreaQF40Cleanup,
};

} // namespace shenmue::s2::areas

#endif
