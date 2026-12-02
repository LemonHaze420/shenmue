#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/bridge_bending_dc.h"
#else
#include "s2/bridge_bending.hpp"
#include "s2/math.hpp"
#include <cmath>

namespace shenmue::s2 {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
HLibTask *bridgeBendingTask = 0;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void QueueBridgeBending(BridgeBendingDefinition *definition, int delay) {
    BridgeBendingWork *work;
    if (bridgeBendingTask)
        return;
    bridgeBendingTask = FTBL.HLib_EnqueueTaskWithParameter(BridgeBendingCallback, 6, 11, sizeof(BridgeBendingWork), TASK_EVNT);
    if (bridgeBendingTask) {
        work = FTBL.HLib_GetTaskParameter(bridgeBendingTask);
        if (work) {
            memset(work, 0, sizeof(*work));
            work->phaseStep = 1820;
            work->amplitude = 910;
            work->scale = .5f;
            work->definition = definition;
            work->pairCount = definition->partCount / 2;
            work->range = (float)(definition->partCount + 1) * definition->sectionWidth;
            work->tickFactor = 1.0f;
            FTBL.GetCharaPosition(work->definition->character, 0xffffffffU, &work->position, 0x40000000);
            FTBL.GetScenarioCharacterEulerAngles(work->definition->character, &work->rotation, 0x40000000);
            QueueBridgeAttachment(definition->attachedCharacter, 0);
            ResetBridgeSections(work);
            if (delay)
                FTBL.HLib_SetupTimedTask(bridgeBendingTask, delay);
        } else {
            FTBL.HLib_DestroyTaskInternal(bridgeBendingTask);
            bridgeBendingTask = 0;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueBridgeAttachment(shen_name character, int delay) {
    BridgeAttachment request;
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(BridgeAttachmentCallback, 6, 11, sizeof(BridgeAttachment), TASK_EVNT);
        BridgeAttachment *work;
        if (task && (work = FTBL.HLib_GetTaskParameter(task))) {
            work->character = character;
            work->delay = delay;
            FTBL.HLib_SetupTimedTask(task, delay);
        }
    } else {
        request.character = character;
        request.delay = 0;
        BridgeAttachmentCallback(&request);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BridgeAttachmentCallback(void *data) {
    BridgeAttachment *request = (BridgeAttachment *)data;
    BridgeBendingWork *work;
    if (request) {
        if (bridgeBendingTask && (work = FTBL.HLib_GetTaskParameter(bridgeBendingTask))) {
#if defined(SHENMUE_EVENT_BRIDGE_CB00)
            if (work->attachedCharacter)
                FTBL.AT_SetLocalBaseChara(work->attachedCharacter, 0xffffffffU);
#endif
            work->attachedCharacter = request->character;
#if defined(SHENMUE_EVENT_BRIDGE_CB00)
            if (work->attachedCharacter) {
                Vector3 position;
                Vector3i rotation;
                FTBL.GetCharaPosition(work->attachedCharacter, 0xffffffffU, &position, 0x40000000);
                FTBL.GetScenarioCharacterEulerAngles(work->attachedCharacter, &rotation, 0x40000000);
                FTBL.EV_AT_SetPos(work->definition->model, 0x78000000, &position);
                FTBL.EV_AT_SetAngY_0(work->definition->model, 0x78000000, &rotation, 0);
                FTBL.AT_SetLocalBaseChara(work->attachedCharacter, work->definition->model);
            }
#endif
        }
        if (request->delay)
            FTBL.HLib_DestroyCurrentTask();
    } else
        FTBL.HLib_DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BridgeBendingCallback(void *data) {
    BridgeBendingWork *work = (BridgeBendingWork *)data;
    if (work) {
        UpdateBridgePhase(work);
        BendHasiBridge(work);
        UpdateBridgeAttachedCharacter(work);
    } else
        FTBL.HLib_DestroyCurrentTask();
}
#endif

// @verified - p
void ResetBridgeSections(BridgeBendingWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 position = {0, 0, 0};
    Vector3i rotation = {0, 0, 0};
    int index;
    work->phase = 0;
    FTBL.EV_AT_SetPos(work->definition->character, 0x78000000, &work->position);
    for (index = 0; index < work->pairCount; index++) {
        position.x = work->definition->sectionWidth;
        FTBL.scenApplyPosOrRotToChildId(work->definition->character, work->definition->parts[index], &position, &rotation, 0);
        position.x = -work->definition->sectionWidth;
        FTBL.scenApplyPosOrRotToChildId(work->definition->character, work->definition->parts[index + work->pairCount], &position, &rotation, 0);
    }

#else

    Vector3 position{};
    Vector3i rotation{};
    work->phase = 0;
    EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, work->position);
    for (std::int32_t index = 0; index < work->pairCount; ++index) {
        position.x = work->definition->sectionWidth;
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index]), &position, &rotation,
            EventCharacterPartTransformMode::Absolute);
        position.x = -work->definition->sectionWidth;
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index + work->pairCount]), &position,
            &rotation, EventCharacterPartTransformMode::Absolute);
    }

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateBridgePhase(BridgeBendingWork *work) {
    if (work->phaseStep)
        work->phase = (int)((float)work->phase + (float)work->phaseStep * work->tickFactor);
}
#endif

