#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/wind_dc.h"
#include <mathf.h>

void OSAG_SetBaseRotation(OsageSegment *segment, int16_t reference, int32_t offset) {
    if (segment->linkFlags & 0x1f)
        segment->baseRotation = segment->parent->baseRotation;
    else
        segment->baseRotation = offset + segment->owner->referenceAngles[reference];
}

void OSAG_UpdateLocalEndpoint(OsageSegment *segment, Mt5Object *model) {
    const Vector3 *const position = &model->position;
    Matrix4x4_preTranslate(position->x, position->y, position->z);
    GetTranslation(&segment->localEndpoint);
}

void OSAG_ApplyEulerTransform(Mt5Object *model, OsageSegment *segment) {
    const Vector3i *const rotation = &segment->rotation;
    Matrix4x4 *transform;
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
    transform = &segment->transform;
    model->transform = transform;
    GetMatrix(transform);
}

int32_t OSAG_DestroyTaskForWindTask(void) {
    return HLib_DestroyTask(g_windTask);
}

void OSAG_ApplyTransform(Mt5Object *model, OsageSegment *segment) {
    njUnitMatrix(nullptr);
    njTranslate(nullptr, segment->localEndpoint.x, segment->localEndpoint.y, segment->localEndpoint.z);
    njRotateY(nullptr, segment->rotation.y);
    njRotateX(nullptr, segment->rotation.x);
    njRotateZ(nullptr, segment->rotation.z);
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
}

float OSAG_GetMotionMagnitude(OsageSegment *segment) {
    float magnitude;
    if (segment->updateFlags & 0xf0U) {
        Vector3 *accumulator;
        segment->state = 6;
        accumulator = &segment->motionAccumulator;
        accumulator->z = 0.0f;
        accumulator->y = 0.0f;
        accumulator->x = 0.0f;
        segment->motionMagnitude = 0.0f;
        magnitude = 0.0f;
    } else {
        float dx;
        float dy;
        float dz;
        float sine;
        float cosine;
        dx = segment->localEndpoint.x - segment->previousEndpoint.x;
        dy = segment->localEndpoint.y - segment->previousEndpoint.y;
        dz = segment->localEndpoint.z - segment->previousEndpoint.z;
        sine = SinFixed(segment->baseRotation);
        cosine = CosFixed(segment->baseRotation);
        segment->motionAccumulator.x += dx * cosine - dz * sine;
        segment->motionAccumulator.y += dy;
        segment->motionAccumulator.z += SHEN_FMA(sine, dx, dz * cosine);
        if (--segment->state <= 0) {
            float x;
            float y;
            float z;
            segment->state = 6;
            {
                const Vector3 *const accumulator = &segment->motionAccumulator;
                y = accumulator->y * 5.0f;
                x = accumulator->x * 5.0f;
                z = accumulator->z * 5.0f;
            }
            segment->motionMagnitude = SHEN_SQRT(SHEN_FMA(x, x, SHEN_FMA(y, y, z * z)));
            {
                Vector3 *const accumulator = &segment->motionAccumulator;
                accumulator->z = 0.0f;
                accumulator->y = 0.0f;
                accumulator->x = 0.0f;
            }
        }
        magnitude = segment->motionMagnitude * g_osageInverseDelta;
    }
    segment->previousEndpoint = segment->localEndpoint;
    return magnitude;
}

float OSAG_GetWindMagnitude(Vector3 *direction) {
    direction->y = 0.0f;
    direction->x = SinFixed(g_WINDAngle) * g_fWINDIntensity;
    direction->z = CosFixed(g_WINDAngle) * g_fWINDIntensity;
    return SHEN_SQRT(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
}

void OSAG_ApproachWindPhases(OsageSegment *segment, float stepX, float stepZ, float targetX, float targetZ) {
    float second;
    const float first = stepX * g_osageFrameDelta;
    if (segment->windPhaseX > targetX) {
        segment->windPhaseX -= first;
        if (segment->windPhaseX < 0.0f)
            segment->windPhaseX = 0.0f;
    } else {
        segment->windPhaseX += first;
        if (segment->windPhaseX > targetX)
            segment->windPhaseX = targetX;
    }
    second = stepZ * g_osageFrameDelta;
    if (segment->windPhaseZ > targetZ) {
        segment->windPhaseZ -= second;
        if (segment->windPhaseZ < 0.0f)
            segment->windPhaseZ = 0.0f;
    } else {
        segment->windPhaseZ += second;
        if (segment->windPhaseZ > targetZ)
            segment->windPhaseZ = targetZ;
    }
}

void OSAG_AdvanceAngles(OsageSegment *segment, float deltaX, float deltaZ) {
    segment->angleX = SHEN_FMA(g_osageFrameDelta, g_osageRandomX + deltaX, segment->angleX);
#if SHENMUE_IS_S1
    if (!(segment->angleX < 360.0f))
#else
    if (segment->angleX >= 360.0f)
#endif
        segment->angleX -= 360.0f;
    else if (segment->angleX < 0.0f)
        segment->angleX += 360.0f;
    segment->angleZ = SHEN_FMA(g_osageFrameDelta, g_osageRandomZ + deltaZ, segment->angleZ);
#if SHENMUE_IS_S1
    if (!(segment->angleZ < 360.0f))
#else
    if (segment->angleZ >= 360.0f)
#endif
        segment->angleZ -= 360.0f;
    else if (segment->angleZ < 0.0f)
        segment->angleZ += 360.0f;
}

void OSAG_ResetSegment(OsageSegment *segment, Mt5Object *model) {
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
#if SHENMUE_IS_S1
    segment->rotation = model->rotation;
    OSAG_ApplyEulerTransform(model, segment);
#else
    {
    struct Vector3i initialValue0 = {0};
    initialValue0.x = 0;
    initialValue0.y = segment->baseRotation;
    initialValue0.z = 0;
    segment->rotation = initialValue0;
}
    OSAG_ApplyTransform(model, segment);
#endif
}

#endif
