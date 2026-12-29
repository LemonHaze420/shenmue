void AllocFLMW(Character *character) {
#if SHENMUE_IS_S1
    int32_t index;
#endif
    ForkliftWork *const work = ((ForkliftWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_FLMW), sizeof(ForkliftWork), FLMW_Callback)));
    work->tuning = &kDefaultForkliftDriveProfile;
#if SHENMUE_IS_DEMO
    work->forkHeight = 0.0f;
    work->attachedLoadState = -1;
    work->visualOwner = nullptr;
    work->steerOffsetAngle = 0;
    work->driveSpeed = 0.0f;
    work->forkHeightLerpDone = -1;
    work->stopOnGoalArrival = -1;
    work->throttleDelta = 0.0f;
    work->moveDeltaX = 0.0f;
    work->moveDeltaZ = 0.0f;
    work->forkHeightStepRate = 0.05f;
    work->forkHeightMoveState = 0;
    work->followerLoadIds = ((shen_name *)(UINTPTR_MAX));
    work->pendingLoadCandidateId = ((shen_name)(kForkliftNoFollowerId));
    work->retained5a = 100;
    work->loadActionBlockState = 0;
    work->inputMask = UINT32_MAX;
    work->loadActionPhase = 0;
#else
    work->forkHeight = 0.001f;
    work->steerOffsetAngle = 0;
    work->driveSpeed = 0.0f;
    work->carriedLoad = nullptr;
    work->visualOwner = nullptr;
    SHEN_NAME_VALUE(work->ownerCharacter) = 0;
    work->attachedLoadState = 0;
    work->throttleDelta = 0.0f;
    work->forkHeightStepRate = 1.0f / 30.0f;
    work->forkHeightLerpDone = -1;
    work->stopOnGoalArrival = -1;
    work->followerLoadIds = ((shen_name *)(UINTPTR_MAX));
    work->pendingLoadCandidateId = ((shen_name)(kForkliftNoFollowerId));
    work->forkHeightMoveState = 0;
    work->loadActionBlockState = 0;
    work->inputMask = UINT32_MAX;
    work->loadSequencePhase = 0;
    work->reverseSoundBankId = -1;
    work->forwardSoundBankId = -1;
    work->retained8c = 0;
    work->activeDriveAudioBank = 0;
    work->steerLimit = work->tuning->maxSteerFixed16;
    work->steerStep = work->tuning->steerStepFixed16;
    work->goalDriveSpeedStep = 0.0f;
    work->sourcePositionX = 0.0f;
    work->sourcePositionZ = 0.0f;
    work->sourceYaw = 0;
    work->interactionProfile = 0;
    work->sideMode = 0;
    work->engineEnabledFrames = 0;
    g_flmwPlayerDriveActive = 0;
    g_flmwForwardInputPressed = 0;
    g_flmwSpacingAssistActive = 0;
    g_flmwPlayerForkProximityFrames = 0;
    g_flmwGlobalAicaBankId = -1;
    work->shadowCallback = CHAR_SetShadowCallback(character, flmwProcessShadowCallback);
    for (index = 0; index < 32; ++index)
        g_flmwNoLoadFootprintMathFnMask[index] = 0xff;
    g_flmwNoLoadFootprintMathFnMask[0] &= 0xdf;
#endif
}

void FLMW_Callback(Character *character, void *payload) {
    const ForkliftWork *const work = ((const ForkliftWork *)(payload));
#if SHENMUE_IS_DEMO
    Mt5Object *const model = ((Mt5Object *)(character->attachmentControl));
#else
    Mt5Object *const model = ((Mt5Object *)(character->model));
#endif
    Mt5Object *const forks = shenGetNodeByChildIdx(model, 3);
#if SHENMUE_IS_S1
    Mt5Object *const steeringLink = shenGetNodeByChildIdx(model, 154);
#endif
    Mt5Object *const wheelB = shenGetNodeByChildIdx(model, 8);
    Mt5Object *const wheelA = shenGetNodeByChildIdx(model, 18);
    Mt5Object *const steeringWheel = shenGetNodeByChildIdx(model, 23);
    forks->position.y = work->forkHeight;
#if SHENMUE_IS_S1
    steeringLink->rotation.z = 2 * work->steerOffsetAngle;
#endif
    wheelA->rotation.y = -work->steerOffsetAngle;
    steeringWheel->rotation.y = -work->steerOffsetAngle;
    wheelB->rotation.x = wheelB->rotation.x - (int32_t)(work->throttleDelta / (work->tuning->wheelDiameterA * 3.1399999f) * 65536.0f);
    wheelA->rotation.x = wheelA->rotation.x - (int32_t)(work->throttleDelta / (work->tuning->wheelDiameterB * 3.1399999f) * 65536.0f);
    steeringWheel->rotation.x = wheelA->rotation.x;
}

#if SHENMUE_IS_S1
void flmwProcessShadowCallback(Character *character) {
    const ForkliftWork *work;
    if (!character)
        return;
    work = FLMW_GetWork(character);
    if (!work->shadowCallback)
        return;
    shenGetNodeByChildIdx(((Mt5Object *)(character->shadowModel)), 3)->position.y = work->forkHeight;
    work->shadowCallback(character);
}
#endif
