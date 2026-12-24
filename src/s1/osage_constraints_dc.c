#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_S1
static int32_t DegreesToAngle(float value) {
    return (int32_t)((value * 8192.0f) / 45.0f) & 0xffff;
}
#else
static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}
#endif

void OSAG_UpdateNode125(OsageSegment *segment, Mt5Object *model) {
    float motion;
    int16_t root;
    int16_t flag;
    float step;
    float pitch;
    float roll;
    float length;
#if SHENMUE_IS_S1
    Vector3 position;
#else
    float tolerance;
#endif
    const Mt5Object *endpoint = model->child;
    OsageWork *const owner = segment->owner;
    if (!endpoint)
        endpoint = model;
    OSAG_SetBaseRotation(segment, 1, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
    motion = OSAG_GetMotionMagnitude(segment);
    root = owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0') ? 1 : 0;
    step = 0.19999999f;
    if ((segment->linkFlags & 0x1f) == root || (segment->linkFlags & 0x1f) == root + 1) {
        OSAG_ApproachWindPhases(segment, step, step, motion * 6.0f, motion * 4.0f);
        if ((segment->linkFlags & 0x1f) == root) {
            OSAG_AdvanceAngles(segment, 20.0f, -30.0f);
        } else {
            segment->angleX = segment->parent->angleX;
            segment->angleZ = segment->parent->angleZ;
        }
        ((OsageSegmentPairs *)(segment))->pairs[0].x = njSin(DegreesToAngle(segment->angleX)) * segment->windPhaseX;
        if (((OsageSegmentPairs *)(segment))->pairs[0].x > 0.0f)
            ((OsageSegmentPairs *)(segment))->pairs[0].x = -((OsageSegmentPairs *)(segment))->pairs[0].x;
        ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin(DegreesToAngle(segment->angleZ)) * segment->windPhaseZ;
        length = 1.0f;
#if !SHENMUE_IS_S1
        tolerance = 0.01f;
#endif
        pitch = ((OsageSegmentPairs *)(segment))->pairs[0].x;
        roll = ((OsageSegmentPairs *)(segment))->pairs[0].y;
        segment->rotation.x = DegreesToAngle(pitch);
        segment->rotation.y = segment->baseRotation;
        segment->rotation.z = DegreesToAngle(roll);
#if SHENMUE_IS_S1
        OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
        if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, 0.01f)) {
#else
        if (OSAG_TestProjectedEndpoint(pitch, roll, length, tolerance, owner->collisionPoints + 4, 4, segment, model, endpoint)) {
#endif
            segment->updateFlags |= 1U;
            flag = 1;
            while (flag) {
#if SHENMUE_IS_S1
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, 0.01f)) {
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
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, 0.01f)) {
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
                if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, 0.01f)) {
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
        if (segment->linkFlags & 0x1f) {
            segment->angleX = segment->parent->angleX;
            segment->angleZ = segment->parent->angleZ;
        }
        segment->rotation = model->rotation;
    } else {
        OSAG_ApproachWindPhases(segment, step, step, motion * 8.0f, motion * 8.0f);
        segment->angleX = segment->parent->angleX;
        segment->angleZ = segment->parent->angleZ;
        ((OsageSegmentPairs *)(segment))->pairs[0].x = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
        ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
        segment->rotation.x = model->rotation.x + ((int32_t)((((OsageSegmentPairs *)(segment))->pairs[0].x * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + ((int32_t)((((OsageSegmentPairs *)(segment))->pairs[0].y * 8192.0f) / 45.0f) & 0xffff);
    }
    OSAG_ApplyEulerTransform(model, segment);
}

void OSAG_UpdateNode127(OsageSegment *segment, Mt5Object *model) {
    float motion;
    float step;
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
    motion = OSAG_GetMotionMagnitude(segment);
    step = 0.19999999f;
    OSAG_ApproachWindPhases(segment, step, step, motion * 2.0f, motion * 4.0f);
    OSAG_AdvanceAngles(segment, 10.0f, -15.0f);
    ((OsageSegmentPairs *)(segment))->pairs[0].x = njSin((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseX;
    ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff) * segment->windPhaseZ;
    GetMatrix(&transform);
    collides = 1;
    tolerance = 0.0019999999f;
    length = 1.0f;
    do {
        LoadMatrix(&transform);
        segment->rotation.x = model->rotation.x;
        segment->rotation.y = model->rotation.y + ((int32_t)((((OsageSegmentPairs *)(segment))->pairs[0].x * 8192.0f) / 45.0f) & 0xffff);
        segment->rotation.z = model->rotation.z + ((int32_t)((((OsageSegmentPairs *)(segment))->pairs[0].y * 8192.0f) / 45.0f) & 0xffff);
        OSAG_ApplyEulerTransform(model, segment);
        Matrix4x4_Push(nullptr);
        offset = &endpoint->position;
        Matrix4x4_preTranslate(offset->x * length, offset->y * length, offset->z * length);
        GetTranslation(&position);
        Matrix4x4_Pop(1);
        collides = ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance);
        if (collides) {
            ((OsageSegmentPairs *)(segment))->pairs[0].x -= 3.0f;
            if (((OsageSegmentPairs *)(segment))->pairs[0].x < -90.0f)
                collides = 0;
            segment->updateFlags |= 1U;
        }
    } while (collides);
}

#endif
