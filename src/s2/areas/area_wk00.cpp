#include "s2/areas/area_wk00.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/pati.hpp"
#include <cstddef>
namespace shenmue::s2::areas {
namespace {
void WK00NativeNullsub(void *);
struct WK00LoopWork {
    std::uint64_t first;
    HLib::TaskCallback callback;
    std::uint64_t second;
    std::uint64_t third;
    std::uint32_t fourth;
    std::uint32_t reserved24;
};
static_assert(sizeof(WK00LoopWork) == 40);
static_assert(offsetof(WK00LoopWork, fourth) == 32);
void ApplyLighting(std::int32_t night) {
    if (night) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(5, 1);
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(5, 0);
    }
    EV_LoadAudio("WK00_000", night ? 1 : 0);
}
} // namespace
void AreaWK00Init() {
}
#else
#include "s2/event_queued_dc.h"
typedef struct WK00LoopWork {
    short fields00[4];
    void (*callback)(void *);
    int fields0c[5];
} WK00LoopWork;
typedef char WK00LoopWorkSize[(sizeof(WK00LoopWork) == 32) ? 1 : -1];
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(WK00NativeNullsub, 4, 11, sizeof(WK00LoopWork), TASK_EVNT);
    WK00LoopWork *work = FTBL.HLib_GetTaskParameter(task);
    work->fields00[0] = 0;
    work->fields00[1] = 0;
    work->fields00[2] = 0;
    work->fields00[3] = 0;
    work->callback = WK00NativeNullsub;
    work->fields0c[0] = 0;
    work->fields0c[1] = 0;
    work->fields0c[2] = 0;
    work->fields0c[3] = 0;
    work->fields0c[4] = 0;
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaWK00Main(std::uint32_t) {
    auto *task = HLib::EnqueueTaskWithParameter(WK00NativeNullsub, 4, 0x0b, 40, SHEN_NAME(EVNT));
    auto *work = static_cast<WK00LoopWork *>(HLib::GetTaskParameter(task));
    work->first = 0;
    work->second = 0;
    work->third = 0;
    work->fourth = 0;
    work->callback = WK00NativeNullsub;
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
#endif
    InitPati();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.flddSetPointFlagOnGrid(SHEN_NAME4('B', 'T', 'C', '1'), 0);
#else
    flddSetPointFlagOnGrid(SHEN_NAME(BTC1), 0);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(5, 1);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(5, 0);
    }
    WK00LoadAudio(night);
}
void WK00LoadAudio(int night) {
    if (night)
        FTBL.EV_LoadAudio("WK00_000", 1);
    else
        FTBL.EV_LoadAudio("WK00_000", 0);
}
#else
void AreaWK00Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
namespace {
#endif
void WK00NativeNullsub(void *data) {
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
const GameplayAreaDefinition areaWK00GameplayDefinition{SHEN_NAME(WK00), 0, AreaWK00Init, AreaWK00Main, AreaWK00Cleanup};
} // namespace shenmue::s2::areas
#endif
