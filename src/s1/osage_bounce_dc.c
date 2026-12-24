#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include <mathf.h>

void OSAG_UpdateNode141(OsageSegment *segment, Mt5Object *model) {
    float velocity;
    float changed;
    float response;
    float minimum;
    float maximum;
    float target;
    float horizontal;
    float period;
    float delta;
    uint16_t first;
    uint16_t second;
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);

    if (segment->updateFlags & 0xf0U) {
        segment->state = 6;
        segment->motionAccumulator.x = 0.0f;
        segment->motionMagnitude = 0.0f;
        segment->previousEndpoint = segment->localEndpoint;
        velocity = 0.0f;
    } else {
        segment->motionAccumulator.x += njCos(segment->baseRotation) * (segment->localEndpoint.x - segment->previousEndpoint.x) -
            njSin(segment->baseRotation) * (segment->localEndpoint.z - segment->previousEndpoint.z);
        if (--segment->state <= 0) {
            segment->state = 6;
            segment->motionMagnitude = segment->motionAccumulator.x * 5.0f;
            segment->motionAccumulator.x = 0.0f;
        }
        velocity = segment->motionMagnitude * g_osageInverseDelta;
        segment->previousEndpoint = segment->localEndpoint;
    }
    if (((OsageSegmentPairs *)(segment))->pairs[1].x > segment->localEndpoint.y) {
        ((OsageSegmentPairs *)(segment))->pairs[1].x = segment->localEndpoint.y;
        ((OsageSegmentPairs *)(segment))->pairs[2].x = 0.0f;
        ((OsageSegmentPairs *)(segment))->pairs[2].y = 1.0f;
    }
    if (((OsageSegmentPairs *)(segment))->pairs[3].x < segment->localEndpoint.y) {
        ((OsageSegmentPairs *)(segment))->pairs[3].x = segment->localEndpoint.y;
        ((OsageSegmentPairs *)(segment))->pairs[4].x = 0.0f;
        ((OsageSegmentPairs *)(segment))->pairs[4].y = 1.0f;
    }
    ((OsageSegmentPairs *)(segment))->pairs[2].x += g_osageFrameDelta;
    ((OsageSegmentPairs *)(segment))->pairs[4].x += g_osageFrameDelta;
    changed = 1.0f;
