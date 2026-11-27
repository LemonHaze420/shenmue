#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
void AreaCleanup(int afternoon);
void WR00LoadAudio(int afternoon);
#else
#include "s2/debug.hpp"
#include "s2/areas/area_wr00.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/event_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"

namespace shenmue::s2::areas {
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters)
{
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(255))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
    SetGamble();
    areaClearAreaEntities();
}

void AreaCleanup(int afternoon) {
#else
void ApplyWR00Lighting(std::int32_t afternoon) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    if (afternoon) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        (void)FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(7, 1);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(7, 0);
    }
#else
    if (afternoon) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        (void)CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(7, 1);
        EV_LoadAudio("WR00_000", 1);
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(7, 0);
        EV_LoadAudio("WR00_000", 0);
    }
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    WR00LoadAudio(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WR00LoadAudio(int afternoon)
{
    if (afternoon)
        FTBL.EV_LoadAudio("WR00_000", 1);
    else
        FTBL.EV_LoadAudio("WR00_000", 0);
}
#else
} // namespace
void AreaWR00Init() {
}
void AreaWR00Main(std::uint32_t) {
    ApplyWR00Lighting(EV_GetShenmueFlag(0xff));
    SetGamble();
    areaClearAreaEntities();
    SetMainMapProjectedShadowDepth(45.0f);
    EV_SetAlignedShadowRange(7.5f);
}
void AreaWR00Cleanup(std::int32_t afternoon, std::uint32_t) {
    ApplyWR00Lighting(afternoon);
}
const GameplayAreaDefinition areaWR00GameplayDefinition{
    .areaId = SHEN_NAME(WR00),
    .padding04 = 0,
    .init = AreaWR00Init,
    .main = AreaWR00Main,
    .cleanup = AreaWR00Cleanup,
};
} // namespace shenmue::s2::areas

#endif
