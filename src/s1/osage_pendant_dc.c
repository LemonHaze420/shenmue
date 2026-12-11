#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"

float g_osageSharedPhaseX;
float g_osageSharedPhaseZ;
float g_osageSharedTiltX;
float g_osageSharedTiltZ;

#if SHENMUE_IS_DEMO
void OSAG_UpdatePendant(OsageSegment *segment, Mt5Object *model) {
    int16_t index;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 15; index >= 0; --index)
        segment->u.history[index] = index >= 2 ? segment->u.history[index - 2] : index ? segment->oscillatedAngleZ : segment->oscillatedAngleX;
    if (g_osageSharedStateReady) {
        segment->windPhaseX = g_osageSharedPhaseX;
        segment->windPhaseZ = g_osageSharedPhaseZ;
    } else {
        float motion;
        float first;
        float second;
        float step;
        Vector3 direction;
        float wind = OSAG_GetWindMagnitude(&direction);
        const uint32_t name = segment->owner->imageName;
        if ((name == SHEN_NAME4('S', 'I', 'H', '\0') || name == SHEN_NAME4('S', 'I', 'N', '\0') || name == SHEN_NAME4('H', 'G', 'R', '\0') ||
                name == SHEN_NAME4('S', 'I', 'X', '\0') || name == SHEN_NAME4('S', 'I', 'Y', '\0')) &&
            g_osageHairOffset > 0.0f)
            wind = g_osageHairOffset * 30.0f;
        motion = OSAG_GetMotionMagnitude(segment);

        g_osageSharedTiltX = 20.0f;
        g_osageSharedTiltZ = -30.0f;
        switch (name) {
        case SHEN_NAME4('X', '6', '2', '\0'):
            first = (segment->linkFlags & 0x1fU) ? (motion * 2.0f < wind ? wind : motion * 2.0f) : 0.0f;
            second = first;
            break;
        case SHEN_NAME4('Y', 'D', 'A', '\0'):
        case SHEN_NAME4('Y', 'Y', 'I', '\0'):
            first = motion < wind ? wind : motion;
            if (first > 1.5f)
                first = 1.5f;
            second = first;
            break;
        case SHEN_NAME4('H', 'S', 'A', '\0'):
        case SHEN_NAME4('H', 'S', 'B', '\0'):
        case SHEN_NAME4('S', 'H', 'D', '\0'):
        case SHEN_NAME4('H', 'P', 'H', '\0'):
        case SHEN_NAME4('H', 'P', 'I', '\0'):
        case SHEN_NAME4('H', 'P', 'J', '\0'):
        case SHEN_NAME4('K', 'I', 'S', '\0'):
        case SHEN_NAME4('S', 'H', 'Y', '\0'):
            first = (motion < wind ? wind : motion) * 0.25f;
            if (first > 0.5f)
                first = 0.5f;
            second = first;
            break;
        case SHEN_NAME4('H', 'G', 'C', '\0'):
            first = motion < wind ? wind : motion;
            if (first > 1.0f)
                first = 1.0f;
            second = first;
            break;
        case SHEN_NAME4('K', 'O', 'K', '\0'):
            first = 0.0f;
            second = 0.0f;
            break;
        case SHEN_NAME4('N', 'Z', 'M', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('H', 'G', 'S', '\0'):
        case SHEN_NAME4('S', 'E', 'U', '\0'):
        case SHEN_NAME4('H', 'G', 'Y', '\0'):
        case SHEN_NAME4('K', 'H', 'Y', '\0'):
            first = motion < wind ? wind : motion;
            if (first > 1.1999999f)
                first = 1.1999999f;
            second = first;
            break;
        case SHEN_NAME4('O', 'N', 'O', '\0'):
            first = 0.0f;
            second = motion * 0.19999999f;
            wind *= 0.099999994f;
            if (second < wind)
                second = wind;
            if (second > 0.099999994f)
                second = 0.099999994f;
            g_osageSharedTiltX = 10.0f;
            g_osageSharedTiltZ = -15.0f;
            break;
        case SHEN_NAME4('N', 'A', 'T', '\0'):
            first = (motion < wind ? wind : motion) * 0.19999999f;
            if (first > 0.39999998f)
                first = 0.39999998f;
            second = first;
            g_osageSharedTiltX = 8.0f;
            g_osageSharedTiltZ = -12.0f;
            break;
        case SHEN_NAME4('T', 'A', 'T', '\0'):
            first = 0.0f;
            wind *= 0.32999998f;
            second = motion < wind ? wind : motion;
            break;
        default:
            first = motion * 2.0f < wind ? wind : motion * 2.0f;
            second = first;
            break;
        }
        step = 0.19999999f;
        OSAG_ApproachWindPhases(segment, step, step, first, second);
        g_osageSharedPhaseX = segment->windPhaseX;
        g_osageSharedPhaseZ = segment->windPhaseZ;
        g_osageSharedStateReady = 1;
    }
    if (segment->owner->imageName == SHEN_NAME4('X', '6', '2', '\0') && !(segment->linkFlags & 0x1fU)) {
        segment->windPhaseX = 0.0f;
        segment->windPhaseZ = 0.0f;
    }
    OSAG_AdvanceAngles(segment, g_osageSharedTiltX, g_osageSharedTiltZ);
    {
const uint16_t first = ((uint16_t)(((int32_t)((segment->angleX * 8192.0f) / 45.0f))));
    const uint16_t second = ((uint16_t)(((int32_t)((segment->angleZ * 8192.0f) / 45.0f))));
    segment->oscillatedAngleX = njSin(first) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(second) * segment->windPhaseZ;
    if (segment->owner->imageName == SHEN_NAME4('H', 'G', 'C', '\0') && (segment->linkFlags & 0x1fU)) {
        segment->oscillatedAngleX = segment->parent->u.history[0];
        segment->oscillatedAngleZ = segment->parent->u.history[1];
    }
    {
    struct Vector3i initialValue0 = {0};
    initialValue0.x = model->rotation.x + ((uint16_t)(((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f))));
    initialValue0.y = model->rotation.y;
    initialValue0.z = model->rotation.z + ((uint16_t)(((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f))));
    segment->rotation = initialValue0;
}
    OSAG_ApplyEulerTransform(model, segment);

}
}

