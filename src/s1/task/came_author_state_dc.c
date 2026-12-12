#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/film_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#else
#include "s1/task/scen/scen_dc.h"
#include "s1/player_control_dc.h"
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

#if SHENMUE_IS_DEMO
int32_t CAME_HasScriptedCameraControl() {
    return SCNC_GetCurrentActionType() || ((int32_t)(FILM_GetExtent(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask)));
}
#endif

#if SHENMUE_IS_S1
void CAME_UpdateAuthorState(CameState *state) {
#else
void CAME_UpdateAuthorState(CameTaskDataPrefix *state) {
#endif
    int32_t selected;
#if SHENMUE_IS_S1
    if (SCNC_GetCurrentActionType() || ((int32_t)(FILM_GetExtent(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->filmTask))) ||
        CAME_IsProtectedAuthorState(state->previousAuthorState)) {
#else
    if (CAME_HasScriptedCameraControl() || CAME_IsProtectedAuthorState(state->previousAuthorState)) {
#endif
        selected = state->previousAuthorState;
    } else {
        switch (state->pendingState) {
        case 0:
            selected = state->previousAuthorState;
            break;
        case 1:
            selected = 17;
            break;
        }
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
        switch (selected) {
        case 6:
        case 8:
            ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo->renderOpacity = 1.0f;
            break;
        }
#endif
    }
}

#if SHENMUE_IS_S1
void SetNewAuthorGameState(int32_t state) {
    CameState *camera;
    SRCH_ReleaseLockOnCamera();
    camera = &g_cameState;
    camera->previousAuthorState = state;
    CAME_UpdateAuthorState(camera);
}

void ApplyPendingGameState(int32_t state) {
    CameState *const camera = &g_cameState;
    camera->pendingState = state;
    CAME_UpdateAuthorState(camera);
}
#else
void ApplyPendingGameState(int32_t value) {
    CameTaskDataPrefix *const state = CAME_GetTaskData();
    state->pendingState = value;
    CAME_UpdateAuthorState(state);
}

void SetNewAuthorGameState(int32_t state) {
    CameTaskDataPrefix *work;
    SRCH_ReleaseLockOnCamera();
    work = CAME_GetTaskData();
    work->previousAuthorState = state;
    CAME_UpdateAuthorState(work);
    switch (state) {
    case 6:
    case 7:
    case 9:
        g_playerDiagonalWalkStartsEnabled = 0;
    }
}
#endif

#endif
