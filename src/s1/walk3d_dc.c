#include "shenmue_dc.h"
#include "s1/walk3d_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <mathf.h>
#include <string.h>

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#pragma inline(Walk3DLength)
#endif
static float Walk3DLength(const Vector3 *value) {
    float squared = value->y * value->y;
    squared = SHEN_FMA(value->x, value->x, squared);
    squared = SHEN_FMA(value->z, value->z, squared);
    return SHEN_SQRT(squared);
}

static void SolveWalk3DArc(Walk3DArc *arc, const Vector3 *corners, float radius);

static void SetWalk3DHeading(Walk3DWork *work, const Vector3 *delta);

static void ComputeWalk3DArcHeading(Walk3DWork *work, const Vector3 *target) {
    const Walk3DArc *arc = &(work->arc);
    Vector3 delta;
    if (arc->tangent.x == 0.0f && arc->tangent.y == 0.0f && arc->tangent.z == 0.0f) {
        delta.x = target->x - work->currentPosition.x;
        delta.y = target->y - work->currentPosition.y;
        delta.z = target->z - work->currentPosition.z;
    } else {
        float alongRadius;
        float alongBinormal;
        Vector3 relative;
        float alongTangent;
        relative.x = work->currentPosition.x - arc->center.x;
        relative.y = work->currentPosition.y - arc->center.y;
        relative.z = work->currentPosition.z - arc->center.z;
        alongTangent = relative.y * arc->tangent.y;
        alongTangent = SHEN_FMA(relative.x, arc->tangent.x, alongTangent);
        alongTangent = SHEN_FMA(relative.z, arc->tangent.z, alongTangent);
        alongRadius = relative.y * arc->radiusAxis.y;
        alongRadius = SHEN_FMA(relative.x, arc->radiusAxis.x, alongRadius);
        alongRadius = SHEN_FMA(relative.z, arc->radiusAxis.z, alongRadius);
        alongBinormal = relative.y * arc->binormal.y;
        alongBinormal = SHEN_FMA(relative.x, arc->binormal.x, alongBinormal);
        alongBinormal = SHEN_FMA(relative.z, arc->binormal.z, alongBinormal);
        alongRadius = -alongRadius;
        alongBinormal = -alongBinormal;
        delta.x = SHEN_FMA(alongBinormal, arc->binormal.x, SHEN_FMA(alongRadius, arc->tangent.x, arc->radiusAxis.x * alongTangent));
        delta.y = SHEN_FMA(alongBinormal, arc->binormal.y, SHEN_FMA(alongRadius, arc->tangent.y, arc->radiusAxis.y * alongTangent));
        delta.z = SHEN_FMA(alongBinormal, arc->binormal.z, SHEN_FMA(alongRadius, arc->tangent.z, arc->radiusAxis.z * alongTangent));
    }
    SetWalk3DHeading(&((*work)), &delta);
}

static void ResetWalk3DArc(Walk3DWork *work, Character *character, int16_t index) {
    Vector3 *current;
    Vector3 *next;
    Vector3 heading;
    work->index = index;
    work->flags |= W3D_NewSegment | W3D_SnapPosition;
    CHAR_SetLocalPosition(character, &work->path[index].position);
    current = &(work->path[index].position);
    next = &(work->path[index + 1].position);
    heading.x = next->x - current->x;
    heading.y = next->y - current->y;
    heading.z = next->z - current->z;
    SetWalk3DHeading(&((*work)), &heading);
}

static void AdvanceWalk3DSegment(Walk3DWork *work, Character *character, Walk3DSegment *segment);

