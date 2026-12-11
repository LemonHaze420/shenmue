#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_hand_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1
static int32_t DegreesToAngle(float value) {
    return (int32_t)((value * 8192.0f) / 45.0f) & 0xffff;
}
#else
static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}
#endif

#if SHENMUE_IS_DEMO
void OSAG_UpdateNode129(OsageSegment *segment, Mt5Object *model) {
    float motion;
    Vector3 windDirection;
    float wind;
    bool external;
    float hairControl;
    OsageAccessoryState *state;
    float step;
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    motion = OSAG_GetMotionMagnitude(segment);

    wind = OSAG_GetWindMagnitude(&windDirection);

    switch (segment->owner->imageName) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        external = true;
        break;
    default:
        external = false;
        break;
    }
    hairControl = external ? g_osageHairOffset : -1.0f;
    if (hairControl > 0.0f)
        wind = hairControl * 30.0f;
    state = &(segment->u.accessory);
    {
float targetX, targetZ;
    if (segment->owner->imageName == SHEN_NAME4('K', 'O', 'K', '\0')) {
        const int32_t side = (segment->linkFlags & 0x20U) ? 1 : 0;
        const float scaleControl = g_osageAngleControls[side];
        const float xControl = g_osageAngleControls[2 + side * 2];
        const float zControl = g_osageAngleControls[3 + side * 2];
        const bool controlled = scaleControl > 0.0f || xControl != 0.0f || zControl != 0.0f;
        if (segment->linkFlags & 0x1fU) {
            OsageAccessoryState *parent;
            targetX = 0.0f;
            targetZ = 0.0f;
            parent = &(segment->parent->u.accessory);
            if (controlled) {
                state->offsetX = 0.0f;
                state->offsetZ = 0.0f;
            } else {
                const float factor = 1.0999999f;
                state->offsetX = parent->offsetX * factor;
                state->offsetZ = parent->offsetZ * factor;
            }
            state->scale = SHEN_FMA(0.79999995f, parent->scaleProduct, 0.19999999f) / parent->scaleProduct;
            state->scaleProduct = state->scale * parent->scaleProduct;
        } else {
            const float maximumWind = 0.099999994f;
            if (wind > maximumWind)
                wind = maximumWind;
            targetX = hairControl + wind;
            targetZ = motion * 2.0f + wind;
            if (controlled) {
                state->offsetX = xControl;
                state->offsetZ = zControl;
                state->scale = scaleControl > 0.0f ? scaleControl : 1.0f;
            } else {
                Vector3 direction;
                Vector3i rotation;
                HND_GetDisplayedRootRotation(segment->owner->character, side, &rotation);
                rotation.y = ((int16_t)(rotation.y));
                rotation.z = ((int16_t)(rotation.z));
                Matrix4x4_Push(nullptr);
                njUnitMatrix(nullptr);
                CHAR_RotateHierarchyXYZ(0, rotation.y, rotation.z);
                njTranslate(nullptr, -1.0f, 0.0f, 0.0f);

                GetTranslation(&direction);
                Matrix4x4_Pop(1);
                state->offsetX = -(direction.y * 4.5f);
                state->offsetZ = -(direction.z * 4.5f);
                state->scale = 1.0f - SHEN_SQRT(SHEN_FMA(direction.y, direction.y, direction.z * direction.z)) * 0.35f;
            }
            state->scaleProduct = state->scale;
        }
    } else {
        if (external) {
            targetX = hairControl * 2.0f + wind;
            if (targetX > 4.0f)
                targetX = 4.0f;
            targetZ = motion * 3.0f + wind;
            if (targetZ > 3.0f)
                targetZ = 3.0f;
        } else {
            targetX = hairControl * 2.0f + wind;
            targetZ = motion * 4.0f + wind;
        }
        state->offsetX = 0.0f;
        state->offsetZ = 0.0f;
        state->scale = 1.0f;
    }
    step = 0.19999999f;
    OSAG_ApproachWindPhases(segment, step, step, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin(DegreesToAngle(segment->angleX)) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(DegreesToAngle(segment->angleZ)) * segment->windPhaseZ;
    segment->rotation.x = DegreesToAngle(segment->oscillatedAngleX + state->offsetX);
    segment->rotation.y = 0;
    segment->rotation.z = DegreesToAngle(segment->oscillatedAngleZ + state->offsetZ);
    CHAR_RotateHierarchyXYZ(model->rotation.x, model->rotation.y, model->rotation.z);
    njRotateZ(nullptr, segment->rotation.z);
    njRotateX(nullptr, segment->rotation.x);
    njScale(nullptr, 1.0f, state->scale, 1.0f);
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);

}
}
#else

