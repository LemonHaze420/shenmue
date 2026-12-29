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

#endif

#endif
