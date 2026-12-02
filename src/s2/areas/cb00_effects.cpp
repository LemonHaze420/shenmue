#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_cb00.hpp"
#else
#include "s2/areas/area_cb00.hpp"
#include "s2/blur_figure_pose.hpp"
#include "s2/event_runtime.hpp"
#include "s2/particle_effects.hpp"
namespace shenmue::s2 {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_TRUCK)
void Cb00TruckQuakeBaseCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00TruckQuakeWork *work = data;
    Vector3 position;
    FTBL.GetCharaPosition(CB00_TRUCK_FIRST, 0xffffffffU, &position, 0);
    work->baseY.x = position.y;
    FTBL.GetCharaPosition(CB00_TRUCK_SECOND, 0xffffffffU, &position, 0);
    work->baseY.y = position.y;
    FTBL.GetCharaPosition(CB00_TRUCK_THIRD, 0xffffffffU, &position, 0);
    work->baseY.z = position.y;
    FTBL.HLib_SetCurrentTaskTo(Cb00TruckQuakeCallback);
#else
    Cb00TruckQuakeWork *const work = static_cast<Cb00TruckQuakeWork *>(data);
    Vector3 position;
    for (std::int32_t index = 0; index < 3; ++index) {
        EV_GetCharaPosition(CB00_TRUCKS[index], 0xffffffffU, &position, EventTransformFlags::Local);
        work->baseY[index] = position.y;
    }
    HLib::SetCurrentTaskTo(Cb00TruckQuakeCallback);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_TRUCK)
void Cb00TruckQuakeCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00TruckQuakeWork *work = data;
    Vector3 position;
    if ((float)work->angle > 60) {
        work->angleStep = (int)((float)work->angleStep - 1.0f);
        if ((float)work->angleStep < 1)
            work->angleStep = 1;
    }
    if ((float)work->angle > 180)
        work->angleStep = -work->angleStep;
    work->angle = work->angle + work->angleStep;
    {
        int frames = work->frames--;
        if (frames) {
            float sine = FTBL.CalculateFixedSine(work->angle);
            FTBL.GetCharaPosition(CB00_TRUCK_FIRST, 0xffffffffU, &position, 0);
            position.y = work->baseY.x + sine * work->amplitude;
            FTBL.EV_AT_SetPos(CB00_TRUCK_FIRST, 0x38000000, &position);
            FTBL.GetCharaPosition(CB00_TRUCK_SECOND, 0xffffffffU, &position, 0);
            position.y = work->baseY.y + sine * work->amplitude;
            FTBL.EV_AT_SetPos(CB00_TRUCK_SECOND, 0x38000000, &position);
            FTBL.GetCharaPosition(CB00_TRUCK_THIRD, 0xffffffffU, &position, 0);
            position.y = work->baseY.z + sine * work->amplitude;
            FTBL.EV_AT_SetPos(CB00_TRUCK_THIRD, 0x38000000, &position);
            work->amplitude -= work->decay;
        } else {
            FTBL.GetCharaPosition(CB00_TRUCK_FIRST, 0xffffffffU, &position, 0);
            position.y = work->baseY.x;
            FTBL.EV_AT_SetPos(CB00_TRUCK_FIRST, 0x38000000, &position);
            FTBL.GetCharaPosition(CB00_TRUCK_SECOND, 0xffffffffU, &position, 0);
            position.y = work->baseY.y;
            FTBL.EV_AT_SetPos(CB00_TRUCK_SECOND, 0x38000000, &position);
            FTBL.GetCharaPosition(CB00_TRUCK_THIRD, 0xffffffffU, &position, 0);
            position.y = work->baseY.z;
            FTBL.EV_AT_SetPos(CB00_TRUCK_THIRD, 0x38000000, &position);
            FTBL.HLib_DestroyCurrentTask();
        }
    }
