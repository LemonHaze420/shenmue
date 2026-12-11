#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#else
#include "s1/task/scen/scen_dc.h"
#endif

#if SHENMUE_IS_S1

void CAME_EndScriptedCamera() {
    Vector3 eye;
    Vector3 target;
    const MapControlData *control;
    CAME_SetCameraMoveActive(0);

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (control->ryo)
        CHAR_SetMotionFlags(control->ryo, 3, 1);
}
#endif

bool CAME_IsProtectedAuthorState(int32_t state) {
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
#if SHENMUE_IS_DEMO
    case 18:
#endif
    case 19:
        return true;
    default:
        return false;
    }
}

int32_t CAME_HasScriptedCameraControl() {
    const MapControlData *control;
    if (SCNC_GetCurrentActionType())
        return 1;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return ((int32_t)(FILM_GetExtent(control->filmTask))) != 0;
}

#if SHENMUE_IS_S1
void CAME_UpdateAuthorState(CameState *state) {
#else
void CAME_UpdateAuthorState(CameTaskDataPrefix *state) {
#endif
    int32_t selected;
    if (!CAME_HasScriptedCameraControl() && !CAME_IsProtectedAuthorState(state->previousAuthorState) && state->pendingState) {
        if (state->pendingState == 1)
            selected = 17;
    } else {
        selected = state->previousAuthorState;
    }
    if (state->authorState != selected) {
        if (state->authorState == 17) {
#if SHENMUE_IS_S1
            CAME_EndScriptedCamera();
#else
            CAME_RestorePlayerFollow();
#endif
        }
        state->authorState = selected;
        state->flags |= 1U;
#if SHENMUE_IS_S1
        if (selected == 6 || selected == 8) {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            control->ryo->renderOpacity = 1.0f;
        }
#endif
    }
}

#endif
