#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_hand_dc.h"
#include "s1/task/sond_dc.h"
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/scnt_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif

#if !MATCHING
void CAME_GetEyePosition(Vector3 *position);
void CAME_GetTargetPosition(Vector3 *position);
void navRequestSpecialControl(uint32_t request);
void ryoReleaseControlBlock();
void ryoBlockControl();
void SCNT_DisableSubtitles(Task *scenario);
void UI_SetDefaultHelp(int8_t token, uint8_t button);
#endif

bool TELM_IsCameraSettled(TelephoneWork *work) {
    Vector3 eye, target;
    CAME_GetEyePosition(&eye);
    CAME_GetTargetPosition(&target);
    if (work->authEyePosition.x == eye.x && work->authEyePosition.y == eye.y && work->authEyePosition.z == eye.z && work->authTargetPosition.x == target.x &&
        work->authTargetPosition.y == target.y && work->authTargetPosition.z == target.z)
        return true;
    work->authEyePosition = eye;
    work->authTargetPosition = target;
    return false;
}

void TELM_StartHandSequence(TelmHandSequence *sequence, Character *target, const Vector3 *start, const Vector3 *end, float duration,
    const Vector3i *startRotation, const Vector3i *endRotation, float rotationDuration, int32_t sequenceId, float startFrame, float endFrame, float frameStep,
    float blendFrames, float restartBlendFrames, int32_t loop, int32_t cuesEnabled) {
    float from[6];
    float to[6];
    float durations[2];
    Vector3 position;
    Vector3i rotation;
    int32_t axis;
    sequence->target = target;
    sequence->state = 2;
    sequence->finished = 0;
    if (sequenceId < 0) {
        sequenceId = -sequenceId;
        sequence->reverse = 1;
    } else {
        sequence->reverse = 0;
    }
    sequence->sequenceId = sequenceId;
    sequence->startFrame = startFrame;
    sequence->endFrame = endFrame;
    sequence->frameStep = frameStep;
    sequence->blendFrames = blendFrames;
    sequence->restartBlendFrames = restartBlendFrames;
    sequence->loop = loop;
    sequence->blendPending = ((int32_t)(blendFrames));
    sequence->cuesEnabled = cuesEnabled;
    if (!start) {
        CHAR_GetLocalPosition(target, &position);
        start = &position;
    } else {
        CHAR_SetLocalPosition(target, start);
    }
    if (!startRotation) {
        CHAR_GetLocalRotation(target, &rotation);
        startRotation = &rotation;
    } else {
        CHAR_SetLocalRotation(target, startRotation);
    }
    if (end) {
        from[0] = start->x;
        from[1] = start->y;
        from[2] = start->z;
        to[0] = end->x;
        to[1] = end->y;
        to[2] = end->z;
        durations[0] = duration;
        for (axis = 0; axis < 3; ++axis) {
            sequence->positionDone[axis] = 0;
            sequence->channels[axis].keyCount = 2;
            sequence->channels[axis].times[0] = 0.0f;
            sequence->channels[axis].times[1] = durations[axis / 3];
            sequence->channels[axis].values[0] = from[axis];
            sequence->channels[axis].values[1] = to[axis];
            sequence->channels[axis].slopes[0] = 0.0f;
            sequence->channels[axis].slopes[1] = 0.0f;
            sequence->readers[axis].keyCount = 2;
            sequence->readers[axis].times = sequence->channels[axis].times;
            sequence->readers[axis].values = sequence->channels[axis].values;
            sequence->readers[axis].slopes = sequence->channels[axis].slopes;
#if SHENMUE_IS_DEMO
            InitializeFcvSplineReader(&sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes, 0);
#else
#if MATCHING
            ((int32_t (*)(FcvSplineReader *, float *, int32_t, const float *, const float *, const float *, int32_t))(InitializeFcvSplineReader))(
                &sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes, 0);
#else
            InitializeFcvSplineReader(&sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes);
#endif
#endif
        }
    } else {
        sequence->positionDone[2] = 1;
        sequence->positionDone[1] = 1;
        sequence->positionDone[0] = 1;
    }
    if (endRotation) {
        from[3] = ((float)(startRotation->x)) / kTelephoneAngleUnitsPerDegree;
        from[4] = ((float)(startRotation->y)) / kTelephoneAngleUnitsPerDegree;
        from[5] = ((float)(startRotation->z)) / kTelephoneAngleUnitsPerDegree;
        to[3] = ((float)(endRotation->x)) / kTelephoneAngleUnitsPerDegree;
        to[4] = ((float)(endRotation->y)) / kTelephoneAngleUnitsPerDegree;
        to[5] = ((float)(endRotation->z)) / kTelephoneAngleUnitsPerDegree;
        durations[1] = rotationDuration;
        for (axis = 3; axis < 6; ++axis) {
            sequence->positionDone[axis] = 0;
            sequence->channels[axis].keyCount = 2;
            sequence->channels[axis].times[0] = 0.0f;
            sequence->channels[axis].times[1] = durations[axis / 3];
            sequence->channels[axis].values[0] = from[axis];
            sequence->channels[axis].values[1] = to[axis];
            sequence->channels[axis].slopes[0] = 0.0f;
            sequence->channels[axis].slopes[1] = 0.0f;
            sequence->readers[axis].keyCount = 2;
            sequence->readers[axis].times = sequence->channels[axis].times;
            sequence->readers[axis].values = sequence->channels[axis].values;
            sequence->readers[axis].slopes = sequence->channels[axis].slopes;
#if SHENMUE_IS_DEMO
            InitializeFcvSplineReader(&sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes, 0);
#else
#if MATCHING
            ((int32_t (*)(FcvSplineReader *, float *, int32_t, const float *, const float *, const float *, int32_t))(InitializeFcvSplineReader))(
                &sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes, 0);
#else
            InitializeFcvSplineReader(&sequence->readers[axis], ((float *)(sequence->coefficientPool + axis * 0x4c)), 2, sequence->channels[axis].times,
                sequence->channels[axis].values, sequence->channels[axis].slopes);
#endif
#endif
        }
    } else {
        sequence->rotationDone[2] = 1;
        sequence->rotationDone[1] = 1;
        sequence->rotationDone[0] = 1;
    }
}

