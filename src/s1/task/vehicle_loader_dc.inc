void LoadAndSetupFBGG(Character *character) {
    FBGGWork *work;
    const char *const sounds[8] = {nullptr, nullptr, "bgm076.snd", "e1dobmin.snd", nullptr, nullptr, nullptr, nullptr};
    FBGGModelNode *model;
    int8_t mode;
    work = ((FBGGWork *)(AllocateHeapMemoryMODL(character, kFBGGComponent, sizeof(FBGGWork), nullptr)));
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SetHeapMemoryDrawCallback(character, kFBGGComponent, FBGG_Callback);
#else
    if (character)
        HLib_GetCharacterComponent(character, kFBGGComponent)->drawCallback = FBGG_Callback;
#endif
    work->riderEngaged = 0;
    work->reserved00c = 0.0f;
    work->speedTier = 0;
    work->reserved010 = 0.0f;
    work->reserved014 = 0.0f;
    model = ((FBGGModelNode *)(character->model));
    if (!model)
        return;
    mode = (int8_t)FBGG_CaptureModelNodePositions(model, work);
    if (mode)
        return;
    work->previousSteeringInput = 0x80;
    work->roadSections = ((const FBGGRoadCrossSection *)(ReadFile("scene/03/FBGG", "COLI.BIN", SHEN_NAME4('C', 'O', 'L', 'I'))));
    work->initializeRequested = 0;
    work->exitRequested = 0;
    work->gaugeDecayTier = 0;
#if defined(SHENMUE_S1_SHC)
    work->gaugeDecay = 0.05f;
#else
    work->gaugeDecay = FollowerScalar(0.05f, 0x3d4cccccU);
#endif
    work->roadSegmentIndex = 0;
    work->steeringAngle = 0.0f;
    work->steeringVelocity = 0.0f;
    work->previousSteeringTarget = 0.0f;
    work->driftAccumulator = 0;
    work->weaveAccumulator = 0;
    work->roadEdgeContactDebounce = 0;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SND_LoadSND(g_sceneId, sounds);
#else
    SND_LoadSND(sounds);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SOND_ExecuteAICACommand(0x4ea8U, 0, 0);
    SOND_ExecuteAICACommand(0x04a0U, 2, 110);
    FBGG_LoadSoundBanks(work);
    LGHT_SetLightIntensityRadius(400.0f);
    LGHT_SetSelectionCapacity(24);
    g_pTempFBGGChara = character;
    FBGG_EnterFollowerControl();
#else
    sondExecuteAICACommand(0x4ea8U, 0, 0);
    sondExecuteAICACommand(0x04a0U, 2, 110);
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
    work->brakeSoundBank = ExecuteAICACommand_Wrapper(0x105U);
    work->driftSoundBank = ExecuteAICACommand_Wrapper(0x104U);
    work->edgeScrapeSoundBank = ExecuteAICACommand_Wrapper(0x106U);
    work->edgeScrapeLateSoundBank = ExecuteAICACommand_Wrapper(0x107U);
    work->engineSoundBank = ExecuteAICACommand_Wrapper(0x103U);
    LGHT_SetLightIntensityRadius(400.0f);
    g_pTempFBGGChara = character;
    useAnalogInput = 0;
    g_pControlPadController->controlMode = kFollowerControlMode;
    UI_SetConversationPromptSceneEnabled(false);
#endif
}