// @verified - p
void BendHasiBridge(BridgeBendingWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 position = {0, 0, 0};
    Vector3i rotation;
    int index, angle;
    float height;
    index = 0;
    angle = 0;
    height = 0;
    for (; index < work->pairCount; index++) {
        CalculateBridgeSectionRotation(index, &rotation, work);
        CalculateBridgeSectionPosition(&position, &rotation, work);
        FTBL.scenApplyPosOrRotToChildId(work->definition->character, work->definition->parts[index], &position, &rotation, 0);
        if (index == work->pairCount - 1)
            height = FTBL.CalculateFixedSine(angle + rotation.z) * (work->definition->sectionWidth * .5f) + height;
        else {
            height = FTBL.CalculateFixedSine(angle + rotation.z) * work->definition->sectionWidth + height;
            angle += rotation.z;
        }
        rotation.z = -rotation.z;
        position.x *= -1.0f;
        FTBL.scenApplyPosOrRotToChildId(work->definition->character, work->definition->parts[index + work->pairCount], &position, &rotation, 0);
    }
    position.x = work->position.x;
    position.z = work->position.z;
    position.y = work->position.y - height;
    FTBL.EV_AT_SetPos(work->definition->character, 0x78000000, &position);

#else

    Vector3 position{};
    float height = 0.0f;
    std::uint16_t accumulatedAngle = 0;
    for (std::int32_t index = 0; index < work->pairCount; ++index) {
        Vector3i rotation{};
        rotation.z = static_cast<std::int32_t>(static_cast<float>(work->amplitude / (work->pairCount - index)) * work->scale);
        rotation.z = static_cast<std::int32_t>((static_cast<float>(rotation.z) * (sin_fixed16(static_cast<std::int16_t>(work->phase)) + 1.0f)) * 0.5f);
        position.x = work->definition->sectionWidth;
        position.y = sin_fixed16(static_cast<std::int16_t>(rotation.z)) * (position.x * 0.5f);
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index]), &position, &rotation,
            EventCharacterPartTransformMode::Absolute);
        const std::uint16_t angle = static_cast<std::uint16_t>(accumulatedAngle + static_cast<std::uint16_t>(rotation.z));
        float segmentHeight;
        if (index == work->pairCount - 1)
            segmentHeight = sin_fixed16(static_cast<std::int16_t>(angle)) * (work->definition->sectionWidth * 0.5f);
        else {
            segmentHeight = sin_fixed16(static_cast<std::int16_t>(angle)) * work->definition->sectionWidth;
            accumulatedAngle = angle;
        }
        rotation.z = -rotation.z;
        position.x *= -1.0f;
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index + work->pairCount]), &position,
            &rotation, EventCharacterPartTransformMode::Absolute);
        height = segmentHeight + height;
    }
    position.x = work->position.x;
    position.y = work->position.y - height;
    position.z = work->position.z;
    EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, position);