#else
    Cb00TruckQuakeWork *const work = static_cast<Cb00TruckQuakeWork *>(data);
    if (static_cast<float>(work->angle) > 60) {
        if (--work->angleStep < 1)
            work->angleStep = 1;
    }
    if (static_cast<float>(work->angle) > 180)
        work->angleStep = -work->angleStep;
    work->angle += work->angleStep;
    const std::int32_t frames = work->frames--;
    const float displacement = frames ? sin_fixed16(static_cast<std::int16_t>(work->angle)) * work->amplitude : 0;
    for (std::int32_t index = 0; index < 3; ++index) {
        Vector3 position;
        EV_GetCharaPosition(CB00_TRUCKS[index], 0xffffffffU, &position, EventTransformFlags::Local);
        position.y = displacement + work->baseY[index];
        EV_AT_SetPos(CB00_TRUCKS[index], EventTransformFlags::AllAxes, position);
    }
    if (frames)
        work->amplitude -= work->decay;
    else
        HLib::DestroyCurrentTask();
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_TRUCK)
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueCb00TruckQuake(float amplitude, int frames, int delay)
#else
void QueueCb00TruckQuake(float amplitude)
#endif
 {
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Cb00TruckQuakeBaseCallback, 6, 11, sizeof(Cb00TruckQuakeWork), TASK_EVNT);
    Cb00TruckQuakeWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->baseY.x = 0;
    work->baseY.y = 0;
    work->amplitude = amplitude;
    work->decay = amplitude / frames;
    work->angle = 0;
    work->angleStep = 1820;
    work->frames = frames;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Cb00TruckQuakeBaseCallback, 6, 11, sizeof(Cb00TruckQuakeWork), CB00_TASK);
    HLib::SetupTimedTask(task, 50);
    Cb00TruckQuakeWork *const work = static_cast<Cb00TruckQuakeWork *>(HLib::GetTaskParameter(task));
    work->baseY.x = 0;
    work->baseY.y = 0;
    work->amplitude = amplitude;
    work->decay = amplitude / 20;
    work->angle = 0;
    work->angleStep = 1820;
    work->frames = 20;
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
#if defined(SHENMUE_EVENT_OVERLAY)
HLibTask *QueueCb00Smoke(
    Cb00EventWork *parent, int delay, int frames, shen_name character, Vector3 *position, Vector3 *volume, Vector3 *velocity, int killImmediately)
#else
void QueueCb00Smoke(Cb00EventWork *parent, shen_name character, const Vector3 *position, const Vector3 &volume, std::int32_t delay, std::int32_t frames,
    std::int32_t killImmediately)
