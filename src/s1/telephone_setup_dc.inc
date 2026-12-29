void TELM_AttachHandFrame(Character *owner, Character *hand, int32_t attach) {
#if SHENMUE_IS_S1
    CharacterNode *const node = CHAR_GetTransformNode(hand);
    if (attach) {
        CharacterNode *const child = CHAR_GetTransformNode(owner);
        node->child = child;
    } else {
        node->child = nullptr;
    }
#else
    CharacterNodePrefix *const node = CHAR_GetTransformNode(hand);
    node->transformLink = attach ? CHAR_GetTransformNode(owner) : nullptr;
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/telephone_targets_dc.inc"
#endif

void TELM_LoadHandMotionAndSetup(TelephoneWork *work, uint32_t ownerId) {
    Character *owner;
    Mt5Object *dial;
    Mt5Object *dialParent;
    Mt5Object *handset;
    Vector3 ownerPosition;
    Vector3 firstPosition;
    Vector3 secondPosition;
    Vector3 receiverPosition;
    Vector3 start;
    Vector3 end;
    Matrix4x4 matrix;
    float receiverHeight;
    work->active = -1;
    work->handMotionTaskData = HND_RegisterMotion(g_sceneId, ((shen_name)(g_areaId)), "HMOT_TEL.BIN");
    owner = SCEN_FindCharacterByFunctionId(work->scriptContext, ownerId);

    CHAR_GetLocalPosition(owner, &ownerPosition);
#if defined(SHENMUE_S1_SHC)
    work->ownerNode = CACH_GetTargetCharacter();
#else
    work->ownerNode = ((Character *)(g_cameraTargetEntity));
#endif
    CHAR_SetMotionFlags(work->ownerNode, 3, 0);
    work->ownerSequence.hand = HND_GetLeftWork(work->ownerNode);
#if defined(SHENMUE_S1_SHC)
    work->cameraNode = CACH_GetCameraCharacter();
#else
    work->cameraNode = ((Character *)(g_shenmueCamera0));
#endif
    CHAR_SetMotionFlags(work->cameraNode, 3, 0);
    work->cameraSequence.hand = HND_GetRightWork(work->cameraNode);
    if (work->ownerNode)
        TELM_AttachHandFrame(owner, work->ownerNode, 1);
    if (work->cameraNode)
        TELM_AttachHandFrame(owner, work->cameraNode, 1);
    if (work->receiverNode)
        TELM_AttachHandFrame(owner, work->receiverNode, 1);
    work->ownerSequence.sequenceId = 582;
    work->cameraSequence.sequenceId = 582;
    work->ownerSequence.state = 0;
    work->cameraSequence.state = 0;
    work->ownerSequence.previousState = work->ownerSequence.state;
    work->cameraSequence.previousState = work->cameraSequence.state;
    work->cameraSequence.coefficientPool = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(0x1c8, SHEN_NAME_VALUE(TELEPHONE_RIGHT_COEFFICIENTS))));
    work->ownerSequence.coefficientPool = ((SHEN_BYTE *)(HLib_AllocHeapMemBlock(0x1c8, SHEN_NAME_VALUE(TELEPHONE_LEFT_COEFFICIENTS))));
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    HLib_EnableTokenCheck(work->cameraSequence.coefficientPool);
    HLib_EnableTokenCheck(work->ownerSequence.coefficientPool);
#elif SHENMUE_IS_S1
    HLib_RequireAllocationToken(work->cameraSequence.coefficientPool);
    HLib_RequireAllocationToken(work->ownerSequence.coefficientPool);