static void HandleWalk3DPhase(Walk3DWork *work, Character *character, Walk3DSegment *segment) {
    const uint32_t phase = (work->flags >> 20) & 7U;
    if (phase == 1) {
        Walk3DPathKey *current;
        float doubledStep;
        float threshold;
        SetWalk3DHeading(&((*work)), &segment->delta);
        current = &(work->path[segment->currentIndex]);
        doubledStep = work->step * 2.0f;
        threshold = current->radius > doubledStep ? current->radius : doubledStep;
        if (!(segment->distance < threshold))
            return;
        work->mode = ((int32_t)(current->event));
        if (segment->currentIndex + 1 < work->count || work->pathEndMode == W3D_Loop) {
            Vector3 corners[2];
            work->flags = (work->flags & ~0x00700000U) | 0x00200000U;
            corners[0] = current->position;
            corners[1] = work->path[segment->nextIndex].position;
            SolveWalk3DArc(&(work->arc), corners, segment->distance);
        } else if (work->pathEndMode == W3D_Stop) {
            work->flags |= W3D_Finished;
        } else if (work->pathEndMode == W3D_Restart) {
            ResetWalk3DArc(&((*work)), character, 0);
        }
    } else if (phase == 2) {
        bool advance;
        const Vector3 *next = &(work->path[segment->nextIndex].position);
        ComputeWalk3DArcHeading(&((*work)), next);
        advance = work->arc.tangent.x == 0.0f && work->arc.tangent.y == 0.0f && work->arc.tangent.z == 0.0f;
        if (!advance)
            advance = work->path[segment->currentIndex].radius == 0.0f;
        if (!advance) {
            float currentDistance;
            float exitDistance;
            Vector3 offset;
            offset.x = next->x - work->currentPosition.x;
            offset.y = next->y - work->currentPosition.y;
            offset.z = next->z - work->currentPosition.z;
            currentDistance = Walk3DLength(&offset);
            offset.x = next->x - work->arc.exitPosition.x;
            offset.y = next->y - work->arc.exitPosition.y;
            offset.z = next->z - work->arc.exitPosition.z;
            exitDistance = Walk3DLength(&offset);
            advance = exitDistance + work->step > currentDistance;
        }
        if (advance) {
            work->index = segment->currentIndex;
            segment->currentIndex = ((int16_t)(segment->currentIndex + 1));
            if (segment->currentIndex >= work->count)
                segment->currentIndex = 0;
            work->flags |= W3D_NewSegment;
        }
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1

float FightingStyle_NegativeSine(uint32_t angle);
float FightingStyle_NegativeCosine(uint32_t angle);

static void CalculateWalk3DDisplacement(const Vector2i *angles, Vector3 *displacement, float step) {
    displacement->x = step * CalculateFixedCosine(angles->y) * FightingStyle_NegativeSine(angles->x);
    displacement->y = step * CalculateFixedSine(angles->y);
    displacement->z = step * CalculateFixedCosine(angles->y) * FightingStyle_NegativeCosine(angles->x);
}

static void ApplyWalk3DMovement(Walk3DWork *work, Character *character) {
    Vector3 displacement;
    Vector3i rotation;
    Vector3i *angles;
    if (((const Walk3DControlFlags *)work)->snapPosition)
        CalculateWalk3DDisplacement((const Vector2i *)&work->yaw, &displacement, 0.0f);
    else
        CalculateWalk3DDisplacement((const Vector2i *)&work->yaw, &displacement, work->step);
    CHAR_SetAccumulatedDisplacement(character, &displacement);

    angles = &rotation;
    CHAR_GetLocalRotation(character, angles);
    if (!((const Walk3DControlFlags *)work)->keepPitch)
        angles->x = work->pitch;
    if (!((const Walk3DControlFlags *)work)->keepYaw)
        angles->y = work->yaw;
    CHAR_SetLocalRotation(character, angles);
}
#else
static void ApplyWalk3DMovement(Walk3DWork *work, Character *character) {
    Vector3i rotation;
    const float step = work->flags & W3D_SnapPosition ? 0.0f : work->step;
    const float pitchCos = CalculateFixedCosine(work->pitch);
    const float x = (step * pitchCos) * -CalculateFixedSine(work->yaw);
    const float y = step * CalculateFixedSine(work->pitch);
    const float z = (step * CalculateFixedCosine(work->pitch)) * -CalculateFixedCosine(work->yaw);
    Vector3 displacement;
    displacement.x = x;
    displacement.y = y;
    displacement.z = z;
    CHAR_SetAccumulatedDisplacement(character, &displacement);

    CHAR_GetLocalRotation(character, &rotation);
    if (!(work->flags & W3D_KeepYaw))
        rotation.y = work->yaw;
    if (!(work->flags & W3D_KeepPitch))
        rotation.x = work->pitch;
    CHAR_SetLocalRotation(character, &rotation);
}
#endif

void W3DW_Callback(Character *character, void *payload) {
    Walk3DWork *work = ((Walk3DWork *)(payload));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    const Walk3DControlFlags *flags = (const Walk3DControlFlags *)work;
    if (!flags->enabled) {
#else
    if (!(work->flags & W3D_Enabled)) {
#endif
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (flags->finished) {
#else
    if (work->flags & W3D_Finished) {
#endif
        const Vector3 displacement = SHEN_ZERO;
        work->mode = -1;
        CHAR_SetAccumulatedDisplacement(character, &displacement);
    } else {
        Walk3DSegment segment;
        work->mode = 0;
        CHAR_GetLocalPosition(character, &work->currentPosition);

        AdvanceWalk3DSegment(&((*work)), character, &(segment));
        HandleWalk3DPhase(&((*work)), character, &(segment));
        ApplyWalk3DMovement(&((*work)), character);
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), flags->selfScheduled && !flags->finished && !flags->disabled ? 1 : 0);
#else
    CHAR_SetComponentActive(
        character, SHEN_NAME_VALUE(COMPONENT_W3DW), (work->flags & W3D_SelfScheduled) && !(work->flags & (W3D_Finished | W3D_Disabled)) ? 1 : 0);
#endif
}

Walk3DWork *W3DW_GetWork(Character *character) {
    Walk3DWork *const work = ((Walk3DWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_W3DW))));
#if SHENMUE_IS_S1
    if (!work) {
#if MATCHING
        volatile uint32_t id;
        id = SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#else
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
    }
#else
    if (!work) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
#endif
    return work;
}

static void SetWalk3DHeading(Walk3DWork *work, const Vector3 *delta) {
    const float horizontal = SHEN_SQRT(SHEN_FMA(delta->x, delta->x, delta->z * delta->z));
#if SHENMUE_IS_S1
    work->pitch = Shenmue_Atan2Fixed(delta->y, horizontal);
    work->yaw = Shenmue_Atan2NegatedFixed(delta->x, delta->z);
#else
    work->pitch = Shenmue_Atan2Fixed(-delta->y, -horizontal);
    work->yaw = Shenmue_Atan2Fixed(delta->x, delta->z);
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
static void BeginWalk3DSegment(Walk3DWork *work, Character *character, Walk3DSegment *segment) {
    ((Walk3DControlFlags *)work)->phase = 1;
    work->arc.previousPosition = work->path[work->index].position;
    work->arc.exitPosition = work->path[segment->currentIndex].position;
}
#endif

static void SolveWalk3DArc(Walk3DArc *arc, const Vector3 *corners, float radius) {
    Vector3 incoming;
    Vector3 outgoing;
    Vector3 centerOffset;
    float length;
    float squaredRadius;
    float denominator;
    incoming.x = arc->previousPosition.x - corners[0].x;
    incoming.y = arc->previousPosition.y - corners[0].y;
    incoming.z = arc->previousPosition.z - corners[0].z;
    outgoing.x = corners[1].x - corners[0].x;
    outgoing.y = corners[1].y - corners[0].y;
    outgoing.z = corners[1].z - corners[0].z;
    length = SHEN_SQRT(incoming.x * incoming.x + incoming.y * incoming.y + incoming.z * incoming.z);
    if (length != 0.0f) {
        const float factor = radius / length;
        incoming.x *= factor;
        incoming.y *= factor;
        incoming.z *= factor;
    }
    length = SHEN_SQRT(outgoing.x * outgoing.x + outgoing.y * outgoing.y + outgoing.z * outgoing.z);
    if (length != 0.0f) {
        const float factor = radius / length;
        outgoing.x *= factor;
        outgoing.y *= factor;
        outgoing.z *= factor;
    }
    arc->exitPosition.x = corners[0].x + outgoing.x;
    arc->exitPosition.y = corners[0].y + outgoing.y;
    arc->exitPosition.z = corners[0].z + outgoing.z;
    squaredRadius = radius * radius;
    denominator = squaredRadius + incoming.x * outgoing.x + incoming.y * outgoing.y + incoming.z * outgoing.z;

    if (denominator > 0.0f) {
        float factor = squaredRadius;
        factor /= denominator;
        centerOffset.x = factor * incoming.x + factor * outgoing.x;
        centerOffset.y = factor * incoming.y + factor * outgoing.y;
        centerOffset.z = factor * incoming.z + factor * outgoing.z;
        arc->tangent.x = incoming.x - centerOffset.x;
        arc->tangent.y = incoming.y - centerOffset.y;
        arc->tangent.z = incoming.z - centerOffset.z;
        arc->radiusAxis = incoming;
        length = SHEN_SQRT(arc->tangent.x * arc->tangent.x + arc->tangent.y * arc->tangent.y + arc->tangent.z * arc->tangent.z);
        if (length != 0.0f) {
            const float factor = 1.0f / length;
            arc->tangent.x *= factor;
            arc->tangent.y *= factor;
            arc->tangent.z *= factor;
        }
        length = SHEN_SQRT(arc->radiusAxis.x * arc->radiusAxis.x + arc->radiusAxis.y * arc->radiusAxis.y + arc->radiusAxis.z * arc->radiusAxis.z);
        if (length != 0.0f) {
            const float factor = -1.0f / length;
            arc->radiusAxis.x *= factor;
            arc->radiusAxis.y *= factor;
            arc->radiusAxis.z *= factor;
        }
    } else {
        centerOffset.x = 0;
        centerOffset.y = 0;
        centerOffset.z = 0;
        arc->tangent.x = 0;
        arc->tangent.y = 0;
        arc->tangent.z = 0;
        arc->radiusAxis.x = 0;
        arc->radiusAxis.y = 0;
        arc->radiusAxis.z = 0;
    }
    arc->center.x = corners[0].x + centerOffset.x;
    arc->center.y = corners[0].y + centerOffset.y;
    arc->center.z = corners[0].z + centerOffset.z;
    arc->binormal.x = arc->tangent.y * arc->radiusAxis.z - arc->tangent.z * arc->radiusAxis.y;
    arc->binormal.y = arc->tangent.z * arc->radiusAxis.x - arc->tangent.x * arc->radiusAxis.z;
    arc->binormal.z = arc->tangent.x * arc->radiusAxis.y - arc->tangent.y * arc->radiusAxis.x;
    length = SHEN_SQRT(arc->binormal.x * arc->binormal.x + arc->binormal.y * arc->binormal.y + arc->binormal.z * arc->binormal.z);
    if (length != 0.0f) {
        const float factor = 1.0f / length;
        arc->binormal.x *= factor;
        arc->binormal.y *= factor;
        arc->binormal.z *= factor;
    }
}

static void AdvanceWalk3DSegment(Walk3DWork *work, Character *character, Walk3DSegment *segment) {
    segment->currentIndex = ((int16_t)(work->index + 1));
    if (segment->currentIndex >= work->count)
        segment->currentIndex = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (((Walk3DControlFlags *)work)->newSegment) {
        ((Walk3DControlFlags *)work)->newSegment = 0;
        BeginWalk3DSegment(work, character, segment);
    }
    if (((Walk3DControlFlags *)work)->snapPosition) {
        CHAR_SetLocalPosition(character, &work->path[work->index].position);
        ((Walk3DControlFlags *)work)->snapPosition = 0;
    }
#else
    if (work->flags & W3D_NewSegment) {
        work->flags &= ~W3D_NewSegment;
        work->flags = (work->flags & ~0x00700000U) | 0x00100000U;
        work->arc.previousPosition = work->path[work->index].position;
        work->arc.exitPosition = work->path[segment->currentIndex].position;
    }
    if (work->flags & W3D_SnapPosition) {
        CHAR_SetLocalPosition(character, &work->path[work->index].position);
        work->flags &= ~W3D_SnapPosition;
    }
#endif
    segment->delta.x = work->arc.exitPosition.x - work->currentPosition.x;
    segment->delta.y = work->arc.exitPosition.y - work->currentPosition.y;
    segment->delta.z = work->arc.exitPosition.z - work->currentPosition.z;
    segment->distance = Walk3DLength(&segment->delta);
    if (segment->currentIndex >= work->count)
        segment->currentIndex = 0;
    segment->nextIndex = ((int16_t)(segment->currentIndex + 1));
    if (segment->nextIndex >= work->count)
        segment->nextIndex = 0;
}

bool W3DW_Allocate(Character *character) {
    Walk3DWork *const work = ((Walk3DWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_W3DW), sizeof(Walk3DWork), W3DW_Callback)));
    if (!work) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return false;
    }
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), 0);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    ((Walk3DControlFlags *)work)->enabled = 0;
#else
    work->flags &= ~W3D_Enabled;
