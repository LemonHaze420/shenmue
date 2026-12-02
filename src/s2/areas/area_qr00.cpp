#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/debug.hpp"
#include "s2/areas/area_qr00.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/character.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/npc_package.hpp"
#include "s2/pati.hpp"
namespace shenmue::s2::areas {
namespace {
std::int32_t initializing{};
void QR00NativeNullsub(void *);
void ApplyLighting(std::int32_t night) {
    if (night) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
    } else {
        CheckIsArgEquZero(1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
    }
    if (!initializing)
        EV_LoadAudio("QR00_000", night ? 1 : 0);
}
} // namespace
void AreaQR00Init() {
    initializing = 0;
}
#else
#include "s2/areas/area_qr00.hpp"
#include "s2/areas/area_gambling.hpp"
static int initializing;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    initializing = 1;
    FTBL.HLib_EnqueueTaskWithoutParameter(QR00NativeNullsub, 4, 11, TASK_EVNT);
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaQR00Main(std::uint32_t) {
    initializing = 1;
    HLib::EnqueueTaskWithoutParameter(QR00NativeNullsub, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
#endif
    InitPati();
    SetGamble();
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x488))
        FTBL.EventFunction857(0);
    FTBL.SetScenarioCharacterRadius(SHEN_NAME4('g', 'a', 't', '1'), 10.0f);
    FTBL.SetScenarioCharacterRadius(SHEN_NAME4('g', 'a', 't', '2'), 10.0f);
#else
    if (EV_GetShenmueFlag(0x488))
        SetNpcColdResetMode(0);
    SetScenarioCharacterRadius(SHEN_NAME(gat1), 10.0f);
    SetScenarioCharacterRadius(SHEN_NAME(gat2), 10.0f);
#endif
    initializing = 0;
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
    }
    if (!initializing)
        QR00LoadAudio(night);
}
void QR00LoadAudio(int night) {
    if (night)
        FTBL.EV_LoadAudio("QR00_000", 1);
    else
        FTBL.EV_LoadAudio("QR00_000", 0);
}
#else
void AreaQR00Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
} // namespace shenmue::s2::areas
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
#endif
void QR00NativeNullsub(void *data) {
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const GameplayAreaDefinition areaQR00GameplayDefinition{SHEN_NAME(QR00), 0, AreaQR00Init, AreaQR00Main, AreaQR00Cleanup};
} // namespace shenmue::s2::areas
#endif
