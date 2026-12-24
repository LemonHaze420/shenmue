#include "shenmue_dc.h"
#include "s1/line_walk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

bool LNWK_AngleBetween(int32_t start, int32_t end, uint16_t angle) {
    int32_t value;
    if (start < end) {
        value = ((int32_t)(angle)) - 0x10000;
        while (value < start)
            value += 0x10000;
        return start < value && value < end;
    }
    value = ((int32_t)(angle)) + 0x10000;
    while (start < value)
        value -= 0x10000;
    return start > value && value > end;
}

int32_t LNWK_UnwrapAngle(int32_t start, int32_t end, uint16_t angle) {
    const int32_t base = ((int32_t)(((uint32_t)(end)) & 0xffff0000U)) + angle;
    int32_t value;
    if (start < end) {
        value = base + 0x10000;
        while (value >= end)
            value -= 0x10000;
        return value;
    }
    value = base - 0x10000;
    while (value <= end)
        value += 0x10000;
    return value;
}

void LNWK_InitializeCircle(LineWalkCircleConstraint *constraint, const Vector4 *corner, float radius) {
    Vector2 first;
    Vector2 second;
    float determinant;
    float tolerance;
    float negativeTolerance;
    Vector2 center;
    const int32_t incoming = ArcTan2Fixed(-(corner->x - constraint->start.x), -(corner->y - constraint->start.y));
    const int32_t outgoing = ArcTan2Fixed(-(corner->z - corner->x), -(corner->w - corner->y));
    constraint->end.x = SHEN_FMA(radius, -CalculateFixedSine(outgoing), corner->x);
    constraint->end.y = SHEN_FMA(radius, -CalculateFixedCosine(outgoing), corner->y);
    first.x = -radius * -CalculateFixedSine(incoming);
    first.y = -radius * -CalculateFixedCosine(incoming);
    second.x = radius * -CalculateFixedSine(outgoing);
    second.y = radius * -CalculateFixedCosine(outgoing);
    determinant = first.x * second.y - first.y * second.x;
    tolerance = 0.0002f;
    negativeTolerance = -0.0002f;

    if (negativeTolerance > determinant || determinant > tolerance) {
        float z;
        float x;
        const float factor = (radius * radius) / determinant;
        center.x = factor * (second.y - first.y);
        center.y = factor * (-second.x + first.x);
        z = center.y - first.y;
        x = center.x - first.x;
        constraint->radius = SHEN_SQRT(SHEN_FMA(x, x, z * z));
        constraint->angleStart = ArcTan2Fixed(-(first.x - center.x), -(first.y - center.y));
        constraint->angleEnd = ArcTan2Fixed(-(second.x - center.x), -(second.y - center.y));
    } else {
        center = first;
        constraint->radius = 0.0f;
        constraint->angleStart = 0;
        constraint->angleEnd = 0;
    }
    constraint->center.x = corner->x + center.x;
    constraint->center.y = corner->y + center.y;
    if (determinant > tolerance) {
        while (constraint->angleEnd < constraint->angleStart)
            constraint->angleEnd += 0x10000;
    } else if (negativeTolerance > determinant) {
        while (constraint->angleEnd > constraint->angleStart)
            constraint->angleEnd -= 0x10000;
    } else {
        constraint->angleEnd = constraint->angleStart;
    }
}

#if SHENMUE_IS_S1
uint16_t Shenmue_Atan2NegatedFixed(float first, float direction);

int32_t LNWK_CircleHeading(const LineWalkCircleConstraint *constraint, const Vector2 *from, const Vector2 *to) {
    Vector2 offset;
    Vector2 delta;
    uint16_t direction;
    float distance;
    float radialError;
    int32_t angle;
    if (!(constraint->radius > 0.0f)) {
        delta.x = to->x - from->x;
        delta.y = to->y - from->y;
        return Shenmue_Atan2NegatedFixed(delta.x, delta.y);
    }
    offset.x = from->x - constraint->center.x;
    offset.y = from->y - constraint->center.y;
    direction = Shenmue_Atan2NegatedFixed(offset.x, offset.y);
    distance = SHEN_SQRT(SHEN_FMA(offset.x, offset.x, offset.y * offset.y));
    radialError = constraint->radius - distance;
    angle = LNWK_UnwrapAngle(constraint->angleStart, constraint->angleEnd, direction);
    angle -= (int32_t)(ArcTan2Fixed(radialError, (((float)(constraint->angleEnd - angle)) * distance) * 9.5873795e-05f));
    return 0x4000 + angle;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void LNWK_NoOp_1(void) {
}
#endif
#else
int32_t LNWK_CircleHeading(const LineWalkCircleConstraint *constraint, const Vector2 *from, const Vector2 *to) {
    float x;
    float z;
    uint16_t direction;
    float distance;
    float radialError;
    int32_t angle;
    float arc;
    if (!(constraint->radius > 0.0f))
        return LNWK_Heading(from, to);
    x = from->x - constraint->center.x;
    z = from->y - constraint->center.y;
    direction = ArcTan2Fixed(-x, -z);
    distance = SHEN_SQRT(SHEN_FMA(x, x, z * z));
    radialError = constraint->radius - distance;
    angle = LNWK_UnwrapAngle(constraint->angleStart, constraint->angleEnd, direction);
    arc = ((float)(constraint->angleEnd - angle)) * distance;
    arc = arc * 9.5873795e-05f;
    return angle - ((int32_t)(ArcTan2Fixed(radialError, arc))) + 0x4000;
}

#endif

#endif