#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void CalculateBridgeSectionRotation(int index, Vector3i *rotation, BridgeBendingWork *work) {
    rotation->y = 0;
    rotation->x = 0;
    rotation->z = (int)((float)(work->amplitude / (work->pairCount - index)) * work->scale);
    rotation->z = (int)((float)rotation->z * ((FTBL.CalculateFixedSine(work->phase) + 1.0f) * .5f));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void CalculateBridgeSectionPosition(Vector3 *position, Vector3i *rotation, BridgeBendingWork *work) {
    float half = work->definition->sectionWidth * .5f;
    position->x = work->definition->sectionWidth;
    position->y = FTBL.CalculateFixedSine(rotation->z) * half;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void BendQdh1Bridge(BridgeBendingWork *work) {
    Vector3 position{};
    float height = 0.0f;
    std::uint16_t accumulatedAngle = 0;
    for (std::int32_t index = 0; index < work->pairCount; ++index) {
        Vector3i rotation{};
        rotation.z = static_cast<std::int32_t>(static_cast<float>(work->amplitude / (work->pairCount - index)) * work->scale);
        rotation.z *= static_cast<std::int32_t>((sin_fixed16(static_cast<std::int16_t>(work->phase)) + 1.0f) * 0.5f);
        position.x = work->definition->sectionWidth;
        position.y = sin_fixed16(static_cast<std::int16_t>(rotation.z)) * (position.x * 0.5f);
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index]), &position, &rotation,
            EventCharacterPartTransformMode::Absolute);
        const std::uint16_t angle = static_cast<std::uint16_t>(accumulatedAngle + static_cast<std::uint16_t>(rotation.z));
        float segmentHeight;
        if (index == work->pairCount - 1) {
            const double lastHeight =
                static_cast<double>(work->definition->sectionWidth) * 0.5 * static_cast<double>(sin_fixed16(static_cast<std::int16_t>(angle)));
            segmentHeight = static_cast<float>(static_cast<std::int32_t>(lastHeight));
        } else {
            segmentHeight = sin_fixed16(static_cast<std::int16_t>(angle)) * work->definition->sectionWidth;
            accumulatedAngle = angle;
        }
        rotation.z = -rotation.z;
        position.x *= -1.0f;
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index + work->pairCount]), &position,
            &rotation, EventCharacterPartTransformMode::Absolute);
        height = segmentHeight + height;
    }
    position.x = work->position.x;
    position.y = work->position.y - height;
    position.z = work->position.z;
    EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}

// @verified - p
void BendQdh2Bridge(BridgeBendingWork *work) {
    Vector3 position{};
    float height = 0.0f;
    std::uint16_t accumulatedAngle = 0;
    for (std::int32_t index = 0; index < work->pairCount; ++index) {
        Vector3i rotation{};
        rotation.z = static_cast<std::int32_t>((static_cast<float>(work->amplitude) / static_cast<float>(work->pairCount - index)) * work->scale);
        rotation.z *= static_cast<std::int32_t>((sin_fixed16(static_cast<std::int16_t>(work->phase)) + 1.0f) * 0.5f);
        position.x = work->definition->sectionWidth;
        position.y = sin_fixed16(static_cast<std::int16_t>(rotation.z)) * (position.x * 0.5f);
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index]), &position, &rotation,
            EventCharacterPartTransformMode::Absolute);
        const std::uint16_t angle = static_cast<std::uint16_t>(accumulatedAngle + static_cast<std::uint16_t>(rotation.z));
        float segmentHeight;
        if (index == work->pairCount - 1)
            segmentHeight = sin_fixed16(static_cast<std::int16_t>(angle)) * (work->definition->sectionWidth * 0.5f);
        else {
            segmentHeight = sin_fixed16(static_cast<std::int16_t>(angle)) * work->definition->sectionWidth;
            accumulatedAngle = angle;
        }
        rotation.z = -rotation.z;
        position.x *= -1.0f;
        EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index + work->pairCount]), &position,
            &rotation, EventCharacterPartTransformMode::Absolute);
        height = segmentHeight + height;
    }
    position.x = work->position.x;
    position.y = work->position.y - height;
    position.z = work->position.z;
    EV_AT_SetPos(work->definition->character, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}
#endif