#endif
    return true;
}

#if SHENMUE_IS_S1
static uint32_t GetWalk3DPathEndMode(Walk3DWork *work, int32_t index) {
    const uint32_t marker = *(const uint32_t *)(&work->path[index]);
    if (marker == W3D_Stop || marker == W3D_Restart || marker == W3D_Loop)
        return marker;
    return 0;
}

static Character *FindWalk3DCharacter(ScenarioContext *context, uint32_t id) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, id);
#if MATCHING
    if (!character) {
    }
#endif
    return character;
}

static void SetWalk3DScriptFlags(Walk3DWork *work, uint32_t scriptFlags) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    Walk3DControlFlags *flags = (Walk3DControlFlags *)work;
    flags->fromCurrentPosition = !(scriptFlags & 1);
    flags->selfScheduled = !!(scriptFlags & 2);
    flags->keepYaw = !!(scriptFlags & 8);
    flags->keepPitch = !!(scriptFlags & 16);
#else
    work->flags = scriptFlags & 1U ? work->flags & ~W3D_FromCurrentPosition : work->flags | W3D_FromCurrentPosition;
    work->flags = scriptFlags & 2U ? work->flags | W3D_SelfScheduled : work->flags & ~W3D_SelfScheduled;
    work->flags = scriptFlags & 8U ? work->flags | W3D_KeepPitch : work->flags & ~W3D_KeepPitch;
    work->flags = scriptFlags & 16U ? work->flags | W3D_KeepYaw : work->flags & ~W3D_KeepYaw;
