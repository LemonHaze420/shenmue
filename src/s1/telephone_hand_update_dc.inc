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
        start = &position;
        CHAR_GetLocalPosition(target, (Vector3 *)start);
    } else {
        CHAR_SetLocalPosition(target, start);
    }
    if (!startRotation) {
        startRotation = &rotation;
        CHAR_GetLocalRotation(target, (Vector3i *)startRotation);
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
            sequence->channelDone[axis] = 0;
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
            if (!InitializeFcvSplineReader(&sequence->readers[axis], (float *)(sequence->coefficientPool + axis * 0x4c), 2, sequence->channels[axis].times,
                    sequence->channels[axis].values, sequence->channels[axis].slopes, 0)) {

            }
        }
    } else {
        sequence->channelDone[0] = sequence->channelDone[1] = sequence->channelDone[2] = 1;
    }
    if (endRotation) {
        from[3] = ((float)(startRotation->x)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        from[4] = ((float)(startRotation->y)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        from[5] = ((float)(startRotation->z)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        to[3] = ((float)(endRotation->x)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        to[4] = ((float)(endRotation->y)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        to[5] = ((float)(endRotation->z)) / TELEPHONE_ANGLE_UNITS_PER_DEGREE;
        durations[1] = rotationDuration;
        for (axis = 3; axis < 6; ++axis) {
            sequence->channelDone[axis] = 0;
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
            if (!InitializeFcvSplineReader(&sequence->readers[axis], (float *)(sequence->coefficientPool + axis * 0x4c), 2, sequence->channels[axis].times,
                    sequence->channels[axis].values, sequence->channels[axis].slopes, 0)) {

            }
        }
    } else {
        sequence->channelDone[3] = sequence->channelDone[4] = sequence->channelDone[5] = 1;
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#define TELM_PLAY_CUE SOND_ExecuteAICACommand
#else
#define TELM_PLAY_CUE shenExecuteAICACommand
#endif

void TELM_UpdateHandSequence(TelephoneWork *work, TelmHandSequence *sequence) {
    float values[3];
    Vector3 position;
    Vector3i angles;
    const int32_t *cues = kTelephoneHandCueTable;
    int32_t *done = sequence->channelDone;
    FcvSplineReader *readers = sequence->readers;
    int32_t axis;
    int32_t complete = 0;
    uint8_t control = 0;
    switch (sequence->state) {
    case 0:
        return;
    case 1:
        return;
    case 2:
#if SHENMUE_IS_S1
        if (!shenGetPlayerGameState())
            return;
#endif
        if (sequence->reverse)
            control = 2;
        HND_ResetMotion(sequence->hand, 1, (int16_t)sequence->sequenceId, 1);
        HND_SetRootRotation(sequence->hand, 0, 0, 0);
        HND_SetNewData(sequence->hand, (int16_t)sequence->sequenceId, (int16_t)sequence->startFrame, (int16_t)sequence->endFrame,
            (int16_t)sequence->startFrame, control, sequence->frameStep, (int16_t)sequence->blendFrames);
        sequence->state = 3;
        sequence->frame = 1.0f;
        sequence->frameCounter = 0.0f;
        sequence->firstCuePlayed = 0;
        sequence->secondCuePlayed = 0;
        return;
    case 3:
        break;
    default:
        return;
    }
    if (!sequence->blendPending && HND_IsPlaybackComplete(sequence->hand)) {
        if (sequence->cuesEnabled) {
            int32_t index;
            for (index = 0; cues[index] != -1; index += 4) {
                if (!sequence->secondCuePlayed && cues[index] == sequence->sequenceId && cues[index + 3] == 0) {
                    TELM_PLAY_CUE(((uint32_t)(cues[index + 4])), 0, 0);
#if SHENMUE_IS_S1
                    work->audioResetLatched = cues[index + 4] == 0x605ab;
#endif
                    sequence->secondCuePlayed = 1;
                }
            }
        }
        if (sequence->loop) {
            if (sequence->reverse)
                control = 2;
            HND_ResetMotion(sequence->hand, 1, (int16_t)sequence->sequenceId, 1);
            HND_SetRootRotation(sequence->hand, 0, 0, 0);
            HND_SetNewData(sequence->hand, (int16_t)sequence->sequenceId, (int16_t)sequence->startFrame, (int16_t)sequence->endFrame,
                (int16_t)sequence->startFrame, control, sequence->frameStep, (int16_t)sequence->restartBlendFrames);
            sequence->frame = 1.0f;
            sequence->frameCounter = 0.0f;
            sequence->firstCuePlayed = 0;
            sequence->secondCuePlayed = 0;
        } else {
            sequence->finished = 1;
        }
    } else if (sequence->cuesEnabled && !sequence->blendPending) {
        int32_t index;
        for (index = 0; cues[index] != -1; index += 4) {
            if (!sequence->firstCuePlayed && cues[index] == sequence->sequenceId && cues[index + 1] <= ((int32_t)(sequence->frame))) {
                TELM_PLAY_CUE(((uint32_t)(cues[index + 2])), 0, 0);
#if SHENMUE_IS_S1
                work->audioResetLatched = cues[index + 2] == 0x605ab;
#endif
                sequence->firstCuePlayed = 1;
            }
            if (!sequence->secondCuePlayed && cues[index] == sequence->sequenceId && cues[index + 3] <= ((int32_t)(sequence->frame))) {
                TELM_PLAY_CUE(((uint32_t)(cues[index + 4])), 0, 0);
#if SHENMUE_IS_S1
                work->audioResetLatched = cues[index + 4] == 0x605ab;
#endif
                sequence->secondCuePlayed = 1;
            }
        }
    }
    if ((done[0] == 0) | (done[1] == 0) | (done[2] == 0)) {
        for (axis = 0; axis < 3; ++axis) {
            if (!done[axis] && !Sequence_ReadTranslationFCVKey(&readers[axis], sequence->frameCounter, &values[axis]))
                done[axis] = 1;
        }
        position.x = values[0];
        position.y = values[1];
        position.z = values[2];
        CHAR_SetLocalPosition(sequence->target, &position);
    }
    if ((done[3] == 0) | (done[4] == 0) | (done[5] == 0)) {
        for (axis = 3; axis < 6; ++axis) {
            if (!done[axis] && !Sequence_ReadTranslationFCVKey(&readers[axis], sequence->frameCounter, &values[axis - 3]))
                done[axis] = 1;
        }
        angles.x = ((int32_t)(values[0] * 8192.0f / 45.0f)) & 0xffff;
        angles.y = ((int32_t)(values[1] * 8192.0f / 45.0f)) & 0xffff;
        angles.z = ((int32_t)(values[2] * 8192.0f / 45.0f)) & 0xffff;
        CHAR_SetLocalRotation(sequence->target, &angles);
    }
    sequence->frame = ((float)(HND_GetFrame(sequence->hand)));
    if (sequence->blendPending && sequence->frame > 0.0f)
        sequence->blendPending = 0;
    ++sequence->frameCounter;
    if (sequence->finished)
        complete = 1;
    for (axis = 0; axis < 6; ++axis) {
        if (!done[axis])
            complete = 0;
    }
    if (complete)
        sequence->state = 0;
}

#undef TELM_PLAY_CUE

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
    UNFO_FreeMemory(work->cameraSequence.coefficientPool);
    UNFO_FreeMemory(work->ownerSequence.coefficientPool);
#endif
    SCNT_DisableSubtitles(work->scenarioTask);
    UI_SetDefaultHelp(work->savedHelpTokenId, work->savedButtonId);
}