// @verified - p
void UpdateBridgeAttachedCharacter(BridgeBendingWork *work) {
#if defined(SHENMUE_EVENT_OVERLAY)

    Vector3 position;
    Vector3i rotation;
    float height, distance;
    int index;
    if (work->attachedCharacter) {
        FTBL.GetCharaPosition(work->definition->character, 0xffffffffU, &position, 0);
        height = position.y;
        FTBL.GetCharaPosition(work->attachedCharacter, 0xffffffffU, &position, 0x40000000);
        distance = __builtin_fabsf(FTBL.CalculatePlanarDistanceBetweenPoints(&position, &work->position));
        if (distance < work->range * .5f) {
            index = 0;
            while (work->definition->sectionWidth < distance) {
                FTBL.scenApplyPosOrRotToChildId(work->definition->character, work->definition->parts[index], &position, &rotation, 2);
                height -= position.y;
                SHENMUE_EVENT_BOUNDARY();
                distance -= work->definition->sectionWidth;
                index++;
            }
            SetBridgeAttachedCharacterHeight(work, height);
        }
#if !defined(SHENMUE_EVENT_BRIDGE_CB00)
        else
            SetBridgeAttachedCharacterHeight(work, work->position.y);
#endif
    }

#else

    if (!work->attachedCharacter.name)
        return;
    Vector3 position;
    EV_GetCharaPosition(work->definition->character, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    float height = position.y;
    EV_GetCharaPosition(work->attachedCharacter, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    float distance = std::fabs(GetPlanarDistance(&position, &work->position));
    if (work->range * 0.5f <= distance) {
        SetBridgeAttachedCharacterHeight(work, work->position.y);
    } else {
        std::int32_t index = 0;
        while (distance > work->definition->sectionWidth) {
            Vector3i rotation;
            EV_scenApplyPosOrRotToPartOf(work->definition->character, static_cast<std::uint16_t>(work->definition->parts[index]), &position, &rotation,
                EventCharacterPartTransformMode::Get);
            ++index;
            height -= position.y;
            distance -= work->definition->sectionWidth;
        }
        EV_GetCharaPosition(work->attachedCharacter, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        position.y = height + work->attachedHeight;
        EV_AT_SetPos(work->attachedCharacter, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    }

#endif
}

// @verified - p
void SetBridgeAttachedCharacterHeight(BridgeBendingWork *work, float height) {
    Vector3 position;
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_EVENT_BRIDGE_CB00)
    Vector3i rotation;
    FTBL.GetCharaPosition(work->attachedCharacter, 0, &position, 0x40000000);
    position.y = height;
    FTBL.EV_AT_SetPos(work->definition->model, 0x78000000, &position);
    FTBL.GetScenarioCharacterEulerAngles(work->attachedCharacter, &rotation, 0x40000000);
    FTBL.EV_AT_SetAngY_0(work->definition->model, 0x78000000, &rotation, 0);
    position.x = 0;
    position.y = 0;
    position.z = 0;
    FTBL.EV_AT_SetPos(work->attachedCharacter, 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(work->attachedCharacter, 0x38000000, &rotation, 0);
#else
    FTBL.GetCharaPosition(work->attachedCharacter, 0xffffffffU, &position, 0x40000000);
    position.y = height + work->attachedHeight;
    FTBL.EV_AT_SetPos(work->attachedCharacter, 0x78000000, &position);
#endif
#else
    EV_GetCharaPosition(work->attachedCharacter, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    position.y = height + work->attachedHeight;
    EV_AT_SetPos(work->attachedCharacter, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void QueueBridgeEnd(int delay) {
    if (delay) {
        HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(BridgeEndCallback, 6, 11, 4, TASK_EVNT);
        int *cleanup;
        if (task && (cleanup = FTBL.HLib_GetTaskParameter(task))) {
            *cleanup = 1;
            FTBL.HLib_SetupTimedTask(task, delay);
        }
    } else {
        int cleanup;
        cleanup = 0;
        BridgeEndCallback(&cleanup);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void BridgeEndCallback(void *data) {
    int *cleanup = (int *)data;
    BridgeBendingWork *work;
    if (cleanup) {
        if (bridgeBendingTask && (work = FTBL.HLib_GetTaskParameter(bridgeBendingTask))) {
            ResetBridgeSections(work);
            FTBL.EV_AT_SetPos(work->definition->character, 0x78000000, &work->position);
            FTBL.EV_AT_SetAngY_0(work->definition->character, 0x78000000, &work->rotation, 0);
#if defined(SHENMUE_EVENT_BRIDGE_CB00)
            if (work->attachedCharacter)
                FTBL.AT_SetLocalBaseChara(work->attachedCharacter, 0xffffffffU);
#endif
            FTBL.HLib_DestroyTaskInternal(bridgeBendingTask);
            bridgeBendingTask = 0;
        }
        if (*cleanup)
            FTBL.HLib_DestroyCurrentTask();
    } else
        FTBL.HLib_DestroyCurrentTask();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_EVENT_BRIDGE_CB00)
void SetBridgeAttachedHeightOffset(float height) {
    BridgeBendingWork *work = FTBL.HLib_GetTaskParameter(bridgeBendingTask);
    if (work)
        work->attachedHeight = height;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
