#include "shenmue_dc.h"
#include "s1/name_dc.h"
#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include <ctype.h>
#include <string.h>

void ClearForcedControlPoint() {
    g_currentControlPoint = nullptr;
    g_forcedControlMode = 0;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
bool navIsBeyondControlPoint(const Vector3 *position) {
    if (CalculateDistanceSquaredBetweenPoints(position, &g_currentControlPointWorld.position) > 0.3f * 0.3f)
        return true;
    return false;
}
#endif

void FindNearestControlPointForPos(const Vector3 *position, int32_t yaw, const Vector3 *projected) {
    float reach;
    NavRegion *region = navBeginRegion();
    g_currentControlPoint = nullptr;
    g_forcedControlMode = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    reach = CalculateDistanceBetweenPoints(position, projected) + 0.1f;
    PushUnitMatrix();
    while (region) {
        Vector3 localPosition;
        Vector3 localProjected;
        int32_t index;
        const int32_t count = region->namedCircles.count;
        const NavNamedPoint *point = ((const NavNamedPoint *)(region->namedCircles.data));
        UnitCurrentMatrix();
        Matrix4x4_RotateAroundY_Wrapper(((int16_t)(-region->yaw)));
        Matrix4x4_preTranslate(-region->origin.x, -region->origin.y, -region->origin.z);

        Matrix4x4_TransformPoint(position, &localPosition);
        Matrix4x4_TransformPoint(projected, &localProjected);
        for (index = 0; index < count; ++index, ++point) {
            float distance;
            int32_t delta;
            int32_t difference;
            distance = CalculateDistanceBetweenPoints(&localProjected, &point->position);
            delta = ((int16_t)(point->yaw - yaw + region->yaw));
            difference = delta < 0 ? -delta : delta;
            if (!(distance > 1.0f) && difference <= 0x2aaa) {
                g_currentControlPoint = point;
                UnitCurrentMatrix();
                Matrix4x4_preTranslate(region->origin.x, region->origin.y, region->origin.z);
                Matrix4x4_RotateAroundY_Wrapper(region->yaw);
                Matrix4x4_TransformPoint(&point->position, &g_currentControlPointWorld.position);
                g_currentControlPointWorld.yaw = ((int16_t)(point->yaw + region->yaw));
                g_currentControlPointWorld.code = point->code;
                if (!(distance > reach) && difference <= 0x4000) {
                    g_forcedControlMode = 1;
                    break;
                }
                g_forcedControlMode = 2;
            }
        }
        region = navNextRegion();
    }
#else
    reach = CalculateDistanceBetweenPoints(position, projected) + 0.099999994f;
#if SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_Push(nullptr);
#endif
    while (region) {
        Vector3 localPosition;
        Vector3 localProjected;
        int32_t index;
        const NavNamedPoint *const points = ((const NavNamedPoint *)(region->namedCircles.data));
        njUnitMatrix(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(-region->yaw)));
        Matrix4x4_preTranslate(-region->origin.x, -region->origin.y, -region->origin.z);

        Matrix4x4_Transform(position, &localPosition);
        Matrix4x4_Transform(projected, &localProjected);
        for (index = 0; index < region->namedCircles.count; ++index) {
            float distance;
            int32_t difference;
            const NavNamedPoint *const point = &points[index];
            distance = CalculateDistanceBetweenPoints(&localProjected, &point->position);
            difference = ((int16_t)(point->yaw - yaw + region->yaw));
            if (difference < 0)
                difference = -difference;
            if (distance > 1.0f || difference > 0x2aaa)
                continue;
            g_currentControlPoint = point;
            njUnitMatrix(nullptr);
            Matrix4x4_preTranslate(region->origin.x, region->origin.y, region->origin.z);
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(region->yaw)));
            Matrix4x4_Transform(&point->position, &g_currentControlPointWorld.position);
            g_currentControlPointWorld.yaw = ((int16_t)(point->yaw + region->yaw));
            g_currentControlPointWorld.code = point->code;
            if (!(distance > reach) && difference <= 0x4000) {
                g_forcedControlMode = 1;
                break;
            }
            g_forcedControlMode = 2;
        }
        region = navNextRegion();
    }
#endif
    Matrix4x4_Pop(1);
}

int32_t navGetForcedControlMode() {
    return g_forcedControlMode;
}

const NavNamedPoint *navGetForcedControlPoint() {
    if (!g_currentControlPoint)
        return nullptr;
    return &g_currentControlPointWorld;
}

uint32_t ParseControlPointCodeDigits(uint32_t code) {
    int32_t index;
    uint32_t value;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    union ShenNameBytes name = {code};
    if (!isdigit((unsigned char)name.bytes[3]))
#else
    const char *const bytes = ((const char *)(&code));
    if (!isdigit(((unsigned char)(bytes[3]))))
#endif
        return 0xffffffffU;
    value = 0;
    for (index = 3; index >= 0; --index) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        const char digit = name.bytes[index];
#else
        const char digit = bytes[index];
#endif
        if (isdigit(((unsigned char)(digit))))
            value += (digit - '0') * kControlPointDecimalWeights[index];
    }
    return value;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
extern NavNamedPoint g_navigationSelectedNamedPoint;
#include "s1/nav_named_point_dc.inc"
#endif

#endif

const uint16_t kControlPointDecimalWeights[4] = {1000, 100, 10, 1};