void TELM_UpdateHandSequence(TelephoneWork *work, TelmHandSequence *sequence) {
    int32_t axis;
    int32_t complete;
    if (sequence->state == 2) {
        int16_t firstFrame;
#if SHENMUE_IS_S1
        if (!((uint8_t)(UI_GetInputMode())))
            return;
#endif
        HND_ResetMotion(sequence->hand, 1, ((int16_t)(sequence->sequenceId)), 1);
        HND_SetRootRotation(sequence->hand, 0, 0, 0);
        firstFrame = ((int16_t)(sequence->startFrame));
        HND_SetNewData(sequence->hand, ((int16_t)(sequence->sequenceId)), firstFrame, ((int16_t)(sequence->endFrame)), firstFrame, sequence->reverse ? 2 : 0,
            sequence->frameStep, ((int16_t)(sequence->blendFrames)));
        sequence->state = 3;
        sequence->frame = 1.0f;
        sequence->frameCounter = 0.0f;
        sequence->firstCuePlayed = 0;
        sequence->secondCuePlayed = 0;
        return;
    }
    if (sequence->state != 3)
        return;
    if (!sequence->blendPending && HND_IsPlaybackComplete(sequence->hand)) {
        if (sequence->cuesEnabled) {
            int32_t index;
            for (index = 0; kTelephoneHandCueTable[index] != -1; index += 4) {
                if (!sequence->secondCuePlayed && kTelephoneHandCueTable[index] == sequence->sequenceId && kTelephoneHandCueTable[index + 3] == 0) {
                    shenExecuteAICACommand(((uint32_t)(kTelephoneHandCueTable[index + 4])), 0, 0);
#if SHENMUE_IS_S1
                    work->audioResetLatched = kTelephoneHandCueTable[index + 4] == 0x605ab;
#endif
                    sequence->secondCuePlayed = 1;
                }
            }
        }
        if (sequence->loop) {
            int16_t firstFrame;
            HND_ResetMotion(sequence->hand, 1, ((int16_t)(sequence->sequenceId)), 1);
            HND_SetRootRotation(sequence->hand, 0, 0, 0);
            firstFrame = ((int16_t)(sequence->startFrame));
            HND_SetNewData(sequence->hand, ((int16_t)(sequence->sequenceId)), firstFrame, ((int16_t)(sequence->endFrame)), firstFrame,
                sequence->reverse ? 2 : 0, sequence->frameStep, ((int16_t)(sequence->restartBlendFrames)));
            sequence->frame = 1.0f;
            sequence->frameCounter = 0.0f;
            sequence->firstCuePlayed = 0;
            sequence->secondCuePlayed = 0;
        } else {
            sequence->finished = 1;
        }
    } else if (sequence->cuesEnabled && !sequence->blendPending) {
        int32_t index;
        for (index = 0; kTelephoneHandCueTable[index] != -1; index += 4) {
            if (!sequence->firstCuePlayed && kTelephoneHandCueTable[index] == sequence->sequenceId &&
                kTelephoneHandCueTable[index + 1] <= ((int32_t)(sequence->frame))) {
                shenExecuteAICACommand(((uint32_t)(kTelephoneHandCueTable[index + 2])), 0, 0);
#if SHENMUE_IS_S1
                work->audioResetLatched = kTelephoneHandCueTable[index + 2] == 0x605ab;
#endif
                sequence->firstCuePlayed = 1;
            }
            if (!sequence->secondCuePlayed && kTelephoneHandCueTable[index] == sequence->sequenceId &&
                kTelephoneHandCueTable[index + 3] <= ((int32_t)(sequence->frame))) {
                shenExecuteAICACommand(((uint32_t)(kTelephoneHandCueTable[index + 4])), 0, 0);
#if SHENMUE_IS_S1
                work->audioResetLatched = kTelephoneHandCueTable[index + 4] == 0x605ab;
#endif
                sequence->secondCuePlayed = 1;
            }
        }
    }
    if ((sequence->positionDone[0] == 0) | (sequence->positionDone[1] == 0) | (sequence->positionDone[2] == 0)) {
        Vector3 position;
        float values[3];
        for (axis = 0; axis < 3; ++axis) {
            if (!sequence->positionDone[axis] && !Sequence_ReadFCVKey(&sequence->readers[axis], sequence->frameCounter, &values[axis]))
                sequence->positionDone[axis] = 1;
        }
        position.x = values[0];
        position.y = values[1];
        position.z = values[2];
        CHAR_SetLocalPosition(sequence->target, &position);
    }
    if ((sequence->rotationDone[0] == 0) | (sequence->rotationDone[1] == 0) | (sequence->rotationDone[2] == 0)) {
        float values[3];
        Vector3i angles;
        for (axis = 0; axis < 3; ++axis) {
            if (!sequence->rotationDone[axis] && !Sequence_ReadFCVKey(&sequence->readers[axis + 3], sequence->frameCounter, &values[axis]))
                sequence->rotationDone[axis] = 1;
        }
        angles.x = ((int32_t)(values[0] * 8192.0f / 45.0f)) & 0xffff;
        angles.y = ((int32_t)(values[1] * 8192.0f / 45.0f)) & 0xffff;
        angles.z = ((int32_t)(values[2] * 8192.0f / 45.0f)) & 0xffff;
        CHAR_SetLocalRotation(sequence->target, &angles);
    }
    sequence->frame = ((float)(HND_GetFrame(sequence->hand)));
    if (sequence->blendPending && sequence->frame > 0.0f)
        sequence->blendPending = 0;
    sequence->frameCounter += 1.0f;
    complete = sequence->finished ? 1 : 0;
    for (axis = 0; axis < 6; ++axis) {
        if (!sequence->positionDone[axis])
            complete = 0;
    }
    if (complete)
        sequence->state = 0;
}