#endif
}
#else
void W3DW_SetupPath(Character *character, Walk3DPathKey *path, uint32_t scriptFlags) {
    int16_t count;
    Walk3DWork *work = &(*W3DW_GetWork(character));
    work->mode = 0;
    work->flags = scriptFlags & 1U ? work->flags & ~W3D_FromCurrentPosition : work->flags | W3D_FromCurrentPosition;
    work->flags = scriptFlags & 2U ? work->flags | W3D_SelfScheduled : work->flags & ~W3D_SelfScheduled;
    work->flags = scriptFlags & 8U ? work->flags | W3D_KeepPitch : work->flags & ~W3D_KeepPitch;
    work->flags = scriptFlags & 16U ? work->flags | W3D_KeepYaw : work->flags & ~W3D_KeepYaw;
    work->flags |= W3D_Enabled;
    work->flags = (work->flags & ~0x00700000U) | 0x00100000U;
    work->flags &= ~W3D_Disabled;
    work->flags &= ~W3D_Finished;
    work->path = path;
    if (!path) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return;
    }
    count = 0;
    for (;;) {
        const uint32_t marker = floatAsU32(path[count].position.x);
        if (marker == W3D_Stop || marker == W3D_Loop || marker == W3D_Restart) {
            work->pathEndMode = ((Walk3DEndMode)(marker));
            break;
        }
        count = ((int16_t)(count + 1));
    }
    work->count = count;
    if (work->flags & W3D_FromCurrentPosition) {
        work->index = -1;
        CHAR_GetLocalPosition(character, &work->arc.previousPosition);
        work->arc.exitPosition = path[0].position;
        work->flags &= ~W3D_NewSegment;
        work->flags &= ~W3D_SnapPosition;
    } else {
        work->index = 0;
        work->flags |= W3D_NewSegment;
        work->flags |= W3D_SnapPosition;
    }
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), 0);
}
#endif

