#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_darts.h"
#include "s2/areas/common/et_npc_load.h"
ConditionalNpcLoadEntry areaWEM1DartsNpcLoads[2] = {
    {SHEN_NAME4('H', 'C', 'Y', '_'), {10000.0f, 0.0f, 0.0f}, 0, 0xf002, -1, AreConditionalNpcLoadsPending}, {0xffffffffU}};
EventDartsPlacement placements[3] = {{0, {0, 0, 0}, {132.1f, 100.65f, 132.7f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 0, 0}, {133.1f, 100.65f, 132.7f}, SHEN_NAME4('D', 'A', 'R', '2'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 0, 0}, {132.1f, 100.65f, 132.7f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '1')}};
EventDartsEnemy enemy = {SHEN_NAME4('H', 'C', 'Y', '_'), 1, 0, 0};
void AreaCleanup(int afternoon);
void WEM1CleanupNullsub(int afternoon);
void WEM1Nullsub(void *taskData);
#else
#include "s2/areas/area_wem1.hpp"
#include "s2/areas/area_dart.hpp"
#include "s2/field_collision.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/weather.hpp"

#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
constexpr EventDartsPlacement placements[]{
    {0, {}, {132.10000610351562f, 100.6500015258789f, 132.6999969482422f}, SHEN_NAME(DAR1), SHEN_NAME(DAR2)},
    {1, {}, {133.10000610351562f, 100.6500015258789f, 132.6999969482422f}, SHEN_NAME(DAR2), SHEN_NAME(DAR2)},
    {1, {}, {132.10000610351562f, 100.6500015258789f, 132.6999969482422f}, SHEN_NAME(DAR1), SHEN_NAME(DAR1)},
};
constexpr EventDartsEnemy enemy{SHEN_NAME(HCY_), 1, 0, 0};
void WEM1Nullsub(void *) {
}
void ApplyWEM1Lighting() {
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    PushGlobalLightingProgram();
    (void)CheckIsArgEquZero(1);
}
} // namespace
void AreaWEM1Init() {
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
#endif
#else
void AreaWEM1Main(std::uint32_t) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(WEM1Nullsub, 4, 0x0b, 1414420037);
#else
    HLib::EnqueueTaskWithoutParameter(WEM1Nullsub, 4, 0x0b, 1414420037);
#endif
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
    ApplyWEM1Lighting();
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x33f)) {
#else
    if (EV_GetShenmueFlag(0x33f)) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
        EVT_SetEnemyDarts(placements, &enemy, 0);
        EVT_DartsEasySingle(placements + 1, 1);
#else
        EVT_SetEnemyDarts(placements, &enemy);
        EVT_DartsEasySingle(1, placements + 1);
#endif
        QueueConditionalNpcLoads(areaWEM1DartsNpcLoads);
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        EVT_DartsEasySingle(placements + 1, 2);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('D', 'A', 'R', 'T'), 0);
#else
        EVT_DartsEasySingle(2, placements + 1);
        ToggleFlagOnFieldEntity(AREA_DART, 0);
#endif
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetNewWindPhaseAndSpeed(0, 0.0f);
#else
    SetNewWindPhaseAndSpeed(0, 0.0f);
#endif
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
    FTBL.CheckIsArgEquZero(1, 1);
    WEM1CleanupNullsub(afternoon);
}
void WEM1CleanupNullsub(int afternoon) {
}
void WEM1Nullsub(void *taskData) {
}
#else

void AreaWEM1Cleanup(std::int32_t, std::uint32_t) {
    ApplyWEM1Lighting();
}
const GameplayAreaDefinition areaWEM1GameplayDefinition{SHEN_NAME(WEM1), 0, AreaWEM1Init, AreaWEM1Main, AreaWEM1Cleanup};
} // namespace shenmue::s2::areas
#endif
