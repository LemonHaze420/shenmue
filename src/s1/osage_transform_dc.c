#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/wind_dc.h"
#include <mathf.h>

#if defined(SHENMUE_S1_SHC)
#pragma inline(DegreesToAngle)
#endif
#if SHENMUE_IS_S1
static int32_t DegreesToAngle(float value) {
    return (int32_t)((value * 8192.0f) / 45.0f) & 0xffff;
}
#else
static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define OSAG_RETAIL_TRANSFORMS 1
#else
#define OSAG_RETAIL_TRANSFORMS 0
#endif

void OSAG_UpdateNode127(OsageSegment *segment, Mt5Object *model) {
#if OSAG_RETAIL_TRANSFORMS
    float motionX, motionZ;
#else
    float motion;
#endif
    float tolerance;
    float length;
    int16_t collides;
    Vector3 position;
    Matrix4x4 transform;
    const Vector3 *offset;
    const Mt5Object *endpoint = model->child;
    OsageWork *const owner = segment->owner;
    if (!endpoint)
        endpoint = model;
    OSAG_SetBaseRotation(segment, 2, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
#if OSAG_RETAIL_TRANSFORMS
    motionX = motionZ = OSAG_GetMotionMagnitude(segment);
    motionX *= 2.0f;
    motionZ *= 4.0f;
    OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motionX, motionZ);
#else
    motion = OSAG_GetMotionMagnitude(segment);
    OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motion * 2.0f, motion * 4.0f);
#endif
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    GetMatrix(&transform);
    collides = 1;
    tolerance = 0.0019999999f;
    length = 1.0f;
#if OSAG_RETAIL_TRANSFORMS
    while (collides) {
        LoadMatrix(&transform);
        {
            int32_t *angle = &segment->rotation.x;
            *angle = model->rotation.x;
        }
#else
    do {
        LoadMatrix(&transform);
        segment->rotation.x = model->rotation.x;
#endif
        segment->rotation.y = model->rotation.y + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
        OSAG_ApplyEulerTransform(model, segment);
        Matrix4x4_Push(nullptr);
        offset = &endpoint->position;
        Matrix4x4_preTranslate(offset->x * length, offset->y * length, offset->z * length);
        GetTranslation(&position);
        Matrix4x4_Pop(1);
        collides = ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance);
        if (collides) {
            if ((segment->oscillatedAngleX -= 3.0f) < -90.0f)
                collides = 0;
            segment->updateFlags |= 1U;
        }
#if OSAG_RETAIL_TRANSFORMS
    }
#else
    } while (collides);
#endif
}

void OSAG_UpdateNode128(OsageSegment *segment, Mt5Object *model) {
    int32_t *pitch;
    float targetX;
    float targetZ;
    OSAG_SetBaseRotation(segment, 2, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    targetX = targetZ = OSAG_GetMotionMagnitude(segment);
    targetX *= 2.0f;
    targetZ *= 4.0f;
    OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    pitch = &segment->rotation.x;
    *pitch = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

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
                const float factor = 1.09999991f;
                state->offsetX = parent->offsetX * factor;
                state->offsetZ = parent->offsetZ * factor;
            }
            state->scale = SHEN_FMA(0.79999996f, parent->scaleProduct, 0.19999999f) / parent->scaleProduct;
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
                Matrix4x4_SetViewMatrixFromEuler(0, rotation.y, rotation.z);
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
    Matrix4x4_SetViewMatrixFromEuler(model->rotation.x, model->rotation.y, model->rotation.z);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_RotateAroundZ_Wrapper(segment->rotation.z);
    Matrix4x4_RotateAroundX_Wrapper(segment->rotation.x);
    Matrix4x4_Scale(1.0f, state->scale, 1.0f);
#else
    njRotateZ(nullptr, segment->rotation.z);
    njRotateX(nullptr, segment->rotation.x);
    njScale(nullptr, 1.0f, state->scale, 1.0f);
#endif
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);

}
}
#else

