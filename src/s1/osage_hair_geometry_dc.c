#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1) && !defined(SHENMUE_S1_SHC)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void OSAG_SetEndpointLength(const Vector3 *origin, Vector3 *endpoint, float length) {
    float factor;
    Vector3 direction;
    float magnitude;
    const float minimum = 0.0001f;
    direction.x = endpoint->x - origin->x;
    direction.y = endpoint->y - origin->y;
    direction.z = endpoint->z - origin->z;
    magnitude = SHEN_SQRT(SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.y, direction.y, direction.x * direction.x)));
    if (!(magnitude > minimum))
        magnitude = minimum;
    factor = length / magnitude;
    endpoint->x = SHEN_FMA(factor, direction.x, origin->x);
    endpoint->y = SHEN_FMA(factor, direction.y, origin->y);
    endpoint->z = SHEN_FMA(factor, direction.z, origin->z);
}

void OSAG_CoupleHairEndpoint(const Vector3 *origin, Vector3 *endpoint, const Vector3 *parentOrigin, float length) {
    float parentLength;
    Vector3 projected;
    float magnitude;
    float minimum;
    float factor;
    Vector3 direction;
    Vector3 offset;
    float denominator;
    float projection;
    direction.x = endpoint->x - origin->x;
    direction.y = endpoint->y - origin->y;
    direction.z = endpoint->z - origin->z;
    offset.x = origin->x - parentOrigin->x;
    offset.y = origin->y - parentOrigin->y;
    offset.z = origin->z - parentOrigin->z;
    denominator = -SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.y, direction.y, direction.x * direction.x));
    projection = SHEN_FMA(direction.z, offset.z, SHEN_FMA(direction.y, offset.y, offset.x * direction.x)) / denominator;

    if (!(projection > 0.2f))
        return;
    parentLength = SHEN_SQRT(SHEN_FMA(offset.z, offset.z, SHEN_FMA(offset.y, offset.y, offset.x * offset.x)));
    projected.x = SHEN_FMA(projection, direction.x, offset.x);
    projected.y = SHEN_FMA(projection, direction.y, offset.y);
    projected.z = SHEN_FMA(projection, direction.z, offset.z);
    magnitude = SHEN_SQRT(SHEN_FMA(projected.z, projected.z, SHEN_FMA(projected.y, projected.y, projected.x * projected.x)));
    minimum = 0.0001f;
    if (minimum > magnitude)
        magnitude = minimum;
    factor = parentLength / magnitude;
    endpoint->x = SHEN_FMA(factor, projected.x, parentOrigin->x);
    endpoint->y = SHEN_FMA(factor, projected.y, parentOrigin->y);
    endpoint->z = SHEN_FMA(factor, projected.z, parentOrigin->z);
    OSAG_SetEndpointLength(origin, &((*endpoint)), length);
}

bool OSAG_ConstrainHairToBody(const Vector4 *points, const Vector3 *origin, Vector3 *endpoint, float length, float tolerance) {
    int32_t index;
    bool adjusted = false;
    const int32_t first[12] = {0, 2, 4, 8, 10, 12, 14, 16, 18, 20, 24, 26};
    const int32_t count[12] = {2, 2, 4, 2, 2, 2, 2, 2, 2, 4, 2, 2};
    for (index = 0; index < 12; ++index) {
        if (ResolveSphereChainPoint(points + first[index], endpoint, count[index], tolerance)) {
            adjusted = true;
            OSAG_SetEndpointLength(origin, &((*endpoint)), length);
        }
    }
    return adjusted;
}

void OSAG_AlignEndpoint(const Vector3 *origin, const Vector3 *endpoint) {
    float ySquared;
    float xySquared;
    float zSquared;
    float yzSquared;
    float magnitude;
    float minimum;
    Vector3 direction;
    direction.x = endpoint->x - origin->x;
    direction.y = endpoint->y - origin->y;
    direction.z = endpoint->z - origin->z;
    njTranslate(nullptr, origin->x, origin->y, origin->z);
    ySquared = direction.y * direction.y;
    xySquared = SHEN_FMA(direction.x, direction.x, ySquared);
    zSquared = direction.z * direction.z;
    yzSquared = ySquared + zSquared;
    magnitude = SHEN_SQRT(xySquared + zSquared);
    minimum = 1e-07f;
    if (xySquared > yzSquared) {
        const float yz = SHEN_SQRT(yzSquared);
        if (yzSquared > minimum)
            RotateXSinCos(-direction.z / yz, -direction.y / yz);
        RotateZSinCos(direction.x / magnitude, yz / magnitude);
    } else {
        const float xy = SHEN_SQRT(xySquared);
        if (xySquared > minimum)
            RotateZSinCos(direction.x / xy, -direction.y / xy);
        RotateXSinCos(-direction.z / magnitude, xy / magnitude);
    }
}

#endif
