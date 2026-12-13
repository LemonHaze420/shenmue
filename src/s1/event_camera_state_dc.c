#include "shenmue_dc.h"
#include "s1/event_camera_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#endif

int32_t g_eventCameraFrame = 0;
Vector3 g_tmp_seqdata_pos = SHEN_ZERO;
Vector3i g_tmp_seqdata_rot = SHEN_ZERO;
#if SHENMUE_IS_S1
uint8_t g_animatedCameraCollisionCheck = 0;
uint8_t g_eventCameraSequenceActive = 0;
#else
int32_t g_eventCameraSequenceActive = 0;
#endif

#if SHENMUE_IS_S1

void CAME_EndScriptedCamera() {
    Vector3 eye;
    Vector3 target;
    Character *ryo;
    CAME_SetCameraMoveActive(0);

    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    ryo = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (ryo)
        CHAR_SetMotionFlags(ryo, 3, 1);
}
#endif

int32_t ASEQ_GetFrameIndex() {
    return g_eventCameraFrame;
}

int32_t ASEQ_IsEventCameraState() {
    return CAME_GetAuthorGameState() == 6 ? 1 : 0;
}

int32_t ASEQ_IsCameraActive() {
#if SHENMUE_IS_S1
    return g_eventCameraSequenceActive && ASEQ_IsEventCameraState() ? 1 : 0;
#else
    return CAME_GetAuthorGameState() == 6 && g_eventCameraSequenceActive ? 1 : 0;
#endif
}

void ASEQ_SetBaseTransform(const Vector3 *position, const Vector3i *rotation) {
    g_tmp_seqdata_pos = *position;
    g_tmp_seqdata_rot = *rotation;
}

void ASEQ_GetBaseTransform(Vector3 *position, Vector3i *rotation) {
    *position = g_tmp_seqdata_pos;
    *rotation = g_tmp_seqdata_rot;
}

#if SHENMUE_IS_DEMO
void ASEQ_SetDo_coli_check(int32_t value) {
    g_aseq_do_coli_check = value;
}
#endif

#if SHENMUE_IS_DEMO
int32_t ASEQ_GetDo_coli_check() {
    return g_aseq_do_coli_check;
}
#endif

#if SHENMUE_IS_DEMO
void ASEQ_NoOp_0() {
}
#endif

#endif
