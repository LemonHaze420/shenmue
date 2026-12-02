#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_cb00.hpp"
#else
#include "s2/areas/area_cb00.hpp"
#include "s2/event_runtime.hpp"
#include "s2/math.hpp"
#include <cmath>
#include <cstring>
namespace shenmue::s2 {
HLib::Task *cb00BridgeTask;
HLib::Task *cb00BridgeRequestTask;
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
HLibTask *cb00BridgeRequestTask = 0;
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00InitializeBridgeWalk(Cb00BridgeWalkWork *work, Cb00BridgeWalkDefinition *definition) {
    Vector3 position;
    Vector3i rotation;
    work->state = 0;
    work->flags = 0x80000000;
    work->lastPart = definition->partCount - 2;
    work->pairIndex = definition->partCount / 2 - 1;
    work->enableZ = 0;
    work->forcedZ = 0;
    work->phase = 0;
    work->deflection = 0;
    work->amplitude = 0;
    work->gain = 0;
    work->weight = 1.0f / (work->pairIndex + 1);
    work->length = definition->partCount * definition->sectionWidth;
    work->definition = definition;
    work->nextDefinition = 0;
    FTBL.GetCharaPosition(definition->character, 0xffffffffU, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(definition->character, &rotation, 0x40000000);
    FTBL.GetCharaPosition(definition->model, 0xffffffffU, &work->basePosition, 0x40000000);
    FTBL.EV_AT_SetPos(definition->parent, 0x78000000, &position);
    FTBL.EV_AT_SetAngY_0(definition->parent, 0x78000000, &rotation, 0);
    FTBL.AT_SetLocalBaseChara(definition->character, definition->parent);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00ResetBridge(Cb00BridgeWork *work) {
    const Cb00BridgeProfile &profile = *work->profile;
    work->angle = 0;
    EV_AT_SetPos(profile.character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
    Vector3 position{};
    Vector3i rotation{};
    for (std::int32_t index = 0; index < work->pairs; ++index) {
        position.x = profile.span;
        EV_scenApplyPosOrRotToPartOf(
            profile.character, static_cast<std::uint16_t>(profile.parts[index]), &position, &rotation, EventCharacterPartTransformMode::Absolute);
        position.x = -profile.span;
        EV_scenApplyPosOrRotToPartOf(
            profile.character, static_cast<std::uint16_t>(profile.parts[index + work->pairs]), &position, &rotation, EventCharacterPartTransformMode::Absolute);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00DestroyBridgeWalk(Cb00BridgeWalkWork *work) {
    FTBL.AT_SetLocalBaseChara(work->definition->character, 0xffffffffU);
    Cb00ResetBridgeWalkSections(work);
    FTBL.EV_AT_SetPos(work->definition->model, 0x38000000, &work->basePosition);
    FTBL.HLib_DestroyTaskInternal(cb00BridgeRequestTask);
    cb00BridgeRequestTask = 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00UpdateBridge(Cb00BridgeWork *work) {
    const Cb00BridgeProfile &profile = *work->profile;
    Vector3 position{};
    float height = 0;
    std::int32_t accumulatedAngle = 0;
    for (std::int32_t index = 0; index < work->pairs; ++index) {
        Vector3i rotation{};
        rotation.z = static_cast<std::int32_t>(static_cast<float>(work->maximumAngle / (work->pairs - index)) * work->gain);
        rotation.z = static_cast<std::int32_t>((static_cast<float>(rotation.z) * (sin_fixed16(static_cast<std::int16_t>(work->angle)) + 1)) * 0.5f);
        position.x = profile.span;
        position.y = sin_fixed16(static_cast<std::int16_t>(rotation.z)) * (position.x * 0.5f);
        EV_scenApplyPosOrRotToPartOf(
            profile.character, static_cast<std::uint16_t>(profile.parts[index]), &position, &rotation, EventCharacterPartTransformMode::Absolute);
        const float sine = sin_fixed16(static_cast<std::int16_t>(accumulatedAngle + rotation.z));
        const float rise = index == work->pairs - 1 ? sine * (profile.span * 0.5f) : sine * profile.span;
        if (index != work->pairs - 1)
            accumulatedAngle += rotation.z;
        rotation.z = -rotation.z;
        position.x = -position.x;
        EV_scenApplyPosOrRotToPartOf(
            profile.character, static_cast<std::uint16_t>(profile.parts[index + work->pairs]), &position, &rotation, EventCharacterPartTransformMode::Absolute);
        height = rise + height;
    }
    position = {work->position.x, work->position.y - height, work->position.z};
    EV_AT_SetPos(profile.character, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00ResetBridgeWalk(Cb00BridgeWalkWork *work) {
    FTBL.AT_SetLocalBaseChara(work->definition->character, 0xffffffffU);
    Cb00InitializeBridgeWalk(work, work->nextDefinition);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00PlaceBridgeCharacter(Cb00BridgeWork *work, float height) {
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(work->character, 0, &position, EventTransformFlags::World);
    position.y = height;
    EV_AT_SetPos(work->profile->base, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    GetScenarioCharacterEulerAngles(work->character, &rotation, EventTransformFlags::World);
    EV_AT_SetAngY(work->profile->base, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    EV_AT_SetPos(work->character, EventTransformFlags::AllAxes, {});
    EV_AT_SetAngY(work->character, EventTransformFlags::AllAxes, {});
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00BridgeWalkCallback(void *data) {
    Cb00BridgeWalkWork *work = data;
    if ((int)work->flags >= 0) {
        if (work->flags & 0x40000000)
            work->state = 2;
        if (work->flags & 0x20000000)
            Cb00ResetBridgeWalk(work);
        if (work->flags & 0x08000000)
            work->enableZ = 1;
        if (work->flags & 0x04000000)
            work->enableZ = 0;
        if (work->flags & 0x02000000)
            work->state = 1;
        if (work->flags & 0x01000000)
            work->state = 3;
        work->flags = 0x80000000;
    }
    switch (work->state) {
    case 0:
        break;
    case 1:
        Cb00ResetBridgeWalkSections(work);
        FTBL.EV_AT_SetPos(work->definition->model, 0x38000000, &work->basePosition);
        work->state = 0;
        break;
    case 2:
        work->amplitude = Cb00GetBridgeWave(Cb00GetBridgePlayerFactor(work));
        work->amplitude += work->gain;
        work->deflection = __builtin_fabsf(FTBL.CalculateFixedSine(work->phase) * work->amplitude);
        work->height = work->basePosition.y - work->deflection;
        Cb00BendWalkBridge(work);
        Cb00UpdateBridgeWalkCharacter(work);
        work->phase = (work->phase + 910) & 0xffff;
        break;
    case 3:
        Cb00DestroyBridgeWalk(work);
        break;
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00UpdateBridgeCharacter(Cb00BridgeWork *work) {
    if (!work->character.name)
        return;
    Vector3 position;
    EV_GetCharaPosition(work->profile->character, 0xffffffffU, &position, EventTransformFlags::Local);
    float height = position.y;
    EV_GetCharaPosition(work->character, 0xffffffffU, &position, EventTransformFlags::World);
    float distance = std::fabs(GetPlanarDistance(&position, &work->position));
    if (!(work->length * 0.5f > distance))
        return;
    std::int32_t index = 0;
    while (distance > work->profile->span) {
        Vector3i rotation;
        EV_scenApplyPosOrRotToPartOf(
            work->profile->character, static_cast<std::uint16_t>(work->profile->parts[index++]), &position, &rotation, EventCharacterPartTransformMode::Get);
        height -= position.y;
        distance -= work->profile->span;
    }
    Cb00PlaceBridgeCharacter(work, height);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00ResetBridgeWalkSections(Cb00BridgeWalkWork *work) {
    Vector3 position = {0, 0, 0};
    Vector3i rotation = {0, 0, 0};
    int index;
    for (index = work->pairIndex; index >= 0; --index) {
        position.x = work->definition->sectionWidth;
        FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[index], &position, &rotation, 0);
        position.x = -work->definition->sectionWidth;
        FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[work->lastPart - index], &position, &rotation, 0);
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00BridgeCallback(void *data) {
    Cb00BridgeWork *const work = static_cast<Cb00BridgeWork *>(data);
    if (!work) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (work->angleStep)
        work->angle += static_cast<std::int32_t>(static_cast<float>(work->angleStep) * work->speed);
    Cb00UpdateBridge(work);
    Cb00UpdateBridgeCharacter(work);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00BendWalkBridge(Cb00BridgeWalkWork *work) {
    Vector3 position = {0, 0, 0};
    Vector3i rotation = {0, 0, 0};
    int index;
    float half = work->definition->sectionWidth * 0.5f;
    float step, displacement;
    Cb00ResetBridgeWalkSections(work);
    if (__builtin_fabsf(work->deflection) < 0.00000011920928955078125f)
        return;
    step = work->deflection * work->weight;
    for (index = work->pairIndex; index >= 0; --index) {
        position.x = work->definition->sectionWidth;
        position.y += step;
        rotation.z = FTBL.InverseFixedAtan2(position.y, half) - 32768;
        FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[index], &position, &rotation, 0);
        position.x = -work->definition->sectionWidth;
        rotation.z = -rotation.z;
        FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[work->lastPart - index], &position, &rotation, 0);
    }
    FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[0], 0, &rotation, 2);
    displacement = work->definition->sectionWidth * FTBL.CalculateFixedSine(rotation.z);
    work->height -= __builtin_fabsf(displacement);
    position.x = work->basePosition.x;
    position.y = work->height;
    position.z = work->basePosition.z;
    FTBL.EV_AT_SetPos(work->definition->model, 0x38000000, &position);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00BridgeCharacterCallback(void *data) {
    Cb00BridgeCharacterWork *const request = static_cast<Cb00BridgeCharacterWork *>(data);
    if (!request) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (cb00BridgeTask) {
        Cb00BridgeWork *const work = static_cast<Cb00BridgeWork *>(HLib::GetTaskParameter(cb00BridgeTask));
        if (work) {
            if (work->character.name)
                AT_SetLocalBaseChara(work->character, shen_name{0xffffffffU});
            work->character = request->character;
            if (work->character.name) {
                Vector3 position;
                Vector3i rotation;
                EV_GetCharaPosition(work->character, 0xffffffffU, &position, EventTransformFlags::World);
                GetScenarioCharacterEulerAngles(work->character, &rotation, EventTransformFlags::World);
                EV_AT_SetPos(work->profile->base, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
                EV_AT_SetAngY(work->profile->base, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
                AT_SetLocalBaseChara(work->character, work->profile->base);
            }
        }
    }
    if (request->cleanup)
        HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
float Cb00GetBridgeWave(float position) {
    position *= 90.0f;
    return FTBL.CalculateFixedSine((int)(position * 8192.0f / 45.0f) & 0xffff) * 0.05f;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
float Cb00GetBridgePlayerFactor(Cb00BridgeWalkWork *work) {
    Vector3 position;
    float distance;
    FTBL.GetCharaPosition(work->definition->character, 0xffffffffU, &position, 0x40000000);
    distance = __builtin_fabsf(FTBL.CalculatePlanarDistanceBetweenPoints(&position, &work->basePosition));
    distance += distance;
    if (distance > work->length)
        distance = work->length;
    return 1 - distance / work->length;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00BridgeEnqueue(std::int32_t delay) {
    if (cb00BridgeTask)
        return;
    cb00BridgeTask = HLib::EnqueueTaskWithParameter(Cb00BridgeCallback, 6, 11, sizeof(Cb00BridgeWork), CB00_TASK);
    if (!cb00BridgeTask)
        return;
    Cb00BridgeWork *const work = static_cast<Cb00BridgeWork *>(HLib::GetTaskParameter(cb00BridgeTask));
    if (!work) {
        HLib::DestroyTaskInternal(cb00BridgeTask);
        cb00BridgeTask = nullptr;
        return;
    }
    *work = {};
    work->profile = &CB00_BRIDGE_PROFILE;
    work->angleStep = 1820;
    work->maximumAngle = 910;
    work->gain = 0.5f;
    work->speed = 1;
    work->pairs = CB00_BRIDGE_PROFILE.partCount / 2;
    work->length = static_cast<float>(CB00_BRIDGE_PROFILE.partCount + 1) * CB00_BRIDGE_PROFILE.span;
    EV_GetCharaPosition(CB00_BRIDGE_PROFILE.character, 0xffffffffU, &work->position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(CB00_BRIDGE_PROFILE.character, &work->rotation, EventTransformFlags::World);
    Cb00BridgeCharacterWork request{.character = shen_name{static_cast<std::uint32_t>(CB00_BRIDGE_PROFILE.attachedCharacter)}, .cleanup = 0};
    Cb00BridgeCharacterCallback(&request);
    Cb00ResetBridge(work);
    if (delay)
        HLib::SetupTimedTask(cb00BridgeTask, delay);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00UpdateBridgeWalkCharacter(Cb00BridgeWalkWork *work) {
    Vector3 position;
    Vector3i rotation;
    float offset = 0, distance;
    int index, count = work->pairIndex + 1;
    index = count;
    FTBL.GetCharaPosition(work->definition->character, 0xffffffffU, &position, 0x40000000);
    distance = __builtin_fabsf(FTBL.CalculatePlanarDistanceBetweenPoints(&position, &work->basePosition));
    if (distance + distance <= work->length) {
        while (distance > work->definition->sectionWidth) {
            distance -= work->definition->sectionWidth;
            --index;
        }
        if (index <= work->pairIndex) {
            FTBL.scenApplyPosOrRotToChildId(work->definition->model, work->definition->parts[index], &position, &rotation, 2);
            offset = position.y * (float)(count - index);
            offset += __builtin_fabsf(FTBL.CalculateFixedSine(rotation.z)) * distance;
            offset -= 0.03f;
        }
    }
    Cb00SetBridgeWalkHeight(work, offset + work->height);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00BridgeEndCallback(void *data) {
    const std::int32_t *const cleanup = static_cast<std::int32_t *>(data);
    if (!cleanup) {
        HLib::DestroyCurrentTask();
        return;
    }
    if (cb00BridgeTask) {
        Cb00BridgeWork *const work = static_cast<Cb00BridgeWork *>(HLib::GetTaskParameter(cb00BridgeTask));
        if (work) {
            Cb00ResetBridge(work);
            EV_AT_SetPos(work->profile->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
            EV_AT_SetAngY(work->profile->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->rotation);
            if (work->character.name)
                AT_SetLocalBaseChara(work->character, shen_name{0xffffffffU});
            HLib::DestroyTaskInternal(cb00BridgeTask);
            cb00BridgeTask = nullptr;
        }
    }
    if (*cleanup)
        HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00SetBridgeWalkHeight(Cb00BridgeWalkWork *work, float height) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(work->definition->character, 0, &position, 0x40000000);
    position.y = height;
    if (work->enableZ)
        position.z = work->forcedZ;
    FTBL.EV_AT_SetPos(work->definition->parent, 0x78000000, &position);
    FTBL.GetScenarioCharacterEulerAngles(work->definition->character, &rotation, 0x40000000);
    FTBL.EV_AT_SetAngY_0(work->definition->parent, 0x78000000, &rotation, 0);
    position.x = 0;
    position.y = 0;
    position.z = 0;
    FTBL.EV_AT_SetPos(work->definition->character, 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(work->definition->character, 0x38000000, &rotation, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00BridgeRequestCallback(void *data) {
    Cb00BridgeRequestWork *request = data;
    Cb00BridgeWalkWork *target = FTBL.HLib_GetTaskParameter(cb00BridgeRequestTask);
    target->flags = request->flags;
    if (request->flags & 0x08000000)
        target->forcedZ = request->forcedZ;
    if (request->flags & 0x10000000)
        target->gain = request->gain;
    if (request->flags & 0x20000000)
        target->nextDefinition = request->definition;
    FTBL.HLib_DestroyCurrentTask();
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cb00BridgeRequestCallback(void *data) {
    const Cb00BridgeRequestWork *const request = static_cast<Cb00BridgeRequestWork *>(data);
    std::byte *const target = static_cast<std::byte *>(HLib::GetTaskParameter(cb00BridgeRequestTask));
    std::memcpy(target + 4, &request->flags, 4);
    if (request->flags & 0x08000000U)
        std::memcpy(target + 0x18, &request->maximumAngle, 4);
    if (request->flags & 0x10000000U)
        std::memcpy(target + 0x24, &request->gain, 4);
    if (request->flags & 0x20000000U)
        std::memcpy(target + 0x48, &request->gainBits, 8);
    HLib::DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_EVENT_CB00_BRIDGE)
void Cb00RequestBridge(unsigned int flags, float forcedZ, float gain, void *definition, int delay) {
    Cb00BridgeWalkWork *target;
    Cb00BridgeRequestWork *request;
    HLibTask *task;
    if (cb00BridgeRequestTask) {
        gain *= 0.25f;
        if (delay) {
            task = FTBL.HLib_EnqueueTaskWithParameter(Cb00BridgeRequestCallback, 5, 11, sizeof(Cb00BridgeRequestWork), TASK_EVNT);
            if (delay > 0)
                FTBL.HLib_SetupTimedTask(task, delay);
            request = FTBL.HLib_GetTaskParameter(task);
            request->flags = flags;
            request->forcedZ = forcedZ;
            request->gain = gain;
            request->definition = definition;
        } else {
            target = FTBL.HLib_GetTaskParameter(cb00BridgeRequestTask);
            target->flags = flags;
            if (flags & 0x08000000)
                target->forcedZ = forcedZ;
            if (flags & 0x10000000)
                target->gain = gain;
            if (flags & 0x20000000)
                target->nextDefinition = definition;
        }
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueCb00BridgeRequest(std::uint32_t flags, float gain, std::int32_t delay) {
    if (!cb00BridgeRequestTask)
        return;
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(Cb00BridgeRequestCallback, 5, 11, sizeof(Cb00BridgeRequestWork), CB00_TASK);
    HLib::SetupTimedTask(task, delay);
    Cb00BridgeRequestWork *const work = static_cast<Cb00BridgeRequestWork *>(HLib::GetTaskParameter(task));
    work->flags = flags;
    work->maximumAngle = 0;
    work->gain = gain;
    work->gainBits = 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2
#endif
