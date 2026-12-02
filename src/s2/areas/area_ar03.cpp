#include "s2/areas/area_ar03.hpp"
#include "s2/areas/area_entities.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
static int initFlag;
#else
#include "s2/pati.hpp"
#include "s2/lighting.hpp"

#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/world_render.hpp"

namespace shenmue::s2::areas {
namespace {

constexpr std::int32_t nightTimeFlag = 0xff;
constexpr std::int32_t alternateAudioFlag = 0x84;
constexpr shen_name defaultLight{SHEN_NAME(0000)};
constexpr std::int32_t waveTaskToken = static_cast<std::int32_t>(SHEN_NAME(wave));

std::int32_t initFlag{};

void AR03WaveCallback(void *) {
    SetTextureAnimationUV(0.0f, -0.00079999998f);
    ApplyTextureAnimationResource(4);
}

void ApplyAR03LightingAndAudio(std::int32_t afternoon) {
    if (afternoon) {
        EV_lightLoad(defaultLight);
        PushGlobalLightingProgram();
        SetupLightConfig();
        CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(5, 1);
        EV_SetObjectFlagByIndex(6, 0);
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(5, 0);
        EV_SetObjectFlagByIndex(6, 1);
    }

    if (initFlag != 0)
        return;
    if (EV_GetShenmueFlag(alternateAudioFlag)) {
        EV_LoadAudio("AR03_000", 5);
    } else if (afternoon) {
        EV_LoadAudio("AR03_000", 1);
    } else {
        EV_LoadAudio("AR03_000", 0);
    }
}

} // namespace

void AreaAR03Init() {
    initFlag = 0;
}

#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
#else
void AreaAR03Main(std::uint32_t) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
#endif
    initFlag = 1;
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
    ApplyAR03LightingAndAudio(EV_GetShenmueFlag(nightTimeFlag));
#endif
    InitPati();
    areaClearAreaEntities();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(AR03WaveCallback, 3, 2, SHEN_NAME4('w', 'a', 'v', 'e'));
#else
    HLib::EnqueueTaskWithoutParameter(AR03WaveCallback, 3, 2, waveTaskToken);
#endif
    initFlag = 0;
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.SetupLightConfig();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(5, 1);
        FTBL.SetObjectFlagByIndex(6, 0);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(5, 0);
        FTBL.SetObjectFlagByIndex(6, 1);
    }
    if (!initFlag)
        AR03LoadAudio(night);
}
void AR03LoadAudio(int night) {
    if (FTBL.EV_GetShenmueFlag(132)) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_LoadAudio("0061A000", 1);
#else
        FTBL.EV_LoadAudio("AR03_000", 5);
#endif
    } else if (night)
        FTBL.EV_LoadAudio("AR03_000", 1);
    else
        FTBL.EV_LoadAudio("AR03_000", 0);
}
void AR03WaveCallback(void *data) {
    FTBL.nlSetTexanimUV(0.0f, -0.0008f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(4));
}
#else
void AreaAR03Cleanup(std::int32_t afternoon, std::uint32_t) {
    ApplyAR03LightingAndAudio(afternoon);
}
const GameplayAreaDefinition areaAR03GameplayDefinition{SHEN_NAME(AR03), 0, AreaAR03Init, AreaAR03Main, AreaAR03Cleanup};

} // namespace shenmue::s2::areas
#endif
