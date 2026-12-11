#include "shenmue_dc.h"
#include "s1/task/scen/vm_dc.h"

#if !MATCHING
void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && !SHENMUE_IS_DEMO

void Script_sprintf(ScenarioContext *, void *);
void Script_scenSetMapEvTbl(ScenarioContext *, void *);
void Script_scenCreateTask(ScenarioContext *, void *);
void Script_srchControl(ScenarioContext *, void *);
void Script_scenCheckCharaExist(ScenarioContext *, void *);
void Script_ryoSetChara(ScenarioContext *, void *);
void Script_PrintDebugString(ScenarioContext *, void *);
void Script_SetTaskExecutionSuspended(ScenarioContext *, void *);
void Script_AddCharacterHandler(ScenarioContext *, void *);
void Script_MathUtils(ScenarioContext *, void *);
void Script_SetTaskDataValue(ScenarioContext *, void *);
void Script_CheckTargetWithinAngleRange(ScenarioContext *, void *);
void Script_fixoSetAttachmentOffset(ScenarioContext *, void *);
void Script_vfTransitionToInactive(ScenarioContext *, void *);
void Script_SetGameStateTo(ScenarioContext *, void *);

void Script_NoOp_015(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetCameraFieldOfView(ScenarioContext *, void *);
void Script_seqEnterEvtCam(ScenarioContext *, void *);
void Script_IsInEventCam(ScenarioContext *, void *);
void Script_seqSetPlayRoot(ScenarioContext *, void *);
void Script_GetCurrentFrameCount(ScenarioContext *, void *);
void Script_AllocSpline(ScenarioContext *, void *);
void Script_UpdateGameState_Camera(ScenarioContext *, void *);
void Script_seqGetCamInterpActive(ScenarioContext *, void *);
void Script_EVT_SetPosition(ScenarioContext *, void *);
void Script_EVT_GetPosition(ScenarioContext *, void *);
void Script_CalculateMatrixRotationFromParams(ScenarioContext *, void *);
void Script_fixoClearAttachment(ScenarioContext *, void *);
void Script_mtwkGetSetRotation(ScenarioContext *, void *);
void Script_EVT_SetRotation(ScenarioContext *, void *);
void Script_EVT_SetFacingTowardPoint(ScenarioContext *, void *);
void Script_charaDisplay(ScenarioContext *, void *);
void Script_scenToggleCharaFlag(ScenarioContext *, void *);
void Script_mapEvUtils(ScenarioContext *, void *);
void Script_mapEvGetCurrentEvt(ScenarioContext *, void *);
void Script_scenSetAssignCVWK(ScenarioContext *, void *);
void Script_SetOrGetWOCCValue(ScenarioContext *, void *);
void Script_clmdSetFlags(ScenarioContext *, void *);
void Script_GetCurrentEntryPoint(ScenarioContext *, void *);
void Script_hmdlApplyScale(ScenarioContext *, void *);
void Script_PlayCharaMotion(ScenarioContext *, void *);
void Script_IsCharaMotionFinished(ScenarioContext *, void *);
void Script_RotateNodeUtils(ScenarioContext *, void *);
void Script_GetCharaMotionRemainingFramesScaled(ScenarioContext *, void *);
void Script_SetCharaLookAtPosition(ScenarioContext *, void *);
void Script_ryoControl(ScenarioContext *, void *);
void Script_filmCheckOrSetTransitionUtil(ScenarioContext *, void *);
void Script_set_val_to_1(ScenarioContext *, void *);
void Script_shenRequestGameModuleTransition(ScenarioContext *, void *);
void Script_GetControllerInput(ScenarioContext *, void *);
void Script_GetInputData(ScenarioContext *, void *);
void Script_ccowSetDistanceInteractLimits(ScenarioContext *, void *);
void Script_get_WOCC_0(ScenarioContext *, void *);
void Script_vfUtils(ScenarioContext *, void *);
void Script_vfStartFight(ScenarioContext *, void *);
void Script_handGetNamed(ScenarioContext *, void *);

void Script_NoOp_056(ScenarioContext *context, void *rawParams);

void Script_NoOp_057(ScenarioContext *context, void *rawParams);

void Script_NoOp_058(ScenarioContext *context, void *rawParams);

void Script_cassetteUtils(ScenarioContext *, void *);
void Script_SetOwnedItemMenuFlagIfOwned(ScenarioContext *, void *);
void Script_GetCassetteFlags(ScenarioContext *, void *);
void Script_GetCassetteFlags_0(ScenarioContext *, void *);
void Script_GetOwnedItemCount(ScenarioContext *, void *);
void Script_motmToggleFlags(ScenarioContext *, void *);
void Script_cpctFlagUtil(ScenarioContext *, void *);
void Script_charaToggleMotEnabled(ScenarioContext *, void *);
void Script_MoveObjectToObject(ScenarioContext *, void *);
void Script_shenSetCameraPosAndTarget(ScenarioContext *, void *);
void Script_ptmvControlTrailFollow(ScenarioContext *, void *);
void Script_ccowUtils(ScenarioContext *, void *);
void Script_sakuraUtils(ScenarioContext *, void *);
void Script_InitSakuraEffectTasks_0(ScenarioContext *, void *);
void Script_SetFogColour(ScenarioContext *, void *);
void Script_GetFogColour(ScenarioContext *, void *);
void Script_SetFogEnabled(ScenarioContext *, void *);
void Script_LineWalkUtils(ScenarioContext *, void *);
void Script_SetMapControlTaskFlag(ScenarioContext *, void *);
void Script_SetCharaMotionPlaybackRate(ScenarioContext *, void *);
void Script_FloatUtils(ScenarioContext *, void *);
void Script_shenSeqUtils(ScenarioContext *, void *);
void Script_scenUtils(ScenarioContext *, void *);
void Script_CPCTRelated(ScenarioContext *, void *);
void Script_SetHomeArea(ScenarioContext *, void *);
void Script_SetShouldSleepFlag(ScenarioContext *, void *);
void Script_GetCPCTFlags(ScenarioContext *, void *);
void Script_SetNewDateTimeWrapper(ScenarioContext *, void *);
void Script_CompareDates(ScenarioContext *, void *);
void Script_SetNewDateTime(ScenarioContext *, void *);
void Script_ReturnTimeDate(ScenarioContext *, void *);
void Script_unused01_090(ScenarioContext *, void *);
void Script_IncrementDateTimeByNum(ScenarioContext *, void *);
void Script_SetDateAndTime_Wrapper(ScenarioContext *, void *);
void Script_ccowSetHeightMode(ScenarioContext *, void *);
void Script_handSetFloatsFor(ScenarioContext *, void *);
void Script_shenGetStats(ScenarioContext *, void *);
void Script_SetStats(ScenarioContext *, void *);
void Script_vfSetup(ScenarioContext *, void *);
void Script_shenSetLightingMode(ScenarioContext *, void *);
void Script_lightResetSlotToDefaults(ScenarioContext *, void *);
void Script_lightSetGlobalSceneLighting(ScenarioContext *, void *);
void Script_lightSetSlotEnabled(ScenarioContext *, void *);
void Script_LightUtils(ScenarioContext *, void *);
void Script_lightResetAndEnableDefaultSlot(ScenarioContext *, void *);
void Script_lightDirLightEnable(ScenarioContext *, void *);
void Script_lightEnablePointLightAt(ScenarioContext *, void *);
void Script_lightSpotLightEnable(ScenarioContext *, void *);
void Script_SetCycleManagerData(ScenarioContext *, void *);
void Script_executeAicaCommand(ScenarioContext *, void *);
void Script_ShowUIMessageFromID(ScenarioContext *, void *);
void Script_SetCameraSettings(ScenarioContext *, void *);
void Script_SetFogFlags(ScenarioContext *, void *);
void Script_SetMotnFlags(ScenarioContext *, void *);
void Script_LODUtils(ScenarioContext *, void *);
void Script_charaSetClipAngle(ScenarioContext *, void *);
void Script_SetCurrentScrollEnabled(ScenarioContext *, void *);
void Script_facemotUtils(ScenarioContext *, void *);
void Script_FaceEx(ScenarioContext *, void *);
void Script_motmGetCharaFlags(ScenarioContext *, void *);
void Script_flmwAttachLoadActor(ScenarioContext *, void *);
void Script_flmwFinalizeLoadDetach(ScenarioContext *, void *);
void Script_forkSetForkHeightTarget(ScenarioContext *, void *);
void Script_forkUpdateForkHeightLerp(ScenarioContext *, void *);
void Script_forkAttachLoadActor(ScenarioContext *, void *);
void Script_forkAdjustCharacterMovementBasedOnDistance(ScenarioContext *, void *);
void Script_forkSetForkHeightStepRate(ScenarioContext *, void *);
void Script_forkSetSoundBankDetails(ScenarioContext *, void *);
void Script_CharHandlers(ScenarioContext *, void *);
void Script_SetClipperFlag(ScenarioContext *, void *);
void Script_faceSetGeneratedLipCues(ScenarioContext *, void *);
void Script_motiLoad(ScenarioContext *, void *);

void Script_NoOp_133(ScenarioContext *context, void *rawParams);

void Script_NoOp_134(ScenarioContext *context, void *rawParams);

void Script_ptmvSetFollowTuning(ScenarioContext *, void *);
void Script_GetFightingStats(ScenarioContext *, void *);
void Script_GetFightingState(ScenarioContext *, void *);
void Script_InterpolateAndScaleAngles(ScenarioContext *, void *);

void Script_NoOp_139(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetImageModuleTaskDataFlag(ScenarioContext *, void *);
void Script_ComputeBoneMidpoint(ScenarioContext *, void *);
void Script_cuffUtils(ScenarioContext *, void *);
void Script_CreateNPCImageModule(ScenarioContext *, void *);
void Script_CEWPRelated(ScenarioContext *, void *);
void Script_scenToggleActiveFor(ScenarioContext *, void *);
void Script_CopyAndModifyChid(ScenarioContext *, void *);
void Script_NoOp_147(ScenarioContext *, void *);
void Script_FACE_LCG(ScenarioContext *, void *);

void Script_NoOp_149(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_ProcessSubtitleText(ScenarioContext *, void *);
void Script_GetTaskData_0(ScenarioContext *, void *);
void Script_mapmSetRenderFlag(ScenarioContext *, void *);
void Script_FaceLookAtTargetUtils(ScenarioContext *, void *);
void Script_ScenDataUtil(ScenarioContext *, void *);
void Script_ReallocateUNFO(ScenarioContext *, void *);
void Script_motmSetBlendFrames(ScenarioContext *, void *);
void Script_SetMotnFlag(ScenarioContext *, void *);

void Script_NoOp_158(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetAnimatedSequenceCollisionCheckDisabled(ScenarioContext *, void *);
void Script_SetSearchFov(ScenarioContext *, void *);
void Script_convCtrlCamApply(ScenarioContext *, void *);
void Script_RequestFightAnimation(ScenarioContext *, void *);
void Script_SetRyoMotionDetails(ScenarioContext *, void *);
void Script_NoOp_163(ScenarioContext *context, void *rawParams);
void Script_NoOp_164(ScenarioContext *context, void *rawParams);
void Script_unused01_165(ScenarioContext *, void *);

void Script_NoOp_166(ScenarioContext *context, void *rawParams);

void Script_Return0(ScenarioContext *, void *);
void Script_scenToggleVisibleFor(ScenarioContext *, void *);
void Script_shenCashUtils(ScenarioContext *, void *);
void Script_SetICval(ScenarioContext *, void *);

void Script_NoOp_171(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_convSetCamInactiveFlag(ScenarioContext *, void *);

void Script_SetDynamicMapTransform(ScenarioContext *, void *);
void Script_GULLProgram_Utils(ScenarioContext *, void *);

void Script_NoOp_176(ScenarioContext *context, void *rawParams);

void Script_CheckIsInsideCullVolume(ScenarioContext *, void *);
void Script_convGetIsActive(ScenarioContext *, void *);
void Script_UpdateCCOWCandidateObjects(ScenarioContext *, void *);
void Script_SpriteUtils(ScenarioContext *, void *);
void Script_GetConversationDetails(ScenarioContext *, void *);
void Script_vfToggleBattleState(ScenarioContext *, void *);
void Script_GetRemainingFrames(ScenarioContext *, void *);
void Script_vfConfigureFormationGroup(ScenarioContext *, void *);
void Script_CheckTaskStatus(ScenarioContext *, void *);
void Script_maprLoadRes(ScenarioContext *, void *);
void Script_FGTM_Utils(ScenarioContext *, void *);
void Script_SetStaticSceneObjectTransformSource(ScenarioContext *, void *);
void Script_InsertObjectIntoXFormStack(ScenarioContext *, void *);
void Script_SetStaticSceneObjectTransform(ScenarioContext *, void *);
void Script_CewpFind(ScenarioContext *, void *);
void Script_LoadCharacterDefinition(ScenarioContext *, void *);
void Script_shenGetTaskBase(ScenarioContext *, void *);
void Script_vfStageAssignRingBoundary(ScenarioContext *, void *);
void Script_ReadModelFormat7(ScenarioContext *, void *);
void Script_lightSetGlobalLightAndKey(ScenarioContext *, void *);
void Script_SetCameraCollisionEnabled(ScenarioContext *, void *);
void Script_SetPackTaskFlags(ScenarioContext *, void *);
void Script_GetDataFromFightProgram(ScenarioContext *, void *);
void Script_charaPosRotUtils(ScenarioContext *, void *);
void Script_LoadVoiceFile(ScenarioContext *, void *);
void Script_HandleLookPoint(ScenarioContext *, void *);
void Script_SetCCOW_Flags(ScenarioContext *, void *);

void Script_NoOp_205(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_GetMotionFlag200(ScenarioContext *, void *);
void Script_cpctGetCurrControlMode(ScenarioContext *, void *);
void Script_GetCurrentControlPointCode(ScenarioContext *, void *);
void Script_ParseDigitsForInt(ScenarioContext *, void *);
void Script_navSetCurrentPos(ScenarioContext *, void *);
void Script_cpctStateUtils(ScenarioContext *, void *);
void Script_HasMotionRootAngleFlags2003(ScenarioContext *, void *);
void Script_RunAuthorAndSetState(ScenarioContext *, void *);
void Script_NoOp_214(ScenarioContext *, void *);
void Script_NoOp_215(ScenarioContext *, void *);
void Script_SetCamShake(ScenarioContext *, void *);
void Script_CPCT_related_0(ScenarioContext *, void *);
void Script_GetAuthorState_And_SetCamPos(ScenarioContext *, void *);

void Script_NoOp_219(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_220(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_LoadHandMot(ScenarioContext *, void *);
void Script_FreeTaskData(ScenarioContext *, void *);
void Script_ResetHandMotion(ScenarioContext *, void *);

void Script_NoOp_224(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_225(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_226(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_227(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_NoOp_228(ScenarioContext *, void *);
void Script_unused01_229(ScenarioContext *, void *);
void Script_fixoAttachEx(ScenarioContext *, void *);
void Script_SetNewHandMotion(ScenarioContext *, void *);
void Script_GetHandControlBit3(ScenarioContext *, void *);
void Script_ConfigHandMotionIK(ScenarioContext *, void *);
void Script_handSetFor(ScenarioContext *, void *);
void Script_SetHandRootRotation(ScenarioContext *, void *);
void Script_tmnmUtils(ScenarioContext *, void *);

void Script_NoOp_237(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_ccowUnknown(ScenarioContext *, void *);
void Script_charaHasMotionwork(ScenarioContext *, void *);
void Script_TELMUtils(ScenarioContext *, void *);
void Script_GetHighestIntersectionAtLocalPoint(ScenarioContext *, void *);
void Script_LoadSND_Wrapper(ScenarioContext *, void *);
void Script_lightCreatePoint(ScenarioContext *, void *);
void Script_MotStepUtil(ScenarioContext *, void *);
void Script_walk3D(ScenarioContext *, void *);
void Script_charaVisUtils(ScenarioContext *, void *);
void Script_ReinitFightState(ScenarioContext *, void *);
void Script_fighting_style(ScenarioContext *, void *);
void Script_tmnmCheckState(ScenarioContext *, void *);
void Script_tmnmReset(ScenarioContext *, void *);
void Script_faceUpdateFor(ScenarioContext *, void *);
void Script_unused01_254(ScenarioContext *, void *);
void Script_motnUtils(ScenarioContext *, void *);
void Script_EffectUtils(ScenarioContext *, void *);
void Script_SetDynamicMapStaticSceneMode(ScenarioContext *, void *);
void Script_SetDynamicMapDebugDrawFlag(ScenarioContext *, void *);

void Script_NoOp_259(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_unused01_260(ScenarioContext *, void *);
void Script_refbSetActive(ScenarioContext *, void *);
void Script_BeginClipTween(ScenarioContext *, void *);

void Script_NoOp_263(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_264(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_ConfigureClipFlags(ScenarioContext *, void *);

void Script_NoOp_266(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetVector4ByOffset(ScenarioContext *, void *);
void Script_EffectUtils_0(ScenarioContext *, void *);
void Script_ScreenToWorldAssign(ScenarioContext *, void *);
void Script_EVT_ApplyRot(ScenarioContext *, void *);
void Script_SetupLightFromTable(ScenarioContext *, void *);
void Script_SetFightProgramStateBytes(ScenarioContext *, void *);
void Script_NoOp_273(ScenarioContext *, void *);
void Script_lightUtils(ScenarioContext *, void *);
void Script_FACE(ScenarioContext *, void *);
void Script_SetEFPT(ScenarioContext *, void *);
void Script_SetShadowRange(ScenarioContext *, void *);
void Script_srchUtils(ScenarioContext *, void *);
void Script_vfStageObjectUtils(ScenarioContext *, void *);
void Script_SetShadowFlags(ScenarioContext *, void *);
void Script_GetLightPosition(ScenarioContext *, void *);
void Script_StartOrFreeSEQ(ScenarioContext *, void *);
void Script_SetEffectParams(ScenarioContext *, void *);
void Script_mapmSetCamFlags(ScenarioContext *, void *);
void Script_SetCharaFlags(ScenarioContext *, void *);

void Script_NoOp_290(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_291(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_camSetRotationStepSize(ScenarioContext *, void *);
void Script_SetMaxCharaSearchExtent(ScenarioContext *, void *);
void Script_srchSetDistanceTarget(ScenarioContext *, void *);
void Script_ProcessFogFromTable(ScenarioContext *, void *);
void Script_GetHandPosition(ScenarioContext *, void *);
void Script_charaSetupXForm(ScenarioContext *, void *);
void Script_vfSetupAreaMasks(ScenarioContext *, void *);

void Script_NoOp_300(ScenarioContext *context, void *rawParams);

void Script_PTTMRelated(ScenarioContext *, void *);
void Script_SetHandMotionTargetChara(ScenarioContext *, void *);
void Script_osageSetTarget(ScenarioContext *, void *);
void Script_faceGetFilename(ScenarioContext *, void *);
void Script_GetChidPositionAndRotation(ScenarioContext *, void *);
void Script_InitializeOsag(ScenarioContext *, void *);
void Script_ClearAccumulatorIfArgumentZero(ScenarioContext *, void *);
void Script_SetScrollU(ScenarioContext *, void *);
void Script_UpdatePathConstraints(ScenarioContext *, void *);

void Script_NoOp_310(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_ctrlProcessReqScene(ScenarioContext *, void *);
void Script_SetSequenceAudioVolume(ScenarioContext *, void *);
void Script_InvestigationUtils(ScenarioContext *, void *);
void Script_charaSetRenderOpacity(ScenarioContext *, void *);
void Script_vehiUtils(ScenarioContext *, void *);
void Script_EV_PAK_AFS_Utils(ScenarioContext *, void *);
void Script_patrolUtils(ScenarioContext *, void *);
void Script_AuthorUtils(ScenarioContext *, void *);
void Script_osagUtil(ScenarioContext *, void *);
void Script_GetCameraInputDetails(ScenarioContext *, void *);

void Script_NoOp_321(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetupClothData(ScenarioContext *, void *);
void Script_uiUtils(ScenarioContext *, void *);
void Script_TranslateRotateScale_Wrapper(ScenarioContext *, void *);
void Script_ASEQGlobalFloat(ScenarioContext *, void *);
void Script_InitMOTMGlobalState(ScenarioContext *, void *);
void Script_UpdateCharaSelectionScene(ScenarioContext *, void *);

void Script_NoOp_328(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_timeSetUpdateEnabled(ScenarioContext *, void *);
void Script_shenSetCurrentDate(ScenarioContext *, void *);
void Script_cdttUtil(ScenarioContext *, void *);
void Script_wmptUtils(ScenarioContext *, void *);
void Script_SetMotnFlag_0(ScenarioContext *, void *);
void Script_GetDateTimeUpdateHistory(ScenarioContext *, void *);
void Script_SetMaxInterpSpeed(ScenarioContext *, void *);
void Script_LCDM_Utils(ScenarioContext *, void *);
void Script_ReadMOTNPositionAtFrame(ScenarioContext *, void *);
void Script_EDTKUtils(ScenarioContext *, void *);
void Script_SetCameraFlags(ScenarioContext *, void *);

void Script_NoOp_340(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_341(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_SetMITKFlags(ScenarioContext *, void *);
void Script_CtrlTimeLimit(ScenarioContext *, void *);
void Script_scenCharaGetMotAnimId(ScenarioContext *, void *);
void Script_Execute3DSoundCommand_Wrapper(ScenarioContext *, void *);
void Script_NoOp_346(ScenarioContext *, void *);
void Script_SetCharaRefBoardPos(ScenarioContext *, void *);
void Script_ProcessSubtitle(ScenarioContext *, void *);
void Script_GetEngineInfo(ScenarioContext *, void *);
void Script_effeInitTexture2D(ScenarioContext *, void *);
void Script_SetCPAMFlags(ScenarioContext *, void *);
void Script_motmUtilsEx(ScenarioContext *, void *);
void Script_flmwTriggerInteraction(ScenarioContext *, void *);
void Script_flmwHandleInteractionState(ScenarioContext *, void *);
void Script_MT5Loader_TRWV_TRWAVE(ScenarioContext *, void *);
void Script_SetOsageFlags(ScenarioContext *, void *);
void Script_scenCharaSubmitMoveTargetRequest(ScenarioContext *, void *);
void Script_CycleManagerUtils(ScenarioContext *, void *);
void Script_SetMaxNPCsNear(ScenarioContext *, void *);
void Script_flmwSetFollowerLoadIdList(ScenarioContext *, void *);
void Script_flmwFreeFollowerLoadIds(ScenarioContext *, void *);
void Script_SetLampState(ScenarioContext *, void *);
void Script_charaSetRefboardFlagTo(ScenarioContext *, void *);
void Script_SetLookPointDetails(ScenarioContext *, void *);
void Script_LoadSND(ScenarioContext *, void *);
void Script_IsMoveTargetRequestActive(ScenarioContext *, void *);
void Script_GameUtils(ScenarioContext *, void *);
void Script_PREP_Related(ScenarioContext *, void *);
void Script_SetNewCameraState(ScenarioContext *, void *);
void Script_shenGetNode(ScenarioContext *, void *);
void Script_CamCtrl(ScenarioContext *, void *);
void Script_GetSetWeatherSettings(ScenarioContext *, void *);
void Script_WeatherTaskUtil(ScenarioContext *, void *);
void Script_WeatherUtils_0(ScenarioContext *, void *);
void Script_Weather_WindUtils(ScenarioContext *, void *);
void Script_WeatherUtils_ForFIXC(ScenarioContext *, void *);
void Script_WeatherUtils(ScenarioContext *, void *);
void Script_sicnUtils(ScenarioContext *, void *);
void Script_GetCycleManagerDeltaTime(ScenarioContext *, void *);
void Script_GetFrameTime(ScenarioContext *, void *);
void Script_SetCharaMoveTarget(ScenarioContext *, void *);
void Script_GetCharaMoveStatus(ScenarioContext *, void *);
void Script_GetHighScoreValue(ScenarioContext *, void *);
void Script_SetHighScoreValue(ScenarioContext *, void *);
void Script_KaidanUtils(ScenarioContext *, void *);

void Script_NoOp_386(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}
void Script_flmwSetInputMask(ScenarioContext *, void *);
void Script_StepUtils(ScenarioContext *, void *);
void Script_SetMapFlags(ScenarioContext *, void *);
void Script_IncrementQTEMinigameRand16(ScenarioContext *, void *);
void Script_shenRequestGameModule(ScenarioContext *, void *);
void Script_SetQteOverlayTimeoutTuning(ScenarioContext *, void *);
void Script_SetAnimatedCameraFov(ScenarioContext *, void *);
void Script_Ambient1SoundUtils(ScenarioContext *, void *);
void Script_ambSoundUtils(ScenarioContext *, void *);
void Script_ForkliftUtils(ScenarioContext *, void *);
void Script_SetCamFactor(ScenarioContext *, void *);
void Script_SetActionSelectorHUDElementVisibility(ScenarioContext *, void *);
void Script_GetTempAngleInDegrees(ScenarioContext *, void *);
void Script_GetBlurModel(ScenarioContext *, void *);
void Script_dynamicStuff(ScenarioContext *, void *);
void Script_ExitCharaSelector(ScenarioContext *, void *);
void Script_cdttLoadScrUtils(ScenarioContext *, void *);
void Script_memoToggle(ScenarioContext *, void *);
void Script_shenClearFreeState(ScenarioContext *, void *);
void Script_HandleLookPointAnimationUpdate(ScenarioContext *, void *);
void Script_skyCtrlLuminance(ScenarioContext *, void *);
void Script_ClearInputFlags(ScenarioContext *, void *);
void Script_ConversationUtils(ScenarioContext *, void *);
void Script_GetSetMotionScale(ScenarioContext *, void *);
void Script_GetScriptedCameraState(ScenarioContext *, void *);
void Script_GetSceneID(ScenarioContext *, void *);
void Script_gachaponUtils(ScenarioContext *, void *);
void Script_TimedTransitionUtils(ScenarioContext *, void *);
void Script_motiSetAngFlags(ScenarioContext *, void *);
void Script_SetRefBoardValues(ScenarioContext *, void *);
void Script_ConstructColourPair(ScenarioContext *, void *);
void Script_EnqueueSCNT(ScenarioContext *, void *);
void Script_SetClampedParameterValue(ScenarioContext *, void *);
void Script_SetCharacterDrawSelector(ScenarioContext *, void *);
void Script_saveDisplayUtils(ScenarioContext *, void *);
void Script_wazaUtils(ScenarioContext *, void *);
void Script_charaSubmitMoveRequestEx(ScenarioContext *, void *);
void Script_SubmitCharaMoveTarget(ScenarioContext *, void *);
void Script_UpdateForSaveData(ScenarioContext *, void *);
void Script_SetupTransformMatrixForMotionTask(ScenarioContext *, void *);
void Script_ProcessDialogueData(ScenarioContext *, void *);
void Script_SetBaseMotionScale(ScenarioContext *, void *);
void Script_SetGlobalSceneSlotValue34(ScenarioContext *, void *);
void Script_IsPlayerAllowed(ScenarioContext *, void *);
void Script_PlayerStatsUtils(ScenarioContext *, void *);
void Script_GetCycleManagerState(ScenarioContext *, void *);
void Script_atckUtils(ScenarioContext *, void *);
void Script_EventCamReader(ScenarioContext *, void *);
void Script_GetHighestCollisionBelow(ScenarioContext *, void *);
void Script_GetCharaPos(ScenarioContext *, void *);
void Script_SetCharaMoveTargetEx(ScenarioContext *, void *);
void Script_SetCharaXMPTMode(ScenarioContext *, void *);
void Script_aicaGetOrSetState(ScenarioContext *, void *);
void Script_ExecuteAicaCommand(ScenarioContext *, void *);
void Script_RotateAllAxisWrapper(ScenarioContext *, void *);
void Script_SetHandEulerRotationMasked(ScenarioContext *, void *);
void Script_KaidanSetY(ScenarioContext *, void *);
void SCNT_Enqueue(ScenarioContext *, void *);
void Script_freeTalkGetAndResetState(ScenarioContext *, void *);
void Script_GetFreeTalkStatus(ScenarioContext *, void *);
void Script_freeTalkGetCurrentChara(ScenarioContext *, void *);
void Script_motDetailFlagUtil(ScenarioContext *, void *);
void Script_UpdateTaskCollisionCache(ScenarioContext *, void *);
void Script_SetEmulatorFlags(ScenarioContext *, void *);
void Script_HATO_Funcs(ScenarioContext *, void *);
void Script_GetBatteryLifePair(ScenarioContext *, void *);
void Script_Set_LoD_NPCDisplayRadius(ScenarioContext *, void *);
void Script_TMEXUtilities(ScenarioContext *, void *);
void Script_ryoSleepUtils(ScenarioContext *, void *);
void Script_GetOrResetScenarioStepUniqueItemCount(ScenarioContext *, void *);
void Script_GetCurrentDrawMode(ScenarioContext *, void *);
void Script_StartNozomiBikeSeq(ScenarioContext *, void *);
void Script_InitINSHForScene(ScenarioContext *, void *);
void Script_SetLightingSelectionCapacity(ScenarioContext *, void *);
void Script_GetGlobalFlag(ScenarioContext *, void *);

void Script_NoOp_462(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_463(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_464(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_465(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

void Script_NoOp_466(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
}

SHEN_ARRAY(ShenmueScenarioFunction, kShenmueScenarioFunctionCount, ShenmueScriptFuncs) = {SHEN_ARRAY_BEGIN Script_sprintf, Script_scenSetMapEvTbl,
    Script_scenCreateTask, Script_srchControl, Script_scenCheckCharaExist, Script_ryoSetChara, Script_PrintDebugString, Script_SetTaskExecutionSuspended,
    Script_AddCharacterHandler, Script_MathUtils, Script_SetTaskDataValue, Script_CheckTargetWithinAngleRange, Script_fixoSetAttachmentOffset,
    Script_vfTransitionToInactive, Script_SetGameStateTo, Script_NoOp_015, Script_SetCameraFieldOfView, Script_seqEnterEvtCam, Script_IsInEventCam,
    Script_seqSetPlayRoot, Script_GetCurrentFrameCount, Script_AllocSpline, Script_UpdateGameState_Camera, Script_seqGetCamInterpActive, Script_EVT_SetPosition,
    Script_EVT_GetPosition, Script_CalculateMatrixRotationFromParams, Script_fixoClearAttachment, Script_mtwkGetSetRotation, Script_EVT_SetRotation,
    Script_EVT_SetFacingTowardPoint, Script_charaDisplay, Script_scenToggleCharaFlag, Script_mapEvUtils, Script_mapEvGetCurrentEvt, Script_scenSetAssignCVWK,
    Script_SetOrGetWOCCValue, Script_clmdSetFlags, Script_GetCurrentEntryPoint, Script_hmdlApplyScale, Script_PlayCharaMotion, Script_IsCharaMotionFinished,
    Script_RotateNodeUtils, Script_GetCharaMotionRemainingFramesScaled, Script_SetCharaLookAtPosition, Script_ryoControl, Script_filmCheckOrSetTransitionUtil,
    Script_set_val_to_1, Script_shenRequestGameModuleTransition, Script_GetControllerInput, Script_GetInputData, Script_ccowSetDistanceInteractLimits,
    Script_get_WOCC_0, Script_vfUtils, Script_vfStartFight, Script_handGetNamed, Script_NoOp_056, Script_NoOp_057, Script_NoOp_058, Script_cassetteUtils,
    Script_SetOwnedItemMenuFlagIfOwned, Script_GetCassetteFlags, Script_GetCassetteFlags_0, Script_GetOwnedItemCount, Script_motmToggleFlags,
    Script_cpctFlagUtil, Script_charaToggleMotEnabled, Script_MoveObjectToObject, Script_shenSetCameraPosAndTarget, Script_ptmvControlTrailFollow,
    Script_ccowUtils, Script_sakuraUtils, Script_InitSakuraEffectTasks_0, Script_SetFogColour, Script_GetFogColour, Script_SetFogEnabled, Script_LineWalkUtils,
    Script_SetMapControlTaskFlag, Script_SetCharaMotionPlaybackRate, Script_FloatUtils, Script_shenSeqUtils, Script_scenUtils, Script_CPCTRelated,
    Script_SetHomeArea, Script_SetShouldSleepFlag, Script_GetCPCTFlags, Script_SetNewDateTimeWrapper, Script_CompareDates, Script_SetNewDateTime,
    Script_ReturnTimeDate, Script_unused01_090, Script_IncrementDateTimeByNum, Script_SetDateAndTime_Wrapper, Script_ccowSetHeightMode, Script_handSetFloatsFor,
    Script_shenGetStats, Script_SetStats, Script_vfSetup, Script_shenSetLightingMode, Script_lightResetSlotToDefaults, Script_lightSetGlobalSceneLighting,
    Script_lightSetSlotEnabled, Script_LightUtils, Script_lightResetAndEnableDefaultSlot, Script_lightDirLightEnable, Script_lightEnablePointLightAt,
    Script_lightSpotLightEnable, Script_SetCycleManagerData, Script_executeAicaCommand, Script_ShowUIMessageFromID, Script_SetCameraSettings,
    Script_SetFogFlags, Script_SetMotnFlags, Script_LODUtils, Script_charaSetClipAngle, Script_SetCurrentScrollEnabled, Script_facemotUtils, Script_FaceEx,
    nullptr, nullptr, Script_motmGetCharaFlags, Script_flmwAttachLoadActor, Script_flmwFinalizeLoadDetach, Script_forkSetForkHeightTarget,
    Script_forkUpdateForkHeightLerp, Script_forkAttachLoadActor, Script_forkAdjustCharacterMovementBasedOnDistance, Script_forkSetForkHeightStepRate,
    Script_forkSetSoundBankDetails, Script_CharHandlers, Script_SetClipperFlag, Script_faceSetGeneratedLipCues, Script_motiLoad, Script_NoOp_133,
    Script_NoOp_134, Script_ptmvSetFollowTuning, Script_GetFightingStats, Script_GetFightingState, Script_InterpolateAndScaleAngles, Script_NoOp_139,
    Script_SetImageModuleTaskDataFlag, Script_ComputeBoneMidpoint, Script_cuffUtils, Script_CreateNPCImageModule, Script_CEWPRelated,
    Script_scenToggleActiveFor, Script_CopyAndModifyChid, Script_NoOp_147, Script_FACE_LCG, Script_NoOp_149, Script_ProcessSubtitleText, Script_GetTaskData_0,
    Script_mapmSetRenderFlag, Script_FaceLookAtTargetUtils, Script_ScenDataUtil, Script_ReallocateUNFO, Script_motmSetBlendFrames, Script_SetMotnFlag,
    Script_NoOp_158, Script_SetSearchFov, Script_convCtrlCamApply, Script_RequestFightAnimation, Script_SetRyoMotionDetails, Script_NoOp_163, Script_NoOp_164,
    Script_unused01_165, Script_NoOp_166, Script_Return0, Script_scenToggleVisibleFor, Script_shenCashUtils, Script_SetICval, Script_NoOp_171,
    Script_convSetCamInactiveFlag, Script_SetAnimatedSequenceCollisionCheckDisabled, Script_SetDynamicMapTransform, Script_GULLProgram_Utils, Script_NoOp_176,
    Script_CheckIsInsideCullVolume, Script_convGetIsActive, Script_UpdateCCOWCandidateObjects, Script_SpriteUtils, Script_GetConversationDetails,
    Script_vfToggleBattleState, Script_GetRemainingFrames, Script_vfConfigureFormationGroup, Script_CheckTaskStatus, Script_maprLoadRes, Script_FGTM_Utils,
    Script_SetStaticSceneObjectTransformSource, Script_InsertObjectIntoXFormStack, Script_SetStaticSceneObjectTransform, Script_CewpFind,
    Script_LoadCharacterDefinition, Script_shenGetTaskBase, Script_NoOp_176, Script_vfStageAssignRingBoundary, Script_ReadModelFormat7,
    Script_lightSetGlobalLightAndKey, Script_SetCameraCollisionEnabled, Script_SetPackTaskFlags, Script_GetDataFromFightProgram, Script_charaPosRotUtils,
    Script_LoadVoiceFile, Script_HandleLookPoint, Script_SetCCOW_Flags, Script_NoOp_205, Script_GetMotionFlag200, Script_cpctGetCurrControlMode,
    Script_GetCurrentControlPointCode, Script_ParseDigitsForInt, Script_navSetCurrentPos, Script_cpctStateUtils, Script_HasMotionRootAngleFlags2003,
    Script_RunAuthorAndSetState, Script_NoOp_214, Script_NoOp_215, Script_SetCamShake, Script_CPCT_related_0, Script_GetAuthorState_And_SetCamPos,
    Script_NoOp_219, Script_NoOp_220, Script_LoadHandMot, Script_FreeTaskData, Script_ResetHandMotion, Script_NoOp_224, Script_NoOp_225, Script_NoOp_226,
    Script_NoOp_227, Script_NoOp_228, Script_unused01_229, Script_fixoAttachEx, Script_SetNewHandMotion, Script_GetHandControlBit3, Script_ConfigHandMotionIK,
    Script_handSetFor, Script_SetHandRootRotation, Script_tmnmUtils, Script_NoOp_237, Script_NoOp_237, Script_ccowUnknown, Script_charaHasMotionwork,
    Script_TELMUtils, Script_GetHighestIntersectionAtLocalPoint, Script_LoadSND_Wrapper, Script_lightCreatePoint, Script_MotStepUtil, Script_walk3D,
    Script_charaVisUtils, Script_ReinitFightState, Script_fighting_style, Script_tmnmCheckState, Script_tmnmReset, Script_NoOp_176, Script_faceUpdateFor,
    Script_unused01_254, Script_motnUtils, Script_EffectUtils, Script_SetDynamicMapStaticSceneMode, Script_SetDynamicMapDebugDrawFlag, Script_NoOp_259,
    Script_unused01_260, Script_refbSetActive, Script_BeginClipTween, Script_NoOp_263, Script_NoOp_264, Script_ConfigureClipFlags, Script_NoOp_266,
    Script_SetVector4ByOffset, Script_EffectUtils_0, Script_ScreenToWorldAssign, Script_EVT_ApplyRot, Script_SetupLightFromTable,
    Script_SetFightProgramStateBytes, Script_NoOp_273, Script_lightUtils, Script_FACE, Script_SetEFPT, Script_SetShadowRange, Script_srchUtils,
    Script_vfStageObjectUtils, Script_SetShadowFlags, Script_GetLightPosition, Script_StartOrFreeSEQ, Script_NoOp_237, Script_NoOp_237, Script_NoOp_237,
    Script_NoOp_237, Script_SetEffectParams, Script_mapmSetCamFlags, Script_SetCharaFlags, Script_NoOp_290, Script_NoOp_291, Script_camSetRotationStepSize,
    nullptr, Script_SetMaxCharaSearchExtent, Script_srchSetDistanceTarget, Script_ProcessFogFromTable, Script_GetHandPosition, Script_charaSetupXForm,
    Script_vfSetupAreaMasks, Script_NoOp_300, Script_PTTMRelated, Script_SetHandMotionTargetChara, Script_osageSetTarget, Script_faceGetFilename,
    Script_GetChidPositionAndRotation, Script_InitializeOsag, Script_ClearAccumulatorIfArgumentZero, Script_SetScrollU, Script_UpdatePathConstraints,
    Script_NoOp_310, Script_ctrlProcessReqScene, Script_SetSequenceAudioVolume, Script_InvestigationUtils, Script_charaSetRenderOpacity, Script_vehiUtils,
    Script_EV_PAK_AFS_Utils, Script_patrolUtils, Script_AuthorUtils, Script_osagUtil, Script_GetCameraInputDetails, Script_NoOp_321, Script_SetupClothData,
    Script_uiUtils, Script_TranslateRotateScale_Wrapper, Script_ASEQGlobalFloat, Script_InitMOTMGlobalState, Script_UpdateCharaSelectionScene, Script_NoOp_328,
    Script_timeSetUpdateEnabled, Script_shenSetCurrentDate, Script_cdttUtil, Script_wmptUtils, Script_SetMotnFlag_0, Script_GetDateTimeUpdateHistory,
    Script_SetMaxInterpSpeed, Script_LCDM_Utils, Script_ReadMOTNPositionAtFrame, Script_EDTKUtils, Script_SetCameraFlags, Script_NoOp_340, Script_NoOp_341,
    Script_SetMITKFlags, Script_CtrlTimeLimit, Script_scenCharaGetMotAnimId, Script_Execute3DSoundCommand_Wrapper, Script_NoOp_346, Script_SetCharaRefBoardPos,
    Script_ProcessSubtitle, Script_GetEngineInfo, Script_effeInitTexture2D, Script_SetCPAMFlags, Script_motmUtilsEx, Script_flmwTriggerInteraction,
    Script_flmwHandleInteractionState, Script_MT5Loader_TRWV_TRWAVE, Script_SetOsageFlags, Script_scenCharaSubmitMoveTargetRequest, Script_CycleManagerUtils,
    Script_SetMaxNPCsNear, Script_flmwSetFollowerLoadIdList, Script_flmwFreeFollowerLoadIds, Script_SetLampState, Script_charaSetRefboardFlagTo,
    Script_SetLookPointDetails, Script_LoadSND, Script_IsMoveTargetRequestActive, Script_GameUtils, Script_PREP_Related, Script_SetNewCameraState,
    Script_shenGetNode, Script_CamCtrl, Script_GetSetWeatherSettings, Script_WeatherTaskUtil, Script_WeatherUtils_0, Script_Weather_WindUtils,
    Script_WeatherUtils_ForFIXC, Script_WeatherUtils, Script_sicnUtils, Script_GetCycleManagerDeltaTime, Script_GetFrameTime, Script_SetCharaMoveTarget,
    Script_GetCharaMoveStatus, Script_GetHighScoreValue, Script_SetHighScoreValue, Script_KaidanUtils, Script_NoOp_386, Script_flmwSetInputMask,
    Script_StepUtils, Script_SetMapFlags, Script_IncrementQTEMinigameRand16, Script_shenRequestGameModule, Script_SetQteOverlayTimeoutTuning,
    Script_SetAnimatedCameraFov, Script_Ambient1SoundUtils, Script_ambSoundUtils, Script_ForkliftUtils, Script_SetCamFactor,
    Script_SetActionSelectorHUDElementVisibility, Script_GetTempAngleInDegrees, Script_GetBlurModel, Script_dynamicStuff, Script_ExitCharaSelector,
    Script_cdttLoadScrUtils, Script_memoToggle, Script_shenClearFreeState, Script_HandleLookPointAnimationUpdate, Script_skyCtrlLuminance,
    Script_ClearInputFlags, Script_ConversationUtils, Script_GetSetMotionScale, Script_GetScriptedCameraState, Script_GetSceneID, Script_gachaponUtils,
    Script_TimedTransitionUtils, Script_motiSetAngFlags, Script_SetRefBoardValues, Script_ConstructColourPair, Script_EnqueueSCNT,
    Script_SetClampedParameterValue, Script_SetCharacterDrawSelector, Script_saveDisplayUtils, Script_wazaUtils, Script_charaSubmitMoveRequestEx,
    Script_SubmitCharaMoveTarget, Script_UpdateForSaveData, Script_SetupTransformMatrixForMotionTask, Script_ProcessDialogueData, Script_SetBaseMotionScale,
    Script_SetGlobalSceneSlotValue34, Script_IsPlayerAllowed, Script_PlayerStatsUtils, Script_GetCycleManagerState, Script_atckUtils, Script_EventCamReader,
    Script_GetHighestCollisionBelow, Script_GetCharaPos, Script_SetCharaMoveTargetEx, Script_SetCharaXMPTMode, Script_aicaGetOrSetState,
    Script_ExecuteAicaCommand, Script_RotateAllAxisWrapper, Script_SetHandEulerRotationMasked, Script_KaidanSetY, SCNT_Enqueue, Script_freeTalkGetAndResetState,
    Script_GetFreeTalkStatus, Script_freeTalkGetCurrentChara, Script_motDetailFlagUtil, Script_UpdateTaskCollisionCache, Script_SetEmulatorFlags,
    Script_HATO_Funcs, Script_GetBatteryLifePair, Script_Set_LoD_NPCDisplayRadius, Script_TMEXUtilities, Script_ryoSleepUtils,
    Script_GetOrResetScenarioStepUniqueItemCount, Script_GetCurrentDrawMode, Script_StartNozomiBikeSeq, Script_InitINSHForScene,
    Script_SetLightingSelectionCapacity, Script_GetGlobalFlag, Script_NoOp_462, Script_NoOp_463, Script_NoOp_464, Script_NoOp_465,
    Script_NoOp_466 SHEN_ARRAY_END};

int32_t SCNF_WaitFrames(ScenarioContext *, void *);
int32_t SCNT_ShowSCNFSubtitleText(ScenarioContext *, void *);
int32_t SCNT_WaitSCNFSubtitleText(ScenarioContext *, void *);
int32_t SCNF_UIUtils(ScenarioContext *, void *);
int32_t SCNF_GetQteOverlayResultIfIdle(ScenarioContext *, void *);
int32_t SCNF_RequestActionSelectorFromParams(ScenarioContext *, void *);
int32_t SCNF_GetSelectedHelpToken(ScenarioContext *, void *);
int32_t SCNF_ReturnMinusOne(ScenarioContext *, void *);
int32_t SCNF_CompleteImmediately(ScenarioContext *, void *);
int32_t SCNF_RequestActionSelector(ScenarioContext *, void *);
int32_t SCNF_GetSelectedBinary(ScenarioContext *, void *);
int32_t SCNF_CopyScenario(ScenarioContext *, void *);
int32_t SCNF_SetCashValue(ScenarioContext *, void *);
int32_t SCNF_WaitCashOverlayIdle(ScenarioContext *, void *);
int32_t CHAR_SCNFApplyFacingTowardPoint(ScenarioContext *, void *);
int32_t CHAR_SCNFApplyFacing(ScenarioContext *, void *);
int32_t SCNF_StartCashOverlaySelector(ScenarioContext *, void *);
int32_t SCNF_GetCashOverlayResult(ScenarioContext *, void *);
int32_t CHAR_SCNFAssignStand(ScenarioContext *, void *);
int32_t SCNF_RequestIconNotification(ScenarioContext *, void *);
int32_t SCNF_WaitIconNotification(ScenarioContext *, void *);
int32_t SCNF_RequestSleepSaveTraining(ScenarioContext *, void *);
int32_t SCNF_WaitSleepSaveTraining(ScenarioContext *, void *);
int32_t SCNF_StartIconSystemMenu(ScenarioContext *, void *);
int32_t SCNF_WaitIconSystemMenu(ScenarioContext *, void *);
int32_t SCNF_ShowHelpMessage(ScenarioContext *, void *);
int32_t SCNF_GetSelectedChoiceIndex(ScenarioContext *, void *);
int32_t SCNF_PrepareCassetteUI(ScenarioContext *, void *);
int32_t SCNF_WaitCassetteUI(ScenarioContext *, void *);
int32_t SCNF_Reserved20Begin(ScenarioContext *, void *);
int32_t SCNF_Reserved20Update(ScenarioContext *, void *);
int32_t SCNF_Reserved21Begin(ScenarioContext *, void *);
int32_t SCNF_Reserved21Update(ScenarioContext *, void *);
int32_t SCNF_Reserved22Begin(ScenarioContext *, void *);
int32_t SCNF_Reserved22Update(ScenarioContext *, void *);
int32_t SCNF_Reserved23Begin(ScenarioContext *, void *);
int32_t SCNF_Reserved23Update(ScenarioContext *, void *);
int32_t SCNF_Reserved24Begin(ScenarioContext *, void *);
int32_t SCNF_Reserved24Update(ScenarioContext *, void *);

int32_t SCNF_ReturnMinusOne(ScenarioContext *context, void *rawParams) {
    (void)rawParams;
    SCEN_WriteAccumulatorWord(context, 0xffffffffU);
    return 0x10000;
}

int32_t SCNF_CompleteImmediately(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved20Begin(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved20Update(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved21Begin(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved21Update(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved22Begin(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved22Update(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved23Begin(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved23Update(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved24Begin(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

int32_t SCNF_Reserved24Update(ScenarioContext *context, void *rawParams) {
    (void)context;
    (void)rawParams;
    return 0x10000;
}

SHEN_ARRAY(SCNFScenarioFunction, kSCNFScenarioFunctionCount, SCNF_Functions) = {SHEN_ARRAY_BEGIN SCNF_WaitFrames, SCNF_WaitFrames,
    SCNT_ShowSCNFSubtitleText, SCNT_WaitSCNFSubtitleText, SCNF_UIUtils, SCNF_GetQteOverlayResultIfIdle, SCNF_NoOp, SCNF_NoOp,
    SCNF_RequestActionSelectorFromParams, SCNF_GetSelectedHelpToken, SCNF_ReturnMinusOne, SCNF_CompleteImmediately, SCNF_RequestActionSelector,
    SCNF_GetSelectedBinary, SCNF_CopyScenario, SCNF_CopyScenario, SCNF_SetCashValue, SCNF_WaitCashOverlayIdle, CHAR_SCNFApplyFacingTowardPoint,
    CHAR_SCNFApplyFacing, SCNF_StartCashOverlaySelector, SCNF_GetCashOverlayResult, CHAR_SCNFAssignStand, CHAR_SCNFApplyFacing, SCNF_RequestIconNotification,
    SCNF_WaitIconNotification, SCNF_RequestSleepSaveTraining, SCNF_WaitSleepSaveTraining, SCNF_StartIconSystemMenu, SCNF_WaitIconSystemMenu,
    SCNF_RequestActionSelector, SCNF_GetSelectedBinary, SCNF_RequestActionSelectorFromParams, SCNF_GetSelectedHelpToken, SCNF_RequestActionSelectorFromParams,
    SCNF_GetSelectedHelpToken, SCNF_ShowHelpMessage, SCNF_GetSelectedChoiceIndex, SCNF_PrepareCassetteUI, SCNF_WaitCassetteUI, SCNF_Reserved20Begin,
    SCNF_Reserved20Update, SCNF_Reserved21Begin, SCNF_Reserved21Update, SCNF_Reserved22Begin, SCNF_Reserved22Update, SCNF_Reserved23Begin,
    SCNF_Reserved23Update, SCNF_Reserved24Begin, SCNF_Reserved24Update SHEN_ARRAY_END};

void DSWK_BindTablesAndInitState(ScenarioContext *, void *);
void DSWK_DoorUtils(ScenarioContext *, void *);
void DSWK_RebindDoorSystemTables(ScenarioContext *, void *);
void DSWK_AllocDoorMapcRenderState(ScenarioContext *, void *);
void DSWK_SetActorOpacityAndDrawCallback(ScenarioContext *, void *);
void DSWK_AssignDoorEntryConfig(ScenarioContext *, void *);
void DSWK_GetSettingsFlags(ScenarioContext *, void *);

SHEN_ARRAY(DoorScenarioFunction, kDoorScenarioFunctionCount, DSWKFunctions) = {SHEN_ARRAY_BEGIN DSWK_BindTablesAndInitState, DSWK_DoorUtils,
    DSWK_RebindDoorSystemTables, DSWK_AllocDoorMapcRenderState, DSWK_SetActorOpacityAndDrawCallback, DSWK_AssignDoorEntryConfig, DSWK_GetSettingsFlags,
    ((DoorScenarioFunction)(LegacyReturnZero)) SHEN_ARRAY_END};

#endif
