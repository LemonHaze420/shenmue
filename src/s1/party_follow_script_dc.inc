void Script_ptmvControlTrailFollow(ScenarioContext *context, void *parameters) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, ((const uint32_t *)(parameters))[1]);
    PartyWork *const work = ((PartyWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_PTMV))));
    PartyMotionWork *const motion = MOTN_getMOTM(character);
    if (*((const uint32_t *)(parameters)) == 0xffffffffU) {
        if ((int8_t)work->active == 1) {
            motion->motionFlags |= work->savedMotionFlags;
            motion->blendMode = work->savedBlendMode;
            motion->blendFrameCount = work->savedBlendFrames;
            motion->playbackRate = work->savedPlaybackRate;
            motion->interpolationAmount = work->savedInterpolationAmount;
            MOTM_SetActive(character, work->savedMotionEnabled);
            MOTI_SetPendingAnimation(motion, 236);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            CPCT_ClearCameraHeightFlag();
#else
            SetPlayerSimpleStat(1, GetPlayerSimpleStat(1) & ~1U);
#endif
            work->active = 0;
        }
        return;
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    work->savedMotionFlags = 0;
    work->savedMotionFlags |= motion->motionFlags & 0x40U;
#else
    work->savedMotionFlags = motion->motionFlags & 0x40U;
#endif
    work->savedMotionFlags |= motion->motionFlags & 0x100U;
    work->savedBlendMode = motion->blendMode;
    work->savedBlendFrames = motion->blendFrameCount;
    work->savedPlaybackRate = motion->playbackRate;
    work->savedInterpolationAmount = motion->interpolationAmount;
    work->savedMotionEnabled = MOTM_IsActive(character);
    motion->blendMode = 1;
    motion->blendFrameCount = 5;
    motion->motionFlags |= 0x40U;
    motion->playbackRate = 1.0f;
    MOTM_SetActive(character, 0);
    motion->interpolationAmount = 0.0f;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    {
        Character *const source = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
        work->source = source;
    }
#else
    work->source = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(parameters)));
#endif
    work->owner = character;
    work->mode = ((uint8_t)(((const uint32_t *)(parameters))[2]));
    work->animationId = MOTI_GetCurrentAnimationId(motion);
    work->moveState = 0;
    work->currentStep = 0.0f;
    work->runLatch = 0;
    if (work->needsPathInitialization) {
        Vector3 root;
        PTMV_ResetTrail(work);
        work->followSpeedScale = 1.0f;
        PTMV_UpdateCameraSpacing(work);
        work->lateralOffset = g_partyLateralOffset;
        work->forwardOffset = 0.0f;

        MOTN_ReadRootPositionAtStart(735, 0, &root);
        work->walkStep = -root.z;
        MOTN_ReadRootPositionAtStart(724, 0, &root);
        work->runStep = -root.z;
        work->needsPathInitialization = 0;
    } else {
        PTMV_SelectReachableTrail(character, work, 0);
    }
    work->followerYaw = CHAR_GetLocalYaw(character);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    CPCT_SetCameraHeightFlag();
#else
    SetPlayerSimpleStat(1, GetPlayerSimpleStat(1) | 1U);
#endif
    work->active = 1;
#if SHENMUE_IS_S1
    CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_PTMV), 1);
#else
    CHAR_SetComponentActive(character, COMPONENT_PTMV, 1);
#endif
}
