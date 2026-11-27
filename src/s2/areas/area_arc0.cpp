#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/area_jukebox.hpp"
enum { ARC0_FOG_WEATHER_MASK = 0x780, ARC0_GLOBAL_LIGHTING_MASK = 12 };
void AreaCleanup(int afternoon);
void ARC0CleanupNullsub(int afternoon);
void ARC0PostUpdateCallback(void *taskData);
#else
#include "s2/areas/area_arc0.hpp"
#include "s2/areas/area_wecf.hpp"
#include "s2/event_runtime.hpp"
#include "s2/event_characters.hpp"
#include "s2/help.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/sound_program.hpp"

#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {

// @verified - p
void ARC0PostUpdateCallback(void *) {
}

// @verified - p
void AreaARC0Init() {
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
    HLibTask *task;
    HLibTask **work;
    unsigned int i;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EventDateTime dateTime;
#endif
    Vector3 position;
    task = FTBL.HLib_EnqueueTaskWithParameter(ARC0PostUpdateCallback, 4, 11, sizeof(HLibTask *), TASK_EVNT);
    work = (HLibTask **)FTBL.HLib_GetTaskParameter(task);
    for (i = 0; i < sizeof(HLibTask *); i++)
        ((char *)work)[i] = 0;
    *work = task;
#else
void AreaARC0Main(std::uint32_t) {
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(ARC0PostUpdateCallback, 4, 0x0b, 8, EVENT_CHARACTER_TASK);
    HLib::Task **const parameter = static_cast<HLib::Task **>(HLib::GetTaskParameter(task));
    *parameter = nullptr;
    *parameter = task;
#endif
    FTBL.EV_SetWeatherInstruction(ARC0_FOG_WEATHER_MASK, 0);
    FTBL.EV_SetWeatherInstruction(ARC0_GLOBAL_LIGHTING_MASK, 0);
    FTBL.SetMapControlStatusFlag(0, 0);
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
    if (EV_GetShenmueFlag(ARC0_NIGHT_FLAG)) {
        EV_SetObjectFlagByIndex(2, 0);
        EV_SetObjectFlagByIndex(3, 1);
    } else {
        EV_SetObjectFlagByIndex(2, 1);
        EV_SetObjectFlagByIndex(3, 0);
    }
#endif
    FTBL.AssignLightParams(1, 1);
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(0);
    FTBL.SetupLightConfig();
    (void)FTBL.BeginSecondarySampleExecution(0);
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 11, TASK_EVNT);
#else
    HLib::EnqueueTaskWithoutParameter(JukeboxInitCallback, 5, 0x0b, static_cast<std::int32_t>(EVENT_CHARACTER_TASK.name));
#endif
    FTBL.EV_EventSetUpHelpIcon_0(0, 0);
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaARC0Cleanup(std::int32_t afternoon, std::uint32_t) {
#endif

    if (afternoon) {
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(3, 1);
    } else {
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(3, 0);
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    ARC0CleanupNullsub(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ARC0CleanupNullsub(int afternoon) {
}
void ARC0PostUpdateCallback(void *taskData) {
}
void ARC0Nullsub(void) {
}
#else
const GameplayAreaDefinition areaARC0GameplayDefinition{
    .areaId = AREA_ARC0,
    .padding04 = 0,
    .init = &AreaARC0Init,
    .main = &AreaARC0Main,
    .cleanup = &AreaARC0Cleanup,
};

} // namespace shenmue::s2::areas
#endif