#if SHENMUE_IS_S1
    if (!(((OsageSegmentPairs *)(segment))->pairs[2].x < 4.0f) && ((OsageSegmentPairs *)(segment))->pairs[2].y > 0.0f) {
#else
    if (((OsageSegmentPairs *)(segment))->pairs[2].x >= 4.0f && ((OsageSegmentPairs *)(segment))->pairs[2].y > 0.0f) {
#endif
        ((OsageSegmentPairs *)(segment))->pairs[5].x = ((OsageSegmentPairs *)(segment))->pairs[3].x - ((OsageSegmentPairs *)(segment))->pairs[1].x;
        ((OsageSegmentPairs *)(segment))->pairs[3].x = -9999.9999f;
        segment->angleX = 180.0f;
        changed = -1.0f;
        ((OsageSegmentPairs *)(segment))->pairs[2].y = changed;
    }
#if SHENMUE_IS_S1
    if (!(((OsageSegmentPairs *)(segment))->pairs[4].x < 4.0f) && ((OsageSegmentPairs *)(segment))->pairs[4].y > 0.0f) {
#else
    if (((OsageSegmentPairs *)(segment))->pairs[4].x >= 4.0f && ((OsageSegmentPairs *)(segment))->pairs[4].y > 0.0f) {
#endif
        ((OsageSegmentPairs *)(segment))->pairs[5].x = ((OsageSegmentPairs *)(segment))->pairs[3].x - ((OsageSegmentPairs *)(segment))->pairs[1].x;
        ((OsageSegmentPairs *)(segment))->pairs[1].x = 9999.9999f;
        segment->angleX = 0.0f;
        changed = -1.0f;
        ((OsageSegmentPairs *)(segment))->pairs[4].y = changed;
    }
    if (changed < 0.0f) {
        ((OsageSegmentPairs *)(segment))->pairs[6].x = ((OsageSegmentPairs *)(segment))->pairs[4].x - ((OsageSegmentPairs *)(segment))->pairs[2].x;
        if (((OsageSegmentPairs *)(segment))->pairs[6].x < 0.0f)
            ((OsageSegmentPairs *)(segment))->pairs[6].x = -((OsageSegmentPairs *)(segment))->pairs[6].x;
        if (((OsageSegmentPairs *)(segment))->pairs[5].x >= 0.0f && ((OsageSegmentPairs *)(segment))->pairs[5].x < 0.29999999f && ((OsageSegmentPairs *)(segment))->pairs[6].x >= 3.0f && ((OsageSegmentPairs *)(segment))->pairs[6].x < 20.0f) {
            ((OsageSegmentPairs *)(segment))->pairs[7].x = ((OsageSegmentPairs *)(segment))->pairs[5].x;
            ((OsageSegmentPairs *)(segment))->pairs[8].x = ((OsageSegmentPairs *)(segment))->pairs[6].x;
        } else {
            ((OsageSegmentPairs *)(segment))->pairs[7].x = 0.0f;
        }
    }

    switch (segment->owner->imageName) {
    case SHEN_NAME4('S', 'Y', 'E', '\0'):
    case SHEN_NAME4('S', 'Y', 'J', '\0'):
    case SHEN_NAME4('S', 'Y', 'P', '\0'):
        response = 0.049999998f;
        break;
    case SHEN_NAME4('C', 'H', 'J', '\0'):
        response = 0.13f;
        break;
    default:
        response = 0.0f;
        break;
    }
    minimum = 0.00049999997f;
    maximum = 0.005f;
    target = ((OsageSegmentPairs *)(segment))->pairs[7].x * response;
    if (target < minimum)
        target = 0.0f;
    if (target > maximum)
        target = maximum;
    if (segment->windPhaseX < target) {
        segment->windPhaseX = SHEN_FMA(0.001f, g_osageFrameDelta, segment->windPhaseX);
        if (segment->windPhaseX > target)
            segment->windPhaseX = target;
    } else if (segment->windPhaseX > target) {
        segment->windPhaseX -= g_osageFrameDelta * minimum;
        if (segment->windPhaseX < target)
            segment->windPhaseX = target;
    }
    horizontal = target > 0.0f ? (velocity < 0.0f ? -velocity : velocity) : target;
    horizontal *= response;
    if (horizontal < minimum)
        horizontal = 0.0f;
    if (horizontal > maximum)
        horizontal = maximum;
    if (segment->windPhaseZ < horizontal) {
        segment->windPhaseZ = SHEN_FMA(0.001f, g_osageFrameDelta, segment->windPhaseZ);
        if (segment->windPhaseZ > horizontal)
            segment->windPhaseZ = horizontal;
    } else if (segment->windPhaseZ > horizontal) {
        segment->windPhaseZ -= g_osageFrameDelta * minimum;
        if (segment->windPhaseZ < horizontal)
            segment->windPhaseZ = horizontal;
    }
    period = ((OsageSegmentPairs *)(segment))->pairs[8].x * 2.0f;
    if (period < 6.0f)
        period = 12.0f;
    if (period > 40.0f)
        period = 40.0f;
    delta = (g_osageFrameDelta * 360.0f) / period;
    segment->angleX += delta;
#if SHENMUE_IS_S1
    if (!(segment->angleX < 360.0f))
#else
    if (segment->angleX >= 360.0f)
#endif
        segment->angleX -= 360.0f;
    segment->angleZ += delta;
#if SHENMUE_IS_S1
    if (!(segment->angleZ < 360.0f))
#else
    if (segment->angleZ >= 360.0f)
#endif
        segment->angleZ -= 360.0f;
    first = ((uint16_t)(((int32_t)((segment->angleX * 8192.0f) / 45.0f))));
    second = ((uint16_t)(((int32_t)((segment->angleZ * 8192.0f) / 45.0f))));
    segment->oscillatedAngleX = njSin(first) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(second) * segment->windPhaseZ;
    segment->rotation = model->rotation;
    if (!(segment->linkFlags & 0x1fU))
        njTranslate(nullptr, segment->oscillatedAngleX, 0.0f, segment->oscillatedAngleZ);
    OSAG_ApplyEulerTransform(model, segment);
}

#endif
