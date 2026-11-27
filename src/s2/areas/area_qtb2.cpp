#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gambling.hpp"
static int qtb2Initializing;
void AreaCleanup(int afternoon);
void QTB2LoadAudio(int afternoon);
#else
#include "s2/debug.hpp"
#include "s2/areas/area_qtb2.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/event_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include <cstring>

namespace shenmue::s2::areas {
namespace {
std::int32_t qtb2Initializing{};
void ApplyQTB2Lighting(std::int32_t afternoon) {
    std::int32_t enabled;
    if (afternoon) {
        EV_ReinitLights(1);
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        (void)CheckIsArgEquZero(1);
        enabled = 1;
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        enabled = 0;
    }
    EV_SetObjectFlagByIndex(1, enabled);
    if (!qtb2Initializing) {
        char audio[16]{};
        std::memcpy(audio, &g_currentMap.name, 4);
        std::memcpy(audio + 4, "_000", 4);
        EV_LoadAudio(audio, enabled);
    }
}
} // namespace
void AreaQTB2Init() {
    qtb2Initializing = 0;
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#else
void AreaQTB2Main(std::uint32_t) {
#endif
    qtb2Initializing = 1;
    SetGamble();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    ApplyQTB2Lighting(EV_GetShenmueFlag(0xff));
#endif
    qtb2Initializing = 0;
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon)
{
    if (afternoon) {
        FTBL.ReinitializeLights(1);
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(1, 1);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(1, 0);
    }
    if (!qtb2Initializing)
        QTB2LoadAudio(afternoon);
}

void QTB2LoadAudio(int afternoon)
{
    unsigned int audio[4];
    audio[0] = g_currentMap;
    audio[1] = SHEN_NAME4('_', '0', '0', '0');
    audio[2] = 0;
    audio[3] = 0;
    if (afternoon)
        FTBL.EV_LoadAudio((char *)audio, 1);
    else
        FTBL.EV_LoadAudio((char *)audio, 0);
}
#else
void AreaQTB2Cleanup(std::int32_t afternoon, std::uint32_t) {
    ApplyQTB2Lighting(afternoon);
}
const GameplayAreaDefinition areaQTB2GameplayDefinition{SHEN_NAME(QTB2), 0, AreaQTB2Init, AreaQTB2Main, AreaQTB2Cleanup};
} // namespace shenmue::s2::areas

#endif