void TELM_Cleanup(TelephoneWork *work) {
    work->active = 0;
    HND_ResetMotion(work->cameraSequence.hand, 0, 0, 1);
    HND_ResetMotion(work->ownerSequence.hand, 0, 0, 1);
    HND_UnregisterMotion(work->handMotionTaskData);
#if SHENMUE_IS_S1
    if (work->ownerNode) {
        CHAR_SetMotionFlags(work->ownerNode, 3, 0);
        work->ownerNode = nullptr;
    }
    if (work->cameraNode) {
        CHAR_SetMotionFlags(work->cameraNode, 3, 0);
        work->cameraNode = nullptr;
    }
#else
    CHAR_SetMotionFlags(work->ownerNode, 3, 0);
    CHAR_SetMotionFlags(work->cameraNode, 3, 0);
#endif
    if (work->receiverNode) {
        CHAR_SetMotionFlags(work->receiverNode, 0, 0);
        CHAR_RequestRetirement(work->receiverNode, 0);
        work->receiverNode = nullptr;
    }
    work->currentPeerNode = nullptr;
    work->currentPeerMode = -1;
#if SHENMUE_IS_S1
    ryoRequestNewMode(work->savedCpctAnimState);
    if (work->playerOwnedFrame) {
    }
#else
    navRequestSpecialControl(((uint32_t)(work->savedCpctAnimState)));
    if (work->playerOwnedFrame)
        ryoReleaseControlBlock();
    else
        ryoBlockControl();
#endif
#if SHENMUE_IS_S1
    if (work->cameraSequence.coefficientPool) {
        HLib_FreeTaskData(((TaskData *)(work->cameraSequence.coefficientPool)), SHEN_NAME_VALUE(TELEPHONE_RIGHT_COEFFICIENTS));
        work->cameraSequence.coefficientPool = nullptr;
    }
    if (work->ownerSequence.coefficientPool) {
        HLib_FreeTaskData(((TaskData *)(work->ownerSequence.coefficientPool)), SHEN_NAME_VALUE(TELEPHONE_LEFT_COEFFICIENTS));
        work->ownerSequence.coefficientPool = nullptr;
    }
#else
    HLib_FreeTaskDataDefault(((TaskData *)(work->cameraSequence.coefficientPool)));
    HLib_FreeTaskDataDefault(((TaskData *)(work->ownerSequence.coefficientPool)));
#endif
    SCNT_DisableSubtitles(work->scenarioTask);
    UI_SetDefaultHelp(((int8_t)(work->savedHelpTokenId)), ((uint8_t)(work->savedButtonId)));
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kTelephoneHandCueTable[10] = {587, 15, -1, -1, -1, 584, 24, -1, -1, -1};
#endif
