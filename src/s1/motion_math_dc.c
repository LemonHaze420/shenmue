#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)))
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void Matrix4x4_RotateZY(const Vector3 *direction) {
    float inverseXyz;
    float inverseXy;
    float x;
    float y;
    float z;
    float xy;
    Matrix4x4 rotation;
    Matrix4x4 original;
    Matrix4x4 result;
    float xySquared;
    float xyzSquared;
    xyzSquared = direction->x * direction->x + direction->y * direction->y + direction->z * direction->z;
    xySquared = direction->x * direction->x + direction->y * direction->y;
    inverseXyz = InverseSqrt(xyzSquared);
    inverseXy = InverseSqrt(xySquared);
    x = direction->x * inverseXy;
    y = direction->y * inverseXy;
    z = -direction->z * inverseXyz;
    xy = SHEN_SQRT(xySquared) * inverseXyz;
    rotation.rows[0].x = xy * x;
    rotation.rows[0].y = xy * y;
    rotation.rows[0].z = -z;
    rotation.rows[0].w = 0;
    rotation.rows[1].x = -y;
    rotation.rows[1].y = x;
    rotation.rows[1].z = 0;
    rotation.rows[1].w = 0;
    rotation.rows[2].x = z * x;
    rotation.rows[2].y = z * y;
    rotation.rows[2].z = xy;
    rotation.rows[2].w = 0;
    rotation.rows[3].x = 0;
    rotation.rows[3].y = 0;
    rotation.rows[3].z = 0;
    rotation.rows[3].w = 1;

    GetMatrix(&original);
    Matrix4x4_Multiply(&rotation);

    GetMatrix(&result);
    result.rows[3] = original.rows[3];
    LoadMatrix(&result);
}

#endif
