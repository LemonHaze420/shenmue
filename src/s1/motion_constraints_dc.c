#include "shenmue_dc.h"
#include "s1/motion_evaluation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#include "s1/motion_constraints_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_registry_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#elif defined(SHENMUE_S1_SHC)
#include "s1/task/scen/scen_dc.h"
#endif
#include <mathf.h>
#include "s1/motion_adjust_dc.h"

static float ConstraintDot(const Vector3 *first, const Vector3 *second);
#pragma inline(ConstraintDot)

static float ConstraintDot(const Vector3 *first, const Vector3 *second) {
    float result = first->y * second->y;
    result = __builtin_fmaf(first->x, second->x, result);
    result = __builtin_fmaf(first->z, second->z, result);
    return result;
}

int32_t MOTN_ConstraintParentNode(int32_t nodeId) {
    int32_t parent = 0;
    switch (nodeId) {
    case 3:
        parent = 1;
        break;
    case 6:
        parent = 4;
        break;
    case 11:
        parent = 8;
        break;
    case 17:
        parent = 14;
        break;
    case 26:
        parent = 23;
        break;
    case 33:
        parent = 30;
        break;
    }
    return parent;
}

void DecodeSequenceConstraintRecord(const SequenceNodeConstraintRecord *record, MotionNodeConstraintWorkspace *output) {
    output->endpoints[0].sourceId = record->sourceId;
    output->endpoints[1].sourceId = record->sourceId;
    output->endpoints[0].nodeId = kSequenceEndpointNodeMap[record->endpointNode[0]];
    output->endpoints[1].nodeId = kSequenceEndpointNodeMap[record->endpointNode[1]];
    output->endpoints[0].radius = F16ToF32(record->endpointRadius[0]);
    output->endpoints[1].radius = F16ToF32(record->endpointRadius[1]);
    output->states[0].nodeId = kSequenceStateNodeMap[record->stateNode[0]];
    output->states[1].nodeId = kSequenceStateNodeMap[record->stateNode[1]];
    output->states[0].radiusBias = F16ToF32(record->stateRadiusBias[0]);
    output->states[1].radiusBias = F16ToF32(record->stateRadiusBias[1]);
    output->states[0].mode = record->stateMode[0];
    output->states[1].mode = record->stateMode[1];
}

void MOTM_UpdateSequenceNodeConstraints(const SequenceNodeConstraintRecord *records, int32_t count) {
    CharacterIterator iterator;
    const int32_t frame = SCNC_GetFrameIndex();
    if (frame < 0)
        return;

    CHAR_BeginIterator(&iterator, 0);
    while ((&iterator)->current) {
        Character *const character = (&iterator)->current;
        if (MOTM_HasComponent(character) == 1) {
            int32_t index;
#if SHENMUE_IS_S1
            MotionInformationWork *const motion = MOTN_getMOTM(character);
#else
            MotionInformationPrefix *const motion = MOTN_getMOTM(character);
#endif
            motion->nodeOffsetPairCursor = nullptr;
            for (index = 0; index < count; ++index) {
                if (SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character) ==
                    records[index].characterId) {
                    if (frame == records[index].startFrame) {
                        MOTM_SequenceConstraintDiagnostic(records[index].characterId);
                        if (!motion->nodeConstraints)
                            motion->nodeConstraints = ((MotionNodeConstraintWorkspace *)(UNFO_AllocateZeroedMemory(sizeof(*motion->nodeConstraints))));
                        DecodeSequenceConstraintRecord(&records[index], motion->nodeConstraints);
                    }
                    if (frame == records[index].endFrame) {
                        MOTM_SequenceConstraintDiagnostic(records[index].characterId);
                        UNFO_FreeMemory(motion->nodeConstraints);
                        motion->nodeConstraints = nullptr;
                    }
                }
            }
        }
        CHAR_NextIterator(&iterator);
    }
}

void MOTM_ApplySequenceNodeConstraints(const void *payload) {
    if (payload) {
        const uint32_t *words = payload;
        const uint32_t count = *++words;
        ++words;
        MOTM_UpdateSequenceNodeConstraints((const SequenceNodeConstraintRecord *)words, count);
    }
}

#if defined(SHENMUE_S1_SHC)

