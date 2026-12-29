#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define OSAG_RETAIL_CONSTRAINTS 1
#define DegreesToAngle(value) ((int32_t)(((value) * 8192.0f) / 45.0f) & 0xffff)
#else
#define OSAG_RETAIL_CONSTRAINTS 0
#if SHENMUE_IS_S1
static int32_t DegreesToAngle(float value) {
    return (int32_t)((value * 8192.0f) / 45.0f) & 0xffff;
}
#else
static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}
#endif
#endif

void OSAG_UpdateNode124(OsageSegment *segment, Mt5Object *model) {
    int16_t index;
    OsageWork *const owner = segment->owner;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
#if OSAG_RETAIL_CONSTRAINTS
        ((OsageSegmentPairs *)segment)->pairs[index].x = ((OsageSegmentPairs *)segment)->pairs[index - 1].x;
        ((OsageSegmentPairs *)segment)->pairs[index].y = ((OsageSegmentPairs *)segment)->pairs[index - 1].y;
#else
        ((Vector2 *)(&segment->oscillatedAngleX))[index].x = ((Vector2 *)(&segment->oscillatedAngleX))[index - 1].x;
        ((Vector2 *)(&segment->oscillatedAngleX))[index].y = ((Vector2 *)(&segment->oscillatedAngleX))[index - 1].y;
#endif
    }
    if (!(segment->linkFlags & 0x1fU)) {
        Vector3 direction;
        float wind;
        float targetX;
        float targetZ;
        targetX = targetZ = OSAG_GetMotionMagnitude(segment);
        wind = OSAG_GetWindMagnitude(&direction);
        if (owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0')) {
            if (wind < 1.5f)
                wind = 1.5f;
            targetX = (targetX + wind) * 0.8f;
            targetZ = (targetZ + wind) * 1.19999995f;
        } else {
            targetX += wind;
            targetZ += wind;
        }
        OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, targetX, targetZ);
        OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    } else {
#if OSAG_RETAIL_CONSTRAINTS
        const OsageSegment *parent = segment->parent;
        segment->oscillatedAngleX = parent->u.history[10];
        segment->oscillatedAngleZ = parent->u.history[11];
#else
        segment->oscillatedAngleX = segment->parent->u.history[10];
        segment->oscillatedAngleZ = segment->parent->u.history[11];
#endif
        if (owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0')) {
            segment->oscillatedAngleX *= 1.19999995f;
            segment->oscillatedAngleZ *= 1.19999995f;
        }
    }
    segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = model->rotation.y;
    segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ApplyEulerTransform(model, segment);
}

#if OSAG_RETAIL_CONSTRAINTS
#define OSAG_CONTACT_TOLERANCE tolerance
#else
#define OSAG_CONTACT_TOLERANCE 0.01f
#endif