void OSAG_UpdateNode129(OsageSegment *segment, Mt5Object *model) {
    Vector3 windDirection;
    float wind;
    float hairControl;
    float targetX;
    float targetZ;
    float step;
    OsageWork *const work = segment->owner;
    OsageSegment *const parent = segment->parent;
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);

    wind = OSAG_GetWindMagnitude(&windDirection);

    switch (work->imageName) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('M', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        hairControl = g_osageHairOffset;
        break;
    default:
        hairControl = -1.0f;
        break;
    }
    if (hairControl > 1e-06f)
        wind = hairControl * 30.0f;
    targetX = targetZ = OSAG_GetMotionMagnitude(segment);
    segment->u.accessory.offsetZ = 0.0f;
    segment->u.accessory.offsetX = 0.0f;
    segment->u.accessory.scale = 1.0f;
    segment->u.accessory.yawOffset = 0.0f;

    switch (work->imageName) {
    case SHEN_NAME4('K', 'O', 'K', '\0'): {
        const int32_t side = (segment->linkFlags & 0x20U) ? 1 : 0;
        if (segment->linkFlags & 0x1fU) {
            targetX = 0.0f;
            targetZ = 0.0f;
            if (g_osageScaleControls[side] > 1e-06f || g_osageAngleOffsets[side][0] > 1e-06f || g_osageAngleOffsets[side][1] > 1e-06f ||
                g_osageAngleOffsets[side][0] < -1e-06f || g_osageAngleOffsets[side][1] < -1e-06f) {
                segment->u.accessory.offsetZ = 0.0f;
                segment->u.accessory.offsetX = 0.0f;
            } else {
                segment->u.accessory.offsetX = parent->u.accessory.offsetX * 1.0999999f;
                segment->u.accessory.offsetZ = parent->u.accessory.offsetZ * 1.0999999f;
            }
            segment->u.accessory.scale = SHEN_FMA(0.79999995f, parent->u.accessory.scaleProduct, 0.19999999f) / parent->u.accessory.scaleProduct;
            segment->u.accessory.scaleProduct = segment->u.accessory.scale * parent->u.accessory.scaleProduct;
        } else {
            if (wind > 0.099999995f)
                wind = 0.099999995f;
            targetX *= 1.0f;
            targetX += wind;
            if (targetX > 3.0f)
                targetX = 3.0f;
            targetZ *= 2.0f;
            targetZ += wind;
            if (targetZ > 3.0f)
                targetZ = 3.0f;
            if (g_osageScaleControls[side] > 1e-06f || g_osageAngleOffsets[side][0] > 1e-06f || g_osageAngleOffsets[side][1] > 1e-06f ||
                g_osageAngleOffsets[side][0] < -1e-06f || g_osageAngleOffsets[side][1] < -1e-06f) {
                segment->u.accessory.offsetX = g_osageAngleOffsets[side][0];
                segment->u.accessory.offsetZ = g_osageAngleOffsets[side][1];
                if (g_osageScaleControls[side] > 1e-06f)
                    segment->u.accessory.scale = g_osageScaleControls[side];
                else
                    segment->u.accessory.scale = 1.0f;
            } else {
                Vector3 direction;
                Vector3i rotation;
                HND_GetDisplayedRootRotation(work->character, side, &rotation);
                rotation.y = (rotation.y & 0x8000) ? (rotation.y | 0xffff0000) : (rotation.y & 0xffff);
                rotation.z = (rotation.z & 0x8000) ? (rotation.z | 0xffff0000) : (rotation.z & 0xffff);
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                CHAR_RotateHierarchyXYZ(0, rotation.y, rotation.z);
                Matrix4x4_preTranslate(-1.0f, 0.0f, 0.0f);
                GetTranslation(&direction);
                Matrix4x4_Pop(1);
                segment->u.accessory.offsetX = -(direction.y * 4.5f);
                segment->u.accessory.offsetZ = -(direction.z * 4.5f);
                segment->u.accessory.scale = 1.0f - SHEN_SQRT(SHEN_FMA(direction.y, direction.y, direction.z * direction.z)) * 0.35f;
            }
            segment->u.accessory.scaleProduct = segment->u.accessory.scale;
            segment->u.accessory.yawOffset = g_osageAngleOffsets[side][2];
        }
        break;
    }
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('M', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        targetX *= 2.0f;
        targetZ *= 3.0f;
        targetX += wind;
        targetZ += wind;
        if (targetX > 1.5f)
            targetX = 1.5f;
        if (targetZ > 1.5f)
            targetZ = 1.5f;
        segment->u.accessory.offsetX = -1.5f;
        segment->u.accessory.offsetZ = -1.5f;
        break;
    default:
        targetX *= 2.0f;
        targetZ *= 4.0f;
        targetX += wind;
        targetZ += wind;
        break;
    }
    step = 0.19999999f;
    OSAG_ApproachWindPhases(segment, step, step, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin(DegreesToAngle(segment->angleX)) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(DegreesToAngle(segment->angleZ)) * segment->windPhaseZ;
    segment->rotation.x = DegreesToAngle(segment->oscillatedAngleX + segment->u.accessory.offsetX);
    segment->rotation.y = DegreesToAngle(segment->u.accessory.yawOffset);
    segment->rotation.z = DegreesToAngle(segment->oscillatedAngleZ + segment->u.accessory.offsetZ);
    CHAR_RotateHierarchyXYZ(model->rotation.x, model->rotation.y, model->rotation.z);
    njRotateZ(nullptr, segment->rotation.z);
    njRotateX(nullptr, segment->rotation.x);
    njRotateY(nullptr, segment->rotation.y);
    njScale(nullptr, 1.0f, segment->u.accessory.scale, 1.0f);
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
}

#endif

#endif