bool W3DW_Activate(Character *character, float step, int32_t *mode) {
    Walk3DWork *work = &(*W3DW_GetWork(character));
    if (!(work->flags & W3D_Enabled)) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
        return false;
    }
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), 1);
    work->step = step;
    (*mode) = work->mode;
    return true;
}

uint32_t W3DW_GetState(Character *character) {
    const Walk3DWork *const work = ((const Walk3DWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_W3DW))));
    if (!work)
        return 5;
    if (!(work->flags & W3D_Enabled))
        return 0;
    if (work->flags & W3D_Finished)
        return 3;
    if (!(work->flags & W3D_SelfScheduled) || !CHAR_IsComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW)))
        return 2;
    return work->flags & W3D_Disabled ? 4 : 1;
}

void W3DW_EditPathPoint(Walk3DPathKey *path, int32_t index, const uint32_t *values) {
    uint32_t field;
    SHEN_BYTE *const destination = ((SHEN_BYTE *)(path + index));
    for (field = 0; field < 5; ++field) {
        if (values[field] != 0xffff5733U)
            memcpy(destination + field * 4, values + field, 4);
    }
}

void W3DW_SetDisabled(Character *character, bool disabled) {
    Walk3DWork *work = &(*W3DW_GetWork(character));
    if (work->flags & W3D_SelfScheduled) {
        work->flags = disabled ? work->flags | W3D_Disabled : work->flags & ~W3D_Disabled;
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), disabled ? 0 : 1);
    } else {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
    }
}

