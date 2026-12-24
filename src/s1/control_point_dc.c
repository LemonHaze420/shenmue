#include "shenmue_dc.h"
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

void FindNearestControlPointForPos(const Vector3 *position, int32_t yaw, const Vector3 *projected) {
    float reach;
    NavRegion *region = navBeginRegion();
    g_currentControlPoint = nullptr;
    g_forcedControlMode = 0;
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
    const char *const bytes = ((const char *)(&code));
    if (!isdigit(((unsigned char)(bytes[3]))))
        return 0xffffffffU;
    value = 0;
    for (index = 3; index >= 0; --index) {
        const char digit = bytes[index];
        if (isdigit(((unsigned char)(digit))))
            value += (digit - '0') * kControlPointDecimalWeights[index];
    }
    return value;
}

#endif

const uint16_t kControlPointDecimalWeights[4] = {1000, 100, 10, 1};
