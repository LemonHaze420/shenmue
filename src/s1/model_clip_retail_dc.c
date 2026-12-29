#include "shenmue_dc.h"
#include "s1/model_loader_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/map_frustum_dc.h"

#if !defined(SHENMUE_S1_SHC)
ModelClipParameters g_modelClipParameters = SHEN_ZERO;
ModelSecondaryClipParameters g_modelSecondaryClipParameters = SHEN_ZERO;

void MT5_SetClipParameters(float primaryDistance, float secondaryDistance, float tertiaryDistance, float horizontalTangent, float verticalTangent) {
    g_modelClipParameters.verticalTangent = verticalTangent;
    g_modelClipParameters.horizontalTangent = horizontalTangent;
    g_modelClipParameters.secondaryDistance = secondaryDistance;
    g_modelClipParameters.primaryDistance = primaryDistance;
    g_modelSecondaryClipParameters.verticalTangent = verticalTangent;
    g_modelSecondaryClipParameters.horizontalTangent = horizontalTangent;
    g_modelSecondaryClipParameters.distance = tertiaryDistance;
}

int32_t MT5_TestSecondaryClipSphere(const Vector3 *position, float radius) {
    float farDepth;
    float horizontal;
    float vertical;
    Vector3 view;
    Matrix4x4_TransformPoint(((Vector3 *)(position)), &view);
    farDepth = radius + -view.z;
    if (farDepth < 0.0f)
        return 0;
    horizontal = farDepth * g_modelSecondaryClipParameters.horizontalTangent + radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return 0;
    vertical = farDepth * g_modelSecondaryClipParameters.verticalTangent + radius;
    return !(view.y > vertical) && view.y > -vertical;
}

int32_t MT5_TestPrimaryClipSphere(const Vector3 *position, float radius) {
    return MT5_IsSphereWithinDistance(position, radius, g_modelClipParameters.primaryDistance);
}

int32_t MT5_IsSphereWithinDistance(const Vector3 *position, float radius, float distance) {
    float depth;
    float farDepth;
    float horizontal;
    float vertical;
    Vector3 view;
    Matrix4x4_TransformPoint(((Vector3 *)(position)), &view);
    depth = -view.z;
    farDepth = radius + depth;
    if (farDepth < 0.0f || depth - radius > distance)
        return 0;
    horizontal = farDepth * g_modelClipParameters.horizontalTangent + radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return 0;
    vertical = farDepth * g_modelClipParameters.verticalTangent + radius;
    return !(view.y > vertical) && view.y > -vertical;
}

#if SHENMUE_IS_S1
void MT5_NoOp_3(void) {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MT5_NoOp_4(void) {
}
#endif

void COLS_ProjectMapOccluder(const DynamicMapClipCell *cell, float eyeHeight, int32_t owner) {
    float depth;
    float radius;
    float farDepth;
    float horizontal;
    float vertical;
    Vector3 point;
    Vector3 view;
    point.x = cell->position.x;
    point.y = eyeHeight;
    point.z = cell->position.z;
    Matrix4x4_TransformPoint(&point, &view);
    if (!(view.z < 0.0f))
        return;

    if (!(view.z < 0.0f))
        return;
    depth = -view.z;
    radius = cell->radius;
    farDepth = radius + depth;
    if (farDepth < 0.0f || depth - radius > g_modelClipParameters.primaryDistance)
        return;
    horizontal = farDepth * g_modelClipParameters.horizontalTangent + radius;
    if (view.x > horizontal || !(view.x > -horizontal))
        return;
    vertical = farDepth * g_modelClipParameters.verticalTangent + radius;
    if (!(view.y > vertical) && view.y > -vertical)
        COLS_WriteMapOccluder(view.x, depth, radius, owner);
}
#endif

#endif