#if SHENMUE_IS_DEMO
void MOTN_InitializeAnkleConstraints(MotionInformationPrefix *motion) {
#else
void MOTN_InitializeAnkleConstraints(MotionInformationWork *motion) {
#endif
    int16_t index;
    if (!motion->nodeConstraints)
        motion->nodeConstraints = ((MotionNodeConstraintWorkspace *)(UNFO_AllocateZeroedMemory(sizeof(*motion->nodeConstraints))));
    motion->nodeConstraints->states[0].nodeId = 17;
    motion->nodeConstraints->states[0].radiusBias = 0.04f;
    motion->nodeConstraints->states[1].nodeId = 11;
    motion->nodeConstraints->states[1].radiusBias = 0.04f;
    for (index = 0; index < 2; ++index) {
        motion->nodeConstraints->endpoints[index].position.x = 0.0f;
        motion->nodeConstraints->endpoints[index].position.y = 0.0f;
        motion->nodeConstraints->endpoints[index].position.z = 0.0f;
        motion->nodeConstraints->endpoints[index].radius = 0.299999995f;
        motion->motionFlags = 0;
    }
}

#if SHENMUE_IS_DEMO
void MOTN_FreeNodeConstraints(MotionInformationPrefix *motion) {
#else
void MOTN_FreeNodeConstraints(MotionInformationWork *motion) {
#endif
    if (motion->nodeConstraints) {
        UNFO_FreeMemory(motion->nodeConstraints);
        motion->nodeConstraints = nullptr;
    }
}
#endif

int32_t CalculateMidPoint(const float *first, const Vector3 *second, const Vector3 *point, float *output) {
    float lineLength;
    float pointLength;
    float cosine;
    float parameter;
    float line[3];
    float offset[3];
    line[0] = second->x - first[0];
    line[1] = second->y - first[1];
    line[2] = second->z - first[2];
    offset[0] = point->x - first[0];
    offset[1] = point->y - first[1];
    offset[2] = point->z - first[2];
    if (SHEN_FABS(line[0]) < 1.1920929e-07f && SHEN_FABS(line[1]) < 1.1920929e-07f && SHEN_FABS(line[2]) < 1.1920929e-07f &&
        SHEN_FABS(offset[0]) < 1.1920929e-07f && SHEN_FABS(offset[1]) < 1.1920929e-07f && SHEN_FABS(offset[2]) < 1.1920929e-07f) {
        output[0] = first[0];
        output[1] = first[1];
        output[2] = first[2];
        output[3] = 0.0f;
    }
    lineLength = __builtin_sqrtf(line[1] * line[1] + line[0] * line[0] + line[2] * line[2]);
    pointLength = __builtin_sqrtf(offset[1] * offset[1] + offset[0] * offset[0] + offset[2] * offset[2]);
    cosine = (line[1] * offset[1] + line[0] * offset[0] + line[2] * offset[2]) / (lineLength * pointLength);
    parameter = (pointLength * cosine) / lineLength;
    output[0] = parameter * line[0] + first[0];
    output[1] = parameter * line[1] + first[1];
    output[2] = parameter * line[2] + first[2];
    output[3] = parameter;
    return 0;
}

int32_t CalculateMidPointBetweenVectors(const float *first, const Vector3 *second, const Vector3 *point, float *output) {
    float line[3];
    float parameter;
    line[0] = second->x - first[0];
    line[1] = second->y - first[1];
    line[2] = second->z - first[2];
    CalculateMidPoint(first, second, point, output);
    parameter = output[3];
    if (!(parameter > 0.0f)) {
        output[0] = first[0];
        output[1] = first[1];
        output[2] = first[2];
        output[3] = 0.0f;
    } else if (!(parameter < 1.0f)) {
        output[0] = first[0] + line[0];
        output[1] = first[1] + line[1];
        output[2] = first[2] + line[2];
        output[3] = 1.0f;
    } else {
        output[0] = parameter * line[0] + first[0];
        output[1] = parameter * line[1] + first[1];
        output[2] = parameter * line[2] + first[2];
    }
    return 0;
}

#if SHENMUE_IS_DEMO
uint32_t MOTN_SelectContainingConstraintEndpoint(MotionInformationPrefix *motion, Vector4 *output) {
#else
uint32_t MOTN_SelectContainingConstraintEndpoint(MotionInformationWork *motion, Vector4 *output) {
#endif
    Vector3 delta[1];
    float distance;
    float firstRadius;
    float secondRadius;
    delta->x = motion->nodeConstraints->endpoints[1].position.x - motion->nodeConstraints->endpoints[0].position.x;
    delta->y = motion->nodeConstraints->endpoints[1].position.y - motion->nodeConstraints->endpoints[0].position.y;
    delta->z = motion->nodeConstraints->endpoints[1].position.z - motion->nodeConstraints->endpoints[0].position.z;
    firstRadius = motion->nodeConstraints->endpoints[0].radius;
    secondRadius = motion->nodeConstraints->endpoints[1].radius;
    distance = __builtin_sqrtf(ConstraintDot(delta, delta));
    if (!(distance + secondRadius > firstRadius)) {
        output->x = motion->nodeConstraints->endpoints[0].position.x;
        output->y = motion->nodeConstraints->endpoints[0].position.y;
        output->z = motion->nodeConstraints->endpoints[0].position.z;
        output->w = firstRadius;
        return 0;
    }
    if (!(distance + firstRadius > secondRadius)) {
        output->x = motion->nodeConstraints->endpoints[1].position.x;
        output->y = motion->nodeConstraints->endpoints[1].position.y;
        output->z = motion->nodeConstraints->endpoints[1].position.z;
        output->w = secondRadius;
        return 1;
    }
    return 255;
}

#if SHENMUE_IS_DEMO
void MOTN_ResolveConstraintEndpoint(MotionInformationPrefix *motion, MotionConstraintEndpoint *endpoint) {
#else
void MOTN_ResolveConstraintEndpoint(MotionInformationWork *motion, MotionConstraintEndpoint *endpoint) {
#endif
    CharacterIterator iterator;
    CHAR_BeginIterator(&iterator, 0);
    while ((&iterator)->current) {
        Character *const character = (&iterator)->current;
        if (SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character) == endpoint->sourceId) {
#if SHENMUE_IS_S1
            MotionInformationWork *selected;
#else
            MotionInformationPrefix *selected;
#endif
            if (MOTM_HasComponent(character) != 1)
                return;
            selected = MOTN_getMOTM(character);
#if SHENMUE_IS_S1
            MOTN_GetNodePosition(endpoint->nodeId, ((MotionNodeRuntime *)(selected->previousNodes)), &endpoint->position);
#else
            MOTN_GetNodePosition(endpoint->nodeId, selected->previousNodes, &endpoint->position);
#endif
            return;
        }
        CHAR_NextIterator(&iterator);
    }
#if SHENMUE_IS_S1
    MOTN_GetNodePosition(0, ((MotionNodeRuntime *)(motion->previousNodes)), &endpoint->position);
#else
    MOTN_GetNodePosition(0, motion->previousNodes, &endpoint->position);
#endif
}

#if SHENMUE_IS_DEMO
void MOTN_SolveNodeConstraints(MotionInformationPrefix *motion) {
#else
void MOTN_SolveNodeConstraints(MotionInformationWork *motion) {
#endif
    int32_t stateIndex;
    int32_t anyInside = 0;
    uint32_t contained;
    MotionNodeRuntime *node;
    union MotionConstraintPoint nearest;
    float radius;
    float reachSquared;
    float distanceSquared;
    float scale;
    Vector3 offset;
    Vector3 axis;
    Vector3 foot;
    Vector3 anchor[1];
    float length;
    Vector3 radial;
    float radialSquared;
    if (!motion->nodeConstraints)
        return;
    MOTN_ResolveConstraintEndpoint(motion, &motion->nodeConstraints->endpoints[0]);
    MOTN_ResolveConstraintEndpoint(motion, &motion->nodeConstraints->endpoints[1]);
    for (stateIndex = 0; stateIndex < 2; stateIndex++) {
#if SHENMUE_IS_S1
        node = MOTN_FindNode(motion->nodeConstraints->states[stateIndex].nodeId, ((MotionNodeRuntime *)(motion->activeNodes)));
#else
        node = MOTN_FindNode(motion->nodeConstraints->states[stateIndex].nodeId, motion->cachedNodes);
#endif
        if (node) {
            CalculateMidPointBetweenVectors((const float *)&motion->nodeConstraints->endpoints[0].position, &motion->nodeConstraints->endpoints[1].position, &node->effectorPosition, nearest.components);
            if ((contained = MOTN_SelectContainingConstraintEndpoint(motion, &nearest.point)) != 255)
                radius = motion->nodeConstraints->endpoints[contained].radius;
            else
                radius = (motion->nodeConstraints->endpoints[1].radius - motion->nodeConstraints->endpoints[0].radius) * nearest.components[3] + motion->nodeConstraints->endpoints[0].radius;
            offset.x = node->effectorPosition.x - nearest.components[0];
            offset.y = node->effectorPosition.y - nearest.components[1];
            offset.z = node->effectorPosition.z - nearest.components[2];
            distanceSquared = offset.y * offset.y + offset.x * offset.x + offset.z * offset.z;
            reachSquared = (motion->nodeConstraints->states[stateIndex].radiusBias + radius) * (motion->nodeConstraints->states[stateIndex].radiusBias + radius);
            if (reachSquared > distanceSquared) {
                switch (motion->nodeConstraints->states[stateIndex].mode) {
                case 0:
                    scale = __builtin_sqrtf(reachSquared) / __builtin_sqrtf(distanceSquared);
                    nearest.components[0] = offset.x * scale + nearest.components[0];
                    nearest.components[1] = offset.y * scale + nearest.components[1];
                    nearest.components[2] = offset.z * scale + nearest.components[2];
                    motion->nodeConstraints->states[stateIndex].correction.x = node->effectorPosition.x - nearest.components[0];
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = node->effectorPosition.z - nearest.components[2];
                    break;
                case 5:
                    CAME_GetEyePosition(anchor);
                    CalculateMidPoint((const float *)anchor, &node->effectorPosition, &nearest.position, (float *)&foot);
                    radial.x = nearest.components[0] - foot.x;
                    radial.y = nearest.components[1] - foot.y;
                    radial.z = nearest.components[2] - foot.z;
                    radialSquared = radial.y * radial.y + radial.x * radial.x + radial.z * radial.z;
                    axis.x = anchor->x - foot.x;
                    axis.y = anchor->y - foot.y;
                    axis.z = anchor->z - foot.z;
                    length = __builtin_sqrtf(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
                    scale = __builtin_sqrtf(reachSquared - radialSquared) / length;
                    nearest.components[0] = axis.x * scale + foot.x;
                    nearest.components[1] = axis.y * scale + foot.y;
                    nearest.components[2] = axis.z * scale + foot.z;
                    motion->nodeConstraints->states[stateIndex].correction.x = node->effectorPosition.x - nearest.components[0];
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = node->effectorPosition.z - nearest.components[2];
                    break;
                case 3:
                    anchor->x = node->effectorPosition.x;
                    anchor->y = node->effectorPosition.y + 0.19999999f;
                    anchor->z = node->effectorPosition.z;
                    CalculateMidPoint((const float *)anchor, &node->effectorPosition, &nearest.position, (float *)&foot);
                    radial.x = nearest.components[0] - foot.x;
                    radial.y = nearest.components[1] - foot.y;
                    radial.z = nearest.components[2] - foot.z;
                    radialSquared = radial.y * radial.y + radial.x * radial.x + radial.z * radial.z;
                    axis.x = anchor->x - foot.x;
                    axis.y = anchor->y - foot.y;
                    axis.z = anchor->z - foot.z;
                    length = __builtin_sqrtf(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
                    scale = __builtin_sqrtf(reachSquared - radialSquared) / length;
                    nearest.components[1] = axis.y * scale + foot.y;
                    motion->nodeConstraints->states[stateIndex].correction.x = 0.0f;
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = 0.0f;
                    break;
                case 4:
                    anchor->x = node->effectorPosition.x;
                    anchor->y = node->effectorPosition.y + -0.19999999f;
                    anchor->z = node->effectorPosition.z;
                    CalculateMidPoint((const float *)anchor, &node->effectorPosition, &nearest.position, (float *)&foot);
                    radial.x = nearest.components[0] - foot.x;
                    radial.y = nearest.components[1] - foot.y;
                    radial.z = nearest.components[2] - foot.z;
                    radialSquared = radial.y * radial.y + radial.x * radial.x + radial.z * radial.z;
                    axis.x = anchor->x - foot.x;
                    axis.y = anchor->y - foot.y;
                    axis.z = anchor->z - foot.z;
                    length = __builtin_sqrtf(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
                    scale = __builtin_sqrtf(reachSquared - radialSquared) / length;
                    nearest.components[1] = axis.y * scale + foot.y;
                    motion->nodeConstraints->states[stateIndex].correction.x = 0.0f;
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = 0.0f;
                    break;
                case 1:
#if SHENMUE_IS_S1
                    MOTN_GetNodePosition(MOTN_ConstraintParentNode(motion->nodeConstraints->states[stateIndex].nodeId), ((MotionNodeRuntime *)(motion->activeNodes)), anchor);
#else
                    MOTN_GetNodePosition(MOTN_ConstraintParentNode(motion->nodeConstraints->states[stateIndex].nodeId), motion->cachedNodes, anchor);
#endif
                    CalculateMidPoint((const float *)anchor, &node->effectorPosition, &nearest.position, (float *)&foot);
                    radial.x = nearest.components[0] - foot.x;
                    radial.y = nearest.components[1] - foot.y;
                    radial.z = nearest.components[2] - foot.z;
                    radialSquared = radial.y * radial.y + radial.x * radial.x + radial.z * radial.z;
                    axis.x = anchor->x - foot.x;
                    axis.y = anchor->y - foot.y;
                    axis.z = anchor->z - foot.z;
                    length = __builtin_sqrtf(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
                    scale = __builtin_sqrtf(reachSquared - radialSquared) / length;
                    nearest.components[0] = axis.x * scale + foot.x;
                    nearest.components[1] = axis.y * scale + foot.y;
                    nearest.components[2] = axis.z * scale + foot.z;
                    motion->nodeConstraints->states[stateIndex].correction.x = node->effectorPosition.x - nearest.components[0];
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = node->effectorPosition.z - nearest.components[2];
                    break;
                case 2:
                    if (!(motion->nodeConstraints->states[stateIndex].flags & 1)) {
                        motion->nodeConstraints->states[stateIndex].persistentOffset.x = node->effectorPosition.x - motion->nodeConstraints->states[stateIndex].previousEffectorPosition.x;
                        motion->nodeConstraints->states[stateIndex].persistentOffset.y = node->effectorPosition.y - motion->nodeConstraints->states[stateIndex].previousEffectorPosition.y;
                        motion->nodeConstraints->states[stateIndex].persistentOffset.z = node->effectorPosition.z - motion->nodeConstraints->states[stateIndex].previousEffectorPosition.z;
                    }
                    anchor->x = node->effectorPosition.x - motion->nodeConstraints->states[stateIndex].persistentOffset.x;
                    anchor->y = node->effectorPosition.y - motion->nodeConstraints->states[stateIndex].persistentOffset.y;
                    anchor->z = node->effectorPosition.z - motion->nodeConstraints->states[stateIndex].persistentOffset.z;
                    CalculateMidPoint((const float *)anchor, &node->effectorPosition, &nearest.position, (float *)&foot);
                    radial.x = nearest.components[0] - foot.x;
                    radial.y = nearest.components[1] - foot.y;
                    radial.z = nearest.components[2] - foot.z;
                    radialSquared = radial.y * radial.y + radial.x * radial.x + radial.z * radial.z;
                    axis.x = anchor->x - foot.x;
                    axis.y = anchor->y - foot.y;
                    axis.z = anchor->z - foot.z;
                    length = __builtin_sqrtf(axis.y * axis.y + axis.x * axis.x + axis.z * axis.z);
                    scale = __builtin_sqrtf(reachSquared - radialSquared) / length;
                    nearest.components[0] = axis.x * scale + foot.x;
                    nearest.components[1] = axis.y * scale + foot.y;
                    nearest.components[2] = axis.z * scale + foot.z;
                    motion->nodeConstraints->states[stateIndex].correction.x = node->effectorPosition.x - nearest.components[0];
                    motion->nodeConstraints->states[stateIndex].correction.y = node->effectorPosition.y - nearest.components[1];
                    motion->nodeConstraints->states[stateIndex].correction.z = node->effectorPosition.z - nearest.components[2];
                    break;
                }
                motion->nodeConstraints->states[stateIndex].flags |= 1;
                anyInside = 1;
            } else {
                motion->nodeConstraints->states[stateIndex].flags &= 0xfe;
            }
            motion->nodeConstraints->states[stateIndex].previousEffectorPosition.x = node->effectorPosition.x;
            motion->nodeConstraints->states[stateIndex].previousEffectorPosition.y = node->effectorPosition.y;
            motion->nodeConstraints->states[stateIndex].previousEffectorPosition.z = node->effectorPosition.z;
            if (anyInside) {
                motion->nodeConstraints->endpoints[0].flags |= 1;
                motion->nodeConstraints->endpoints[1].flags |= 1;
            } else {
                motion->nodeConstraints->endpoints[0].flags &= 0xfffe;
                motion->nodeConstraints->endpoints[1].flags &= 0xfffe;
            }
        }
    }
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
    SHEN_DEBUG_NOP();
}

#if SHENMUE_IS_DEMO
void MOTN_ApplyNodeConstraintCorrections(MotionInformationPrefix *motion) {
#else
void MOTN_ApplyNodeConstraintCorrections(MotionInformationWork *motion) {
#endif
    int32_t stateIndex;
    MotionNodeRuntime *node;
    if (!motion->nodeConstraints)
        return;
    for (stateIndex = 0; stateIndex < 2; ++stateIndex) {
#if SHENMUE_IS_S1
        if ((node = MOTN_FindNode(motion->nodeConstraints->states[stateIndex].nodeId, ((MotionNodeRuntime *)(motion->activeNodes)))) != nullptr) {
#else
        if ((node = MOTN_FindNode(motion->nodeConstraints->states[stateIndex].nodeId, motion->cachedNodes)) != nullptr) {
#endif
            if (motion->nodeConstraints->states[stateIndex].flags & 1) {
                node->effectorPosition.x = node->effectorPosition.x - motion->nodeConstraints->states[stateIndex].correction.x;
                node->effectorPosition.y = node->effectorPosition.y - motion->nodeConstraints->states[stateIndex].correction.y;
                node->effectorPosition.z = node->effectorPosition.z - motion->nodeConstraints->states[stateIndex].correction.z;
            }
        }
    }
}

#if SHENMUE_IS_DEMO
void MOTN_ApplyNodeConstraints(MotionInformationPrefix *motion) {
#else
void MOTN_ApplyNodeConstraints(MotionInformationWork *motion) {
#endif
    MOTN_SolveNodeConstraints(motion);
    MOTN_ApplyNodeConstraintCorrections(motion);
}

#if SHENMUE_IS_DEMO
void MOTN_ApplyNodeOffsetPairs(MotionInformationPrefix *motion) {
#else
void MOTN_ApplyNodeOffsetPairs(MotionInformationWork *motion) {
#endif
    MotionNodeRuntime *node;
    if (!motion->nodeOffsetPairCursor)
        return;
    for (;;) {
#if SHENMUE_IS_DEMO
        if ((node = MOTN_FindNode(((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->nodeId, motion->cachedNodes)) != nullptr) {
#else
        if ((node = MOTN_FindNode(((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->nodeId, ((MotionNodeRuntime *)(motion->activeNodes)))) != nullptr) {
#endif
            node->effectorPosition.x = node->effectorPosition.x - F16ToF32(((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->offset.x);
            node->effectorPosition.y = node->effectorPosition.y - F16ToF32(((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->offset.y);
            node->effectorPosition.z = node->effectorPosition.z - F16ToF32(((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->offset.z);
            motion->nodeConstraints = nullptr;
        }
        if (((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor))->flags & 4U)
            break;
        motion->nodeOffsetPairCursor = ((MotionNodeOffsetPair *)(motion->nodeOffsetPairCursor)) + 1;
    }
    motion->nodeOffsetPairCursor = nullptr;
}

#endif
