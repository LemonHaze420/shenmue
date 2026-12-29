#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/event_camera_dc.h"
#include "s1/task/came_dc.h"

void TELM_StartCameraSequence(TelephoneWork *work, const Vector3 *eye, const Vector3 *target, float duration) {
    work->authSequence.flags = ASF_USE_ZANGLE_ANIMATION | ASF_USE_FOV_ANIMATION | ASF_USE_OBJECT_POS_ROT_1 | ASF_INVERT_OBJECT_ROT_1 | ASF_USE_OBJECT_POS_ROT_2 |
        ASF_INVERT_OBJECT_ROT_2 | ASF_USE_CURRENT_POSITION_1 | ASF_USE_CURRENT_POSITION_2;
    work->authSequence.eyeX.values[1] = eye->x;
    work->authSequence.eyeY.values[1] = eye->y;
    work->authSequence.eyeZ.values[1] = eye->z;
    work->authSequence.targetX.values[1] = target->x;
    work->authSequence.targetY.values[1] = target->y;
    work->authSequence.targetZ.values[1] = target->z;
    work->authSequence.eyeX.keyCount = 2;
    work->authSequence.eyeY.keyCount = 2;
    work->authSequence.eyeZ.keyCount = 2;
    work->authSequence.eyeX.times[0] = 0.0f;
    work->authSequence.eyeY.times[0] = 0.0f;
    work->authSequence.eyeZ.times[0] = 0.0f;
    work->authSequence.eyeX.slopes[0] = 0.0f;
    work->authSequence.eyeY.slopes[0] = 0.0f;
    work->authSequence.eyeZ.slopes[0] = 0.0f;
    work->authSequence.eyeX.times[1] = duration;
    work->authSequence.eyeY.times[1] = duration;
    work->authSequence.eyeZ.times[1] = duration;
    work->authSequence.eyeX.slopes[1] = 0.0f;
    work->authSequence.eyeY.slopes[1] = 0.0f;
    work->authSequence.eyeZ.slopes[1] = 0.0f;
    work->authSequence.targetX.keyCount = 2;
    work->authSequence.targetY.keyCount = 2;
    work->authSequence.targetZ.keyCount = 2;
    work->authSequence.targetX.times[0] = 0.0f;
    work->authSequence.targetY.times[0] = 0.0f;
    work->authSequence.targetZ.times[0] = 0.0f;
    work->authSequence.targetX.slopes[0] = 0.0f;
    work->authSequence.targetY.slopes[0] = 0.0f;
    work->authSequence.targetZ.slopes[0] = 0.0f;
    work->authSequence.targetX.times[1] = duration;
    work->authSequence.targetY.times[1] = duration;
    work->authSequence.targetZ.times[1] = duration;
    work->authSequence.targetX.slopes[1] = 0.0f;
    work->authSequence.targetY.slopes[1] = 0.0f;
    work->authSequence.targetZ.slopes[1] = 0.0f;
    work->authSequence.roll.keyCount = 2;
    work->authSequence.roll.times[0] = 0.0f;
    work->authSequence.roll.values[0] = 0.0f;
    work->authSequence.roll.slopes[0] = 0.0f;
    work->authSequence.roll.times[1] = duration;
    work->authSequence.roll.values[1] = 0.0f;
    work->authSequence.roll.slopes[1] = 0.0f;
    work->authSequence.fieldOfView.keyCount = 2;
    work->authSequence.fieldOfView.times[0] = 0.0f;
    work->authSequence.fieldOfView.values[0] = ((float)(CAME_GetFieldOfView())) / 182.044434f;
    work->authSequence.fieldOfView.slopes[0] = 0.0f;
    work->authSequence.fieldOfView.times[1] = duration;
    work->authSequence.fieldOfView.values[1] = 27.5f;
    work->authSequence.fieldOfView.slopes[1] = 0.0f;
    work->authEyePosition = *eye;
    work->authTargetPosition = *target;
    SetNewAuthorGameState(14);
    StartAnimatedCamera(&work->authSequence, work->ownerTaskData, work->ownerTaskData);
}

#endif