void OSAG_UpdateNode125(OsageSegment *segment, Mt5Object *model) {
#if OSAG_RETAIL_CONSTRAINTS
    float motionX, motionZ;
    int16_t root;
#else
    float motion;
    int32_t root;
#endif
    int16_t flag;
    float pitch;
    float roll;
    float length;
#if SHENMUE_IS_S1
    Vector3 position;
#endif
#if OSAG_RETAIL_CONSTRAINTS || !SHENMUE_IS_S1
    float tolerance;
#endif
    const Mt5Object *endpoint = model->child;
    OsageWork *const owner = segment->owner;
    if (!endpoint)
        endpoint = model;
    OSAG_SetBaseRotation(segment, 1, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
#if OSAG_RETAIL_CONSTRAINTS
    motionX = motionZ = OSAG_GetMotionMagnitude(segment);
    switch (owner->imageName) {
    case SHEN_NAME4('R', 'E', 'N', '\0'):
        root = 1;
        break;
    default:
        root = 0;
        break;
    }
#else
    motion = OSAG_GetMotionMagnitude(segment);
    root = owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0') ? 1 : 0;
#endif
    if ((segment->linkFlags & 0x1f) == root || (segment->linkFlags & 0x1f) == root + 1) {
#if OSAG_RETAIL_CONSTRAINTS
        motionX *= 6.0f;
        motionZ *= 4.0f;
        OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motionX, motionZ);
#else
        OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motion * 6.0f, motion * 4.0f);
#endif
        if ((segment->linkFlags & 0x1f) == root) {
            OSAG_AdvanceAngles(segment, 20.0f, -30.0f);
        } else {
#if OSAG_RETAIL_CONSTRAINTS
            const OsageSegment *parent = segment->parent;
            segment->angleX = parent->angleX;
            segment->angleZ = parent->angleZ;
#else
            segment->angleX = segment->parent->angleX;
            segment->angleZ = segment->parent->angleZ;
#endif
        }
        segment->oscillatedAngleX = njSin(DegreesToAngle(segment->angleX)) * segment->windPhaseX;
        if (segment->oscillatedAngleX > 0.0f)
            segment->oscillatedAngleX = -segment->oscillatedAngleX;
        segment->oscillatedAngleZ = njSin(DegreesToAngle(segment->angleZ)) * segment->windPhaseZ;
        length = 1.0f;
#if OSAG_RETAIL_CONSTRAINTS || !SHENMUE_IS_S1
        tolerance = 0.01f;
#endif
#if OSAG_RETAIL_CONSTRAINTS
        {
            const Vector2 *angles = ((OsageSegmentPairs *)segment)->pairs;
            pitch = angles->x;
            roll = angles->y;
        }
        {
            int32_t *angle = &segment->rotation.x;
            *angle = DegreesToAngle(pitch);
        }
#else
        pitch = segment->oscillatedAngleX;
        roll = segment->oscillatedAngleZ;
        segment->rotation.x = DegreesToAngle(pitch);
#endif
        segment->rotation.y = segment->baseRotation;
        segment->rotation.z = DegreesToAngle(roll);
#if SHENMUE_IS_S1
        OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
        if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, OSAG_CONTACT_TOLERANCE)) {
#else
        if (OSAG_TestProjectedEndpoint(pitch, roll, length, tolerance, owner->collisionPoints + 4, 4, segment, model, endpoint)) {
#endif
            segment->updateFlags |= 1U;
            flag = 1;
            while (flag) {
#if SHENMUE_IS_S1
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, OSAG_CONTACT_TOLERANCE)) {
#else
                if (OSAG_TestProjectedEndpoint(pitch, roll, length, tolerance, owner->collisionPoints + 4, 4, segment, model, endpoint)) {
#endif
                    pitch -= 10.0f;
                    if (pitch < -120.0f)
                        flag = 0;
                } else {
                    flag = 0;
                }
            }
            while (!flag) {
#if SHENMUE_IS_S1
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, OSAG_CONTACT_TOLERANCE)) {
#else
                if (OSAG_TestProjectedEndpoint(pitch, roll, length, tolerance, owner->collisionPoints + 4, 4, segment, model, endpoint)) {
#endif
                    flag = 1;
                } else {
                    pitch += 1.0f;
                    if (pitch > 0.0f)
                        flag = 1;
                }
            }
            while (flag) {
#if SHENMUE_IS_S1
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, OSAG_CONTACT_TOLERANCE)) {
#else
                if (OSAG_TestProjectedEndpoint(pitch, roll, length, tolerance, owner->collisionPoints + 4, 4, segment, model, endpoint)) {
#endif
                    pitch -= 0.099999995f;
                    if (pitch < -120.0f)
                        flag = 0;
                } else {
                    flag = 0;
                }
            }
        }
        return;
    }
    if (model->child) {
#if OSAG_RETAIL_CONSTRAINTS
        if (segment->linkFlags & 0x1f) {
            const OsageSegment *parent = segment->parent;
            segment->angleX = parent->angleX;
            segment->angleZ = parent->angleZ;
        }
        segment->rotation.x = model->rotation.x;
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z;
#else
        if (segment->linkFlags & 0x1f) {
            segment->angleX = segment->parent->angleX;
            segment->angleZ = segment->parent->angleZ;
        }
        segment->rotation = model->rotation;
#endif
    } else {
#if OSAG_RETAIL_CONSTRAINTS
        motionX *= 8.0f;
        motionZ *= 8.0f;
        OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motionX, motionZ);
        {
            const OsageSegment *parent = segment->parent;
            segment->angleX = parent->angleX;
            segment->angleZ = parent->angleZ;
        }
#else
        OSAG_ApproachWindPhases(segment, 0.19999999f, 0.19999999f, motion * 8.0f, motion * 8.0f);
        segment->angleX = segment->parent->angleX;
        segment->angleZ = segment->parent->angleZ;
#endif
        segment->oscillatedAngleX = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        segment->oscillatedAngleZ = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        segment->rotation.x = model->rotation.x + ((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + ((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f) & 0xffff);
    }
    OSAG_ApplyEulerTransform(model, segment);
}

#endif