#else
static int32_t g_osageHairDeltaSuppressed;

void OSAG_UpdatePendant(OsageSegment *segment, Mt5Object *model) {
    int16_t index;
    OsageWork *const work = segment->owner;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
        ((Vector2 *)&segment->oscillatedAngleX)[index].x = ((Vector2 *)&segment->oscillatedAngleX)[index - 1].x;
        ((Vector2 *)&segment->oscillatedAngleX)[index].y = ((Vector2 *)&segment->oscillatedAngleX)[index - 1].y;
    }
    if (g_osageSharedStateReady) {
        segment->windPhaseX = g_osageSharedPhaseX;
        segment->windPhaseZ = g_osageSharedPhaseZ;
    } else {
        float motion;
        float first;
        float second;
        float tiltX;
        float tiltZ;
        float step;
        Vector3 direction;
        float wind = OSAG_GetWindMagnitude(&direction);
        float control;
        switch (work->imageName) {
        case SHEN_NAME4('S', 'I', 'H', '\0'):
        case SHEN_NAME4('S', 'I', 'N', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('M', 'G', 'R', '\0'):
        case SHEN_NAME4('S', 'I', 'X', '\0'):
        case SHEN_NAME4('S', 'I', 'Y', '\0'):
            control = g_osageHairOffset;
            break;
        case SHEN_NAME4('N', 'Z', 'M', '\0'):
        case SHEN_NAME4('H', 'G', 'N', '\0'):
            control = g_osageHairDelta < 0.0f ? -g_osageHairDelta : g_osageHairDelta;
            break;
        default:
            control = -1.0f;
            break;
        }
        if (control > 1e-06f)
            wind = control * 30.0f;
        motion = OSAG_GetMotionMagnitude(segment);

        tiltX = 20.0f;
        tiltZ = -30.0f;
        switch (work->imageName) {
        case SHEN_NAME4('T', 'A', 'T', '\0'):
            first = 0.0f;
            wind *= 0.32999998f;
            second = motion;
            if (wind > second)
                second = wind;
            break;
        case SHEN_NAME4('O', 'N', 'O', '\0'):
            first = 0.0f;
            second = motion * 0.19999999f;
            wind *= 0.099999995f;
            if (wind > second)
                second = wind;
            if (second > 0.099999995f)
                second = 0.099999995f;
            tiltX = 10.0f;
            tiltZ = -15.0f;
            break;
        case SHEN_NAME4('X', '6', '2', '\0'):
            first = motion * 2.0f;
            if (wind > first)
                first = wind;
            second = first;
            break;
        case SHEN_NAME4('Y', 'D', 'A', '\0'):
        case SHEN_NAME4('Y', 'Y', 'I', '\0'):
        case SHEN_NAME4('M', 'C', 'Z', '\0'):
        case SHEN_NAME4('J', 'O', 'J', 'L'):
        case SHEN_NAME4('J', 'O', 'J', 'M'):
            first = motion;
            if (wind > first)
                first = wind;
            if (first > 1.5f)
                first = 1.5f;
            second = first;
            break;
        case SHEN_NAME4('H', 'S', 'A', '\0'):
        case SHEN_NAME4('H', 'S', 'B', '\0'):
        case SHEN_NAME4('S', 'H', 'D', '\0'):
        case SHEN_NAME4('H', 'P', 'H', '\0'):
        case SHEN_NAME4('H', 'P', 'I', '\0'):
        case SHEN_NAME4('H', 'P', 'J', '\0'):
        case SHEN_NAME4('H', 'H', 'M', '\0'):
        case SHEN_NAME4('H', 'H', 'N', '\0'):
        case SHEN_NAME4('K', 'I', 'S', '\0'):
        case SHEN_NAME4('H', 'H', 'T', '\0'):
        case SHEN_NAME4('H', 'H', 'Y', '\0'):
        case SHEN_NAME4('S', 'H', 'Y', '\0'):
            first = motion;
            if (wind > first)
                first = wind;
            first *= 0.25f;
            if (first > 0.5f)
                first = 0.5f;
            second = first;
            break;
        case SHEN_NAME4('N', 'A', 'T', '\0'):
            first = motion;
            if (wind > first)
                first = wind;
            first *= 0.19999999f;
            if (first > 0.39999998f)
                first = 0.39999998f;
            second = first;
            tiltX = 8.0f;
            tiltZ = -12.0f;
            break;
        case SHEN_NAME4('H', 'G', 'C', '\0'):
        case SHEN_NAME4('K', 'R', 'N', '\0'):
            first = motion;
            if (wind > first)
                first = wind;
            if (first > 1.0f)
                first = 1.0f;
            second = first;
            tiltX = 16.0f;
            tiltZ = -24.0f;
            break;
        case SHEN_NAME4('H', 'G', 'N', '\0'):
            first = motion;
            if (wind > first)
                first = wind;
            if (first > 0.5f)
                first = 0.5f;
            second = first;
            tiltX = 16.0f;
            tiltZ = -24.0f;
            break;
        case SHEN_NAME4('R', 'F', 'D', '\0'):
        case SHEN_NAME4('J', 'M', 'F', '\0'):
        case SHEN_NAME4('N', 'Z', 'M', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('M', 'G', 'R', '\0'):
        case SHEN_NAME4('H', 'G', 'S', '\0'):
        case SHEN_NAME4('S', 'E', 'U', '\0'):
        case SHEN_NAME4('H', 'G', 'Y', '\0'):
        case SHEN_NAME4('K', 'H', 'Y', '\0'):
            first = motion;
            if (wind > first)
                first = wind;
            if (first > 1.19999995f)
                first = 1.19999995f;
            second = first;
            break;
        case SHEN_NAME4('K', 'O', 'K', '\0'):
            first = 0.0f;
            second = 0.0f;
            break;
        case SHEN_NAME4('Y', 'A', 'A', '\0'):
            second = motion * 2.0f;
            if (wind > second)
                second = wind;
            first = second * 2.0f;
            break;
        default:
            first = motion * 2.0f;
            if (wind > first)
                first = wind;
            second = first;
            break;
        }
        if (work->imageName == SHEN_NAME4('N', 'Z', 'M', '\0')) {
            const float delta = g_osageHairDelta < 0.0f ? -g_osageHairDelta : g_osageHairDelta;
            if (delta > 1e-06f) {
                second = wind;
                if (wind > 5.0f)
                    second = 5.0f;
                tiltX = 16.0f;
                tiltZ = -24.0f;
            }
        }
        step = 0.19999999f;
        OSAG_ApproachWindPhases(segment, step, step, first, second);
        g_osageSharedPhaseX = segment->windPhaseX;
        g_osageSharedPhaseZ = segment->windPhaseZ;
        g_osageSharedTiltX = tiltX;
        g_osageSharedTiltZ = tiltZ;
        g_osageSharedStateReady = 1;
    }
    if (work->imageName == SHEN_NAME4('X', '6', '2', '\0') && !(segment->linkFlags & 0x1f)) {
        segment->windPhaseZ = 0.0f;
        segment->windPhaseX = 0.0f;
    }
    if (work->imageName == SHEN_NAME4('R', 'F', 'D', '\0')) {
        switch (segment->linkFlags & 0x1f) {
        case 0:
            segment->windPhaseZ = 0.0f;
            segment->windPhaseX = 0.0f;
            break;
        case 2:
            segment->windPhaseX *= 1.19999995f;
            segment->windPhaseZ *= 1.19999995f;
            break;
        }
    }
    OSAG_AdvanceAngles(segment, g_osageSharedTiltX, g_osageSharedTiltZ);
    segment->oscillatedAngleX = njSin(((int32_t)((segment->angleX * 8192.0f) / 45.0f)) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(((int32_t)((segment->angleZ * 8192.0f) / 45.0f)) & 0xffff) * segment->windPhaseZ;
    if (work->imageName == SHEN_NAME4('H', 'G', 'C', '\0') && (segment->linkFlags & 0x1f)) {
        segment->oscillatedAngleX = segment->parent->u.history[0];
        segment->oscillatedAngleZ = segment->parent->u.history[1];
    }
    switch (work->imageName) {
    case SHEN_NAME4('N', 'Z', 'M', '\0'):
    case SHEN_NAME4('H', 'G', 'N', '\0'): {
        float delta;
        float tilt;
        int16_t axis;
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z;
        delta = g_osageHairDelta;
        if (segment->linkFlags & 0x1f) {
            axis = 2;
            tilt = segment->oscillatedAngleZ;
            if (g_osageHairDeltaSuppressed)
                delta = 0.0f;
        } else {
            axis = 1;
            tilt = -segment->oscillatedAngleZ;
            g_osageHairDeltaSuppressed = 0;
            delta = -delta;
            if ((g_osageHairDelta > 1e-06f && model->scale.z < -0.049999998f) || (g_osageHairDelta < -1e-06f && model->scale.z > 0.049999998f)) {
                delta = 0.0f;
                g_osageHairDeltaSuppressed = 1;
            }
        }
        (&segment->rotation.x)[axis] = (&model->rotation.x)[axis] + (((int32_t)((tilt * 8192.0f) / 45.0f)) & 0xffff);
        if (delta > 1e-06f || delta < -1e-06f)
            (&segment->rotation.x)[axis] += (((int32_t)((delta * 245760.0f) / 45.0f)) & 0xffff);
        break;
    }
    case SHEN_NAME4('Y', 'A', 'A', '\0'):
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + (((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f)) & 0xffff);
        if (!(segment->linkFlags & 0x1f)) {
            int32_t yaw = work->referenceAngles[1] - work->referenceAngles[0];
            yaw = (yaw & 0x8000) ? (yaw | 0xffff0000) : (yaw & 0xffff);
            if (yaw > 0)
                segment->rotation.x -= yaw / 2;
        }
        break;
    default:
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + (((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f)) & 0xffff);
        break;
    }
    OSAG_ApplyEulerTransform(model, segment);
}
#endif

#endif
