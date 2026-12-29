#include "shenmue_dc.h"

#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/came_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/telephone_display_dc.inc"
#endif

void TELM_GetDialFollowPosition(TelephoneWork *work, Vector3 *output, const Vector3 *input, int32_t yaw) {
    Matrix4x4 matrix;
    Vector3i rotation;
    Vector3 position;
    uint32_t angle;
    Mt5Object *parent = shenGetNodeByChildIdx(work->hmdl, 1);
    parent = parent->parent;
    PushUnitMatrix();

    MT5_GetNodeMatrix(&matrix, work->hmdl, parent);
    Matrix4x4_preTranslate(input->x, input->y, input->z);
    GetTranslation(&position);
    angle = ((uint32_t)(yaw)) + 0x4444U;
    position.x += CosFixed(((int32_t)(angle))) * 0.032999997f;
    position.z += SinFixed(((int32_t)(angle))) * 0.032999997f;

    Matrix4x4_ExtractEulerAngles(&matrix, &rotation);
    MATRIX_CALL(RotateAroundX_Wrapper)(rotation.x);
    MATRIX_TRANSFORM_POINT(position, *output);
    MATRIX_CALL(Pop)(1);
}

#if SHENMUE_IS_S1

void TELM_EnterDialSelection() {
}

void TELM_LeaveDialSelection() {
}

#endif

#endif