void W3DW_ResetSegment(Character *character, uint16_t index) {
    ResetWalk3DArc(&(*W3DW_GetWork(character)), character, ((int16_t)(index)));
}

#if SHENMUE_IS_S1
void W3DW_ScriptSetupPath(ScenarioContext *context, const uint32_t *parameters) {
    int16_t count;
    uint32_t endMode;
    Character *const character = FindWalk3DCharacter(context, parameters[0]);
    Walk3DWork *const work = W3DW_GetWork(character);
    work->mode = 0;
    SetWalk3DScriptFlags(work, parameters[2]);
    ((uint8_t *)&work->flags)[3] |= 0x80;
    {
        uint8_t *mode = &((uint8_t *)&work->flags)[2];
        *mode = (*mode & 0x8f) | 0x10;
    }
    ((uint8_t *)&work->flags)[3] &= 0xfb;
    ((uint8_t *)&work->flags)[3] &= 0xfd;
    work->path = ((Walk3DPathKey *)(parameters[1]));
    if (!work->path) {
#if MATCHING
        volatile uint32_t id;
        id = SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#else
        SCEN_PromoteCharacterIndexNode(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, character);
#endif
        return;
    }
    count = 0;
    for (;;) {
        endMode = GetWalk3DPathEndMode(work, count);
        if (endMode) {
            work->pathEndMode = ((Walk3DEndMode)(endMode));
            break;
        }
        ++count;
    }
    work->count = count;
    if (((uint8_t *)&work->flags)[3] & 0x40) {
        work->index = -1;
        CHAR_GetLocalPosition(character, &work->arc.previousPosition);
        work->arc.exitPosition = work->path[0].position;
        ((uint8_t *)&work->flags)[3] &= 0xfe;
        ((uint8_t *)&work->flags)[2] &= 0x7f;
    } else {
        work->index = 0;
        ((uint8_t *)&work->flags)[3] |= 1;
        ((uint8_t *)&work->flags)[2] |= 0x80;
    }
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_W3DW), 0);
}
#else
void W3DW_ScriptSetupPath(ScenarioContext *context, const uint32_t *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);
    W3DW_SetupPath(character, ((Walk3DPathKey *)(parameters[1])), parameters[2]);
}
#endif

void W3DW_ScriptActivate(ScenarioContext *context, const uint32_t *parameters) {
    int32_t mode;
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);

    if (W3DW_Activate(character, u32AsFloat(parameters[1]), &mode))
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(mode)));
}

void W3DW_ScriptGetState(ScenarioContext *context, const uint32_t *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);
    SCEN_WriteAccumulatorWord(context, W3DW_GetState(character));
}

void W3DW_ScriptEditPathPoint(ScenarioContext *context, const uint32_t *parameters) {
    W3DW_EditPathPoint(((Walk3DPathKey *)(parameters[0])), ((int32_t)(parameters[1])), parameters + 2);
}

void W3DW_ScriptDisable(ScenarioContext *context, const uint32_t *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);
    W3DW_SetDisabled(character, true);
}

void W3DW_ScriptEnable(ScenarioContext *context, const uint32_t *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);
    W3DW_SetDisabled(character, false);
}

void W3DW_ScriptResetSegment(ScenarioContext *context, const uint32_t *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, parameters[0]);
    W3DW_ResetSegment(character, ((uint16_t)(parameters[1])));
}

#endif
