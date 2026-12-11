#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int16_t ResolveSphereChainPoint(const Vector4 *points, Vector3 *position, int32_t count, float tolerance) {
    float epsilon;
    float distance;
    float radius;
    float scale;
    Vector4 closest;
    Vector3 difference;
    const bool connected = count > 2;
    closest = *points++;
    while (--count > 0) {
        Vector4 next;
        Vector4 difference;
        float denominator;
        const float epsilon = 1e-07f;
        float amount;
        next = *points++;
        difference.x = closest.x - next.x;
        difference.y = closest.y - next.y;
        difference.z = closest.z - next.z;
        difference.w = closest.w - next.w;
        denominator = SHEN_FMA(difference.z, difference.z, SHEN_FMA(difference.y, difference.y, difference.x * difference.x));
        if (denominator < epsilon)
            denominator = epsilon;
        amount =
            SHEN_FMA(position->z - next.z, difference.z, SHEN_FMA(position->y - next.y, difference.y, (position->x - next.x) * difference.x)) / denominator;
        if (!connected || amount > 0.6f)
            amount -= 0.1f;
        else if (amount < 0.4f)
            amount += 0.1f;
        if (amount < 0.0f)
            amount = 0.0f;
        if (amount > 1.0f)
            amount = 1.0f;
        closest.x = SHEN_FMA(amount, difference.x, next.x);
        closest.y = SHEN_FMA(amount, difference.y, next.y);
        closest.z = SHEN_FMA(amount, difference.z, next.z);
        closest.w = SHEN_FMA(amount, difference.w, next.w);
    }
    difference.x = position->x - closest.x;
    difference.y = position->y - closest.y;
    difference.z = position->z - closest.z;
    distance = SHEN_SQRT(SHEN_FMA(difference.z, difference.z, SHEN_FMA(difference.y, difference.y, difference.x * difference.x)));
    radius = tolerance + closest.w;
    if (!(radius > distance))
        return false;
    epsilon = 0.0001f;
    if (distance < epsilon)
        distance = epsilon;
    scale = radius / distance;
    position->x = SHEN_FMA(scale, difference.x, closest.x);
    position->y = SHEN_FMA(scale, difference.y, closest.y);
    position->z = SHEN_FMA(scale, difference.z, closest.z);
    return true;
}

#if SHENMUE_IS_S1

void OSAG_ProjectEndpoint(float pitch, float length, OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, Vector3 *position) {
    segment->rotation.x = ((uint16_t)(((int32_t)((pitch * 8192.0f) / 45.0f))));
    OSAG_ApplyTransform(model, segment);
    Matrix4x4_Push(nullptr);
    njTranslate(nullptr, endpoint->position.x * length, endpoint->position.y * length, endpoint->position.z * length);
    GetTranslation(position);
    Matrix4x4_Pop(1);
}
#endif

bool OSAG_TestProjectedEndpoint(float pitch, float roll, float length, float tolerance, const Vector4 *points, int32_t count, OsageSegment *segment,
    Mt5Object *model, const Mt5Object *endpoint) {
    Vector3 position;
    segment->rotation.x = ((uint16_t)(((int32_t)((pitch * 8192.0f) / 45.0f))));
    segment->rotation.y = segment->baseRotation;
    segment->rotation.z = ((uint16_t)(((int32_t)((roll * 8192.0f) / 45.0f))));

#if SHENMUE_IS_S1
    OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
#else
    OSAG_ApplyTransform(model, segment);
    Matrix4x4_Push(nullptr);
    njTranslate(nullptr, endpoint->position.x * length, endpoint->position.y * length, endpoint->position.z * length);
    GetTranslation(&position);
    Matrix4x4_Pop(1);
#endif
    return ResolveSphereChainPoint(points, &position, count, tolerance);
}

#endif