#endif
    firstPosition.x = 0.0f;
    firstPosition.y = -0.0999999941f;
    firstPosition.z = 0.0268f;
    CHAR_SetLocalPosition(work->ownerNode, &firstPosition);
    CHAR_SetLocalRotation(work->ownerNode, &work->savedOwnerRot);
    secondPosition.x = 0.34899998f;
    secondPosition.y = 0.299999983f;
    secondPosition.z = 0.325f;
    CHAR_SetLocalPosition(work->cameraNode, &secondPosition);
    CHAR_SetLocalRotation(work->cameraNode, &work->savedCameraRot);
    dial = shenGetNodeByChildIdx(work->hmdl, 1);
    work->dialTargetYaw = work->initialDialYaw;
    work->dialTargetDigitDelta = 0;
    work->dialDigitIndex = 5;
    work->dialCurrentYaw = ((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff;
    work->dialTargetYawVelocity = 0;
    work->dialYawVelocity = 0;
    work->selectionIdleTimer = 0;
    work->stateTimer = 0;
    work->state = 0;
    work->previousState = 0;
    work->previousFrameState = work->state;
    work->stateFrame = 1;
    memset(work->dialedDigits, 0, 11);
    work->dialedDigitsDirty = 1;
    SCNT_ForceSubtitleDisplay(work->scenarioTask);
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    SCNT_ShowSystemSubtitle(work->scenarioTask, 1, work->dialedDigits);
#elif SHENMUE_IS_S1
    SCNT_ShowNativeSubtitle(work->scenarioTask, 1, work->dialedDigits, 1);
#endif
    if (work->receiverNode) {
        Vector3i rotation;
        receiverPosition.x = -0.13f;
        receiverPosition.y = 0.055499997f;
        receiverPosition.z = 0.0287f;
        CHAR_SetLocalPosition(work->receiverNode, &receiverPosition);
        rotation.x = 0x8163;
        rotation.y = 0x799a;
        rotation.z = 0x80bd;
        CHAR_SetLocalRotation(work->receiverNode, &rotation);
    }

#if SHENMUE_IS_S1
    dial = shenGetNodeByChildIdx(work->hmdl, 1);
    dialParent = dial->parent;
    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dialParent);
    LoadMatrix(&matrix);
    GetTranslation(&work->callAuthEndPosition);
    Matrix4x4_Pop(1);
    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, dialParent);
    LoadMatrix(&matrix);
    Matrix4x4_preTranslate(-0.1052999944f, 0.6518f, work->phoneVariant == 2 ? -0.265f : 0.265f);
    GetTranslation(&work->callAuthStartPosition);
    Matrix4x4_Pop(1);
    handset = shenGetNodeByChildIdx(work->hmdl, 3);
    receiverHeight = 0.5524f;
    PushUnitMatrix();
    MT5_GetNodeMatrix(&matrix, work->hmdl, handset);
    LoadMatrix(&matrix);
    Matrix4x4_preTranslate(0.0f, receiverHeight, work->phoneVariant ? 0.5f : -0.5f);
    GetTranslation(&start);
    Matrix4x4_Pop(1);
    PushUnitMatrix();
#else
    dialParent = dial->parent;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MT5_GetNodeMatrix(&matrix, work->hmdl, dialParent);
    LoadMatrix(&matrix);
    GetTranslation(&work->callAuthEndPosition);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MT5_GetNodeMatrix(&matrix, work->hmdl, dialParent);
    LoadMatrix(&matrix);
    njTranslate(nullptr, -0.1052999944f, 0.6518f, work->phoneVariant == 2 ? -0.265f : 0.265f);
    GetTranslation(&work->callAuthStartPosition);
    Matrix4x4_Pop(1);
    handset = shenGetNodeByChildIdx(work->hmdl, 3);
    receiverHeight = 0.5524f;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    MT5_GetNodeMatrix(&matrix, work->hmdl, handset);
    LoadMatrix(&matrix);
    njTranslate(nullptr, 0.0f, receiverHeight, work->phoneVariant ? 0.5f : -0.5f);

    GetTranslation(&start);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
#endif

    MT5_GetNodeMatrix(&matrix, work->hmdl, handset);
    LoadMatrix(&matrix);
    GetTranslation(&end);
    Matrix4x4_Pop(1);
    work->dialAuthStartPosition = start;
    work->dialAuthEndPosition = end;
    TELM_StartCameraSequence(work, &start, &end, 1.0f);
    work->receiverAnimTimer = 0.0f;
    work->defaultReceiverPosition.x = 0.022799999f;
    work->defaultReceiverPosition.y = receiverHeight;
    work->defaultReceiverPosition.z = 0.23239999f;
    work->defaultReceiverRotation.x = -0.0130999992f;
    work->defaultReceiverRotation.y = 0.24839999f;
    work->defaultReceiverRotation.z = 0.0085999994f;
    work->cleanup = 0;
    work->coinChargeApplied = 0;
    work->digitDisplaySideToggle = 1;
    work->digitDisplayBlinkCounter = 0;
    work->savedHelpTokenId = ((uint8_t)(UI_GetDefaultHelp(1)));
    work->savedButtonId = ((uint8_t)(UI_GetDefaultHelp(0)));
    work->helpTokenId = work->phoneVariant ? 9 : 8;
    UI_SetDefaultHelp(((int8_t)(work->helpTokenId)), 0);
#if SHENMUE_IS_S1
    work->playerOwnedFrame = ShouldRun();
    work->savedCpctAnimState = ryoGetRequestedMode();
    ryoRequestNewMode(0x10002);
    work->mainRanLastFrame = 0;
#else
    work->playerOwnedFrame = navIsNavigationControlBlocked();
    ryoReleaseControlBlock();
    work->savedCpctAnimState = ((int32_t)(navGetSpecialControlRequest()));
    navRequestSpecialControl(0x10002U);
#endif
}
