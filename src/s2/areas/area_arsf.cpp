#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
enum { ARSF_NIGHT_FLAG = 255, ARSF_NIGHT_OBJECT_INDEX = 3 };
void AreaCleanup(int afternoon);
void ARSFLoadAudio(int afternoon);
void eQTB1_EVT_mainloop_Callback(void *taskData);
void ARSFMainLoopNullsub(void);
#else
#include "s2/areas/area_arsf.hpp"

#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/player.hpp"

#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {

// @verified - p
void AreaARSFInit() {
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
#endif
    FTBL.HLib_EnqueueTaskWithoutParameter(eQTB1_EVT_mainloop_Callback, 4, 11, TASK_EVNT);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(ARSF_NIGHT_FLAG))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaARSFMain(std::uint32_t) {
    HLib::EnqueueTaskWithoutParameter(eQTB1_EVT_mainloop_Callback, 4, 0x0b, static_cast<std::int32_t>(EVENT_CHARACTER_TASK.name));
    if (EV_GetShenmueFlag(ARSF_NIGHT_FLAG) != 0) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        (void)CheckIsArgEquZero(1);
        (void)EV_SetObjectFlagByIndex(ARSF_NIGHT_OBJECT_INDEX, 1);
        (void)EV_LoadAudio(ARSF_AUDIO_BANK, 1);
    } else {
        (void)CheckIsArgEquZero(1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        (void)EV_SetObjectFlagByIndex(ARSF_NIGHT_OBJECT_INDEX, 0);
        (void)EV_LoadAudio(ARSF_AUDIO_BANK, 0);
    }
#endif
}
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaARSFCleanup(std::int32_t afternoon, std::uint32_t) {
#endif

    if (afternoon != 0) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        (void)FTBL.CheckIsArgEquZero(1, 1);
        (void)FTBL.SetObjectFlagByIndex(ARSF_NIGHT_OBJECT_INDEX, 1);
#if !defined(SHENMUE_EVENT_OVERLAY)
        (void)FTBL.EV_LoadAudio(ARSF_AUDIO_BANK, 1);
#endif
    } else {
        (void)FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        (void)FTBL.SetObjectFlagByIndex(ARSF_NIGHT_OBJECT_INDEX, 0);
#if !defined(SHENMUE_EVENT_OVERLAY)
        (void)FTBL.EV_LoadAudio(ARSF_AUDIO_BANK, 0);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    ARSFLoadAudio(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ARSFLoadAudio(int afternoon) {
    if (afternoon)
        FTBL.EV_LoadAudio("ARSF_000", 1);
    else
        FTBL.EV_LoadAudio("ARSF_000", 0);
}
#endif
// @verified - p
void eQTB1_EVT_mainloop_Callback(void *taskData) {
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.ryoNotBusy())
        ARSFMainLoopNullsub();
#else
    (void)ryoNotBusy();
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ARSFMainLoopNullsub(void) {
}
#else
const GameplayAreaDefinition areaARSFGameplayDefinition{
    .areaId = AREA_ARSF,
    .padding04 = 0,
    .init = &AreaARSFInit,
    .main = &AreaARSFMain,
    .cleanup = &AreaARSFCleanup,
};

} // namespace shenmue::s2::areas
#endif
