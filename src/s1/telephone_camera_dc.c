#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/event_camera_dc.h"
#include "s1/task/came_dc.h"

void TELM_StartCameraSequence(TelephoneWork *work, const Vector3 *eye, const Vector3 *target, float duration) {
    int32_t index;
    TelephoneAuthSequence *sequence = &(work->authSequence);
    sequence->flags = ASF_USE_ZANGLE_ANIMATION | ASF_USE_FOV_ANIMATION | ASF_USE_OBJECT_POS_ROT_1 | ASF_INVERT_OBJECT_ROT_1 | ASF_USE_OBJECT_POS_ROT_2 |
        ASF_INVERT_OBJECT_ROT_2 | ASF_USE_CURRENT_POSITION_1 | ASF_USE_CURRENT_POSITION_2;
    sequence->channels[0].values[1] = eye->x;
    sequence->channels[1].values[1] = eye->y;
    sequence->channels[2].values[1] = eye->z;
    sequence->channels[3].values[1] = target->x;
    sequence->channels[4].values[1] = target->y;
    sequence->channels[5].values[1] = target->z;
    for (index = 0; index < 6; ++index) {
        FcvSplineChannel *channel = &(sequence->channels[index]);
        channel->keyCount = 2;
        channel->times[0] = 0.0f;
        channel->times[1] = duration;
        channel->slopes[0] = 0.0f;
        channel->slopes[1] = 0.0f;
    }
    sequence->channels[6].keyCount = 2;
    sequence->channels[6].times[0] = 0.0f;
    sequence->channels[6].times[1] = duration;
    sequence->channels[6].values[0] = 0.0f;
    sequence->channels[6].values[1] = 0.0f;
    sequence->channels[6].slopes[0] = 0.0f;
    sequence->channels[6].slopes[1] = 0.0f;
    sequence->channels[7].keyCount = 2;
    sequence->channels[7].times[0] = 0.0f;
    sequence->channels[7].times[1] = duration;
    sequence->channels[7].values[0] = ((float)(CAME_GetFieldOfView())) / kTelephoneAngleUnitsPerDegree;
    sequence->channels[7].values[1] = 27.5f;
    sequence->channels[7].slopes[0] = 0.0f;
    sequence->channels[7].slopes[1] = 0.0f;
    work->authEyePosition = *eye;
    work->authTargetPosition = *target;
    SetNewAuthorGameState(14);
    StartAnimatedCamera(&(*sequence), work->ownerTaskData, work->ownerTaskData);
}

#endif
