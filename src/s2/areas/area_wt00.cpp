#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_entities.hpp"
void AreaCleanup(int afternoon);
void WT00LoadAudio(int afternoon);
#else
#include "s2/areas/area_wt00.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"

#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {

void AreaWT00Init() {
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaWT00Main(std::uint32_t) {
    std::int32_t sceneIndex;
    if (EV_GetShenmueFlag(0xff)) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        (void)FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
        sceneIndex = 1;
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
        sceneIndex = 0;
    }
    FTBL.EV_LoadAudio("WT00_000", sceneIndex);
#endif
    areaClearAreaEntities();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('B', 'T', 'C', '1'), 0);
#else
    FTBL.flddSetPointFlagOnGrid(WT00_FIELD_POINT, 0);
    SetMainMapMinimumModelHeight(101.0f);
    SetMainMapProjectedShadowDepth(45.0f);
    EV_SetAlignedShadowRange(13.0f);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaWT00Cleanup(std::int32_t afternoon, std::uint32_t) {
#endif

    if (afternoon) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        (void)FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
#if !defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_LoadAudio("WT00_000", 1);
#endif
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
#if !defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_LoadAudio("WT00_000", 0);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    WT00LoadAudio(afternoon);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WT00LoadAudio(int afternoon) {
    if (afternoon)
        FTBL.EV_LoadAudio("WT00_000", 1);
    else
        FTBL.EV_LoadAudio("WT00_000", 0);
}
#else

const GameplayAreaDefinition areaWT00GameplayDefinition{
    .areaId = SHEN_NAME(WT00),
    .padding04 = 0,
    .init = &AreaWT00Init,
    .main = &AreaWT00Main,
    .cleanup = &AreaWT00Cleanup,
};

} // namespace shenmue::s2::areas
#endif
