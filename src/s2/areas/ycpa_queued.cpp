#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/ycpa_queued.hpp"
#include "s2/door.hpp"
#include "s2/elevator.hpp"
#include "s2/game_runtime.hpp"
namespace shenmue::s2::areas {
// @verified - p
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetLevelCallback(void *data) {
    YcpaLevelWork *work = data;
    FTBL.SetAnimatedObjectState(work->elevator, work->floor);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetLevelCallback(void *data) {
    YcpaLevelWork &work = *static_cast<YcpaLevelWork *>(data);
    const std::int32_t remaining = work.delay;
    work.delay = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1U);
    if (remaining <= 0) {
        SetCurrentElevatorFloor(work.elevator, static_cast<std::int16_t>(work.floor));
        if (work.cleanup) {
            UnregisterEventTask(HLib::GetCurrentTask());
            HLib::DestroyCurrentTask();
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueYcpaSetLevel(shen_name elevator, int floor, int delay) {
    YcpaLevelWork local, *work;
    HLibTask *task;
    if (delay) {
        task = FTBL.HLib_EnqueueTaskWithParameter(YcpaSetLevelCallback, 6, 11, sizeof(YcpaLevelWork), YCPA_TASK);
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->elevator = elevator;
        work->floor = floor;
    } else {
        local.cleanup = 0;
        local.elevator = elevator;
        local.floor = floor;
        YcpaSetLevelCallback(&local);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void QueueYcpaSetLevel(shen_name elevator, std::int32_t floor, std::int32_t delay) {
    if (!delay) {
        SetCurrentElevatorFloor(elevator, static_cast<std::int16_t>(floor));
        return;
    }
    HLib::Task *task = HLib::EnqueueTaskWithParameter(YcpaSetLevelCallback, 6, 0x0b, 0x10, YCPA_QUEUED_TASK);
    RegisterEventTask(task);
    YcpaLevelWork &work = *static_cast<YcpaLevelWork *>(HLib::GetTaskParameter(task));
    work.cleanup = 1;
    work.elevator = elevator;
    work.floor = floor;
    work.delay = delay;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetDoorMotionCallback(void *data) {
    YcpaDoorMotionWork *work = data;
    FTBL.doorPlayRigidMotion(work->door, work->animation, 0, 1);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetDoorMotionCallback(void *data) {
    YcpaDoorMotionWork &work = *static_cast<YcpaDoorMotionWork *>(data);
    const std::int32_t remaining = work.delay;
    work.delay = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1U);
    if (remaining <= 0) {
        doorPlayRigidMotion(work.door, static_cast<std::uint16_t>(work.animation), 0, 1);
        if (work.cleanup) {
            UnregisterEventTask(HLib::GetCurrentTask());
            HLib::DestroyCurrentTask();
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueYcpaSetDoorMotion(shen_name door, int animation, int delay) {
    YcpaDoorMotionWork local, *work;
    HLibTask *task;
    if (delay) {
        task = FTBL.HLib_EnqueueTaskWithParameter(YcpaSetDoorMotionCallback, 6, 11, sizeof(YcpaDoorMotionWork), YCPA_TASK);
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->door = door;
        work->animation = animation;
    } else {
        local.cleanup = 0;
        local.door = door;
        local.animation = animation;
        YcpaSetDoorMotionCallback(&local);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
YcpaDoorMotionWork *QueueYcpaSetDoorMotion(shen_name door, std::int32_t animation, std::int32_t delay) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(YcpaSetDoorMotionCallback, 6, 0x0b, 0x10, YCPA_QUEUED_TASK);
    RegisterEventTask(task);
    YcpaDoorMotionWork *work = static_cast<YcpaDoorMotionWork *>(HLib::GetTaskParameter(task));
    work->animation = animation;
    work->delay = delay;
    work->cleanup = 1;
    work->door = door;
    return work;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetLampCallback(void *data) {
    YcpaLampWork &work = *static_cast<YcpaLampWork *>(data);
    const std::int32_t remaining = work.delay;
    work.delay = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1U);
    if (remaining <= 0) {
        SetElevatorIndicatorFlag(work.elevator, work.indicator, work.enabled);
        if (work.cleanup) {
            UnregisterEventTask(HLib::GetCurrentTask());
            HLib::DestroyCurrentTask();
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

// @verified - p
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
YcpaLampWork *QueueYcpaSetLamp(shen_name elevator, std::int32_t indicator, std::int32_t enabled, std::int32_t delay) {

    HLib::Task *task = HLib::EnqueueTaskWithParameter(YcpaSetLampCallback, 6, 0x0b, 0x10, YCPA_QUEUED_TASK);
    RegisterEventTask(task);
    YcpaLampWork *work = static_cast<YcpaLampWork *>(HLib::GetTaskParameter(task));
    work->elevator = elevator;
    work->indicator = indicator;
    work->enabled = enabled;
    work->cleanup = 1;
    work->delay = delay;
    return work;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void YcpaSetLampCallback(void *data) {
    YcpaLampWork *work = data;
    FTBL.SetAnimatedObjectFlags(work->elevator, work->indicator, work->enabled);
    if (work->cleanup)
        FTBL.HLib_DestroyCurrentTask();
}
void QueueYcpaSetLamp(shen_name elevator, int indicator, int enabled, int delay) {
    YcpaLampWork local, *work;
    HLibTask *task;
    if (delay) {
        task = FTBL.HLib_EnqueueTaskWithParameter(YcpaSetLampCallback, 6, 11, 12, YCPA_TASK);
        if (delay > 0)
            FTBL.HLib_SetupTimedTask(task, delay);
        work = FTBL.HLib_GetTaskParameter(task);
        work->cleanup = 1;
        work->elevator = elevator;
        work->indicator = indicator;
        work->enabled = enabled;
    } else {
        local.cleanup = 0;
        local.elevator = elevator;
        local.indicator = indicator;
        local.enabled = enabled;
        YcpaSetLampCallback(&local);
    }
}
#endif