#endif
 {
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Cb00SmokeCreateCallback, 6, 11, sizeof(Cb00SmokeWork), TASK_EVNT);
    Cb00SmokeWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    if (work) {
        if (position)
            work->position = *position;
        work->volume = *volume;
        work->velocity = *velocity;
        work->killImmediately = killImmediately;
        work->character = character;
        work->effect = &parent->smoke;
        work->frames = frames;
    }
    return task;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Cb00SmokeCreateCallback, 6, 11, sizeof(Cb00SmokeWork), CB00_TASK);
    HLib::SetupTimedTask(task, delay);
    Cb00SmokeWork *const work = static_cast<Cb00SmokeWork *>(HLib::GetTaskParameter(task));
    if (work) {
        if (position)
            work->position = *position;
        work->velocity = {};
        work->volume = volume;
        work->killImmediately = killImmediately;
        work->character = character;
        work->effect = &parent->smoke;
        work->frames = frames;
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00SmokeCreateCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00SmokeWork *work = data;
    Vector3 deviation;
    unsigned int effect;
    if (!work) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    {
        if (*work->effect != -1) {
            FTBL.SuspendParticleEffect(0, *work->effect);
            FTBL.FreeParticleEffect(0, *work->effect);
        }
        deviation.x = deviation.y = deviation.z = 0.0235294122248888f;
        if (work->character)
            FTBL.GetCharaPosition(work->character, 22, &work->position, 0x40000000);
        effect = FTBL.CreateSmokeEffect(&work->position, &work->volume, 40, 0.06f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(effect, 27);
        FTBL.SetSmokeEffectFalloff(effect, 158);
        FTBL.SetParticleEffectColour(0, effect, 0, 106, 104, 101);
        FTBL.SetParticleEffectInitialScale(0, effect, 0.21568627655506134f);
        FTBL.SetParticleEffectSize(0, effect, 2.313725471496582f, 2.8235294818878174f);
        FTBL.SetParticleEffectBirthRate(0, effect, 0.03019607998430729f);
        FTBL.SetParticleEffectVelocity(0, effect, &work->velocity, &deviation);
        FTBL.ResumeParticleEffect(0, effect);
        *work->effect = effect;
        if (work->killImmediately)
            FTBL.HLib_SetCurrentTaskTo(Cb00SmokeKillCallback);
        else
            FTBL.HLib_SetCurrentTaskTo(Cb00SmokeStopCallback);
        FTBL.HLib_SetupTaskDelay(work->frames);
    }
#else
    Cb00SmokeWork *const work = static_cast<Cb00SmokeWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (*work->effect != -1) {
        SuspendParticleEffect(0, *work->effect);
        FreeParticleEffect(0, *work->effect);
    }
    if (work->character.name)
        EV_GetCharaPosition(work->character, 22, &work->position, EventTransformFlags::World);
    const std::uint32_t effect = static_cast<std::uint32_t>(CreateSmokeEffect(work->position, work->volume, 40, 0.06f, shen_name{0}, 0));
    SetSmokeEffectFadeFactor(effect, 27);
    SetSmokeEffectFalloff(effect, 158);
    SetParticleEffectColour(0, effect, 0, 106, 104, 101);
    SetParticleEffectInitialScale(0, effect, 0.21568627655506134f);
    SetParticleEffectSize(0, effect, 2.313725471496582f, 2.8235294818878174f);
    SetParticleEffectBirthRate(0, effect, 0.03019607998430729f);
    SetParticleEffectVelocity(0, effect, work->velocity, {0.0235294122248888f, 0.0235294122248888f, 0.0235294122248888f});
    ResumeParticleEffect(0, effect);
    *work->effect = static_cast<std::int32_t>(effect);
    HLib::SetCurrentTaskTo(work->killImmediately ? Cb00SmokeKillCallback : Cb00SmokeStopCallback);
    HLib::SetupTaskDelay(work->frames);
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00SmokeRelease(int *effect) {
    if (*effect != -1) {
        FTBL.SuspendParticleEffect(0, *effect);
        FTBL.FreeParticleEffect(0, *effect);
        *effect = -1;
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00SmokeStop(int *effect) {
    if (*effect != -1)
        FTBL.SetParticleEffectBirthRate(0, *effect, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00SmokeStopCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00SmokeWork *work = data;
    if (work) {
        Cb00SmokeStop(work->effect);
        FTBL.HLib_SetCurrentTaskTo(Cb00SmokeKillCallback);
        FTBL.HLib_SetupTaskDelay(50);
    } else
        FTBL.HLib_DestroyCurrentTask();
#else
    Cb00SmokeWork *const work = static_cast<Cb00SmokeWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (*work->effect != -1)
        SetParticleEffectBirthRate(0, *work->effect, 0);
    HLib::SetCurrentTaskTo(Cb00SmokeKillCallback);
    HLib::SetupTaskDelay(50);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00SmokeKillCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00SmokeWork *work = data;
    if (work)
        Cb00SmokeRelease(work->effect);
    FTBL.HLib_DestroyCurrentTask();
#else
    Cb00SmokeWork *const work = static_cast<Cb00SmokeWork *>(data);
    if (work && *work->effect != -1) {
        SuspendParticleEffect(0, *work->effect);
        FreeParticleEffect(0, *work->effect);
        *work->effect = -1;
    }
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
#if defined(SHENMUE_EVENT_OVERLAY)
HLibTask *QueueCb00Blur(shen_name character, int delay, int frames, int maximumScale)
#else
HLib::Task *QueueCb00Blur(std::int32_t delay, std::int32_t frames)
#endif
 {
#if defined(SHENMUE_EVENT_OVERLAY)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Cb00BlurCreateCallback, 6, 11, sizeof(Cb00BlurWork), TASK_EVNT);
    Cb00BlurWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    if (work) {
        work->character = character;
        work->scale = 0;
        work->frames = frames;
        work->maximumScale = maximumScale;
    }
    return task;
#else
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Cb00BlurCreateCallback, 6, 11, sizeof(Cb00BlurWork), CB00_TASK);
    if (delay > 0)
        HLib::SetupTimedTask(task, delay);
    Cb00BlurWork *const work = static_cast<Cb00BlurWork *>(HLib::GetTaskParameter(task));
    if (work) {
        work->character = CB00_RYO;
        work->scale = 0;
        work->frames = frames;
        work->maximumScale = 8;
    }
    return task;
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00BlurCreateCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00BlurWork *work = data;
    if (!work) {
        FTBL.HLib_DestroyCurrentTask();
        return;
    }
    if (!work->scale) {
        FTBL.figpAssignModeFor(work->character, 1);
        FTBL.figpSetFlagsBlendForBlur(work->character, work->scale, 1);
        ++work->scale;
    } else {
        if (work->scale >= work->maximumScale) {
            FTBL.HLib_SetCurrentTaskTo(Cb00BlurDestroyCallback);
            FTBL.HLib_SetupTaskDelay(work->frames);
        } else
            FTBL.figpSetFlagsBlendForBlur(work->character, work->scale, 1);
        ++work->scale;
    }
#else
    Cb00BlurWork *const work = static_cast<Cb00BlurWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (!work->scale) {
        figpAssignModeFor(work->character, 1);
        figpSetFlagsBlendForBlur(work->character, 0, 1);
        ++work->scale;
    } else {
        if (work->scale < work->maximumScale)
            figpSetFlagsBlendForBlur(work->character, static_cast<std::int8_t>(work->scale), 1);
        else {
            HLib::SetCurrentTaskTo(Cb00BlurDestroyCallback);
            HLib::SetupTaskDelay(work->frames);
        }
        ++work->scale;
    }
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00BlurDestroyCallback(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    Cb00BlurWork *work = data;
    if (--work->scale == 0) {
        FTBL.figpAssignModeFor(work->character, 0);
        FTBL.HLib_DestroyCurrentTask();
    } else
        FTBL.figpSetFlagsBlendForBlur(work->character, work->scale, 1);
#else
    Cb00BlurWork *const work = static_cast<Cb00BlurWork *>(data);
    if (work->scale-- == 1) {
        figpAssignModeFor(work->character, 0);
        HLib::DestroyCurrentTask();
    } else
        figpSetFlagsBlendForBlur(work->character, static_cast<std::int8_t>(work->scale), 1);
#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_RETIRE)
#if defined(SHENMUE_EVENT_OVERLAY)
void Cb00DormantRetireCallback(void *data)
#else
void Cb00DormantRetireCallback(void *)
#endif
 {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_DestroyCurrentTask();
#else
    HLib::DestroyCurrentTask();
#endif
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_RETIRE)
void QueueCb00Retire(shen_name source, shen_name target, int reserved, int delay, int frames) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(Cb00DormantRetireCallback, 6, 11, sizeof(Cb00DormantRetireWork), TASK_EVNT);
    Cb00DormantRetireWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->source = source;
    work->target = target;
    work->reserved08 = reserved;
    work->frames = frames;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_EVENT_CB00_EFFECTS)
void Cb00InitializationNullsub() {
#if defined(SHENMUE_EVENT_OVERLAY)

#else

#endif
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2
#endif
