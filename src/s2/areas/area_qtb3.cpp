#include "s2/areas/area_qtb3.hpp"
#include "s2/areas/area_jukebox.hpp"

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/pati.hpp"
namespace shenmue::s2::areas {
namespace {
std::int32_t initializing{};
void ApplyLighting(std::int32_t night);
} // namespace
#else
static int initializing;
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
#else
void AreaQTB3Main(std::uint32_t) {
#endif
    initializing = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
#endif
    InitPati();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, SHEN_NAME4('E', 'V', 'N', 'T'));
#else
    HLib::EnqueueTaskWithoutParameter(EVT_JB_InitWk_Callback, 5, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
#endif
    initializing = 0;
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
#else
namespace {
void ApplyLighting(std::int32_t night) {
#endif
    if (night) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.SetupLightConfig();
        FTBL.ReinitializeLights(1);
        FTBL.SetLightEntryIndex(0, 1);
#else
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        SetupLightConfig();
        EV_ReinitLights(1);
        EV_SetIndexForLightEntry(0, 1);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
#else
        CheckIsArgEquZero(1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
#endif
    }
    if (!initializing)
#if defined(SHENMUE_EVENT_OVERLAY)
        QTB3LoadAudio(night);
#else
        EV_LoadAudio("QTB3_000", night ? 1 : 0);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void QTB3LoadAudio(int night) {
    if (night)
        FTBL.EV_LoadAudio("QTB3_000", 1);
    else
        FTBL.EV_LoadAudio("QTB3_000", 0);
}
#else
} // namespace
void AreaQTB3Init() {
    initializing = 0;
}
void AreaQTB3Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
const GameplayAreaDefinition areaQTB3GameplayDefinition{SHEN_NAME(QTB3), 0, AreaQTB3Init, AreaQTB3Main, AreaQTB3Cleanup};
} // namespace shenmue::s2::areas
#endif
