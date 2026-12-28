#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
typedef int YcpaQueuedWord;
typedef struct YcpaLevelWork YcpaLevelWork;
typedef struct YcpaDoorMotionWork YcpaDoorMotionWork;
#else
#include "s2/hlib.hpp"
#include <cstddef>
#include <cstdint>
namespace shenmue::s2::areas {
inline constexpr shen_name YCPA_QUEUED_TASK{SHEN_NAME(EVNT)};
using YcpaQueuedWord = std::int32_t;
#endif
struct YcpaLevelWork {
    YcpaQueuedWord cleanup;
    shen_name elevator;
    YcpaQueuedWord floor;
#if !defined(SHENMUE_EVENT_OVERLAY)
    YcpaQueuedWord delay;
#endif
};
struct YcpaDoorMotionWork {
    YcpaQueuedWord cleanup;
    shen_name door;
    YcpaQueuedWord animation;
#if !defined(SHENMUE_EVENT_OVERLAY)
    YcpaQueuedWord delay;
#endif
};
#if !defined(SHENMUE_EVENT_OVERLAY)
struct YcpaLampWork {
    std::int32_t cleanup;
    shen_name elevator;
    std::int32_t indicator;
    std::int32_t enabled;
    std::int32_t delay;
};
static_assert(sizeof(YcpaLevelWork) == 0x10 && sizeof(YcpaDoorMotionWork) == 0x10);
static_assert(sizeof(YcpaLampWork) == 0x14 && offsetof(YcpaLampWork, delay) == 0x10);
void YcpaSetLevelCallback(void *data);
void YcpaSetDoorMotionCallback(void *data);
void YcpaSetLampCallback(void *data);
void QueueYcpaSetLevel(shen_name elevator, std::int32_t floor, std::int32_t delay);
YcpaDoorMotionWork *QueueYcpaSetDoorMotion(shen_name door, std::int32_t animation, std::int32_t delay);
YcpaLampWork *QueueYcpaSetLamp(shen_name elevator, std::int32_t indicator, std::int32_t enabled, std::int32_t delay);
} // namespace shenmue::s2::areas
#else
void YcpaSetLevelCallback(void *data);
void QueueYcpaSetLevel(shen_name elevator,int floor,int delay);
void YcpaSetDoorMotionCallback(void *data);
void QueueYcpaSetDoorMotion(shen_name door,int animation,int delay);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
typedef struct YcpaLampWork {
    int cleanup;
    shen_name elevator;
    int indicator, enabled;
} YcpaLampWork;
void YcpaSetLampCallback(void *data);
void QueueYcpaSetLamp(shen_name elevator, int indicator, int enabled, int delay);
#endif
#endif
