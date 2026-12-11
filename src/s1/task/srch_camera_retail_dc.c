#include "shenmue_dc.h"
#include "s1/task/srch_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>

Vector3 g_searchScriptTarget;
uint32_t g_searchScriptTargetYaw;
uint32_t g_searchCameraOffsets[3];

void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *fullEye, const Vector3 *target, int32_t yaw, int32_t identifier) {
    const MapControlData *control;
    float distance;
    float blend;
    int32_t reverseYaw;
    int32_t axis;
    if (identifier < 0 && (g_currentSearchState == 2 || g_currentSearchState == 3 || g_currentSearchState == 5))
        identifier = -1 - identifier;

    if (identifier >= 0 && g_searchEntries && (g_searchEntries[identifier].flags & 0x100U)) {
        distance = 1.0999999f;
        blend = 0.35f;
    } else {
        distance = 2.1999998f;
        blend = 0.25f;
    }
    if (g_searchCameraTransitionActive)
        blend = SHEN_FMA(0.0031249998f, g_searchAccumulatedOffset, blend);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        mtwkGetCharaBonePosition(control->ryo, 0x2f, fullEye);
    else
        *fullEye = *target;
    reverseYaw = ((int32_t)(0U - ((uint32_t)(yaw))));
    fullEye->x = target->x - distance * njSin(reverseYaw);
    fullEye->y += 0.14999999f;
    fullEye->z = SHEN_FMA(njCos(reverseYaw), distance, target->z);
    for (axis = 0; axis < 3; ++axis)
        (&eye->x)[axis] = SHEN_FMA(blend, (&fullEye->x)[axis] - (&target->x)[axis], (&target->x)[axis]);
}

#endif