void OSAG_UpdateNode129(OsageSegment *segment, Mt5Object *model) {
    Vector3 windDirection;
    const Vector2 *pairs;
    int32_t *pitch;
    float wind;
    float hairControl;
    float targetX;
    float targetZ;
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
    {
        Vector2 *offset = &((OsageSegmentPairs *)segment)->pairs[1];
        offset->y = 0.0f;
        offset->x = 0.0f;
    }
    segment->u.accessory.scale = 1.0f;
    segment->u.accessory.yawOffset = 0.0f;

    switch (work->imageName) {
    case SHEN_NAME4('K', 'O', 'K', '\0'): {
        const int32_t side = (segment->linkFlags & 0x20U) ? 1 : 0;
        if (segment->linkFlags & 0x1fU) {
            targetX = targetZ = 0.0f;
            if (g_osageScaleControls[side] > 1e-06f || g_osageAngleOffsets[side][0] > 1e-06f || g_osageAngleOffsets[side][1] > 1e-06f ||
                g_osageAngleOffsets[side][0] < -1e-06f || g_osageAngleOffsets[side][1] < -1e-06f) {
                Vector2 *offset = &((OsageSegmentPairs *)segment)->pairs[1];
                offset->y = 0.0f;
                offset->x = 0.0f;
            } else {
                segment->u.accessory.offsetX = parent->u.accessory.offsetX * 1.09999991f;
                segment->u.accessory.offsetZ = parent->u.accessory.offsetZ * 1.09999991f;
            }
            segment->u.accessory.scale = SHEN_FMA(0.79999996f, parent->u.accessory.scaleProduct, 0.19999999f) / parent->u.accessory.scaleProduct;
            {
                Vector2 *scale = &((OsageSegmentPairs *)segment)->pairs[2];
                scale->y = scale->x * parent->u.accessory.scaleProduct;
            }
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
                Vector3i *const angles = &rotation;
                int32_t *yaw;
                int32_t *roll;
                HND_GetDisplayedRootRotation(work->character, side, angles);
                yaw = &angles->y;
                *yaw = (*yaw & 0x8000) ? (*yaw | 0xffff0000) : (*yaw & 0xffff);
                roll = &angles->z;
                *roll = (*roll & 0x8000) ? (*roll | 0xffff0000) : (*roll & 0xffff);
                Matrix4x4_Push(nullptr);
                UnitCurrentMatrix();
                Matrix4x4_SetViewMatrixFromEuler(0, *yaw, *roll);
                Matrix4x4_preTranslate(-1.0f, 0.0f, 0.0f);
                GetTranslation(&direction);
                Matrix4x4_Pop(1);
                segment->u.accessory.offsetX = -(direction.y * 4.5f);
                segment->u.accessory.offsetZ = -(direction.z * 4.5f);
                segment->u.accessory.scale = 1.0f - SHEN_SQRT(SHEN_FMA(direction.y, direction.y, direction.z * direction.z)) * 0.35f;
            }
            {
                Vector2 *scale = &((OsageSegmentPairs *)segment)->pairs[2];
                scale->y = scale->x;
            }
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
    OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    pitch = &segment->rotation.x;
    pairs = ((OsageSegmentPairs *)segment)->pairs;
    *pitch = (int32_t)(((pairs[0].x + pairs[1].x) * 8192.0f) / 45.0f) & 0xffff;
    segment->rotation.y = (int32_t)((segment->u.accessory.yawOffset * 8192.0f) / 45.0f) & 0xffff;
    segment->rotation.z = (int32_t)(((pairs[0].y + pairs[1].y) * 8192.0f) / 45.0f) & 0xffff;
    {
        const Vector3i *rotation = &model->rotation;
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    }
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_RotateAroundZ_Wrapper(segment->rotation.z);
    pitch = &segment->rotation.x;
    Matrix4x4_RotateAroundX_Wrapper(*pitch);
    Matrix4x4_RotateAroundY_Wrapper(segment->rotation.y);
    Matrix4x4_Scale(1.0f, segment->u.accessory.scale, 1.0f);
#else
    njRotateZ(nullptr, segment->rotation.z);
    njRotateX(nullptr, segment->rotation.x);
    njRotateY(nullptr, segment->rotation.y);
    njScale(nullptr, 1.0f, segment->u.accessory.scale, 1.0f);
#endif
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
}

#endif

void OSAG_UpdateNode130(OsageSegment *segment, Mt5Object *model) {
    Vector3 direction;
    int32_t *pitch;
    float wind;
    float targetX;
    float targetZ;
    OSAG_SetBaseRotation(segment, 2, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    targetX = targetZ = OSAG_GetMotionMagnitude(segment);
    targetX *= 2.0f;
    targetZ *= 4.0f;
    wind = OSAG_GetWindMagnitude(&direction) * 2.0f;
    targetZ += wind;
    targetX += wind;
    OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, targetX, targetZ);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    pitch = &segment->rotation.x;
    *pitch = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

void OSAG_UpdateNode141(OsageSegment *segment, Mt5Object *model) {
    register float velocity;
    float changed;
    float response;
    float minimum;
    float maximum;
    float target;
    float horizontal;
    float period;
    float delta;
#if !OSAG_RETAIL_TRANSFORMS
    uint16_t first;
    uint16_t second;
#endif
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);

    if (segment->updateFlags & 0xf0U) {
        segment->state = 6;
        segment->motionAccumulator.x = 0.0f;
        segment->motionMagnitude = 0.0f;
        velocity = 0.0f;
        segment->previousEndpoint = segment->localEndpoint;
    } else {
        segment->motionAccumulator.x = (njCos(segment->baseRotation) * (segment->localEndpoint.x - segment->previousEndpoint.x) -
            njSin(segment->baseRotation) * (segment->localEndpoint.z - segment->previousEndpoint.z)) + segment->motionAccumulator.x;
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
#if SHENMUE_IS_S1
    if (!((segment->angleX += delta) < 360.0f))
#else
    if ((segment->angleX += delta) >= 360.0f)
#endif
        segment->angleX -= 360.0f;
#if SHENMUE_IS_S1
    if (!((segment->angleZ += delta) < 360.0f))
#else
    if ((segment->angleZ += delta) >= 360.0f)
#endif
        segment->angleZ -= 360.0f;
#if OSAG_RETAIL_TRANSFORMS
    segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    segment->rotation.x = model->rotation.x;
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z;
#else
    first = ((uint16_t)(((int32_t)((segment->angleX * 8192.0f) / 45.0f))));
    second = ((uint16_t)(((int32_t)((segment->angleZ * 8192.0f) / 45.0f))));
    segment->oscillatedAngleX = njSin(first) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(second) * segment->windPhaseZ;
    segment->rotation = model->rotation;
#endif
    if (!(segment->linkFlags & 0x1fU))
#if OSAG_RETAIL_TRANSFORMS
        Matrix4x4_preTranslate(((OsageSegmentPairs *)segment)->pairs[0].x, 0.0f, ((OsageSegmentPairs *)segment)->pairs[0].y);
#elif defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(segment->oscillatedAngleX, 0.0f, segment->oscillatedAngleZ);
#else
        njTranslate(nullptr, segment->oscillatedAngleX, 0.0f, segment->oscillatedAngleZ);
#endif
    OSAG_ApplyEulerTransform(model, segment);
}

#if SHENMUE_IS_S1
void OSAG_UpdateNode131(OsageSegment *segment, Mt5Object *model) {
    Vector3 centre;
    const BuiltInModelVertex *saved;
    register BuiltInModelVertex *vertices;
    OsageWork *work;
    BuiltInModel *mesh;
#if !defined(SHENMUE_S1_SHC)
    const BuiltInModelVertex *source;
    BuiltInModelVertex *destination;
#endif
    int32_t index;

    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
#if defined(SHENMUE_S1_SHC)
    {
        int32_t *pitch = &segment->rotation.x;
        *pitch = model->rotation.x;
    }
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z;
#else
    segment->rotation = model->rotation;
#endif
    OSAG_ApplyEulerTransform(model, segment);
    saved = segment->savedVertices;
    if (!saved)
        return;
    mesh = (BuiltInModel *)model->mesh;
    vertices = mesh->vertices;
    if (!vertices)
        return;
    work = segment->owner;
    Matrix4x4_Push(nullptr);
    Matrix4x4_Invert(nullptr);
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_preTranslate(work->collisionPoints[0].x, work->collisionPoints[0].y, work->collisionPoints[0].z);
#else
    njTranslate(nullptr, work->collisionPoints[0].x, work->collisionPoints[0].y, work->collisionPoints[0].z);
#endif

    GetTranslation(&centre);
    MATRIX_CALL(Pop)(1);
#if defined(SHENMUE_S1_SHC)
    for (index = 0; index < ((BuiltInModel *)model->mesh)->vertexCount; ++index, ++vertices, ++saved) {
#else
    source = saved;
    destination = vertices;
    for (index = 0; index < mesh->vertexCount; ++index) {
        saved = &source[index];
        vertices = &destination[index];
#endif
        float x = saved->position.x - centre.x;
        float y = saved->position.y - centre.y;
        float z = saved->position.z - centre.z;
        float distance = SHEN_SQRT(x * x + y * y + z * z);
        if (distance < 0.0001f)
            distance = 0.0001f;
        if (work->collisionPoints[0].w > distance) {
            distance = work->collisionPoints[0].w / distance;
            z *= distance;
            y *= distance;
            x *= distance;
        }
        vertices->position.x = centre.x + x;
        vertices->position.y = centre.y + y;
        vertices->position.z = centre.z + z;
    }
}
#endif

void OSAG_ResetSegment(OsageSegment *segment, Mt5Object *model) {
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#if defined(SHENMUE_S1_SHC)
    {
        int32_t *pitch = &segment->rotation.x;
        *pitch = model->rotation.x;
    }
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z;
#else
    segment->rotation = model->rotation;
#endif
    OSAG_ApplyEulerTransform(model, segment);
#else
    segment->rotation.x = 0;
    segment->rotation.y = segment->baseRotation;
    segment->rotation.z = 0;
    OSAG_ApplyTransform(model, segment);
#endif
}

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

void OSAG_ApproachWindPhases(OsageSegment *segment, float stepX, float stepZ, float targetX, float targetZ) {
    float current;
    stepX *= g_osageFrameDelta;
    current = segment->windPhaseX;
    if (current > targetX) {
        if ((segment->windPhaseX -= stepX) < 0.0f)
            segment->windPhaseX = 0.0f;
    } else {
        if ((segment->windPhaseX = current + stepX) > targetX)
            segment->windPhaseX = targetX;
    }
    stepZ *= g_osageFrameDelta;
    current = segment->windPhaseZ;
    if (current > targetZ) {
        if ((segment->windPhaseZ -= stepZ) < 0.0f)
            segment->windPhaseZ = 0.0f;
    } else {
        if ((segment->windPhaseZ = current + stepZ) > targetZ)
            segment->windPhaseZ = targetZ;
    }
}

void OSAG_AdvanceAngles(OsageSegment *segment, float deltaX, float deltaZ) {
#if SHENMUE_IS_S1
    if (!((segment->angleX = SHEN_FMA(g_osageFrameDelta, g_osageRandomX + deltaX, segment->angleX)) < 360.0f))
#else
    if ((segment->angleX = SHEN_FMA(g_osageFrameDelta, g_osageRandomX + deltaX, segment->angleX)) >= 360.0f)
#endif
        segment->angleX -= 360.0f;
    else if (segment->angleX < 0.0f)
        segment->angleX += 360.0f;
#if SHENMUE_IS_S1
    if (!((segment->angleZ = SHEN_FMA(g_osageFrameDelta, g_osageRandomZ + deltaZ, segment->angleZ)) < 360.0f))
#else
    if ((segment->angleZ = SHEN_FMA(g_osageFrameDelta, g_osageRandomZ + deltaZ, segment->angleZ)) >= 360.0f)
#endif
        segment->angleZ -= 360.0f;
    else if (segment->angleZ < 0.0f)
        segment->angleZ += 360.0f;
}

void OSAG_ApplyTransform(Mt5Object *model, OsageSegment *segment) {
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT) || defined(SHENMUE_S1_SHC)
    UnitCurrentMatrix();
    Matrix4x4_preTranslate(segment->localEndpoint.x, segment->localEndpoint.y, segment->localEndpoint.z);
    Matrix4x4_RotateAroundY_Wrapper(segment->rotation.y);
    Matrix4x4_RotateAroundX_Wrapper(segment->rotation.x);
    Matrix4x4_RotateAroundZ_Wrapper(segment->rotation.z);
#else
    njUnitMatrix(nullptr);
    njTranslate(nullptr, segment->localEndpoint.x, segment->localEndpoint.y, segment->localEndpoint.z);
    njRotateY(nullptr, segment->rotation.y);
    njRotateX(nullptr, segment->rotation.x);
    njRotateZ(nullptr, segment->rotation.z);
#endif
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
}

void OSAG_ApplyEulerTransform(Mt5Object *model, OsageSegment *segment) {
    const Vector3i *const rotation = &segment->rotation;
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#else
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
#endif
    GetMatrix(model->transform = &segment->transform);
}

#if SHENMUE_IS_S1

void OSAG_ProjectEndpoint(float pitch, float length, OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, Vector3 *position) {
    const Vector3 *offset;
    Vector3i *const rotation = &segment->rotation;
    rotation->x = (int32_t)((pitch * 8192.0f) / 45.0f) & 0xffff;
    OSAG_ApplyTransform(model, segment);
    Matrix4x4_Push(nullptr);
    offset = &endpoint->position;
#if defined(SHENMUE_S1_SHC)
    Matrix4x4_preTranslate(offset->x * length, offset->y * length, offset->z * length);
#else
    njTranslate(nullptr, offset->x * length, offset->y * length, offset->z * length);
#endif
    GetTranslation(position);
    Matrix4x4_Pop(1);
}
#endif

void WIND_Callback_1(TaskData *taskData) {
#if SHENMUE_IS_S1
    float random;
#endif
    if (g_windPulseTimer > 0.0f) {
        g_windPulseTimer -= 0.033333335f;
        if (g_windPulseTimer < 0.0f) {
#if SHENMUE_IS_S1
            random = RandomFloat();
            g_fWINDIntensity = 5.0f * random + 0.5f;
            random = RandomFloat();
            g_windPulseTimer = 1.0f * random + -1.5f;
#else
            g_fWINDIntensity = RandomFloat() * 5.0f + 0.5f;
            g_windPulseTimer = RandomFloat() - 1.5f;
#endif
        }
    } else {
        g_windPulseTimer += 0.033333335f;
        if (g_windPulseTimer > 0.0f) {
            g_fWINDIntensity = 0.5f;
#if SHENMUE_IS_S1
            random = RandomFloat();
            g_windPulseTimer = 4.0f * random + 1.0f;
#else
            g_windPulseTimer = RandomFloat() * 4.0f + 1.0f;
#endif
        }
    }
}

void WIND_Callback(TaskData *taskData) {
    g_windPulseTimer = 0.0f;
    g_fWINDIntensity = 0.0f;
    g_WINDAngle = 0;
    HLib_SetCurrentTaskMainCallback(WIND_Callback_1);
}

Task *WIND_InitializeWeatherTask() {
    g_windTask = HLib_EnqueueTaskWithoutParameter(WIND_Callback, 8, 2);
    return g_windTask;
}

int32_t OSAG_DestroyTaskForWindTask(void) {
    return HLib_DestroyTask(g_windTask);
}

float OSAG_GetWindMagnitude(Vector3 *direction) {
    direction->y = 0.0f;
    direction->x = SinFixed(g_WINDAngle) * g_fWINDIntensity;
    direction->z = CosFixed(g_WINDAngle) * g_fWINDIntensity;
    return SHEN_SQRT(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
}
#endif
