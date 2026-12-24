__s2_handler_table = 0x8c004000;

SECTIONS
{
    .text 0x8c039000 :
    {
        KEEP(*/model_strips.S.obj(.text.*))
        KEEP(*/particle_spawn.S.obj(.text.*))
        KEEP(*/particle_draw.S.obj(.text.*))
        KEEP(*/nlobjcem.obj(PSG))
        . = 0x3080;    KEEP(*/mt7_float_lights.S.obj(.text.*))
        KEEP(*/mt7_packed_lights.S.obj(.text.*))
        KEEP(*/adx_fini.obj(PSG))
        KEEP(*/adx_fs.S.obj(.text.*))
        KEEP(*/adx_inis.S.obj(.text.*))
        KEEP(*/adx_rnas.obj.elf(PSG))
        KEEP(*/adx_sjd.obj.elf(PSG))
        KEEP(*/adx_stm.S.obj(.text.*))
        KEEP(*/adx_tlk.S.obj(.text.*))
        KEEP(*/adx_tlk2.S.obj(.text.*))
        KEEP(*/adx_tsvr.S.obj(.text.*))
        KEEP(*/gdci.obj(PSG))
        KEEP(*/lsc.obj(PSG))
        KEEP(*/lsc_crs.obj(PSG))
        KEEP(*/lsc_err.obj(PSG))
        KEEP(*/lsc_ini.obj(PSG))
        KEEP(*/lsc_svr.obj(PSG))
        KEEP(*/mw_rna.S.obj(.text.*))
        KEEP(*/mw_rnacs.obj.elf(PSG))
        KEEP(*/mw_rnaer.obj(PSG))
        KEEP(*/mw_sdnm.S.obj(.text.*))
        KEEP(*/sg_cvfs.obj(PSG))
        KEEP(*/sj_mem.obj.elf(PSG))
        KEEP(*/sj_rbf.obj.elf(PSG))
        KEEP(*/sj_uni.obj.elf(PSG))
        KEEP(*/sj_utl.obj.elf(PSG))
        KEEP(*/adx_amp.obj.elf(PSG))
        KEEP(*/adx_bsc.obj.elf(PSG))
        KEEP(*/adx_bsps.obj.elf(PSG))
        KEEP(*/adx_bwav.obj.elf(PSG))
        KEEP(*/adx_crs.obj.elf(PSG))
        KEEP(*/adx_dcd.obj(PSG))
        KEEP(*/adx_errs.obj(PSG))
        KEEP(*/adx_fcch.obj.elf(PSG))
        KEEP(*/adx_xpnd.obj.elf(PSG))
        KEEP(*/ahx_dec.S.obj(.text.*))
        KEEP(*/adx_baif.obj.elf(PSG))
        . = 0x123b4;
        FILL(0x09000900);
        KEEP(*/adx_bau.obj.elf(PSG))
        KEEP(*/adx_dcd3.obj.elf(PSG))
        KEEP(*/ahx_dsp.S.obj(.text.*))
        KEEP(*/am2_vector.S.obj(
            .text.F16ToF32__* .text.CalculateFixedSine__* .text.CalculateFixedCosine__*
            .text.CalculateFixedSinCos__* .text.FixedAngleTangent__*
            .text.CalculatePlanarDistanceBetweenPoints__*))
        KEEP(*/am2_vector.S.obj(.text.CalcMagnitude__*))
        . = 0x13df8;   KEEP(*/am2_vector.S.obj(
            .text.GetEuclideanDistance__* .text.GetSquaredDistanceXZ__*))
        . = ALIGN(4);
        KEEP(*/am2_vector.S.obj(
            .text.GetSquaredEuclideanDistance__* .text.am2NegativeSineFixed .text.am2NegativeCosineFixed))
        . = 0x13e70;   KEEP(*/fixed_angle_dc.S.obj(.text.*))
        KEEP(*/am2_vector.S.obj(.text.am2TriangleSinCos .text.am2VectorDifference))
        FILL(0);
        . = 0x14160;
        FILL(0x09000900);
        KEEP(*/am2_vector.S.obj(.text.am2StoreXmtrxSingle .text.am2StoreXmtrx .text.am2LoadXmtrx))
        . = 0x141c8;   KEEP(*/am2_vector.S.obj(.text.am2LoadXmtrxPairs))
        . = 0x141e0;   KEEP(*/model_matrix_dc.S.obj(.text.*))
        KEEP(*/frame_dc.cpp.obj(.data.*.primaryMatrixStorage))
        KEEP(*/motion_lookup_dc.S.obj(.text.*))
        FILL(0);
        . = 0x14f60;
        KEEP(*/field_visibility_dc.S.obj(.text.*))
        KEEP(*/weather_particles_dc.S.obj(.text.*))
        KEEP(*/am2_vector.S.obj(.text.hmtStoreXmtrx .text.hmtLoadXmtrxPairs))
        . = 0x16350;   KEEP(*/character_node_dc.S.obj(.text.name_tree))
        . = 0x163f0;   KEEP(*/cloth_dc.S.obj(.text.*))
        KEEP(*/event_overlay.cpp.obj(.text.s2_dc_flush_event_operand_cache))
        KEEP(*/character_node_dc.S.obj(.text.*))
        KEEP(*/copy_dc.S.obj(.text.*))
        KEEP(*/system_modules_dc.cpp.obj(.rodata.unusedMemoryLimit))
        . = 0x171a0;
        KEEP(*/model_vertex_links_dc.S.obj(.text.*))
        . = 0x17570;
        FILL(0x09000900);
        KEEP(*/am2_vector.S.obj(.text.am2ParentConstraint))
        KEEP(*/stack_spline.S.obj(.text))
        KEEP(*/fight_hit_dc.S.obj(.text))
        KEEP(*/fight_contact_dc.S.obj(.text))
        KEEP(*/am2_color.S.obj(.text))
        . = 0x18880;   KEEP(*/hlib_heap_dc.S.obj(.text.*))
        KEEP(*/am2_vector.S.obj(.text.am2ReadUnalignedLe32))
        KEEP(*/am2_inflate.S.obj(.text.*))
        KEEP(*/hand_skin_dc.S.obj(.text.*))
        KEEP(*/hand_matrix_dc.S.obj(.text.*))
        KEEP(*/collision_capsule_dc.c.obj(.text))
        FILL(0);
        . = 0x1a700;
        KEEP(*/arcade_imports_dc.S.obj(.text.arcade_audio .rodata.arcade_imports .text.harrier_frame .rodata.harrier_imports))
        KEEP(*/cache_sh4.S.obj(.text.*))
        KEEP(*/graphics_state.S.obj(.text.WaitForVblankCounter))
        . = 0x1afa0;
        FILL(0x09000900);
        KEEP(*/hlib.cpp.obj(
            .text.GetDynamicUseStoragePtr__* .text.GetTaskDataName__* .text.GetNextTaskData__*
            .text.GetTaskDataSize__*))
        KEEP(*/hlib.cpp.obj(.text.AnalyzeFreeList__* .text.FindTaskDataByName__*))
        KEEP(*/hlib.cpp.obj(
            .text.AllocateHeapSpace__* .text.ReportAllocationFailure__* .text.ValidateOrResetHeap__*
            .text.SetHeapLowerBound__* .text.SetHeapUpperBound__*))
        KEEP(*/hlib.cpp.obj(.text.PartitionSceneHeap__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/hlib.cpp.obj(.text.InitializeTasks__* .text.ExecuteTasks__*))
        KEEP(*/hlib.cpp.obj(
            .text.EnqueueTaskWithoutParameter__* .text.EnqueueTaskWithoutParameterWrapper__*
            .text.QueueTaskAfterCurrentTask__* .text.DestroyCurrentTask__*))
        KEEP(*/hlib.cpp.obj(.text.DestroyTaskInternal__* .text.DestroyCurrentEventTask__*))
        KEEP(*/hlib.cpp.obj(.text.DestroyTask__* .text.DestroyTasksAtIndex__* .text.DestroyTasksFromIndex__*))
        KEEP(*/hlib.cpp.obj(.text.DestroyTasksFromIndexMatching__*))
        KEEP(*/hlib.cpp.obj(
            .text.HasActiveTaskCallback__* .text.GetCurrentTask__* .text.GetCurrentParentTask__*
            .text.GetTaskParent__* .text.GetCurrentTaskIndex__* .text.GetTaskIndex__*
            .text.FindNextTaskInQueueByIndexWithDepth__* .text.SetCurrentTaskTo__*
            .text.AssignCallbackForTask__* .text.UpdateTimedTask__*))
        KEEP(*/hlib.cpp.obj(.text.SetupTaskDelay__*))
        KEEP(*/hlib.cpp.obj(.text.SetupTimedTask__* .text.UpdateLoopedTask__* .text.ResolveDeferredCallback__*))
        KEEP(*/hlib.cpp.obj(.text.GetCurrentTaskData__*))
        KEEP(*/hlib.cpp.obj(.text.GetTaskParameter__* .text.SetCurrentTaskData__*))
        KEEP(*/hlib.cpp.obj(.text.AssignTaskDataToTask__* .text.AllocateCurrentTASK__* .text.AllocateTASK__*))
        KEEP(*/hlib.cpp.obj(.text.FreeCurrentTaskData__* .text.FreeTASK__*))
        KEEP(*/hlib.cpp.obj(.text.TransferTaskData__*))
        KEEP(*/hlib.cpp.obj(
            .text.EnqueueTaskWithParameter__* .text.EnqueueTaskWithParameterWrapper__*
            .text.CreateNewCurrentTaskWithoutParameter__* .text.CreateNewCurrentTaskWithParameter__*
            .text.SetCurrentTaskCustomUserData__* .text.ProcessTaskPostUpdateCallbacks__*))
        KEEP(*/hlib.cpp.obj(
            .text.markTaskHierarchyForCleanup__* .text.MarkCurrentTaskForCleanup__*
            .text.EV_HLKillOtherHierarchyTask__*))
        KEEP(*/hlib.cpp.obj(.text.PauseTaskRangeExecution__* .text.UnpauseTaskEnqueue__*))
        FILL(0);
        . = 0x1c0c0;
        FILL(0x09000900);
        KEEP(*/advice.cpp.obj(.text.Queue_ADV_CtrlAdvice__* .text.AssignAdviceControlMode__*))
        KEEP(*/advice.cpp.obj(.text.AdviceControl_Callback__*))
        KEEP(*/advice.cpp.obj(.text.DrawAdvice__*))
        KEEP(*/advice.cpp.obj(.text.DrawAdviceButton__* .text.FormatAdviceHelpText__*))
        KEEP(*/advice.cpp.obj(.text.GetAdviceMessage__*))
        KEEP(*/air_state_dc.cpp.obj(.text.CopyAirModelChunk__*))
        KEEP(*/air_state_dc.cpp.obj(.text.AllocateARMM__* .text.InitializeAirLayers__* .text.SwapAirCloudLayers__*))
        KEEP(*/model_clone.cpp.obj(
            .text.BindAirMeshPackets__* .text.FindAirMeshPackets__* .text.ScrollAirCloudPackets__*
            .text.RecolourAirDomePackets__*))
        KEEP(*/air_state_dc.cpp.obj(
            .text.SetAirTexturePacketMode__* .text.SetAirLayerTexturePacketMode__*
            .text.ResetAirDrawState__* .text.InitializeAirPresentation__* .text.AirDrawCallback__*))
        KEEP(*/model_clone.cpp.obj(.text.UpdateAirMeshPackets__*))
        KEEP(*/air_state_dc.cpp.obj(
            .text.DrawAir__* .text.Queue_CtrlAir__* .text.InitializeAirModels__*
            .text.InitializeAirPlanetModel__* .text.GetAirDomeModelRoot__* .text.GetAirCloudModelRoot__*
            .text.GetAirPlanetModelRoot__* .text.LoadAirModels__* .text.LoadAirMapTexture__*
            .text.ReadAirScrollMode__* .text.DrawAirNode__* .text.UpdateAirCloudColours__*
            .text.UpdateAirDomeColours__* .text.LoadAirTextures__*))
        KEEP(*/air_state_dc.cpp.obj(
            .text.ApplyAirTexture__* .text.RequestAirTextureLoad__* .text.PollAirTextureLoad__*
            .text.IsAirTextureTransitionActive__* .text.GetPendingAirTexture__*
            .text.IsAirTextureLoading__* .text.BeginAirTextureTransition__*
            .text.AdvanceAirTextureTransition__* .text.CancelAirTextureTransition__*
            .text.ReadAirSeconds__* .text.UpdateAirSeconds__* .text.SetIsSkySetup__* .text.GetIsSkySetup__*
            .text.EV_SetPlanetLayerColours_Impl__* .text.GetPlanetLayerColour__*
            .text.SetCloudAndSkyColour__* .text.GetWeatherCloudOrSkyColour__* .text.SetPlanetLayerBlend__*
            .text.SetAirDomeLayerBlend__* .text.GetPlanetLayerBlend__* .text.GetAirDomeLayerBlend__*
            .text.shenUpdatePlanetByLayer__* .text.GetPlanetLayerScrollRate__*
            .text.ResetPlanetLayerScroll__* .text.SetPlanetLayerOffset__* .text.ResetPlanetLayerOffset__*
            .text.SetAirClearColour__* .text.GetAirClearColour__* .text.SetPlanetLayersTexturePacketMode__*
            .text.GetPlanetPosition__* .text.SetPlanetRotByIndex__* .text.GetPlanetRotByIndex__*
            .text.SetPlanetLayerParameter__* .text.GetPlanetLayerParameter__* .text.UpdateAirDomeBlend__*
            .text.UpdateAirTimeOfDay__* .text.GetAirTimeOfDay__* .text.UpdateCelestialPosition__*
            .text.UpdateCelestialRotation__* .text.UpdateCelestialCoordinates__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/scene_text_heap.cpp.obj(.text.ClearSTCH__*))
        KEEP(*/scene_text_heap.cpp.obj(.text.AllocateSTCH__* .text.allocateInGlobalHeap__* .text.SetTaskHeapData__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/area_table_dc.cpp.obj(.text.*))
        KEEP(*/map_render_profile.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/area_jump_geometry_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/blur_figure_pose.cpp.obj(
            .text.AssignBlurCallbacks__* .text.figpAssignModeForCharacter__*
            .text.figpAssignMotScaleAndDirFor__* .text.LoadExistingBlurModel__*))
        KEEP(*/blur_figure_pose.cpp.obj(
            .text.EV_figpAssignFlagsFor__* .text.figpGetFlagMask__* .text.SetBlurModel__*
            .text.figpToggleMotionworkFlag__* .text.DrawBlurFigurePoseEntries__*
            .text.DrawBlurFigurePoseInterpolations__* .text.DrawBlurBranch__*))
        KEEP(*/blur_figure_pose.cpp.obj(
            .text.BlurWork__* .text.AttachObjectBlur__* .text.BlendMatrices__*
            .text.DrawBlurObjectEntries__* .text.DrawBlurObjectInterpolations__* .text.AllocateBLWK__*))
        KEEP(*/blur_figure_pose_core.cpp.obj(.text.figpUpdateBlurModelState__*))
        KEEP(*/blur_figure_pose.cpp.obj(.text.FreeBlurWork__*))
        KEEP(*/blur_figure_pose_core.cpp.obj(.text.*))
        KEEP(*/event_abi_dc.cpp.obj(
            .text.shenmue_s2_event_figpAssignModeFor .text.shenmue_s2_event_figpSetFlagsBlendForBlur))
        KEEP(*/blur_figure_pose.cpp.obj(.text.figpLoadBlurModelFor__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_figpSetFlagModesFor))
        KEEP(*/blur_figure_pose.cpp.obj(.text.LoadBlurModelForCharacter__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/save.cpp.obj(.text.BackupCompleteCallback__*))
        KEEP(*/save.cpp.obj(
            .text.RegisterBackupCompleteCallback__* .text.InitializeBackupMemory__*
            .text.WaitForBackupMemoryIdle__* .text.GetBackupConnectionStatusPort0__*
            .text.WaitForBackupOperation__* .text.WaitForBackupOperationPort0__*
            .text.CheckBackupFileExists__* .text.CheckBackupFileExistsPort0__*
            .text.CheckSaveFileExistsByIndex__* .text.GetBackupFreeBlocks__*
            .text.GetBackupFreeBlocksPort0__*))
        KEEP(*/save.cpp.obj(.text.BuildSaveBackupImage__*))
        KEEP(*/save.cpp.obj(.text.CheckSaveFileSpace__* .text.GetSaveFileBlockCount__*))
        KEEP(*/save.cpp.obj(
            .text.CheckSaveSectionSpace__* .text.WriteSystemSaveFile__* .text.WriteGameSaveFile__*
            .text.WriteSaveDataSection__* .text.LoadBackupFile__* .text.LoadBackupFilePort0__*
            .text.ReadBackupBlocks__* .text.ReadBackupBlocksPort0__* .text.ReadSystemSaveFile__*
            .text.ReadGameSaveFile__* .text.ReadSaveDataSection__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.ReadLocalSaveMetadata__*))
        KEEP(*/save.cpp.obj(.text.ValidateBackupSaveImage__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.ValidateGameSaveHeader__* .text.ValidateSystemSaveHeader__*))
        KEEP(*/save.cpp.obj(.text.ValidateSavePayloadChecksum__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.ValidateImportedSaveHeader__*))
        KEEP(*/save.cpp.obj(.text.LoadImportedSaveFile__*))
        KEEP(*/save_load_dc.cpp.obj(.text.CaptureSaveGameTime__*))
        KEEP(*/save.cpp.obj(
            .text.RestoreSaveGameTime__* .text.CaptureSaveBufferBlocks__* .text.RestoreSaveBufferBlocks__*
            .text.CalculateSavePayloadChecksum__* .text.InitSystemSaveHeader__* .text.InitGameSaveHeader__*
            .text.InitializeDefaultSaveData__*))
        KEEP(*/save_load_dc.cpp.obj(.text.CaptureSaveSystemTime__*))
        KEEP(*/save.cpp.obj(
            .text.RestoreLoadedSaveValues__* .text.ClearLoadedSaveValues__*
            .text.RefreshSystemSaveHeader__*))
        KEEP(*/save.cpp.obj(.text.CacheSaveMetadata__*))
        KEEP(*/save_load_dc.cpp.obj(.text.CaptureSavedGamePayload__*))
        KEEP(*/save.cpp.obj(.text.RestoreSystemSaveProgress__*))
        KEEP(*/save_load_dc.cpp.obj(.text.RestoreSavedGamePayload__*))
        KEEP(*/save.cpp.obj(
            .text.RestoreGameSaveSlot__* .text.RestoreSavedGameState__* .text.CaptureCurrentGameSave__*
            .text.SaveStateNullsub__* .text.SetRetainedSaveSelection__* .text.GetRetainedSaveSelection__*
            .text.HPLG_RegisterCallback__* .text.HPLG_UnregisterCallback__* .text.HPLG_NotifyCallbacks__*))
        KEEP(*/save.cpp.obj(.text.ReloadLocalSaveSlots__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.ReadSystemSaveMetadata__* .text.ProbeLocalSaveFiles__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.ReadImportedSaveMetadata__* .text.RefreshBackupHotplugData__*))
        KEEP(*/save.cpp.obj(.text.HPLG_Callback__* .text.HPLG_Enqueue__*))
        KEEP(*/save.cpp.obj(.text.GetCachedBackupSlot__* .text.HPLG_Destroy__*))
        KEEP(*/save.cpp.obj(.text.GetBackupConnectionStatus__* .text.HPLG_Refresh__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.GetTitleSaveBackupPort__*))
        KEEP(*/lcdm_dc.cpp.obj(.text.*))
        KEEP(*/save.cpp.obj(.text.GetBackupInfo__*))
        KEEP(*/save.cpp.obj(.text.GetBackupProgress__*))
        FILL(0);
        . = 0x23360;
        FILL(0x09000900);
        KEEP(*/title_save_import.cpp.obj(
            .text.ImportTitleSaveDate__* .text.ImportTitleSavePayload__* .text.ImportTitleSaveSlot__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/title_save_import.cpp.obj(.text.*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/arcade_rankings_dc.cpp.obj(.text.ResetAfterBurnerRankings__*))
        . = 0x23700;   KEEP(*/arcade_rankings_dc.cpp.obj(.text.AfterBurnerVblankNullsub__*))
        . = 0x23720;   KEEP(*/system_modules_dc.cpp.obj(.text.GameAfterBurnerModuleCallback__*))
        FILL(0);
        . = 0x23c60;
        KEEP(*/button_mediation_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/movie_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.camCtrlSetInterpModeTo__* .text.SetFightCameraLinkedKind__* .text.camCtrlGetInterpMode__*
            .text.GetFightCameraLinkedKind__* .text.camCtrlSetFightDistance__*
            .text.camCtrlSetFightHeight__* .text.InitializeCameraGoal__* .text.resetIntersectionAndTest__*
            .text.camCtrlEvaluateGoal__* .text.UpdateEnvironmentFightCamera__*
            .text.UpdateFirstPersonFightCamera__* .text.UpdateFieldFightCamera__*
            .text.UpdateQuadraticFightCamera__* .text.BeginMotionUpdateCamera__*
            .text.UpdateMotionFightCamera__* .text.ResetMotionCameraWaypoints__*
            .text.AppendMotionCameraWaypoint__* .text.BeginMotionInterpolationCamera__*
            .text.UpdateMotionInterpolationFightCamera__* .text.AccumulateFightCameraVelocity__*
            .text.SetFightCameraParticipantAlpha__* .text.vfSetupLinkedFightCamera__*
            .text.vfUnknownCamRelated__* .text.ResetFightCameraToParticipants__*
            .text.ResetFightCameraPattern__* .text.UpdateFightCameraPattern__*
            .text.camCtrlShakeFightCamera__* .text.EV_camCtrlToggleCombatCamera__*
            .text.ClampFightCameraPoint__* .text.FightCameraYawBetween__* .text.MoveFightCameraToward__*
            .text.FightCameraSubtract__* .text.FightCameraLength__* .text.FightCameraCopy__*
            .text.FightCameraBlendPoint__* .text.ScaleFightCameraVector__* .text.FightCameraRaycast__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.FightCameraSegmentOffset__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.InitializeConversationCameraState__* .text.ActivateConversationCameraStream__*
            .text.EndConversationCameraStream__* .text.RestoreConversationCamera__*
            .text.ResumeConversationCameraWrapper__* .text.ResumeConversationCamera__*
            .text.UpdateConversationCamera__* .text.PauseConversationCameraClock__*
            .text.camCtrlHoldConversationShot__* .text.ResetConversationCameraState__*
            .text.TickConversationActivation__* .text.AdvanceConversationShotClock__*
            .text.BeginConversationShot__* .text.RefreshConversationSceneFlags__*
            .text.RefreshConversationMotionFlags__* .text.UpdateConversationMemberAlpha__*
            .text.AssignConversationShotTypes__* .text.ResetConversationShotTypeForFlag10__*
            .text.RecordConversationShot__* .text.AdvanceConversationFrame__*
            .text.GetConversationProgress__* .text.EvaluateConversationShot__*
            .text.ApplyConversationGroundCorrection__* .text.DetectConversationActorMovement__*
            .text.UpdateConversationActorPose__* .text.ReadConversationActorPose__*
            .text.SmoothConversationActorPose__* .text.FitConversationEyeDistance__*
            .text.FitConversationFieldOfView__* .text.BlendConversationEntryCamera__*
            .text.BlendConversationPreviousShot__* .text.ApplyConversationLookTurn__*
            .text.ApplyConversationSpecialModeOverride__* .text.BindConversationShotActors__*
            .text.AssignConversationShotAnchors__* .text.ReadConversationCameraPackets__*
            .text.CompressConversationCameraStream__* .text.CaptureConversationParticipantAlpha__*
            .text.RestoreConversationParticipantAlpha__* .text.UpdateConversationAngleClass__*
            .text.GenerateConversationTypeOne__* .text.GenerateConversationTypeTwo__*
            .text.GenerateConversationTypeEight__* .text.GenerateConversationFixedCandidate__*
            .text.GenerateConversationCandidate__* .text.SampleConversationCandidate__*
            .text.SelectConversationCameraSide__* .text.UpdateConversationMirrorFlags__*
            .text.ResetConversationCandidates__* .text.FilterConversationCandidates__*
            .text.RestrictConversationCandidateAngles__* .text.ReadmitConversationCandidates__*
            .text.SelectConversationCandidate__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.FilterResumedConversationShot__* .text.FilterConversationSceneCandidates__*
            .text.RetireRecentConversationCandidates__* .text.MarkConversationEdgeCandidates__*
            .text.CheckConversationCandidateCollisions__* .text.AreConversationAngleCandidatesBlocked__*
            .text.ConversationCollisionSegment__* .text.ConversationCollisionPoint__*
            .text.RotateConversationOffset__* .text.MeasureConversationOffset__*
            .text.camCtrlConversationUnsupported__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlIsConversationActive__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.IsConversationCameraCharacter__* .text.GetCameraSpecialTargetName__*
            .text.camCtrlConversationTargetUnsupported__* .text.camCtrlSetConversationLookTarget__*
            .text.camCtrlSetConversationFlag4000__* .text.camCtrlSetConversationForcedCandidate__*
            .text.SetConversationCameraFixedPosition__* .text.IsConversationCameraShotEstablished__*
            .text.camCtrlSetConversationFlag20000000__* .text.IsConversationCameraSequenceFinished__*
            .text.ConversationCameraProjectionNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.srchSetupCameraFov__* .text.shenApplyLockonFlag__* .text.camCtrlSwitchToLockedOn__*
            .text.camCtrlSetLookAroundMode__* .text.srchSetFovStyle__* .text.SearchCameraEase__*
            .text.ResetLockedOnCameraPosition__* .text.UpdateLockedOnCamera__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.srchSetLookBase__* .text.srchGetLookBase__* .text.srchSetRotY__*
            .text.camCtrlSetLockedOnAngle__* .text.srchSetLookTarget__* .text.srchGetLookTarget__*
            .text.shenCheckCurrentFoVModeIs2__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_sequence_dc.cpp.obj(
            .text.camCtrlInitSplines__* .text.camCtrlBuildScriptCamSpline__* .text.camCtrlCreateSpline__*
            .text.camCtrlCreateSpline_0__* .text.camCtrlHandleQueuedSpline__*))
        KEEP(*/camera_sequence_dc.cpp.obj(
            .text.pakFindEventCam__* .text.DoCameraSplineInterpolation__* .text.spliEvaluate2__*
            .text.spliEvaluate2_Wrapper__* .text.GetPosRotUtil__* .text.spliEvaluate__*
            .text.TestScriptCameraSplineCollision__* .text.SeekCameraSplineTrack__*
            .text.camCtrlCheckIsEventCam__* .text.camCtrlFindEventCamera__*
            .text.SeekAnimatedCameraSequence__* .text.spliGetCurrentFrmCnt__*
            .text.camCtrlSetSplineShouldRebuildRotTo__* .text.EVS_LoopCamera__*
            .text.camCtrlSetSplineCheckEyeCollision__* .text.camCtrlIsSplineCheckEyeCollisionSet__*
            .text.camCtrlSetSplineFallback__* .text.camCtrlGetSplineFallback__*
            .text.camCtrlSplineUnusedNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlSetDistanceFromPlayerDefaults__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlSwitchColiPhase__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.camCtrlUpdateFollowCamera__* .text.camCtrlAutoCenterTargetInView__*
            .text.camCtrlHandleLookAroundCam__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlGetAdjustedPitchOrYaw__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlSetCamSnapAngY__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.camCtrlGetIdealCameraPosition__* .text.camCtrlInterpolateApplyCameraAngY__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlGetMovementOffset__* .text.plymComputeConvTargetAnchor__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlSetContextMode__*))
        KEEP(*/camera_sequence_dc.cpp.obj(.text.camCtrlHandleContextSwitch__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlSetTargetChara__*))
        KEEP(*/camera_sequence_dc.cpp.obj(.text.camCtrlIsLookAroundActive__* .text.camCtrlGetBasePitchBias__*))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlGetContextMode__* .text.camCtrlGetActiveContextMode__*
            .text.camCtrlSetTargetHeightDistance__* .text.camCtrlSetBasePitchBias__*))
        KEEP(*/camera_sequence_dc.cpp.obj(.text.camCtrlSetDefaultOrbitDistance__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlGetContextVal__* .text.camCtrlSetContext__*))
        KEEP(*/camera_sequence_dc.cpp.obj(
            .text.camCtrlComputeOrbitCameraFromTarget__* .text.camCtrlNullQueryA__*
            .text.camCtrlNullQueryB__* .text.camCtrlNullQueryC__* .text.camCtrlNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_state_dc.cpp.obj(.text.Queue_CameraCtrl__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlCallback__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.camCtrlInitialize__* .text.camCtrlCreatePerspectiveMatrix__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.camCtrlComputePreviousPositionNullsub__* .text.camCtrlComputeOrbitPosition__*
            .text.camCtrlComputeLookAtPosition__* .text.camCtrlComputeAnchorPosition__*
            .text.camCtrlComputeAimedAnchorPosition__* .text.camCtrlComputeTargetFromRotation__*
            .text.camCtrlInterpolateNextPositionRotation__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.UpdateCameraTransitions__* .text.camCtrlApplyNextPositionOffsets__*
            .text.camCtrlComputeNextPosition__* .text.camCtrlProjectCameraMatrices__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlRetainPreviousPose__*))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlApply__* .text.camCtrlCalculateFov__* .text.camCtrlRecalcFov__*
            .text.camCtrlSetup__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlResetDefaultState__*))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlHandleStates__* .text.GenerateOscillationForCamera__* .text.camCtrlSmoothMotion__*
            .text.ApplyRotationMatrixFromTransform__* .text.camCtrlCheckCollision__*
            .text.CameraControlNullsub__* .text.camCtrlApplyJitterAdjustment__*
            .text.camCtrlSetShakeAmplitude__* .text.camCtrlSetRotationXYZ__*
            .text.camCtrlResolveNextPositionCollision__* .text.camCtrlExchangeFlags__*
            .text.camCtrlGetFlags__* .text.camCtrlClearFlags__* .text.camCtrlOrFlags__*
            .text.camCtrlSetState__* .text.camCtrlRestorePreviousState__* .text.camCtrlStateNullsub__*
            .text.camCtrlSetDefaultState__* .text.camCtrlGetState__* .text.camCtrlGetDefaultState__*
            .text.camCtrlSetInterpolationSourceMode__* .text.camCtrlToggleSplineRebuildFlag__*
            .text.camCtrlSetNextPosition__* .text.camCtrlSetTargetPosition__*
            .text.camCtrlSetAnchorOffset__* .text.camCtrlGetNextCamPos__* .text.camCtrlGetTargetPosition__*
            .text.camCtrlSetOrbitDistance__* .text.camCtrlSetZOffset__* .text.camCtrlGetCameraPosition__*
            .text.camCtrlGetPreviousPosition__* .text.camCtrlGetPos__*
            .text.camCtrlGetPreviousPositionOffset__* .text.camCtrlGetTargetPositionOffset__*
            .text.camCtrlAddNextPosition__* .text.camCtrlAddTargetPosition__* .text.camCtrlSetNextCamRot__*
            .text.camCtrlSetNextRoll__* .text.camCtrlGetNextRoll__* .text.camCtrlSetNextRollWrapper__*
            .text.camCtrlGetRot__* .text.camCtrlGetNextRotY__* .text.camCtrlGetOffsetFromBase__*
            .text.camCtrlSetRotation__* .text.camCtrlGetRotationXform__*
            .text.camCtrlSetRotationCallback__* .text.camCtrlGetFov__* .text.camCtrlSetFov__*
            .text.camCtrlSetPerspective__* .text.camCtrlGetPerspective__*
            .text.camCtrlSetPerspectiveWrapper__* .text.camCtrlGetPerspectiveWrapper__*))
        KEEP(*/camera_fov.cpp.obj(.text))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlGetViewHeightScale__* .text.camCtrlGetProjectionMatrix__*
            .text.camCtrlGetViewMatrix__* .text.camCtrlSetXform__* .text.camCtrlGetBackwardsDir__*
            .text.camCtrlIsUnknown23State__* .text.camCtrlSetUpdateCallback__*
            .text.camCtrlSetProjectionCallback__* .text.camCtrlSetScaleTo__*
            .text.camCtrlSetScaleToAndRecalcFov__* .text.camCtrlSetFlags__*))
        KEEP(*/camera_parameters.cpp.obj(.text))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlSetFovTransitionTo__* .text.camCtrlToggleSmoothing__*
            .text.camCtrlSetMotionOscillation__* .text.camCtrlResetMotionscaling__*
            .text.camCtrlSetMotionScaleFactor__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.camCtrlSetFloats__*))
        KEEP(*/camera_state_dc.cpp.obj(
            .text.camCtrlSetInterpolationMode__* .text.camCtrlSetInterpolationSpeed__*
            .text.camCtrlSetInterpolationFrameCount__* .text.camCtrlIsTransitionActive__*
            .text.camCtrlUtil__* .text.camCtrlSetFlag80000__* .text.camCtrlSetFlag80000Wrapper__*
            .text.ResetCameraPresetCache__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.CameraMatrixProjectionNullsub__*))
        KEEP(*/camera_state_dc.cpp.obj(.text.CameraControlNullsub2__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.CameraProjectionPostCallback__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.CameraSplineProjectionNullsub__* .text.camCtrlSetFlag40000000__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_range.cpp.obj(.text.EV_SetAlignedShadowRange__* .text.GetShadowRange__*))
        KEEP(*/character_dc.cpp.obj(.text.GetShadowRangeInverse__*))
        KEEP(*/shadow_range.cpp.obj(.text.*))
        KEEP(*/character_dc.cpp.obj(
            .text.CharDispCheck_Callback__* .text.TestCharacterVisibility__*
            .text.SetupCharacterLightFrame__* .text.UpdateCharacterLighting__* .text.DrawLights__*
            .text.InvalidateCharacterLighting__*))
        KEEP(*/character_dc.cpp.obj(
            .text.RestoreCharacterLightFrame__* .text.charaHandlerDrawHuman__* .text.DrawHumanList__*
            .text.DrawObjectList__* .text.GatherCharacterDrawLists__* .text.CharDraw_Callback__*
            .text.CharDrawHuman_Callback__* .text.CharDrawObject_Callback__*))
        KEEP(*/character.cpp.obj(.text.CharDraw_Human_Object_Enqueue__*))
        KEEP(*/character_dc.cpp.obj(
            .text.SetPluralControlFor__* .text.GetCharacterDrawControlEnabled__*
            .text.SetCharacterDrawControlEnabled__* .text.CheckIsArgEquZero__*
            .text.GetNpcBatchCountOverride__* .text.SetNewNpcBatchCountOverride__*))
        KEEP(*/character_dc.cpp.obj(.text.ExchangeLegacyModelColour__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_dc.cpp.obj(
            .text.GetCharacterFromNode__* .text.CharacterHandler_Callback__*
            .text.UpdateCharacterPositionDelta__* .text.EnqueueCharacterHandler__*
            .text.FreeModelComponents__* .text.MarkCharacterForCleanup__* .text.IsCharacterValid__*
            .text.IsCharacterInvalid__* .text.AllocateModelComponent__* .text.charFindComp__*
            .text.SetFlagForToken__* .text.IsModelComponentEnabled__* .text.SetCharacterActive__*
            .text.IsCharacterActive__* .text.SetCharacterHandlerDisabled__*
            .text.SetModelComponentCleanup__* .text.SetModelComponentCore__*
            .text.RunModelComponentCoreCallbacks__* .text.GetCharacterLocalPosition__*
            .text.SetCharacterLocalPosition__* .text.GetCharacterLocalPositionY__*
            .text.SetCharacterLocalPositionY__* .text.SetCharacterLocalRotation__* .text.shenSetRotY__*
            .text.GetCharacterLocalRotation__* .text.shenGetRotYFromNode__* .text.GetCharacterAlpha__*
            .text.SetCharacterAlpha__* .text.GetCharacterDrawDistance__* .text.SetCharacterDrawDistance__*
            .text.GetCharacterViewPosition__* .text.SetCharacterViewPosition__*
            .text.GetCharacterWorldPosition__*))
        KEEP(*/character_dc.cpp.obj(
            .text.SetCharacterWorldPosition__* .text.GetCharacterWorldRotation__* .text.charaSetWorldRot__*
            .text.GetCharacterWorldYaw__* .text.SetCharacterWorldYaw__* .text.GetCharacterNode__*
            .text.GetCharacterPositionDelta__* .text.SetCharacterPositionDelta__*
            .text.AssignCharacterChildSpacePosition__* .text.coliPositionAdd__*
            .text.AddCharacterChildSpacePosition__* .text.SetCharacterPositionDeltaApplied__*
            .text.SetCharacterScale__* .text.GetCharacterScale__* .text.SetCharacterShadowOffset__*
            .text.GetCharacterShadowOffset__* .text.SetCharacterShadowScale__*
            .text.GetCharacterShadowScale__* .text.SetCharacterShadowYaw__* .text.GetCharacterShadowYaw__*
            .text.SetCharacterType__* .text.GetCharacterType__* .text.SetCharacterShadowY__*
            .text.GetCharacterShadowY__* .text.EV_SetCharDisplay__* .text.IsOfThisVisibilityType__*))
        KEEP(*/character.cpp.obj(.text.SetCharaFlag__*))
        KEEP(*/character.cpp.obj(.text.GetCharaFlag__* .text.charaSetDisplayEnabledFlag__*))
        KEEP(*/character.cpp.obj(.text.charaIsDisplayCheckEnabled__*))
        KEEP(*/character_dc.cpp.obj(.text.charaSetVisibilityFlagTo__* .text.IsCharacterCollisionCallbackEnabled__*))
        KEEP(*/character.cpp.obj(.text.SetCharacterStoredShadowYEnabled__*))
        KEEP(*/character_dc.cpp.obj(.text.IsCharacterStoredShadowYEnabled__*))
        KEEP(*/character.cpp.obj(.text.charaToggleFlag__*))
        KEEP(*/character.cpp.obj(.text.charaCheckFlags__*))
        KEEP(*/character_dc.cpp.obj(.text.SetCharacterForceVisibleCheck__*))
        KEEP(*/character.cpp.obj(.text.charaForceVisibleCheck__*))
        KEEP(*/character_dc.cpp.obj(.text.charaAssignCoreCallback__*))
        KEEP(*/npc_package_streaming.cpp.obj(.text.mtwkAssignDrawCallback__*))
        KEEP(*/character_dc.cpp.obj(
            .text.imgmAssignUpdateCallback__* .text.charaAssignPrepareForDrawCallback__*
            .text.GetMotionCallback__* .text.GetCharacterPrepareForDrawCallback__*
            .text.DrawCharacterCoreWithLighting__* .text.ExecuteCharacterCoreWithLighting__*))
        KEEP(*/character_dc.cpp.obj(
            .text.ExecuteCharacterCoreDraw__* .text.ExecuteCharacterCollisionDraw__* .text.charaCore__*
            .text.charaCollisionDistanceChecks__* .text.ApplyCharacterNodeTransformAndScale__*
            .text.SetCharacterRadius__* .text.GetCharacterDisplayRadius__* .text.SetCharacterLayer__*
            .text.GetCharacterLayer__* .text.GetCharacterResourceOwner__* .text.SetCharacterModelName__*))
        KEEP(*/character.cpp.obj(.text.SetMirrored__*))
        KEEP(*/character_dc.cpp.obj(
            .text.charaHasMirroredFlags__* .text.GetCharacterFlags__* .text.GetControllerForNode__*
            .text.BindCharacterFacialModel__* .text.UpdateFacialMorphs__*
            .text.SetHighModelAndFaceFlagsForChara__* .text.SetUpperFacialExpression__*
            .text.SetLowerFacialExpression__* .text.SetFacialMouthExpression__*
            .text.IsCharacterFacialMouthIdle__* .text.HasCharacterFacialModel__*
            .text.IsFacialReplacementSelected__* .text.SelectCharacterFacialNode__*
            .text.StartFacialBlink__* .text.AT_SetEyeCtrl__* .text.ClearCharacterFacialModel__*
            .text.FacialDisplacement__* .text.SetCharacterEyelidPitch__* .text.DrawImageModelSelection__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_dc.cpp.obj(.text.SetCharacterClockModeNullsub__*))
        KEEP(*/date_time.cpp.obj(.text))
        KEEP(*/time_hud_draw_dc.cpp.obj(.text.*))
        KEEP(*/time_compass_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/cloth.cpp.obj(.text.mtAssignClothFlags__*))
        KEEP(*/cloth.cpp.obj(
            .text.FindCLMD__* .text.ResetClothObjects__* .text.FreeUSE_0__*
            .text.RestoreClothMeshBindings__* .text.FreeClothObjects__* .text.clmdUtil__*))
        KEEP(*/character_state_flags_dc.cpp.obj(.text.*))
        KEEP(*/cloth.cpp.obj(.text.CLMD__*))
        KEEP(*/cloth_geometry_dc.cpp.obj(
            .text.ReadClothCapsules__* .text.SetupClothBones__* .text.AllocateClothObjects__*))
        KEEP(*/cloth_geometry_dc.cpp.obj(.text.AllocateClothNodeTree__*))
        KEEP(*/cloth.cpp.obj(.text.UpdateWindReactiveNode__*))
        KEEP(*/cloth.cpp.obj(
            .text.UpdateClothNodeTree__* .text.clmdUpdateModelNode__* .text.PrepareClothForDraw__*
            .text.UpdateClothBoneCapsules__* .text.clmdComputeMinimumCapsuleRadius__*
            .text.clmdGetComponent__* .text.clmdPublishSiblingMatrices__* .text.clmdInitializeGrid__*
            .text.clmdUpdateDynamics__* .text.clmdLiftBelowAnkles__* .text.clmdOrientNormals__*
            .text.clmdCopyLinkedBindings__* .text.clmdInitializePins__*))
        KEEP(*/cloth_geometry_dc.cpp.obj(.text.*))
        KEEP(*/cloth.cpp.obj(
            .text.clmdFindColumnLinks__* .text.clmdCopyColumnLinkNormals__* .text.clmdUpdateMeshBounds__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_control.cpp.obj(.text.ResetCharacterControlModel__* .text.AllocateCCM__*))
        KEEP(*/character_control_update_dc.cpp.obj(.text.CCM_Callback__*))
        KEEP(*/character_control_ground_dc.cpp.obj(.text.*))
        KEEP(*/character_control.cpp.obj(
            .text.ccCharaColiTask_Callback__* .text.Queue_ccCharaColiTask__*
            .text.ApplyCharacterTableCollisionFlags__*))
        . = 0x3e760;   KEEP(*/character_collision_sort_dc.cpp.obj(.text.*))
        KEEP(*/character_collision_pair_dc.cpp.obj(.text))
        KEEP(*/character_control.cpp.obj(
            .text.GatherCharacterControls__* .text.ResolveCharacterCylinderOverlap__*
            .text.CheckCharacterSphereIntersection__* .text.CountCharacterSphereIntersections__*
            .text.CheckCharacterCylinderIntersection__* .text.CheckPointInCylinder__*
            .text.FindNearestCharacterCylinderPoint__*
            .text.ClearCharacterQueryPointFound__* .text.SetCharacterQueryPointFound__*
            .text.AssignCharacterControlFlags__* .text.ccmGetFlags__* .text.ccmClearFlags__*
            .text.toggleCCMflagsByAmt__* .text.ccmGetAppliedMovement__*))
        KEEP(*/event_character_control_dc.cpp.obj(.text.EV_SetCharaControllerFlags__* .text.ccmGetGroundHeight__*))
        KEEP(*/character_control.cpp.obj(
            .text.ccmGetGroundAngles__* .text.SetCharacterCollisionEnabled__*
            .text.HasCharacterControlModel__* .text.SetCharacterCollisionDimensions__*
            .text.GetCharacterCollisionRadius__* .text.GetCharacterCollisionCapsuleMargin__*
            .text.SetCharacterCollisionCapsuleMargin__* .text.ccmGetFrameDisplacement__*
            .text.ccmHasFrameDisplacement__* .text.ccmUpdateEntityFlag__*
            .text.GatherCharacterControlOwners__* .text.GetCharacterControlOwners__* .text.GetPointFound__*
            .text.CharacterControlUnusedNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/field_collision.cpp.obj(.text.ResolveFieldPartSphereVolume__*))
        KEEP(*/field_sphere_dc.cpp.obj(.text.*))
        KEEP(*/field_collision.cpp.obj(
            .text.TestFieldPartSphereRegion__* .text.FindFieldPolygonHeight__*
            .text.FindFieldPartIntersectionHeight__* .text.FindFieldPartMinimumHeight__*))
        KEEP(*/field_collision.cpp.obj(
            .text.IntersectFieldPolygonSegment__* .text.FindFieldPartEndpointIntersection__*
            .text.FindFieldPartSegmentOffsetIntersection__* .text.TestFieldPartSegment__*
            .text.FindRayIntersectionInGridWithinRadius__*))
        KEEP(*/field_collision.cpp.obj(.text.TestFieldPartSphereIntersection__* .text.SelectFieldPolygon__*))
        KEEP(*/field_collision.cpp.obj(.text.FindFieldGridCell__* .text.GatherFieldSegmentGridCells__*))
        . = 0x41d80;   KEEP(*/field_sphere_volume_grid_dc.cpp.obj(.text.*))
        KEEP(*/field_sphere_grid_dc.cpp.obj(.text.*))
        KEEP(*/field_collision.cpp.obj(
            .text.GatherFieldSphereRegionCells__* .text.GatherFieldGridCells__*
            .text.GatherFieldGridCellsUpward__*))
        KEEP(*/field_collision.cpp.obj(.text.IsPointAboveFieldPlane__*))
        KEEP(*/field_collision.cpp.obj(
            .text.SignedDistanceToFieldPlane__* .text.ProjectPointToFieldPlane__*
            .text.FieldPolygonContainsPoint__* .text.ResolveFieldPolygonSphereOverlap__*
            .text.OffsetPointFromFieldPlane__* .text.IntersectFieldPlaneAlongNormal__*
            .text.IntersectFieldPlane__* .text.GetFieldPolygonFlags__* .text.ResetFieldDataFlags__*
            .text.flddToggleFlag__*))
        KEEP(*/field_collision.cpp.obj(
            .text.flddPushIntersectionFlag__* .text.flddPushMaskFlag__* .text.flddPushMaskExcludeFlag__*
            .text.ClearFieldIntersection__* .text.StoreFieldIntersectionPlane__*
            .text.StoreFieldIntersectionPosition__* .text.RelocateFieldData__* .text.ParseFLDD__*))
        KEEP(*/field_collision.cpp.obj(.text.ParseFieldData__*))
        KEEP(*/field_collision.cpp.obj(
            .text.RemoveFieldPart__* .text.SetOccupancyForThisFieldSegment__*
            .text.flddSetPointFlagOnGrid__* .text.FindFieldDataPart__* .text.FLDD_ReadFieldData__*
            .text.FieldDataNullsub__* .text.FindFieldIntersectionHeight__*
            .text.FindFieldIntersectionHeightAbove__* .text.FindFieldMinimumHeightAbove__*
            .text.FindFieldMinimumHeightInWorld__* .text.TransformClippedPoint__*
            .text.ResolveFieldSphereVolumeInWorld__* .text.RaycastInWorldGrid__*
            .text.TestFieldSphereRegionInWorld__*))
        KEEP(*/field_collision.cpp.obj(
            .text.FindNearestRayIntersection__* .text.FindFieldSegmentOffsetInWorld__*
            .text.TestFieldWorldSegment__* .text.GlobalRayIntersectionTest__*
            .text.GlobalCapsuleIntersectionTest__* .text.IsWithinRadiusFromVector3PolyIntersectTest__*
            .text.TransformIntersectionNormal__* .text.GetFieldIntersectionNormalY__*
            .text.TransformAgainstIntersectionResult__* .text.transformIntersectionResult__*
            .text.GetFieldIntersectionNormalYaw__* .text.flddHasFoundIntersectionOfType__*
            .text.flddGetIntersectionReference__* .text.flddGetIntersectionNormal__*
            .text.flddGetIntersectionNormalAngles__* .text.flddGetCategoryRecord__*
            .text.flddHasActiveIntersection__* .text.flddIsValid__* .text.FieldQueryNullsub__*
            .text.FindFieldCategoryRecord__* .text.flddTestMapEventIntersection__*))
        KEEP(*/field_collision.cpp.obj(.text.flddQueryStairOrigin__*))
        KEEP(*/field_collision.cpp.obj(
            .text.flddQueryStairConnection__* .text.flddQueryStairRadius__*
            .text.GetFieldSoundProperties__* .text.GetFieldCameraProperties__*
            .text.flddQueryCategory6InRadius__*))
        KEEP(*/field_collision.cpp.obj(
            .text.scenFindIntersection__* .text.plymDoIntersectionTest__* .text.ToggleFlagOnFieldEntity__*))
        KEEP(*/field_collision.cpp.obj(
            .text.MoveObjectToPosFromThisScene__* .text.InitializeGeneratedFieldData__*
            .text.flddAssignGeneratedBox__* .text.flddClearAllGeneratedVolumes__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/field_collision.cpp.obj(
            .text.IsPointWithinSphere__* .text.TestFieldLineSphere__* .text.TestSegmentWithinSphere__*))
        KEEP(*/field_collision.cpp.obj(
            .text.CheckSegmentCylinder__* .text.ClipSegmentToCylinderLocal__*
            .text.TestPointInOrientedCylinder__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/legacy_sprite.cpp.obj(.text.GetCommonIconRect__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/field_depth_dc.cpp.obj(
            .text.FreeMapFieldDepthSlot__* .text.InitializeMapFieldDepthSlots__*
            .text.SetMapFieldDepthSpheres__* .text.GetMapFieldDepthSpheres__*
            .text.SetMapFieldDepthSphereCount__* .text.GetMapFieldDepthSphereCount__*
            .text.SetMapFieldDepthWalls__* .text.GetMapFieldDepthWalls__*
            .text.SetMapFieldDepthCameraWalls__* .text.GetMapFieldDepthCameraWalls__*
            .text.SetMapFieldDepthWallCount__* .text.GetMapFieldDepthWallCount__*
            .text.SetMapFieldDepthCameraWallCount__* .text.GetMapFieldDepthCameraWallCount__*
            .text.camCtrlBuildYawDepthTransform__* .text.camCtrlSubmitFieldDepth__*
            .text.PublishFieldDepthSphereSpan__* .text.camCtrlIsModelDepthVisible__*
            .text.camCtrlCheckDepthBufferPosition__* .text.camCtrlCheckWorldDepthPosition__*
            .text.camCtrlCheckPosition__* .text.camCtrlIsViewPointDepthVisible__*
            .text.SetMapFieldDepthSlotEnabled__* .text.GetMapFieldDepthSlotEnabled__*
            .text.SetAllMapFieldDepthSlotsEnabled__* .text.SetMapFieldDepthCells__*
            .text.GetMapFieldDepthCells__* .text.SetMapFieldDepthCellCount__*
            .text.GetMapFieldDepthCellCount__* .text.SetFieldDepthPointCount__*
            .text.GetFieldDepthPointCount__* .text.PublishFieldDepthWall__*))
        . = 0x46760;   KEEP(*/field_depth_dc.cpp.obj(.text.GetFieldDepthTransform__* .text.GetFieldDepthModelTransform__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/scenario_control_dc.cpp.obj(.text.DebugMenuInputBlockedNullsub__*))
        KEEP(*/navigation_map.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_dc.cpp.obj(.text.GetFixedShadowMesh__*))
        KEEP(*/field_collision.cpp.obj(.text.DrawFixedShadowMesh__* .text.FieldDebugNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/directory_cache.cpp.obj(.text.InitializeDirectoryCache__*))
        KEEP(*/directory_cache.cpp.obj(.text.ResetDirectoryCache__* .text.FreeDIRE__*))
        KEEP(*/directory_cache.cpp.obj(.text.AllocateDIRE__* .text.LoadDiscDirectory__*))
        KEEP(*/directory_cache.cpp.obj(.text.GetCachedDiscDirectory__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/system_modules_dc.cpp.obj(.text.DiscChangeModule__* .text.DiscChangeInitTask__*))
        KEEP(*/system_modules_dc.cpp.obj(
            .text.SetDiscChangeActive__* .text.DiscChangeWaitTask__* .text.DiscChangeTrayTask__*
            .text.DiscChangeCheckTask__* .text.DiscChangeVerifyTask__* .text.DiscChangeCompleteTask__*
            .text.LoadDiscChangeTextures__* .text.SetDiscChangeState__* .text.DrawDiscChangeDigit__*
            .text.DrawDiscChangeScreen__* .text.DiscChangeDrawTask__*))
        KEEP(*/legacy_hud_text.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/door_control_dc.cpp.obj(
            .text.LoadDoorTable__* .text.SetQeDoorSceneState__* .text.drInitEnter_Enqueue__*
            .text.doorFindEntryTransform__* .text.IsDoorSecondaryNodeEnabled__*
            .text.SetDoorSubjectEnabled__* .text.IsDoorSubjectEnabled__* .text.HasDoorEntry__*
            .text.GetNearbyDoorForNpc__* .text.drIsDoorButtonAvailable__*
            .text.IsDoorAvailableForNpcRoute__* .text.ComputeDoorIngress__* .text.ComputeDoorEgress__*
            .text.ClaimDoor__* .text.ReleaseDoor__* .text.ReleaseActiveDoorClaims__* .text.drBeginEntry__*
            .text.BeginDoorAnimation__Q27shenmue2s2lUll .text.BeginDoorAnimation__Q27shenmue2s2lUllff
            .text.doorTriggerTransition__* .text.doorPlayRigidMotionRange__* .text.doorPlayRigidMotion__*
            .text.doorLoopRigidMotion__* .text.SetDoorSubjectCallback__* .text.GetDoorSubjectCallback__*
            .text.SetDoorAreaCleanupCallback__* .text.ExecuteCleanupFuncForAreaWithCachedScene__*
            .text.ExecuteDoorAreaCleanup__*))
        KEEP(*/door_state_dc.cpp.obj(.text.drGetCurrentAuthorId__* .text.SetDoorQueuedAuthor__*))
        KEEP(*/door_control_dc.cpp.obj(
            .text.GetNpcDoorAnimation__* .text.drGetAnswerSide__* .text.GetDoorDefinitionTable__*
            .text.FindDoorSecondaryName__* .text.GetDataForCurrentMapAndScene__* .text.GetDoorAreaFlags__*
            .text.GetDoorOpeningState__* .text.IsDoorOpeningAllowed__* .text.GetDoorInteractionAction__*
            .text.GetDoorExitSide__* .text.GetDoorAnswerFlag__* .text.UnlinkDoorEntry__*
            .text.UnlinkExcludedDoors__* .text.FindDoorNameByNumber__* .text.SetDoorEntrySortKey__*
            .text.DoorAdmission_Callback__*))
        KEEP(*/door_control_dc.cpp.obj(
            .text.FindDoorEntry__* .text.FindDoorByAuthor__* .text.SetDoorSecondaryNodeEnabled__*
            .text.SetDoorAuthorSecondaryNodes__* .text.SetDoorNodeHierarchyHidden__*
            .text.ApplyDoorSceneStateToSiblings__* .text.ApplyDoorSceneState__*
            .text.DrawDoorMotionNodes__* .text.PublishDoorMotionNodes__* .text.CountDoorNearbyCharacter__*
            .text.DoorTask_Callback__* .text.CancelDoorEntry__* .text.drRunEntryScripts__*
            .text.ResetDoorCameraState__*))
        KEEP(*/door_control_dc.cpp.obj(
            .text.camCtrlSwitchToEventCam__* .text.RestoreDoorCameraState__*
            .text.camCtrlApplyNextAndTargetPos__* .text.ManageDoorEntryAlpha__* .text.drTryDoor__*
            .text.GetDoorWalkMotionStart__* .text.drWalkThroughDoor__* .text.drKnockOnDoor__*
            .text.drSetAnswerMotion__* .text.drOccupantAnswers__* .text.drFinishEntry__*
            .text.drPlayAnswerDialogue__* .text.drUpdateEntry__* .text.SetDoorRouteCondition__*
            .text.SetDoorRequiredEntry__*))
        KEEP(*/door_control_dc.cpp.obj(SORT_BY_NAME(.text.EmitDoorMotionSound__*)))
        KEEP(*/door_control_dc.cpp.obj(.text.GetDoorLeafAnimation__* .text.DoorTransitionNullsub__*))
        KEEP(*/door_control_dc.cpp.obj(
            .text.DoorMapEventNullsub__* .text.GetDoorAuthorName__* .text.SetDoorScreenFade__*
            .text.UpdateDoorAuthorController__* .text.IsDoorAuthorActive__* .text.EnterDoorSubscene__*
            .text.LeaveDoorSubscene__* .text.LoadDoorAuthor__* .text.RestoreDoorAuthor__*))
        KEEP(*/door_control_dc.cpp.obj(
            .text.UpdateDoorDestinationController__* .text.IsDoorTransitionActive__*
            .text.SetupDoorAreaCallbacks__* .text.DoorSceneCleanup__* .text.authLoadCurrentQueued__*
            .text.RestoreDoorAreaCallbacks__* .text.AdvanceDoorMotion__* .text.FinishDoorAuthorLeaf__*
            .text.LoadDoorNumberModels__* .text.CompleteDoorPlayerPlacement__*
            .text.CompleteAutomaticDoorPlayerPlacement__* .text.GetDoorNumber__*
            .text.UpdateDoorNumberModels__* .text.TransformDoorPropNode__* .text.TransformPropObject__*
            .text.RefreshDoorSceneStateForCurrentStep__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/weather_list_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/dynamic_tracks.cpp.obj(.text))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.MoveDropParticle__* .text.InitializeDropParticle__* .text.MoveCompactDropParticle__*
            .text.InitializeCompactDropParticle__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.DropParticleControlCallback__* .text.ResetDropParticleAdmission__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.InitializeDropParticles__* .text.ReleaseDropParticles__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.SetSmokePosition__* .text.SetSmokeParameter__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/s2/particle_effects.cpp.obj(.text.InitEffectPoints__* .text.FreeParticleEffect__*))
        . = 0x51160;   KEEP(*/s2/particle_effects.cpp.obj(
            .text.ResumeParticleEffect__* .text.SuspendParticleEffect__*
            .text.GetParticleEffectVisibility__* .text.SetParticleEffectPosition__*
            .text.SetParticleEffectVelocity__* .text.SetParticleEffectBirthRate__*
            .text.SetParticleEffectUniformSize__* .text.SetParticleEffectSize__*
            .text.SetParticleEffectColour__* .text.SetParticleEffectInitialScale__*
            .text.TranslateParticleEffectParticles__* .text.SetSmokeEffectFalloff__*
            .text.SetSmokeEffectFadeFactor__* .text.SetSmokeEffectPhaseRate__*
            .text.SetSmokeEffectFalloffCurve__* .text.FadeSmoke__* .text.GrowSmoke__*
            .text.InitializeSmoke__* .text.SmokeControlCallback__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.SetStationarySmokeAlpha__* .text.MoveStationarySmoke__*
            .text.InitializeStationarySmoke__* .text.StationarySmokeControlCallback__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.FadeRadialSmoke__* .text.MoveRadialSmoke__* .text.InitializeRadialSmoke__*
            .text.RadialSmokeControlCallback__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.SetSmokeEffectRadialMotion__* .text.SetSmokeEffectSpread__* .text.FadeSpreadingSmoke__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.GrowSpreadingSmoke__* .text.InitializeSpreadingSmoke__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.SpreadingSmokeControlCallback__* .text.FadeWideSmoke__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.GrowWideSmoke__* .text.InitializeWideSmoke__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.WideSmokeControlCallback__* .text.CreateSmokeEffect__* .text.ConfigureSmokeEffect__*
            .text.SetShipSprayAnchorPosition__* .text.SetShipSprayAnchorRotation__*
            .text.ReleaseShipSprayNodes__* .text.ResumeShipSprayNodes__* .text.SuspendShipSprayNodes__*
            .text.SetShipSprayNodeColour__* .text.SetShipSprayBirthRate__* .text.SetShipSpraySize__*
            .text.SetShipSprayFadeDrift__* .text.SetShipSpraySpread__* .text.SetShipSprayNodePosition__*
            .text.SetShipSprayNodeVelocity__* .text.InitializeShipSprayAnchor__*
            .text.SetShipSprayParameters__* .text.MoveShipSprayParticle__*
            .text.InitializeShipSprayParticle__* .text.UpdateShipSprayEmitter__*
            .text.CreateShipSprayEmitters__* .text.SetFirePalette__* .text.SetFireFalloffScalar__*
            .text.SetFireFalloff__* .text.SetFireAlpha__* .text.SetFireCameraOffset__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.AttachFireEffect__* .text.SetFirePosition__* .text.SetFireInstanceAlpha__*
            .text.SetFireInstanceCameraOffset__* .text.AttachFireInstance__* .text.SetFireInstanceSize__*
            .text.UpdateFireOwner__* .text.FireControlCallback__* .text.CreateFireEffect__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.SetSplashEffectFloor__* .text.MoveSplashParticle__* .text.MoveShrinkingSplashParticle__*
            .text.MoveWideSplashParticle__* .text.InitializeSplashParticle__*
            .text.InitializeShrinkingSplashParticle__* .text.InitializeRadialSplashParticle__*
            .text.InitializeWideSplashParticle__* .text.SplashControlCallback__*
            .text.CreateSplashEffect__* .text.UpdateSakuraParticleTuning__* .text.SakuraControlCallback__*
            .text.SettleSakuraParticle__* .text.MoveSakuraParticle__* .text.InitializeSakuraParticle__*
            .text.CreateSakuraEffect__*))
        . = 0x56d60;   KEEP(*/s2/particle_effects.cpp.obj(
            .text.InitializeSakuraEffects__* .text.SakuraWindCallback__* .text.StartSakuraScene__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.MoveFallingParticle__* .text.InitializeFallingParticle__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.MoveDriftingParticle__* .text.InitializeDriftingParticle__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.SampleFallingParticleCurve__* .text.MoveCurvedParticle__*
            .text.InitializeCurvedParticle__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.MoveVortexParticle__* .text.InitializeVortexParticle__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.MoveLitFallingParticle__* .text.InitializeLitFallingParticle__*
            .text.SetFallingParticleFloor__* .text.CreateFallingParticleEffect__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.MoveShipSprayEmitterParticle__* .text.InitializeShipSprayEmitterParticle__*
            .text.ShipSprayControlCallback__* .text.ResetShipSprayParameters__* .text.InitializeShipSpray__*
            .text.AssignShipSprayPosition__* .text.AssignShipSprayLocalPosition__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.AssignShipSprayYaw__* .text.SetShipSprayFadeRate__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.Hiki_Callback__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.ResetHikiTaskData__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.HIKI_Enqueue__*))
        . = 0x587a0;   KEEP(*/s2/particle_effects.cpp.obj(
            .text.AssignHikiPosition__* .text.AssignHikiLocalPosition__* .text.AssignHikiRotation__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.AssignHikiYaw__*))
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.MoveDakuSprayParticle__* .text.InitializeDakuParticle__*
            .text.InitializeDakuSprayParticle0__* .text.InitializeDakuSprayParticle1__* .text.InitializeDakuSprayParticle2__*))
        . = 0x58960;   KEEP(*/s2/particle_effects.cpp.obj(
            .text.DakuSprayControlCallback__* .text.ResetDakuSpray__* .text.InitializeDakuSpray__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.SetDakuSprayPosition__* .text.SetDakuSpraySize__*))
        KEEP(*/s2/particle_effects.cpp.obj(.text.SetDakuSprayColour__*))
        KEEP(*/hiki_model.cpp.obj(
            .text.RelocateHikiModel__* .text.ResetHikiTextures__* .text.InitializeHikiTextureCoordinates__*))
        KEEP(*/shadow_dc.cpp.obj(.text.InitializeHikiWaveHeights__*))
        KEEP(*/hiki_model.cpp.obj(.text.ApplyHikiTexture__*))
        KEEP(*/hiki_model.cpp.obj(.text.ScrollHikiTexture__*))
        . = 0x594e0;   KEEP(*/hiki_model.cpp.obj(
            .text.HikiOpacity__* .text.ParseHikiData__* .text.SetHikiDiffuseMask__*))
        KEEP(*/platform/dc/terrain_channel.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/s2/particle_effects.cpp.obj(
            .text.InitEffectControlTaskData__* .text.EF_Callback_EffectCtrl_Enqueue__*
            .text.EF_Callback_EffectCtrl_Dequeue__* .text.IsEffectControlTaskActive__*
            .text.QueueParticleEmitterDraws__* .text.EffectControlCallback__*
            .text.AllocateParticleEffectSlot__* .text.ClearEffectRegistry__* .text.StartEffectRegistry__*
            .text.SuspendEffectRegistry__* .text.CacheCurrentParticleEffects__*
            .text.AreParticleEffectsSuspended__* .text.AssignParticleEmitterReferences__*
            .text.AssignParticleEmitterTransform__* .text.SetParticleChannelTextureFromPack__*))
        KEEP(*/elevator.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/event_vector_dc.cpp.obj(.text.TestCharaPositionWithinRange__* .text.ComputeAngle__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/event_character_transform_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/event_character_control_dc.cpp.obj(
            .text.SetScenarioCharacterRadius__* .text.SetScenarioCharacterFlag40__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pak_dc.cpp.obj(.text.EV_pakUtils__*))
        KEEP(*/event_reflector_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/event_character_draw_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/event_vector_dc.cpp.obj(
            .text.GetRandomNumberInRange__* .text.shenGetRandomInt32__* .text.scenApplyTransRot__*
            .text.TransformScenarioDirection__* .text.ComputeVectorAlignmentRotation__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player_readiness_dc.cpp.obj(.text))
        KEEP(*/shadow_dc.cpp.obj(.text.UpdateFloatingSurfaceNode__* .text.UpdateFloatingSurfaceModels__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/event_character_state_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/s2/fog.cpp.obj(
            .text.FogFindChunk__* .text.ApplyFogDefinition__* .text.LoadFogDefinition__*
            .text.filmCheckFadeTrackColour__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_EV_GetScreenFilmIsNotShowing))
        KEEP(*/s2/fog.cpp.obj(
            .text.SetScreenFilmFade__* .text.EV_SetCinemaBarVisibility__* .text.dbgPrintEventMessage__*
            .text.ctrlStopSubtitles__* .text.EV_scenQueueLoad__*))
        KEEP(*/event_character_control_dc.cpp.obj(.text.GetCurrentControlInput__*))
        KEEP(*/input_dc.cpp.obj(.text.EVT_GetControllerInput__* .text.GetControllerEventWork__*))
        KEEP(*/s2/fog.cpp.obj(.text.dynaReadEvaluate__*))
        KEEP(*/map_load_dc.cpp.obj(.text.SetMapModelSlotTransform__*))
        KEEP(*/s2/fog.cpp.obj(.text.SetPropSlotTransform__* .text.scenProjectToScreen__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_FindChunkInCurrentMapInfo))
        KEEP(*/map_chunk.cpp.obj(.text.GetNativeChunkSizeField__*))
        KEEP(*/event_package_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_dialogue.cpp.obj(
            .text.vfSetMoveInstructionConfiguration__* .text.vfApplyStoredMoveInstructionConfiguration__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_clip_dc.cpp.obj(.text.EV_wthrApplyRainGroups__* .text.ConfigureWeatherVolume__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_SetWeatherInstruction))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/weather_clip_dc.cpp.obj(.text.AllocateSCNW__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/event_overlay.cpp.obj(.text.QueueAreaEventEntry__* .text.Startup_EventBase_Callback__*))
        KEEP(*/file_loader_dc.cpp.obj(.text.GetAreaTableEntry__*))
        KEEP(*/event_overlay.cpp.obj(
            .text.Queue_EI_Startup_EventFade1__* .text.EI_Startup_EventFade1_Callback__*
            .text.EI_Startup_EventFade2_Callback__* .text.EI_Startup_BeginEventFade__*))
        KEEP(*/event_overlay.cpp.obj(.text.InitMapAndCharaFlags__* .text.QueueImmediateNextFadeTask__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/easy_option_state_dc.cpp.obj(
            .text.SetNewEasyOptionState__* .text.IsEasyOptionActive__* .text.InitEasyOptionTaskCallback__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.LoadEasyOptionLabels__*))
        . = 0x5ffe0;   KEEP(*/easy_option_state_dc.cpp.obj(.text.EasyOptionTaskCallback__* .text.IsEasyOptionLoadBusy__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.AbortEasyOptionState__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.DrawEasyOptionMenu__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.DrawEasyOptionArrow__*))
        . = 0x60620;   KEEP(*/easy_option_state_dc.cpp.obj(.text.ReloadEasyOptionTextures__* .text.RefreshEasyOptionDescriptions__*))
        . = 0x607e0;   KEEP(*/easy_option_state_dc.cpp.obj(.text.UpdateEasyOptionSelectionInput__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.ReleaseEasyOptionTextures__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.ReleaseEasyOptionLabels__*))
        KEEP(*/easy_option_state_dc.cpp.obj(
            .text.ReleaseEasyOptionDescriptions__* .text.RefreshEasyOptionDialogueCaption__*
            .text.ReadEasyOptionConfiguration__* .text.ApplyEasyOptionConfiguration__*
            .text.IsEasyOptionCaptionSelected__* .text.DrawEasyOptionBox__*
            .text.DrawEasyOptionDescriptions__* .text.DrawEasyOptionDescriptionText__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.DrawEasyOptionCaption__*))
        . = 0x60e60;   KEEP(*/easy_option_state_dc.cpp.obj(.text.DrawEasyOptionFrame__* .text.DrawEasyOptionTextSprite__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/face_controller_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/character_control.cpp.obj(.text.mtSetupModelFigurePose__*))
        KEEP(*/blur_figure_pose.cpp.obj(.text.*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/file_loader_dc.cpp.obj(.text.GetDiscErrorStatus__* .text.CheckInsertedDisc__*))
        KEEP(*/file_loader_dc.cpp.obj(.text.SetDiscTrayCheckDisabled__* .text.GetDiscDriveStatus__*))
        KEEP(*/file_loader_dc.cpp.obj(
            .text.ResetDiscAndExit__* .text.CheckDiscTray__* .text.InitializeDiscFileSystem__*
            .text.RestartDiscFileSystem__* .text.CloseAllFiles__* .text.IsAnyDiscFileReading__*
            .text.IsDiscWorkHandleBusy__* .text.ShowDataReadError__*))
        KEEP(*/disc.cpp.obj(.text.WaitForDiscCommand__* .text.WaitForDiscFileReads__*))
        KEEP(*/file_loader_dc.cpp.obj(.text.CopyMemoryFileData__*))
        KEEP(*/disc.cpp.obj(.text.RequestDiscRead__*))
        KEEP(*/directory_cache.cpp.obj(.text.*))
        KEEP(*/file_loader_dc.cpp.obj(
            .text.SelectDiscDirectoryChange__* .text.SelectDiscDirectoryDefault__*
            .text.SelectDiscDirectory__* .text.GetDiscFileLocationName__* .text.GetDiscFileLocationSize__*
            .text.ReleaseDiscFileLocation__* .text.NormalizeDiscFilename__* .text.FindDiscFileLocation__*))
        KEEP(*/disc.cpp.obj(.text.ProcessDiscFileReads__*))
        KEEP(*/disc.cpp.obj(.text.*))
        KEEP(*/file_loader_dc.cpp.obj(
            .text.OpenFileFromLocation__* .text.OpenFile__* .text.CopyFileToHLibMemory__*
            .text.FileStatAndProcessIfExists__* .text.IsFileReadIdle__* .text.SeekFile__*
            .text.GetFilePosition__* .text.GetFileSize__* .text.shenOpenFile__* .text.shenFileExists__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/file_loader_dc.cpp.obj(.text.ResetSceneArchiveFileHandles__*))
        KEEP(*/disc_number_dc.cpp.obj(.text))
        KEEP(*/scene_path.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/object_xforms.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.EV_GetShenmueFlag__* .text.EV_stepSetFlags__* .text.stepScheduleFlagCallback__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.GetShenmueFlag__* .text.GetFlagWeatherFailure__*
            .text.shenGetMinutesUntilNextFrameMinute__* .text.ScenarioConversationResultNullsub__*
            .text.IsCurrentTimeRange__*))
        KEEP(*/scenario_flags.cpp.obj(.text.stepUpdateFlagUtil__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.AllocateFlagWork__* .text.stepEvaluateFlagStepRange__* .text.PrintFlagDefinition__*
            .text.GetInitialFlagValue__* .text.GetFlagName__* .text.GetFlagDescriptorValue__*))
        KEEP(*/scenario_flags.cpp.obj(
            .text.FindFlagDefinition__* .text.stepGetFlagCommands__* .text.stepExecuteExtendedCommand__*
            .text.stepSelectSleepSchedule__*))
        KEEP(*/flag_sequence_dc.cpp.obj(.text.shenGetSleepScheduleFlag__*))
        KEEP(*/scenario_flags.cpp.obj(
            .text.stepFindSleepSchedule__* .text.stepSetDefaultStats__* .text.stepRandomizeStats__*
            .text.stepUpdateClockHold__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.InitializeFlagWeatherMode__* .text.shenScheduleFlagCallback__*
            .text.npcSetCycleTimeLimitExpiry__* .text.Queue_FLAG_CheckTask__Q27shenmue2s2v
            .text.Queue_FLAG_CheckTask__Q27shenmue2s2Ul .text.flagInitContext__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.flagFindContextData__* .text.shenUpdatePlayerDataFlags__* .text.shenUpdateFlagTargets__*
            .text.FLAG_CheckTask_Callback__* .text.shenUpdateFlagEvaluation__* .text.flagAddCandidate__*
            .text.flagRegisterCandidate__* .text.scenEvaluateCurrentSequence__*
            .text.shenEvaluateFlagFor__* .text.shenRestartPlayerDataFlagEvaluation__*
            .text.shenEvaluateFlagContexts__* .text.shenEvaluatePlayerDataFlag__*
            .text.flagRewindPlayerData__* .text.shenEvaluateFlag__* .text.SetHelpIconTopic__*))
        KEEP(*/flag.cpp.obj(.text.GetLoadingPhaseFlags__* .text.SetLoadingPhaseFlags__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.IsWithinLocationScreenSpace__* .text.flddCheckCharaIntersection__* .text.DoAngleCheck__*
            .text.flagSetLocationToChara__* .text.shenCheckCloseAndFacing__*
            .text.ryoIsCurrentScenarioFlagSatisfied__* .text.ryoCheckInRangeForFlag__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.flagIsPlayerNearPoint__* .text.shenFindFlagTarget__* .text.shenSetFreeQuestInactive__*
            .text.LockFlagPlayerControl__* .text.shenIsCurfewSceneChange__* .text.shenMoveToFreeQuest__*
            .text.FlagBranch__* .text.FlagRecordLength__*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.shenLoadScene2__* .text.shenLoadScene__* .text.flagResetNpcLoad__* .text.SwapFlagWords__*
            .text.ResetFlagWorkFromDescriptor__* .text.AssignEventPrintPointers__*
            .text.UpdateDebugMenuSelection__* .text.PrintFlagHundredths__*))
        KEEP(*/flag.cpp.obj(.text.*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .text.SetSystemManageSource__* .text.CtrlSystemManage_Callback__* .text.initCtrlSystemManage__*
            .text.flagDrawDebugScreenRect__* .text.flagTransformCharaOffset__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/s2/fog.cpp.obj(.text.PublishFogParameters__*))
        KEEP(*/s2/fog.cpp.obj(
            .text.ClearFogParameters__* .text.QueueFogPublication__* .text.QueueFogClear__*
            .text.SetFogRange__*))
        KEEP(*/platform/dc/fog.cpp.obj(.text))
        KEEP(*/s2/fog.cpp.obj(
            .text.ResetFogState__* .text.SetupDefaultFogParams__* .text.UnpackFogColour__*
            .text.SetFogRed__* .text.GetFogRed__* .text.SetFogGreen__* .text.GetFogGreen__*
            .text.SetFogBlue__* .text.GetFogBlue__* .text.SetFogDistance__* .text.GetFogColour__*
            .text.ReinitFogTasks__* .text.GetFogEnabled__* .text.UpdateFogParameters__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/scenario_control_dc.cpp.obj(.text.ResetScenarioGlobals__* .text.InitializeScenarioEventContext__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.LoadSystemTalk__* .text.ResetScenarioCharacterFacialClip__*
            .text.FinishScenarioSubtitles__* .text.scenUpdateFreeTalkRuntime__*
            .text.FreeTalkCharacterUpdateNullsub__* .text.FreeTalkCharacterCleanup__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.ResolveScenarioParticipant__* .text.CollectScenarioCandidateMesh__*
            .text.CollectScenarioCandidateMeshIndex__* .text.AllocateScenarioFreeTalkCharacter__*
            .text.AttachScenarioFreeTalkCharacter__* .text.FindScenarioConversationRoot__*
            .text.IsScenarioFollowPromptAvailable__* .text.GetScenarioPersistentScratch__*
            .text.SetNewScenarioTask__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.PauseScenarioLineClock__* .text.GetScenarioCharacterAdmissionNames__*
            .text.srchGetScenarioAdmissionPositions__* .text.GetActiveFreeTalkCharacter__*
            .text.HasActiveFreeTalkCharacter__* .text.GetActiveScenarioCharacter__*
            .text.IsScenarioCharacterForcedVisible__* .text.scenIsRecordRunning__*
            .text.ScenarioCharacterIsRyo__* .text.ResolveScenarioTalkCharacter__*
            .text.IsSystemScenarioRecordName__* .text.GetScenarioTalkCompletedCount__*
            .text.SetScenarioTalkCompletedCount__* .text.GetScenarioTalkActivationCount__*
            .text.SetScenarioTalkActivationCount__* .text.TickScenarioFlagNotification__*
            .text.GetScenarioFlagNotificationShown__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.NotifyScenarioMemoFlag__*))
        KEEP(*/scenario_flags.cpp.obj(.text.GetInternalFlag__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.ClearOrSetShenmueFlags__* .text.GetScenarioScratchFlag__*))
        KEEP(*/scenario_flags.cpp.obj(.text.GetStoryFlag__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.SetStoryFlag__*))
        KEEP(*/scenario_flags.cpp.obj(.text.GetScenarioByteStat__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.SetScenarioByteStat__* .text.GetScenarioFreeTalkParticipants__*))
        KEEP(*/scenario_flags.cpp.obj(.text.*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.StartScenarioFreeTalkRecord__* .text.StopScenarioFreeTalkRecord__*
            .text.InitiateCleanupForSceneChara__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.ResetScenarioFreeTalkResumeFlags__* .text.FindScenarioFreeTalkCharacter__*
            .text.ReadFreeTalk__* .text.scenUpdateFreeTalkInteraction__* .text.GetScenarioSearchPosition__*
            .text.IsScenarioNpcFollowingPlayer__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.srchEvaluateSearchTarget__* .text.scenActivateCandidate__*
            .text.EvaluateScenarioSearchGeometry__* .text.InterruptScenarioFreeTalkRecord__* .text.IsScenarioActiveRecordIdle__*
            .text.QueueScenarioRecordAction__* .text.ReadScenarioAcknowledgement__*
            .text.FlushScenarioActionQueue__* .text.GetScenarioFlagBanks__*
            .text.CanActivateScenarioCandidate__* .text.EndScenarioConversation__* .text.IsScenarioBusy__*
            .text.HasScenarioCharacterControl__* .text.HasScenarioRequestedRoot__*
            .text.IsScenarioBusyForMainIcon__* .text.scenCheckActiveRecordBusy__*))   KEEP(*/scenario_control_dc.cpp.obj(
            .text.scenUpdateCandidateAvailability__* .text.ExpandFreeTalkRecord__*
            .text.IsActiveScenarioCameraSuppressed__* .text.VisitScntBranch__*
            .text.ResetScntBranchHistory__* .text.AdvanceScenarioCharacterCommandStream__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.scenBuildDialogueCues__* .text.BuildScenarioLipSequence__* .text.FindScenarioIndexedSection__*
            .text.CanSkipScenarioLine__* .text.AreScenarioParticipantsPresent__* .text.BeginScenarioTalkSession__*
            .text.EndScenarioTalkSession__* .text.scenExecuteRecord__* .text.scenSelectRecordStart__*
            .text.scenExecuteLineOpcode__* .text.scenExecuteStreamOpcode__* .text.SettleScenarioPromptFacing__*
            .text.scenExecuteChoiceOpcode__* .text.scenExecuteControlOpcode__* .text.scenStepRecordProgram__*
            .text.CaptureScenarioTalkInput__* .text.ReleaseScenarioTalkInput__* .text.IsScenarioTalkInputCaptured__*
            .text.RequestScenarioCameraRestore__* .text.ConsumeScenarioCameraRestoreRequest__*
            .text.BeginScenarioPlayerPresentation__* .text.EndScenarioPlayerPresentation__*
            .text.ApplyScenarioFaceLook__* .text.MapScenarioOperandKind__* .text.UpdateGameplayFlags__*
            .text.RestoreScenarioGameplayFlags__* .text.SaveScenarioGameplayFlags__* .text.ResolveScntGameDataOperand__*
            .text.AssignScntGameDataOperand__* .text.ResolveScenarioValue__* .text.AssignScenarioValue__*
            .text.EV_GetPlayerFlag__* .text.EV_SetPlayerFlag__* .text.DecodeScntExpression__*
            .text.GetScenarioActorTypeName__* .text.ResetScenarioInteractionState__*
            .text.scenProcessCharacterActionQueue__* .text.FaceScenarioParticipantsForward__*
            .text.QueueScenarioParticipantTurn__* .text.TurnScenarioParticipantToward__*
            .text.ReleaseScenarioParticipantLook__* .text.LookAtScenarioRecordLocation__*
            .text.SetScenarioPlayerLookTarget__* .text.RequestScenarioLookRelease__* .text.EndScenarioLocationLook__*
            .text.SetScenarioLetterMotion__* .text.AcknowledgeScenarioPlayer__* .text.AcknowledgeScenarioLookRelease__*
            .text.RetireScenarioTalkParticipants__* .text.SelectScenarioActionParticipants__*
            .text.TurnScenarioPlayerTowardSpeaker__* .text.CaptureScenarioSpeakerPose__* .text.SolveRyoMatrix__*
            .text.SpawnMoveScroll__* .text.SetModePerCurrentStep__*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.scenIsInArea__* .text.ResolveCurrentMapOperand__* .text.GetMapOperandName__*
            .text.FindMapRegionName__* .text.RebuildScenarioEventObjectMapNames__*
            .text.scenFindMapRegionName__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.GetVertexBufferUsedBytes__* .text.PrintSupportMetric__* .text.DisplaySystemMetrics__*
            .text.ResetGameSysActivity__* .text.SetGameSysActivityFlag__* .text.ClearGameSysActivityFlag__*
            .text.GetGameSysActivityFlag__* .text.SetScenarioTransientState__*
            .text.GetScenarioTransientState__* .text.UpdateGameSysActivity__*
            .text.InitializeGameInputSuppression__* .text.UpdateGameInputSuppression__*
            .text.SuppressGameInput__*))
        KEEP(*/game_system_dc.cpp.obj(.text.*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.GameSys__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/scenario_control_dc.cpp.obj(.text.GameSysNullsub__*))
        KEEP(*/hand_pose.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/handcuffs.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/hand_staging_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/hand_state_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/arcade_rankings_dc.cpp.obj(.text.ResetHangOnRankings__* .text.HangOnVblankNullsub__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.GameHangOnModuleCallback__*))
        KEEP(*/arcade_rankings_dc.cpp.obj(.text.ResetSpaceHarrierRankings__* .text.HarrierVblankNullsub__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.GameSpaceHarrierModuleCallback__*))
        FILL(0);
        . = 0x7bd60;
        FILL(0x09000900);
        KEEP(*/help.cpp.obj(.text.HP_SetUpHelpIcon__* .text.InitializeHelpPanel__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.SetHelpIconState__*))
        KEEP(*/help.cpp.obj(.text.EV_EventSetUpHelpIcon_0__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.helpGetCurrentIconIdx__*))
        KEEP(*/help.cpp.obj(.text.GetHelpIconEnabled__*))
        KEEP(*/help.cpp.obj(.text.PrepareHelpWindow__* .text.FindHelpLocationLabel__* .text.HelpPanelCallback__*))
        KEEP(*/help.cpp.obj(.text.DrawNativeHelpPanel__*))
        KEEP(*/help.cpp.obj(.text.DrawHelpFrame__* .text.DrawHelpButton__* .text.FormatNativeHelpText__*))
        KEEP(*/help.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/model_image_component_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.FindInventorySlot__* .text.UpdateItemStateFlags__* .text.GetItemStateFlags__*
            .text.ResetItemStateFlags__* .text.GetInventoryItemId__* .text.AddInventoryItem__*
            .text.RemoveInventoryItem__* .text.GetItemState__* .text.GetInventoryItemIcon__*
            .text.GetInventoryItemIconById__* .text.GetInventoryItemLabelByIndex__* .text.shenGetAmtOf__*
            .text.GetInventoryItemModelByIndex__* .text.GetInventoryItemModel__*
            .text.GetInventoryItemDistances__* .text.CountOwnedInventoryItems__* .text.hasItemRegistered__*
            .text.GetInventoryItemFlags__* .text.GetItemEffectIcon__* .text.ImportInheritedInventory__*
            .text.ImportCapsuleStock__* .text.RegisterItems__* .text.InitializeInventoryStock__*
            .text.GetMaxItemsForItemType__* .text.SetItemSelectorDelayedResult__*
            .text.GetItemSelectorDelayedResult__* .text.SetItemSelectorPhase__*
            .text.GetItemSelectorTemporaryStatus__* .text.SetItemSelectorTemporaryStatus__*
            .text.BufferItemSelectorInput__* .text.MarkItemSelectorPlayerMoved__*
            .text.InitializeItemSelectorWindow__* .text.CaptureItemSelectorContext__*
            .text.RestoreItemSelectorContext__* .text.GetItemSelectorSelectedItem__*
            .text.RefreshItemSelectorInventory__*))
        . = 0x80e60;   KEEP(*/ui_legacy_icons.cpp.obj(.text.icsToggleIconState__* .text.GetCurrentItemSelectState__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.IsModeBitActive__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.ConsumeItemMenuRequest__* .text.RefreshItemSelectorSelection__*
            .text.ClampItemSelectorSelection__* .text.QueueItemEffectIconTask__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.GiveItemOf__* .text.ToggleItemEffect__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CtrlItemEffectIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.ItemEffectRender_Callback__* .text.CloseItemEffect__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.ApplyItemSelectorDelayedResult__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.DrawItemSelectorLowerActions__* .text.RenderLegacyItemSelector__*))
        KEEP(*/legacy_sprite.cpp.obj(
            .text.GetRoundedItemWindowShape__* .text.GetStraightItemWindowShape__*
            .text.DrawLegacyWindowHorizontal__* .text.DrawLegacyWindowEdges__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.DrawLegacyWindowTiles__* .text.DrawLegacyWindowBackground__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.DrawItemEffectWindow__* .text.DrawItemSelectorInventory__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.DrawLegacySelectionGlow__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.RefreshItemSelectorLabel__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.CtrlItemSelectIcon_Callback__* .text.ProcessLegacyItemSelectorInput__*
            .text.NavigateLegacyItemSelector__* .text.NavigateItemSelectorInventory__*
            .text.InitializeCommonItemTexture__* .text.InitItemSelectIcon_Callback__*
            .text.BeginItemSelector__* .text.FinishItemSelector__* .text.BeginSelectorMemo__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.BeginSelectorItemLook__* .text.BeginSelectorCollection__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.BeginSelectorEasyOptions__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.BeginSelectorSave__* .text.BeginSelectorPhotos__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CompleteSelectorSave__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.BeginSelectorWatch__* .text.UpdateSelectorCollection__* .text.UpdateSelectorPhotos__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.UpdateSelectorMoves__* .text.CancelSelectorMoves__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.CancelSelectorFullMap__* .text.FindUniqueItemActionIndex__*
            .text.ResolveUniqueItemAction__* .text.ICIT_UniqAction_Callback__*
            .text.ReturnToItemSelectorList__* .text.CancelUniqueItemAction__*
            .text.PrepareItemSelectorCamera__* .text.CloseItemSelectorCamera__*
            .text.AdvanceItemSelectorCamera__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.UpdateLegacySelectionGlow__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CloseItemSelectIcon__*))
        KEEP(*/legacy_collection.cpp.obj(.text.DrawLegacyCollectionWindow__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.DrawLegacyItemWindow__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.PrepareLegacyInventoryItemLabel__* .text.DrawLegacyItemLabel__*
            .text.SetLegacyItemSelectorExitFlag__* .text.SafeTryLoadFile__*))
        KEEP(*/hlib.cpp.obj(.text.WouldAllocationFail__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/legacy_collection.cpp.obj(.text.InitializeLegacyCollectionMenu__* .text.IsLegacyCollectionMenuOpen__*))
        KEEP(*/legacy_collection.cpp.obj(
            .text.CloseLegacyCollectionMenu__* .text.OpenLegacyCollectionMenu__*
            .text.SetUpLegacyCollectionHelp__* .text.UpdateLegacyCollectionMenu__*
            .text.UpdateLegacyCollectionInput__*))
        KEEP(*/legacy_collection.cpp.obj(.text.*))
        KEEP(*/gauge.cpp.obj(
            .text.ICSU_InitItemLook_Callback__* .text.UpdateSelectedItemStateFlag__*
            .text.OpenSelectedItemLook__* .text.IsAnyItemSelectActive__* .text.LoadItemModel__*
            .text.SetItemInspectPosition__* .text.SetupItemInspectTransform__*
            .text.ICSU_CtrlItemLook_Callback__* .text.icsuMoveRotateAdjustItemScale__*
            .text.icsuRenderItem__* .text.CloseItemLook__* .text.CloseItemLookInputSlot__*
            .text.CtrlGauge_Init__* .text.LoadGauge__* .text.ReleaseGauge__* .text.SetFightGaugeVisible__*
            .text.UpdateDualFightGauge__* .text.UpdateSingleFightGauge__* .text.IsFightHealthUIActive__*
            .text.SetFightGaugeLayout__* .text.CtrlGauge_Callback__* .text.ga_CtrlGauge__*))
        KEEP(*/gauge.cpp.obj(.text.DrawSingleFightGaugeOrbRow__* .text.ReleaseGaugeTextures__*))
        KEEP(*/navigation.cpp.obj(.text.NVW_CtrlNaviWindow_Enqueue__*))
        KEEP(*/navigation.cpp.obj(.text.ResetNaviWindowState__*))
        KEEP(*/navigation.cpp.obj(.text.InitializeNaviWindowSprites__* .text.ReleaseNaviWindowAllocations__*))
        KEEP(*/navigation.cpp.obj(
            .text.ReleaseNaviWindowStrips__* .text.PublishNaviWindowLabel__*
            .text.BuildNaviWindowHeading__* .text.BuildNaviWindowRootLabels__*
            .text.BuildNaviWindowFolderLabels__* .text.LoadNaviWindowPageSource__*
            .text.RefreshNaviWindowPreview__* .text.DrawNaviWindowLabel__*
            .text.CreateNaviWindowLabelTextures__*))
        KEEP(*/navigation.cpp.obj(
            .text.InitializeNaviWindowResources__* .text.OpenNaviWindow__* .text.UpdateNaviWindow__*
            .text.CloseNaviWindow__*))
        KEEP(*/navigation.cpp.obj(.text.DrawNaviWindow__* .text.NVW_CtrlNaviWindow_Callback__*))
        KEEP(*/pawn_shop.cpp.obj(.text.Queue_pw_CtrlPawnWindow__*))
        KEEP(*/pawn_shop.cpp.obj(
            .text.GetPawnWindowShopMask__* .text.CreatePawnWindowTextures__* .text.RefreshPawnWindowRows__*
            .text.OpenPawnWindow__*))
        KEEP(*/pawn_shop.cpp.obj(.text.IsPawnWindowOpen__* .text.PWIN_Update__*))
        KEEP(*/pawn_shop.cpp.obj(
            .text.ReleasePawnWindowTextures__* .text.UpdatePawnWindowSelection__* .text.PWIN_Callback__*
            .text.ClosePawnWindow__*))
        KEEP(*/full_map_menu.cpp.obj(.text))
        KEEP(*/item_wf.cpp.obj(.text.Queue_wf_MainControl__*))
        KEEP(*/item_wf.cpp.obj(.text.OpenWfScrollMenu__*))
        KEEP(*/item_wf.cpp.obj(
            .text.GetwfMainControlState__* .text.CloseWfScrollMenu__* .text.InitializeWfTextures__*))
        KEEP(*/gauge.cpp.obj(.text.ReleaseWfResources__*))
        KEEP(*/item_wf.cpp.obj(.text.ReleaseWf__*))
        KEEP(*/item_wf.cpp.obj(.text.RefreshWfMasks__* .text.GetSpecialWfScroll__*))
        KEEP(*/item_wf.cpp.obj(.text.GetSpecialWfScrollLabel__*))
        KEEP(*/item_wf.cpp.obj(.text.MoveWfSelection__*))
        KEEP(*/item_wf.cpp.obj(.text.RefreshWfText__* .text.wf_MainControl_Callback__*))
        KEEP(*/item_wf.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/lcdm.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/lens_flare_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/lighting_task_dc.cpp.obj(.text.GetRuntimeLightWorldPosition__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.PublishGlobalLighting__* .text.UpdateSdkLightTransforms__*))
        KEEP(*/lighting.cpp.obj(.text.UpdateGlobalLighting__* .text.GetGlobalLighting__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetDefaultGlobalLighting__*))
        KEEP(*/lighting.cpp.obj(.text.SetCurrentActiveLight__*))
        KEEP(*/lighting.cpp.obj(.text.GetCurrentActiveLight__*))
        KEEP(*/lighting_task_dc.cpp.obj(.text.GetPreviousActiveLight__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightEntryIndex__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightEnabled__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.GetLightEntryIndex__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetSelectedLightEnabled__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightGeometryEnabled__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetLightGeometryEnabled__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightFlagForIndex__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetLightKind__* .text.GetLightRuntimeKind__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetSelectedLightKind__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightRuntimeType__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetLightRuntimeType__*))
        KEEP(*/lighting.cpp.obj(.text.SetLightRuntimeColour__*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.shenSetLightColour__* .text.GetLightRuntimeColour__* .text.GetSelectedLightColour__*))
        KEEP(*/lighting.cpp.obj(.text.SetLightSceneIntensity__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightSceneIntensity__*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.GetLightRuntimeSceneIntensity__* .text.GetSelectedLightSceneIntensity__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightRange__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightRange__* .text.GetLightRuntimeRange__*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.GetSelectedLightRange__* .text.SetLightRuntimeFalloff__* .text.SetSelectedLightFalloff__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightFalloff__*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.SetSelectedLightFalloffFromPointer__* .text.GetLightRuntimeFalloff__*
            .text.GetSelectedLightFalloff__* .text.GetLightRuntimeFalloffPair__*
            .text.GetSelectedLightFalloffPair__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightRuntimePosition__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightPosition__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.GetLightRuntimePosition__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetSelectedLightPosition__*))
        KEEP(*/lighting.cpp.obj(.text.SetLightSunDirection__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightDirection__* .text.GetLightRuntimeDirection__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetSelectedLightDirection__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetLightConeAngle__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.SetSelectedLightConeAngle__* .text.GetLightRuntimeConeAngle__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetSelectedLightConeAngle__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.EnableLightEntry__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.EnableSelectedLight__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.DisableLightEntry__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.DisableSelectedLight__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.ResetLightEntry__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.ResetSelectedLightEntry__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.ReinitializeLights__* .text.ApplyDefinitionLight__*))
        KEEP(*/lighting_task_dc.cpp.obj(.text.SelectLightForFrame__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.ImmediateLightWork__*))
        KEEP(*/lighting.cpp.obj(.text.AssignMagicRoomLighting__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.CopyLightRuntimeEntry__* .text.AddLightPriority__*))
        KEEP(*/lighting_task_dc.cpp.obj(.text.LightTask_Callback__* .text.LightTask_Enqueue__*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.GetLightSelectionRadius__* .text.SetLightSelectionRadius__* .text.GetRankedLightLimit__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.SetRankedLightLimit__* .text.SetLightRootPosition__*))
        KEEP(*/lighting_task_dc.cpp.obj(.text.*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.ZeroNearZeroLightValue__* .text.BuildLightingChunk__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.GetGeometryLightColour__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.TranslateLightDefinition__* .text.LGHT_Parser_Internal__*))
        KEEP(*/lighting.cpp.obj(.text.RegisterLightData__*))
        KEEP(*/pak_dc.cpp.obj(.text.UnregisterLightData__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.InitializeMapLighting__*))
        KEEP(*/lighting.cpp.obj(.text.InitializeLightRuntimeTables__*))
        KEEP(*/lighting_definitions_dc.cpp.obj(.text.*))
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.InitializeDefaultPointLight__* .text.InitializeDefaultSunLight__*))
        KEEP(*/lighting_publication_dc.cpp.obj(.text.FindUnusedSelectedLight__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/lighting_publication_dc.cpp.obj(
            .text.AllocateLINV__* .text.FreeLINV__* .text.AdvanceLINV__* .text.linvSetImmediate__*
            .text.BeginLINVTransition__* .text.GetLINVCurrent__* .text.GetLINVTarget__*
            .text.linvGetFramesRemaining__* .text.IsLINVTransitionActive__*))
        KEEP(*/lrgb_dc.cpp.obj(.text))
        KEEP(*/lflt_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_table_dc.cpp.obj(.text.ApplyCharacterTableNodeRecord__*))
        KEEP(*/character_transform_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/system_modules_dc.cpp.obj(.text.ChangeToTitleControlTask__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/screen.cpp.obj(
            .text.ScreenNullsub__* .text.DrawScreenTextureStrip__* .text.GetSpriteBlend__*
            .text.SetSpriteBlend__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/frame_dc.cpp.obj(
            .text.QueueMagicRoom__* .text.BlockMagicRoomAreaJump__* .text.SelectMagicRoomForPlayer__*
            .text.SelectMagicRoomAtPosition__* .text.LeaveMagicRoom__* .text.InitMagicRoomPtrs__*))
        KEEP(*/frame_dc.cpp.obj(
            .text.SetMagicRoomActiveFlag__* .text.GetMagicRoomActiveFlag__* .text.FindRoomLightChunk__*
            .text.LoadRoomModels__* .text.AssignLightParametersForMagicRoomEntity__*))
        KEEP(*/frame_dc.cpp.obj(
            .text.DrawRoom__* .text.UpdateRoomAnimations__* .text.DrawRoomCallback__* .text.ExecuteRoom__*
            .text.InitializeMagicRoomPlacements__* .text.GenerateRoom__* .text.InstallRoomCollision__*
            .text.CheckRoomLightQuad__* .text.SelectRoomDescriptor__* .text.AssignRoomLightVectors__*
            .text.EnableRoomLights__* .text.SuspendMagicRoom__* .text.GetMagicRoomState3__*
            .text.IsMagicRoomLoadingModels__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/texture_dc.cpp.obj(.text.QueryFreeTextureMemory__*))
        KEEP(*/graphics_dc.cpp.obj(.text.InitializeSprites__*))
        . = 0x90740;   KEEP(*/frame_dc.cpp.obj(.text.SetSceneFolders__* .text.ChangeModuleTask_Init__* .text.InitializeShenmue__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.ChangeModuleTask_Hot__*))
        KEEP(*/frame_dc.cpp.obj(
            .text.ResetSceneRuntime__* .text.ProcessSoftReset__* .text.ProcessDiscTrayState__*
            .text.IsDiscTrayOpen__* .text.SetTargetFramerate__* .text.FrameInterruptCallback__*
            .text.FramePostUpdateCallback__*))
        KEEP(*/frame_dc.cpp.obj(
            .text.SetVideoMode__* .text.GetVideoMode__* .text.EnablePalPresentationOverride__*
            .text.ResetPalPresentationOverride__* .text.ReleasePalPresentationOverride__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.ReinitializeVideoMode__*))
        . = 0x90fa0;   KEEP(*/frame_dc.cpp.obj(
            .text.RootTaskCallback__* .text.RootTaskInitialize__* .text.SetSoftResetProcessing__*
            .text.SetBackupProcessing__* .text.InitializeFrameTiming__* .text.InitializeMemoryAndHLib__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.PrepareArcadeModule__*))
        KEEP(*/frame_dc.cpp.obj(.text.Initialization__* .text.ResetMapRenderState__* .text.StartupNullsub__*))
        KEEP(*/startup_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/map_characters_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/event_character_control_dc.cpp.obj(
            .text.Queue_Callback_MapEventTaskEntry__* .text.MapEventTaskEntry_Callback__*
            .text.VisitMapEventCharacter__* .text.ExecMapEventSceneChange__*
            .text.Exec_MapEventSceneChange_Callback__* .text.CheckMapEventActionInput__*
            .text.SetMapEventRegionEnabled__* .text.IsMapEventRegionEnabled__*
            .text.AllocateMapEventComponent__* .text.MEVW_Callback__* .text.ParseMapEv__*
            .text.IsCharacterMapEvSuspended__*))
        KEEP(*/event_character_control_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_definition_dc.cpp.obj(.text))
        KEEP(*/map_chunk.cpp.obj(.text.*))
        KEEP(*/map_records_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/character_pose_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/maze.cpp.obj(.text.MazeTaskCallback__*))
        . = 0x94b60;   KEEP(*/maze.cpp.obj(
            .text.DrawMazeUnit__* .text.DrawMazeRoad__* .text.DrawMazeRoadProps__*
            .text.GenerateMazePropStates__* .text.MazePropRecordSelected__* .text.SelectMazePropChoice__*
            .text.MazeRecordMatchesIndex__* .text.MakeMazePropState__* .text.DrawMazePropStates__*))
        KEEP(*/maze.cpp.obj(
            .text.DrawMazeSkyModel__* .text.InitializeMazeObjectTransforms__*
            .text.UpdateMazeRoadTransforms__* .text.ClearMazeVisibleLists__* .text.InsertMazeRoad__*
            .text.InsertMazeUnit__* .text.mazeSetCurrentRefCount__* .text.mazeGetCurrentRefCount__*
            .text.MazeRoadPassesCameraAngle__* .text.FilterMazeVisibleRoadLists__*
            .text.MazeUnitHasVisiblePoint__* .text.MazeVisibleRoadsBlock__* .text.MazeUnitWallsBlock__*
            .text.MazeSegmentsIntersect__* .text.ApplyMazeRoadJoins__* .text.FilterMazeVisibleRoads__*
            .text.GetMazeBlockCount__* .text.GetAuthoredBlock__* .text.GetMazeBlockPointCount__*
            .text.GetAuthoredWord__* .text.GetAuthoredRecordStyle__* .text.GetAuthoredRecordPoint__*
            .text.GetAuthoredRecordYaw__*))
        KEEP(*/maze.cpp.obj(.text.InitializeMazeModels__*))
        . = 0x96160;   KEEP(*/maze.cpp.obj(
            .text.InitializeMazeRenderModelNullsub__* .text.GetMazeDirectory__*
            .text.MarkMazeUnitModelsUsed__* .text.MarkMazeMediumModelsUsed__*
            .text.MarkMazePropTableModelsUsed__* .text.MazeRoadStyle__* .text.LoadMazeRoadModels__*
            .text.SetMazeRoadMaterialRadii__*))
        . = 0x96500;   KEEP(*/maze.cpp.obj(.text.GetMazeRoadModel__* .text.GetMazePropTable__* .text.InitializeMazeRuntime__*))
        KEEP(*/maze.cpp.obj(
            .text.InitializeMazePostLoadNullsub__* .text.mazeInit__* .text.SetMazeRoadCount__*
            .text.GetMazeRoadCountRaw__* .text.GetMazeRoadStyle__* .text.BuildMazeRoads__*
            .text.MeasureMazeSpline__* .text.PlaceMazeRoads__*))
        KEEP(*/maze.cpp.obj(.text.SetMazeRoadFlags__* .text.MarkMazeBlockRoadRuns__*))
        KEEP(*/maze.cpp.obj(.text.MarkMazeRoadRun__* .text.MarkMazeMapRoads__*))
        KEEP(*/maze.cpp.obj(.text.MarkMazePartitionRoads__*))
        KEEP(*/maze.cpp.obj(
            .text.SampleMazeRoadPlacement__* .text.MazeSplineLength__* .text.SampleMazeSpline__*
            .text.BuildMazeRoadJoins__* .text.BuildMazeRoadEndJoins__* .text.BuildMazeUnits__*
            .text.BuildMazeUnit__* .text.CountMazePointerList__* .text.CountMazePathPoints__*
            .text.BuildMazeUnitPaths__* .text.InitMazeJoinVector__* .text.LoadMazeMarkers__*
            .text.LoadMazePackage__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/maze.cpp.obj(
            .text.InitializeMazeNavigationTrail__* .text.InitializeMazeAuxiliaryModels__*
            .text.DrawMazeUnitAuxiliary__* .text.AssignMazeMarkerDecorationRoads__*
            .text.DrawMazeRoadDecoration__* .text.DrawMazeRoadFixedDecoration__*
            .text.LoadMazeAuxiliaryModels__* .text.LoadMazeAuthoredObjectModels__*
            .text.LoadMazeTreeModels__* .text.DrawMazeAuxiliaryVariation__*
            .text.DrawMazeAuthoredObjects__* .text.ApplyMazeAuthoredUV__*
            .text.DrawMazeAuthoredAnimatedObject__* .text.DrawMazeAuthoredHourObject__*
            .text.ResetMazeHourAnimation__* .text.SetMazeHourAnimationFrame__*))
        KEEP(*/maze.cpp.obj(
            .text.DrawMazeHourObjectMeshes__* .text.InitializeMazeHourAnimation__* .text.GetMazeBob__*
            .text.InitializeMazeFrameEnvironment__*))
        KEEP(*/maze.cpp.obj(
            .text.DrawMazeTreeEffects__* .text.DrawMazeFlutterEffects__* .text.MazeFlutterPattern__*
            .text.DrawMazeButterflyEffectsSeeded__* .text.DrawMazeButterflyEffects__*
            .text.InitializeMazeFishPath__* .text.StartMazeFishTask__* .text.UpdateMazeFishTask__*
            .text.DrawMazeAuthoredFish__* .text.SetMazeFish__*))
        KEEP(*/maze.cpp.obj(
            .text.DrawMazeFish__* .text.ApplyMazeMediumChildWiggle__* .text.ApplyMazeUnitChildWiggle__*
            .text.SetMazeNodeWiggle__* .text.FindMazeHangingUnitModels__*))
        KEEP(*/maze.cpp.obj(.text.ApplyMazePositionTranslationsFromArray__*))
        . = 0x99900;   KEEP(*/maze.cpp.obj(
            .text.FindCharacterNearestMazeFirstBlockRoad__* .text.FindNearestMazeFirstBlockRoad__*
            .text.FindNearestMazeRoad__* .text.GetMazeRoadCount__* .text.GetMazeRoadPosition__*
            .text.GetMazeRoadYaw__* .text.GetMazeUnitCount__* .text.GetMazeUnitModelIndex__*
            .text.GetMazeUnitAuthoredName__* .text.HasMazeUnitAuthoredName__* .text.GetMazeUnitYaw__*
            .text.GetMazeUnitPosition__* .text.GetCharacterMazeUnitIndex__* .text.FindMazeUnit__*
            .text.GetMazeUnit__* .text.GetMazeRoad__* .text.InsideMazeQuad__* .text.MazeMarkerNullsub__*
            .text.GetMazeMarkerCount__* .text.mazeGetMarkerPosition__*
            .text.GetMazeMarkerRouteCoordinates__* .text.FindCharacterMazeMarkerWithinRadius__*
            .text.FindMazeMarkerWithinRadius__* .text.IsCharacterWithinMazeMarkerRadius__*
            .text.IsPositionWithinMazeMarkerRadius__* .text.GetMazeMarkerSlotPosition__*
            .text.mazeGetNumPartitions__* .text.GetMZNRDataForID__* .text.mazeSamplePartition__*
            .text.mazeFindClosestTarget__* .text.mazeFindPartitionDirection__*
            .text.mazeFindPartitionDistance__* .text.SearchRoute__* .text.MazeRouteElementDistance__*
            .text.ClearMazeRouteVisited__* .text.BuildMazePartitions__* .text.InitializeMazeRouteLinks__*))
        KEEP(*/maze.cpp.obj(.text.StoreMazePartition__* .text.CopyMazePartitionPoints__*))
        KEEP(*/maze.cpp.obj(
            .text.CollectMazePartition__* .text.CollectMazePartitionStartUnit__*
            .text.AppendMazeRoadsOutsideUnits__* .text.ClassifyMazeRoadUnit__*
            .text.GetMazeUnitTraversalDirection__* .text.AppendMazeUnitPath__* .text.CopyMazeVector3__*
            .text.TerminateMazeRoutePoints__* .text.SeekOutsideMazeUnit__* .text.SeekInsideMazeUnit__*
            .text.CountMazePartitionPoints__* .text.ResetMazeEndpointLinks__* .text.BuildMazeEndpointLinks__*
            .text.FindCharacterNearestMazeUnitPoint__* .text.FindNearestMazeUnitPoint__*
            .text.GetMazeUnitListCount__* .text.MazePathCount__* .text.GetMazeUnitPathPoint__*
            .text.MazeFrameNullsub__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/maze.cpp.obj(.text.MemoNullsub__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/maze.cpp.obj(.text.LoadMemoData__*))
        KEEP(*/maze.cpp.obj(.text.ResetMemoLatestPage__* .text.IsItemSelectable__*))
        KEEP(*/memo.cpp.obj(
            .text.MM_MemoCtrl__* .text.RefreshPadTask__* .text.MEMO_RefreshControllerInput__*
            .text.ResetMemoRuntime__* .text.PreviousMemoCategory__* .text.UpdateMemoCategories__*
            .text.GetMemoOpeningPage__*))
        KEEP(*/memo.cpp.obj(.text.MEMO_Callback__* .text.DrawMemoNotebook__* .text.OpenMemoResources__*))
        KEEP(*/maze.cpp.obj(.text.InitializeMemoPageState__*))
        KEEP(*/memo.cpp.obj(.text.GetMemoPageState__* .text.CloseActiveMemo__* .text.CancelSelectorMemo__*))
        KEEP(*/maze.cpp.obj(.text.OpenMemoFromNotebookMenu__* .text.UpdateSelectorMemo__*))
        KEEP(*/memo.cpp.obj(.text.SetMemoOpeningPage__* .text.BeginMemoPageTurn__* .text.StepMemoPageTurn__*))
        KEEP(*/maze.cpp.obj(.text.SetMemoTextureName__*))
        KEEP(*/memo.cpp.obj(
            .text.PrepareMemoNextPage__* .text.PrepareMemoPreviousPage__* .text.FinishMemoTexturePage__*))
        KEEP(*/maze.cpp.obj(.text.FindMemoFlagPages__* .text.NotifyMemoFlag__*))
        KEEP(*/memo.cpp.obj(.text.GetMemoText__*))
        KEEP(*/memo.cpp.obj(
            .text.RenderMemoPageText__* .text.UpdateMemoTexturePage__* .text.AppendCentringSpaces__*
            .text.SetupMemoTextures__* .text.LoadMemoModel__* .text.BindMemoPad__* .text.SetupMemoCamera__*
            .text.RestoreMemoCamera__* .text.ReleaseMemoResources__* .text.PrepareMemoTextLine__*))
        KEEP(*/maze.cpp.obj(.text.SelectMemoFlagText__*))
        KEEP(*/memo.cpp.obj(.text.FormatMemoTransferredMoney__*))
        KEEP(*/memo.cpp.obj(
            .text.InitializeMemoTexture__* .text.LoadMemoLineFlags__* .text.GetMemoBranchLine__*
            .text.InitializeMemoBranchTable__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/character_draw_dc.cpp.obj(
            .text.ResetCharacterMirrorAdmission__* .text.SetCharacterMirrorPlane__*
            .text.IsCharacterMirroredForDraw__* .text.IsMapModelMirrored__*
            .text.IsCharacterMirrorEnabled__* .text.GetCharacterMirrorMatrix__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/object_light_dc.cpp.obj(.text.DrawKnifeModel__*))
        KEEP(*/character_draw_dc.cpp.obj(.text.DrawKnifeCharacter__*))
        KEEP(*/object_light_dc.cpp.obj(
            .text.AllocateKnifeComponent__* .text.SetObjectDrawLightEnabled__*
            .text.SetObjectDrawLightKind__* .text.SetObjectDrawLightColour__*
            .text.SetObjectDrawLightSceneIntensity__* .text.SetObjectDrawLightDirection__*
            .text.SetObjectDrawLightPosition__* .text.SetObjectDrawLightRange__*
            .text.SetObjectDrawLightFalloff__* .text.ResetObjectDrawLight__*
            .text.InitializeTelephoneCordGeometry__*))
        KEEP(*/telephone_cord.cpp.obj(.text.SetTelephoneCordAttachments__* .text.DrawTelephoneCordGeometry__*))
        KEEP(*/object_light_dc.cpp.obj(
            .text.UpdateCharacterAlpha__* .text.AttachCharacterAlphaComponent__* .text.cpamSetFlag__*
            .text.shenCheckCharaHasAlphaManager__*))
        KEEP(*/object_light_dc.cpp.obj(.text.SetCharacterDrawActivation__* .text.npcSetAlphaOnOff__*))
        KEEP(*/object_light_dc.cpp.obj(.text.*))
        KEEP(*/cold_archive.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/system_region_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/model_clone.cpp.obj(
            .text.SetMT7ClothNodeKinds__* .text.SetMT7Parents__* .text.RelocateMT7Nodes__*
            .text.BindMT7NodeTextures__* .text.RelocateMT7Model__*))
        KEEP(*/model_clone.cpp.obj(.text.LoadMT7EmbeddedTextures__*))
        KEEP(*/model_clone.cpp.obj(.text.CopyModelNodeTree__*))
        KEEP(*/model_clone.cpp.obj(
            .text.AccumulateModelMdcCloneBytes__* .text.GetModelMdcCloneBytes__*
            .text.AccumulateModelMdpCloneBytes__* .text.GetModelMdpCloneBytes__*
            .text.GetModelMdpCloneBlockSize__*))
        KEEP(*/model_clone.cpp.obj(
            .text.CountModelNodeTreeForClone__* .text.MeasureModelNodeTreeClone__*
            .text.CopyModelNodeTreeClone__* .text.CloneModelNodeTree__* .text.ReadMT7Model__*))
        KEEP(*/model_clone.cpp.obj(
            .text.InitializeMT7Model__* .text.ReadMT7ModelTextureNames__* .text.ReadAirCloudModel__*
            .text.RebindMT7ModelTextures__* .text.ReleaseMT7Model__* .text.ParseMT7ModelRoot__*
            .text.CloneMT7ModelRoot__* .text.ReleaseMT7ModelNodeTreeClone__* .text.SetMT7ModelEntityType__*
            .text.InitializeTypedMT7Model__* .text.LoadMT7Model__* .text.FindImageGroupNode__*
            .text.CloneImageSelection__* .text.FindMT7Node__* .text.ClearShadowNodeTransforms__*
            .text.BindShadowNodeTransforms__* .text.PublishSharedShadowNodeTransforms__*
            .text.SetModelDrawScale__* .text.SetMT7NodeTransformOverrideById__*
            .text.DetachHandcuffsChainLink__* .text.PrepareCharacterModelNodes__*
            .text.DrawCharacterModelNodes__* .text.DrawAlphaCharacterModelNodes__* .text.charaApplyScale__*
            .text.charaPrepareNodesForDraw__*))
        KEEP(*/model_render_dc.cpp.obj(.text.DrawPreparedVertexColours__*))
        KEEP(*/model_clone.cpp.obj(.text.DrawCharacterModelBranch__*))
        KEEP(*/model_render_dc.cpp.obj(.text.DrawAlphaCharacterModelBranch__*))
        KEEP(*/model_clone.cpp.obj(
            .text.imgmDrawModelNode__* .text.DrawModelNodeTree__* .text.DrawCharacterModelTree__*
            .text.DrawModelNodeTreePushed__*))
        KEEP(*/model_render_dc.cpp.obj(.text.DrawMT7ProceduralBranch__*))
        KEEP(*/model_clone.cpp.obj(
            .text.FindMT7NodeTransformMatrix__* .text.GetMT7NodeTransformMatrix__*
            .text.ResetUnusedReloadState__* .text.ReloadModelResourcesNullsub__*
            .text.FindPreloadedCharacterImageNullsub__*))
        KEEP(*/story_state.cpp.obj(.text.RetainCachedFacialModelNullsub__*))
        KEEP(*/lighting_geometry_dc.cpp.obj(.text.ResetGeometryLightTree__* .text.SetupModelDataDefaultVS__*))
        KEEP(*/model_clone.cpp.obj(.text.SetGeometryLightTreeTarget__*))
        KEEP(*/lighting_geometry_dc.cpp.obj(.text.TraverseGeometryLightTree__* .text.ApplyGeometryLightTree__*))
        KEEP(*/character_transparency_dc.cpp.obj(.text))
        KEEP(*/model_clone.cpp.obj(
            .text.ModelHasFaceNode__* .text.GraftFacialModelNode__* .text.DrawCharacterMatrixFrames__*))
        KEEP(*/model_clone.cpp.obj(
            .text.DrawCharacterModelFrameNodes__* .text.GetModelMarker__*
            .text.FindModelCharacterRecursive__*))
        KEEP(*/model_clone.cpp.obj(.text.GetModelSoundMaterial__* .text.GetModelSoundEnvironment__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/model_clone.cpp.obj(.text.RelocateMT7ClothHeader__*))
        KEEP(*/model_clone.cpp.obj(.text.GetModelMdcCloneBlockSize__*))
        KEEP(*/model_vertex_links_dc.cpp.obj(
            .text.PropagateCharacterLinkedVertices__* .text.ApplyMT7ClothDeformation__*))
        . = 0xa2580;   KEEP(*/model_vertex_links_dc.cpp.obj(.text.IsMT7ClothNode__*))
        KEEP(*/model_vertex_links_dc.cpp.obj(.text.ClampPointToSegmentRange__*))
        KEEP(*/character_dc.cpp.obj(.text.SetChildObjectFlagByIndex__*))
        FILL(0);
        . = 0xa2740;
        KEEP(*/flag_wind_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/system_module_task_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.AbortMoneyIcon__* .text.SetMoneyIconPhase__* .text.InitializeMoneyIconParameters__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CtrlMoneyIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.UpdateMoneyCash__* .text.UpdateMoneySettle__* .text.MoneyIconStep__*
            .text.PrepareMoneyIconCurrency__* .text.SetCashOrSegaCoins__* .text.GetMoneyIconCurrency__*
            .text.InitializeMoneyIconSprites__* .text.AnimateMoneyUiElement__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.UpdateMoneySelection__* .text.InitializeMoneyIconSelector__*
            .text.SetupMoneyIconForRendering__* .text.DrawNativeMoneyAmount__* .text.DrawMoneyAmount__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.DrawLegacyItemQuantity__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.DrawMoneyDigits__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.ChooseMoneyOptions__* .text.ReleaseMoneyTextSlots__* .text.DrawMoneyOptionText__*
            .text.AdvanceMoneySelectionScale__* .text.GetSelectorNumberDigits__* .text.GetNumBet__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.SetMoneyRelatedUIElement_0Wrapper__* .text.SetMoneyRelatedUIElement__*
            .text.SetMoneyRelatedUIElementCopy__* .text.AnimateMoneyAmount__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.SetMoneyRelatedUIElement_0__* .text.SetPlayerCashOrMoney__Q27shenmue2s2lll))
        . = 0xa5560;   KEEP(*/ui_state_dc.cpp.obj(.text.SetPlayerCashOrMoney__Q27shenmue2s2ll))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.KeepMoneyIconOpen__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.CloseMoneyIcon__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_copy_dc.cpp.obj(
            .text.UpdateMotionTransitionControllers__* .text.GetDefaultMotionTableIndex__*
            .text.ClassifyCurrentLocomotionPhase__* .text.CopyStepWindowFrames__*
            .text.CopyChooseFinalFoot__* .text.CopyToggleLeadFoot__* .text.CopyLocalOffset__*
            .text.CopyReachedStepWindow__* .text.CopyRequestFootEventEarly__* .text.CopyRequestFootEvent__*
            .text.CopySetLeadFoot__* .text.CopyPlayAt__* .text.CopyAdvanceScale__*
            .text.CopyAdjustStride__*))
        KEEP(*/motion_copy_dc.cpp.obj(
            .text.CopyAngleDelta__* .text.CopyPrepareSpline__* .text.CopyBuildSpline__*
            .text.CommitCopyMotionTransition__* .text.CopyCanStart__* .text.CopyRequestLook__*
            .text.CopyUpdateLook__* .text.CopyBeginStep__* .text.CopyFinishStep__*
            .text.CopyTranslateStep__* .text.CopyTurnStep__* .text.CopyContinueStep__*
            .text.CopyRetryUnlessArrived__* .text.UpdateCopyToPosition__* .text.UpdateCopyAlongHeading__*
            .text.UpdateCopySideStep__* .text.UpdateCopyMotionTransition__* .text.mtwkCopyTransition__*
            .text.mtwkSetTimeRelated__* .text.mtwkRequestPositionTransition__*))
        KEEP(*/motion_work_dc.cpp.obj(.text.mtwkRequestClampedPositionTransition__* .text.mtwkGetPositionTransitionSource__*))
        KEEP(*/motion_copy_dc.cpp.obj(.text.ScaleLookProjection__* .text.UpdateCopyLookTransition__*))
        KEEP(*/motion_target_facing_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/motion_frame.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/hand_dc.c.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_records_dc.cpp.obj(.text))
        KEEP(*/motion_registry_dc.cpp.obj(.text))
        KEEP(*/motion_layers_dc.cpp.obj(.text))
        KEEP(*/motion_request_dc.cpp.obj(.text))
        KEEP(*/motion_work_dc.cpp.obj(
            .text.mtwkRequestRegionDetach__* .text.mtwkInitFlags__* .text.mtwkCopyRegionTimes__*
            .text.mtwkGetSplitFrame__* .text.mtwkGetFrame__* .text.mtwkGetEndFrame__*
            .text.mtwkGetRegionLoopStartOverride__* .text.mtwkGetRegionTimeOverride__*
            .text.mtwkGetRegionEndFrameOverride__* .text.mtwkGetSpeed__* .text.mtwkSetLayerFrameRange__*
            .text.mtwkSetLayerLoopStartTime__* .text.mtwkSetRegionEvalTime__* .text.mtwkSetLayerEndFrame__*
            .text.mtwkSetSpeed__* .text.mtwkGetRootPosition__* .text.mtwkUpdateRootDeltaVector__*
            .text.mtwkSetRootPosition__* .text.mtwkGetEntityYaw__* .text.mtwkGetBoneYaw__*
            .text.mtwkGetEntityRotation__* .text.mtwkSetEntityRotation__* .text.TranslateMatrix__*
            .text.mtwkAdvanceInterpolated__* .text.TranslateTarget__* .text.mtwkCopyInterpolated__*
            .text.mtwkTranslateRigInterpolated__* .text.mtwkGetPendingRootTranslation__*
            .text.mtwkGetAccumulatedTranslation__* .text.ApplyMotionExtraFlag__* .text.mtwkSetExtraFlag__*
            .text.ApplyMotionRegionFlag__* .text.mtwkSetRegionFlag__* .text.ParentBoneId__*
            .text.ControllerBoneId__* .text.mtwkGetBoneTransform__* .text.mtwkCopyBoneTransform__*
            .text.mtwkSetBoneTransform__* .text.mtwkGetBonePosition__* .text.mtwkGetBoneTargetPosition__*
            .text.mtwkGetControllerTargetPosition__* .text.mtwkSetBoneTarget__*
            .text.mtwkSetControllerTarget__* .text.mtwkLatchBoneTarget__*
            .text.mtwkLatchControllerTarget__* .text.mtwkGetBoneTargetStepLimit__*
            .text.mtwkGetConstraintStepLimit__* .text.mtwkGetConstraintAngle__*
            .text.mtwkSetBoneTargetStepLimit__* .text.mtwkSetConstraintStepLimit__*
            .text.mtwkSetConstraintAngle__* .text.mtwkGetFootstepAttributes__*
            .text.mtwkSetSequenceParameter0__* .text.mtwkSetSequenceParameter1__*
            .text.mtwkSetSequenceParameter2__* .text.mtwkSetSequenceParameter3__*
            .text.mtwkGetTargetField__* .text.mtwkAssignTargetCallback__*
            .text.mtwkAssignTargetParameter__* .text.mtwkGetTargetCallback__*
            .text.mtwkGetTargetParameter__* .text.mtwkGetBonePairHeading__* .text.mtwkSetUseEnvFlag__*
            .text.mtwkSetUnknownField__* .text.mtwkGetTrackedRootMode__* .text.mtwkSetRequestedRootMode__*
            .text.mtwkGetTransitionFramesRemaining__* .text.mtwkSetFrameTime__*
            .text.mtwkGetParentBoneWrapper__* .text.mtwkSetRootTransformOverride__*
            .text.mtwkIsRightFootLower__* .text.mtwkIsRightFootTargetAhead__*
            .text.mtwkSetProjectionAngle__* .text.mtwkGetProjectionAngle__* .text.mtwkAssignRigYawOffset__*
            .text.mtwkSetRigScale__* .text.mtwkSetDrawOverrideData__* .text.mtwkGetDrawOverrideData__*
            .text.mtwkSetDrawOverrideParameter__* .text.mtwkGetDrawOverrideParameter__*
            .text.mtwkSetReactFlags__* .text.mtwkGetClusterPosition__* .text.mtwkSetIkTargetPosition__*
            .text.mtwkSetPelvisYawStep__* .text.mtwkHasRegionTracks__*))
        KEEP(*/motion_work_dc.cpp.obj(
            .text.mtwkHasTrackCommand__* .text.mtwkGetHandTrackValue__* .text.mtwkSetHandTrackValue__*
            .text.BindMotionNode__* .text.BindMotionControllerMatricesToModelNodes__*
            .text.AllocateCharacterMirrorMatrices__* .text.BindMirroredMotionNode__*
            .text.mtwkBindMirroredControllerMatricesToModelNodes__* .text.SampleMotionStreamChannels__*
            .text.GetMotionRigScale__* .text.SampleNativeMotionRootAndRotation__*
            .text.SampleNativeMotionRoot__* .text.mtwkSampleQueuedMotionRoot__*
            .text.mtwkSampleCurrentMotion__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/motion_character_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/magic_room_generation.cpp.obj(
            .text.SetMagicRoomDimensions__* .text.GetMagicRoomDimensions__* .text.SetMagicRoomModeSeed__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.InitializeMagicRoomGeneration__* .text.FillMagicRoomCategorySeeds__*
            .text.SetMagicRoomRandomSeed__* .text.MagicRoomRandom__* .text.MagicRoomRandomRange__*
            .text.MagicRoomRandomFloat__* .text.SetMagicRoomEntityBuffer__*
            .text.ResetMagicRoomEntityCount__* .text.AddMagicRoomEntityMatrix__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.GetMagicRoomEntityCount__* .text.GetMagicRoomEntityParameters__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.ReadMagicRoomDatabase__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.FindMagicRoomCandidates__* .text.PickMagicRoomCandidate__*
            .text.PickMagicRoomCategoryModel__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.ExpandMagicRoomDimensions__* .text.AdjustMagicRoomSeatingExtent__*
            .text.FillMagicRoomLowerRightCorner__* .text.FillMagicRoomLowerLeftCorner__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.FillMagicRoomUpperRightCorner__* .text.FillMagicRoomUpperLeftCorner__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.FillMagicRoomRightWall__* .text.FillMagicRoomInterior__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.FillMagicRoomLeftWall__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.FillMagicRoomLowerWall__* .text.GenerateMagicRoomPlacements__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.ConstructMagicRoomGroupedPlacement__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.TransformMagicRoomPlacements__* .text.AddMagicRoomSurfaceDecoration__*))
        . = 0xc2100;   KEEP(*/magic_room_generation.cpp.obj(.text.TryAddMagicRoomSurfaceDecoration__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.ConstructMagicRoomAxisPlacement__* .text.ConstructMagicRoomBasicPlacement__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.ConstructMagicRoomSecondaryPlacement__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.ConstructMagicRoomSeatingPlacement__*))
        KEEP(*/magic_room_generation.cpp.obj(
            .text.ConstructMagicRoomFurniture__* .text.ConstructMagicRoomSpecialPlacement__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.FindMagicRoomBaseCandidates__*))
        KEEP(*/magic_room_generation.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_dc.cpp.obj(
            .text.InitSYD__* .text.SetShadowOpacityScale__* .text.GetShadowOpacityScale__*
            .text.SetShadowPointLightMode__* .text.MVTR_Reader__* .text.ApplyCharacterShadowBoneTransform__*
            .text.DrawCharacterShadowShapeNodes__* .text.DrawCharacterShadowShape__* .text.DrawObject_AssignShadow__*))
        KEEP(*/shadow_dc.cpp.obj(
            .text.SetupModelForImageModule__* .text.InitializeObject__* .text.RelocateShadowShape__*
            .text.ReadShadowShape__* .text.LoadShadowShape__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/navigation.cpp.obj(.text.SetNaviTaskEnabled__* .text.IsNaviTaskEnabled__*))
        KEEP(*/navigation.cpp.obj(.text.ClearSavedNaviReloadState__*))
        KEEP(*/navigation.cpp.obj(.text.navGetNumEntriesFor__* .text.NAVI_DummyWait_Enqueue__*))
        KEEP(*/navigation.cpp.obj(
            .text.SetNaviTrailStamp__* .text.AddNaviTrailLocations__* .text.IsQronNaviArea__*
            .text.LoadNaviBackground__* .text.LoadNaviFloorImages__*))
        KEEP(*/navigation.cpp.obj(.text.NaviFloorMaskIncludes__*))
        KEEP(*/navigation.cpp.obj(
            .text.InitializeNaviIcons__* .text.ReleaseNaviMapTexture__* .text.ConstructNaviMap__*))
        KEEP(*/navigation.cpp.obj(
            .text.NAVI_DummyWait_Callback__* .text.NAVI_CtrlNavi_Callback__* .text.IsNaviActive__*))
        KEEP(*/navigation.cpp.obj(.text.NaviTwiddleIndex__* .text.DrawNaviBackground__*))
        KEEP(*/navigation.cpp.obj(
            .text.BeginNaviClipping__* .text.EndNaviClipping__* .text.DrawNaviFloorImages__*
            .text.StampNaviTrail__* .text.DoesNaviTrailTextureMatch__*))
        KEEP(*/navigation.cpp.obj(.text.SetNaviTrailPixel__* .text.navCreate__*))
        KEEP(*/navigation.cpp.obj(.text.ClearSavedNaviMarkers__*))
        KEEP(*/navigation.cpp.obj(
            .text.SelectNaviMapMarkers__* .text.CompactSavedNaviMarkers__*
            .text.ClearSavedNaviUserMarkers__* .text.RemoveLatestSavedNaviUserMarker__*))
        KEEP(*/navigation.cpp.obj(
            .text.ClearSavedNaviTrail__* .text.AppendSavedNaviTrail__* .text.ReplaySavedNaviTrail__*
            .text.ResetNaviSavedData__* .text.navPlaceMarker__*))
        KEEP(*/navigation.cpp.obj(
            .text.SaveNaviMarkers__* .text.LoadNaviMarkers__* .text.SaveNaviTrail__* .text.LoadNaviTrail__*
            .text.PlotNaviTrailLocation__* .text.PrepareNaviFrame__*))
        KEEP(*/navigation.cpp.obj(
            .text.NaviIsDisplayable__* .text.DrawNaviFloorNumber__* .text.SetNaviDisplayOverride__*
            .text.CanReuseNaviTrailTexture__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/navigation.cpp.obj(
            .text.navGetFolderPage__* .text.navGetFolderEntries__* .text.NaviFolderEntryCount__*
            .text.NaviFolderEntryMask__* .text.LoadNaviFolderSprite__*))
        KEEP(*/frame_dc.cpp.obj(
            .text.SetFrameInterruptCallback__* .text.DispatchFrameInterrupt__*
            .text.InitializeFrameInterrupt__* .text.ShutdownFrameInterruptNullsub__*))
        KEEP(*/input_dc.cpp.obj(.text.SnapshotPeripheralInputs__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/modifier_triangles_dc.cpp.obj(.text.InitializeShadowDrawBuffers__* .text.DrawShadowVolumes__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(
            .text.DrawStackedShadowVolumes__*
            .text.DrawShadowVolumesWithProjection__* .text.SetShadowVolumeProjectionDepth__*
            .text.DrawShadowVolume__*))
        KEEP(*/modifier_vertices_dc.cpp.obj(.text.DrawDirectionalShadowVolumeVertices__*))
        . = 0xc67e0;   KEEP(*/modifier_vertices_dc.cpp.obj(.text.DrawPointLightShadowVolumeVertices__*))
        KEEP(*/modifier_vertices_dc.cpp.obj(.text.IntersectShadowVolumeEdge__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(
            .text.DrawShadowVolumeFaces__* .text.DrawShadowVolumeClipWall__* .text.DrawShadowVolumeCap__*
            .text.ShadowVolumeCapUnclipped__* .text.ShadowVolumeCapFirstClipped__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(.text.ShadowVolumeCapSecondThirdClipped__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(
            .text.ShadowVolumeCapSecondClipped__* .text.ShadowVolumeCapFirstThirdClipped__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(
            .text.ShadowVolumeCapThirdClipped__* .text.ShadowVolumeCapFirstSecondClipped__*
            .text.ShadowVolumeCapNullsub__*))
        KEEP(*/modifier_triangles_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(.text.InitNowQte__*))
        KEEP(*/help_icon_dc.cpp.obj(.text.RequestHelpIconSelection__* .text.GetPersistentHelpIconFlags__*))
        KEEP(*/help_icon_dc.cpp.obj(.text.CheckHelpIcon__*))
        KEEP(*/help_icon_dc.cpp.obj(.text.ConfigureHelpDirectionBlink__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.PulseHelpBlinkCounter__* .text.NQ_CtrlButtonIcon__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.ResolveHelpHintForButton__*))
        . = 0xc7f20;   KEEP(*/ui_legacy_icons.cpp.obj(
            .text.ResolveFirstHelpHint__* .text.UpdateHelpIconHints__* .text.GetHelpPulseColour__*
            .text.GetHelpButtonLayout__* .text.DoQteDraw__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.DrawHelpDirectionGlows__* .text.DrawHelpItemPrompt__* .text.DrawHelpIconShadow__*))
        KEEP(*/help_icon_dc.cpp.obj(.text.MarkHelpIconsForRemoval__*))
        KEEP(*/event_abi_dc.cpp.obj(
            .text.shenmue_s2_event_SetPersistentHelpIconState .text.shenmue_s2_event_SetButtonHelpIcon
            .text.shenmue_s2_event_GetButtonHelpIconResult))
        KEEP(*/help_icon_dc.cpp.obj(.text.RequestHelpIconItemPrompt__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.doItemEffectStuff__*))
        KEEP(*/help_icon_dc.cpp.obj(
            .text.AddHelpIconMenuFlags__* .text.ResetHelpIconsToItemPrompt__*
            .text.RemoveHelpIconMenuFlags__*))
        KEEP(*/help_icon_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/npc_data_dc.c.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.ClearNpcViewCullFlag__* .text.CheckNpcCachedVisibility__*
            .text.UpdateNpcViewVisibility__* .text.UpdateNpcPositionVisibility__*
            .text.GetNpcRouteEntryByIndex__* .text.SetNpcRouteYaw__* .text.npcFindAreaPointOccupant__*
            .text.AcquireNpcTimedMotionSlot__* .text.ResumeNpcTimedMotion__* .text.ReleaseNpcTimedMotion__*
            .text.TickNpcTimedMotion__* .text.BindNpcStateCallback__* .text.PollNpcStateCallback__*
            .text.ReplaceNpcStateCallback__* .text.NpcRouteCompletionCallback__*
            .text.ReplaceNpcRouteCompletion__* .text.NpcAreaCompletionCallback__*
            .text.SetNpcHumanVisibilityChannels__* .text.NpcClipCompletionCallback__*
            .text.NpcFixedHeightCompletionCallback__* .text.NpcTimedCompletionCallback__*
            .text.npcExists__* .text.HasHiddenNpcWithoutRoute__* .text.RegisterNpcFlags__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.IsNpcRouteMoving__* .text.IsNpcScenarioAdmissionAllowed__* .text.CanNpcEnterScenario__*
            .text.QueryNpcRouteLiveState__* .text.AcquireNpcRuntimeEntryForScript__*
            .text.BeginNpcSpecialMotion__* .text.SetNpcSpecialRouteQueryPaused__*
            .text.EndNpcSpecialMotion__* .text.RequestNpcSpecialMotionTarget__*
            .text.ResetNpcSpecialMotionTarget__* .text.RequestNpcSpecialMotionLookTarget__*
            .text.ResetNpcSpecialMotionLookTarget__* .text.GetNpcRunCapability__*
            .text.QueryNpcCameraMotionProfile__* .text.GetScenarioFollowEligibility__*
            .text.WarmStartNpcRoute__* .text.EV_CheckWarmStartNpcRoute__* .text.PrepareNpcRouteReload__*
            .text.ResumeNpcMotionAfterUnlock__* .text.npcSetLock__* .text.EV_npcLockUnlock__*
            .text.EV_ReleaseNpcLockPreservingMotion__* .text.IsNpcRouteLoadedOrVisible__*
            .text.IsNpcRouteReloadPrepared__* .text.PinNpcRouteStream__* .text.UnpinNpcRouteStream__*
            .text.EV_npcUpdateFlags__* .text.EV_npcUnknownFunc__* .text.GetNpcScriptRouteCompletion__*
            .text.SetNpcStreamLifecycleState__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.EV_ResetFreeTalkFlags__* .text.IsNpcGloballyBlocked__* .text.ResetNpcColdStreams__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.PrepareNpcAllFromArray__* .text.npcReleaseStreamsNearDoor__*
            .text.ResetAllNpcRouteStates__*))
        KEEP(*/npc_package_streaming.cpp.obj(.text.EV_ForceLoadNpc__* .text.ReleaseNpcForRouteReload__*))
        KEEP(*/npc_package_streaming.cpp.obj(.text.EV_npcStreamOrLoadHuman__* .text.ReleaseNpcForRouteReloadAndStoreCount__*))
        . = 0xcc980;  KEEP(*/npc_package_streaming.cpp.obj(
            .text.EV_npcFree__* .text.NpcWait__* .text.CountNpcLiveStreams__* .text.SaveNpcDateTime__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.SimulateNpcScheduleTime__* .text.npcAdvanceTime__* .text.FindNpcRouteEntry__*
            .text.InitializeNpcEntryStorage__* .text.InitializeNpcInterpreterState__*
            .text.ResetNpcRuntime__* .text.ResetNpcDeferredBranches__* .text.UpdateNpcStreamThrottle__*
            .text.ClearNpcDeferredBranches__* .text.InitializeNpcRouteEntries__*
            .text.RegisterAuthoredNpcEntries__* .text.ReinitializeNpcRouteEntries__*
            .text.PlaceNpcOutsideDoor__* .text.RebuildNpcRuntimeAfterReload__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.AdjustedNpcStreamTarget__* .text.CanRevealNpcStream__* .text.CoreNPCTask__*
            .text.ReleaseNpcScriptRouteSlot__* .text.CreateScriptNpcRouteSlot__*
            .text.TickNpcRouteSlices__* .text.ResetNpcEntryToAreaPoint__* .text.npcStartPlayEntityAtPos__*))
        KEEP(*/npc_package_streaming.cpp.obj(.text.BeginNpcAreaRoute__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.EvaluateNpcBranchCondition__* .text.ProcessNpcDeferredBranches__*
            .text.PrimeNpcInterpreter__* .text.UpdateNpcRouteQueryState__*
            .text.InterpretNpcScheduleEntry__* .text.MeasureNpcStreamCost__*
            .text.MeasureNpcReloadStreamCost__* .text.RequestNpcStreamLoad__*
            .text.RebindNpcRouteCharacters__* .text.HandleNpcEyeControl__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.BindNpcRouteCharacter__* .text.BeginNpcRouteStreamOut__* .text.UpdateNpcStreamFade__*
            .text.ReleaseNpcRouteStream__* .text.ComputeNpcTargetRotation__* .text.TickNpcSpecialMotion__*
            .text.RankNpcStreamEntry__* .text.UpdateStreamedNpcMotion__* .text.ApplyNpcCommandMotion__*
            .text.ResumeNpcScheduleMotion__* .text.FindNpcScheduleBranch__* .text.SelectNpcScheduleBranch__*
            .text.FindNextNpcTimedCommand__* .text.NpcRouteConditionsChanged__*
            .text.FindNpcRouteStateContext__* .text.npcGetPosFor__* .text.SetNpcRouteControlHold__*
            .text.QueueNpcMotionAttachment__* .text.CaptureNpcMotionAttachmentFrame__*
            .text.RequestNpcMotionAttachmentRegion__* .text.EvaluateNpcMotionAttachments__*
            .text.IsNpcSceneMotionPlaying__* .text.ClearNpcMotionAttachment__*
            .text.SelectNpcRandomMotionAttachment__* .text.UpdateNpcMotionAttachments__*
            .text.AdvanceNpcTimedCommand__* .text.BeginNpcScheduleWait__* .text.RegisterNpcLocalBranch__*
            .text.CancelNpcLocalBranch__* .text.RegisterNpcGlobalBranch__* .text.CancelNpcGlobalBranch__*
            .text.BranchNpcArea__* .text.BranchNpcCalendar__* .text.BranchNpcWeather__*
            .text.BeginNpcClipMotion__* .text.SetNpcForcedHeight__* .text.BranchNpcDistance__*
            .text.SimulateNpcMoveCommand__* .text.WaitNpcMotionFinished__* .text.ApplyNpcDueTimedCommand__*
            .text.ExecuteNpcScheduleOpcode__* .text.InterpretNpcAreaCommand__* .text.ClearNpcScheduleSeeds__*
            .text.IsNpcScheduleSeedName__* .text.SetNpcScheduleSeedName__* .text.CaptureNpcScheduleSeed__*
            .text.CaptureNpcScheduleSeedPayload__* .text.RestoreNpcScheduleSeedPayload__*
            .text.RestoreNpcScheduleSeed__* .text.RestorePendingNpcScheduleSeeds__*
            .text.AdjustNpcGroundTarget__* .text.EnableNpcGroundTargets__* .text.DisableNpcGroundTargets__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.RemapNpcMotionForRig__* .text.GetNpcMotionRigScale__* .text.SelectNpcWalkingMotion__*
            .text.SelectNpcRunningMotion__* .text.GetNpcRestingMotion__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.SelectNpcStairAscendingMotion__*))
        KEEP(*/npc_package_streaming.cpp.obj(
            .text.SelectNpcStairDescendingMotion__* .text.SelectNpcStairAlternateMotion__*
            .text.SelectNpcWeightedMotion__* .text.SelectNpcSpecialMotion__*
            .text.SelectNpcIdleSpecialMotion__* .text.GetNpcProfileImageType__*
            .text.SelectNpcProfileMotion__* .text.SelectNpcLeaningProfileMotion__*
            .text.SelectNpcRecliningProfileMotion__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/npc_package_transition.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/npc_package_routes.cpp.obj(.text.InitializeNpcRouteTable__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.InitializeNpcAreaPointTable__* .text.GetNpcRouteNodePoint__* .text.GetNpcRouteEndPoint__*
            .text.GetNpcRouteNodeSplinePoints__* .text.GetNpcRouteNodePointCount__*
            .text.GetNpcRouteStartPoint__* .text.FindNpcIntersectionInScene__*
            .text.ProjectNpcRouteHeights__* .text.MeasureNpcRouteClearance__*
            .text.CheckNpcRouteIntersections__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.RebuildNpcRouteLanes__* .text.BuildNpcSplineInterpolationMatrix__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.SampleNpcSplineWindow__* .text.SampleNpcSplineSegment__*
            .text.InterpolateNpcSplineNormalized__* .text.GetNpcAreaPointRouteState__*
            .text.GetNpcAreaPointOwnerName__* .text.GetNpcAreaPointAreaName__*
            .text.FindNpcAreaPointByName__* .text.GetNpcAreaPoint__* .text.GetNpcAreaPointPosition__*
            .text.GetNpcAreaPointMoveFlags__* .text.GetNpcAreaPointAttachmentFlag__*
            .text.GetNpcAreaPointRouteNode__* .text.RebuildNpcAreaPointGround__*
            .text.ComputeNpcAreaPointYaw__* .text.ComputeNpcAreaPointFacingYaw__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.SampleNpcRouteNodeWindow__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/npc_area_route.cpp.obj(
            .text.AreaRandomFloat__* .text.InitializeNpcAreaRouteStore__*
            .text.GetNpcAreaRouteStoreCount__*))
        KEEP(*/npc_area_route.cpp.obj(
            .text.PrepareNpcAreaRouteStore__* .text.RegisterNpcAreaRouteState__*
            .text.QueueNpcAreaDoorMotion__* .text.InitializeNpcAreaRoute__* .text.StopNpcAreaRoute__*
            .text.ClearNpcAreaRouteForEntry__* .text.DisableNpcAreaRoute__* .text.AreaLaneWidth__*
            .text.AreaLinkedPosition__* .text.AreaTargetReached__* .text.SelectAreaExitDirection__*
            .text.SelectFreeAreaOwner__* .text.ReserveEndpointOwner__* .text.SelectEndpointOwner__*
            .text.SelectClipAreaOwner__* .text.ReserveAreaEntrance__* .text.AreaSegmentParameter__*
            .text.AreaRowParameter__* .text.AreaOpposingLaneOccupied__* .text.DisplaceAreaLane__*
            .text.ReserveAreaLane__* .text.AreaOwnerLaneAvailable__* .text.OccupyAreaOwner__*
            .text.HasOccupiedPartner__* .text.NextInstruction__* .text.PreviousInstruction__*
            .text.FindInstructionEnd__* .text.FindInstructionStart__* .text.ChooseMotionInstruction__*
            .text.BeginAnimationInstruction__* .text.SelectNpcAreaTransitionMotion__*
            .text.ResumeNpcAreaSpecialMotion__* .text.ResolveNpcAreaOwnerAnimation__*))
        . = 0xd9fe0;   KEEP(*/npc_area_route.cpp.obj(
            .text.ResolveNpcAreaAnimation__* .text.ApplyNpcAreaMotion__* .text.QueueAreaMotion__*
            .text.SelectAreaApproachMotion__* .text.QueueAreaOwnerApproach__*))
        KEEP(*/npc_area_route.cpp.obj(.text.SelectAreaExitApproachMotion__* .text.CenterAreaSeatedPosition__*))
        KEEP(*/npc_area_route.cpp.obj(
            .text.QueueAreaOwnerExitMotion__* .text.PrepareAreaOwnerGround__*
            .text.PositionAreaQueueMember__* .text.PositionAreaQueueHead__*
            .text.PositionAreaQueueFollower__* .text.MaintainAreaQueue__* .text.TestNpcForwardCylinder__*))
        KEEP(*/npc_obstruction_dc.c.obj(.text.*))
        KEEP(*/npc_area_route.cpp.obj(
            .text.AreaDoorPathClear__* .text.ClaimAreaEntrance__* .text.PrepareNpcAreaDoor__*
            .text.ActivateNpcAreaRoutes__* .text.GetNpcAreaSpecialMotionFlags__*
            .text.FinishAreaOwnerAnimation__* .text.ApplyAreaOwnerAnimation__*))
        KEEP(*/npc_area_route.cpp.obj(.text.UpdateAreaDistance__* .text.ProbeAreaState__*))
        KEEP(*/npc_area_route.cpp.obj(
            .text.ProbeAreaControlRow__* .text.ProbeAreaOwnerRow__* .text.AreaQueueLength__*
            .text.UpdateNearestAreaProbe__* .text.ReserveAreaProbe__* .text.AreaProbeAhead__*))
        KEEP(*/npc_area_route.cpp.obj(.text.IsAreaProbeAhead__* .text.AreaOwnerProbeAhead__*))
        KEEP(*/npc_area_route.cpp.obj(
            .text.IsAreaOwnerProbeAhead__* .text.PrepareNpcAreaRoutes__* .text.TickNpcAreaRouteState__*
            .text.QueueAreaOwnerArrival__* .text.SettleAreaControlArrival__*
            .text.QueueAreaControlReturn__* .text.AdvanceAreaOwnerExit__* .text.AdmitNpcAreaEntry__*
            .text.StepAreaControlLane__* .text.StepAreaOwnerLane__* .text.HoldAreaLane__*
            .text.TickNpcCrowdAreaState__* .text.TickNpcLocalAreaState__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/model_image_animation_dc.cpp.obj(.text))
        KEEP(*/map_clip_dc.cpp.obj(
            .text.DrawMapModelNodes__* .text.DrawMapModelRoot__* .text.CountMapClipRecords__*
            .text.AddMapCommandCell__* .text.MoveScreenSpaceCellFirst__* .text.BuildMapModelCommandCells__*))
        KEEP(*/map_clip_dc.cpp.obj(.text.BuildMapClipRecords__* .text.AllocForCLIP__*))
        KEEP(*/map_clip_dc.cpp.obj(.text.FindMapWallEndpoints__* .text.PlaceMapWallEndpoints__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/field_depth_dc.cpp.obj(.text.GetMapCellDirectionOffsets__*))
        KEEP(*/object_draw_dc.cpp.obj(.text.camCtrlGetDrawTier__*))
        KEEP(*/field_depth_dc.cpp.obj(.text.GetMapVisibleCellCount__*))
        KEEP(*/object_draw_dc.cpp.obj(
            .text.InitializeObjectDrawNullsub__* .text.GetObjectDrawTaskParameters__*
            .text.OBJ_Object_Callback__*))
        KEEP(*/world_render.cpp.obj(.text.*))
        KEEP(*/object_draw_dc.cpp.obj(.text.DrawWorldObjects__* .text.GetFieldDepthCell__*))
        KEEP(*/map_command_cells_dc.cpp.obj(.text))
        KEEP(*/map_draw_dc.cpp.obj(.text))
        KEEP(*/prop_draw_dc.cpp.obj(.text))
        KEEP(*/object_draw_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/map_load_dc.cpp.obj(
            .text.ResetMapModelDrawCache__* .text.CacheMapCameraDistances__* .text.CacheMapModelEnabled__*
            .text.CacheMapFieldDepth__* .text.CacheMapGridCulling__* .text.MapModelSlotCacheUtil__*
            .text.ClearMapModelSlot__* .text.InitializeMapLightingPlacement__* .text.SetupModel__*
            .text.RegisterPackageMapModel__* .text.SetupOwnedMapModel__* .text.FindFreeMapModelSlot__*
            .text.FindMapModelSlot__* .text.FreeMapModelSlot__* .text.MapModelSlotNullsub__*
            .text.LoadEntryMapLayers__* .text.LoadMapPacks__* .text.LoadMapPackages__*
            .text.LoadMap__* .text.ResetPropReaderSlots__* .text.UpdatePropRoot__*
            .text.RegisterPropReader__* .text.RegisterPackagePropReader__* .text.RemovePropReader__*
            .text.RemovePackagePropReader__* .text.LoadPROP__* .text.ReleasePropReader__*
            .text.LoadPROPs__* .text.GetPropRoot__* .text.SetPropVector3__* .text.GetPropVector4__*
            .text.SetPropHierarchyDisplayFlag__* .text.SetDisplayFlagForProp__*
            .text.HasPropCharacterZeroUpperSignature__* .text.GetMapModelRoot__*
            .text.GetMapModelClipRecords__* .text.SetMapModelClipRecords__* .text.GetMapModelReader__*
            .text.SetMapModelReader__* .text.GetMapModelGridCullingEnabled__*
            .text.SetMapModelGridCullingEnabled__* .text.GetMapModelEnabled__* .text.SetMapModelEnabled__*
            .text.GetMapModelHeight__* .text.SetMapModelHeight__* .text.GetMapModelPosition__*
            .text.SetMapModelSlotPosition__* .text.SetMapModelSlotRotation__* .text.GetMapModelRotationY__*
            .text.GetMapModelAlpha__* .text.SetMapModelAlpha__* .text.GetMapModelWeatherLightingOverride__*
            .text.EV_AssignLightParams__* .text.ReadMapPackCount__* .text.ReadMapAreaOverride__*
            .text.ReadMapBlockSize__* .text.ReadEntryMapLayers__* .text.ReadMapDisabledLayers__*
            .text.ReadMapPackageMode__* .text.GetMapModelCommandCellCount__*
            .text.SetMapModelCommandCellCount__* .text.GetMapModelCommandCells__*
            .text.SetMapModelCommandCells__* .text.GetMapModelCommandRouting__*
            .text.SetMapModelCommandRouting__* .text.GetMapModelCommandRoutingEnabled__*
            .text.SetMapModelCommandRoutingEnabled__* .text.GetMapModelAlternateTraversalEnabled__*
            .text.SetMapModelAlternateTraversalEnabled__* .text.GetMapModelDrawableRecordCount__*
            .text.SetMapModelDrawableRecordCount__* .text.GetMapModelDangerRecordCount__*
            .text.SetMapModelDangerRecordCount__* .text.GetMapModelScreenSpaceRecordCount__*
            .text.SetMapModelScreenSpaceRecordCount__* .text.GetMapModelNearRecordCount__*
            .text.SetMapModelNearRecordCount__* .text.GetMapModelFarRecordCount__*
            .text.SetMapModelFarRecordCount__* .text.GetMapModelType4RecordCount__*
            .text.SetMapModelType4RecordCount__* .text.GetMapModelWallRecordCount__*
            .text.SetMapModelWallRecordCount__* .text.GetMapModelWallCRecordCount__*
            .text.SetMapModelWallCRecordCount__* .text.GetMapLightingPlacementActive__*
            .text.SetMapLightingPlacementActive__* .text.GetMapLightingPlacementEnabled__*
            .text.SetMapLightingPlacementEnabled__* .text.GetMapLightingPlacementPosition__*
            .text.SetMapLightingPlacementPosition__* .text.SetMapLightingPlacementRotation__*
            .text.GetMapLightingPlacementRotation__* .text.GetMagicRoomFlag__*
            .text.AttachMapLightingPlacement__*))
        KEEP(*/map_clip_dc.cpp.obj(.text.SetMapCellSize__* .text.GetMapCellScale__* .text.LoadOwnedMapModel__*))
        KEEP(*/map_load_dc.cpp.obj(
            .text.GetMapModelReaderMask__* .text.HasMapModelReader__*
            .text.AllocateGeometryLightPositionScratch__* .text.RestoreGeometryLightPositionScratch__*
            .text.AssignLightForMapLayer__*))
        KEEP(*/lighting_geometry_dc.cpp.obj(.text.*))
        KEEP(*/map_load_dc.cpp.obj(
            .text.SetupLightConfig__* .text.SetDefaultVSByIndex__*
            .text.SetMapModelDataDefaultVertexShader__* .text.SetDefaultVS__*
            .text.GetMapModelDefaultVSIndex__* .text.GetPropLightingTraversalResult__*
            .text.SetMapModelVertexShaderType__* .text.GetMapModelVertexShaderType__*
            .text.UpdateWindForFlag__* .text.BakeMapNodeVertices__* .text.MarkSharedMapMesh__*
            .text.MarkSharedMapMeshForced__* .text.MarkSharedMapMeshes__* .text.InitializeMapVertexCache__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/system_modules_dc.cpp.obj(.text.ModuleNoOp__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/osage.cpp.obj(
            .text.mtAssignOsage__* .text.AllocateOsageNodeTree__* .text.AllocateOsageNode__*
            .text.ReadOsageParameters__* .text.OsageUpdateNullsub__* .text.OsageCleanup__*))
        KEEP(*/osage.cpp.obj(
            .text.CleanupOsageNodes__* .text.toggleOsagFlags__* .text.FindOSAG__* .text.SetOsageMode__*
            .text.UpdateCharacterOsage__* .text.ProcessNodeTree__* .text.SaveParentTransforms__*
            .text.ChildOwnsTransform__* .text.StrandSpringTransform__* .text.HairStrandTransform__*
            .text.ObjectWindTransform__* .text.WeatherWindTransform__* .text.DelayedWeatherTransform__*
            .text.OscillationTransform__* .text.SimpleWindTransform__*
            .text.SimpleWindTransformNoCollision__* .text.ResetTransform__* .text.BeginResponse__*
            .text.MotionMagnitude__* .text.Spring__* .text.AdvancePhase__* .text.BuildTransform__*
            .text.ViewSpaceFromEuler__* .text.GetDefaultOsageCollisionPoints__*
            .text.PlaceSpringEndpoint__* .text.GetOsageWind__* .text.GetOsageWindUnclamped__* .text.Noise__*))
        . = 0xe9600;   KEEP(*/arcade_rankings_dc.cpp.obj(.text.*))
        . = 0xe9800;   KEEP(*/system_modules_dc.cpp.obj(.text.OutRunVblankNullsub__*))
        . = 0xe9820;   KEEP(*/system_modules_dc.cpp.obj(.text.GameOutRunModuleCallback__*))
        FILL(0);
        . = 0xe9e60;
        FILL(0x09000900);
        KEEP(*/event_overlay.cpp.obj(.text.InitializeEventExecutionRegions__*))
        KEEP(*/event_overlay.cpp.obj(.text.LoadAreaFunc_Wrapper_0__* .text.GetEventExecutionRegion__*))
        KEEP(*/event_overlay.cpp.obj(.text.shenLoadEventFrom__*))
        KEEP(*/event_overlay.cpp.obj(.text.scenFreeEvent__* .text.scenFreeEventByIndex__*))
        KEEP(*/event_overlay.cpp.obj(
            .text.GetAreaSlotName__* .text.shenGetAreaSlotByName__* .text.ExecuteAreaMainFunction__*
            .text.ExecuteCurrentAreaMainFunction__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/input_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pad_control_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/pak_dc.cpp.obj(.text.ComparePakNames__*))
        KEEP(*/pak_dc.cpp.obj(.text.ComparePakNamesN__*))
        KEEP(*/pak_dc.cpp.obj(.text.BuildPakFilename__* .text.GetPakEntryName__* .text.BuildAfsPakName__*))
        KEEP(*/package.cpp.obj(.text.*))
        KEEP(*/pak_dc.cpp.obj(.text.FindPakEntryByType__* .text.OpenPakLooseRead__*))
        KEEP(*/pak_dc.cpp.obj(.text.ClosePakRead__* .text.OpenPakAfsRead__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.LoadPakTextures__* .text.LoadPakResources__* .text.ReleasePakTextures__*
            .text.ReleasePakResources__* .text.FreePakSlotStorage__* .text.LoadPackageFieldData__*))
        KEEP(*/author_controller_dc.cpp.obj(.text.LoadPackageAuthor__*))
        KEEP(*/pak_dc.cpp.obj(.text.LoadPackageLightData__*))
        KEEP(*/pak_dc.cpp.obj(.text.InstallEventOverlay__*))
        KEEP(*/pak_dc.cpp.obj(.text.LoadPackageMotionBank__* .text.LoadPackageMotionPropBank__*))
        KEEP(*/search_state_dc.cpp.obj(.text.LoadPackageSearchData__* .text.LoadPackageLockData__*))
        KEEP(*/model_clone.cpp.obj(.text.LoadPackageCharacterModel__*))
        KEEP(*/map_load_dc.cpp.obj(.text.LoadPackageMapModel__* .text.LoadPackageProp__*))
        KEEP(*/pak_dc.cpp.obj(.text.LoadPackageCharacters__* .text.ReleasePackageFieldData__*))
        KEEP(*/author_controller_dc.cpp.obj(.text.ReleasePackageAuthor__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.ReleasePackageLightData__* .text.ReleasePackageEventScript__*
            .text.ReleasePackageMotionBank__* .text.ReleasePackageMotionPropBank__*))
        KEEP(*/search_state_dc.cpp.obj(.text.ReleasePackageSearchData__* .text.ReleasePackageLockData__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.ReleasePackageBuffer__* .text.ReleasePackageMapModel__* .text.ReleasePackageProp__*
            .text.ReleasePackageCharacters__*))
        KEEP(*/pak_dc.cpp.obj(.text.ResetPakSlot__* .text.ResetPakAfsPartition__* .text.AllocatePakSlot__*))
        KEEP(*/pak_dc.cpp.obj(.text.GetPakSlotIndex__* .text.GetNextReadyModelPackage__*))
        KEEP(*/pak_dc.cpp.obj(.text.PakLoadCallback__* .text.LoadMapPackage__*))
        KEEP(*/pak_dc.cpp.obj(.text.PakLoadTaskEntry_Enqueue__* .text.FreePakLoadTask__*))
        KEEP(*/pak_dc.cpp.obj(.text.RequestMapPackage__Q27shenmue2s2PCcT1))
        KEEP(*/pak_dc.cpp.obj(.text.RequestMapPackage__Q27shenmue2s2PCcT1Ui))
        KEEP(*/pak_dc.cpp.obj(
            .text.ReadPakFileFromDirectory__* .text.FreePakSlot__* .text.CancelPakSlot__*
            .text.pakLoadFlush__* .text.RequestPakFromAfs__Q27shenmue2s2PQ37shenmue2s215PakAfsPartitionll))
        KEEP(*/pak_dc.cpp.obj(
            .text.RequestPakFromAfsWithAllocation__*
            .text.RequestPakFromAfs__Q27shenmue2s2PQ37shenmue2s215PakAfsPartitionllUi .text.MountPakAfs__*
            .text.UnmountPakAfsPartition__*
            .text.IsPakSlotIdle__* .text.GetPakReadiness__* .text.FindPakByEntryName__*
            .text.FindPakInAfs__* .text.GetIdlePakEntryName__* .text.FileLoader__* .text.GetPakFileSize__*
            .text.GetPakEntryNameByType__* .text.GetIdlePakSoundTable__* .text.LoadGameModel__*
            .text.FindPakContainingEntryData__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.FindRetainingModelPackage__* .text.GetPakAllocationName__* .text.FindPackageDynamicMap__*))
        KEEP(*/pak_dc.cpp.obj(.text.FindPakEventCamera__*))
        KEEP(*/pak_dc.cpp.obj(.text.GetPakLoadTaskDataPointer__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.pakLoad__* .text.GetPakLoadBuffer__* .text.pakLoadGetNext__*
            .text.GetSelectedPakPackage__*))
        KEEP(*/pak_dc.cpp.obj(
            .text.SetNewPakLoadedBuffer__* .text.PakLoadWait__* .text.GetReadyPakMapHandles__*
            .text.SetupPakSpace__* .text.GetPakLoadBudget__* .text.GetPakLoadParams__* .text.GetPakData__*
            .text.GetPakTextureHandles__* .text.GetPakLoadFlags__* .text.SetPakLoadFlags__*
            .text.PakLoadNullsub0__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pak_dc.cpp.obj(.text.PakLoadNullsub1__*))
        KEEP(*/pause.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/pawn_shop.cpp.obj(.text.GetPawnShopLabel__* .text.GetPawnShopName__* .text.GetPawnShopCount__*))
        KEEP(*/pawn.cpp.obj(.text.LoadPawnData__*))
        KEEP(*/pawn_shop.cpp.obj(
            .text.CreatePAWNShops__* .text.OpenPAWNShop__* .text.IsPAWNShopOpen__* .text.ClosePAWNShop__*
            .text.GetPawnSaleResult__*))
        . = 0xf0120;   KEEP(*/pawn_shop.cpp.obj(.text.CommitPawnSale__* .text.GetPawnSalePrice__* .text.GetPawnAvailableSaleModes__*))
        . = 0xf0480;   KEEP(*/pawn_shop.cpp.obj(
            .text.SetPawnSaleTransition__* .text.GetPawnShopSelectionMode__* .text.PawnShopControl__*))
        KEEP(*/pawn_shop.cpp.obj(.text.UpdatePawnSetSelection__* .text.UpdatePawnItemSelection__*))
        . = 0xf13a0;   KEEP(*/pawn_shop.cpp.obj(
            .text.PawnItemActionSide__* .text.PawnItemActionCursor__* .text.PawnVisibleRowCounts__*
            .text.PawnItemScrolledActionCursor__* .text.PawnShopDraw__*))
        KEEP(*/pawn_shop.cpp.obj(.text.DrawPawnSetPanes__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnHighlight__* .text.PawnSets__*))
        . = 0xf2400;
        KEEP(*/pawn_shop.cpp.obj(.text.PawnCollectedIcon__*))
        KEEP(*/pawn_shop.cpp.obj(.text.InitPawnshopUIElement__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnActionButtons__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnArrows__* .text.PawnSingleItems__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnSingleItemDetails__* .text.CalculatePawnSelectedItemsPrice__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnPaneBackground__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnCheckerBackground__* .text.PawnPaneEdges__* .text.PawnPaneTitle__*))
        KEEP(*/pawn_shop.cpp.obj(.text.SetPawnEdgeUV__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnUnderline__* .text.FindPawnShop__*))
        KEEP(*/pawn.cpp.obj(.text.GetPawnShopSet__*))
        KEEP(*/pawn_shop.cpp.obj(.text.LoadPawnFile__*))
        KEEP(*/pawn.cpp.obj(.text.BuildPawnSetAvailability__*))
        KEEP(*/pawn.cpp.obj(.text.SortPawnSetAvailability__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnPulseColour__* .text.PlayPawnInputSound__*))
        KEEP(*/pawn_shop.cpp.obj(.text.PawnShopRelease__* .text.CleanupPawnSale__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/conversation_stream_dc.cpp.obj(.text.InitializeStreamingAudio__* .text.StreamingAudioErrorNullsub__*))
        KEEP(*/conversation_stream_dc.cpp.obj(
            .text.FinishStreamingAudio__* .text.CloseAllAudioFiles__* .text.UpdateStreamingAudio__*
            .text.AllocateConversationStreamBuffers__* .text.AllocateConversationVoice__*
            .text.ReleaseConversationVoice__*))
        KEEP(*/conversation.cpp.obj(.text.StopConversationStream__*))
        KEEP(*/conversation_stream_dc.cpp.obj(
            .text.StartConversationStream__* .text.IsConversationStreamActive__*
            .text.SetConversationStreamPauseState__*))
        KEEP(*/conversation.cpp.obj(.text.GetConversationStreamPauseState__* .text.SetConversationStreamVolume__*))
        KEEP(*/conversation_stream_dc.cpp.obj(
            .text.GetConversationStreamVolume__* .text.SetConversationStreamPitch__*
            .text.SetConversationStreamCameraCode__* .text.UpdateConversationStream__*
            .text.ReadConversationPacket__* .text.ReleaseConversationPacket__*
            .text.IsConversationPacketReadPending__*))
        KEEP(*/audio_partition_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player_state_dc.cpp.obj(.text.InitializePlayerRuntimeStorage__* .text.InitializePlayerSystem__*))
        KEEP(*/player_state_dc.cpp.obj(.text.InitializePlayerRuntime__* .text.plymSetDefaultFlags__*))
        KEEP(*/player.cpp.obj(.text.InitializePlayerModelState__* .text.AttachPlayerModel__*))
        KEEP(*/hlib.cpp.obj(.text.GetPointerFromDynamicHeapOffsetBase__*))
        KEEP(*/player.cpp.obj(.text.AttachPlayerModelInternal__*))
        KEEP(*/player.cpp.obj(.text.PlayerModelUpdate__*))
        KEEP(*/player_movement.cpp.obj(.text.SynchronizePlayerModelState__* .text.plymUpdateSinMotionCounter__*))
        KEEP(*/player_companions.cpp.obj(.text.UpdatePlayerPartyCompanions__*))
        KEEP(*/player_movement.cpp.obj(.text.plymUpdateLockOnCharacter__* .text.UpdatePlayerIntersectionFlag__*))
        KEEP(*/player.cpp.obj(.text.UpdatePlayerDisplayAlpha__*))
        KEEP(*/player_input.cpp.obj(.text.plymUpdateDirectionHoldFrames__* .text.plymSampleInput__*))
        KEEP(*/player.cpp.obj(.text.PlayerCameraInputNullsub__*))
        KEEP(*/player_collision.cpp.obj(.text.plymProbeMovementCollision__* .text.plymProbeDesiredYawCollision__*))
        KEEP(*/player_movement.cpp.obj(
            .text.plymProbeSpeedRatio__* .text.UpdatePlayerDeltaSpeedRatio__*
            .text.UpdateTargetWorldMovementGate__* .text.UpdatePlayerMovementCollision__*))
        KEEP(*/player_input.cpp.obj(
            .text.plymComputeTurnInput__* .text.plymUpdateLookAround__* .text.plymUpdateCameraInput__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdatePlayerInterpolation__*))
        KEEP(*/player_input.cpp.obj(.text.UpdatePlayerYawFromInput__*))
        KEEP(*/player_collision.cpp.obj(
            .text.plymUpdateGroundBoundaryTurn__* .text.plymUpdateCollisionTurnActivation__*
            .text.plymUpdateCollisionTurnLatch__* .text.plymResolveCollisionTurn__*))
        KEEP(*/player_collision.cpp.obj(.text.flddRaycastScene__*))
        . = 0xf9840;
        KEEP(*/player_collision.cpp.obj(.text.plymRaycastFromModel__* .text.plymResolveCollisionSteering__*))
        KEEP(*/player_collision.cpp.obj(.text.plymMatchCharacterSpeed__*))
        KEEP(*/player_probe_dc.S.obj(.text))
        KEEP(*/player_collision.cpp.obj(.text.plymProbeSideWalls__* .text.plymConstrainMovementContextYaw__*))
        KEEP(*/player_placement.cpp.obj(
            .text.plymUpdateMotionInputState__* .text.plymUpdatePlacementInputState__*
            .text.plymSelectActiveMovementMode__* .text.plymResolveMovementMode__*))
        KEEP(*/player_input.cpp.obj(.text.plymUpdateLookTarget__*))
        KEEP(*/player_input.cpp.obj(.text.plymUpdateAutomaticLook__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdatePlayerMovement__* .text.UpdateExternalPlayerMovement__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdateReachedPlayerYawWriteback__*))
        KEEP(*/player_placement.cpp.obj(
            .text.plymUpdateRegionInteraction__* .text.plymUpdateSpecialMode__*
            .text.plymBuildAuthorPlacementContext__* .text.plymBuildInteractionPlacementContext__*))
        . = 0xfd6a0;   KEEP(*/player_movement.cpp.obj(.text.PreparePlayerMovementContext__*))
        KEEP(*/player_placement.cpp.obj(
            .text.plymUpdatePlacementNode__* .text.plymUpdatePlacementChain__*
            .text.plymUpdateAuthorPlacementTarget__* .text.plymUpdateInteractionPlacementTarget__*))
        KEEP(*/player_placement.cpp.obj(.text.plymUpdateScriptedPlacementTarget__* .text.plymUpdateLockOnMovement__*))
        KEEP(*/player_placement.cpp.obj(.text.plymGetApproachStepDistance__* .text.plymResolvePlacementMovement__*))
        KEEP(*/player_movement.cpp.obj(.text.ClearPlayerPlacementHistory__*))
        KEEP(*/player_placement.cpp.obj(.text.plymRecordPlacementHistory__* .text.plymGetPlacementFromHistory__*))
        KEEP(*/player_movement_dc.cpp.obj(.text.InitializePlayerMovementController__*))
        KEEP(*/player_movement.cpp.obj(
            .text.UpdatePlayerIdleRequest__* .text.UpdatePlayerStartRequest__*
            .text.UpdatePlayerLocomotionRequest__* .text.UpdatePlayerStopRequest__*
            .text.UpdatePlayerReverseRequest__* .text.UpdatePlayerTurnRequest__*
            .text.UpdatePlayerDefaultRequest__* .text.UpdatePlayerScriptedMotionRequest__*
            .text.UpdatePlayerCopyMovementRequest__* .text.ExecutePlayerMovement__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdatePlayerTargetYaw__* .text.ResolvePlayerRootYawMode__*))
        KEEP(*/player_held.cpp.obj(.text.IsHeldTransitionReady__*))
        KEEP(*/player_movement.cpp.obj(.text.IsMovementGateExemptState__*))
        KEEP(*/player_placement.cpp.obj(.text.plymIsInteractionPlacementBlocked__*))
        KEEP(*/player_input.cpp.obj(.text.camCtrlGetPitchYawWithOffsetsFrom__*))
        KEEP(*/player.cpp.obj(.text.InitializePlayerSceneContexts__*))
        KEEP(*/player_held.cpp.obj(.text.plymUpdateDuringSearchRequest__* .text.plymUpdateHeldState__*))
        KEEP(*/player_held.cpp.obj(.text.*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymSetSceneContext__*))
        KEEP(*/player_movement.cpp.obj(.text.plymSetRequestedSceneContext__*))
        KEEP(*/character_control_constructor_dc.cpp.obj(.text))
        KEEP(*/player_state_dc.cpp.obj(.text.plymSetFlags__* .text.plymGetCurrentFlags__*))
        KEEP(*/player_flags_dc.cpp.obj(.text))
        KEEP(*/player_movement.cpp.obj(.text.GetPlayerTargetWorldPosition__Q27shenmue2s2PQ27shenmuet8Vector3T1Zf))
        KEEP(*/player_input.cpp.obj(.text.camCtrlQueryPitchYaw__*))
        KEEP(*/player_ground_state_dc.cpp.obj(.text.plymUpdatePlayerSearchLocation__*))
        KEEP(*/player_ground_state_dc.cpp.obj(.text.playerGetRotY__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.ctrlGetLookOverlayWeight__*))
        KEEP(*/player_input.cpp.obj(.text.ctrlSetLookOverlayWeight__* .text.plymGetLookInputState__*))
        KEEP(*/player_input.cpp.obj(.text.plymSampleLookInput__* .text.plymResetLookAngles__*))
        KEEP(*/player_state_dc.cpp.obj(.text.plymGetLookZoomScale__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymSetSpecialMode__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymGetSpecialMode__* .text.shenToggleAreaFlags__*))
        KEEP(*/player_game_flags_dc.cpp.obj(.text.GetPlayerAreaControlState__*))
        KEEP(*/player_movement.cpp.obj(
            .text.plymIsMotionInputState__* .text.plymSetPlacementRootTarget__*
            .text.plymExchangeExternalMovementState__*))
        KEEP(*/player_control_enabled_dc.cpp.obj(.text.*))
        KEEP(*/map_event_character_dc.cpp.obj(.text.*))
        KEEP(*/player_game_flags_dc.cpp.obj(.text.SetPlayerGameFlags__* .text.EV_setHoldStatesFlagsEx__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.EV_setHoldStatesFlags__*))
        KEEP(*/player_movement.cpp.obj(.text.EV_plymSetSceneContext__*))
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.BuildTargetDateFromFrameClock__* .text.EV_plymRequestSceneContext__*
            .text.plymAdvanceTime__* .text.plymGetAreaExitState__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymRequestRetryScene__* .text.plymRequestClockSet__*))
        KEEP(*/player.cpp.obj(.text.plymScheduleOneShotFlagCallback__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymScheduleCycleFlagCallback__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymSetCallback__* .text.plymIsRetrySceneStepPending__*))
        KEEP(*/player_state_dc.cpp.obj(.text.plymConsumeFlags8__*))
        KEEP(*/player_held_air_dc.cpp.obj(.text.*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymIsSearchBlocked__*))
        KEEP(*/player_game_flags_dc.cpp.obj(.text.plymIsSearchable__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymFinishRegionInteraction__*))
        KEEP(*/player_input.cpp.obj(.text.plymIsLookAllowed__*))
        KEEP(*/player_ground_state_dc.cpp.obj(.text.plymGetSpeedZ__* .text.plymGetInterpolationValue__*))
        KEEP(*/player_movement.cpp.obj(.text.plymIntersectionTest__* .text.plymCanEvaluateSearchTargets__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymBeginSpecialMode__* .text.plymEndSpecialMode__*))
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.plymSetSpecialModeTargetPosition__* .text.plymClearSpecialModeTargetLock__*))
        KEEP(*/player_movement.cpp.obj(
            .text.plymSetSpecialModeTargetCharacter__* .text.plymRequestSpecialModeTarget__*
            .text.plymCancelSpecialModeTarget__* .text.plymIsSpecialModeTargetRequested__*))
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.plymBeginSpecialTargetMotionSequence__* .text.plymContinueSpecialTargetMotionSequence__*))
        KEEP(*/player_input.cpp.obj(.text.*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymRequestSpecialPoseSequence__*))
        KEEP(*/player_movement.cpp.obj(.text.plymIsAuthorTargetActive__* .text.plymIsSpecialModeFlag800__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymIsInterpolationActive__*))
        KEEP(*/player_ground_state_dc.cpp.obj(
            .text.plymGetAuxiliaryState__* .text.plymGetLimitingCollisionCharacter__*
            .text.plymGetLimitingCollisionDistance__*))
        KEEP(*/player_movement.cpp.obj(.text.plymIsPlacementBlockedForParty__*))
        KEEP(*/player_state_dc.cpp.obj(.text.ResetPendingPlayerPersistentState__* .text.plymExportPersistentState__*))
        KEEP(*/player_state_dc.cpp.obj(.text.plymImportPersistentState__*))
        KEEP(*/player_movement.cpp.obj(
            .text.plymDialogueNullsub__* .text.plymDrawDialoguePlacementDebug__*
            .text.plymDialogueModeNullsub__* .text.plymSetDialogueMode__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player_state_dc.cpp.obj(
            .text.ResetPlayerRuntimeWords__* .text.PlayerModuleNullsubA__* .text.PlayerModuleNullsubB__*
            .text.PlayerModuleNullsubC__* .text.PlayerModuleNullsubD__* .text.PlayerModuleNullsubE__*
            .text.PlayerModuleNullsubF__* .text.PlayerModuleNullsubG__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player.cpp.obj(.text.plymInitializeRyoBagState__*))
        KEEP(*/player_companions.cpp.obj(.text.plymApplyPendingRyoBagMode__*))
        KEEP(*/player_companions.cpp.obj(
            .text.plymSelectRyoBagMode__* .text.plymUpdateRyoBagVisibility__* .text.plymUpdateRyoBag__*))
        KEEP(*/player_companions.cpp.obj(.text.plymCreateRyoBagCharacter__*))
        KEEP(*/player_companions.cpp.obj(.text.modelFree__*))
        KEEP(*/player_companions.cpp.obj(.text.ctrlAssignCharaHandlerFor__*))
        KEEP(*/player_control_state_dc.cpp.obj(.text.plymHasRyoBag__*))
        KEEP(*/player_movement.cpp.obj(.text.plymInitializeMotionBinding__*))
        KEEP(*/player_movement_dc.cpp.obj(.text.ResetPlayerMovementController__*))
        KEEP(*/player_movement.cpp.obj(.text.mtwkSampleCurrentRemainingTime__* .text.RequestPlayerMotion__*))
        KEEP(*/player_movement.cpp.obj(
            .text.TryRequestPlayerMotion__* .text.RequestPlayerRestingMotion__* .text.ReachedMotionSpeed__*))
        KEEP(*/player_movement.cpp.obj(
            .text.UpdatePlayerMotionCounters__* .text.CheckPlayerMotionRequest__*
            .text.ConfigurePlayerGaitRequest__* .text.ConfigurePlayerTurnRequest__*
            .text.ConfigurePlayerIdleRequest__*))
        KEEP(*/player_movement.cpp.obj(.text.ConfigurePlayerCycleRequest__* .text.ConfigurePlayerMotionRequest__*))
        KEEP(*/player_movement.cpp.obj(.text.ResolvePlayerRequestedMotion__*))
        KEEP(*/player_movement.cpp.obj(
            .text.SelectPlayerWalkRequestIndex__* .text.SelectPlayerTurnRequestIndex__*
            .text.SelectPlayerReverseRequestIndex__* .text.SelectPlayerDirectionalMotion__*))
        KEEP(*/player_movement_dc.cpp.obj(.text.*))
        KEEP(*/player_movement.cpp.obj(.text.ReachedMotionRootMode__*))
        KEEP(*/player_movement.cpp.obj(.text.plymAdjustControllerGroundTarget__*))
        KEEP(*/player_ground_state_dc.cpp.obj(.text.*))
        KEEP(*/player_collision.cpp.obj(.text.UpdateReachedFloorStairCollision__*))
        KEEP(*/player_collision.cpp.obj(
            .text.ProbeReachedOrdinaryMovementCollision__* .text.PrepareReachedStairPhaseCorrection__*
            .text.ApplyReachedCollisionRootCorrection__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdateReachedRootConsumer__*))
        KEEP(*/player_movement.cpp.obj(.text.GetPlayerGaitRank__* .text.UpdatePlayerCollisionSpeedScale__*))
        . = 0x107060;  KEEP(*/player_movement.cpp.obj(.text.UpdateReachedRootConsumerAndScale__*))
        KEEP(*/player_movement.cpp.obj(.text.UpdatePlayerMovementState__* .text.ApplyPlayerMotionRequestAngles__*))
        KEEP(*/player_movement.cpp.obj(.text.ResetPlayerMotionFlagCursor__*))
        KEEP(*/player_movement.cpp.obj(.text.ProcessPlayerMotionFlagCursor__* .text.UpdatePlayerMountYaw__*))
        KEEP(*/player_movement.cpp.obj(.text.plymGetMovingFrames__* .text.plymGetTurningFrames__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/party_companion.cpp.obj(.text.AttachPartyCompanion__*))
        KEEP(*/party_companion.cpp.obj(.text.UpdatePartyCompanion__*))
        KEEP(*/party_companion.cpp.obj(.text.InitializePartyCompanion__* .text.ReactivatePartyCompanion__*))
        KEEP(*/party_companion.cpp.obj(.text.ConfigurePartyMotion__*))
        KEEP(*/party_companion.cpp.obj(
            .text.PartyIdleMotion__* .text.UpdatePartyCharacterState__* .text.UpdatePartyFollowBehavior__*
            .text.UpdatePartyGuideBehavior__* .text.PartyBehaviorClearFlag__* .text.UpdatePartyBehavior__*))
        KEEP(*/party_companion.cpp.obj(.text.FindPartySeparationTarget__*))
        KEEP(*/party_companion.cpp.obj(
            .text.UpdatePartyStairController__* .text.UpdatePartyMotionController__*
            .text.UpdatePartyControl__*))
        KEEP(*/party_companion.cpp.obj(.text.PreparePartyPlacement__*))
        KEEP(*/party_companion.cpp.obj(.text.PreparePartyFollowPlacement__* .text.PreparePartyGuidePlacement__*))
        KEEP(*/party_companion.cpp.obj(.text.ClearPartyPlayerTrail__*))
        KEEP(*/party_companion.cpp.obj(
            .text.RecordPartyPlayerTrail__* .text.PartyTrailSample__* .text.PartyTrailCount__*
            .text.PartyTrailIndex__* .text.PartyTrailRelative__* .text.FindPartyObstacles__*
            .text.SelectPartyAvoidancePlacement__*))
        KEEP(*/party_companion.cpp.obj(
            .text.UpdatePartyCameraVisibility__* .text.UpdatePartyPlayerProximity__*
            .text.ResetPartyPlacementNearPlayer__* .text.RelocatePartyAlongTrail__*
            .text.RelocatePartyAcrossQronFloor__*))
        KEEP(*/party_companion.cpp.obj(.text.ReleaseCompletedPartyGuideRoute__*))
        KEEP(*/party_companion.cpp.obj(
            .text.AdjustPartyControllerFloor__* .text.InitializePartyGuide__*
            .text.PartyGuideInitializeAdapter__* .text.PickClosestTargetForPlacement__*
            .text.GetPartyGuideRouteIndex__* .text.SetPartyGuideRouteHint__*))
        KEEP(*/party_companion.cpp.obj(
            .text.FindClosestTargetForPlacement__* .text.SamplePartyGuideTarget__*
            .text.SetPartyGuideBackward__* .text.SetPartyGuideDirection__*
            .text.RefreshPartyGuideDirection__* .text.AdvancePartyGuidePartition__*
            .text.SamplePartyGuide__*))
        KEEP(*/party_companion.cpp.obj(.text.AdvancePartyGuide__* .text.SetPartyGuideParameterBound__*))
        KEEP(*/party_companion.cpp.obj(
            .text.PartyGuideEndState__* .text.PartyGuideLaneBounds__* .text.DrawPartyGuideDebug__*
            .text.DrawPartyGuideRouteDebug__* .text.PartyGuideCallbackReinitialize__*
            .text.PartyGuideCallbackBackward__* .text.FindPartyCompanionByName__*
            .text.ActivatePartyCompanion__* .text.FreeInactivePartyCompanion__* .text.ptycCharaUnlock__*
            .text.DeactivatePartyCompanion__* .text.SetPartyNpcRouteReload__*
            .text.SetPartyCompanionRouteReloadFlag__*))
        KEEP(*/party_companion.cpp.obj(
            .text.IsPartyCompanion__* .text.FindPTYCForChara__* .text.SetPartyCompanionActiveBit__*
            .text.SetPartyCompanionMode__*))
        KEEP(*/party_companion.cpp.obj(.text.IsPartyCompanionPlaced__* .text.IsPartyCompanionBehaviorIdle__*))
        KEEP(*/party_companion.cpp.obj(
            .text.CanPartyCompanionEnterScenario__* .text.PausePartyConversation__*
            .text.ResumePartyConversation__*))
        KEEP(*/party_companion.cpp.obj(
            .text.IsPartyCompanionOnStairs__* .text.SetPartyCompanionFlag2__*
            .text.SetPartyCompanionFlag2000__*))
        KEEP(*/player_placement.cpp.obj(.text.plymGetAuthorPlacementYaw__*))
        KEEP(*/player_companions.cpp.obj(.text.GetPartyCompanionRouteIndex__*))
        KEEP(*/player_companions.cpp.obj(.text.plymGetPartyAuthorStatus__*))
        KEEP(*/party_companion.cpp.obj(.text.RequestPartyCompanionPosition__*))
        KEEP(*/party_companion.cpp.obj(
            .text.FindNavigationPartyCompanion__* .text.FindPartyCompanionAtDoor__* .text.PTYCUtils__*
            .text.PartyGuideCallbackInitialize__* .text.PartyGuideCallbackPick__*
            .text.PartyGuideCallbackFind__* .text.PartyGuideCallbackSampleTarget__*
            .text.PartyGuideCallbackEndState__* .text.PartyGuideCallbackDirection__*
            .text.PartyGuideCallbackRouteHint__* .text.PartyGuideCallbackSample__*
            .text.PartyGuideCallbackAdvance__* .text.PartyGuideCallbackLaneBounds__*))
        KEEP(*/party_companion.cpp.obj(
            .text.ResetPartyCompanionTransition__* .text.ExportPartyCompanionTransition__*
            .text.ImportPartyCompanionTransition__*))
        KEEP(*/party_companion.cpp.obj(
            .text.GetPartyCompanionTransitionPending__* .text.PartyCompanionTransitionNullsub1__*
            .text.PartyCompanionTransitionNullsub2__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/easy_option_state_dc.cpp.obj(.text.EnqueueESOP__* .text.ClaimCachedFacialModelSlot__*))
        KEEP(*/story_state.cpp.obj(
            .text.FindCachedFacialModelIndex__* .text.ReleaseCachedFacialModel__*
            .text.UnloadCachedFacialModel__* .text.ResetCachedFacialModels__*
            .text.LoadCachedFacialModel__*))
        KEEP(*/easy_option_state_dc.cpp.obj(.text.*))
        KEEP(*/story_state.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pre_pad_control_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/qron_transition_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(.text.SetShowQteFlagForButtonType__* .text.SetQteButtonState__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.ResetQuickIconState__* .text.SetShowQteFlag__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.InitQuickIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CtrlQuickIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.UpdateQuickIconSingleButton__* .text.UpdateQuickIconSplitDirections__*
            .text.InitializeQuickIconSprite__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.UpdateQuickIconBlink__* .text.DrawQuickIcon__* .text.GetCurrentQteStatus__*
            .text.GetQuickIconLoadingReleaseState__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.PlayQuickIconResult__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/npc_package_routes.cpp.obj(.text.RequestNpcRouteTurn__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.npcGetCanInteract__* .text.IsNpcRouteReady__* .text.IsNpcRouteContextMoving__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.SetNpcScriptRouteFlag__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.ComputeNpcRouteStride__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.SetNpcLocomotionScale__* .text.SetNpcScriptRouteSpeed__*
            .text.SetNpcRouteScenePosition__* .text.SetNpcRouteMoveFlags__* .text.BindNpcRouteMotionWork__*
            .text.InitializeNpcLocomotionProfile__* .text.SetNpcRouteMotionState__*
            .text.SetNpcRouteFollowing__* .text.ResetNpcRouteAvoidance__* .text.ResetNpcScriptContext__*
            .text.StopNpcScriptRoute__* .text.RebuildNpcRouteContextAfterReload__*
            .text.GetNpcRouteMotionMode__* .text.GetNpcScriptRouteTable__* .text.HasNpcRouteNodeFlags__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.GetNpcRouteAvoidanceSide__* .text.GetNpcRouteCurrentStep__*
            .text.IsNpcSpecialTargetWithinRange__* .text.npcSetAreaName__*
            .text.IsInsideNpcNoSpawnRadius__* .text.LoadNPCFiles__* .text.InitializeNpcRouteContext__*
            .text.RefreshNpcScriptRouteMotion__* .text.RestartNpcAreaRouteContext__*
            .text.ResetNpcRouteContext__* .text.InitializeNpcRouteMotion__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.InitializeNpcAreaMovement__* .text.StartNpcScriptAreaRoute__*
            .text.InitializeNpcMovement__* .text.EnterNpcRoute__* .text.BuildNpcRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.UpdateNpcRouteWindow__* .text.BindNpcRouteWindow__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.TickNpcPausedRoute__* .text.UpdateNpcSpecialRouteQueryState__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.ResumeNpcRouteAfterSceneChange__* .text.TransformNpcPointToYawFrame__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.TickNpcDoorEgress__* .text.AdvanceNpcRouteByDistance__*
            .text.AdvanceEstimatedNpcRouteByDistance__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.MeasureNpcRouteParameterDistance__* .text.QueryNpcRouteGeometry__*
            .text.GetNpcRouteSegmentLength__* .text.GetNpcRouteLaneBounds__*
            .text.BuildNpcRoutePointFrame__* .text.ComputeInitialNpcLaneOffset__*
            .text.InterpolateNpcRouteLanes__* .text.LoadNpcRouteLanes__* .text.AdvanceUnstreamedNpcRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.GetNpcRoutePointYaw__* .text.CheckNpcStairApproach__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.OffsetNpcRoutePosition__* .text.TickNpcRouteApproach__*
            .text.ResetNpcRouteAvoidanceCandidates__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.DescribeNpcRouteAvoidanceCandidate__* .text.InsertNpcRouteAvoidanceCandidate__*
            .text.FilterNpcRouteAvoidanceCandidate__* .text.ResolveNpcRouteAvoidanceBlock__*
            .text.UpdateNpcRouteAvoidance__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.UpdateNpcAmbientLook__* .text.SampleNpcRouteWindow__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.SampleNpcRouteTangent__* .text.SampleAndOffsetNpcRouteTarget__*
            .text.UpdateLinkedNpcRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.TickNpcRouteMovement__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.TickNpcRouteTraversal__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.TickNpcDoorIngress__* .text.RequestNpcRouteMotion__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.DetectNpcRouteStair__* .text.TickNpcRouteStair__* .text.FindNpcRoutePath__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.GetNpcRouteSearchPoint__* .text.SearchNpcRouteNodes__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.FindNearestNpcParameter__* .text.FindNearestNpcRouteParameter__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.GetNpcRouteStartParameter__* .text.GetNpcRouteEndParameter__* .text.MoveForNpcInData__*
            .text.QueryNpcAreaSceneCheck__* .text.ReleaseNpcScriptRouteOwner__*
            .text.RequestNpcSceneRoute__* .text.RequestScenarioNpcSceneRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.FinishNpcRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.TickNpcRouteStateContext__* .text.GetNpcRouteLowParameter__*
            .text.GetNpcRouteHighParameter__* .text.GetNpcRouteCurrentParameter__*
            .text.GetNpcRouteMaximumParameter__* .text.EstimateNpcRouteParameter__*
            .text.GetNpcRouteStride__*))
        KEEP(*/npc_package_routes.cpp.obj(.text.SampleNpcRoute__*))
        KEEP(*/npc_package_routes.cpp.obj(
            .text.GetNpcAreaRestrictionCount__* .text.GetNpcAreaRestriction__*
            .text.CaptureNpcRouteSeedData__* .text.RestoreNpcRouteSeedData__*))
        KEEP(*/reflector_board.cpp.obj(
            .text.ResetReflectorBoardState__* .text.SetReflectorBoardActive__*
            .text.ResetReflectorBoardMode__* .text.GetReflectorBoardSector__*
            .text.SetReflectorBoardDefaultValues__*
            .text.SetReflectorBoardValues__Q27shenmue2s2PQ37shenmue2s29CharacterPCQ27shenmue7Vector4
            .text.GetReflectorBoardValues__* .text.SetReflectorBoardLightMode__*))
        KEEP(*/reflector_board_light_dc.cpp.obj(.text))
        KEEP(*/reflector_board_draw_dc.cpp.obj(.text))
        KEEP(*/reflector_board.cpp.obj(.text.UpdateReflectorBoardParams__*))
        KEEP(*/reflector_board.cpp.obj(
            .text.AttachReflectorBoardComponent__* .text.DrawReflectorBoardContext__*
            .text.SetReflectorBoardCoreCallback__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/area_jump_state_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/debug.cpp.obj(
            .text.trapSerialPutReady__* .text.trapSerialInit__* .text.trapSerialSelectBaud__*
            .text.trapSerialSetupTimer__* .text.start_trap_info_log__* .text.trap_info_printf__*
            .text.AM2_assert_trap__* .text.EventAssertNullsub__* .text.EventAssertMessageNullsub__*
            .text.DebugLogToFileRemoved__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/debug.cpp.obj(.text.*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/system_modules_dc.cpp.obj(.text.ResetArcadeRankings__* .text.DecodeArcadeRankingScore__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.EncodeArcadeRankingScore__*))
        KEEP(*/system_modules_dc.cpp.obj(.text.GetArcadeSessionContext__*))
        . = 0x11d320;
        KEEP(*/system_modules_dc.cpp.obj(.text.ArcadeIdleCallback__*))
        KEEP(*/system_modules_dc.cpp.obj(
            .text.RestoreArcadeRenderer__* .text.s2_arcade_cable .text.emuSetNextState__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/sample_module_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/save.cpp.obj(.text.SaveTaskIdle__* .text.SaveScreenUpdate__*))
        KEEP(*/save.cpp.obj(.text.SaveTaskDispatch__* .text.SaveScreenInitialize__*))
        KEEP(*/save.cpp.obj(.text.SelectSaveScreenHelp__* .text.ProcessSaveChoice__*))
        KEEP(*/save.cpp.obj(.text.SaveScreenDiskComplete__*))
        KEEP(*/save.cpp.obj(.text.SaveScreenComplete__* .text.SaveScreenDiskFade__*))
        KEEP(*/save.cpp.obj(
            .text.SaveTaskInitCallback__* .text.SM_Init_Enqueue__* .text.SM_Destroy__*
            .text.StartShowScreenOfId__* .text.IsSaveAllowed__*))
        KEEP(*/save.cpp.obj(
            .text.PrepareResumeData__* .text.DrawSaveGlyph__* .text.DrawSaveScreenMessage__*
            .text.DrawSaveText__*))
        KEEP(*/save.cpp.obj(.text.SetSaveScreenSystemProcessing__*))
        KEEP(*/save.cpp.obj(
            .text.SetSaveScreenWarning__* .text.CheckAllSaveFilesPresent__*
            .text.CheckAllGameSaveFilesPresent__* .text.SaveScreenRun__*))
        KEEP(*/save.cpp.obj(
            .text.SaveScreenFadeOut__* .text.DrawSaveSlotList__* .text.UpdateSaveScreenLcd__*
            .text.DrawSaveScreen__* .text.GetSaveScreenBackupStatus__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player_config_dc.cpp.obj(
            .text.ResetNewGameConfiguration__* .text.ResetNativePlayerStats__*
            .text.InitializeCombatStatistics__* .text.ResetItemInventoryState__* .text.InitItems__*
            .text.SetSubtitleSettingEnabled__* .text.GetSubtitleSettingEnabled__*
            .text.SetVoiceSettingEnabled__* .text.GetConversationPlaybackEnabled__*
            .text.ResetConfigurationNullsub__*))
        KEEP(*/save.cpp.obj(.text.GetSaveScreenLanguage__*))
        KEEP(*/player_config_dc.cpp.obj(
            .text.SetConfigurationUnknown08__* .text.IsAreaJumpEnabled__* .text.ApplyS2DialogueMode__*
            .text.GetS2DialogueMode__* .text.SetNormalTriggerMapping__* .text.GetNormalTriggerMapping__*
            .text.ApplyS2TitleLogoFlag__* .text.GetS2TitleLogoFlag__* .text.GetS2ControlMode__*
            .text.ApplyS2ControlMode__* .text.SetMGOTOSIDAMA__* .text.GetMGOTOSIDAMA__*
            .text.GetOmakeVideoCount__*))
        KEEP(*/player_config_dc.cpp.obj(.text.SetOmakeVideoCount__*))
        KEEP(*/player_config_dc.cpp.obj(
            .text.GetPlayerStats__* .text.SetPlayerStat__* .text.GetSavedMinigameScore__*
            .text.SetSavedMinigameScore__* .text.RecordScenarioTalkGroup__*
            .text.ResetPlayerSaveSelections__* .text.GetPlayerSelectionCounter__*
            .text.RecordRecentScenarioTalk__* .text.GetShenmue1SaveAreaId__*))
        KEEP(*/save.cpp.obj(.text.SetSceneInfos__* .text.GetSceneInfos__*))
        KEEP(*/player_config_dc.cpp.obj(
            .text.FindStoryFlagTriple__* .text.ProcessStatisticRequest__* .text.InitializeFrameVars__*
            .text.ResetSavedFrameCounter__* .text.AddFrameCount__* .text.IncrementFrameCount__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/author_controller_dc.cpp.obj(
            .text.ScenarioTaskEntry_Enqueue__* .text.ScenarioTaskEntry_Callback__*
            .text.CreateScenarioCharacterId__* .text.UnassignScenarioCharacter__* .text.scenFindChara__*
            .text.scenGetCharaName__* .text.ctrlGetScenarioChara__* .text.ctrlGetScenarioCharaName__*
            .text.FindScenarioTextOpeningQuote__* .text.IsScenarioTextLineBreak__*
            .text.IsScenarioTextQuote__* .text.IsScenarioLineStartForbidden__*
            .text.GetScenarioTextControlCode__* .text.SCNF_RenderWindowText__*
            .text.SCNF_RenderWindowTextAlternate__* .text.SCNF_Handler__* .text.SCEN_ShowEventMessage__* .text.shenPrepareDialogue__*
            .text.shenAppendDialogue__*))
        KEEP(*/s2/fog.cpp.obj(.text.ForceScenarioSubtitles__*))
        KEEP(*/author_controller_dc.cpp.obj(.text.scenDestroySubtitles__* .text.scenReleaseSubtitleSurface__*))
        KEEP(*/s2/fog.cpp.obj(.text.*))
        KEEP(*/scenario_control_dc.cpp.obj(
            .text.InitializeScenarioActionQueues__* .text.AllocateScenarioActionQueue__*))
        KEEP(*/author_controller_dc.cpp.obj(.text.ResetScenarioActionQueue__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.WriteScenarioActionQueue__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.ReadScenarioActionQueue__*))
        KEEP(*/author_controller_dc.cpp.obj(
            .text.EV_authSceneCtrl__* .text.SetAuthorTableFile__* .text.FindAuthor__*
            .text.SetAuthorCameraPlacement__* .text.AllocateScenarioControl__*))
        KEEP(*/author_controller_dc.cpp.obj(.text.ProcessScenario__* .text.authResetLoadFlag__*))
        KEEP(*/author_controller_dc.cpp.obj(
            .text.RequestAuthorTrackRestart__* .text.RequestAuthorMaskCleanup__* .text.authGetLoaded__*
            .text.Author_GetCurrentFrame__* .text.Author_GetFramesRemaining__* .text.Author_GetTrack__*
            .text.authGetFinished__* .text.SCEX_Reader__* .text.ReadAUTH__* .text.FreeAUTH__*
            .text.UnloadAuthorTableSlot__* .text.SetAuthorFilmBars__* .text.GetAuthorFilmBars__*
            .text.authGetCurrentTask__* .text.ResetAuthorDialogueState__* .text.SetAuthorActorRegionFlag__*
            .text.ClearAuthorMotionCutState__* .text.AuthAnimatedObjectCommand__* .text.AuthCameraCommand__*
            .text.AuthTransformCommand__* .text.AuthSetEntityRotation__* .text.StartAuthorActorMotion__*
            .text.AuthSetLayerLoopStartTime__* .text.SetAuthorMotionFrame__* .text.AuthSetLayerEndFrame__*
            .text.AuthSetExtraFlag__* .text.AuthClearExtraFlag__* .text.AuthSetRegionFlag__*
            .text.SetAuthorMotionSpeed__* .text.AuthGetRootLocalPosition__* .text.AuthGetRootYaw__*
            .text.AuthSetCharacterMotionEnabled__* .text.SampleAuthorMotionRoot__*
            .text.ApplyAuthorMotionPose__* .text.AuthSetRegionFlagForApply__*
            .text.ApplyAuthorCharacterMotion__* .text.AuthFaceCommand__* .text.AuthDialogueCommand__*
            .text.AuthorSoundPan__* .text.AuthSoundCommand__* .text.TickActiveAuthCommands__*
            .text.DispatchAuthCommand__* .text.FindOrCreateAuthorActorContext__* .text.CleanupAuthCommands__*
            .text.authDestroySubtitleConverseData__* .text.SCMS_Enqueue__* .text.UpdateAuthorMotionCutState__*
            .text.Author_Update__* .text.DispatchAuthorTimestampGroup__* .text.InitializeAuthorRuntime__*
            .text.FindAuthorChunk__* .text.RegisterAuthorTracks__* .text.ClearAuthorTableEntry__*
            .text.ClearAuthorTable__* .text.ClearAuthorPackageRecord__* .text.ClearAuthorPackageRecords__*
            .text.GetAuthorTableFile__* .text.LoadAuthorTableSlot__* .text.InitializeAuthorDynamicData__*
            .text.InitializeAuthorDynamicDataForEntry__* .text.Author_UpdateDynamic__*
            .text.FindLastAuthorDynamicCommand__* .text.AuthorDynamicStageControl__*
            .text.AuthorDynamicLightingControl__* .text.AuthorDynamicCharacterDisplay__*
            .text.AuthorDynamicReflectorBoard__* .text.AuthorEyes_Callback__* .text.AuthorDynamicEyes__*
            .text.AuthorDynamicHand__* .text.AuthorDynamicCloth__* .text.AuthorDynamicOsageControl__*
            .text.AuthorDynamicBlur__* .text.AuthorDynamicWaveNullsub__* .text.AuthorDynamicFaceExpression__*
            .text.AuthorDynamicFade__* .text.AuthorDynamicMotionBlendTrack__* .text.AuthorDynamicSmoke__*
            .text.AuthorDynamicFallingParticles__* .text.AuthorParts_Callback__*
            .text.AuthorDynamicParticles__* .text.AuthorDynamicFog__* .text.AuthorDynamicFieldObject__*
            .text.AuthorDynamicShadow__* .text.AuthorDynamicFaceClip__* .text.AuthorDynamicFilter__*
            .text.AuthorDynamicLens__* .text.AuthorDynamicDoor__* .text.AuthorDynamicLightState__*
            .text.AuthorDynamicWrist__* .text.AuthorDynamicPartsLight__* .text.RestoreAuthCharacterStates__*
            .text.RecordAuthCharacterState__* .text.FindAuthCharacterState__*
            .text.SetAuthSavedCharacterFlags__* .text.ClearAuthSavedCharacterFlags__* .text.RecordAuthorDoor__*
            .text.RestoreAuthorDoors__* .text.AuthorMask_Callback__* .text.probeSceneById__*
            .text.authGetLoadedName__* .text.sctlAuthApplyMotion__* .text.PrepareAuthorHands__*
            .text.ExecuteAuthorMusicCommand__* .text.CaptureAuthorMapMasks__* .text.RestoreAuthorMapSlots__*
            .text.FinalizeAuthorSkip__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/author_controller_dc.cpp.obj(.text.AuthorControllerNullsub__*))
        KEEP(*/event_function_table_dc.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/screen_film.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/search_state_dc.cpp.obj(
            .text.init_search_ctrl__* .text.srchInitialize__* .text.srchReadMapTargets__* .text.ReadLOCK__*
            .text.srchPushPopTarget__* .text.srchReadFromData__* .text.ReadSRCH__* .text.SRCHParser__*
            .text.srchUpdateInputBuff__* .text.srchRegisterStaticObject__*
            .text.UpdatePropSearchVisibility__* .text.srchRegisterAndPush__*
            .text.srchHasRegisteredTarget__* .text.SearchControlTask_Callback__* .text.srchUpdate__*))
        . = 0x129380;  KEEP(*/search_state_dc.cpp.obj(
            .text.npcGetFlagFor__* .text.srchUpdateLockOn__* .text.srchComputeLockOn__*
            .text.srchRestoreRyoNpcStates__*))
        KEEP(*/search_state_dc.cpp.obj(
            .text.srchSavePlayerState__* .text.FindSearchTarget__* .text.srchLockTarget__*
            .text.SignModelsForCurrentArea__* .text.shenFreeTempModel__*
            .text.srchIncrementTemporaryModel__* .text.srchStaticApplySearchPosRot__*
            .text.srchLoadSignBoardModelForArea__*))
        KEEP(*/search_state_dc.cpp.obj(
            .text.IsSpecialSignModeForCurrentArea__* .text.RetrieveSearchFlagFromPtr__*
            .text.srchSetTargetEnabled__* .text.srchSetTarget__* .text.srchClearTarget__*
            .text.srchGetActiveTargetPosition__* .text.srchGetActiveTargetYaw__*
            .text.srchGetActiveTargetLockonAngle__* .text.srchHasActiveLockonTarget__*
            .text.srchRequestInhibit__* .text.srchRequestRelease__* .text.srchRequestLockonExit__*
            .text.srchReset__* .text.srchSetLookMode__* .text.srchCheckFlags__* .text.srchGetTargetName__*))
        KEEP(*/search_state_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/search_prop_ik.cpp.obj(.text.srchExecuteCommands__*))
        . = 0x12bc00;  KEEP(*/search_prop_ik.cpp.obj(
            .text.srchProcessSearchIK__* .text.srchGetCurrentTargetName__* .text.srchReadSelectionSounds__*
            .text.FindSearchConfiguration__*))
        KEEP(*/search_prop_ik.cpp.obj(
            .text.SearchCommandEnd__* .text.SearchCommandItem__* .text.SearchCommandFlagRestore__*
            .text.SearchCommandFlagWait__* .text.SearchCommandChangeArea__* .text.SearchCommandFilm__*
            .text.SearchCommandIfStoryFlag__* .text.SearchCommandMessage__* .text.SearchCommandLight__*
            .text.SearchCommandSetInternalFlag__* .text.SearchCommandRandomMessage__*
            .text.SearchCommandDialogue__* .text.SearchCommandRandomDialogue__*
            .text.SearchCommandWaitProp__* .text.SearchCommandButtons__* .text.SearchCommandBindProp__*
            .text.SearchCommandReturnProp__* .text.SearchCommandRestart__* .text.SearchCommandChoices__*
            .text.SearchCommandDisableExamine__* .text.SearchCommandStepFlag__*
            .text.SearchCommandIfInternalFlag__* .text.SearchCommandIfCash__*
            .text.SearchCommandTurnPlayer__* .text.srchClearRandomSearchFlag__*
            .text.srchClearPropIKSlot__* .text.srchResetIK__* .text.srchGetPropIKLookup__*
            .text.srchGetDefaultModelRadius__* .text.srchGetPropIKIndex__* .text.srchIsPropIKSettled__*
            .text.srchIsPropIKMoving__* .text.srchIsPropIKActive__* .text.FindNestedPropMarker__*
            .text.srchPushPropIK__*))
        KEEP(*/search_prop_ik.cpp.obj(
            .text.srchPopPropIK__* .text.srchBindPropIK__* .text.ApplyStagePose__*
            .text.srchFinishPropIKItem__* .text.srchApplyObjectTransform__* .text.ApplyInverseSearchNode__*
            .text.srchApplyPropHierarchyTransform__* .text.srchApplyPropTargetTransform__*
            .text.UpdatePropFromArm__* .text.BuildPropTransforms__* .text.CaptureArmRelativeTransform__*
            .text.CapturePropPivot__* .text.GetStageTangents__* .text.UpdatePropChestAndCamera__*
            .text.RotateHeldProp__* .text.PlaySelectionSound__* .text.srchBeginPropIKReturn__*
            .text.srchRestartPropIK__* .text.SetupPropHandCamera__* .text.srchUpdatePropIK__*
            .text.srchGetEulerAngles__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/author_controller_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_cast_dc.c.obj(.text))
        KEEP(*/character_dc.cpp.obj(.text.scenCreateModel__*))
        KEEP(*/shadow_dc.cpp.obj(
            .text.InitializeDefaultCharacterShadow__* .text.FindCachedShadowModel__*
            .text.CreateShadowModel__* .text.GetSHDS__* .text.LoadShadowSprite__* .text.LoadSYD__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/simm.cpp.obj(.text.SIMM_UppercaseAscii__*))
        KEEP(*/character_table_dc.cpp.obj(.text.*))
        KEEP(*/simm.cpp.obj(
            .text.SIMM_NamesEqual__* .text.SIMM_FindEntry__* .text.SIMM_FindDirectory__*
            .text.SIMM_ResolveFile__*))
        KEEP(*/simm.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.SetSleepActionIcon__* .text.GetSleepActionIconResult__* .text.ShowSleepActionSaveIcon__*
            .text.SetSleepActionIconMode__* .text.GetSleepActionIconSelection__*
            .text.GetSleepActionIconFlags__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.ResetSleepActionDefaultState__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CtrlSleepActionIcon__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.InitializeSleepActionIcon__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.CtrlSleepActionIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.ReleaseSleepActionLabels__* .text.ChooseSleepActionText__*))
        . = 0x132dc0;  KEEP(*/ui_legacy_icons.cpp.obj(.text.DrawSleepActionSelector__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/sound_program.cpp.obj(.text.SoundProgramNullsub__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_EV_LoadAudio))
        KEEP(*/sound_program.cpp.obj(.text.LoadSoundProgramAnyScene__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_LoadSoundProgramWithoutSelectedRecord))
        KEEP(*/sound_table_dc.cpp.obj(.text.LoadSoundProgram__*))
        KEEP(*/sound_program.cpp.obj(.text.GetSoundSequenceSceneCount__*))
        KEEP(*/sound_program.cpp.obj(.text.shenGetCurrentSbt__* .text.GetCurrentSoundSceneIndex__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.ProcessAicaCommand__*))
        KEEP(*/sound_program.cpp.obj(.text.PlayFootstepForNode__*))
        KEEP(*/sound_program.cpp.obj(.text.Loop3DSoundEffect__* .text.ExecuteAicaBankCommand__*))
        KEEP(*/sound_program.cpp.obj(
            .text.FindMaterialSoundCommand__* .text.EV_spmBeginSampleExecute__* .text.spmFadeInBank__*))
        KEEP(*/sound_program.cpp.obj(.text.spmFadeOut__* .text.spmFadeOutBank__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.ResetBankVolumeFades__*))
        KEEP(*/sound_program.cpp.obj(.text.InitAica__* .text.FinishAica__*))
        KEEP(*/sound_program.cpp.obj(.text.GetSystemAudioOutputMode__* .text.SetSystemAudioOutputMode__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.LoadSoundBankForAct__* .text.LoadResizedSoundBank__*))
        KEEP(*/sound_program.cpp.obj(.text.SetSoundBankAllocation__* .text.LoadAicaDriver__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.ReleaseSoundBank__*))
        KEEP(*/sound_program.cpp.obj(
            .text.LoadSoundBankData__* .text.LoadWholeSoundBank__* .text.LoadSoundBankMetadata__*))
        KEEP(*/sound_program.cpp.obj(
            .text.LoadStreamedSoundBank__* .text.CopyMaterialSoundRecords__*
            .text.ReleaseMaterialSoundBank__* .text.CopySampleProgramRecords__*
            .text.ReleaseSampleProgramBank__* .text.IsSoundBankSlotNamed__*))
        KEEP(*/conversation.cpp.obj(.text.SetSoundPaused__* .text.SOND_PlayCdAudio__* .text.SOND_StopCdAudio__*))
        KEEP(*/sound_program.cpp.obj(
            .text.DispatchSoundCommand__* .text.SetSoundDriverCommand__* .text.ExecuteAicaCommand__*
            .text.DispatchChannelSoundCommand__* .text.GetSoundBankPlaybackState__*
            .text.ConsumeSoundDriverEvent__*))
        KEEP(*/sound_program.cpp.obj(
            .text.InitializeMaterialSoundEffects__* .text.RestoreMaterialSoundHandles__*
            .text.AllocateMaterialSoundHandle__* .text.ExecuteMaterialSoundHandleCommand__*
            .text.FreeMaterialSoundHandle__*))
        KEEP(*/sound_program.cpp.obj(.text.FindMaterialSoundBank__* .text.Execute3DSoundCommand__*))
        KEEP(*/sound_program.cpp.obj(
            .text.SetSoundListenerUsesCamera__* .text.Publish3DSoundCommand__*
            .text.UpdateMaterialSoundEffectPosition__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.shenAssignSoundProgramByPtr__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.sndLoadSceneMap__* .text.shenAssignActiveSmp__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.SelectSoundMap__*))
        KEEP(*/sound_program.cpp.obj(.text.SNDP_SoundProgramReader__* .text.GetCurrentBgm__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.ConfigureSoundMap__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.FindSbt__*))
        KEEP(*/sound_program.cpp.obj(
            .text.FindSoundMapSequenceName__* .text.SNDD_Reader__* .text.QueueSoundProgramControl__*))
        KEEP(*/sound_program.cpp.obj(.text.SoundProgramControl_Callback__*))
        KEEP(*/sound_program.cpp.obj(.text.InitializeAmbientSoundProgram__*))
        KEEP(*/sound_program.cpp.obj(
            .text.ResetSelectedSoundProgram__* .text.AdvanceSelectedSoundProgram__*
            .text.UpdateSelectedSoundProgram__*))
        KEEP(*/sound_program.cpp.obj(.text.UpdateVolumeFades__*))
        KEEP(*/sound_program.cpp.obj(
            .text.GetSoundBankFadeVolume__* .text.ResetSampleProgram__* .text.UpdateSampleProgram__*))
        KEEP(*/sound_program.cpp.obj(
            .text.SoundDebugDisplayNullsub__* .text.SampleChannelCommand__*
            .text.SampleChannelBankCommand__*))
        KEEP(*/sound_program.cpp.obj(.text.UpdateSampleProgramDucking__*))
        KEEP(*/event_abi_dc.cpp.obj(
            .text.shenmue_s2_event_BeginPrimarySampleExecution
            .text.shenmue_s2_event_BeginSecondarySampleExecution))
        KEEP(*/sound_table_dc.cpp.obj(.text.StartSampleProgram__*))
        KEEP(*/sound_program.cpp.obj(
            .text.spmSetSampleEnabled__* .text.spmSetSecondarySampleEnabled__*
            .text.SetSampleProgramEnabled__*))
        KEEP(*/sound_program.cpp.obj(.text.GetLoudestSampleProgramRecord__* .text.SelectSampleProgram__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.FindSoundRecord__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.FindSoundRecordInTable__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.CopySoundProgramKey__*))
        KEEP(*/sound_program.cpp.obj(.text.CompareSoundProgramKeys__* .text.SoundPan__* .text.SoundDistanceGain__*))
        KEEP(*/sound_program.cpp.obj(.text.sndClearSceneState__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.sndSaveSceneState__* .text.sndRestoreSceneState__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/footstep.cpp.obj(
            .text.ResolveFootstepGroundToken__* .text.ResolveFootstepMaterialKey__*
            .text.GetSoundEnvironmentFromProperties__*))
        KEEP(*/sound_program.cpp.obj(.text.GetSoundEnvironment__*))
        KEEP(*/footstep.cpp.obj(.text.*))
        KEEP(*/sound_program.cpp.obj(.text.GetSoundMaterialKey__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/sound_program.cpp.obj(.text.SoundProgramObjectNullsub__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.InitSpeakIcon__* .text.InitializeCtrlSpeakIconState__*
            .text.CloseSpeakIcon__Q27shenmue2s2l .text.CtrlSpeakIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.ProcessSpeakSelection__* .text.PrepareSpeakTextSlots__* .text.PrepareSpeakTextSlot__*
            .text.FindFreeSpeakTextSlot__* .text.AcquireCtrlSpeakTextHandle__*))
        . = 0x137660;  KEEP(*/ui_legacy_icons.cpp.obj(
            .text.ReleaseCtrlSpeakTextHandle__* .text.ReleaseSpeakTextSlots__*
            .text.DrawCtrlSpeakSelector__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.shenGetCtrlSpeakIconFlag__* .text.SetupControlSpeakAndUI_Internal__*
            .text.SetupControlSpeakAndUI__* .text.IsCtrlSpeakIconInactive__*
            .text.IsSpeakIconCancellable__* .text.speakSetFlagTo__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.CloseSpeakIcon__Q27shenmue2s2v .text.InspectCtrlSpeakChoicesNullsub__*
            .text.GetCtrlSpeakChoiceWidth__*))
        . = 0x137c40;  KEEP(*/ui_legacy_icons.cpp.obj(.text.DrawActionSelectorTextFrame__* .text.DrawActionSelectorRadial__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_sequence_dc.cpp.obj(
            .text.GetSplineMaxDistinctKeyRun__* .text.GetSplineSegmentBufferSize__* .text.InitializeAuthorSplineTrack__*
            .text.EvaluatePalKeyframes__* .text.DoWideKeyframeCubicHermiteInterpolation__*
            .text.DoKeyframeCubicHermiteInterpolation__*))
        . = 0x138700;  KEEP(*/camera_sequence_dc.cpp.obj(.text.AllocSpline__*))
        KEEP(*/camera_sequence_dc.cpp.obj(.text.EvaluatePalHermiteSegment__*))
        . = 0x138980;  KEEP(*/camera_sequence_dc.cpp.obj(.text.SPLI_Alloc__* .text.HermiteSpline_GetInterpolated3D__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/legacy_sprite.cpp.obj(
            .text.DrawLegacyColourPacket__* .text.DrawLegacySpritePacket__*
            .text.AdjustScreenAspectRatio__* .text.SetScreenQuadBounds__* .text.TransformScreenSpace__*
            .text.DrawLegacyTextureRectangle__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.SubmitLegacyTexturePacket__* .text.ConvertLegacyScreenDepth__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/ui_credits.cpp.obj(.text))
        . = 0x13a2e0;
        FILL(0x09000900);
        KEEP(*/save_load_dc.cpp.obj(
            .text.ResetGameForSaveLoad__* .text.InitializeNewGameFromSaveSlot__*
            .text.LoadGameFromSaveSlot__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/load_title.cpp.obj(.text.ResetTemporaryAreaJumpAuthor__*))
        KEEP(*/load_title.cpp.obj(.text.SetTemporaryAreaJumpAuthor__*))
        KEEP(*/load_title_dc.cpp.obj(.text.InitST_TitleFunc__*))
        KEEP(*/load_title.cpp.obj(
            .text.ST_WaitSubTitle__* .text.ST_FadeInSubTitle_Callback__*
            .text.ST_FadeOutSubTitle_Callback__*))
        KEEP(*/load_title.cpp.obj(
            .text.ST_DrawSubTitle__* .text.Queue_ST_WaitSubTitle__* .text.ST_FadeInSubTitle__*
            .text.ST_FadeOutSubTitle__*))
        KEEP(*/graphics_dc.cpp.obj(.text.LoadLoadScreenSpriteTexture__*))
        KEEP(*/load_title_draw_dc.cpp.obj(.text.DrawLoadingLabel__*))
        KEEP(*/load_title_dc.cpp.obj(.text.scenSetTaskFlags__*))
        KEEP(*/load_title.cpp.obj(.text.ST_LoadTitleFadeIn__*))
        KEEP(*/load_title.cpp.obj(.text.DoLoadStuff__*))
        KEEP(*/load_title.cpp.obj(.text.FindLoadTitle__* .text.LoadFloorTitle__*))
        KEEP(*/load_title_draw_dc.cpp.obj(
            .text.DrawFloorTitle__* .text.DrawFloorNumber__* .text.ST_LoadTitleFadeIn_Main__*))
        KEEP(*/load_title_draw_dc.cpp.obj(.text.DrawLoadNumber__*))
        KEEP(*/load_title.cpp.obj(.text.Queue_ST_LoadTitleFadeIn__*))
        KEEP(*/load_title.cpp.obj(.text.ST_LoadTitleFadeIn_Callback__* .text.ST_LoadTitleFade__*))
        KEEP(*/load_title.cpp.obj(.text.ST_LoadTitleFadeOut_Callback__* .text.LoadTitleFadeIn__*))
        KEEP(*/load_title_dc.cpp.obj(
            .text.ResetLoadingDraw__* .text.SetLoadingDrawFlags__* .text.RetireLoadingDraw__*
            .text.IsLoadingDrawActive__* .text.DrawLoadingSpinner__* .text.DrawLoadingDots__*
            .text.DrawLoadingModes__*))
        KEEP(*/load_title.cpp.obj(.text.EV_ReleaseLoadTitleFade__*))
        KEEP(*/load_title.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.AllocateGuiPtxBacking__* .text.SetupPtxTexture__* .text.PublishLegacyItemLabel__*
            .text.GUI_Tasks_Enqueue__* .text.GetCommonIconTextureCount__*))
        KEEP(*/graphics_dc.cpp.obj(.text.LoadCommonIconSprites__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.FindLegacyCollectionSpriteSlot__* .text.HasLegacyCollectionSpriteSlot__*))
        KEEP(*/legacy_sprite.cpp.obj(
            .text.LoadLegacyCollectionSprites__* .text.ReleaseLegacyCollectionSprites__*
            .text.GetCommonIconTextureIndex__* .text.GetCommonIconTextureHandle__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.GetPadControlData__* .text.DecodeSelectorInput__* .text.AdvanceIconPosition__*
            .text.RetreatIconPosition__* .text.GetParentMenu__* .text.SetNativeGuiActive__*
            .text.iconToggleStateFor__* .text.GetItemSelectionMode__* .text.GetShouldRenderIcons__*
            .text.ToggleRenderIcons__* .text.RetireIconInputSlots__* .text.RetireAllIconInputSlots__*
            .text.RetireIconInputSlot__* .text.padcRefreshCurrentInputs__*
            .text.CloseWristwatchTransitionIcons__* .text.CloseHeldStateIcons__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.PrepareDrawTextureWithMode__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.PrepareDrawTextureWithSecondaryColour__* .text.PrepareDrawTextureWithColour__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.PrepareDrawSimple__* .text.PrepareDrawWithMode__*))
        KEEP(*/ui_legacy_icons.cpp.obj(.text.PrepareDrawSimpleOpaque__* .text.PrepareDrawSimpleBlack__*))
        KEEP(*/legacy_sprite.cpp.obj(
            .text.SetLegacyIconSpritePosition__* .text.SetLegacyIconSpriteScaleAndSize__*
            .text.SetLegacyIconSpriteState__* .text.SetLegacyIconSpriteIcon__*
            .text.InitializeLegacyIconSprite__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.DrawMainIconOverlay__* .text.DrawMainIconItemOverlay__*
            .text.DrawLegacyColourRectAspect__* .text.DrawLegacyColourRect__* .text.shenSubmitQuadsUI__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.DrawSelectorDate__* .text.CheckMainIconItemSelection__* .text.CheckMainIconShortcut__*
            .text.IsMainIconInputAdmitted__* .text.ResetMainIconState__* .text.InitMainIcon_Callback__*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .text.CtrlMainIcon_Callback__* .text.SetItemSelectorClosingState__* .text.RequestTitleMenu__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/telephone_cord.cpp.obj(
            .text.TelephoneCordDrawCallback__* .text.TelephoneCordCallback__*
            .text.ResetTelephoneCordTask__* .text.EnqueueTelephoneCord__* .text.CleanupTelephoneCord__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pal_display_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/legacy_sprite.cpp.obj(.text.ResetTempTextureReferences__* .text.ReleaseTempTextures__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.AllocateTempSprites__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.FreeTempSprites__* .text.GetTempSpriteTextureId__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.GetBorrowedSpriteTexture__* .text.GetTempSpriteTexture__*))
        KEEP(*/legacy_sprite_slot.cpp.obj(.text.RegisterBorrowedLegacySpriteSlot__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.BindTempSprite__*))
        KEEP(*/legacy_sprite_slot.cpp.obj(.text.*))
        KEEP(*/legacy_sprite.cpp.obj(.text.FindBorrowedSpriteSlot__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/texture_dc.cpp.obj(
            .text.InitializeNamedTextureStorage__* .text.FindNamedTexture__Q27shenmue2s2UlUl
            .text.FindNamedTextureIndex__*))
        KEEP(*/texture_dc.cpp.obj(
            .text.FindNamedTexture__Q27shenmue2s2UlUlPPQ37shenmue2s216NamedTextureCellT3
            .text.FindNamedTextureByIndex__* .text.AllocateNamedTextureCell__*
            .text.ReleaseNamedTextureCell__* .text.GetNamedTextureSurface__* .text.LoadNamedTexture__*))
        KEEP(*/texture_cache_dc.cpp.obj(.text.ReleaseTextureIndex__* .text.ReleaseNamedTextureByName__*))
        KEEP(*/texture_dc.cpp.obj(
            .text.ReleaseNamedTexture__* .text.DestroyEffectTextureReferences__*
            .text.FormatNamedTextureName__* .text.LoadAndFindTEXN__* .text.InitializeTextureCellStorage__*
            .text.InitSceneEffects__* .text.ReleaseNamedTexture_Wrapper__* .text.FlushTextureImage__*
            .text.PurgeGeneratedSurfacePixels__*))
        KEEP(*/texture_motion.cpp.obj(.text.texSetMotionFlag__*))
        KEEP(*/texture_motion.cpp.obj(.text.texGetMotionFlag__*))
        KEEP(*/texture_motion.cpp.obj(.text.*))
        KEEP(*/pak_dc.cpp.obj(.text.*))
        KEEP(*/texture_dc.cpp.obj(
            .text.ConvertRGB565ToGrey__* .text.ConvertARGB1555ToGrey__* .text.ConvertARGB4444ToGrey__*))
        KEEP(*/texture_dc.cpp.obj(
            .text.TextureMotionNullsub__* .text.LoadAndFindTEXN_Wrapper__* .text.SetNamedTextureBank__*
            .text.ClearNamedTextureBank__* .text.ReadTitleSpriteTextures__*
            .text.LoadTextureChunks__Q27shenmue2s2PCQ37shenmue2s212TextureChunkPl
            .text.ReadTempTextureEntries__* .text.GetTextureChunkData__* .text.CopyTextureChunkTile__*
            .text.ReplacePtxTexture__*))
        KEEP(*/texture_dc.cpp.obj(
            .text.LoadTextureChunks__Q27shenmue2s2PCQ37shenmue2s212TextureChunkUlPlPQ37shenmue2s215MemoTextureName
            .text.AllocateGeneratedTextureSlot__* .text.AllocateSHAD_SRUF__* .text.GetTextureStorageSize__*
            .text.ParseGuiPtx__* .text.EnsureGeneratedSurfaceBackBuffer__* .text.DestroyGeneratedSurface__*
            .text.RetireGeneratedSurface__* .text.GetGeneratedSurfacePixels__*
            .text.CommitGeneratedSurface__*))
        KEEP(*/texture_dc.cpp.obj(.text.GetGeneratedSurface* .text.SwapGeneratedSurfaceBuffer__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/calendar_dc.cpp.obj(
            .text.InitializeNewGameCalendar__* .text.InitCalendar__* .text.ResetCalendarRecord__*
            .text.initTimeProgram__* .text.InitTimeProgram_Callback__* .text.CtrlTimeProgram_Callback__*
            .text.IncrementDateTimeInPlace__* .text.ComputeSecondsSince1980__*
            .text.IncrementDateTimeBySeconds__* .text.CompareDateTimeSeconds__* .text.DateTime_AddInPlace__*
            .text.DateTime_SubtractInPlace__* .text.DateTime_AddSecondsInPlace__*
            .text.DateTime_AddMinutesInPlace__* .text.DiffMinutes__* .text.GetCurrentCalendarRecord__*
            .text.AddDaysAndCalculateWeekday__* .text.shenGetDayInMonth__* .text.UpdateGameTime__*
            .text.CompareDates__* .text.ComputeDayOfWeek__* .text.SetCurrentDateTimeTo__*
            .text.shenGetCurrentDateTime__* .text.SetCurrentDateTimeAndEndTime__*
            .text.SetCalendarCompareDate__* .text.SetCalendarTimeRange__* .text.CalendarQueryNullsub__*
            .text.AddDaysAndCalculateWeekdayFromCurrentDate__* .text.shenSetTimeSimulationTo__*
            .text.AdvanceCurrentDateTime__* .text.GetCalendarElapsedTime__* .text.UpdateTempHourMinTimeScale__*
            .text.ToggleTimeFrozen__* .text.DrawCalendarDebugDateTime__*
            .text.shenAdjustCurrentTimeByMinutes__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/calendar_dc.cpp.obj(.text.*))
        KEEP(*/game_display.cpp.obj(.text))
        KEEP(*/minigame_random.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/motion_node_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/title_control_dc.cpp.obj(.text.TitleControlNullsub__*))
        KEEP(*/title.cpp.obj(.text.TitleDisplayNullsub__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.InitializeTitlePacket__*))
        KEEP(*/title_control_dc.cpp.obj(.text.ControlTitleLogo__*))
        KEEP(*/title_sequence_dc.cpp.obj(.text.SetTitleLogoPresent__* .text.SetTitleLogoLeaving__*))
        KEEP(*/title_control_dc.cpp.obj(
            .text.RestoreTitleCallbacks__* .text.TitleUnusedNullsub__* .text.DrawScaledTitleSprite__*))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawSizedTitleSprite__*))
        . = 0x143940;  KEEP(*/title_warning_dc.cpp.obj(.text.InitializeTitleWarnings__*))
        KEEP(*/title_control_dc.cpp.obj(
            .text.DrawTitleMenuBackground__* .text.DrawTitleControllerIcons__* .text.DrawTitleInfoLine__*
            .text.DrawTitleInfoBar__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.InitShotsImages__*))
        KEEP(*/backup_metadata_dc.cpp.obj(.text.*))
        KEEP(*/title_control_dc.cpp.obj(.text.BeginTitleModule__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.LoadTitleSoundProgram__*))
        KEEP(*/title_control_dc.cpp.obj(.text.LoadTitleSoundProgram_Wrapper__*))
        KEEP(*/sound_table_dc.cpp.obj(.text.*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.SetPressStart__*))
        KEEP(*/title_warning_dc.cpp.obj(
            .text.DrawTitleWarning41__* .text.DrawTitleWarning40__* .text.DrawTitleWarning1__*))
        KEEP(*/title_sprite_dc.cpp.obj(
            .text.DrawTitleLogo__* .text.DrawTitleAm2Logo__* .text.DrawTitleSegaLogo__*
            .text.DrawTitleDisc__* .text.DrawTitleYsMark__* .text.DrawTitleAdditionalLogo__*))
        KEEP(*/title_sprite_dc.cpp.obj(.text.*))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawTitleBackgroundAndButtons__*))
        KEEP(*/title_sequence_dc.cpp.obj(
            .text.LoadTitleIntroArea__* .text.LoadTitleAttractArea__* .text.SkipTitleWarning__*
            .text.AcceptTitlePressStart__*))
        KEEP(*/title_warning_dc.cpp.obj(.text.TitleBackupCallback__*))
        KEEP(*/title_control_dc.cpp.obj(.text.TitleControl__*))
        KEEP(*/title.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/legacy_sprite.cpp.obj(
            .text.ResetLegacySpriteSlotDrawState__* .text.SetLegacySpriteSlotScale__*
            .text.SetLegacySpriteSlotSizeOffsets__* .text.SetLegacySpriteSlotRotation__*
            .text.SetLegacySpriteSlotColour__* .text.SetLegacySpriteSlotSecondaryColour__*
            .text.DrawTempSpriteSlot__* .text.EditLegacyClearColours__* .text.GetGreyClearColour__*
            .text.GetBlackClearColour__* .text.DrawTempSpriteClearColourSlot__*
            .text.ResetLegacySpriteSlotPulse__* .text.UpdateLegacySpriteSlotPulse__*
            .text.GetLegacySpriteSlotPulse__* .text.TitleSaveHotplugCallback__*))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawTitleSaveSprite__* .text.DrawTitleSaveElement))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawTitleSaveRowSprite__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.LoadAreaSpriteImages__*))
        KEEP(*/title_control_dc.cpp.obj(.text.SelectTitleAreaTexture__*))
        . = 0x145460;  KEEP(*/title_control_dc.cpp.obj(
            .text.DrawTitleLocalArea__* .text.DrawTitleFileSelectAreaPreview__* .text.MatchSaveArea__* .text.SaveMenuAreaIndex__*))
        . = 0x145940;  KEEP(*/legacy_sprite.cpp.obj(.text.TitleFileSelectCanUseSave__* .text.InitializeTitleFileSelectState__*))
        KEEP(*/title_save_sprite_dc.c.obj(.text))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawTitleSaveSlot__* .text.DrawTitleFileSelect__*))
        KEEP(*/title_control_dc.cpp.obj(.text.DrawTitleSaveSelection__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.SelectTitleSaveSlot__* .text.SelectImportedTitleSaveSlot__*))
        KEEP(*/title_control_dc.cpp.obj(
            .text.PrepareTitleLoadSelection__* .text.PrepareTitleNewGameSelection__*
            .text.PrepareTitleDiscLoadSelection__* .text.InitializeTitleNewGameSelection__*
            .text.InitializeTitleLoadSelection__* .text.InitializeTitleDiscLoadSelection__*))
        KEEP(*/legacy_sprite.cpp.obj(.text.UpdateTitleSaveChoice__*))
        KEEP(*/legacy_sprite.cpp.obj(
            .text.TitleSaveLoadAction__* .text.TitleSaveWriteAction__* .text.TitleSaveOverwriteAction__*
            .text.ChangeTitleSaveModule__* .text.BeginTitleSaveModule__* .text.ImportTitleSaveData__*
            .text.ReadTitleInheritedSave__* .text.SetTitleSaveDiscParameters__*
            .text.ClearTitleSaveWarning__* .text.LoadTitleOmakeSave__* .text.LoadTitleContinueSave__*
            .text.ControlTitleLoadConfirmation__* .text.ControlTitleDiscChange__*
            .text.ControlTitleImportConfirmation__* .text.StartTitleNewGame__*
            .text.ControlTitleFileSelect__*))
        KEEP(*/title_control_dc.cpp.obj(.text.ResetTitleScenarioFlags__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/title_control_dc.cpp.obj(
            .text.HasTitleContinueSave__* .text.RefreshTitleMenuSelection__* .text.SetTitleMenuSelection__*
            .text.ControlTitlePrompt__* .text.DrawTitleMovieBackdrop__* .text.ControlTitleMissingContinue__*
            .text.ControlTitleNewGameDiscPrompt__* .text.ControlTitleDiscLoadPrompt__*
            .text.ControlTitleMovieDiscPrompt__* .text.RequestTitleMovieDisc__* .text.StartTitleMovie__*
            .text.ExecuteTitleMenuCallback__* .text.TitleMenuControl__* .text.DrawTitleMenuWheel__*
            .text.DrawTitleMenu__* .text.ApplyTitleMenuOptions__* .text.ResetTitleMenuState__*
            .text.DrawTitleOptionSprite__* .text.DrawTitleOptionValue__* .text.DrawTitleOptions__*))
        KEEP(*/title_control_dc.cpp.obj(.text.ControlTitleOptions__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/title_control_dc.cpp.obj(
            .text.SetTitleWarningSelection__* .text.BindTitleWarningDecorationSprites__*
            .text.LoadTitleWarningLogo__* .text.DrawTitleWarningDecorations__*
            .text.DrawTitleWarningSelections__* .text.DrawTitleWarningLogo__* .text.InitTitleWarningTaskData__*))
        KEEP(*/door_control_dc.cpp.obj(.text.QueueTitleWarningTask__*))
        KEEP(*/title_control_dc.cpp.obj(.text.SetTitleWarningLogo__*))
        KEEP(*/door_control_dc.cpp.obj(.text.TitleWarningCallback__*))
        KEEP(*/title_control_dc.cpp.obj(.text.SubmitTitleWarningLogo__*))
        KEEP(*/door_control_dc.cpp.obj(.text.SetTitleWarningBaseColour__*))
        KEEP(*/title_control_dc.cpp.obj(.text.InitializeTitleCommonTempSprites__* .text.FreeTitleWarningResources__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/tree.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.LerpInteger__* .text.LerpIntegerWrapper__* .text.CameraLerpAngle__*
            .text.CameraLerpAngleWrapper__*))
        KEEP(*/event_vector_dc.cpp.obj(.text.InterpolateTo__* .text.InterpolateFloat__* .text.InterpolateInteger__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.CameraTransitionAngle__* .text.CameraTransitionValue__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.CosineEaseValue__* .text.SineEaseValue__* .text.TangentEaseValue__*
            .text.SmoothStepEaseValue__*))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .text.OffsetPointAlongYaw__* .text.UnprojectViewPointToWorld__*
            .text.ProjectConversationActorToScreen__*))
        KEEP(*/event_vector_dc.cpp.obj(
            .text.Vector3_ToFixed16EulerAngles__* .text.Vector3_GetFixedYaw__*
            .text.Vector3_ComputePlanarAnglesBetween__* .text.Vector3_ComputeAngleBetween__*
            .text.Vector3_ToFixed16EulerAnglesBetween__*))
        KEEP(*/motion_work_dc.cpp.obj(.text.CopyHeading__*))
        KEEP(*/player_collision.cpp.obj(.text.SimdSolveVectorProjection__* .text.ComputeVectorProjection__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.GetCameraMathWork__* .text.TouchCameraMathWork__*))
        KEEP(*/scenario_character_query_dc.cpp.obj(.text.*))
        KEEP(*/string_utility.cpp.obj(.text.MatchAreaNamePattern__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.GetTransformedForwardVector__*))
        KEEP(*/party_companion.cpp.obj(.text.Vector3_ComputeSquaredDistance__*))
        KEEP(*/common/math.cpp.obj(.text.CalculateDistanceBetweenPoints__*))
        KEEP(*/party_companion.cpp.obj(.text.Vector3_PlanarSquaredDistance__*))
        KEEP(*/s2/math.cpp.obj(.text.GetPlanarDistance__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_collision.cpp.obj(.text.Queue_vfc_VF_RobCollision__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfInitializeActorCollision__*))
        KEEP(*/fight_collision.cpp.obj(
            .text.vfclGetPushRadius__* .text.ParticipantPairInContactRange__*
            .text.vfBuildContactsAndResolvePushOrHit__* .text.vfc_VF_RobCollision_Callback__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfGetMoveCategoryMaskFor__* .text.vfSelectHitReactionSequence__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfclComputePenetrationAndOverlap__* .text.vfclAdjustForSlideAndStick__*))
        KEEP(*/fight_collision.cpp.obj(
            .text.vfclTransformContactShapes__* .text.vfclApplyDeltaToContactHistory__*
            .text.vfclUpdateHeightFlagsForGrid__* .text.PairBlockedByWorld__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfclApplyHitResolution__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfclApplyHitResolutionForSlots__* .text.vfclChooseReactionAnim__*))
        KEEP(*/fight_collision.cpp.obj(
            .text.vfSetupHitReactionAnim__* .text.SelectStyleReactionAnimation__*
            .text.vfResolveHitOutcomeAndImpulse__* .text.vfApplyEnvAudio__*
            .text.vfAssignKnockbackReaction__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfSetReactionKnockbackFromProfile__* .text.vfAdjustReactionForGround__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfClCopyMotionData__* .text.vfclMoveEntityWithContactHistory__*))
        KEEP(*/fight_collision.cpp.obj(.text.MoveReadyEnemy__* .text.vfclResolvePairedContactDrift__*))
        KEEP(*/fight_collision.cpp.obj(
            .text.vfclAdjustToGroundOrSlope__* .text.vfclEnforceRingBoundary__*
            .text.vfclFindBodyShapeForBone__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfClRaycastInWorldGrid__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfclCalculateGuardKnockbackFactor__* .text.RandomReactionVariant__*))
        KEEP(*/fight.cpp.obj(.text.vfclControlRuntimeFlags__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight.cpp.obj(
            .text.GetFightCameraDialogue__* .text.GetFightDialogueRuntime__*
            .text.InitializeFightCameraDialogue__* .text.FindFightActorByName__*
            .text.CanQueueBattleDialogue__* .text.FindCameraDialogueTail__* .text.FindCameraDialogue__*
            .text.AllocateBattleDialogueRecord__* .text.FreeBattleDialogueRecord__*
            .text.AssignFightDialogueCallback__* .text.vfRegisterCameraDialogue__*
            .text.AllocatePeriodicBattleDialogue__* .text.AllocateBattleDialogueCondition15__*
            .text.AllocateBattleDialogueCondition2__* .text.AllocateBattleDialogueCondition3__*
            .text.AllocateBattleDialogue__* .text.AllocateBattleDialogueCondition5__*
            .text.AllocateBattleDialogueCondition6__* .text.AllocateBattleDialogueCondition7__*
            .text.AllocateBattleDialogueCondition13__* .text.AllocateBattleDialogueCondition16__*
            .text.AllocateBattleDialogueCondition17__* .text.AllocateBattleDialogueCondition10__*
            .text.AllocateBattleDialogueCondition11__* .text.AllocateBattleDialogueCondition12__*
            .text.AllocateMotionBattleDialogue__* .text.AllocateReactionBattleDialogue__*
            .text.AllocateBattleDialogueCondition9__* .text.QueueBattleDialogue__*
            .text.SetBattleDialogueFlags__* .text.FreeBattleDialogue__*
            .text.RetireCameraDialogueRecords__* .text.BeginFightDialogueRetirement__*
            .text.FreeFightCameraDialogue__* .text.SuspendBattleDialogue__* .text.ResumeBattleDialogue__*
            .text.GetBattleDialogueOccurrences__* .text.GetBattleDialogueCompletions__*
            .text.BeginFightCameraDialogue__* .text.StartFightCameraDialogue__*
            .text.IsFightCameraDialogueActive__* .text.TriggerCameraDialogue__*
            .text.UpdateFightCameraDialogue__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_reaction.cpp.obj(.text.FightReactionPostNullsub__*))
        KEEP(*/fight_motion.cpp.obj(.text.vfResetFightActorInputState__*))
        KEEP(*/fight_reaction.cpp.obj(.text.vfmaUpdateNextReaction__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmEvaluateActor__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmPlayerInput__* .text.VmMapPadInput__* .text.VmUpdateOverride__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.VmQueueInput__* .text.ResetFightActorVmLimits__* .text.VmDeferredPriority__*
            .text.VmAdmitQueuedReaction__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmResolvePriority__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmRunRoot__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmRunTracked__* .text.VmRunMovement__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.VmRun__* .text.VmRewindTail__* .text.VmRewindTailFromQueued__* .text.VmResetAllSlots__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.VmResetSlots__* .text.VmLatchTail__*
            .text.VmCallback__H1i18_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i57_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i23_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i24_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i40_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i4_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i5_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i69_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i13_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i6_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i55_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i16_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i17_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i14_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i15_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i38_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i19_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i20_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i21_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i25_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i31_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i32_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i33_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i39_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i44_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i45_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i46_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i47_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i48_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i49_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i50_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i51_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i52_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i53_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i54_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i56_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i58_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i59_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i60_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i61_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i62_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i63_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i65_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i64_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i66_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i67_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i68_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i7_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i10_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i8_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i11_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i9_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i12_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i22_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i26_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i27_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i28_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i29_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i34_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i35_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i36_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i37_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i41_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i42_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i30_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i70_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i2_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i43_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i3_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i0_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i1_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i73_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i72_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i71_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i74_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i75_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i76_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i77_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc
            .text.VmCallback__H1i78_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix_Uc))
        KEEP(*/fight_action.cpp.obj(
            .text.ReactSelectStageObject__* .text.ReactHasActiveMotionFlags__*
            .text.ReactLacksActiveMotionFlags__* .text.ReactHasMotionFlags__*
            .text.ReactLacksMotionFlags__* .text.ReactTargetHealthAtMost__* .text.ReactTargetStyleEquals__*
            .text.ReactMoveProficiencyAtLeast__* .text.ReactSlotModeEquals__*
            .text.ReactTargetGuardStateEquals__* .text.ReactBranchOnCondition__*
            .text.ReactTargetHasEntryFlag__* .text.ReactRememberTargetCharacter__*
            .text.ReactMatchesRememberedTarget__* .text.ReactTargetGuardDifference__* .text.ReactSetRank__*
            .text.ReactAliveTeamCountAtLeast__* .text.ReactTargetSurvivesDamage__*
            .text.ReactTargetStyleDiffers__* .text.ReactTargetHasActiveMotionFlags__*
            .text.ReactTargetHasActiveMotionFlagsAgain__* .text.ReactTargetHasPreviousMotionFlags__*
            .text.ReactTargetHasPreviousMotionFlagsAgain__* .text.ReactTargetBeforeAnimationFrame__*
            .text.ReactSelectNearbyTarget__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.IsActorPastMarkerFrame__* .text.VmCameraAngle__* .text.VmWorldAngle__*
            .text.VmFacingDelta__* .text.VmAngleWithin__*))
        KEEP(*/fight_reaction.cpp.obj(.text.vfResetReactionProgram__*))
        KEEP(*/fight_action.cpp.obj(.text.vfGetReactionFrame__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_reaction.cpp.obj(.text.vfResolvePairInteraction__*))
        KEEP(*/fight_reaction.cpp.obj(.text.ResolveQueuedPairAction__* .text.ResolvePairedHit__*))
        KEEP(*/fight_reaction.cpp.obj(.text.GetPairedThirdActorMotion__* .text.ResolvePairedTeammate__*))
        KEEP(*/fight_stage.cpp.obj(.text.AllocateFENE__*))
        KEEP(*/fight_reaction.cpp.obj(.text.FreeMarkedFightTaskData__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfUpdateGuardLevel__*))
        KEEP(*/fight_reaction.cpp.obj(.text.vfUpdateMain__*))
        KEEP(*/fight_reaction.cpp.obj(.text.AiUpdateMetrics__* .text.AiUpdateHistory__* .text.AiUpdateRank__*))
        . = 0x1559c0;  KEEP(*/fight_reaction.cpp.obj(.text.AiUpdateAssistWindow__*))
        KEEP(*/fight_reaction.cpp.obj(.text.AiAdvanceCommand__*))
        KEEP(*/fight_reaction.cpp.obj(.text.AiUpdateInput__* .text.AiAdjustPlayerSector__*))
        KEEP(*/fight_reaction.cpp.obj(.text.AiResetPhase__* .text.AiChooseCommand__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.AiSelectCommand__* .text.AiContinueCommand__*
            .text.AiPredicate__H1i0_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i1_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i2_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i3_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i4_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiGuardProximity__* .text.AiGuardPhase__*
            .text.AiPredicate__H1i5_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiAttackChance))
        . = 0x156420;  KEEP(*/fight_reaction.cpp.obj(
            .text.AiPredicate__H1i9_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i7_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i8_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i11_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i12_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i13_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i14_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i15_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i17_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i18_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i19_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i21_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiHitPhase__*
            .text.AiPredicate__H1i22_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i23_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i24_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPairGuard__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.AiPredicate__H1i27_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i28_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i29_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i31_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i32_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i40_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i41_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i42_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i44_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i45_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i50_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i51_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i53_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i54_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i55_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i57_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i10_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i25_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc))
        KEEP(*/fight_reaction.cpp.obj(
            .text.AiPredicate__H1i33_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i34_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPredicate__H1i16_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_Sc
            .text.AiPost__H1i0_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i1_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i2_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i3_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i4_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i5_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i6_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i8_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i11_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i12_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i13_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i15_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i17_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i21_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i22_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i23_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i24_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i26_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i27_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i28_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i29_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i31_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i32_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i40_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i41_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i44_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i45_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i50_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i51_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i53_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i57_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i25_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i33_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i34_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v
            .text.AiPost__H1i10_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v))
        KEEP(*/fight_reaction.cpp.obj(
            .text.AiPost__H1i16_Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefixPQ47shenmue2s*11FightAiSlot_v))
        KEEP(*/fight_main.cpp.obj(.text.vfInitSfxSlotState__* .text.vfDecrementSfxSlotTimers__*))
        KEEP(*/fight_stage.cpp.obj(.text.FightPhaseProfile__* .text.vfInitializeSlotPhaseConfigurations__*))
        KEEP(*/fight_stage.cpp.obj(.text.InitializeFightPhase__*))
        KEEP(*/fight_stage.cpp.obj(.text.SelectFightPhase__*))
        KEEP(*/fight_reaction.cpp.obj(.text.AiUpdatePhases__* .text.AiUpdatePhase__* .text.AiPhaseSelected__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_stage.cpp.obj(.text.vfFightStageZeroNullsub__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfUpdatePredicate_40_41_44_50_51_54__* .text.vfUpdatePredicateZero__*
            .text.FightSpawnRelocationPredicate__*))
        KEEP(*/fight_main.cpp.obj(.text.vfFightNullsub__* .text.vfFightUnusedNullsub__*))
        KEEP(*/fight_stage.cpp.obj(.text.FightAreaMaskNullsub__*))
        KEEP(*/fight.cpp.obj(.text.FreeFightAreaMaskNullsub__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_stage.cpp.obj(.text.vfg_Callback_GameInfoEntry_Enqueue__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfg_Callback_GameInfoEntry_callback__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfRefreshActorGameInfo__* .text.vfUpdateHitFacingAndKnockback__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfUpdateContactSlotsAndGroundFlags__* .text.CaptureFightHitTransform__*
            .text.ClearFightTransformTranslation__* .text.TransformFightBasisPair__*
            .text.FightFootFacingAngle__*))
        KEEP(*/fight_collision.cpp.obj(.text.FightIntersectionDistance__*))
        KEEP(*/fight_stage.cpp.obj(.text.MinimumFightMotionHeight__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfSelectDefaultReactionAndGuardAnims__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_main.cpp.obj(.text.AllocateVFHD__* .text.vfFreeVFHDSpace__*))
        KEEP(*/fight_dialogue.cpp.obj(.text.vfUpdateVFHDState__*))
        KEEP(*/fight_main.cpp.obj(.text.vfResetInstructionMode__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_dialogue.cpp.obj(
            .text.InstructionFacesCamera__* .text.QueueInstructionDialogue__*
            .text.TickInstructionDialogue__* .text.InstructionPartnerReady__*
            .text.InstructionPartnerWithinRange__* .text.InstructionHitWindowAdmitted__*
            .text.DecodeInstructionInput__* .text.CountInstructionCollisionInput__*
            .text.RecordInstructionInput__* .text.LastInstructionDirection__*
            .text.InstructionDirectionChanged__*))
        KEEP(*/fight_dialogue.cpp.obj(
            .text.DirectionSector__* .text.InstructionCloseBetweenCharacters__*
            .text.QueueInstructionMotion__* .text.InstructionDiagnosisNullsub__*
            .text.InstructionUnreferencedValue__* .text.ResetInstructionPairState__*
            .text.PeekProgramInstruction__* .text.InstructionRequiredInputs__*
            .text.MaximumInstructionInputs__* .text.RunInstructionProgram__*
            .text.DiagnoseInstructionProgram__* .text.UpdateInstructionPrograms__*
            .text.UpdateInstructionPose__* .text.vfApplyMoveInstructionConfiguration__*
            .text.InitializeInstructionHistory__* .text.InitializeInstructionState__*
            .text.InstructionAnalysisNullsub__* .text.AdjustInstructionPairPosition__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.InstructionAssignMotScaleAndDir__* .text.InstructionAssignFigureMode__*))
        KEEP(*/fight_dialogue.cpp.obj(.text.InstructionAnimation__* .text.InstructionPoseFrame__*))
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.InstructionSetRegionEvalTime__* .text.InstructionSetLayerEndFrame__*
            .text.vfPublishInstructionActorMotion__* .text.InstructionSetRegionFlag__*
            .text.InstructionMotionFrame__* .text.InstructionSetExtraFlag__*))
        KEEP(*/player_control_state_dc.cpp.obj(
            .text.InstructionSetLocalPosition__*
            .text.InstructionGetLocalPosition__* .text.InstructionSetLocalRotation__*
            .text.InstructionGetLocalRotation__* .text.AngleDifference16__*))
        KEEP(*/fight_placement.cpp.obj(.text.StepCharacterYawTowardPoint__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/fight_placement.cpp.obj(.text.vfPlacementNullsub__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight.cpp.obj(
            .text.shenStartFGST__* .text.AllocateFBIT__* .text.FB_CallBack_InitTask_Callback__*
            .text.shenInitFightData__* .text.PublishFightRespawn__* .text.PublishFightFormation__*
            .text.shenmue_s2_event_j_vfUpdateFlagsFor .text.vfUpdateFlagsFor__*
            .text.vfCopyPosFromEntity__*))
        KEEP(*/fight_main.cpp.obj(
            .text.vfmQueueFightStart__* .text.vfm_Callback_FightTaskEntry_Callback__*
            .text.UpdateFightCharaAlphas__* .text.SetOtherFightCharaAlphas__*
            .text.vfAdmitCharacterFormation__*))
        KEEP(*/fight.cpp.obj(
            .text.GetBtlStatus__* .text.FindBattleStatusEntry__* .text.btlGetCharaFlag__*
            .text.ReadFightCharacterValue__* .text.GetSetFightActorByte__* .text.GetSetFightActorFloat__*
            .text.IsFightActive__* .text.check_dead_status__* .text.vfGetElapsedSeconds__*
            .text.GetFightRuntime__* .text.vfReleaseEnemySlotForCharacter__* .text.SetFightOutcomeMode__*
            .text.GetFightResult__* .text.vfSetFightControlFlag__* .text.SuspendFight__*
            .text.SetFightFrame__* .text.EnsureLoadedFightStyle__* .text.vfAddGeneratorPoint__*
            .text.vfSetBattleCenter__* .text.GetFightStateFlags__* .text.SetActiveFightModeFlag__*
            .text.GetFightFrame__* .text.EV_vfBattleUtil__* .text.vfmDispatchControl__*
            .text.btlGetActorByScenarioName__* .text.AllocateFGST__* .text.FreeFightStage__*
            .text.AllocateFCMG__*))
        KEEP(*/fight_main.cpp.obj(.text.FreeFightContactSlots__*))
        KEEP(*/fight.cpp.obj(
            .text.AllocateFRMG__* .text.FreeFightFormations__* .text.AllocateFGEN__*
            .text.FreeFightGenerators__*))
        KEEP(*/fight_main.cpp.obj(.text.FreeFightStyles__* .text.AllocateVFMA__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfPrepareEnemySlotMotion__* .text.vfRestoreEnemySlotMotion__*))
        KEEP(*/fight_main.cpp.obj(.text.vfSetupFightUiAndCameraState__* .text.vfRestorePostFightUIState__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfEnemySlotResetAndRestartCycle__* .text.vfRegisterContactSlot__*))
        KEEP(*/fight_motion.cpp.obj(.text.vfInitializeFightActor__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfTransitionEnemySlotToCooldown__* .text.vfTransitionEnemySlotToInactive__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfRemoveCharaFromGroup__*))
        KEEP(*/fight_stage.cpp.obj(.text.BindAllocatedEnemySlot__* .text.ReactToDead__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfAssignWaveSpawnFromGenerator__* .text.vfIsGeneratorClearOfEnemies__*
            .text.vfSelectOpponentSlotByPriority__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfSynchronizeActorPosition__* .text.vfApplyActorPosition__*))
        KEEP(*/fight_main.cpp.obj(.text.UpdateFightTimers__*))
        KEEP(*/fight_stage.cpp.obj(.text.UpdateDefeatAndRespawn__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfUpdateRenderOpacityForAll__*))
        KEEP(*/fight.cpp.obj(.text.UpdateEnemySlotCooldownsForDefeat__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfUpdateEnemySlotCooldowns__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.RemoveFightGroundSlotReference__* .text.ActivateBlockedFormations__*
            .text.UpdateEnemySlotActivation__*))
        KEEP(*/fight_stage.cpp.obj(.text.SetupContactSlot__*))
        KEEP(*/fight_main.cpp.obj(
            .text.vfUpdatePairingsAndDistances__* .text.vfSetPairedActor__* .text.vfSetTargetActor__*
            .text.UpdateFormationRuntimeFlags__*))
        KEEP(*/fight.cpp.obj(
            .text.vfTransitionAllEnemySlotsToInactive__* .text.vfmaGetTaskParam__*
            .text.GetFightTaskParameter__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfAccumEnemyGroundOffsetAndMask__*))
        KEEP(*/fight_motion.cpp.obj(.text.vfUpdateGroundHeightAndEnemyContacts__*))
        KEEP(*/fight_main.cpp.obj(.text.vfSetupFightInput__*))
        KEEP(*/fight_main.cpp.obj(.text.vfReleaseFightInput__*))
        KEEP(*/fight.cpp.obj(.text.IsFightStageFlag2Set__*))
        KEEP(*/common/math.cpp.obj(.gnu.linkonce.t.MathValueBits__H2ZfZUi_Q27shenmue*X11_X01))
        KEEP(*/fight.cpp.obj(.text.vfFindCharaIndex__*))
        KEEP(*/fight_main.cpp.obj(.text.SetupFightReflectorBoard__*))
        KEEP(*/fight.cpp.obj(.text.vfIsLastEnemyForCamera__*))
        KEEP(*/fight.cpp.obj(
            .text.vfSetAllEnemySlotsUnknownFlag__* .text.ToggleStreetFighterUI__*
            .text.SetFightActorParameterBytes__* .text.InitVFM__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight.cpp.obj(.text.InitializeFightSmokeEffects__*))
        KEEP(*/fight_stage.cpp.obj(.text.EmitFightSmoke__*))
        KEEP(*/fight.cpp.obj(
            .text.UpdateFightSmokeEffects__* .text.FreeFightSmokeEffects__* .text.SetFightLoadSprite__*))
        KEEP(*/fight_motion.cpp.obj(.text.vfDrawFightLoadSprite__* .text.SetupLoadSprite__*))
        KEEP(*/battle_qte_sprites.cpp.obj(.text.FreeLoadSprites__*))
        KEEP(*/fight_motion.cpp.obj(.text.ConstructColouredText__* .text.GetFightCombatCounterSnapshot__*))
        KEEP(*/fight.cpp.obj(.text.SetStreetFightLevel__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.adjustStreetFighterHUD__* .text.CreateFightStrikeLabels__*
            .text.constructNumStrikesLeft__*))
        KEEP(*/fight_motion.cpp.obj(.text.CreateFightLoadMessage__*))
        KEEP(*/fight.cpp.obj(.text.FreeFightLoadSprites__*))
        KEEP(*/battle_qte_sprites.cpp.obj(.text.DrawFightLoadDigit__* .text.ControlFightLoadSprites__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfUpdateEnemySlotSpawnFade__*))
        KEEP(*/fight_stage.cpp.obj(.text.UpdateFightSpawnAlpha__*))
        KEEP(*/fight_stage.cpp.obj(.text.TryRelocateFightWave__* .text.vfUpdateEnemySlotFormationAndYaw__*))
        KEEP(*/fight_stage.cpp.obj(.text.AllocateVFGW__*))
        KEEP(*/battle_qte_sprites.cpp.obj(.text.FreeVFGW__*))
        KEEP(*/fight_main.cpp.obj(.text.UpdateFightGauge__*))
        KEEP(*/fight_main.cpp.obj(.text.UpdateFightGaugeAnimation__* .text.vfDrawFightActorGauge__*))
        . = 0x166c60;
        KEEP(*/fight_main.cpp.obj(.text.vfDrawFightGaugeOrb__*))
        KEEP(*/fight.cpp.obj(.text.SetFightRoundCounts__* .text.vfAddRoundResults__*))
        KEEP(*/fight_main.cpp.obj(.text.vfDrawFightRoundMarkers__*))
        KEEP(*/fight_collision.cpp.obj(.text.vfmaUpdateCollisionCounter__*))
        KEEP(*/fight_main.cpp.obj(.text.AccumulateFightCombatStats__*))
        . = 0x167160;  KEEP(*/fight.cpp.obj(
            .text.ResetFightHudGlobals__* .text.vfRecordBattleResult__* .text.SetFightHudGlobals__*
            .text.GetFightHudResetFlag__*))
        KEEP(*/battle_qte_sprites.cpp.obj(.text.vfMotnNibbleSet__*))
        KEEP(*/fight.cpp.obj(.text.vfMotnNibbleGet__*))
        KEEP(*/advice.cpp.obj(.text.QueueFightAdviceControl__*))
        KEEP(*/advice.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/motion_fallback_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_stage.cpp.obj(
            .text.vfResetStageObjectSlot__* .text.vfAttachActorStageObject__*
            .text.vfStageObjectResetWrapper__* .text.vfReleaseActorStageObject__*
            .text.vfLaunchStageObject__* .text.vfLaunchActorStageObject__* .text.vfTossActorStageObject__*))
        KEEP(*/fight_object_motion.cpp.obj(
            .text.ExtractObjectPlanarEuler__* .text.vfConvertToStageObjectHitboxSpace__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfTransformStageObjectHitboxes__* .text.IsActorBoneNearStageObject__*
            .text.AreStageObjectsNear__*))
        KEEP(*/fight_object_motion.cpp.obj(
            .text.AreStageObjectSpheresTouching__* .text.ComputeActorStageObjectPenetration__*
            .text.vfResolveActorStageObjectPenetration__* .text.vfclIsActorPushBlocked__* .text.ProbeStageObjectWorld__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.vfStageObjectOverlapsActor__*))
        . = 0x167f60;  KEEP(*/fight_object_motion.cpp.obj(.text.ProbeStageObjectActor__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.ProbeStageObjectPair__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.ObjectActor__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfResetStageObjectRotationImpulse__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.vfBreakStageObject__*))
        KEEP(*/fight_object_motion.cpp.obj(
            .text.vfDeflectStageObjectYaw__* .text.vfProcessStageObjectHitOutcome__*
            .text.vfclFilterObjectHit__* .text.vfUpdateRotationAnglesFromStageObject__*
            .text.AlignStageObjectAxisToTarget__* .text.AlignStageObjectAxis__*
            .text.UpdateStageObjectBody__* .text.ResolveStageObjectCollisionResponse__*
            .text.ResolveStageObjectProbeContacts__*))
        KEEP(*/fight_object_motion.cpp.obj(
            .text.vfCreateStageObjectRollMatrix__* .text.vfCreateStageObjectRotationMatrix__*))
        KEEP(*/fight_object_motion.cpp.obj(
            .text.vfRecalcStageObjectLocalEuler__* .text.ResetStageObjectFrameContacts__*
            .text.vfclProcessCollisionAndSound__* .text.vfclUpdateStageObjectHitboxesPhysics__*
            .text.vfclTriggerStageObjectHitReaction__*))
        . = 0x16a360;  KEEP(*/fight_object_motion.cpp.obj(
            .text.FindStageObjectKeyframeSpan__* .text.vfAllocateStageObjectMotionTracks__*
            .text.EvalStageObjectHitboxChannel__* .text.vfStageObjectEvalHitboxKeyframes__*
            .text.vfUpdateStageObjects__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfInitStageObjects__* .text.vfFreeStageObjects__* .text.AllocateVOBJ__*
            .text.vfStageDefinitionSetMotion__* .text.vfStageDefinitionAddHitbox__*
            .text.vfStageDefinitionAppendHitbox__* .text.ToggleVOBJArrayIndex__*
            .text.vfStageDefinitionSetHitResponse__* .text.vfStageDefinitionSetAttachment__*
            .text.vfStageDefinitionSetAttachmentData__* .text.vfStageDefinitionAddContactMask__*
            .text.vfAllocateVOBJ__* .text.vfStageObjectSetBrokenModel__* .text.vfStageObjectAssignPosXYZ__*
            .text.vfStageObjectAssignRotXYZ__* .text.vfStageObjectAssignMotFlags__*
            .text.shenmue_s2_event_vfStageObjectAssignMotFlagsAlternative))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfInitializeStageObjectHitboxes__* .text.vfStageObjectReset__*
            .text.vfStageObjectAssignVelocityXYZ__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.ObjectHitboxAdmitted__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.vfRotateStageObjectAboutOffset__* .text.CalculateStageObjectPoint__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfToggleAttachedStageObjectDisplay__* .text.vfSetAttachedStageObjectEffect__*))
        KEEP(*/fight_object_motion.cpp.obj(.text.vfUpdateStageObjectWorldPos__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfSetAttachedStageObjectFigurePose__* .text.vfStageObjectRestartMotion__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/battle_qte.cpp.obj(.text.qteBattleUtil__*))
        KEEP(*/fight.cpp.obj(.text.fbqtResetStates__*))
        KEEP(*/battle_qte.cpp.obj(.text.ResetBattleQteTaskPointer__*))
        KEEP(*/battle_qte.cpp.obj(
            .text.Queue_vfq_BattleQteMain__* .text.fbqtToggleMode__* .text.fbqtDisableMode__*
            .text.vfqInitBattleQteTask__* .text.vfqInitBattleQteSequence__*
            .text.vfq_BattleQteMain_Callback__* .text.vfqCheckBattleQteSuccess__*
            .text.vfqConvertCommandMask__* .text.vfqPollBattleQteInput__* .text.GetBattleQteTaskData__*
            .text.vfqRequestBattleQteSuccess__* .text.vfqGetBattleQteResult__*
            .text.vfqGetBattleQteCompletedCount__* .text.vfqCountBattleQteEntries__*
            .text.vfqResetBattleQte__* .text.EnableQteUi__* .text.vfqSetBattleQteIcons__*
            .text.DrawBattleQteIcons__* .text.DrawBattleQteDirections__*
            .text.ResetBattleQteDirectionState__* .text.LatchBattleQtePadMask__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_stage.cpp.obj(.text.AllocateFGTM__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.FreeFGTM__* .text.InitializeFightActorFromFormation__*
            .text.vfInitializeActorMotionState__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfUpdatePoseWithSfx__* .text.vfActorUpdateState__*
            .text.vfUpdateAirborneAnimationTiming__* .text.vfDispatchQueuedReactionEvent__*
            .text.vfUpdateAnimFlagsAndEvents__* .text.vfUpdateReactAnimationFrames__*
            .text.UpdateFightTransitionFrames__* .text.UpdateFightLeadFoot__*
            .text.vfclUpdatePairingFacing__* .text.vfApplyKnockbackPhysics__*
            .text.vfUpdateAutoAdvanceLanding__* .text.vfUpdateFightFloorReaction__*
            .text.BeginFightFloorDefeat__* .text.FindFightFloorWinner__*
            .text.vfUpdateMotionTargetPointAndParams__* .text.vfUpdateRootBlendEnvelope__*))
        KEEP(*/fight_stage.cpp.obj(.text.AdjustActiveGroundTarget__*))
        KEEP(*/fight_stage.cpp.obj(.text.AdjustCooldownGroundTarget__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.mtwkRegisterGroundTargetCallbacks__* .text.mtwkRegisterCooldownTargetCallbacks__*))
        KEEP(*/fight_motion.cpp.obj(.text.mtwkRemoveCallback__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfCaptureGroundForCooldown__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfUpdateHPRegeneration__* .text.vfUpdatePositionXZ__* .text.vfForceActorDefeat__*))
        KEEP(*/fight_main.cpp.obj(.text.vfBeginScriptedFormationMotion__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfApplyScriptedFormationMotion__* .text.vfResetScriptedFormationMotion__*
            .text.vfReleaseUnheldScriptedFormation__* .text.vfFindNearestFightSpawn__*))
        KEEP(*/fight_stage.cpp.obj(.text.vfUpdateDefaultReactionAnim__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_motion.cpp.obj(
            .text.vfStartFormationAnimation__* .text.vfStartReactionAnimation__*
            .text.vfStartQueuedReactionAnimation__* .text.vfSelectDefaultMotion__*
            .text.vfApplyHitReactionAndStartMotion__* .text.vfApplyMotionDescriptor__*
            .text.vfRescaleReactionFrameWindows__* .text.DecrementFightFrame__*
            .text.vfFindEnemySlotFighter__* .text.vfFindQueuedReactionEventEntry__*
            .text.vfSnapActorToContact__* .text.vfFinishAirborneMotion__*))
        KEEP(*/fight_stage.cpp.obj(.text.PredictFightKnockbackFrames__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfRotateFightVector__* .text.ScaleFightTransitionFrames__*
            .text.vfUpdateMoveVelocityWithKnockback__* .text.vfIsWithinFightFloor__*))
        KEEP(*/fight_stage.cpp.obj(
            .text.vfFieldGetIntersection__* .text.flddGetIntersectionFor__*
            .text.vfCompareFightGuardLevels__*))
        KEEP(*/fight_motion.cpp.obj(.text.vfDidCrossFightFrame__*))
        KEEP(*/fight_stage.cpp.obj(.text.flddFindIntersectionBy__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_motion.cpp.obj(
            .text.vfMotnDispatch__* .text.FinishFightMotionMarkers__* .text.SetFightRequestedAnimation__*
            .text.SetFightReactionFrameRange__* .text.SetFightGroundMotionWindow__*
            .text.SetFightAttackParameters__* .text.SetFightContactAttack__* .text.SetFightFacingWindow__*
            .text.SetFightFacingDelta__* .text.BeginFightReactionProgram__* .text.SetFightMotionImpulse__*
            .text.AppendFightReactionEvent__* .text.SetFightReactionEventFlags__*
            .text.SetFightContactFrames__* .text.SetFightPairContactFrames__*
            .text.ScaleFightAttackStrength__* .text.SetFightPairReactionParameters__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.ResetFightMotionFacing__* .text.ToggleFightMotionFacing__* .text.SetFightPartnerAttack__*
            .text.SetFightKnockbackScale__* .text.SetFightExtraAnimation__*
            .text.SetFightFacingAnimation__* .text.SetFightMotionMarkerMask__*
            .text.SetFightSavedImpulse__* .text.vfProcessMotionFrameEvents__*
            .text.FinishFightFrameEvents__* .text.MirrorFightFrameReaction__*
            .text.BeginFightFrameRecovery__* .text.ApplyFightFrameImpulse__* .text.SetFightFrameHitFlags__*
            .text.MaskFightFrameHitFlags__* .text.ToggleFightFrameHitFlags__*
            .text.ApplyFightFrameGuardDamage__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.PlayFightFrameVoice__* .text.UpdateFightFrameDeadStatus__*
            .text.QueueFightFrameRandomReaction__* .text.SetFightFrameAxisAngle__*
            .text.ShakeFightFrameCamera__* .text.BeginFightFrameCamera__* .text.SetFightFrameExpression__*
            .text.SetFightFrameHold__* .text.ClearFightFrameContinuation__*
            .text.SetFightFrameFacingStep__* .text.QueueFightFrameContactReaction__*
            .text.SetFightFrameContactAction__* .text.QueueFightFrameBufferedReaction__*
            .text.SetFightFrameActiveFlags__* .text.MaskFightFrameActiveFlags__*
            .text.PlayFightFrameSound__* .text.EmitFightFrameSmoke__* .text.AttachFightFrameStageObject__*
            .text.ReleaseFightFrameStageObject__* .text.LaunchFightFrameStageObject__*
            .text.PlayFightFrameDialogue__* .text.SetFightFrameObjectEffect__*
            .text.ToggleFightFrameHair__* .text.PlayFightFrameCameraSound__*
            .text.PlayFightFrameGroundSound__* .text.vfPrepareAuthoredDefeatCamera__*))
        KEEP(*/fight_motion.cpp.obj(.text.SetFightFrameReactionRank__*))
        KEEP(*/fight_action.cpp.obj(.text.vfDispatchCurrentActionState__*))
        KEEP(*/fight_action.cpp.obj(.text.QueueActionAnimation__* .text.QueueBallisticAction__*))
        KEEP(*/fight_action.cpp.obj(
            .text.CopyActionAndResetHitPhase__* .text.QueueStepAnimationIfDue__*
            .text.QueueKnockbackAnimationIfDue__* .text.QueueReactionEvent__*
            .text.QueueCameraRelativeDodge))
        KEEP(*/fight_action.cpp.obj(
            .text.ResetActionHitPhase__* .text.UpdateQueuedActionIndex__*
            .gnu.linkonce.t.ClearActionFields__Q37shenmue2s*PQ37shenmue2s223FightActorRuntimePrefix))
        KEEP(*/fight_action.cpp.obj(.text.vfUpdateDynamicActionState__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateInstallMotion__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateBallisticAction__*))
        KEEP(*/fight_action.cpp.obj(
            .text.UpdateAirborneReaction__* .text.UpdateRecovery__* .text.UpdateLandingHold__*))
        KEEP(*/fight_action.cpp.obj(
            .text.UpdatePairedMotion__* .text.UpdatePairedDamage__* .text.UpdateReactionEventIdle__*))
        KEEP(*/fight_action.cpp.obj(
            .text.UpdateApproachContact__* .text.UpdateLinkedAttackWait__*
            .text.UpdateContactAttackAdmission__* .text.UpdateContactAdmissionIdle__*))
        KEEP(*/fight_action.cpp.obj(
            .text.UpdatePairedTiming__* .text.UpdateActionEighteenIdle__* .text.UpdateActionNineteenIdle__*
            .text.UpdateActionTwentyIdle__* .text.UpdateActionTwentyOneIdle__*
            .text.UpdateActionTwentyTwoIdle__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateReverseRecovery__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateTerrainDrop__* .text.UpdateActionTwentySixIdle__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateDirectionalMotion__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateLocomotion__*))
        . = 0x175600;  KEEP(*/fight_action.cpp.obj(.text.UpdateDefaultReaction__*))
        KEEP(*/fight_action.cpp.obj(
            .text.UpdateGuardImpactHold__* .text.UpdateReactionHold__* .text.UpdateTargetLocomotion__*
            .text.UpdateLateralContactMotion__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateTimedGuard__* .text.UpdateRecoveryDelay__*))
        KEEP(*/fight_action.cpp.obj(.text.UpdateContactFacingMotion__*))
        KEEP(*/fight_action.cpp.obj(.text.*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfTryGuardReactionSwap__* .text.ClampFightMotionParameter__*
            .text.vfHandleImpactSfxAndDefeat__* .text.vfUpdateGroundImpactReaction__*
            .text.vfPredictLandingGround__*))
        KEEP(*/fight_reaction.cpp.obj(
            .text.VmSectorIndex__* .text.VmSectorCode__* .text.VmCameraSector__* .text.VmRotateSector__*
            .text.VmSectorsMatch__* .text.VmSectorWithinRange__*))
        KEEP(*/fight_motion.cpp.obj(
            .text.vfSetFightFaceExpression__* .text.vfFightVoiceStyle__*
            .text.vfStartAuthoredDefeatCamera__*))
        KEEP(*/fight_main.cpp.obj(.text.vfUpdateAuthCameraFrame__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.IsAuthFightCamera__*))
        KEEP(*/camera_conversation_dc.cpp.obj(.text.IsEarlyAuthFightCamera__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight_motion.cpp.obj(.text.vfPlayFightSfx__*))
        KEEP(*/fight_dialogue.cpp.obj(
            .text.vfClAicaReact__* .text.vfInitializeFightDialogue__* .text.vfRequestFightDialogue__*
            .text.vfSetFightDialogue__* .text.vfGetFightDialogueVoice__* .text.vfTryFightDialogue__*
            .text.vfCancelFightDialogue__* .text.vfmaSetupDialogueReactionsEtc__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/battle_qte_sprites.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fight.cpp.obj(
            .text.ResetRetainedBattleState__* .text.Conversation* .text.GetStreetFightProgress__*
            .text.SetStreetFightProgress__* .text.AddStreetFightProgress__* .text.GetFightModeFlags__*
            .text.SetFightModeFlags__* .text.fightInit__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmMoveIndex__*))
        KEEP(*/moves_scroll.cpp.obj(.text.GetMoveBaseMotion__* .text.GetMoveMotion__* .text.SetMoveSkillFlag__*))
        KEEP(*/player_config_dc.cpp.obj(.text.vfCheckSkillFlag__*))
        KEEP(*/fight_reaction.cpp.obj(.text.VmMovePhase__* .text.VmAddMoveUsage__* .text.VmLearnMove__*))
        . = 0x178300;
        KEEP(*/fight_reaction.cpp.obj(.text.GetMoveProficiencyScale__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_dc.cpp.obj(
            .text.GetMazeTerrainDrawEnabled__* .text.GetMazeRoadDrawEnabled__*
            .text.GetMazeRoadPropsEnabled__* .text.GetMazeUnitDrawEnabled__*
            .text.GetMazeWireframeEnabled__* .text.GetMazeNaviEnabled__* .text.GetMazeCullingAngleLimit__*
            .text.GetMazeModelOverride__* .text.GetMazeUnitWallsEnabled__* .text.GetMazeUnitDrawDistance__*
            .text.SetMazeUnitDrawDistance__* .text.GetMazeRetainedSetting__*
            .text.SetMazeRetainedSetting__* .text.SetMazeRoadDrawEnabled__* .text.SetMazeCullingSteps__*
            .text.SetMazeTerrainDrawEnabled__* .text.SetMazeRoadPropsEnabled__*
            .text.SetMazeUnitDrawEnabled__* .text.SetMazeWireframeEnabled__*
            .text.SetMazeUnitWallsEnabled__* .text.SetMazeNaviEnabled__* .text.SetMazeModelOverride__*))
        KEEP(*/maze.cpp.obj(.text.SetMazeDefaults__*))
        KEEP(*/shadow_dc.cpp.obj(
            .text.SetMazeAuxiliaryWord__* .text.GetMazeAuxiliaryWord__* .text.SetMazeRetainedValue__*
            .text.GetMazeRetainedValue__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/conversation.cpp.obj(.text.CVS_CtrlConversTask_Enqueue__*))
        KEEP(*/conversation_stream_dc.cpp.obj(.text.InitializeSceneSoundBanks__*))
        KEEP(*/conversation.cpp.obj(
            .text.MountSceneConversationIndex__* .text.CVS_CtrlConversTask_Callback__*
            .text.EV_FreeAuthorPak__* .text.RequestConversationBank__* .text.FindCachedConversationIndex__*
            .text.FindCachedConversationArchive__* .text.LoadSceneAudioIndex__*
            .text.FinishConversationBank__* .text.MountConversationArchive__* .text.BuildSceneAudioPath__*
            .text.ReleaseConversationBank__* .text.EV_PlayDialogue__*))
        KEEP(*/conversation.cpp.obj(
            .text.shenPlayAudioWithFlags__* .text.PlaySpeakerDialogue__Q27shenmue2s2PCcUlT1
            .text.shenPlayAudio__Q27shenmue2s2PCcUlUlT1))
        KEEP(*/conversation.cpp.obj(.text.StopConversationBuffers__*))
        KEEP(*/party_companion.cpp.obj(.text.ReleaseConversationBuffer__*))
        KEEP(*/conversation.cpp.obj(
            .text.ReleaseConversationBuffersIfPlaybackDisabled__* .text.scenCvsCtrlFree__*
            .text.QueueConversationFadeOut__* .text.SetConversationVolume__*
            .text.SetConversationBufferVolume__* .text.SetScenarioDialoguePitch__*
            .text.SetConversationCameraCode__*))
        KEEP(*/conversation_index_dc.cpp.obj(
            .text.FindConversationIndexEntry__* .text.FindConversationIndexBEntry__*
            .text.FindConversationIndexCEntry__* .text.FindConversationIndexDEntry__*))
        KEEP(*/conversation.cpp.obj(
            .text.cvsHasValidConverseData__* .text.HasConversationWithPriority__*
            .text.FindConversationByPriority__* .text.GetConversationCameraCode__*
            .text.CVS_CtrlConversTask__*))
        KEEP(*/conversation.cpp.obj(.text.UpdateConversationStreams__*))
        KEEP(*/conversation_callbacks_dc.cpp.obj(.text.ConversationPacketLoadCallback__*))
        KEEP(*/conversation_index_dc.cpp.obj(.text.ApplyConversationPacket__*))
        KEEP(*/conversation_callbacks_dc.cpp.obj(.text.ConversationPlaybackCallback__*))
        KEEP(*/conversation.cpp.obj(.text.ConversationFadeOutCallback__*))
        KEEP(*/scenario_control_dc.cpp.obj(.text.AssignMapFacialClip__*))
        KEEP(*/conversation.cpp.obj(.text.scenAssignFacialClip__* .text.PrepareConversationPacketSubtitles__*))
        KEEP(*/conversation_callbacks_dc.cpp.obj(.text.*))
        KEEP(*/conversation.cpp.obj(
            .text.RetireConversationSubtitles__* .text.UpdateConversationSubtitleRetirement__*))
        KEEP(*/conversation_index_dc.cpp.obj(.text.*))
        KEEP(*/conversation.cpp.obj(
            .text.cvsGet__* .text.PauseConversation__* .text.GetConversationPaused__*
            .text.SetConversationsPaused__* .text.GetConverseDataForChara__* .text.cvsFindVoiceDataFor__*
            .text.ResolveConversationSpeaker__*))
        KEEP(*/event_abi_dc.cpp.obj(.text.shenmue_s2_event_adfsSetCameraIdxForChara))
        KEEP(*/conversation.cpp.obj(
            .text.RegisterConversationSpeakerAlias__* .text.RemoveConversationSpeakerAlias__*
            .text.ResetConversationSpeakerAliases__* .text.GetConversationIndexEntryCount__*
            .text.UpdateConversationDucking__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/warning.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/moves_scroll.cpp.obj(.text.InitializeEventWindowState__*))
        KEEP(*/ui_state_dc.cpp.obj(.text.vfResetMoveTrainingGains__*))
        KEEP(*/moves_scroll.cpp.obj(
            .text.SetMoveLearningEntry__* .text.AddMoveProficiencyUsage__* .text.AwardStepMoveTraining__*
            .text.ApplyMoveProficiencyUsage__* .text.GetMoveProficiency__*
            .text.SetNewEwzoTypeForMoveLearned__*))
        KEEP(*/moves_scroll.cpp.obj(.text.MoveLearned_Callback__*))
        KEEP(*/moves_scroll.cpp.obj(.text.ResetMoveLearningPresentationState__*))
        KEEP(*/extra_telop.cpp.obj(.text.QueueExtraTelop__* .text.ExtraTelopControl_Callback__*))
        KEEP(*/extra_telop.cpp.obj(
            .text.UpdateProgressiveExtraTelop__* .text.UpdateFadingExtraTelop__*
            .text.UpdateSixGlyphExtraTelop__* .text.UpdateFiveGlyphExtraTelop__*))
        KEEP(*/extra_telop.cpp.obj(
            .text.PositionExtraTelopGlyphs__* .text.PublishExtraTelopGlyph__* .text.ShowBigKanjiText__*))
        KEEP(*/moves_scroll.cpp.obj(.text.FindInheritedMove__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/extra_telop.cpp.obj(.text.ExtraTelopObjectNullsub__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/moves_scroll.cpp.obj(
            .text.ResetWazamakiState__* .text.QueueWazamakiTask__* .text.WazamakiTaskCallback__*
            .text.SetupWZ2_CtrlWazamaki__* .text.CancelWazamakiMenu__*))
        KEEP(*/moves_scroll.cpp.obj(
            .text.UpdateWazamakiMenu__* .text.CloseWazamakiMenu__* .text.IsWazamakiInactive__*
            .text.InitializeLegacyWazamaki__* .text.ReleaseLegacyWazamaki__*
            .text.RefreshWazamakiLearnedGroups__* .text.SetupWazamakiCamera__*
            .text.RestoreWazamakiCamera__* .text.LoadLegacyWazamakiTextures__*
            .text.ReleaseLegacyWazamakiTextures__* .text.InitializeWazamakiNameSprites__*
            .text.ReleaseWazamakiNameSurfaces__* .text.UpdateWazamakiNameSurfaces__*))
        KEEP(*/moves_scroll.cpp.obj(
            .text.UpdateWazamakiNameSurfaces .text.InitializeWazamakiSprites__* .text.DrawLegacyWazamaki__*
            .text.DrawWazamakiStatistics__* .text.DrawWazamakiRowScrollbar__* .text.DrawWazamakiScrollbar__*
            .text.InitializeWazamakiDescription__* .text.UpdateWazamakiDescriptionText))
        . = 0x17e220;  KEEP(*/moves_scroll.cpp.obj(
            .text.DrawWazamakiDescription__* .text.ReleaseWazamakiDescription__*
            .text.RequestWazamakiDescriptionRefresh__*))
        KEEP(*/moves_scroll.cpp.obj(.text.RefreshWazamakiDescriptionAndMotion))
        . = 0x17e580;  KEEP(*/moves_scroll.cpp.obj(
            .text.UpdateLegacyWazamakiInput__* .text.LoadRyoSceneForMovesScreen__*
            .text.ReleaseWazamakiPreviewModels__* .text.UpdateWazamakiPreviewFrame__*
            .text.UpdateWazamakiPreviewTransform__* .text.DrawWazamakiPreview__*))
        KEEP(*/moves_scroll.cpp.obj(.text.DrawWazamakiRows))
        . = 0x17fb80;  KEEP(*/moves_scroll.cpp.obj(
            .text.RepeatWazamakiInput__* .text.SelectCurrentLegacyVariant__* .text.FindWazamakiGroup__*
            .text.RequestWazamakiPreviewMotion__*))
        . = 0x17fe00;
        KEEP(*/moves_scroll.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_execution_dc.cpp.obj(
            .text.ResetReservedWeatherOverrides__* .text.GetReservedWeatherOverride0__*
            .text.SetReservedWeatherOverride0__* .text.GetReservedWeatherOverride1__*
            .text.SetReservedWeatherOverride1__* .text.ResetWeatherOverrides__*
            .text.UpdateWeatherForMinute__* .text.AdvanceWeatherOverride__*
            .text.ResetWeatherOverrideState__* .text.SetNewWindPhaseAndSpeed__*
            .text.SyncWindWithWDATWeatherState__* .text.Weather_RegisterActiveFIXCAndInitEffects__*
            .text.QueueWeatherExecution__* .text.SetWeatherUpdateEnabledTo__*
            .text.GetWeatherUpdateEnabled__* .text.UpdateWeatherForCurrentTimeImmediate__*
            .text.RefreshWeatherForCurrentTime__* .text.ResetWeatherUpdateTime__*
            .text.GetWeatherUpdateTime__* .text.ExecuteWeather_Callback__* .text.GetWeatherExecutionData__*
            .text.UpdateWeather__* .text.FreeWAIR__* .text.GetWeatherAir__*
            .text.SetWeatherLightManagerEnabled__* .text.GetWeatherLightManagerEnabled__*
            .text.SetWeatherLightingEnabled__* .text.GetWeatherLightingEnabled__*
            .text.SetWeatherPlanetUpdateEnabled__* .text.GetWeatherPlanetUpdateEnabled__*
            .text.SetWeatherSkyTransitionFrames__* .text.ProcessNewWeatherData__*
            .text.SetWeatherCloudImmediate__* .text.BeginWeatherCloudTransition__*
            .text.GetWeatherWindVector__* .text.SetWeatherAuxiliaryImmediate__*
            .text.BeginWeatherAuxiliaryTransition__* .text.GetWeatherAuxiliary__*
            .text.SetWeatherAirTableData__* .text.GetWeatherAirTable__* .text.EnsureWeatherWind__*
            .text.FreeWeatherWind__* .text.UpdateWeatherWind__* .text.GetWind__*
            .text.RegisterSecondaryWeatherWind__* .text.UnregisterSecondaryWeatherWind__*
            .text.UpdateSecondaryWeatherWind__* .text.GetSecondaryWeatherWinds__*
            .text.CountSecondaryWeatherWinds__* .text.IsSecondaryWeatherWindRegistered__*
            .text.RegisterWeatherFixc__* .text.UnregisterWeatherFixc__*
            .text.UpdateWeatherParticleGroups__* .text.GetWeatherFixcOwners__* .text.CountWeatherFixc__*
            .text.CountWeatherFixcOfType__* .text.IsWeatherFixcRegistered__*
            .text.InitWeatherRainForAllFixc__* .text.FreeWeatherRainForAllFixc__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.ApplyWeatherClipSet0ToRain__*))
        KEEP(*/weather_execution_dc.cpp.obj(
            .text.SetWeatherRainPressureImmediate__* .text.BeginWeatherRainTransition__*
            .text.GetWeatherPressure__* .text.SetWeatherParticleRainColour__* .text.GetWeatherRainColour__*
            .text.SetWeatherRainParameters__* .text.GetWeatherRainParameters__*
            .text.SetWeatherRainDrift__* .text.GetWeatherRainDrift__* .text.WeatherRainNullsub__*
            .text.InitWeatherRippleForAllFixc__* .text.FreeWeatherRipplesForAllFixc__*))
        KEEP(*/weather_clip_dc.cpp.obj(
            .text.ApplyWeatherClipSet0ToRipple__* .text.SetWeatherRipplePressureImmediate__*))
        KEEP(*/weather_execution_dc.cpp.obj(
            .text.BeginWeatherRippleTransition__* .text.GetWeatherRippleCount__*
            .text.SetWeatherParticleRippleColour__* .text.GetWeatherRippleColour__*
            .text.SetWeatherRippleTimeStep__* .text.GetWeatherRippleTimeStep__*
            .text.LinkActiveWeatherWindToFixc__* .text.UnlinkActiveWeatherWindFromFixc__*
            .text.LinkWeatherWindToFixc__* .text.UnlinkWeatherWindFromFixc__*
            .text.Weather_FreeActiveFIXC__* .text.EnsureWeatherFixcRegistered__*
            .text.UnregisterActiveWeatherFixc__* .text.GetCurrentWeather__*
            .text.GetMaximumWeatherRainForecast__* .text.FindWeatherFixcOfType__*))
        KEEP(*/weather_clip_dc.cpp.obj(
            .text.Weather_ResetWCCPClipSet0__* .text.Weather_ResetWCCPClipSet1__*
            .text.Weather_UpdateWCCPClipSet0__* .text.Weather_UpdateWCCPClipSet1__*))
        KEEP(*/weather_execution_dc.cpp.obj(.text.LoadWeatherClipChunk__* .text.ReadWeatherClipData__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.Weather_LoadWCCPEntries__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.SetWeatherVolumeEnabled__*))
        KEEP(*/weather_clip_dc.cpp.obj(
            .text.ReleaseWeatherVolumeGroup__* .text.SetWeatherVolumeGroupEnabled__*
            .text.GetWeatherVolumeGroupEntries__* .text.GetWeatherVolumeGroupEnabled__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.ApplyWeatherClipSet1__*))
        KEEP(*/weather_execution_dc.cpp.obj(
            .text.AddWeatherInstructionFlags__* .text.RemoveWeatherInstructionFlags__*
            .text.SetWeatherInstruction__* .text.GetCurrentWeatherInstruction__*
            .text.UpdateSunOrWindRotationVector__* .text.ApplyPlanetRotForCurrentDateTime__*
            .text.GetCurrentWindTargetPhase__* .text.GetCurrentWindSpeed__* .text.SetWeatherTableMode__*
            .text.GetWeatherTableMode__* .text.GetWeatherTableRows__* .text.GetWeatherTableCount__*
            .text.ReadWeatherConditionData__* .text.WSCN_LoadWeatherData__* .text.WSCN_DeleteWeatherData__*
            .text.WSCN_SetWeatherShouldUpdateDay__* .text.EV_WeatherEffectUtil_Impl__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_air_dc.cpp.obj(
            .text.AllocateWeatherAir__* .text.FreeWeatherAir__* .text.SetWeatherAirTable__*
            .text.GetWeatherAirTableData__* .text.GetWeatherAirTableCount__*
            .text.EnableWeatherAirInstructions__* .text.DisableWeatherAirInstructions__*))
        KEEP(*/hlib.cpp.obj(.text.GetTaskNext__*))
        KEEP(*/weather_air_dc.cpp.obj(
            .text.SetWeatherAirTime__* .text.SetWeatherAirCloud__* .text.SetWeatherAirRain__*
            .text.SetWeatherAirSnow__* .text.SetWeatherAirAuxiliary__* .text.wairPackRainColorRGBA__*
            .text.wairPackSecondaryColorRGBA__* .text.wairPackRippleColorRGBA__*))
        KEEP(*/weather_light_dc.cpp.obj(.text.UpdateFog__*))
        KEEP(*/weather_air_dc.cpp.obj(.text.UpdateClouds__* .text.UpdateWeatherClouds__*))
        KEEP(*/weather_light_dc.cpp.obj(.text.*))
        KEEP(*/weather_air_dc.cpp.obj(
            .text.ClearWeatherSamplePrimary__* .text.AccumulateWeatherSamplePrimary__*
            .text.InterpolateWeatherSamplePrimary__* .text.ClearWeatherSampleEnvironment__*
            .text.AccumulateWeatherSampleEnvironment__* .text.InterpolateWeatherSampleEnvironment__*))
        KEEP(*/weather_table_dc.cpp.obj(
            .text.ClearWeatherTableSample__* .text.AccumulateWeatherSample__*
            .text.InterpolateWeatherSample__* .text.SampleWeatherTable__* .text.EvaluateWeatherTable__*))
        KEEP(*/weather_air_dc.cpp.obj(.text.UnpackWeatherColour__* .text.PackWeatherColour__*))
        KEEP(*/weather_table_dc.cpp.obj(.text.*))
        KEEP(*/weather_air_dc.cpp.obj(.text.GetAirTextureForTime__*))
        KEEP(*/weather.cpp.obj(.text.GetInterpolatedWeatherValues__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_group_dc.cpp.obj(
            .text.GetDefaultWeatherRainParameters__* .text.GetDefaultWeatherDrift__*
            .text.GetDefaultWeatherDriftVariance__* .text.GetDefaultWeatherRainColour__*
            .text.GetDefaultWeatherRippleTimeStep__* .text.GetDefaultWeatherRippleColour__*
            .text.WAR_CallbackParticleResource_Enqueue__* .text.GetWeatherGroupSpawnVolume__*
            .text.FreeWeatherGroupRain__* .text.GetRainGroupFlags__* .text.SetRainGroupColour__*
            .text.SetRainGroupDrift__* .text.SetRainGroupParameters__* .text.ApplyWeatherRainWind__*
            .text.SetRainGroupMotionDamping__* .text.GetRainGroupMotionDamping__*
            .text.FreeWeatherGroupRipples__* .text.GetRippleGroupFlags__*))
        KEEP(*/weather_execution_dc.cpp.obj(.text.*))
        KEEP(*/weather_group_dc.cpp.obj(
            .text.SetRippleGroupTimeStep__* .text.GetRippleGroupTimeStep__*
            .text.UpdateWeatherRainOrientation__* .text.SetWeatherRippleCameraY__*
            .text.GetWeatherGroupBoundsMaxY__* .text.GetWeatherGroupBoundsMinY__*
            .text.SetRainGroupCountImmediate__* .text.BeginRainGroupCountTransition__*
            .text.GetRainGroupCount__* .text.SetRippleGroupCountImmediate__*))
        KEEP(*/weather_rain_dc.cpp.obj(.text.BeginRippleGroupCountTransition__*))
        KEEP(*/weather_group_dc.cpp.obj(
            .text.GetRippleGroupCount__* .text.FreeWeatherSphereParticleGroup__*
            .text.WeatherSphereGroupNullsub__* .text.ComputeWeatherSphereRadius__*
            .text.SetWeatherSphereRadius__* .text.SetWeatherSphereDistance__*
            .text.GetWeatherSphereDistance__* .text.SetWeatherSphereCentre__*
            .text.GetWeatherSphereCentre__* .text.GetWeatherSphereRadius__*
            .text.ComputeWeatherSphereCentre__* .text.AllocateWeatherSphereGroup__*
            .text.FreeWeatherSphereGroup__* .text.ApplyWeatherSnowPressureParameters__*
            .text.ApplyWeatherPressureParameters__* .text.SetWeatherRipplePressureParameters__*
            .text.SetWeatherSphereClipPlanesSet0__* .text.SetWeatherSphereClipPlanesSet1__*
            .text.AllocateWeatherFixcDirectGroup__* .text.FreeWeatherParticleGroup__*
            .text.UpdateWeatherDirectGroup__* .text.WeatherDirectGroupNullsub__*
            .text.SetWeatherDirectGroupSpawnVolume__* .text.EnsureWeatherRainGroup__*
            .text.EnsureWeatherRippleMode0__* .text.SetWeatherDirectGroupBounds__*
            .text.GetWeatherDirectGroupCentre__* .text.AllocateWeatherParticleGroup__*
            .text.FreeWeatherRainMode0Group__* .text.PrepareWeatherRainMode0__*
            .text.PrepareWeatherRippleMode0__* .text.WeatherFrustumSpan__*
            .text.SetWeatherGroupSpawnVolume__* .text.SetWeatherGroupFrustumDistance__*
            .text.EnsureWeatherRainMode0__* .text.EnsureWeatherRippleMode1__*
            .text.ComputeWeatherGroupCentre__* .text.SetWeatherGroupBounds__*
            .text.AllocateWeatherClipParticleGroup__* .text.FreeWeatherRainMode1Group__*
            .text.PrepareWeatherRainMode1__* .text.PrepareWeatherRippleMode1__*
            .text.EnsureWeatherRainMode1__* .text.EnsureWeatherRippleGroup__*
            .text.SetWeatherClipPlanesSet0__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.SetWeatherClipPlanes__*))
        KEEP(*/weather_group_dc.cpp.obj(
            .text.EnqueueWeatherParticleResource__* .text.DestroyWeatherParticleResource__*))
        KEEP(*/weather_rain_dc.cpp.obj(.text.WAR_CallbackParticleResource_Callback__*))
        KEEP(*/weather_group_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_fixc_dc.cpp.obj(
            .text.AllocateWeatherRainOwner__* .text.FreeWeatherRainOwnerMode0__* .text.FOCK_Reader__*
            .text.SetWeatherDrawBudgetEnabled__* .text.GetWeatherDrawBudgetEnabled__*
            .text.AdjustWeatherDrawBudget__* .text.UpdateWeatherRainOwnerMode0__*
            .text.EnsureWeatherRainOwnerMode0__* .text.FreeWeatherRainOwnerDirectRain__*
            .text.FreeWeatherRainOwnerRainMode0__* .text.EnsureWeatherRippleOwnerMode0__*
            .text.FreeWeatherRainOwnerDirectRipples__* .text.FreeWeatherRainOwnerRipplesMode0__*
            .text.GetRainOwnerFlags__* .text.SetRainOwnerCountImmediate__*
            .text.BeginRainOwnerCountTransition__* .text.GetRainOwnerCount__* .text.SetRainOwnerColour__*
            .text.SetRainOwnerDrift__* .text.SetRainOwnerParameters__* .text.SetRainOwnerMotionDamping__*
            .text.GetRainOwnerMotionDamping__*))
        KEEP(*/weather_fixc_dc.cpp.obj(
            .text.GetRainOwnerRippleFlags__* .text.SetRainOwnerRippleCountImmediate__*
            .text.BeginRainOwnerRippleTransition__* .text.ReleaseRainOwnerRippleGroup__*
            .text.SetRainOwnerRippleColour__* .text.SetRainOwnerRippleTimeStep__*
            .text.FreeWeatherRainOwnerMode1__* .text.UpdateWeatherRainOwnerMode1__*
            .text.EnsureWeatherRainOwnerMode1__* .text.FreeWeatherRainOwnerRainMode1__*
            .text.ApplyWeatherRainOwnerClipMode0__* .text.ApplyWeatherRainOwnerClipMode1__*
            .text.EnsureWeatherRippleOwnerMode1__* .text.FreeWeatherRainOwnerRipplesMode1__*
            .text.ApplyWeatherRippleOwnerClipMode0__* .text.ApplyWeatherRippleOwnerClipMode1__*
            .text.GetWeatherRainOwnerClipMode0__* .text.GetWeatherRainOwnerClipMode1__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/weather_timeline_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_fixc_dc.cpp.obj(
            .text.AllocateICAR__* .text.UpdateWeatherInteractionCamera__*
            .text.ReleaseWeatherInteractionCamera__* .text.AllocateWeatherFixcMode0__*
            .text.AllocateWeatherFixc__* .text.AllocateWeatherFixcGroup__* .text.FreeWeatherFixc__*
            .text.UpdateWeatherFixc__* .text.GetWeatherFixcType__* .text.EnsureWeatherRainForFixc__*
            .text.FreeWeatherFixcRain__* .text.ApplyWeatherClipSet0ToFixcRain__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.ApplyWeatherClipToRain__*))
        KEEP(*/weather_fixc_dc.cpp.obj(
            .text.GetWeatherFixcRainFlags__* .text.SetWeatherFixcRainCountImmediate__*
            .text.BeginWeatherFixcRainCountTransition__* .text.GetWeatherFixcRainCount__*
            .text.SetWeatherFixcRainColour__* .text.SetWeatherFixcRainDrift__*
            .text.SetWeatherFixcRainParameters__* .text.EnsureWeatherRippleForFixc__*
            .text.FreeWeatherFixcRipples__* .text.ApplyWeatherClipSet0ToFixcRipple__*))
        KEEP(*/weather_clip_dc.cpp.obj(.text.ApplyWeatherClipToRipple__*))
        KEEP(*/weather_fixc_dc.cpp.obj(
            .text.GetWeatherFixcRippleFlags__* .text.SetWeatherFixcRippleCountImmediate__*
            .text.BeginWeatherFixcRippleTransition__* .text.GetWeatherFixcRippleCount__*
            .text.SetWeatherFixcRippleColour__* .text.SetWeatherFixcRippleTimeStep__* .text.AddWeatherWindLink__*
            .text.RemoveWeatherWindLink__* .text.WeatherFixcHasWind__* .text.AllocateWeatherInteractionCamera__*
            .text.FreeWeatherInteractionCamera__* .text.AdvanceWeatherInteractionCamera__*
            .text.GetWeatherFixcMode1RainOwner__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/weather_noise_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_rain_dc.cpp.obj(.text.FreeWeatherTextureSurface__* .text.GetEffectTextureReference__*))
        KEEP(*/weather_texture.cpp.obj(.text))
        KEEP(*/weather_rain_dc.cpp.obj(
            .text.ReleaseWeatherTextureSurfaces__* .text.GetEffectTextureReferenceDimensions__*
            .text.SetRainGroupDrawingEnabled__* .text.SetRainGroupUpdatesEnabled__*
            .text.SetWeatherRainSpawningEnabled__* .text.IsWeatherRainSpawningEnabled__*
            .text.SetWeatherRainDepthEnabled__* .text.InitializeWeatherRainDirect__*
            .text.InitializeWeatherRainMode0__* .text.InitializeWeatherRainMode1__*
            .text.InitializeWeatherRainRenderState__* .text.SpawnWeatherRainParticle_Direct__*
            .text.ResetWeatherRainParticle_Direct__* .text.WeatherRainParticleUpdate_Direct__*))
        KEEP(*/weather_rain_dc.cpp.obj(
            .text.SpawnWeatherRainParticle_Mode0__* .text.ResetWeatherRainParticle_Mode0__*
            .text.WeatherRainParticleUpdate_Mode0__*))
        KEEP(*/weather_rain_dc.cpp.obj(.text.SpawnWeatherRainParticle_Mode1WCCP__*))
        . = 0x18a060;  KEEP(*/weather_rain_dc.cpp.obj(.text.ResetWeatherRainParticle_Mode1WCCP__*))
        KEEP(*/weather_rain_dc.cpp.obj(.text.WeatherRainParticleUpdate_Mode1WCCP__*))
        KEEP(*/weather_rain_dc.cpp.obj(.text.RotateWeatherVectorXZ__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_rain_dc.cpp.obj(.text.ReadWeatherRipplePvrTexture__* .text.SetRippleGroupDrawingEnabled__*))
        KEEP(*/weather_rain_dc.cpp.obj(
            .text.SetRippleGroupUpdatesEnabled__* .text.SetWeatherRippleDepthEnabled__*
            .text.SetWeatherRippleFilteringEnabled__* .text.BindWeatherRippleTexture__*
            .text.InitializeWeatherRippleMode0__* .text.InitializeWeatherRippleMode1__*
            .text.InitializeWeatherRippleDirect__* .text.InitializeWeatherRippleRenderState__*
            .text.WeatherRippleParticleSpawn_Mode0__* .text.WeatherRippleParticleUpdate_Mode0__*
            .text.WeatherRippleParticleSpawn_Mode1__* .text.WeatherRippleParticleReprobe_Mode1__*
            .text.WeatherRippleParticleUpdate_Mode1__* .text.WeatherRippleParticleSpawn_Direct__*
            .text.WeatherRippleParticleReprobe_Direct__* .text.WeatherRippleParticleUpdate_Direct__*))
        KEEP(*/weather_rain_dc.cpp.obj(
            .text.SpawnWeatherRippleAtGround__* .text.WeatherRippleParticleRespawnOrAge__*
            .text.UpdateWeatherParticleGroundCameraPosition__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/weather_wind_dc.cpp.obj(.text))
        KEEP(*/weather.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/window_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/effect_fft.cpp.obj(
            .text.ResetFireFftChannels__* .text.InitializeFireFft__* .text.SetFireFftActive__*
            .text.FireTextureSize__* .text.SetFireFftOutput__* .text.SetFireFftPalette__*
            .text.SetFireFftSize__* .text.GenerateFireFalloff__* .text.ScaleFireFalloff__*
            .text.SetFireFftFalloff__* .text.SetFireFftScalar__* .text.TwiddleFirePixels__*
            .text.UpdateFireFft__* .text.DrawFireFft__* .text.UpdateFireSpectrum__*
            .text.InitializeFirePhases__* .text.GenerateFirePhaseRates__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/effect_fft.cpp.obj(.text.*))
        KEEP(*/particle_parameters.cpp.obj(.text.InitializeParticleChannels__*))
        KEEP(*/particle_parameters.cpp.obj(.text.SetParticleChannelActive__*))
        KEEP(*/particle_simulation.cpp.obj(
            .text.InitializeParticleChannelParticles__* .text.InitializeParticleChannelSpawnParticles__*))
        KEEP(*/particle_parameters.cpp.obj(.text.SetParticleChannelSize__*))
        KEEP(*/particle_simulation.cpp.obj(.text.SetParticleChannelTexture__* .text.UpdateParticleChannel__*))
        KEEP(*/particle_parameters.cpp.obj(
            .text.ReleaseParticleChannelTexture__* .text.ReleaseParticleChannelTextures__*))
        KEEP(*/particle_parameters.cpp.obj(
            .text.SetParticleChannelPositionRange__* .text.SetParticleChannelVelocityRange__*))
        KEEP(*/particle_simulation.cpp.obj(.text.SetParticleChannelCallback__*))
        KEEP(*/particle_parameters.cpp.obj(.text.SetParticleChannelSpawnProbability__*))
        KEEP(*/particle_simulation.cpp.obj(.text.SetParticleChannelBlendMode__* .text.SetParticleChannelDepthMode__*))
        KEEP(*/particle_simulation.cpp.obj(.text.*))
        KEEP(*/particle_parameters.cpp.obj(.text.*))
        KEEP(*/particles.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.InitializeFftEffect__*))
        KEEP(*/fft_parameters.cpp.obj(
            .text.SetFftEffectActive__* .text.SetFftEffectPixels__* .text.SetFftEffectColour__*))
        KEEP(*/fft_parameters.cpp.obj(
            .text.BuildFftFalloff__* .text.ScaleFftFalloff__* .text.SetFftEffectFalloff__*
            .text.SetFftEffectPhaseScale__*))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.TwiddleFftPixels__* .text.UpdateFftEffect__*))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.UpdateFftSpectrum__*))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.InitializeFftPhases__*))
        KEEP(*/fft_parameters.cpp.obj(.text.*))
        KEEP(*/shadow_dc.cpp.obj(
            .text.GenerateFFT__* .text.InitializeWaveBinPhases__* .text.GenerateDistanceFalloff__*
            .text.GenerateDistanceKernel__* .text.FillFftKernel__* .text.FillFftDistance__*
            .text.ApplyFft__* .text.FinalizeFft__* .text.SetWaveLighting__* .text.BuildWaveLightingTable__*
            .text.UpdateWaveSpectrum__* .text.UpdateWaveNormals__* .text.PublishWaveMesh__*
            .text.ApplyWaveformToMesh__* .text.ApplyWaveNode__* .text.ApplyWaveformToNode__*
            .text.ApplyCurrentWaveformToNode__* .text.ApplyWaveformToModel__*
            .text.PrepareWaveReflectionColours__* .text.ApplyWaveReflectionMesh__*
            .text.ApplyWaveReflectionToMesh__* .text.ApplyWaveReflectionTree__*
            .text.ApplyWaveReflectionToNode__* .text.ReadWaterSurfaceGrid__*
            .text.CollectWaterSurfaceCandidates__* .text.FindWaterSurfaceHeight__*
            .text.ContainsWaterSurfaceQuad__* .text.SelectWaterSurfaceCell__*
            .text.SampleWaterSurfaceHeight__* .text.UpdateFloatingSurfaceProjection__*
            .text.UpdateFloatingSurfaceProjectionTree__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/model_texture_coordinates_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/mt7_materials.cpp.obj(.text.GetMT7VertexColourType__*))
        KEEP(*/mt7_geometry.cpp.obj(
            .text.UnpackGeometryColour__* .text.PackGeometryColour__* .text.GeometryLightDistance__*
            .text.BakeMT7GeometryLightMesh__*))
        KEEP(*/mt7_geometry.cpp.obj(.text.ResetMT7GeometryLightMesh__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/platform/dc/particle_effects.cpp.obj(
            .text.NextFftReversedIndex__* .text.InitializeFftTwiddlesSmall__*
            .text.InitializeFftTwiddles__* .text.InitializeFftTwiddles32__* .text.FftReverse8__*))
        KEEP(*/particle_fft.cpp.obj(.text.FftReverse16__* .text.FftReverse32__*))
        KEEP(*/particle_fft.cpp.obj(.text.FftReverseBits__*))
        KEEP(*/fft_radix4.S.obj(.text.*))
        KEEP(*/particle_fft.cpp.obj(.text.FftInverseStages__*))
        KEEP(*/particle_fft.cpp.obj(.text.FftForwardHalves__*))
        KEEP(*/particle_fft.cpp.obj(
            .text.FftInverseHalves__* .text.FftForwardFinal__* .text.FftInverseScale__*
            .text.FftForward8__* .text.FftInverse8__* .text.FftForward16__*))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.FftInverse16__*))
        KEEP(*/particle_fft.cpp.obj(
            .text.FftForward32__* .text.FftInverse32__* .text.FftForward__* .text.FftInverse__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/platform/dc/particle_effects.cpp.obj(.text.*))
        KEEP(*/shadow_dc.cpp.obj(.text.FillWaveSpectrum__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/shadow_dc.cpp.obj(
            .text.EvaluateCurve__* .text.EvaluateCurveSegment__* .text.EvaluateCurveSegmentCubic__*
            .text.ScaleCurve__* .text.OffsetCurve__* .text.SwapCurveKeys__* .text.EvaluateCurveSlope__*
            .text.EvaluateCurveSlopeSegment__* .text.EvaluateCurveSlopeCubic__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(
            .text.InitializeMotionRig__* .text.mtwkGetScaleFactorFor__* .text.mtwkRigEvaluateControllers__*
            .text.UpdateAnimRate__* .text.ReadMotionKeyBlock__* .text.SkipMotionKeyBlock__*
            .text.SetMotionStreamFlags__* .text.SampleMotionRigChannelAdvance__* .text.DecodeMotnFloat__*
            .text.AimBasisAtTarget__* .text.AlignFrameToTarget_Vector__* .text.SolveJointAngle__*
            .text.IK_BuildAndSolve__*))
        KEEP(*/motion_work_dc.cpp.obj(.text.mtwkGetRegionClocks__*))
        KEEP(*/motion_rig.cpp.obj(.text.SetOverrideBlendTime__* .text.SetCustomMotionOverride__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(.text.ReadMotionArm__*))
        KEEP(*/motion_rig.cpp.obj(.text.EvaluateArm__*))
        KEEP(*/motion_rig.cpp.obj(
            .text.Arm_ChannelsToBasis_Prepass__* .text.Arm_ChannelsToTransforms__*
            .text.SolveArmIK2Bone_FKBlend__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(.text.ReadMotionBase__*))
        KEEP(*/motion_rig.cpp.obj(.text.EvaluateBase__*))
        KEEP(*/motion_rig.cpp.obj(
            .text.InitBaseRig__* .text.BakeBaseChannelsToPose__* .text.InterpolateAnimationFrame__*
            .text.BuildChannelTransformAtTime__* .text.TranslatePelvisFromChannels__* .text.SolveBase__*
            .text.SetGaitSplitFraction__* .text.SetGaitLeadLimitFraction__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(.text.ReadMotionChest__*))
        KEEP(*/motion_rig.cpp.obj(.text.EvaluateChestBlend__*))
        KEEP(*/motion_rig.cpp.obj(
            .text.EvaluateChest__* .text.BakeChestChannelsToPose__* .text.SolveChestLookAt__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(.text.ReadMotionHead__*))
        KEEP(*/motion_rig.cpp.obj(.text.EvaluateHead__*))
        KEEP(*/motion_rig.cpp.obj(
            .text.SolveHead__* .text.BakeHeadChannelsToPose__* .text.SolveHeadLookAt__*
            .text.Matrix4x4_PushMatrixAndTranslate__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/motion_rig.cpp.obj(.text.EvaluateObjectMotionAndTransform__*))
        KEEP(*/motion_rig.cpp.obj(.text.ChannelsToWorld_PVA__* .text.SampleMotionRigChannelPVA__*))
        KEEP(*/motion_rig.cpp.obj(.text.CaptureChannelsToSourcePose__*))
        KEEP(*/motion_rig.cpp.obj(.text.ChannelsToPoseColumns__*))
        KEEP(*/motion_rig.cpp.obj(.text.AxisAngleToBasisSlerp__*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/motion_work_dc.cpp.obj(.text.MotionRigVersionError__*))
        KEEP(*/mt7_vertex_colours.S.obj(.text.*))
        KEEP(*/mt7_prepare.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/mt7_modifier.cpp.obj(.text))
        . = ALIGN(32);
        KEEP(*/mt7_version.cpp.obj(.text.MT7TexturePreparationNullsub__*))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/mt7_version.cpp.obj(.text.*))
        KEEP(*/mt7_settings.cpp.obj(.text))
        KEEP(*/mt7_draw.cpp.obj(
            .text.SubmitSingleLightMT7Mesh__* .text.SubmitSingleLightMT7MeshAlpha__*
            .text.PrepareMT7Projection__* .text.PrepareMT7PrePassProjection__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/mt7_draw.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/mt7_packets.S.obj(.text.*))
        KEEP(*/memcpy32.obj(PSG))
        . = 0x1a6220;
        FILL(0x09000900);
        KEEP(*/am2_vector.S.obj(.text.shenmue_dc_arctan2_byte))
        . = 0x1a6300;  KEEP(*/am2_vector.S.obj(.text.njSin))
        . = 0x1a6308;  KEEP(*/am2_vector.S.obj(.text.njCos .text.CalculateItemLookSinCos__*))
        FILL(0);
        . = 0x1a631c;
        KEEP(*/graphics_state.S.obj(.text.*))
        KEEP(*/nlltcalc2.obj(PSG))
        . = 0x1a6700;
        FILL(0x09000900);
        KEEP(*/nlltchke.obj(PSG))
        KEEP(*/nlmsta.obj(PSG))
        KEEP(*/matrix_registers.S.obj(.text.AddCurrentMatrix__*))
        . = 0x1a6950;  KEEP(*/matrix_registers.S.obj(.text.TransformPosition__*))
        KEEP(*/matrix_registers.S.obj(.text.shenmue_dc_transform_vector4))
        KEEP(*/matrix_registers.S.obj(.text.TransformPoint__* .text.Transform__*))
        KEEP(*/matrix_registers.S.obj(.text.NormalizeAndSetTransformMatrix__*))
        . = 0x1a6a30;  KEEP(*/matrix_registers.S.obj(
            .text.shenmue_dc_store_xmtrx .text.shenmue_dc_store_xmtrx3x3 .text.shenmue_dc_store_xmtrx_basis
            .text.shenmue_dc_store_xmtrx4x3 .text.shenmue_dc_store_xmtrx_pairs .text.GetTranslation__*
            .text.shenmue_dc_load_xmtrx3x3 .text.shenmue_dc_load_xmtrx_basis .text.shenmue_dc_load_xmtrx4x3
            .text.shenmue_dc_load_xmtrx .text.shenmue_dc_load_xmtrx_pairs .text.MultiplyWithPrePassMatrix__*))
        . = 0x1a6c10;  KEEP(*/mt7_matrix.S.obj(.text.dc_mt7_matrix))
        . = 0x1a6c80;  KEEP(*/matrix_registers.S.obj(.text.MultiplyCurrentMatrixFromRight__*))
        KEEP(*/matrix_registers.S.obj(
            .text.shenmue_dc_pop_matrix_stack_entry .text.PopCurrentMatrix__* .text.Matrix4x4_Push__*))
        KEEP(*/matrix_registers.S.obj(.text.InvertRigidTransform__*))
        KEEP(*/matrix_registers.S.obj(
            .text.shenmue_dc_negate_xmtrx_rows_yz .text.shenmue_dc_negate_xmtrx_row_z
            .text.shenmue_dc_negate_xmtrx_rows_xz .text.shenmue_dc_negate_xmtrx_row_x
            .text.shenmue_dc_negate_xmtrx_rows_xy .text.shenmue_dc_negate_xmtrx_row_y .text.RotateXSinCos__*))
        . = 0x1a6ed0;  KEEP(*/am2_vector.S.obj(.text.RotateAroundX_Wrapper__*))
        KEEP(*/matrix_registers.S.obj(
            .text.shenmue_dc_rotate_x_inverse_sincos .text.shenmue_dc_rotate_x_inverse .text.RotateYSinCos__*))
        . = 0x1a6f90;  KEEP(*/am2_vector.S.obj(.text.RotateAroundY_Wrapper__*))
        KEEP(*/matrix_registers.S.obj(
            .text.shenmue_dc_rotate_y_inverse_sincos .text.shenmue_dc_rotate_y_inverse .text.RotateZSinCos__*))
        . = 0x1a7040;  KEEP(*/am2_vector.S.obj(.text.RotateAroundZ_Wrapper__*))
        KEEP(*/matrix_registers.S.obj(.text.shenmue_dc_rotate_z_inverse_sincos .text.shenmue_dc_rotate_z_inverse))
        KEEP(*/am2_vector.S.obj(.text.Scale__*))
        KEEP(*/am2_vector.S.obj(.text.am2ScaleXmtrxRows))
        . = 0x1a7120;  KEEP(*/matrix_registers.S.obj(.text.SetCurrentMatrixTranslation__*))
        . = 0x1a7130;  KEEP(*/matrix_registers.S.obj(.text.SubtractCurrentMatrix__* .text.AffineProjectionSwap__*))
        . = 0x1a71b0;  KEEP(*/matrix_registers.S.obj(.text.preTranslate__*))
        . = 0x1a71c0;  KEEP(*/matrix_registers.S.obj(.text.UnitCurrentMatrix__*))
        KEEP(*/matrix_registers.S.obj(.text.*))
        FILL(0);
        . = 0x1a7200;
        FILL(0x09000900);
        KEEP(*/am2_vector.S.obj(.text.am2Vector3AddInPlace))
        . = 0x1a7220;  KEEP(*/am2_vector.S.obj(.text.am2Vector3Add))
        . = 0x1a7240;  KEEP(*/am2_vector.S.obj(.text.am2Vector3Combine))
        . = 0x1a7270;  KEEP(*/am2_vector.S.obj(.text.njInnerProduct))
        . = 0x1a7290;  KEEP(*/am2_vector.S.obj(.text.am2Vector3Distance))
        . = 0x1a72b0;  KEEP(*/am2_vector.S.obj(.text.njOuterProduct))
        . = 0x1a72f0;  KEEP(*/am2_vector.S.obj(.text.am2Vector3CrossLength))
        . = 0x1a7330;  KEEP(*/am2_vector.S.obj(.text.am2Vector3Scale))
        . = 0x1a7350;  KEEP(*/am2_vector.S.obj(.text.njScalor .text.am2Vector3LengthSquared))
        . = 0x1a7370;  KEEP(*/am2_vector.S.obj(.text.am2Vector3SubtractInPlace))
        . = 0x1a7390;  KEEP(*/am2_vector.S.obj(.text.am2Vector3Subtract))
        . = 0x1a73b0;  KEEP(*/am2_vector.S.obj(.text.njUnitVector))
        . = 0x1a73e0;  KEEP(*/am2_vector.S.obj(.text.*))
        FILL(0);
        . = 0x1a7420;
        FILL(0x09000900);
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.DrawPolygonStrip__* .text.DrawTransparentPolygonStrip__* .text.DrawTextureStrip__*
            .text.DrawTransparentTextureStrip__* .text.DrawTextureHStrip__*
            .text.DrawTransparentTextureHStrip__*))
        KEEP(*/texture_cache_dc.cpp.obj(.text.InitializeModifierPolygonContext__*))
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.InitializeModifierVolumeFirstContext__* .text.InitializeModifierVolumeLastContext__*
            .text.InitializeModifierVolumeNormalContext__* .text.SetModifierVolumeFirstTexture__*
            .text.SetModifierVolumeLastTexture__* .text.SetModifierVolumeNormalTexture__*))
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.InitializeModifierVolumeContexts__* .text.DrawModifierVolume__* .text.DrawModifierPolygonStrip__*))
        KEEP(*/texture_cache_dc.cpp.obj(.text.DrawTextureModifierStrip__*))
        KEEP(*/sdk.cpp.obj(
            .text.InitializeGraphicsWorkspace__* .text.RestoreGraphicsWorkspace__*
            .text.ResetGraphicsWorkspace__* .text.PushGraphicsWorkspace__* .text.PopGraphicsWorkspace__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.CreateTextureSurfaces__* .text.CreateSequentialTextureSurface__*
            .text.CreateTextureSurfacesFromOffsets__* .text.LoadPvrTexture__* .text.LoadPvrTextureAt__*
            .text.ReloadTextureCacheSurface__* .text.ReleaseTextureCacheSurface__*
            .text.GetTextureCreationCount__* .text.BindTextureCacheSurface__*
            .text.CreateTextureCacheSlot__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/texture_cache_dc.cpp.obj(.text.CreateTextureCacheSurface__*))
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.InitializeTextureCache__* .text.ResetTextureCache__* .text.SetTextureIndexBase__*
            .text.ReloadTextureIndex__* .text.ReloadTextureIndexRequest__* .text.CopyTextureIndexPixels__*
            .text.GetFreeTextureMemory__* .text.GetLargestFreeTextureBlock__*
            .text.AllocateTextureCacheSurface__* .text.FreeTextureCacheSurface__*
            .text.BindTextureIndexPacketState__*))
        KEEP(*/texture_cache_dc.cpp.obj(.text.CollectTextureCacheGarbage__*))
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.SetTextureSourceCallback__* .text.GetTextureDimensionBits__*
            .text.BindTextureSurfacePacketState__*))
        KEEP(*/texture_cache_dc.cpp.obj(
            .text.InitializeTextureSurfaceStorage__* .text.BuildTextureSurfacePacketState__*
            .text.UpdateTextureSurfacePacketState__* .text.ReleaseTextureCacheSurfaces__*
            .text.InitializeDefaultTextureSurface__*))
        KEEP(*/texture_cache_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/palette_dc.cpp.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/sdk.cpp.obj(.text.GetGraphicsBuildDate__*))
        . = 0x1a9660;  KEEP(*/mt7_projection.cpp.obj(.text.SetMT7PALHeightRatio__*))
        KEEP(*/sdk.cpp.obj(.text.ApplyExtendedPAL__* .text.InitializeVertexDma__*))
        . = 0x1a9720;  KEEP(*/sdk.cpp.obj(
            .text.SubmitFrame__* .text.SetPolygonContextMode__* .text.SetPolygonContextShading__*
            .text.UpdatePolygonContextSpecular__* .text.UpdatePolygonContextAlpha__*))
        KEEP(*/sdk.cpp.obj(.text.njTextureFilterMode))
        . = 0x1a98e0;  KEEP(*/sdk.cpp.obj(.text.InitializePolygonContext__* .text.InitializeBackgroundContext__*))
        KEEP(*/sdk.cpp.obj(.text.SetBackgroundColours__* .text.InitializeVertexBuffer__*))
        . = 0x1a9ae0;  KEEP(*/sdk.cpp.obj(
            .text.InitializeGraphicsDevice__* .text.InitializeSystem__* .text.InitializeAlternateSystem__*
            .text.SetWaitVsyncCount__*))
        . = 0x1a9da0;  KEEP(*/sdk.cpp.obj(
            .text.SetFogTableColour__* .text.SetFogVertexColour__* .text.SetFogTable__*
            .text.SetPolygonContextCulling__* .text.SetCullingRegister__* .text.SetBorderColour__*
            .text.SnapshotVertexBufferPointers__* .text.GetVertexBufferUsage__*))
        KEEP(*/screen.cpp.obj(.text.SetVertexListClipping__*))
        KEEP(*/sdk.cpp.obj(.text.SetUserClipMode__*))
        KEEP(*/screen.cpp.obj(.text.SetVertexListClipMode__*))
        KEEP(*/sdk.cpp.obj(.text.ChangeDisplayFilterMode__* .text.GetCurrentScanline__*))
        . = 0x1aa080;  KEEP(*/sdk.cpp.obj(.text.RegisterWeatherTaskCallback__*))
        KEEP(*/sdk.cpp.obj(
            .text.SetEndOfVertexCallback__* .text.SetVSyncCallback__* .text.SetHSyncCallback__*
            .text.SetHSyncLine__* .text.SetTexOverflowCallback__* .text.SetStripOverRunCallback__*))
        KEEP(*/sdk.cpp.obj(.text.ConfigureRenderingBuffers__Q37shenmue2dc3sdkUl))
        KEEP(*/sdk.cpp.obj(.text.SetTextureMemorySize__* .text.InitializeRenderingMode__*))
        KEEP(*/sdk.cpp.obj(
            .text.SetTripleBufferMode__* .text.SetDirectTransferList__*
            .text.EnableStripBuffer__* .text.DisableStripBuffer__*
            .text.DisableRenderWait__* .text.EnableRenderWait__*))
        . = 0x1aa420;  KEEP(*/sdk.cpp.obj(.text.SetPunchThroughBufferSize__*))
        KEEP(*/sdk.cpp.obj(.text.SetVertexWorkBase__*))
        KEEP(*/sdk.cpp.obj(.text.ConfigureVertexBuffer__*))
        . = 0x1aa6c0;  KEEP(*/sdk.cpp.obj(.text.SetVertexBufferSizes__*))
        KEEP(*/sdk.cpp.obj(
            .text.EnableTextureTransferWait__Q37shenmue2dc3sdkv
            .text.DisableTextureTransferWait__Q37shenmue2dc3sdkv))
        KEEP(*/sdk_gap6.S.obj(.text.*))
        KEEP(*/sdk.cpp.obj(.text.CollectSystemMetrics__*))
        KEEP(*/sdk.cpp.obj(.text.GetRenderMicroseconds__* .text.GetDmaMicroseconds__*))
        KEEP(*/frame_dc.cpp.obj(.text.GetAdditionalVertexBufferUsage__*))
        KEEP(*/sdk.cpp.obj(.text.GetVertexBufferDelta__* .text.CopyFramebuffer__* .text.CopyFramebufferThumbnail__*))
        KEEP(*/sdk.cpp.obj(.text.ReadTimerCounter__* .text.TimerTicksToMicroseconds__*))
        KEEP(*/sdk.cpp.obj(.text.GetTimerCounterDifference__*))
        KEEP(*/sdk.cpp.obj(.text.StartTimer__* .text.GetElapsedMicroseconds__* .text.StopTimer__* .text.njSetColorClamp))
        KEEP(*/mt7_materials.cpp.obj(.text.*))
        KEEP(*/sdk.cpp.obj(.text.HaltWithErrorBorder__* .text.FatalErrorNullsub__*))
        KEEP(*/sdk.cpp.obj(.text.SetFatalErrorHandler__*))
        . = 0x1aacc0;  KEEP(*/sdk.cpp.obj(.text.EnableAnotherModifier__* .text.SetPunchThroughAlphaReference__*))
        KEEP(*/mt7_display.cpp.obj(.text))
        FILL(0);
        . = 0x1ab000;
        FILL(0x09000900);
        KEEP(*/s2/math.cpp.obj(.text.ComputeInverseAngleRatio__*))
        KEEP(*/event_vector_dc.cpp.obj(
            .text.ComputeReciprocalNormalizedAngleRatio__* .text.ArcCotFixed__*
            .text.ComputeReciprocalInverseAngleRatio__*))
        KEEP(*/event_vector_dc.cpp.obj(.text.ComputeNormalizedAngleRatio__*))
        KEEP(*/sdk.cpp.obj(.text.SignedSquareRoot__* .text.ArcTanFixed__* .text.ArcTan2Fixed__*))
        . = 0x1ab340;  KEEP(*/ceilf.c.obj(.text.ceilf))
        . = 0x1ab360;  KEEP(*/sdk.cpp.obj(.text.CosFixed__* .text.CosecantFixed__*))
        KEEP(*/trigonometry.cpp.obj(.text.CosRadians__*))
        KEEP(*/sdk.cpp.obj(.text.CoshFixed__* .text.CotangentFixed__*))
        . = 0x1ab4c0;  KEEP(*/common/math.cpp.obj(.text.fast_expf_approx__*))
        KEEP(*/sdk.cpp.obj(.text.floorf .text.FractionalPart__Q37shenmue2dc3sdkf .text.ReciprocalSignedSquareRoot__Q37shenmue2dc3sdkf))
        KEEP(*/sdk.cpp.obj(.text.InverseSqrt__*))
        KEEP(*/common/math.cpp.obj(.text.fast_ldexpf__*))
        KEEP(*/common/math.cpp.obj(
            .text.fast_logf_approx__* .text.fast_log10f_approx__* .text.fast_log2f_approx__*
            .text.fast_powf_approx__*))
        KEEP(*/sdk.cpp.obj(
            .text.RandomInt__* .text.RandomFloat__* .text.SeedRandom__* .text.TruncateFloat__*
            .text.RoundAwayFromZero__*))
        KEEP(*/sdk.cpp.obj(.text.SecantFixed__*))
        KEEP(*/sdk.cpp.obj(.text.SinFixed__* .text.SinhFixed__*))
        KEEP(*/trigonometry.cpp.obj(.text.SinRadians__*))
        KEEP(*/trigonometry.cpp.obj(.text.ReduceRadiansTangent__* .text.TanRadians__*))
        KEEP(*/trigonometry.cpp.obj(.text.*))
        KEEP(*/sdk.cpp.obj(.text.TanFixed__*))
        KEEP(*/sdk.cpp.obj(.text.TanhFixed__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenFontPixels__* .text.SetDebugScreenPrintDepth__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenTileClipMode__*))
        . = 0x1abde0;  KEEP(*/debug_screen_dc.cpp.obj(.text.InitializeDebugScreenPrint__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenPrintOrientation__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenOpaqueList__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenTextureMode__* .text.ResetDebugScreenPrintHeader__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.WriteDebugScreenGlyph__*))
        KEEP(*/sdk.cpp.obj(.text.EnablePrint__* .text.DisablePrint__*))
        KEEP(*/graphics_dc.cpp.obj(.text.SetPrintCharacterSize__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.DrawDebugScreenString__* .text.SetDebugScreenTextPosition__*))
        KEEP(*/debug_screen_dc.cpp.obj(.text.SetDebugScreenTextColour__* .text.shenmue_s2_event_DebugLogToScreen))
        . = 0x1ac4a0;  KEEP(*/nj_fog.c.obj(.text))
        FILL(0);
        . = 0x1ac640;
        FILL(0x09000900);
        KEEP(*/model_render_dc.cpp.obj(.text.SetMT7UserClipMode__* .text.SetMT7ModifierMode__*))
        KEEP(*/model_render_dc.cpp.obj(
            .text.SetMT7PolygonFogMode__* .text.SetMT7PolygonColourClamp__* .text.SetMT7MipmapAdjust__*))
        KEEP(*/model_render_dc.cpp.obj(.text.SetMirroredModelDrawMode__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/sdk.cpp.obj(
            .text.InitializeLightState__* .text.SetLightProcessingEnabled__* .text.SetLightDirection__*))
        KEEP(*/sdk.cpp.obj(.text.SetLightPosition__*))
        KEEP(*/graphics_dc.cpp.obj(.text.SetLightAttenuation__*))
        KEEP(*/sdk.cpp.obj(.text.SetLightRange__* .text.SetLightAngleCosine__*))
        KEEP(*/sdk.cpp.obj(.text.SetLightAngleSinCos__* .text.SetLightAngle__* .text.SetLightAngleRadians__*))
        KEEP(*/sdk.cpp.obj(.text.SetLightType__*))
        KEEP(*/sdk.cpp.obj(.text.SetAmbientLight__*))
        KEEP(*/graphics_dc.cpp.obj(.text.SetLightModelColour__*))
        KEEP(*/sdk.cpp.obj(.text.TransformLightRecords__* .text.TransformSingleLightRecord__*))
        KEEP(*/sdk.cpp.obj(.text.SetLightEnabled__* .text.SuspendLights__* .text.ResumeLights__*))
        . = 0x1acdc0;  KEEP(*/sdk.cpp.obj(.text.GetAmbientLight__* .text.SetAmbientLightValue__*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/matrix_stack.cpp.obj(.text.TransformPoints__* .text.TransformVectors__* .text.SetupStack__*))
        KEEP(*/matrix_stack.cpp.obj(
            .text.CopyMatrix__* .text.GetMatrixDeterminant__* .text.GetMatrix__* .text.GetMatrix3x3__*
            .text.GetMatrixBasis__* .text.GetMatrix4x3__* .text.GetMatrixPairs__*
            .text.OrthogonalizeMatrix__* .text.GetPreviousMatrix__*
            .text.MatrixStack_InitStackTableEntries__* .text.MatrixStack_InitTransformMatrixStack__*))
        KEEP(*/matrix_inverse_dc.cpp.obj(.text.InvertMatrix__*))
        . = 0x1ad4a0;  KEEP(*/matrix_stack.cpp.obj(.text.LoadMatrix3x3__*))
        KEEP(*/motion_rig.cpp.obj(.text.SwizzledBasis3x4IntoActiveFrom__*))
        KEEP(*/matrix_stack.cpp.obj(.text.LoadMatrix4x3__*))
        KEEP(*/matrix_stack.cpp.obj(
            .text.CalcCameraTransform__Q27shenmue12matrix_stackPCQ27shenmuet8Vector3T1ZfT1Us
            .text.CalcCameraTransformWithUp__* .text.CalcCameraTransformWithUpReversed__*
            .text.LoadMatrix__* .text.LoadMatrixPairs__*))
        KEEP(*/matrix_inverse_dc.cpp.obj(.text.FactorizeMatrix__*))
        . = 0x1ad9e0;  KEEP(*/character_draw_dc.cpp.obj(.text.ApplyCharacterMirrorPlane__*))
        KEEP(*/matrix_stack.cpp.obj(
            .text.SetActiveStack__* .text.MultiplyPreviousMatrix__* .text.MultiplyPrimaryMatrix__*
            .text.PushMultipliedPrimaryMatrix__* .text.PushPrimaryMatrix__*))
        KEEP(*/character_draw_dc.cpp.obj(.text.*))
        KEEP(*/matrix_stack.cpp.obj(.text.DiscardMatrices__* .text.PushUnitMatrix__*))
        KEEP(*/s2/math.cpp.obj(.text.Matrix4x4_ApplyAngleRotationToVector__*))
        . = 0x1adec0;  KEEP(*/s2/math.cpp.obj(
            .text.Matrix4x4_ApplyNormalizedAngleRotation__* .text.Matrix4x4_BuildAndApplyRotationMatrix__*))
        KEEP(*/matrix_stack.cpp.obj(
            .text.RotateXRadians__* .text.RotateXInverseRadians__* .text.RotateYRadians__*
            .text.RotateYInverseRadians__* .text.RotateZRadians__* .text.RotateZInverseRadians__*))
        KEEP(*/s2/math.cpp.obj(.text.Matrix4x4_BuildRotationMatrix__*))
        KEEP(*/matrix_stack.cpp.obj(.text.TranslateInverseVector__*))
        KEEP(*/matrix_stack.cpp.obj(.text.TranslateVector__*))
        KEEP(*/modifier_vertices_dc.cpp.obj(.text.SetVectorLength__*))
        KEEP(*/cloth.cpp.obj(.text.clmdTriangleNormal__*))
        KEEP(*/modifier_vertices_dc.cpp.obj(.text.*))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/mt7_projection.cpp.obj(.text.SetMT7Frustum__* .text.SetMT7ReversedFrustum__*))
        KEEP(*/matrix_stack.cpp.obj(
            .text.UpdateWorldToScreenMatrix__* .text.UpdatePrePassWorldToScreenMatrix__*
            .text.UpdateWorldToViewMatrix__*))
        KEEP(*/mt7_projection.cpp.obj(
            .text.SetMT7ProjectionOffset__* .text.SetMT7Perspective__* .text.SetMT7HorizontalPerspective__*
            .text.SetMT7ReversedPerspective__* .text.SetMT7ReversedHorizontalPerspective__*))
        KEEP(*/matrix_stack.cpp.obj(.text.ProjectWorldPointToScreen__* .text.TransformPointToView__*))
        KEEP(*/mt7_projection.cpp.obj(.text.BuildMT7ViewportTransform__*))
        KEEP(*/mt7_projection.cpp.obj(.text.SetMT7Viewport__*))
        KEEP(*/mt7_projection.cpp.obj(.text.SetMT7PixelClipping__*))
        . = 0x1af560;  KEEP(*/mt7_projection.cpp.obj(.text.ProjectMT7ViewportPoint__* .text.LoadMT7ViewportScreenMatrix__*))
        KEEP(*/modifier_volume_dc.cpp.obj(.text))
        . = 0x1af740;  KEEP(*/sdk.cpp.obj(.text.SetModelScale__*))
        KEEP(*/mt7_projection.cpp.obj(.text.*))
        KEEP(*/mt7_matrix.S.obj(.text.*))
        FILL(0);
        . = 0x1af8a0;
        FILL(0x09000900);
        KEEP(*/aica_driver_dc.c.obj(.text))
        KEEP(*/aica_stream_dc.c.obj(.text))
        KEEP(*/imask.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/gd_core.c.obj(.text.gdFsReadInt))
        KEEP(*/gd_core.c.obj(.text.gdFsIsVolume .text.gdFsSetGlobalErrG))
        . = 0x1b5d40;  KEEP(*/gd_core.c.obj(.text.gdFsCheckCommand))
        . = 0x1b6140;  KEEP(*/gd_core.c.obj(.text.gdFsReadWG))
        . = 0x1b61a0;  KEEP(*/gd_core.c.obj(.text.gdFsOnDma .text.gdFsOnSync))
        . = 0x1b6200;  KEEP(*/gd_core.c.obj(.text.gdFsSetParent))
        . = 0x1b6220;  KEEP(*/gd_core.c.obj(.text.gdFsMount))
        . = 0x1b6640;  KEEP(*/gd_core.c.obj(.text.gdFsInit))
        . = 0x1b6660;  KEEP(*/gd_core.c.obj(.text.gdFsInitG .text.gdFsReinitG .text.gdFsFinishG .text.gdFsLoadDirG))
        . = 0x1b6a80;  KEEP(*/gd_core.c.obj(.text.gdFsLoadDirFastG))
        . = 0x1b6aa0;  KEEP(*/gd_core.c.obj(.text.gdFsSetDirG .text.gdFsGetDirInfoG))
        . = 0x1b6ba0;  KEEP(*/gd_core.c.obj(.text.gdFsCreateHnG .text.gdFsOpenG))
        KEEP(*/gd_core.c.obj(.text.gdFsOpenFastG))
        KEEP(*/gd_core.c.obj(.text.gdFsOpenRangeG))
        . = 0x1b6dc0;  KEEP(*/gd_core.c.obj(.text.gdFsExecServerG))
        . = 0x1b6e00;  KEEP(*/gd_core.c.obj(.text.gdFsGetGlobalErrG .text.gdFsGetWorkHnG .text.gdFsGetSysHnG))
        . = 0x1b6e60;  KEEP(*/gd_core.c.obj(.text.gdFsGetTocG .text.gdFsGetDrvStatG))
        KEEP(*/gd_play.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/gd_dir.c.obj(.text.gdFsToUpper .text.gdFsCopy .text.gdFsCompare))
        KEEP(*/gd_dir.c.obj(.text.gdFsStringEqual .text.gdFsStringEqualNoCase .text.gdFsNameLength .text.gdFsNameHash .text.gdFsParseRecord))
        . = 0x1b7a00;  KEEP(*/gd_core.c.obj(.text.gdFsReadDirectory))
        . = 0x1b7b20;  KEEP(*/gd_dir.c.obj(.text.gdFsFindRecord))
        . = 0x1b7bc0;  KEEP(*/gd_core.c.obj(.text.*))
        FILL(0);
        . = 0x1b7ec0;
        KEEP(*/gd_handle.c.obj(.text))
        . = ALIGN(32);
        KEEP(*/gd_api.c.obj(.text))
        . = 0x1b93e0;  KEEP(*/gd_driver.c.obj(.text))
        . = 0x1b9b80;
        FILL(0x09000900);
        KEEP(*/gd_dec.c.obj(.text.gdDecCrc .text.gdDecCheckCrc))
        KEEP(*/gd_dec.c.obj(.text.gdDecBcdToBin .text.gdDecMsfToFad))
        KEEP(*/gd_dec.c.obj(.text.gdFsDecodeAudio))
        KEEP(*/gdc_lib.S.obj(.text.*))
        FILL(0);
        . = 0x1b9f00;
        FILL(0x09000900);
        KEEP(*/peripheral.c.obj(.text.kdVbInHandler .text.kdDmaEndHandler0 .text.kdPollFrame))
        KEEP(*/kdapi.c.obj(.text.kdExecGun))
        KEEP(*/kdapi.c.obj(.text.kdDmaEndHandler1))
        KEEP(*/kdapi.c.obj(.text.kdVbOverHandler .text.kdCopyDevices))
        KEEP(*/peripheral.c.obj(.text.kdInitInterrupts))
        . = 0x1ba320;  KEEP(*/peripheral.c.obj(.text.kdInitSystem .text.kdInitSystemEx))
        KEEP(*/peripheral.c.obj(.text.kdSendFrame))
        KEEP(*/peripheral.c.obj(.text.kdScanGunTrigger .text.kdRecvFrame))
        KEEP(*/peripheral.c.obj(.text.kdExitSystem))
        . = 0x1baa40;  KEEP(*/peripheral.c.obj(.text.kdGetDevice))
        . = 0x1baa60;  KEEP(*/peripheral.c.obj(
            .text.kdGetDeviceInfo .text.kdGetPortStatus .text.kdGetStatus .text.kdSetDeviceRequest
            .text.kdSetAllStatusRequest .text.kdSetDeviceReset .text.kdSetDeviceKill .text.kdSetGetCondition
            .text.kdSetGetMediaInfo .text.kdSetBlockRead .text.kdSetBlockWrite))
        KEEP(*/kdapi.c.obj(.text.kdSetGetLastError))
        KEEP(*/peripheral.c.obj(.text.kdSetARControl .text.kdSetFT4Control .text.kdSetSetCondition
            .text.kdSetTransmitAgain .text.kdSetResetPattern .text.kdGetVersion))
        . = 0x1baec0;  KEEP(*/peripheral.c.obj(.text.kdIsChanged .text.kdRecognizeChanged))
        KEEP(*/peripheral.c.obj(.text.kdFunctionData .text.kdDevGetControllerInfo))
        KEEP(*/kdapi.c.obj(.text.kdDevGetStorageInfo))
        KEEP(*/peripheral.c.obj(.text.kdDevGetSIPInfo))
        . = 0x1bb0e0;  KEEP(*/peripheral.c.obj(.text.kdDevGetLCDInfo .text.kdDevGetTimerInfo .text.kdDevGetGunInfo .text.kdDevGetVibrationInfo))
        KEEP(*/peripheral.c.obj(
            .text.kdSetDriverMode .text.kdGetDriverMode .text.kdGetSystemInfo .text.kdGetGunPosition
            .text.kdGetGunLatchedPort .text.kdSetGunTrigger .text.kdSetGunCallback))
        KEEP(*/peripheral.c.obj(.text.kdSetHandler))
        KEEP(*/kdapi.c.obj(.text.kdSetCallback))
        KEEP(*/kdcommand.S.obj(.text.*))
        KEEP(*/lcd.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/peripheral.c.obj(.text.pdVmsLcdWrite .text.pdVmsLcdWrite1 .text.pdVmsLcdIsReady .text.pdVmsLcdBlt))
        KEEP(*/mpframe.c.obj(.text.mpdrv_init .text.mpdrv_init_ex .text.mpdrv_set_frame))
        KEEP(*/platform/dc/generated/eu/lcdvms.S.obj(.text.FUN_8c1f4680 .text.FUN_8c1f5a60))
        KEEP(*/mpframe.c.obj(.text.mpdrv_frame_unlock .text.mpdrv_frame_receive))
        KEEP(*/kdapi.c.obj(.text.mpdrv_exit))
        KEEP(*/mpapi.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/mpdrv.c.obj(.text.mpdrv_init_work .text.mpdrv_set_nop .text.mpdrv_set_command .text.mpdrv_set_command_direct))
        KEEP(*/mpdrv.c.obj(
            .text.mpdrv_set_reset .text.mpdrv_set_occupy .text.mpdrv_set_release .text.mpdrv_receive_root
            .text.mpdrv_receive_port))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_check_connection .text.mpdrv_clear_header))
        KEEP(*/mpdrv.c.obj(
            .text.mpdrv_receive_header .text.mpdrv_receive_main .text.mpdrv_receive_unit .text.mpdrv_receive_info
            .text.mpdrv_clear_info))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f73a0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_getcond_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7460))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_dreq_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7520))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_dkill_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f75e0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_dreset_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f76a0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_allstatreq_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7760))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_getminfo_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7820))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_bread_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f78e0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_bwrite_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f79a0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_getlerr_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7a60))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_transagain_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7b20))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_arctrl_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7be0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_ft4ctrl_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7ca0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_setcond_ns))
        KEEP(*/vmsrequest.c.obj(.text.mpdrv_set_hreset))
        KEEP(*/vmsrequest.c.obj(.text.mpdrv_set_hreset_ns))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c1f7da0))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_set_end_ns .text.mpdrv_fill))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_physical_address))
        KEEP(*/mpdrv.c.obj(.text.mpdrv_virtual_address .text.mpdrv_init_registers))
        KEEP(*/mpdrv.c.obj(.data.mpSemaphoreAddress))
        KEEP(*/mpdrv.c.obj(.data.mpSemaphore))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/pdalarm.c.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/peripheral.c.obj(.text.pdSetIntFunction))
        KEEP(*/pdconvert.c.obj(.text.pdClearPeripheral .text.pdConvertCondition))
        KEEP(*/pddirect.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/peripheral.c.obj(.text.pdInitPeripheral .text.pdInitPeripheralEx))
        . = 0x1bf5e0;  KEEP(*/pdconvert.c.obj(.text.pdResetPeripheral))
        KEEP(*/peripheral.c.obj(.text.pdReadPort))
        KEEP(*/pdserver.c.obj(.text.pdSwapButtons))
        KEEP(*/peripheral.c.obj(.text.pdReadController))
        KEEP(*/peripheral.c.obj(.text.pdGetResponseError))
        KEEP(*/peripheral.c.obj(.text.pdExecPeripheralServer))
        KEEP(*/pdserver.c.obj(.text.pdExecPeripheralServerUser))
        . = 0x1bfb40;  KEEP(*/pdmain.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/peripheral.c.obj(.text.*))
        KEEP(*/pdtmr.c.obj(.text))
        FILL(0);
        . = 0x1c0280;
        KEEP(*/sybrd.c.obj(.text))
        . = 0x1c0380;  KEEP(*/sycbl.c.obj(.text))
        . = 0x1c03c0;  KEEP(*/syrtc.c.obj(.text))
        KEEP(*/syrtc_clock.c.obj(.text))
        . = 0x1c0d40;  KEEP(*/syb2.c.obj(.text))
        . = 0x1c0f20;  KEEP(*/sybt.c.obj(.text))
        . = 0x1c1000;  KEEP(*/sycfg.c.obj(.text))
        . = 0x1c13a0;  KEEP(*/sh4tmr.c.obj(.text))
        . = ALIGN(32);
        KEEP(*/sycache.c.obj(.text))
        . = 0x1c2210;  KEEP(*/sycache_s.S.obj(.text.*))
        . = 0x1c2660;  KEEP(*/sychain.c.obj(.text))
        KEEP(*/syIntChkIsr_.obj.elf(PSG))
        KEEP(*/platform/dc/generated/shared/sdk_unassigned.S.obj(.text.FUN_8c1fac20))
        KEEP(*/syg2.c.obj(.text.syG2DmaClose))
        . = 0x1c3260;  KEEP(*/syg2.c.obj(.text.syG2DmaEndIntrruptHandler))
        . = 0x1c3300;  KEEP(*/syg2.c.obj(.text.syG2DmaIsBusy))
        . = 0x1c3360;  KEEP(*/syg2.c.obj(.text.syG2DmaOpen .text.syG2DmaSetPrm))
        . = 0x1c3500;  KEEP(*/syg2.c.obj(.text.syG2DmaStop .text.syG2DmaTrigger))
        . = 0x1c3660;  KEEP(*/syg2.c.obj(.text.syG2Read))
        . = 0x1c38c0;  KEEP(*/syg2.c.obj(.text.syG2Write))
        KEEP(*/sybtcfg.c.obj(.text))
        . = 0x1c3ca0;  KEEP(*/syhw.c.obj(.text))
        . = 0x1c3ee0;  KEEP(*/vmsapi.c.obj(.text))
        . = 0x1c5620;  KEEP(*/vmscmd.c.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/vmsfib.c.obj(.text.vmsfb_init)) . = ALIGN(32);
        KEEP(*/vmsfib.c.obj(.text.vmsfb_create)) . = ALIGN(32);
        KEEP(*/vmsfib.c.obj(.text.vmsfb_exec)) . = ALIGN(32);
        KEEP(*/vmsfib.c.obj(.text.vmsfb_exit)) . = ALIGN(32);
        KEEP(*/vmsrequest.c.obj(.text.vmsfb_sleep))
        KEEP(*/vmsfib.c.obj(.text.vmsfb_end))
        FILL(0); . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_dpf .text.vmsfs_setdevicetype .text.vmsfs_init .text.vmsfs_init_work_new
            .text.vmsfs_init_work_normal .text.vmsfs_resetwork .text.vmsfs_setwork))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_exit))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_isready))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_ismount))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_mount .text.vmsfs_connect .text.vmsfs_mount2))
        . = 0x1c6d00;  KEEP(*/vmsphys.c.obj(.text.vmsfs_unmount .text.vmsfs_fgetinfo))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_format))
        . = 0x1c7360;  KEEP(*/vmsphys.c.obj(.text.vmsfs_find_directory_block))
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_find_block_down .text.vmsfs_find_block_up .text.vmsfs_getinfo .text.vmsfs_diskfree
            .text.vmsfs_sysdiskfree .text.vmsfs_fopen .text.vmsfs_xcreate .text.vmsfs_fcreate))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_fsetparam))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_fclose .text.vmsfs_fwrite .text.vmsfs_fwrite1 .text.vmsfs_xwrite1))
        . = 0x1c8400;  KEEP(*/vmsphys.c.obj(
            .text.vmsfs_fread .text.vmsfs_read_block .text.vmsfs_fisexist .text.vmsfs_findfirst .text.vmsfs_findnext
            .text.vmsfs_findfirst_ex .text.vmsfs_findnext_ex .text.vmsfs_delete_entry))
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_fdelete .text.vmsfs_fdelete_ex .text.vmsfs_frename .text.vmsfs_fsettime .text.vmsfs_fgettime
            .text.vmsfs_fsetattr))
        . = 0x1c9560;  KEEP(*/vmsphys.c.obj(.text.vmsfs_fgetsize .text.vmsfs_xfind))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_isformat))
        KEEP(*/vmsfile.c.obj(.text.vmsfs_getvolume .text.vmsfs_setvolume))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_stat))
        . = 0x1c99c0;  KEEP(*/vmsphys.c.obj(
            .text.vmsfs_find_unused_block .text.vmsfs_find_used_block .text.vmsfs_find_entry_by_block
            .text.vmsfs_check_fat))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_xdefrag))
        . = 0x1c9e40;  KEEP(*/vmsphys.c.obj(.text.vmsfs_read_directory))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_write_directory_entry .text.vmsfs_write_directory))
        . = 0x1ca220;  KEEP(*/vmsphys.c.obj(.text.vmsfs_name_length))
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_name_equal .text.vmsfs_unpack_entry .text.vmsfs_find_entry .text.vmsfs_find_executable
            .text.vmsfs_find_free_entry .text.vmsfs_read_root))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_write_root))
        . = 0x1ca560;  KEEP(*/vmsphys.c.obj(.text.vmsfs_read_fat))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_write_fat))
        . = 0x1ca6c0;  KEEP(*/vmsphys.c.obj(.text.vmsfs_find_fat_area))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_flush_fat))
        . = 0x1ca880;  KEEP(*/vmsphys.c.obj(
            .text.vmsfs_find_block .text.vmsfs_allocate_block .text.vmsfs_check_unowned .text.vmsfs_set_chain
            .text.vmsfs_next_block))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_mount_filesystem))
        . = 0x1cabc0;  KEEP(*/vmsphys.c.obj(.text.vmsfs_directory_entry .text.vmsfs_mark_directory .text.vmsfs_open_handle))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_close_handle))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_validate_name .text.vmsfs_check_chain .text.vmsfs_to_bcd))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_from_bcd))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_pack_time .text.vmsfs_unpack_time .text.vmsfs_check_media .text.vmsfs_read_disk_image))
        KEEP(*/vmsfile.c.obj(.text.vmsfs_write_disk_image .text.vmsfs_load_file))
        KEEP(*/vmsfile.c.obj(.text.vmsfs_save_file .text.vmsfs_save_file_verify .text.vmsfs_save_exec_file .text.vmsfs_save_exec_file_verify))
        . = 0x1cb8e0;  KEEP(*/vmsphys.c.obj(.text.vmsfs_fseek))
        KEEP(*/vmsfile.c.obj(.text.vmsfs_load_file_ex))
        KEEP(*/vmsfile.c.obj(.text.vmsfs_scanfile .text.vmsfs_rewrite_exec_file .text.vmsfs_rewrite_block .text.vmsfs_rewrite_file))
        . = 0x1cbec0;  KEEP(*/vmsmedia.c.obj(.text))
        FILL(0);
        . = 0x1cc080;
        KEEP(*/backup.c.obj(.text))
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/fm.c.obj(.text.fmCompare .text.fmCopyWords .text.fmCopy))
        KEEP(*/fm.c.obj(.text.fmClear))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_isformat .text.vmsfs_stat .text.vmsfs_name_length .text.vmsfs_close_handle .text.vmsfs_from_bcd))
        KEEP(*/fm.c.obj(.text.fmCompare .text.fmCopyWords .text.fmCopy .text.fmCountUsed .text.fmMakeBitmap))
        KEEP(*/fm.c.obj(.text.fmDiscardEmptyBlock .text.fmScan .text.fmRebuild .text.fmAppendBlock .text.fmReadBlock .text.fmWriteBlock))
        . = 0x1ccc20;   KEEP(*/flash.c.obj(.text))
        FILL(0);
        . = 0x1cd0c0;
        KEEP(*/fmcrc.c.obj(.text.fmCalcCRC))
        . = ALIGN(32);
        KEEP(*/kcfg.S.obj(.text.*))
        KEEP(*/lcdasm_.obj.elf(PSG))
        KEEP(*/mpasm_.obj.elf(PSG))
        . = 0x1cd200;
        FILL(0x09000900);
        KEEP(*/rfiber.c.obj(.text.rfInit))
        KEEP(*/rfserver.c.obj(.text.rfCreateServer .text.rfCreateFiber))
        KEEP(*/rfserver.c.obj(.text.rfEndFiber))
        KEEP(*/rfserver.c.obj(.text.rfExit))
        KEEP(*/rfserver.c.obj(.text.rfEndServer))
        KEEP(*/rfserver.c.obj(.text.rfExitFiber))
        KEEP(*/rfserver.c.obj(.text.rfKillFiber .text.rfKillLevel .text.rfWakeup))
        KEEP(*/rfserver.c.obj(.text.rfSleep))
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_dpf .text.vmsfs_setdevicetype .text.vmsfs_init .text.vmsfs_init_work_new
            .text.vmsfs_init_work_normal .text.vmsfs_resetwork .text.vmsfs_setwork .text.vmsfs_exit
            .text.vmsfs_ismount .text.vmsfs_unmount .text.vmsfs_fgetinfo))
        KEEP(*/vmsphys.c.obj(.text.vmsfs_find_directory_block))
        KEEP(*/vmsphys.c.obj(
            .text.vmsfs_find_block_down .text.vmsfs_find_block_up .text.vmsfs_getinfo .text.vmsfs_diskfree
            .text.vmsfs_sysdiskfree .text.vmsfs_fopen .text.vmsfs_xcreate .text.vmsfs_fcreate .text.vmsfs_fsetparam
            .text.vmsfs_fread .text.vmsfs_read_block .text.vmsfs_fisexist .text.vmsfs_findfirst .text.vmsfs_findnext
            .text.vmsfs_findfirst_ex .text.vmsfs_findnext_ex .text.vmsfs_delete_entry))
        KEEP(*/rfiber.c.obj(.text.rfSleepOnce))
        KEEP(*/platform/dc/generated/eu/syintctrl.S.obj(.text.FUN_8c205540))
        KEEP(*/syextchk.c.obj(.text))
        FILL(0);
        . = 0x1cdda0;
        KEEP(*/syintdump.c.obj(.text))
        . = ALIGN(32);  KEEP(*/syintscif.c.obj(.text))
        . = ALIGN(32);
        KEEP(*/syint.c.obj(.text))
        . = 0x1ce5a0;  KEEP(*/sysq.c.obj(.text))
        . = 0x1ce780;  KEEP(*/syg2.c.obj(.text.syG2AicaFifoWaitEmpty))
        . = 0x1ce7e0;  KEEP(*/syg2.c.obj(.text.syG2DmaResumeAll))
        . = 0x1ce840;  KEEP(*/syg2.c.obj(.text.syG2DmaSuspendAll))
        . = 0x1ce8a0;  KEEP(*/syg2.c.obj(.text.syG2FifoWaitEmpty))
        . = 0x1ce900;  KEEP(*/syg2.c.obj(.text.syG2SysInit))
        KEEP(*/sybtfl.S.obj(.text.*))
        . = 0x1ceb00;
        FILL(0x09000900);
        KEEP(*/vmsread.c.obj(.text.vmsfs_setretry)) KEEP(*/vms_rw.c.obj(.text.vmsfs_mediainfo_retry)) . = ALIGN(32);
        . = 0x1cec20;  KEEP(*/vmsread.c.obj(.text.vmsfs_read_retry))
        KEEP(*/vms_rw.c.obj(.text.vmsfs_write_retry)) . = ALIGN(32);
        . = 0x1cee60;  KEEP(*/vms_rw.c.obj(.text.vmsfs_set_media)) . = ALIGN(32);
        KEEP(*/vms_rw.c.obj(.text.vmsfs_restore)) . = ALIGN(32);
        KEEP(*/vms_rw.c.obj(.text.vmsfs_preserve))
        KEEP(*/vmsasm_.obj.elf(PSG))
        FILL(0);
        . = 0x1cf100;
        FILL(0x09000900);
        KEEP(*/vmsread.c.obj(.text.vmsio_init .text.vmsio_exit)) KEEP(*/vmsdev.c.obj(.text.vmsio_get_media_info)) . = ALIGN(32);
        . = 0x1cf3a0;  KEEP(*/vmsread.c.obj(.text.vmsio_block_read)) KEEP(*/vmsdev.c.obj(.text.vmsio_block_write)) . = ALIGN(32);
        KEEP(*/vmsread.c.obj(.text.vmsfs_compare_block))
        KEEP(*/vmsread.c.obj(.text.vmsio_isready))
        KEEP(*/vmsport.c.obj(.text.vmsio_ismount))
        KEEP(*/vmsdev.c.obj(.text.vmsio_bank_request)) . = ALIGN(32);
        KEEP(*/vmsdev.c.obj(.text.vmsio_set_media)) . = ALIGN(32);
        KEEP(*/vmsdev.c.obj(.text.vmsio_restore)) . = ALIGN(32); KEEP(*/vmsdev.c.obj(.text.vmsio_preserve))
        FILL(0); . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/kdvendor.c.obj(.text.kdSetGetConditionData))
        KEEP(*/vmsphys.S.obj(.text.FUN_8c207e00))
        KEEP(*/kdvendor.c.obj(.text.kdSetFT11Control))
        KEEP(*/vmsphys.S.obj(.text.FUN_8c207f00))
        KEEP(*/kdvendor.c.obj(.text.kdSetFunctionCommand))
        KEEP(*/vmsphys.S.obj(.text.FUN_8c208020))
        KEEP(*/kdvendor.c.obj(.text.kdSetVendorCommand))
        KEEP(*/vmsphys.S.obj(.text.FUN_8c208140 .text.FUN_8c208200))
        KEEP(*/vmsport.c.obj(.text.mpdrv_get_condition))
        KEEP(*/platform/dc/generated/eu/pd_vms_gap.S.obj(.text.FUN_8c2094c0))
        KEEP(*/vmsport.c.obj(.text.mpdrv_control_camera))
        KEEP(*/vmsphys.S.obj(.text.FUN_8c208380))
        KEEP(*/vmsport.c.obj(.text.mpdrv_set_function_command_ns))
        KEEP(*/platform/dc/generated/eu/kmsurfac.S.obj(.text.FUN_8c208440))
        KEEP(*/vmsio.c.obj(.text.vmsio_request))
        FILL(0);
        . = ALIGN(32);
        KEEP(*/symmu.c.obj(.text))
        . = 0x1d08c0;  KEEP(*/syg2.c.obj(.text.syG2AicaFifoIsEmpty))
        . = 0x1d08e0;  KEEP(*/syg2.c.obj(.text.syG2DmaReset .text.syG2DmaResume))
        . = 0x1d0a00;  KEEP(*/syg2.c.obj(.text.syG2DmaSetProtect))
        . = 0x1d0a60;  KEEP(*/syg2.c.obj(.text.syG2DmaSuspend))
        . = 0x1d0ac0;  KEEP(*/syg2.c.obj(.text.*))
        . = 0x1d0b00;
        FILL(0x09000900);
        KEEP(*/kmsurfac.c.obj(.text.kmiSetOpaqueDummy))
        . = 0x1d0ba0;
        KEEP(*/kmsurfac.c.obj(.text.kmActivateFrameBuffer .text.kmiReqRestOfDMA))
        . = 0x1d0e20;  KEEP(*/kmsurfac.c.obj(.text.kmFlipFrameBuffer))
        . = 0x1d1100;  KEEP(*/kmsurfac.c.obj(.text.kmiFlipBufferIndex .text.kmiStartRenderTextureEntry .text.kmiSetTextureRenderFormat))
        KEEP(*/kmstub.c.obj(.text.kmiInitRenderer))
        . = 0x1d13a0;  KEEP(*/kmsurfac.c.obj(.text.kmRender))
        . = 0x1d1940;
        KEEP(*/kmsurfac.c.obj(.text.kmRenderDirect))
        . = 0x1d1980;  KEEP(*/kmsurfac.c.obj(.text.kmRenderTexture))
        . = 0x1d1fc0;
        KEEP(*/kmsurfac.c.obj(.text.kmRenderTextureDirect .text.kmSetFramebufferTexture))
        . = 0x1d22e0;  KEEP(*/kmsurfac_reset.c.obj(.text))
        FILL(0);
        . = 0x1d23e0;
        KEEP(*/kmframe.c.obj(.text))
        . = 0x1d26a0;  KEEP(*/kmvertex.c.obj(.text))
        . = 0x1d3c00;  KEEP(*/kmvtxlst.c.obj(.text))
        . = 0x1d3ee0;  KEEP(*/kmvtxbuf.c.obj(.text))
        KEEP(*/peripheral.c.obj(.text.kdSetHandler))
        . = 0x1d5840;  KEEP(*/kmcalbac.c.obj(.text))
        . = 0x1d6160;  KEEP(*/kmdevice.c.obj(.text))
        . = 0x1d6960;  KEEP(*/kmglobal.c.obj(.text))
        . = 0x1d7180;
        FILL(0x09000900);
        KEEP(*/kmtex.c.obj(.text.kmSetStrideWidth .text.kmCreateTextureSurface))
        . = 0x1d7280;  KEEP(*/kmtex.c.obj(.text.kmCreateCombinedTextureSurface .text.kmCreateContiguousTextureSurface))
        . = 0x1d7500;  KEEP(*/kmtex.c.obj(.text.kmLoadTexture .text.kmLoadTextureBlock .text.kmLoadTexturePart))
        . = 0x1d7660;  KEEP(*/kmtex.c.obj(.text.kmLoadRectangleTexturePart .text.kmLoadYUVTexture .text.kmLoadVQCodebook))
        . = 0x1d7960;  KEEP(*/kmtex.c.obj(.text.kmFreeTexture .text.kmGetFreeTextureMem))
        . = 0x1d7a00;  KEEP(*/kmtex.c.obj(.text.kmReLoadMipmap .text.kmGetTexture .text.kmGarbageCollectTexture))
        . = 0x1d7ba0;  KEEP(*/kmtexture.c.obj(.text.kmiSetTextureSurface))
        KEEP(*/kmtexture.c.obj(
            .text.kmiGetTextureSizeIndex .text.kmiCalcTextureSize .text.kmiCalcTwiddledTextureSize
            .text.kmiCalcVQTextureSize .text.kmiCalcPaletteTextureSize))
        KEEP(*/kmtexture.c.obj(
            .text.kmiCalcSmallVQTextureSize .text.kmiLoadMipmapTexture .text.kmiReadMipmapTexture
            .text.kmiLoadVQTexture .text.kmiReadVQTexture))
        . = 0x1d8620;  KEEP(*/kmtexture.c.obj(.text.kmiLoadSmallVQTexture))
        KEEP(*/kmtex_mipmap.c.obj(
            .text.kmiGetVQTexture .text.kmiGetVQTextureStub0 .text.kmiGetVQTextureStub1 .text.kmiReLoadMipmap4BPP .text.kmiReLoadMipmap8BPP
            .text.kmiReLoadMipmap16BPP .text.kmiReLoadMipmapVQ))
        KEEP(*/kmutil.c.obj(.text))
        FILL(0);
        . = ALIGN(0x20);
        . = 0x1d92c0;  KEEP(*/vmsphys.c.obj(
            .text.vmsfs_fgetsize .text.vmsfs_xfind .text.vmsfs_find_unused_block .text.vmsfs_find_used_block
            .text.vmsfs_find_entry_by_block .text.vmsfs_check_fat .text.vmsfs_read_directory .text.vmsfs_name_equal
            .text.vmsfs_unpack_entry .text.vmsfs_find_entry .text.vmsfs_find_executable .text.vmsfs_find_free_entry
            .text.vmsfs_read_root .text.vmsfs_read_fat .text.vmsfs_find_fat_area .text.vmsfs_find_block
            .text.vmsfs_allocate_block .text.vmsfs_check_unowned .text.vmsfs_set_chain .text.vmsfs_next_block
            .text.vmsfs_directory_entry .text.vmsfs_mark_directory .text.vmsfs_open_handle .text.vmsfs_validate_name
            .text.vmsfs_check_chain .text.vmsfs_to_bcd .text.vmsfs_pack_time .text.vmsfs_unpack_time
            .text.vmsfs_check_media .text.vmsfs_read_disk_image .text.vmsfs_fseek))
        KEEP(*/fm.c.obj(.text.fmClear))
        KEEP(*/fm.c.obj(
            .text.fmDiscardEmptyBlock .text.fmScan .text.fmRebuild .text.fmAppendBlock .text.fmReadBlock
            .text.fmWriteBlock))
        KEEP(*/fmcrc.c.obj(.text.fmCalcCRC))
        KEEP(*/rfiber.c.obj(.text.rfInit))
        FILL(0x09000900);
        KEEP(*/kminitstate.c.obj(.text.kmiInitState))
        . = 0x1d92e0;  KEEP(*/internal_driver.c.obj(.text.kmiInitializeDriver .text.kmiReleaseHardware .text.kmiInitializeHardware))
        . = 0x1d9680;  KEEP(*/internal.c.obj(.text))
        FILL(0);
        . = ALIGN(0x20);
        FILL(0x09000900);
        KEEP(*/fballoc.c.obj(.text.kmiFBreset))
        . = 0x1d97e0;  KEEP(*/fballoc_init.c.obj(.text.kmiFBinit))
        . = 0x1d99e0;  KEEP(*/fballoc.c.obj(
            .text.kmiFBalloc .text.kmiFBallocEx .text.kmiTAallocEx .text.kmiTXalloc .text.kmiCBalloc .text.kmiABSalloc .text.kmiMIPalloc
            .text.kmiVQalloc .text.kmiFBfree .text.kmiFBfreeEx .text.kmiVQFBfree .text.kmiFBgetfreemem .text.kmiFBgetfreememEx
            .text.kmiFBSortQueue))
        KEEP(*/fballoc_init.c.obj(.text.kmiFBGarbageCollect))
        KEEP(*/fballoc.c.obj(
            .text.kmiFBGetBoundaryAddress .text.kmiFBFindPairAddress .text.kmiFBCheckFreeRange .text.kmiFBAllocAddress
            .text.kmiFBAllocFirstFit .text.kmiFBAllocBestFit .text.kmiFBAllocBoundary .text.kmiVQAllocBoundary .text.kmiFBFindHalf
            .text.kmiFBFindUsed .text.kmiFBReleaseUsed .text.kmiFBGetBlock .text.kmiFBPutBlock .text.kmiFBLinkHead .text.kmiFBLinkAfter
            .text.kmiFBUnlink .text.kmiFBMoveMemory .text.kmiFBSortList .text.kmiFBCompact .text.kmiVQAllocAddress .text.kmiVQAllocHalf
            .text.kmiVQGetInfo .text.kmiVQGetBlock .text.kmiVQPutBlock .text.kmiVQLinkHead .text.kmiVQUnlink .text.kmiVQFindHalf))
        KEEP(*/platform/dc/fballoc_address.c.obj(.text))
        FILL(0);
        . = 0x1dc700;
        KEEP(*/kmsrvice.c.obj(.text))
        . = 0x1dcc40;
        FILL(0x09000900);
        KEEP(*/platform/dc/dma.c.obj(
            .text.kmiInitializeDMA .text.kmiDMAHazardReset .text.kmiDMAtoTARequest .text.kmiExecuteDMAChain
            .text.kmiQueryFinishDMA))
        KEEP(*/platform/dc/dma.c.obj(.text.kmiWaitForFinishDMA .text.kmiCh2DMAtoTA))
        . = 0x1dd2c0;  KEEP(*/inifile.c.obj(.text))
        FILL(0);
        . = 0x1dd340;
        FILL(0x09000900);
        KEEP(*/platform/dc/hwinit_reset.c.obj(.text.kmiResetBoard))
        KEEP(*/kmstub.c.obj(.text.kmiCheckRenderer))
        KEEP(*/platform/dc/hwinit.c.obj(.text))
        FILL(0);
        . = 0x1dd800;
        FILL(0x09000900);
        KEEP(*/platform/dc/video_framebuffer.c.obj(.text.kmiSetVideoConfig .text.kmiFBControl))
        KEEP(*/kmstub.c.obj(.text.kmiDACControlEmpty))
        KEEP(*/platform/dc/video.c.obj(.text))
        FILL(0);
        . = 0x1de7e0;
        FILL(0x09000900);
        KEEP(*/interupt_vblank.c.obj(.text.kmiInitInterrupt))
        KEEP(*/platform/dc/interupt.c.obj(
            .text.kmiHandlerDMA .text.kmiHandlerRender .text.kmiHandlerHBlank .text.kmiHandlerOpaque
            .text.kmiHandlerOpaqueModifier .text.kmiHandlerTranslucent .text.kmiHandlerTranslucentModifier
            .text.kmiHandlerPunchThrough .text.kmiHandlerYUV .text.kmiIsWaitingVSync))
        KEEP(*/interupt_vblank.c.obj(.text.kmiCheckRenderBusy))
        KEEP(*/platform/dc/interupt.c.obj(.text.kmiFlipFrameBuffer .text.kmiStartVertexDMA))
        KEEP(*/interupt_vblank.c.obj(.text.kmiStartRender .text.kmiHandlerVBlank))
        KEEP(*/platform/dc/interupt.c.obj(
            .text.kmiFinishVertexTransfer .text.kmiAdjustParameterBuffer .text.kmiHandlerParameterOverflow
            .text.kmiHandlerObjectOverflow))
        KEEP(*/interupt_vblank.c.obj(.text.kmiHandlerStripOverrun .text.kmiPVRInterrupt))
        KEEP(*/platform/dc/interupt_callback.c.obj(.text))
        FILL(0);
        . = 0x1dfa80;
        FILL(0x09000900);
        KEEP(*/kmstub.c.obj(.text.kmiModuleInitialize))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiWriteRegister))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiPurgeMemory .text.kmiReadRegister .text.kmiCopyToPVRMemory))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiCopyFromPVRMemory))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiCopyToFrameBuffer))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiCopyFromFrameBuffer))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiWriteRegisters))
        KEEP(*/platform/dc/kmimem.c.obj(.text.kmiCopyTextureToTexture))
        KEEP(*/platform/dc/generated/shared/kmrest.S.obj(.text.FUN_8c217b80))
        KEEP(*/platform/dc/bgplane.c.obj(.text.kmiSetParameterControlWord))
        KEEP(*/platform/dc/bgplane.c.obj(.text.kmiGetVertexTextureSize))
        KEEP(*/platform/dc/bgplane.c.obj(.text.kmiPutBaseColor .text.kmiPutTextureCoordinate .text.kmiPutTextureCoordinatePair))
        KEEP(*/bgplane_init.c.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/platform/dc/tactrl.c.obj(.text.kmiGetRegionObjectSize .text.kmiSetTARegisters))
        KEEP(*/platform/dc/tactrl.c.obj(.text.kmiCreateDummyTranslucentObject .text.kmiCreateDummyRegionforAvoidCacheBug))
        KEEP(*/tactrl_region.c.obj(.text.kmiCreateRegionArray))
        KEEP(*/platform/dc/tactrl.c.obj(.text.kmiInitializeTA))
        KEEP(*/tactrl_region.c.obj(.text.kmiSetTAEnvironment))
        KEEP(*/platform/dc/tactrl.c.obj(.text.kmiResetTA))
        KEEP(*/kmstub.c.obj(.text.kmiFastTA .text.kmiFastTADirect))
        KEEP(*/platform/dc/tactrl_direct.c.obj(.text))
        FILL(0);
        . = 0x1e2480;
        KEEP(*/kmybase.S.obj(.text.*))
        . = 0x1e2520;
        FILL(0x09000900);
        KEEP(*/screen.cpp.obj(
            .text.ResetScreenTextureState__* .text.SetScreenTextureTransformEnabled__*
            .text.LoadScreenTextureReference__* .text.ReleaseScreenTextureReference__*))
        . = 0x1e26c0;  KEEP(*/polygon_dc.cpp.obj(.text))
        FILL(0);
        . = ALIGN(32);
        FILL(0x09000900);
        KEEP(*/face_eyelids_dc.cpp.obj(.text.SnapshotFacialEyelidTarget__* .text.SnapshotFacialTarget__*))
        KEEP(*/face_data_dc.cpp.obj(.text))
        KEEP(*/face_morph_dc.cpp.obj(.text.AdvanceFacialModel__*))
        KEEP(*/face_morph_dc.cpp.obj(
            .text.InterpolateFacialGroup__Q27shenmue2s2PQ37shenmue2s217FacialMorphVertexlf
            .text.InterpolateFacialGroup__Q27shenmue2s2PQ37shenmue2s217FacialMorphVertexlll
            .text.FinishFacialGroup__* .text.InterpolateUpperFace__* .text.InterpolateLowerFace__*))
        KEEP(*/face_morph_dc.cpp.obj(
            .text.FinishUpperFace__* .text.FinishLowerFace__* .text.InterpolateEyelids__*
            .text.InterpolateClosingEyelids__* .text.InterpolateOpeningEyelids__* .text.FinishEyelids__*
            .text.InterpolateMouth__* .text.FinishMouth__*))
        KEEP(*/face_mouth_shapes_dc.cpp.obj(.text))
        KEEP(*/face_mouth_dc.cpp.obj(.text.PrepareUpperFace__* .text.PrepareLowerFace__*))
        KEEP(*/character_dc.cpp.obj(.text.PrepareFacialExpression__*))
        KEEP(*/face_mouth_dc.cpp.obj(
            .text.BeginNeutralFacialGroup__* .text.PrepareBrowTilt__* .text.PrepareCurvedBrows__*
            .text.PrepareBrowElevation__* .text.PrepareInvertedBrowTilt__*
            .text.PrepareSuppressedBrowTilt__* .text.PrepareAsymmetricBrowTilt__*
            .text.ResetUpperFacialEyelids__*))
        KEEP(*/face_eyelids_dc.cpp.obj(.text.*))
        KEEP(*/face_mouth_dc.cpp.obj(
            .text.SetOuterFacialEyelidWeights__* .text.SetInnerFacialEyelidWeights__*
            .text.SetOuterEyelidWeights__* .text.SetFacialEyelidPitch__* .text.SetInnerEyelidWeights__*
            .text.StartFacialEyelidTransition__*))
        KEEP(*/face_morph_dc.cpp.obj(.text.*))
        KEEP(*/face_mouth_dc.cpp.obj(
            .text.PrepareOneSidedBrow__* .text.PrepareNegativeCheek__* .text.PreparePositiveCheek__*
            .text.PrepareCheekSmile__*))
        KEEP(*/face_mouth_dc.cpp.obj(.text.PrepareFacialMouth__* .text.TryPrepareFacialMouth__*))
        KEEP(*/face_mouth_dc.cpp.obj(.text.*))
        KEEP(*/osage.cpp.obj(.text.GetFacialOsageDisplacement__*))
        FILL(0);
        . = 0x1e7e80;
        KEEP(*/atoi.c.obj(.text))
        KEEP(*/memcmp.c.obj(.text))
        . = 0x1e7f0c;  KEEP(*/memcpy.S.obj(.text))
        . = 0x1e7fc0;  KEEP(*/memmove.c.obj(.text))
        . = ALIGN(4);
        KEEP(*/libc_memset.S.obj(.text))
        KEEP(*/longjmp.obj.elf(.text))
        KEEP(*/setjmp.obj.elf(.text))
        . = 0x1e81a0;  KEEP(*/sprintf.c.obj(.text))
        . = 0x1e8220;  KEEP(*/strcat.c.obj(.text))
        . = 0x1e82a0;  KEEP(*/strchr.c.obj(.text))
        KEEP(*/strcmp.S.obj(.text))
        KEEP(*/strcpy.S.obj(.text))
        . = 0x1e83c0;  KEEP(*/strlen.c.obj(.text))
        . = 0x1e8420;  KEEP(*/strncat.c.obj(.text))
        . = 0x1e84c0;  KEEP(*/strncmp.c.obj(.text))
        KEEP(*/strncpy.c.obj(.text))
        . = 0x1e8600;  KEEP(*/strrchr.c.obj(.text))
        KEEP(*/strstr.c.obj(.text))
        . = 0x1e86c0;  KEEP(*/strtok.c.obj(.text))
        KEEP(*/strtok_r.c.obj(.text))
        . = 0x1e8780;
        FILL(0x09000900);
        KEEP(*/strtol.c.obj(.text))
        . = 0x1e88e0;  KEEP(*/vsprintf.c.obj(.text.modf))
        . = 0x1e8940;  KEEP(*/vsprintf.c.obj(.text.cvt))
        . = 0x1e8f20;  KEEP(*/vsprintf.c.obj(.text.round))
        . = 0x1e9020;  KEEP(*/vsprintf.c.obj(.text.exponent))
        . = 0x1e90e0;  KEEP(*/vsprintf.c.obj(.text.vsnprintf))
        FILL(0);
        . = 0x1e9ce0;
        KEEP(*/vsprintf_190.c.obj(.text))
        . = 0x1e9d20;  KEEP(*/ctype.c.obj(.text))
        . = 0x1e9fc0;  KEEP(*/memchr.c.obj(.text))
        . = 0x1ea080;  KEEP(*/wf_fmod.c.obj(.text))
        . = 0x1ea1a0;  KEEP(*/sf_cos.c.obj(.text))
        . = 0x1ea300;  KEEP(*/sf_frexp.c.obj(.text))
        . = 0x1ea3a0;  KEEP(*/sf_isnan.c.obj(.text))
        . = 0x1ea400;  KEEP(*/s_matherr.c.obj(.text))
        . = 0x1ea420;  KEEP(*/kf_cos.c.obj(.text))
        . = 0x1ea500;  KEEP(*/kf_sin.c.obj(.text))
        . = 0x1ea5a0;  KEEP(*/ef_fmod.c.obj(.text))
        . = 0x1ea740;  KEEP(*/ef_rem_pio2.c.obj(.text))
        . = 0x1eaa00;  KEEP(*/kf_rem_pio2.c.obj(.text))
        . = ALIGN(32); KEEP(*/sf_floor.c.obj(.text))
        . = ALIGN(32);
        KEEP(*/sf_scalbn.c.obj(.text))
        . = 0x1eb2e0;  KEEP(*/sf_copysign.c.obj(.text))
        KEEP(*/__divls.obj.elf(.text))
        KEEP(*/__divlu.obj.elf(.text))
        KEEP(*/__modls.obj.elf(.text))
        KEEP(*/__modlu.obj.elf(.text))
        KEEP(*/__q_fmvn.obj.elf(.text))
        . = 0x1eb6c0;  KEEP(*/_fixunssfsi.c.obj(.text))
        . = 0x1eb700;  KEEP(*/_movstr_i4.S.obj(.text))
        KEEP(*/_sdivsi3_i4.S.obj(.text))
        KEEP(*/_udivsi3_i4.S.obj(.text))
    }

    .rodata 0x8c2247c0 : { }
    .data 0x8c2247c0 : SUBALIGN(1)
    {
        KEEP(*/hand_skin_dc.S.obj(.rodata))
        . = 0x34;      KEEP(*/advice.cpp.obj(.rodata.*.adviceButton*))
        KEEP(*/advice.cpp.obj(.data.*.adviceRowOffsets))
        KEEP(*/advice.cpp.obj(.rodata))
        . = 0xec;      KEEP(*/air_state_dc.cpp.obj(.data.*.airTextureChunkNames .rodata.*.airTextureGbixTag))
        KEEP(*/air_state_dc.cpp.obj(.rodata.*.airTexturePvrtTag))
        KEEP(*/air_state_dc.cpp.obj(.rodata))
        . = 0x160;     KEEP(*/area_table_dc.cpp.obj(.rodata))
        KEEP(*/blur_figure_pose.cpp.obj(.rodata.blurPackageDirectory))
        . = 0x18c;     KEEP(*/blur_figure_pose.cpp.obj(.rodata.blurSceneDirectory))
        KEEP(*/save.cpp.obj(
            .rodata.saveVmuShortDescription .rodata.saveVmuLongDescription .rodata.saveVmuApplicationId))
        KEEP(*/backup_metadata_dc.cpp.obj(.rodata.*.kSystemSaveFilename))
        . = 0x1f0;     KEEP(*/backup_metadata_dc.cpp.obj(.rodata.*.kGameSaveFilename3))
        . = 0x200;     KEEP(*/backup_metadata_dc.cpp.obj(.rodata.*.kGameSaveFilename2))
        . = 0x210;     KEEP(*/backup_metadata_dc.cpp.obj(.rodata.*.kGameSaveFilename1))
        . = 0x220;     KEEP(*/backup_metadata_dc.cpp.obj(.rodata.*.kImportedSaveFilename))
        . = 0x230;     KEEP(*/save.cpp.obj(.rodata.*.saveVmuPalettes .rodata.*.saveVmuIconSets))
        . = 0x20d0;    KEEP(*/system_modules_dc.cpp.obj(.rodata.afterBurnerFiles))
        . = 0x2100;    KEEP(*/movie_dc.cpp.obj(.rodata))
        KEEP(*/camera_conversation_dc.cpp.obj(.rodata))
        KEEP(*/camera_sequence_dc.cpp.obj(.rodata))
        . = 0x2144;    KEEP(*/character_dc.cpp.obj(.rodata.*))
        . = 0x214c;    KEEP(*/date_time.cpp.obj(.rodata))
        . = 0x216e;    KEEP(*/date_time.cpp.obj(.rodata.*.TIME_HUD_PERIOD_ICONS))
        . = 0x2174;    KEEP(*/date_time.cpp.obj(.rodata.*.timeWatchAlignments))
        . = 0x2178;    KEEP(*/date_time.cpp.obj(.rodata.*.timeWatchDimensions))
        . = 0x2180;    KEEP(*/date_time.cpp.obj(
            .rodata.*.timeWatchScaleX .rodata.*.timeWatchScaleY .rodata.*.timeWatchDepths))
        KEEP(*/character_control_update_dc.cpp.obj(.rodata))
        . = 0x21ac;    KEEP(*/character_control_tokens_dc.c.obj(.rodata))
        . = 0x21d4;    KEEP(*/character_control.cpp.obj(.rodata))
        . = 0x21f8;    KEEP(*/character_control.cpp.obj(.rodata.*.retainedCharacterControlCount))
        . = 0x21fc;    KEEP(*/navigation_map.cpp.obj(.rodata))
        KEEP(*/system_modules_dc.cpp.obj(.rodata.discChangeFiles))
        KEEP(*/legacy_hud_text.cpp.obj(.rodata))
        . = 0x2250;    KEEP(*/door_control_dc.cpp.obj(.rodata .rodata.doorNumberFile))
        . = 0x22c8;    KEEP(*/s2/particle_effects.cpp.obj(.rodata.dropDirectory))
        . = 0x22d0;    KEEP(*/s2/particle_effects.cpp.obj(.rodata.*))
        . = 0x22dc;    KEEP(*/s2/particle_effects.cpp.obj(.rodata))
        . = 0x23b8;    KEEP(*/elevator_sources_dc.c.obj(.rodata))
        . = 0x23e8;    KEEP(*/event_character_transform_dc.cpp.obj(.rodata.*.scenarioTurnAnimations))
        KEEP(*/event_character_transform_dc.cpp.obj(.rodata.*.scenarioTurnYawOffsets))
        . = 0x2418;    KEEP(*/event_character_state_dc.cpp.obj(.rodata))
        . = 0x2420;    KEEP(*/s2/fog.cpp.obj(.rodata))
        . = 0x2428;    KEEP(*/easy_option_data_dc.c.obj(.rodata))
        . = 0x2aa8;    KEEP(*/blur_figure_pose.cpp.obj(.rodata))
        . = 0x2af4;    KEEP(*/file_loader_dc.cpp.obj(.rodata.*.simmInflateWork .rodata.*.simmInflateOutput))
        . = 0x2afc;    KEEP(*/file_loader_dc.cpp.obj(.data.*.simmDecompressedData))
        KEEP(*/file_loader_dc.cpp.obj(.rodata))
        . = 0x2b2c;    KEEP(*/disc_number_dc.cpp.obj(.rodata))
        KEEP(*/scene_path.cpp.obj(.rodata))
        KEEP(*/scene_path.cpp.obj(.rodata.*.legacyModelExtension))
        . = 0x2bdc;    KEEP(*/scene_path.cpp.obj(.rodata.*.convertedModelExtension))
        . = 0x2be4;    KEEP(*/flag_sequence_dc.cpp.obj(.rodata))
        . = 0x2cd4;    KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioMiscDirectory))
        . = 0x2cdc;    KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioSystemTalkFile .rodata.*.scenarioMemoJingle))
        . = 0x2cf4;    KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioActTalkFile))
        . = 0x2d04;    KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioFreeTalkFile))
        . = 0x2d14;    KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.retainedScenarioTalkCount))
        . = 0x2d18;    KEEP(*/scenario_control_dc.cpp.obj(.rodata))
        . = 0x2f78;    KEEP(*/handcuffs.cpp.obj(.rodata))
        . = 0x2fa0;    KEEP(*/hand_state_dc.cpp.obj(.rodata.*.handGripProbes))
        . = 0x3024;    KEEP(*/hand_state_dc.cpp.obj(.rodata))
        . = 0x3058;    KEEP(*/system_modules_dc.cpp.obj(.rodata.hangOnFiles))
        . = 0x3078;    KEEP(*/system_modules_dc.cpp.obj(.rodata.spaceHarrierFiles))
        KEEP(*/help.cpp.obj(.rodata.*.helpRowOffsets .rodata.*.helpButtonColours))
        KEEP(*/help.cpp.obj(.rodata.*.helpButtonIcons))
        . = 0x30fc;    KEEP(*/help.cpp.obj(
            .rodata.topY .rodata.bottomY .rodata.xPositions .rodata.heights .rodata.widths .rodata.fills
            .rodata.borders))
        . = 0x3190;    KEEP(*/help.cpp.obj(.rodata.*.helpColumnEdges .rodata.*.helpColumnOffsets))
        . = 0x31b8;    KEEP(*/help_labels_dc.c.obj(.rodata))
        . = 0x3d94;    KEEP(*/help.cpp.obj(.rodata))
        . = 0x3de0;    KEEP(*/help_text_dc.c.obj(.rodata))
        . = 0x521c;    KEEP(*/model_image_tokens_dc.c.obj(.rodata))
        KEEP(*/inventory_items_dc.c.obj(.rodata))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.inventoryItemCounts .rodata.*.itemTypeByThousands))
        . = 0x70a8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.itemTypeCount))
        . = 0x70ac;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.guiRegisteredItems))
        . = 0x70b4;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.guiRegisteredItemCount))
        . = 0x70b8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.initialItems .rodata.actionIcons))
        . = 0x70e0;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.itemSelectorMarkerIcon))
        . = 0x70e2;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.itemWindowEdgeIcons))
        . = 0x70ec;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.itemJingle))
        . = ALIGN(4);  KEEP(*/item_selector_labels_dc.c.obj(.rodata))
        . = 0x729c;     KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ITEM_EFFECT_MISSING_NAME))
        . = 0x72a4;    KEEP(*/gauge.cpp.obj(.rodata.*.itemLookGFormat .rodata.*.itemLookIFormat))
        . = 0x72b4;    KEEP(*/gauge.cpp.obj(.rodata.*.gaugeTextureCount))
        . = ALIGN(8);  KEEP(*/gauge.cpp.obj(.rodata))
        . = 0x72cc;    KEEP(*/navigation.cpp.obj(.rodata.*.unknownWindowLabel))
        . = 0x72d4;    KEEP(*/navigation.cpp.obj(.rodata))
        . = 0x72fc;    KEEP(*/item_wf.cpp.obj(.rodata.*.retainedWfCount .rodata.*.wfScrollDefinitionCount))
        . = 0x7304;    KEEP(*/item_wf.cpp.obj(.rodata.*.hiddenScrollLabel))
        . = 0x7310;    KEEP(*/lcdm.cpp.obj(.rodata))
        . = 0x7448;    KEEP(*/lcdm.cpp.obj(.rodata.*.LCDM_VIBRATION_STOP))
        KEEP(*/lcdm.cpp.obj(.rodata.*))
        KEEP(*/lens_flare_dc.cpp.obj(.rodata.*.lensFlareDirectory))
        . = 0x749c;    KEEP(*/lens_flare_dc.cpp.obj(.rodata.*.lensFlareFilename))
        . = 0x74ac;    KEEP(*/lighting_definitions_dc.cpp.obj(.rodata))
        . = 0x74b4;    KEEP(*/character_node_tokens_dc.c.obj(.rodata))
        . = 0x74e0;    KEEP(*/graphics_dc.cpp.obj(.rodata))
        KEEP(*/frame_dc.cpp.obj(.rodata))
        . = 0x75c8;    KEEP(*/map_characters_dc.cpp.obj(.rodata))
        . = 0x7654;    KEEP(*/character_tokens_dc.c.obj(.rodata))
        . = 0x790c;    KEEP(*/character_definition_dc.cpp.obj(.rodata))
        . = ALIGN(4);
        KEEP(*/map_records_dc.cpp.obj(.rodata))
        . = ALIGN(4);
        . = 0x797c;    KEEP(*/maze_data_dc.c.obj(.rodata))
        KEEP(*/memo.cpp.obj(.rodata.offsets))
        . = 0x7ee0;    KEEP(*/memo.cpp.obj(.rodata.texture3))
        KEEP(*/memo.cpp.obj(.rodata.texture2))
        KEEP(*/memo.cpp.obj(.rodata.texture1))
        KEEP(*/memo.cpp.obj(.rodata.texture0))
        KEEP(*/maze.cpp.obj(.rodata.branchFilename))
        . = 0x7f0c;    KEEP(*/maze.cpp.obj(.rodata.filename))
        . = 0x7f1c;    KEEP(*/memo.cpp.obj(.rodata))
        . = 0x7f4c;    KEEP(*/memo.cpp.obj(.rodata.format))
        . = 0x7f50;    KEEP(*/memo.cpp.obj(.rodata.yenZero))
        . = 0x7f64;    KEEP(*/memo.cpp.obj(.rodata.hongKongZero))
        . = 0x7f74;    KEEP(*/memo.cpp.obj(.rodata.yenSuffix))
        . = 0x7f78;    KEEP(*/memo.cpp.obj(.rodata.filename))
        KEEP(*/object_light_dc.cpp.obj(.rodata))
        . = 0x7fa4;    KEEP(*/cold_archive.cpp.obj(.rodata))
        . = 0x7fb8;    KEEP(*/legacy_sprite.cpp.obj(.rodata.*.moneyIconIncrements))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.moneyMaxBet))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.moneyCancel))
        . = 0x7fe4;    KEEP(*/motion_copy_dc.cpp.obj(.rodata))
        KEEP(*/motion_frame.cpp.obj(.rodata))
        KEEP(*/motion_registry_dc.cpp.obj(.rodata))
        KEEP(*/motion_layers_dc.cpp.obj(.rodata))
        KEEP(*/shadow_dc.cpp.obj(.rodata.*.chestShapeName))
        . = 0x8054;    KEEP(*/shadow_dc.cpp.obj(.rodata.armShapeName))
        . = 0x8060;    KEEP(*/shadow_dc.cpp.obj(.rodata.volumeTag))
        . = 0x8068;    KEEP(*/shadow_dc.cpp.obj(.rodata.shapeDirectory))
        . = 0x8070;    KEEP(*/shadow_dc.cpp.obj(.rodata.shapeFilename))
        . = 0x8078;    KEEP(*/navi_map_data_dc.c.obj(.rodata))
        . = ALIGN(4);  KEEP(*/npc_data_dc.c.obj(.rodata.npcBuildTime))
        . = ALIGN(4);  KEEP(*/npc_data_dc.c.obj(.rodata.*))
        . = 0x85e0;    KEEP(*/npc_data_dc.c.obj(.rodata))
        . = 0x8670;    KEEP(*/npc_package_streaming.cpp.obj(.rodata))
        KEEP(*/map_clip_dc.cpp.obj(.rodata.*.mapObjectVisibilityTests))
        KEEP(*/map_load_dc.cpp.obj(.rodata))
        . = 0x8728;    KEEP(*/system_modules_dc.cpp.obj(.rodata.outRunFiles))
        . = ALIGN(4);  KEEP(*/event_overlay.cpp.obj(.rodata))
        . = 0x87c0;    KEEP(*/input_dc.cpp.obj(.data.*.peripheralPortMap))
        KEEP(*/pak_dc.cpp.obj(.rodata))
        . = 0x8808;    KEEP(*/pause.cpp.obj(.rodata))
        . = 0x8810;    KEEP(*/pawn.cpp.obj(.rodata))
        . = 0x8820;    KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnBackgroundSpriteFilename))
        . = 0x882e;    KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnInputMasks))
        . = 0x8848;    KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnConfirmText))
        . = 0x8850;    KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnBackText))
        . = 0x8858;    KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnArrowEnds .rodata.*.pawnArrowMiddles .rodata.*.pawnTotalText))
        . = 0x8868;
        KEEP(*/player_held.cpp.obj(.rodata))
        . = ALIGN(4);  KEEP(*/player_companions.cpp.obj(.rodata.*.ryoBagModel))
        . = ALIGN(4);  KEEP(*/player_companions.cpp.obj(.rodata))
        . = 0x88ac;    KEEP(*/player_movement.cpp.obj(.rodata.walkRequestIndices .rodata.turnRequestIndices))
        . = 0x88ec;    KEEP(*/party_companion.cpp.obj(.rodata.*.partyDistanceFormat))
        . = 0x88f4;    KEEP(*/party_companion.cpp.obj(.rodata))
        . = 0x8960;    KEEP(*/story_state.cpp.obj(.rodata.*.facialModelCacheEmptyName))
        . = 0x8968;    KEEP(*/story_state.cpp.obj(.rodata.*))
        . = 0x8974;    KEEP(*/story_state.cpp.obj(.rodata))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.kQuickIconButtonTypes .rodata.*.quickIconInputTable))
        KEEP(*/npc_package_routes.cpp.obj(.rodata))
        . = 0x89ec;    KEEP(*/debug.cpp.obj(.rodata))
        . = 0x8a10;    KEEP(*/save.cpp.obj(.rodata.*.saveDiscUvStarts))
        . = 0x8a20;    KEEP(*/save.cpp.obj(.rodata))
        KEEP(*/player_config_dc.cpp.obj(.rodata.*))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*.emptyAuthorSubtitle))
        . = 0x8c0c;    KEEP(*/author_controller_dc.cpp.obj(.rodata.*.shenLeafTexture))
        . = 0x8c1c;    KEEP(*/author_controller_dc.cpp.obj(.rodata.*.redLeafTexture .rodata.*.greenLeafTexture))
        . = 0x8c38;    KEEP(*/author_controller_dc.cpp.obj(.rodata.*.AUTHOR_REPLACEMENT_WARNING))
        . = 0x8c7c;    KEEP(*/author_controller_dc.cpp.obj(.rodata))
        . = ALIGN(4);  KEEP(*/search_state_dc.cpp.obj(.rodata.*.lockOnFilename))
        . = ALIGN(4);  KEEP(*/search_state_dc.cpp.obj(.rodata))
        KEEP(*/search_prop_ik.cpp.obj(.rodata))
        . = 0x8ce4;    KEEP(*/shadow_model_tokens_dc.c.obj(.rodata))
        . = 0x8d18;    KEEP(*/shadow_dc.cpp.obj(.rodata.sceneModelDirectory))
        . = 0x8d2c;    KEEP(*/shadow_dc.cpp.obj(.rodata.mapModelDirectory .rodata.characterModelDirectory))
        . = 0x8d50;    KEEP(*/shadow_dc.cpp.obj(.rodata.modelFilename))
        . = 0x8d58;    KEEP(*/shadow_dc.cpp.obj(.rodata.*.shadowModelDirectory))
        . = 0x8d60;    KEEP(*/shadow_dc.cpp.obj(.rodata.shadowSpriteFile))
        . = 0x8d70;    KEEP(*/shadow_dc.cpp.obj(.rodata.sharedShadowFile))
        . = 0x8d7c;    KEEP(*/simm.cpp.obj(.rodata))
        . = 0x8d80;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepCancelEs))
        . = 0x8d8c;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepCancelFr))
        . = 0x8d94;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepCancelDe))
        . = 0x8da0;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepCancelEn))
        . = 0x8da8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSaveEs))
        . = 0x8db0;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSaveFr))
        . = 0x8db8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSaveDe))
        . = 0x8dc4;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSaveEn))
        . = 0x8dcc;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSettingsEs))
        . = 0x8dd8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSettingsFr))
        . = 0x8de0;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSettingsDe))
        . = 0x8de8;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSettingsEn))
        . = 0x8df4;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepRestEs))
        . = 0x8e00;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepRestFr))
        . = 0x8e08;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepRestDe))
        . = 0x8e10;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepRestEn))
        . = 0x8e16;    KEEP(*/ui_legacy_icons.cpp.obj(
            .rodata.*.sleepArrowX .rodata.*.sleepArrowY .rodata.*.sleepTextX .rodata.*.sleepTextY))
        . = ALIGN(2);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata))
        . = 0x8e40;    KEEP(*/sound_table_dc.cpp.obj(.rodata.*.soundBankExtension))
        . = 0x8e48;    KEEP(*/sound_table_dc.cpp.obj(.rodata.*.soundSystemDirectory))
        . = 0x8e50;    KEEP(*/sound_program.cpp.obj(.rodata.systemSoundBank))
        KEEP(*/sound_table_dc.cpp.obj(.rodata))
        . = 0x8e78;    KEEP(*/sound_program.cpp.obj(.rodata.emptyBankName))
        . = 0x8e7c;    KEEP(*/sound_program.cpp.obj(.rodata.aicaDriverName))
        KEEP(*/sound_program.cpp.obj(.rodata))
        . = 0x8eb0;    KEEP(*/sound_table_dc.cpp.obj(.rodata.*.soundSequenceExtension))
        . = 0x8eb8;    KEEP(*/sound_program.cpp.obj(.rodata.musicDebugLabel .rodata.effectDebugLabel))
        . = 0x8ec8;    KEEP(*/footstep.cpp.obj(.rodata))
        . = 0x8ef0;    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakLabelBytes))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakChoiceCount))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.speakNo))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.speakYes))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakModeLabels))
        . = ALIGN(4);    KEEP(*/ui_legacy_icons.cpp.obj(.rodata.missingChoiceText))
        . = 0xa1cc;    KEEP(*/ui_credits.cpp.obj(.rodata))
        . = 0xa244;    KEEP(*/load_title_data_dc.c.obj(.rodata))
        . = 0xac1c;    KEEP(*/load_title_data_dc.c.obj(.rodata.loadTitleEntryCount))
        . = 0xac20;
        KEEP(*/load_title.cpp.obj(.rodata.*.SUBTITLE_STACK_Y .rodata.*.SUBTITLE_STACK_HEIGHT))
        KEEP(*/load_title_dc.cpp.obj(.rodata.*.loadTitleSpriteDirectory))
        . = 0xac38;    KEEP(*/load_title.cpp.obj(.rodata.stackedSubtitleFile))
        . = 0xac48;    KEEP(*/graphics_dc.cpp.obj(.rodata.loadScreenSpriteFile))
        . = 0xac54;    KEEP(*/load_title.cpp.obj(.rodata))
        . = ALIGN(4);    KEEP(*/load_title.cpp.obj(.rodata.*.floorTitleQA00))
        . = ALIGN(4);    KEEP(*/load_title.cpp.obj(.rodata.*.floorTitleAR01))
        . = ALIGN(4);    KEEP(*/load_title.cpp.obj(.rodata.*.floorTitleAR004))
        . = ALIGN(4);    KEEP(*/load_title.cpp.obj(.rodata.*.floorTitleWS001))
        . = 0xaca0;    KEEP(*/graphics_dc.cpp.obj(.rodata.*.retainedSpriteFileCount))
        . = 0xaca4;    KEEP(*/graphics_dc.cpp.obj(.rodata.*))
        KEEP(*/legacy_sprite.cpp.obj(.rodata.collectionSpriteFile))
        . = 0xacbc;    KEEP(*/telephone_cord.cpp.obj(.rodata))
        . = 0xacd4;    KEEP(*/pal_display_dc.cpp.obj(.rodata.*.textSpriteFile))
        . = ALIGN(4);  KEEP(*/pal_display_dc.cpp.obj(.rodata))
        . = 0xacf4;    KEEP(*/title_sprite_data_dc.c.obj(.rodata))
        . = 0xad84;    KEEP(*/title_sprite_dc.cpp.obj(.rodata))
        KEEP(*/texture_dc.cpp.obj(.rodata.*.textureGreyConverters .rodata.*.kTextureChunkNames))
        KEEP(*/texture_dc.cpp.obj(.rodata.*.kGbixChunkName))
        . = ALIGN(4);  KEEP(*/texture_dc.cpp.obj(.rodata.*.kPvrtChunkName))
        . = 0xadb0;    KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarMonthDays))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarFieldColumns .rodata.*.calendarFieldRows))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarEntry))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarDisplay))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarLongField))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarShortField))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarSaturday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarFriday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarThursday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarWednesday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarTuesday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarMonday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarSunday))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarOver))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarMove))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarStop))
        . = ALIGN(4);  KEEP(*/calendar_dc.cpp.obj(.rodata))
        . = 0xae64;    KEEP(*/title_sprite_dc.cpp.obj(.rodata.*.titleSpriteArchive))
        . = 0xae70;    KEEP(*/sound_table_dc.cpp.obj(.rodata.titleSoundSequence))
        . = 0xae80;    KEEP(*/sound_table_dc.cpp.obj(.rodata.*))
        . = 0xae9c;    KEEP(*/legacy_sprite.cpp.obj(.rodata))
        . = 0xaed8;    KEEP(*/legacy_sprite.cpp.obj(.rodata.*.areaSpriteFileCount))
        . = 0xaedc;    KEEP(*/legacy_sprite.cpp.obj(.rodata.imageFile))
        . = 0xaee8;    KEEP(*/legacy_sprite.cpp.obj(.rodata.areaFile))
        . = 0xaef4;    KEEP(*/legacy_sprite.cpp.obj(.rodata.localAreaFile))
        KEEP(*/fight_contact_dc.S.obj(.rodata.contact))
        . = 0xaf04;    KEEP(*/fight_reaction.cpp.obj(.rodata.spawnArea))
        . = 0xaf10;    KEEP(*/fight_reaction.cpp.obj(.rodata))
        KEEP(*/fight_instructions_dc.c.obj(.rodata))
        . = 0xb000;    KEEP(*/fight_style_names_dc.c.obj(.rodata))
        . = 0xb188;    KEEP(*/fight.cpp.obj(.rodata))
        KEEP(*/fight_motion.cpp.obj(.rodata))
        KEEP(*/fight_action.cpp.obj(.rodata.dodgeOffsets))
        . = 0xb27c;    KEEP(*/fight_action.cpp.obj(.rodata))
        KEEP(*/fight_dialogue_data_dc.c.obj(.rodata))
        . = 0xbb78;    KEEP(*/battle_qte_sprites.cpp.obj(.rodata))
        . = ALIGN(4);  KEEP(*/conversation.cpp.obj(.rodata))
        . = ALIGN(4);  KEEP(*/conversation_stream_dc.cpp.obj(.rodata))
        KEEP(*/conversation.cpp.obj(.rodata.*.sceneIndexExtension))
        . = ALIGN(4);  KEEP(*/conversation.cpp.obj(.rodata.*.sceneArchiveExtension))
        . = ALIGN(4);  KEEP(*/conversation.cpp.obj(.rodata.*.sceneAudioDirectory))
        . = ALIGN(4);  KEEP(*/conversation_index_dc.cpp.obj(.rodata))
        . = 0xbc48;    KEEP(*/warning_messages_dc.c.obj(.rodata))
        . = 0xdb64;    KEEP(*/warning.cpp.obj(.rodata))
        . = 0xdb78;   KEEP(*/moves_scroll.cpp.obj(.rodata.throwCategory))
        . = 0xdb84;   KEEP(*/moves_scroll.cpp.obj(.rodata.legCategory))
        . = 0xdb90;   KEEP(*/moves_scroll.cpp.obj(.rodata.handCategory))
        . = 0xdb9c;   KEEP(*/moves_scroll.cpp.obj(.rodata.defaultCategory))
        . = 0xdba4;   KEEP(*/moves_scroll.cpp.obj(.rodata.moveLearnedSpecialCategory))
        . = 0xdbb4;   KEEP(*/moves_scroll.cpp.obj(.rodata.moveLearnedNameFormat))
        . = 0xdbb8;   KEEP(*/moves_scroll.cpp.obj(.rodata.moveLearnedTaughtText))
        . = 0xdbcc;   KEEP(*/moves_scroll.cpp.obj(.rodata.moveLearnedMasteredText))
        . = 0xdbe0;    KEEP(*/extra_telop_data_dc.c.obj(.rodata))
        . = 0xdce8;    KEEP(*/extra_telop.cpp.obj(.rodata))
        . = 0xdcfc;    KEEP(*/moves_scroll_data_dc.c.obj(.rodata))
        . = 0xf380;    KEEP(*/moves_scroll.cpp.obj(
            .rodata.*.wazamakiInputIcons .rodata.*.wazamakiInputColours .rodata.*.wazamakiAudioName))
        . = 0xf3c0;    KEEP(*/moves_scroll.cpp.obj(.rodata.spriteDirectory))
        . = 0xf3c8;    KEEP(*/moves_scroll.cpp.obj(.rodata.spriteFile))
        . = 0xf3d8;    KEEP(*/moves_scroll.cpp.obj(.rodata.*.wazamakiPowerText))
        . = 0xf3e0;    KEEP(*/moves_scroll.cpp.obj(.rodata.*.wazamakiSpeedText))
        . = 0xf3e8;    KEEP(*/moves_scroll.cpp.obj(.rodata.*.wazamakiRigidText))
        . = 0xf3f0;    KEEP(*/moves_scroll.cpp.obj(.rodata.lineSeparator))
        . = 0xf3f4;    KEEP(*/moves_scroll.cpp.obj(.rodata.fullStop))
        . = 0xf3f8;    KEEP(*/moves_scroll.cpp.obj(.rodata.modelDirectory))
        . = 0xf410;    KEEP(*/moves_scroll.cpp.obj(.rodata.ryoFile))
        . = 0xf41c;    KEEP(*/moves_scroll.cpp.obj(.rodata.itemDirectory))
        . = 0xf428;    KEEP(*/moves_scroll.cpp.obj(.rodata.groundFile))
        . = 0xf438;    KEEP(*/moves_scroll.cpp.obj(.rodata.imageName))
        . = 0xf440;    KEEP(*/weather_execution_dc.cpp.obj(.rodata))
        . = 0xf454;    KEEP(*/weather_timeline_dc.cpp.obj(.rodata))
        . = 0xf498;    KEEP(*/window_dc.cpp.obj(.rodata .rodata.*.windowGlyphSpread))
        . = 0xf4c4;    KEEP(*/window_dc.cpp.obj(.rodata.windowGlyphMasks .rodata.windowGlyphSpreadKernel))
        KEEP(*/window_dc.cpp.obj(.rodata.windowGlyph4bppMasks .rodata.windowGlyph4bppSpread))
        KEEP(*/window_dc.cpp.obj(.rodata.memoGlyphMasks .rodata.*.windowGlyphShadowKernel))
        . = 0xf540;    KEEP(*/window_dc.cpp.obj(.rodata.windowGlyphShadowMasks .data.*.fontDirectory))
        KEEP(*/mt7_version.cpp.obj(.rodata.*.g_mt7LibraryVersion))
        . = 0xf588;    KEEP(*/mt7_version.cpp.obj(.rodata.*))
        . = 0xf5b0;    KEEP(*/texture_cache_dc.cpp.obj(.rodata.*.kPvrChunkNames .rodata.*.kGbixChunkName))
        . = 0xf5c0;    KEEP(*/texture_cache_dc.cpp.obj(.rodata.*.kPvrtChunkName))
        . = 0xf5c8;    KEEP(*/texture_cache_dc.cpp.obj(.rodata.*.kDefaultTexturePixels))
        KEEP(*/texture_cache_dc.cpp.obj(.rodata.*))
        . = 0xf654;    KEEP(*/palette_dc.cpp.obj(.rodata.*.retainedPaletteIndex))
        . = 0xf658;    KEEP(*/palette_dc.cpp.obj(.rodata.*.kPaletteModes))
        KEEP(*/sdk.cpp.obj(
            .rodata.*.kMT7SystemDisplayModes .rodata.*.kMT7FramebufferFormats
            .rodata.*.kPolygonContextModes))
        . = 0xfb90;    KEEP(*/sdk.cpp.obj(.rodata.*.kPolygonContextFilters))
        . = 0xfba0;   KEEP(*/sdk.cpp.obj(.rodata.*.kTextureFilters))
        . = 0xfbb0;    KEEP(*/sdk.cpp.obj(.rodata.*.kPolygonCullingModes))
        . = 0xfbc0;    KEEP(*/nlfont.obj(CSG))
        KEEP(*/sdk.cpp.obj(.rodata.*.kGraphicsCopyright .rodata.*.kGraphicsVersion))
        . = ALIGN(4);  KEEP(*/sdk.cpp.obj(.rodata.*.kGraphicsBuild .rodata.*.kGraphicsBuildDate))
        . = 0x13c58;   KEEP(*/aica_stream_dc.c.obj(.rodata.*))
        KEEP(*/aica_driver_dc.c.obj(.rodata.g_aicaPanTable .rodata.g_aicaEmptyBank .rodata))
        . = ALIGN(4);  KEEP(*/gd_api.c.obj(.rodata))
        . = ALIGN(4);  KEEP(*/gd_api.c.obj(.data.gdFsgBuild .rodata.gdg_fs_lif_tbl))
        . = 0x13e00;   KEEP(*/gd_api.c.obj(.rodata.gdg_fs_pvd_fad))
        . = 0x13e04;   KEEP(*/gd_core.c.obj(.rodata.gdDefaultTransfer))
        . = ALIGN(4);  KEEP(*/gd_core.c.obj(.rodata.gdVolumeId))
        . = ALIGN(4);  KEEP(*/gd_core.c.obj(.rodata.gdPathSeparators))
        . = ALIGN(4);
        . = 0x13e14;   KEEP(*/gd_driver.c.obj(.rodata.gdDriver))
        . = 0x13e64;
        _DAT_8c238624 = .;
        KEEP(*/gdDec_.obj.elf(CSG))
        KEEP(*/kdapi.c.obj(.rodata.kdgChLevel))
        KEEP(*/kdapi.c.obj(.rodata))
        . = ALIGN(4);  KEEP(*/kdapi.c.obj(.rodata.kdgGunModeTimeout))
        KEEP(*/kdapi.c.obj(.rodata.kdgGunPortTable))
        KEEP(*/kdapi.c.obj(.rodata.kdBusyMessage))
        . = ALIGN(4);  KEEP(*/lcd.c.obj(.rodata.pdgLcdBuild))
        KEEP(*/lcd.c.obj(.rodata.pdgLcdDirections .rodata.pdgLcdNo .rodata.pdgLcdRootPort))
        KEEP(*/mpapi.c.obj(.rodata.mpapiBusyMessage))
        . = ALIGN(4);  KEEP(*/mpdrv.c.obj(.rodata.mpdrvRootMasks))
        KEEP(*/mpdrv.c.obj(.rodata.mpdrvBusyMessage))
        . = ALIGN(4);
        KEEP(*/mpgbl.c.obj(.rodata._mp_Per2APTable .rodata._mp_RootDeviceNo .rodata._mp_MajorVersion .rodata._mp_MinorVersion))
        KEEP(*/pdconvert.c.obj(.rodata.pdgNoneName))
        KEEP(*/pdconvert.c.obj(.rodata.pdgIntHandlerNo))
        KEEP(*/pdmain.c.obj(.rodata.pdgBuild))
        . = ALIGN(4);  KEEP(*/pdmain.c.obj(.rodata.pdgGunHandlerNo))
        KEEP(*/pdmain.c.obj(.rodata.pdgAutoServer))
        KEEP(*/pdconvert.c.obj(.rodata.pdgUnknownName))
        KEEP(*/pdmain.c.obj(.rodata.pdGunPorts))
        KEEP(*/pdtmr.c.obj(.rodata.pdgTmrBuild))
        KEEP(*/pdtmr.c.obj(.rodata.pdgTmrNo))
        KEEP(*/pdtmr.c.obj(.rodata.pdgWeekTblSet))
        . = ALIGN(4);  KEEP(*/pdtmr.c.obj(.rodata.pdgWeekTblGet))
        . = ALIGN(4);
        KEEP(*/sycbl.c.obj(.rodata .rodata.sygCblBuild))
        KEEP(*/syrtc.c.obj(.rodata))
        KEEP(*/syrtc_clock.c.obj(.rodata))
        KEEP(*/sybt.c.obj(.rodata))
        . = 0x14308;   KEEP(*/sybt.c.obj(.rodata.*))
        KEEP(*/sycfg.c.obj(.rodata))
        KEEP(*/sh4tmr.c.obj(.rodata))
        KEEP(*/sycache.c.obj(.rodata .rodata.sygCacheVer))
        . = 0x143a4;   KEEP(*/sychain.c.obj(.rodata))
        . = 0x143dc;   KEEP(*/sychain.c.obj(.rodata.*))
        . = 0x143e4;   KEEP(*/sybtcfg.c.obj(.rodata))
        . = 0x14414;   KEEP(*/syhw.c.obj(.rodata.sygHwBuild))
        . = 0x14448;   KEEP(*/syhw.c.obj(.rodata.sygCacheForm))
        . = 0x1444c;   KEEP(*/syhw.c.obj(.rodata.sygHwRegs))
        . = 0x14724;   KEEP(*/vmsapi.c.obj(.rodata.buBuild))
        . = 0x14784;   KEEP(*/vmsapi.c.obj(.rodata.buMaximumPort))
        . = 0x14788;   KEEP(*/vmsapi.c.obj(.rodata.buVmsPorts))
        KEEP(*/vmsphys.c.obj(.rodata .rodata.vmsfsPackWeekday .rodata.vmsfsUnpackWeekday))
        KEEP(*/flash.c.obj(.rodata .data.fmMngBuild))
        KEEP(*/flash.c.obj(.rodata.fmSignature))
        . = ALIGN(2);  KEEP(*/fmcrc.c.obj(.rodata.fmCrcTable))
        . = ALIGN(4);
        KEEP(*/syextchk.c.obj(.rodata))
        . = 0x14a20;   KEEP(*/syextchk.c.obj(.rodata.*))
        KEEP(*/syintdump.c.obj(.rodata))
        . = 0x14c98;   KEEP(*/syint.c.obj(.rodata))
        . = 0x14ccc;   KEEP(*/syint.c.obj(.rodata.*))
        . = 0x14cd4;   KEEP(*/sysq.c.obj(.rodata))
        . = 0x14d00;   KEEP(*/sysq.c.obj(.rodata.*))
        . = 0x14d08;   KEEP(*/syg2.c.obj(.rodata))
        . = 0x14d38;   KEEP(*/syg2.c.obj(.rodata.sygG2Retained))
        . = 0x14d3c;   KEEP(*/vmsio.c.obj(.rodata.vmsPortTable))
        KEEP(*/vmsio.c.obj(.rodata.vmsioBusyMessage))
        . = ALIGN(4);  KEEP(*/vmsport.c.obj(.rodata.vmsportBusyMessage))
        . = ALIGN(4);
        KEEP(*/symmu.c.obj(.rodata))
        . = 0x14de0;  KEEP(*/kmsurfac.c.obj(.data.kmiEndOfList .data.kmiObjectListSet .data.kmiTextureEndOfList))
        . = 0x14dec;  KEEP(*/kmvtxbuf.c.obj(.rodata))
        . = 0x14e0c;  KEEP(*/kmdevice.c.obj(.rodata))
        . = ALIGN(4);
        _DAT_8c2396e8 = . + 0xe8;
        _DAT_8c239714 = . + 0x114;
        _DAT_8c239740 = . + 0x140;
        _DAT_8c23976c = . + 0x16c;
        _DAT_8c239798 = . + 0x198;
        KEEP(*/kmtex_mipmap.c.obj(
            .rodata.kmiCodebookSize .rodata.kmiCodebookSizeMipmap .rodata.kmiMipmapOffset16BPP .rodata.kmiMipmapSize16BPP
            .rodata.kmiMipmapHeaderSize .rodata.kmiMipmapParity .rodata.kmiVQSize .rodata.kmiVQMipmapOffset .rodata.kmiMipmapOffset8BPP
            .rodata.kmiMipmapSize8BPP .rodata.kmiMipmapOffset4BPP .rodata.kmiMipmapSize4BPP))
        . = 0x15030;
        KEEP(*/kmglobal.c.obj(.rodata .data.kmBuild))
        . = 0x15064;  KEEP(*/internal_driver.c.obj(.rodata))
        . = 0x15118;
        KEEP(*/fballoc_init.c.obj(.rodata))
        . = ALIGN(4);
        KEEP(*/inifile.c.obj(.rodata))
        . = ALIGN(4);
        KEEP(*/inifile.c.obj(.rodata.kmiBuildDate))
        . = ALIGN(4);
        KEEP(*/polygon_dc.cpp.obj(.rodata.*))
        . = 0x15200;   KEEP(*/vsprintf.c.obj(.rodata))
        . = 0x15250;
        KEEP(*/ctype_.c.obj(.rodata))
        . = 0x15354;   KEEP(*/wf_fmod.c.obj(.rodata))
        . = ALIGN(4);
        KEEP(*/sf_cos.c.obj(.rodata))
        KEEP(*/sf_frexp.c.obj(.rodata))
        KEEP(*/kf_cos.c.obj(.rodata))
        KEEP(*/kf_sin.c.obj(.rodata))
        KEEP(*/ef_fmod.c.obj(.rodata))
        KEEP(*/ef_rem_pio2.c.obj(.rodata))
        KEEP(*/kf_rem_pio2.c.obj(.rodata))
        KEEP(*/sf_floor.c.obj(.rodata))
        . = 0x157b4;  KEEP(*/sf_scalbn.c.obj(.rodata))
        . = 0x157c8;  KEEP(*/adxf_build.c.obj(.rodata.adxfVersion))
        . = 0x157cc;  KEEP(*/adxf_build.c.obj(.rodata.adxfBuild))
        . = 0x157f8;
        KEEP(*/adx_fs.S.obj(.rodata.*))
        KEEP(*/adx_stm.S.obj(.rodata.*))
        KEEP(*/adx_tlk.S.obj(.rodata.*))
        . = 0x1607c;   KEEP(*/adx_tlk2.S.obj(.rodata.*))
        . = 0x16154;   KEEP(*/adx_tsvr.S.obj(.rodata.*))
        KEEP(*/gdci.obj(CSG))
        . = 0x1649c;   KEEP(*/lsc.obj(CSG))
        KEEP(*/lsc_ini.obj(CSG))
        . = 0x165e8;   KEEP(*/lsc_svr.obj(CSG))
        KEEP(*/mw_rna.S.obj(.rodata.*))
        KEEP(*/mw_sdnm.S.obj(.rodata.*))
        KEEP(*/sg_cvfs.obj(CSG))
        . = 0x17544;   KEEP(*/sj_mem.obj.elf(CSG))
        KEEP(*/sj_rbf.obj.elf(CSG))
        . = 0x17590;   KEEP(*/sj_uni.obj.elf(CSG))
        KEEP(*/adx_bsps.obj.elf(CSG))
        . = 0x175a8;   KEEP(*/adx_bwav.obj.elf(CSG))
        . = 0x175c8;   KEEP(*/adx_errs.obj(CSG))
        . = 0x175cc;   KEEP(*/ahx_dec.S.obj(.rodata.*))
        KEEP(*/adx_baif.obj.elf(CSG))
        . = 0x17650;   KEEP(*/adx_bau.obj.elf(CSG))
        KEEP(*/adx_qtbl.obj.elf(CSG))
        KEEP(*/adx_inis.S.obj(.data.*))
        KEEP(*/adx_stm.S.obj(.data.*))
        KEEP(*/adx_tlk.S.obj(.data.*))
        . = 0x1846c;   KEEP(*/adx_tlk2.S.obj(.data.*))
        . = 0x18470;   KEEP(*/adx_tsvr.S.obj(.data.*))
        KEEP(*/gdci.obj(DSG))
        KEEP(*/lsc.obj(DSG))
        KEEP(*/lsc_err.obj(DSG))
        KEEP(*/lsc_ini.obj(DSG))
        KEEP(*/mw_rna.S.obj(.data.*))
        KEEP(*/mw_rnaer.obj(DSG))
        KEEP(*/mw_sdnm.S.obj(.data.*))
        KEEP(*/sg_cvfs.obj(DSG))
        KEEP(*/sj_mem.obj.elf(DSG))
        KEEP(*/sj_rbf.obj.elf(DSG))
        KEEP(*/sj_uni.obj.elf(DSG))
        KEEP(*/adx_amp.obj.elf(DSG))
        KEEP(*/adx_bwav.obj.elf(DSG))
        KEEP(*/adx_crs.obj.elf(DSG))
        KEEP(*/adx_errs.obj(DSG))
        KEEP(*/adx_xpnd.obj.elf(DSG))
        KEEP(*/ahx_dec.S.obj(.data.*))
        KEEP(*/adx_bau.obj.elf(DSG))
        KEEP(*/ahx_dsp.S.obj(.data.*))
        . = 0x1e40c;   KEEP(*/model_clone.cpp.obj(.rodata.*))
        KEEP(*/air_state_dc.cpp.obj(.rodata.*))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.initialAreaTable))
        KEEP(*/map_render_profile.cpp.obj(.rodata.*))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_areaTableEntries))
        KEEP(*/map_render_profile.cpp.obj(.data.*))
        KEEP(*/area_jump_geometry_dc.cpp.obj(
            .rodata.*.areaJumpDestinations .rodata.*.wsy0AreaJumpSchedule
            .rodata.*.ab00AreaJumpSchedule .rodata.*.ar01AreaJumpSchedule .rodata.*.qr00AreaJumpSchedule
            .rodata.*.ak00AreaJumpSchedule .rodata.*.wb00AreaJumpSchedule .rodata.*.we00AreaJumpSchedule))
        KEEP(*/area_jump_geometry_dc.cpp.obj(
            .rodata.*.areaJumps .rodata.*.areaEntryLocations))
        KEEP(*/area_jump_geometry_dc.cpp.obj(.data.*.g_areaJumpSceneState))
        KEEP(*/blur_figure_pose.cpp.obj(.rodata.*.blurBranchNodes))
        KEEP(*/blur_figure_pose.cpp.obj(.rodata.*.blurBoneSelectors .rodata.*.blurModelNodeIds))
        KEEP(*/save.cpp.obj(.data.*.g_systemSaveData .data.*.g_gameSaveData .data.*.g_backupWorkBuffer))
        KEEP(*/backup_metadata_dc.cpp.obj(.data.*.kGameSaveFilenames .rodata.*.kGameSaveSlotFlags))
        KEEP(*/arcade_rankings_dc.cpp.obj(.rodata.*.kAfterBurnerDefaultRankings))
        KEEP(*/system_modules_dc.cpp.obj(.rodata.*.kAfterBurnerSessionRankings))
        . = 0x1ed64;   KEEP(*/button_mediation_dc.cpp.obj(.data.*.g_buttonMediationControl))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightCameraEyeScale .data.*.fightCameraFocusEyeScale .data.*.fightCameraLeadScale))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.fightCameraSelfHeight .data.*.fightCameraOtherHeight))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.cameraMotionPlayerAlpha .data.*.fightCameraMinimumDistance
            .rodata.*.fightCameraPhaseTargets))
        . = 0x1edcc;   KEEP(*/camera_conversation_dc.cpp.obj(.rodata.*.fightCameraPatternSpeeds .rodata.*.fightCameraPatterns))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.g_conversationCameraState .rodata.conversationProgressWeights .rodata.collisionClasses))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .rodata.groups .rodata.*.conversationFixedShotParameters
            .rodata.*.conversationExtraStaticShotParameters .rodata.*.conversationExtraMovingShotParameters))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .rodata.*.conversationStaticShotParameters .rodata.*.conversationMovingShotParameters))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.conversationCameraDescriptors))
        KEEP(*/camera_sequence_dc.cpp.obj(.data.*.g_currentCameraSplines))
        KEEP(*/camera_conversation_dc.cpp.obj(.rodata.*))
        KEEP(*/camera_state_dc.cpp.obj(.data.*.camera*))
        KEEP(*/camera_state_dc.cpp.obj(.data.*.g_cameraControl))
        KEEP(*/character_dc.cpp.obj(
            .data.*.characterDrawTask .data.*.characterHumanDrawLimit .data.*.characterObjectDrawLimit
            .data.*.characterPluralControlOffState .data.*.legacyModelColour))
        KEEP(*/character_dc.cpp.obj(.data.*.npcFillType .data.*.npcUpdatedLastTick))
        KEEP(*/model_clone.cpp.obj(.data.*.g_characterClothDrawDisabled))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.gripDisabled))
        . = 0x20b68;   KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowVolumesDisabled))
        . = 0x20b74;   KEEP(*/map_load_dc.cpp.obj(.data.*.g_mapVertexCacheEnabled))
        . = 0x20b78;   KEEP(*/character_dc.cpp.obj(.data.*.characterDrawLimitOverrides .data.*.characterAmbientColourOverride))
        . = 0x20b8c;   KEEP(*/character_dc.cpp.obj(.data.*.npcPoolSizingModeOrOverride))
        . = 0x20b90;   KEEP(*/character_dc.cpp.obj(.data.*.characterLightColourOverride))
        . = 0x20ba0;   KEEP(*/character_dc.cpp.obj(.data.*.characterHumanDrawBudget))
        KEEP(*/date_time.cpp.obj(
            .data.*.currentHandWatch .data.*.g_timeProgramWait .data.*.g_timePeriodSprite
            .rodata.*.TIME_HUD_POSITIONS .rodata.*.TIME_HUD_SCALES))
        KEEP(*/cloth.cpp.obj(.data.*.clothAnkleOffset .data.*.clothOscillationStep))
        . = 0x20bf0;   KEEP(*/cloth.cpp.obj(.data.*.clothOscillationScale))
        . = 0x20bf4;   KEEP(*/cloth.cpp.obj(.data.*.clothOscillationRotationStep .data.*.clothWavePhaseStep))
        KEEP(*/cloth_geometry_dc.cpp.obj(.rodata.*))
        KEEP(*/cloth.cpp.obj(
            .rodata.*.clothBonesMode5 .rodata.*.clothBonesMode8 .rodata.*.clothBonesMode10
            .rodata.*.clothBonesMode14 .rodata.*.clothBonesMode15))
        KEEP(*/cloth.cpp.obj(.rodata.*.clothBonesMode17))
        KEEP(*/cloth.cpp.obj(.rodata.*.clothBonesMode1))
        KEEP(*/cloth.cpp.obj(.rodata.*.clothBonesMode20 .rodata.*.clothBonesMode26))
        . = 0x21304;   KEEP(*/cloth_geometry_dc.cpp.obj(.data.*))
        KEEP(*/character_control.cpp.obj(.data.*.g_characterCollisionTaskData))
        KEEP(*/character_control_tokens_dc.c.obj(.data.*))
        KEEP(*/field_collision.cpp.obj(
            .data.*.g_currentFieldData .rodata.*.generatedBoxVertices .rodata.*.generatedBoxNormals))
        KEEP(*/field_collision.cpp.obj(
            .rodata.*.generatedBoxPlaneDistances .rodata.*.generatedBoxPolygons .rodata.*.generatedBoxPolygonList))
        . = 0x21484;   KEEP(*/field_collision.cpp.obj(.data.*.g_generatedFieldData .data.*.g_generatedFieldVolumeCount))
        KEEP(*/legacy_sprite.cpp.obj(.rodata.*.kCommonIconRectangles .rodata.*.kCommonIconBankRectangles))
        KEEP(*/field_depth_dc.cpp.obj(.data.*.worldFieldDepthSamples .data.*.cameraFieldDepthSamples))
        KEEP(*/navigation_map.cpp.obj(.rodata.*))
        KEEP(*/character_dc.cpp.obj(.data.*.fixedCharacterShadowMesh1))
        KEEP(*/character_dc.cpp.obj(.data.*.fixedCharacterShadowMesh0))
        KEEP(*/shadow_dc.cpp.obj(.data.*.fixedShadowMeshes))
        KEEP(*/system_modules_dc.cpp.obj(
            .data.*.kDiscChangeDigits .data.*.kDiscChangeFiles .data.*.g_discChangeCompleted))
        KEEP(*/legacy_hud_text.cpp.obj(
            .data.*.g_legacyHudTextReferences .data.*.hudDigitFile .data.*.hudDigitDirectory))
        . = 0x223a0;   KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorDefinitionTable .data.*.g_doorTaskEntries))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorEntryHead .data.*.g_doorEntryTail .data.*.g_doorAreaCleanupCallback))
        KEEP(*/door_control_dc.cpp.obj(.data.*.savedDoorCleanupCallback .rodata.motions .rodata.qa .rodata.qb))
        . = 0x223f8;   KEEP(*/door_control_dc.cpp.obj(.rodata.qc))
        . = 0x22400;   KEEP(*/door_control_dc.cpp.obj(.rodata.qd))
        . = 0x22408;   KEEP(*/door_control_dc.cpp.obj(.rodata.*))
        . = ALIGN(4);  KEEP(*/effect_fft.cpp.obj(.data.*.fireFftVersion))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.radialSmokeAngle .data.*.curvedParticlePath))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.shipSprayDefault .data.*.shipSprayK .data.*.shipSprayFive))
        KEEP(*/elevator.cpp.obj(.data.*.g_elevatorResources .data.*.g_elevatorPersistentTables))
        KEEP(*/elevator_sources_dc.c.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(
            .data.*.floatingSurfaceSample0 .data.*.floatingSurfaceSample1 .data.*.floatingSurfaceSample2))
        KEEP(*/event_character_state_dc.cpp.obj(.data.*))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionValueCaption .data.*.easyOptionDescriptionCaption))
        KEEP(*/easy_option_data_dc.c.obj(.data))
        . = 0x22fd8;   KEEP(*/easy_option_state_dc.cpp.obj(.rodata.*.easyOptionLabelLanguages))
        KEEP(*/easy_option_data_dc.c.obj(.data.dialogue))
        . = 0x23028;   KEEP(*/easy_option_state_dc.cpp.obj(.rodata.*.easyOptionDialogueLanguages))
        KEEP(*/easy_option_data_dc.c.obj(.data.help))
        . = 0x23098;   KEEP(*/easy_option_state_dc.cpp.obj(.rodata.*.easyOptionHelpLanguages))
        . = 0x230a8;   KEEP(*/easy_option_state_dc.cpp.obj(
            .rodata.*.easyOptionCaptions .rodata.*.easyOptionDialogueDescriptionIndices))
        . = 0x23128;   KEEP(*/easy_option_state_dc.cpp.obj(.rodata.*))
        KEEP(*/face_controller_dc.cpp.obj(.rodata.*))
        KEEP(*/blur_figure_pose.cpp.obj(.rodata.*))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_simmRoots .data.*.discWorkArea))
        . = 0x23170;   KEEP(*/flag_sequence_dc.cpp.obj(.data.*.g_flagDescriptorData))
        . = 0x2317c;   KEEP(*/flag_sequence_dc.cpp.obj(.data.*.g_flagCountOverride .data.*.flagEmptyName .data.*.flagDebugFlags))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.flagWorkSortMode))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.flagFilenameTemplate))
        . = 0x2319c;   KEEP(*/flag_sequence_dc.cpp.obj(
            .data.*.flagCameraFrame .data.*.flagCameraPosition .data.*.previousCameraPosition
            .data.*.currentCameraPosition .rodata.*.flagSectors))
        . = 0x23384;   KEEP(*/flag_sequence_dc.cpp.obj(.rodata.*.flagTargetOffsets))
        . = 0x2349c;   KEEP(*/scenario_flags.cpp.obj(.rodata.*))
        KEEP(*/flag_sequence_dc.cpp.obj(.rodata.*))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.flagPrintLine .data.*.flagPrintColumn))
        . = 0x23668;   KEEP(*/flag.cpp.obj(.data.*))
        KEEP(*/scenario_control_dc.cpp.obj(.rodata.expressions))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioDefaultLookLocation .rodata.*.scenarioFlagBitMasks))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioInitialHandPose .rodata.*.scenarioCompletionFacialClip))
        KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioGlobalFlagRangeError))
        . = ALIGN(4);  KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioFlagRangeError))
        . = ALIGN(4);  KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioCounterRangeError))
        . = ALIGN(4);  KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scntBranchCount .data.*.scntBranchRepeated .data.*.scenarioLineLetterFrames
            .data.*.scenarioLineBaseFrames))
        KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioInvalidFlagError))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scenarioGameplayFlagsInitialized .data.*.scenarioGameplayFlagsDay
            .data.*.scenarioGameplayFlagsStep .data.*.scenarioLookReleaseFrames
            .data.*.scenarioLookLocationFrames .data.*.scenarioLetterFrames
            .data.*.scenarioPlayerTurnFrames .data.*.scenarioPlayerTurnFrameLimit))
        . = 0x239bc;   KEEP(*/scenario_control_dc.cpp.obj(.rodata.*.scenarioMapOperandNames))
        KEEP(*/scenario_control_dc.cpp.obj(.rodata.*))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.supportMetricsPage))
        KEEP(*/hand_pose.cpp.obj(.rodata.*.mhndHandShapes))
        KEEP(*/hand_pose.cpp.obj(.rodata.*))
        KEEP(*/handcuffs.cpp.obj(.rodata.*))
        KEEP(*/hand_state_dc.cpp.obj(.rodata.*.handModelSuffixes .rodata.*.handDirectModelSuffixes))
        KEEP(*/hand_state_dc.cpp.obj(.rodata.*.handMotionSuffix))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.handCommandJointIds))
        KEEP(*/hand_state_dc.cpp.obj(.rodata.*.handEndJointIds))
        KEEP(*/hand_state_dc.cpp.obj(.rodata.*))
        KEEP(*/arcade_rankings_dc.cpp.obj(.rodata.*.kHangOnDefaultRankingImage))
        KEEP(*/system_modules_dc.cpp.obj(.data.*.g_hangOnModuleBuffers))
        . = 0x25208;   KEEP(*/arcade_rankings_dc.cpp.obj(.rodata.*.kSpaceHarrierModuleDefaultRankings))
        KEEP(*/system_modules_dc.cpp.obj(.rodata.*.kArcadeSessionRankings))
        . = 0x25318;   KEEP(*/help_labels_dc.c.obj(.rodata.*))
        . = 0x25938;   KEEP(*/help.cpp.obj(.rodata.*))
        . = 0x259d4;   KEEP(*/help_text_dc.c.obj(
            .rodata.helpMacroStrings .rodata.helpMacroStringsFrench
            .rodata.helpMacroStringsGerman .rodata.helpMacroStringsSpanish))
        . = 0x25b74;   KEEP(*/model_image_tokens_dc.c.obj(.data))
        KEEP(*/inventory_items_dc.c.obj(.rodata.*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .rodata.*.itemBanks .rodata.*.inventoryStockBanks .rodata.itemEffectIcons
            .data.*.inheritedItemMappings))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.commonItemTexture))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectIconTask))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.uniqueItems .rodata.*.itemSelectorActions))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.menuActions .rodata.itemSelectorStockBanks))
        KEEP(*/legacy_sprite.cpp.obj(.rodata.*.itemWindowEdgeOffsets .rodata.*.itemWindowShapes))
        KEEP(*/item_selector_labels_dc.c.obj(.rodata.itemSelectorLabels .rodata.germanLabels .rodata.frenchLabels
            .rodata.spanishLabels .rodata.itemSelectorLanguages))
        . = 0x27dc0;   KEEP(*/legacy_collection.cpp.obj(.data.*.collectionWork .rodata.*.collectionPageDimensions))
        . = 0x27dcc;   KEEP(*/legacy_collection.cpp.obj(
            .rodata.*.collectionItemBanks .rodata.*.collectionOpenPositions .rodata.*.collectionHelpTopics))
        . = 0x27de8;   KEEP(*/legacy_collection.cpp.obj(.rodata.*.collectionStocks))
        . = 0x27df4;   KEEP(*/ui_state_dc.cpp.obj(.data.*.g_itemLook))
        KEEP(*/gauge.cpp.obj(.data.*.itemInspectAngles))
        KEEP(*/gauge.cpp.obj(
            .data.*.gaugeTask .rodata.*.FIGHT_GAUGE_BASE_POSITIONS .rodata.*.FIGHT_GAUGE_ORB_POSITIONS
            .rodata.*.FIGHT_GAUGE_DUAL_TEXTURES))
        KEEP(*/navigation.cpp.obj(.data.*.naviWindowWork .data.*.naviWindowScales))
        . = 0x27eb4;   KEEP(*/pawn_shop.cpp.obj(.data.*.pawnWindowTask .data.*.activePawnWindow .rodata.*.pawnWindowShops))
        KEEP(*/full_map_menu.cpp.obj(
            .data.*.fullMapEntries .data.*.fullMapPreviousPlayerControl .data.*.fullMapScale
            .rodata.*.fullMapCorners))
        KEEP(*/item_wf.cpp.obj(
            .data.*.wfMainControl .rodata.*.wfScrollDefinitions .rodata.*.wfSpecialScrollDefinitions
            .rodata.*.wfPromptIcons))
        . = 0x28004;   KEEP(*/lcdm.cpp.obj(.data.*.g_lcdmSmallDigitName .data.*.g_lcdmLargeDigitName))
        KEEP(*/lcdm.cpp.obj(.data.*.LCDM_VIBRATION_PATTERNS))
        KEEP(*/lens_flare_dc.cpp.obj(.rodata.*))
        KEEP(*/lighting_publication_dc.cpp.obj(.data.*.g_lightChunkVersion))
        KEEP(*/lighting.cpp.obj(.data.*.disabledLight))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_lightRankingEnabled .data.*.g_lightSelectionRadius))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_rankedLightLimit))
        KEEP(*/character_node_tokens_dc.c.obj(.data.*))
        KEEP(*/frame_dc.cpp.obj(.rodata.*))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomPreviousSeed))
        KEEP(*/frame_dc.cpp.obj(.data.*.pvrMetricFrame))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_videoMode))
        . = 0x280fc;   KEEP(*/frame_dc.cpp.obj(.data.*.g_palPresentationOverride))
        KEEP(*/map_characters_dc.cpp.obj(.rodata.*))
        KEEP(*/event_character_control_dc.cpp.obj(.rodata.*))
        KEEP(*/character_tokens_dc.c.obj(.data))
        KEEP(*/maze_data_dc.c.obj(.rodata.unit*Path*))
        KEEP(*/maze_data_dc.c.obj(.data.mazePackageNames .data.mazeModelNames .data.mazeMapNames))
        KEEP(*/maze_data_dc.c.obj(.data.mazeMarkerNames .data.mazeTerrainNames .data.mazeRoadNames .data.mazeMediumNames))
        KEEP(*/maze_data_dc.c.obj(.rodata.authoredUnits))
        . = 0x292d8;   KEEP(*/maze.cpp.obj(.data.*.g_mazePropTables))
        KEEP(*/maze.cpp.obj(.data.*.mazeCameraLookAhead .data.*.mazeNearCullDistanceSq .data.*.g_mazeTerrainModel))
        KEEP(*/maze.cpp.obj(.data.*.mazeReferenceCount))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeUnitCount .data.*.mazeHourBlend))
        KEEP(*/maze.cpp.obj(.data.*.mazePreviousHourFrame))
        KEEP(*/maze.cpp.obj(.data.*.mazeHourFrame))
        KEEP(*/maze.cpp.obj(.data.*.mazeFlutterCenterX .data.*.mazeFlutterCenterY))
        . = 0x29318;   KEEP(*/maze_data_dc.c.obj(.data.mazeAuxiliaryModelTable .data.mazeAuxiliaryPositions))
        . = 0x29450;   KEEP(*/maze_data_dc.c.obj(.data.g_mazeAuthoredObjects))
        . = 0x29500;   KEEP(*/maze.cpp.obj(.data.*.mazeMarkerDecorations .data.mazeFixedDecorations))
        KEEP(*/maze_data_dc.c.obj(.data.mazeTreeNames))
        KEEP(*/maze.cpp.obj(.rodata.mazeFishPathControls))
        KEEP(*/maze.cpp.obj(.rodata.placements))
        . = 0x29834;   KEEP(*/maze.cpp.obj(.rodata.models .rodata.*.mazeBob))
        KEEP(*/maze.cpp.obj(.data.path))
        KEEP(*/maze.cpp.obj(.data.*.mazeFishTask .data.mazeAuthoredFishBoxes))
        KEEP(*/maze.cpp.obj(
            .data.*.mazeFishPathCursor .data.*.mazeFishLastReferenceCount
            .rodata.*.mazeMediumWiggleChildren))
        . = 0x299e0;   KEEP(*/maze.cpp.obj(.rodata.*))
        KEEP(*/maze.cpp.obj(.data.*.g_memoPageState .data.*.g_memoMasterTable))
        KEEP(*/maze.cpp.obj(.data.*.g_memoData))
        . = 0x29a2c;   KEEP(*/memo.cpp.obj(.rodata.names))
        . = 0x29a44;   KEEP(*/memo.cpp.obj(.rodata.*))
        KEEP(*/memo.cpp.obj(.data.palette))
        KEEP(*/system_region_dc.cpp.obj(.data.*.g_systemLanguage))
        KEEP(*/model_clone.cpp.obj(.data.*.g_modelDrawScale))
        KEEP(*/lighting_geometry_dc.cpp.obj(.data.*.g_geometryLightTransform))
        KEEP(*/character_transparency_dc.cpp.obj(.data.*.g_characterSearchMeshSuppressed .data.*.g_searchHandBlend))
        KEEP(*/character_transparency_dc.cpp.obj(
            .data.*.g_motionDrawOverrideFlags .rodata.*.kCharacterTransparencyNodeCallbacks))
        KEEP(*/model_vertex_links_dc.cpp.obj(.rodata.*.mt7WbtrConstraints))
        KEEP(*/model_vertex_links_dc.cpp.obj(.rodata.*.mt7WbtrConstraintTable))
        . = 0x29b10;   KEEP(*/model_clone.cpp.obj(.data.*.g_characterLinkedVerticesEnabled))
        KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.g_characterVertexBlendEnabled))
        . = 0x29b18;   KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.g_characterVertexBlendMode))
        . = 0x29b1c;   KEEP(*/flag_wind_dc.cpp.obj(.rodata.*.windCountCallbacks .rodata.*.windBindCallbacks))
        . = 0x29b5c;   KEEP(*/system_modules_dc.cpp.obj(.rodata.*.systemModuleDefinitions))
        . = 0x29c94;   KEEP(*/ui_legacy_icons.cpp.obj(
            .rodata.moneyOptionLabels .rodata.*.MONEY_DIRECTION_X .rodata.*.MONEY_DIRECTION_Y))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.moneyAmountCurrencyIcons))
        . = 0x29cc4;   KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.MONEY_TEXT_OPTION_FLAGS .rodata.*.MONEY_ANIMATION_MODES))
        . = 0x29cd4;   KEEP(*/motion_copy_dc.cpp.obj(.rodata.*))
        KEEP(*/motion_target_facing_dc.cpp.obj(.rodata.*))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_activeMotionWork))
        KEEP(*/hand_state_dc.cpp.obj(
            .data.*.g_searchHandCharacter .data.*.g_searchHandMotionWork
            .data.*.g_searchHandOverrideEnabled .data.*.g_searchHandChestOverrideEnabled))
        KEEP(*/hand_dc.c.obj(.data.g_searchHandPairedTarget))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.g_searchHandSolveStatus .data.*.g_searchHandPreviousSolveStatus))
        . = 0x29e80;   KEEP(*/hand_dc.c.obj(.rodata.searchHandJointTables .data.g_searchHandDefaultTargetOffset))
        KEEP(*/hand_dc.c.obj(
            .rodata.searchHandJointLimits .data.handDeterminantMinorBuffers
            .data.g_searchHandSingularDeterminant .data.g_searchHandWeakDeterminant))
        KEEP(*/motion_frame.cpp.obj(.data.*.g_ikEnabled))
        KEEP(*/fight_motion.cpp.obj(.rodata.*.motionCommandWidths .rodata.*.motionFrameCommandWidths))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_motionBankCount))
        . = 0x2a080;   KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_registeredMotionBytes .rodata.*.motionControllerIndices))
        . = 0x2a0a8;   KEEP(*/motion_registry_dc.cpp.obj(.rodata.*.motionControllerIndexCount))
        . = 0x2a0ac;   KEEP(*/motion_work_dc.cpp.obj(.data.*.characterMirroredControllerMatrices))
        KEEP(*/motion_character_dc.cpp.obj(.rodata.*.motionAuxiliaryHandPoses .rodata.*.motionArmHandPoses))
        KEEP(*/motion_work_dc.cpp.obj(.data.*.g_motionDrawOverridesEnabled))
        KEEP(*/character.cpp.obj(.data.*))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_motionSnapshotState))
        KEEP(*/motion_character_dc.cpp.obj(.rodata.*))
        KEEP(*/magic_room_generation.cpp.obj(.rodata.*.magicRoomLowerCornerCategories))
        . = 0x2a904;   KEEP(*/magic_room_generation.cpp.obj(
            .rodata.*.magicRoomLowerLeftFallbackCategories .rodata.*.magicRoomUpperCornerCategories))
        . = 0x2a914;   KEEP(*/magic_room_generation.cpp.obj(
            .rodata.*.magicRoomSideWallCategories .rodata.*.magicRoomLowerWallCategories))
        . = 0x2a930;   KEEP(*/magic_room_generation.cpp.obj(.rodata.*.magicRoomInteriorCategories))
        . = 0x2a938;   KEEP(*/magic_room_generation.cpp.obj(.rodata.*.magicRoomGroupedCategories))
        . = 0x2a93c;   KEEP(*/magic_room_generation.cpp.obj(.rodata.*.magicRoomSecondaryCategories))
        . = 0x2a940;   KEEP(*/magic_room_generation.cpp.obj(.rodata.*))
        . = 0x2a944;   KEEP(*/shadow_dc.cpp.obj(.data.*.g_mapShadowVolumes))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowOpacityScale .data.*.g_shadowPointLightMode))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowParameter .data.*.g_characterShadowStrength))
        KEEP(*/texture_dc.cpp.obj(.rodata.*.kDefaultTexturePalette))
        KEEP(*/navigation.cpp.obj(
            .data.*.naviBackgroundTexture .data.*.g_naviTrailTexturePixels .data.*.g_savedNaviMarkerCursor
            .rodata.*.nativeNaviMapCorners))
        KEEP(*/navi_map_data_dc.c.obj(
            .rodata.nativeNaviFloorImages0 .rodata.nativeNaviFloorImages1 .rodata.nativeNaviFloorImages2
            .rodata.nativeNaviFloorImages3 .rodata.nativeNaviFloorImages4 .rodata.nativeNaviFloorImages5
            .rodata.nativeNaviFloorDefinitions))
        KEEP(*/navigation.cpp.obj(.rodata.*.nativeNaviAreaConfigs))
        . = 0x2acc0;   KEEP(*/navigation.cpp.obj(.data.*.naviAreaConfigCount .rodata.*.nativeNaviRetainedMapPairs))
        . = 0x2ad04;   KEEP(*/navigation.cpp.obj(.data.*.naviMarkerButtons))
        KEEP(*/navigation.cpp.obj(
            .data.*.nativeNaviStampPatterns .data.*.naviBackgroundWidthScale
            .data.*.naviBackgroundHeightScale))
        KEEP(*/navigation.cpp.obj(.data.*.naviTiltAngle .data.*.naviFloorLabelSprite))
        KEEP(*/navi_map_data_dc.c.obj(
            .rodata.nativeNaviFolder0 .rodata.nativeNaviFolder1 .rodata.nativeNaviFolder2
            .rodata.nativeNaviFolderCounts .rodata.nativeNaviFolderPages))
        KEEP(*/input_dc.cpp.obj(.rodata.*))
        KEEP(*/input_dc.cpp.obj(.data.*.g_peripheralSnapshotCounter))
        KEEP(*/input_dc.cpp.obj(.data.*.g_previousPeripheralButtons))
        KEEP(*/shadow_dc.cpp.obj(
            .data.*.g_shadowVertexCapacity .data.*.g_shadowClipCapacity .data.*.g_shadowPolygonCapacity))
        KEEP(*/modifier_triangles_dc.cpp.obj(.rodata.*))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.helpIconBlinkFrames))
        KEEP(*/help_icon_dc.cpp.obj(.data.*.helpIconItemPromptFrames))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.helpIconItemEffectFrames .data.*.g_quickIconSavedLoadingFlags))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.angles))
        . = 0x2b098;   KEEP(*/ui_state_dc.cpp.obj(.data.*.helpIconItemEffectState))
        KEEP(*/help_icon_dc.cpp.obj(.data.*.helpDirectionOnFrames .data.*.helpDirectionPhases))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .rodata.*.helpHintIcons .rodata.*.helpButtonPositions .rodata.*.helpButtonHints))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.icons))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.offsets))
        KEEP(*/npc_data_dc.c.obj(
            .data.npcScheduleRecordCount .data.npcScheduleAreaPointCount .data.npcScheduleRouteCount
            .data.npcLoadedArea))
        KEEP(*/npc_data_dc.c.obj(.data.npcWaitBypassActive .data.npcWaitSawLoadFailure))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcColdResetMode))
        KEEP(*/npc_data_dc.c.obj(.data.npcRegistryTask .data.npcPendingRegistryTask))
        KEEP(*/npc_package.cpp.obj(.data.*.npcHumansReady))
        KEEP(*/npc_data_dc.c.obj(.data.npcNewLoadState))
        KEEP(*/npc_package_simulation.cpp.obj(.data.*.npcCurrentTimeSimState))
        KEEP(*/npc_package.cpp.obj(.data.*.npcHumansInUse))
        KEEP(*/npc_data_dc.c.obj(.data.npcDefaultBinaryFilenames .data.npcAreaBinaryFilenames))
        KEEP(*/npc_package.cpp.obj(.data.*.npcHumansAfs))
        KEEP(*/npc_data_dc.c.obj(.data.npcHumanFilename))
        . = 0x2b228;   KEEP(*/npc_package_streaming.cpp.obj(.data.npcFallbackScriptRecord))
        . = 0x2b264;   KEEP(*/npc_package_streaming.cpp.obj(
            .data.*.npcPositionQueryMode .rodata.profilesA .rodata.profilesB .rodata.profilesC
            .rodata.*.npcCameraRemappedMotions))
        KEEP(*/npc_package_schedule.cpp.obj(.rodata.*))
        . = 0x2b2d4;   KEEP(*/npc_package_streaming.cpp.obj(
            .rodata.*.npcMotionRigScales .rodata.*.npcWalkingMotions .rodata.*.npcRunningMotions))
        KEEP(*/npc_package_routes.cpp.obj(.rodata.*.npcStairAscendingMotions))
        KEEP(*/npc_package_streaming.cpp.obj(
            .rodata.npcStairDescendingMotions .rodata.npcStairAlternateMotions
            .rodata.*.npcSpecialMotionTransitions))
        . = 0x2b3c8;   KEEP(*/npc_package_streaming.cpp.obj(.rodata.*.npcSpecialMotionNames .rodata.*.npcNamedSpecialMotions))
        KEEP(*/npc_package_streaming.cpp.obj(.rodata.*.npcSpecialProfileMotions))
        KEEP(*/npc_package_streaming.cpp.obj(.rodata.*.npcSeatedMotions .rodata.*.npcLeaningMotions))
        KEEP(*/npc_package_streaming.cpp.obj(.rodata.*))
        KEEP(*/npc_package_transition.cpp.obj(.rodata.*.npcTransitionMotions))
        KEEP(*/npc_package_transition.cpp.obj(.rodata.*))
        KEEP(*/npc_package_routes.cpp.obj(.rodata.*.npcSplineBasis))
        KEEP(*/npc_package_routes.cpp.obj(.rodata.*))
        KEEP(*/npc_data_dc.c.obj(.data.npcAreaRouteStore))
        KEEP(*/npc_area_route.cpp.obj(.data.*.npcNearestAreaSlot .data.*.npcAreaRouteCount))
        . = 0x2bba8;   KEEP(*/npc_area_route.cpp.obj(.data.*.npcActiveAreaProbe))
        . = 0x2bbac;   KEEP(*/npc_area_route.cpp.obj(.data.*.npcAreaQueueCapacities))
        KEEP(*/map_clip_dc.cpp.obj(.rodata.*))
        KEEP(*/field_depth_dc.cpp.obj(.rodata.*))
        KEEP(*/map_load_dc.cpp.obj(.data.*.savedLightPositions))
        KEEP(*/osage.cpp.obj(
            .data.*.defaultOsagePrimarySpring .data.*.defaultOsageSecondarySpring
            .data.*.defaultOsageParameters .rodata.*.osageNodeKinds))
        . = 0x2e758;   KEEP(*/osage.cpp.obj(.data.*.referenceAngles .rodata.*.collisionBones))
        KEEP(*/osage.cpp.obj(.data.*.osageDefaultCollisionPoints))
        KEEP(*/osage.cpp.obj(.data.*.defaultCollisionMask))
        KEEP(*/arcade_rankings_dc.cpp.obj(.rodata.*.kOutRunDefaultRankings))
        KEEP(*/system_modules_dc.cpp.obj(.rodata.*.kOutRunSessionRankings))
        . = 0x2eafc;   KEEP(*/input_dc.cpp.obj(.data.*.peripheralReceiveBuffers))
        KEEP(*/pause.cpp.obj(.data.*.g_execPauseValue .data.*.debugPauseBlinkFrame))
        . = 0x2eb1c;   KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnCollectionSet))
        . = 0x2eb2c;   KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnCollectionSingle))
        . = 0x2eb34;   KEEP(*/pawn_shop.cpp.obj(.rodata.*.pawnItemSet))
        . = 0x2eb40;   KEEP(*/pawn_shop.cpp.obj(.rodata.*))
        . = 0x2eb48;   KEEP(*/conversation.cpp.obj(.data.*.g_sharedConversationStream))
        KEEP(*/conversation_stream_dc.cpp.obj(
            .data.*.g_audioPartitionCount .data.*.g_streamingAudioInitialized
            .rodata.*.CONVERSATION_CAMERA_REVERB_ATTENUATION))
        KEEP(*/player_state_dc.cpp.obj(.data.*.g_playerRuntimePointer .data.*.g_pendingPlayerPersistentStatePointer))
        KEEP(*/player_collision.cpp.obj(.rodata.*.plymRayForward .rodata.*.plymRayRightEnd .rodata.*.plymRayLeftEnd))
        KEEP(*/player_collision.cpp.obj(.rodata.*.plymRayRightStart .rodata.*.plymRayLeftStart))
        KEEP(*/player_collision.cpp.obj(.rodata.leftProbe .rodata.rightProbe))
        KEEP(*/player_collision.cpp.obj(.rodata.*))
        . = 0x2ec00;
        __dc_arr_preinit_lo = .; KEEP(*(.preinit_array)) __dc_arr_preinit_hi = .;
        __dc_arr_init_lo = .; KEEP(*(.init_array)) __dc_arr_init_hi = .;
        __dc_arr_fini_lo = .; KEEP(*(.fini_array)) __dc_arr_fini_hi = .;
        __dc_arr_ctors_lo = .; KEEP(*(.ctors)) __dc_arr_ctors_hi = .;
        KEEP(*/shadow_dc.cpp.obj(.rodata.*))
        . = 0x30bf0;   KEEP(*/player_input.cpp.obj(.data.*.retainedInputFrames))
        . = 0x30bf4;   KEEP(*/player_input.cpp.obj(.data.*))
        KEEP(*/player_input.cpp.obj(.rodata.*))
        KEEP(*/player_placement.cpp.obj(.rodata.angles))
        . = 0x30c18;   KEEP(*/player_placement.cpp.obj(.data.*))
        KEEP(*/player_movement.cpp.obj(.rodata.*))
        KEEP(*/party_companion.cpp.obj(.data.*.g_pPartyCompanionTransition .data.*.s_partyDoorNames .data.*.g_pProcGenInfos))
        KEEP(*/qron_transition_dc.cpp.obj(.rodata.*.qronStairConnections))
        KEEP(*/qron_transition_dc.cpp.obj(.rodata.*))
        KEEP(*/qron_transition_dc.cpp.obj(.data.*.g_qronSceneChange .data.*.g_qronEntryFloorOverride))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.quickIconResultSounds))
        KEEP(*/debug.cpp.obj(.data.*))
        KEEP(*/system_modules_dc.cpp.obj(.data.*.arcadeGameIndex))
        . = 0x31490;   KEEP(*/save.cpp.obj(.rodata.*.saveGlyphs))
        . = 0x315f4;   KEEP(*/save.cpp.obj(
            .rodata.*.saveScreenHelpFlags .rodata.*.saveScreenWarnings .rodata.*.kSaveTransitionDescriptors
            .rodata.*.kDefaultSaveScreen0Rows .rodata.*.kLoadSaveScreen0Rows
            .rodata.*.kDefaultSaveScreen1Rows .rodata.*.kLoadSaveScreen1Rows
            .rodata.*.kSharedSaveScreen2Rows .rodata.*.kSharedSaveScreen3Rows
            .rodata.*.kSharedSaveScreen4Rows .rodata.*.kSharedSaveScreen5Rows
            .rodata.*.kSharedSaveScreen7Rows .rodata.*.kDefaultSaveScreen6Rows
            .rodata.*.kLoadSaveScreen6Rows))
        . = 0x31a0c;   KEEP(*/save.cpp.obj(.rodata.*))
        KEEP(*/save.cpp.obj(
            .data.*.saveChoiceTop .data.*.saveChoiceGap .data.*.saveChoiceOffsetY .data.*.saveChoiceOffsetX))
        KEEP(*/arcade_rankings_dc.cpp.obj(
            .data.*.g_outRunRankings .data.*.g_afterBurnerRankings .data.*.g_hangOnRankings
            .data.*.g_harrierRankings))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_nativePlayerStats))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*.kScenarioTextOpeningQuote))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*.kScenarioLineStartForbidden[0-6]))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*.kScenarioLineStartForbidden))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*.kAuthorDynamicTags))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.authCommandHandlers .rodata.*.kAuthorAttachmentBones .rodata.*.authorPartNodeIds))
        . = 0x31ce8;   KEEP(*/author_controller_dc.cpp.obj(.rodata.*.kAuthorDynamicHandlers))
        KEEP(*/author_controller_dc.cpp.obj(.rodata.*))
        KEEP(*/author_controller_dc.cpp.obj(.data.fallingLeafTextures))
        KEEP(*/title_sequence_dc.cpp.obj(
            .rodata.*.TITLE_SCENES_DEBUG .rodata.*.TITLE_SCENES_SCENE1
            .rodata.*.TITLE_SCENES_SCENE2 .rodata.*.TITLE_SCENES_SCENE3
            .rodata.*.TITLE_SCENES_SCENE4 .rodata.*.TITLE_SCENES_EVENT1 .rodata.*.TITLE_SCENES_EVENT2
            .rodata.*.TITLE_SCENES_EVENT3 .rodata.*.TITLE_SCENES_MOVIE .rodata.*.TITLE_SCENES_EXTRAS
            .data.*.titleSelectedAct))
        KEEP(*/title_sequence_dc.cpp.obj(.data.*.TITLE_SCENE_GROUPS))
        . = 0x322bc;   KEEP(*/search_state_dc.cpp.obj(.data.*.searchControl))
        KEEP(*/search_state_dc.cpp.obj(.data.*.activeSearchConfig))
        KEEP(*/search_state_dc.cpp.obj(.data.*.g_publishedSearchPosition .data.*.focusObject))
        KEEP(*/search_state_dc.cpp.obj(.data.*.scenarioFollowCharacter))
        KEEP(*/search_state_dc.cpp.obj(.data.*.scenarioFollowGraceFrames))
        KEEP(*/search_state_dc.cpp.obj(
            .data.*.g_searchTemporaryModel .data.*.searchTemporaryAlpha .data.*.searchTemporaryAlphaStep))
        KEEP(*/search_state_dc.cpp.obj(.data.*.lastDirectionInput))
        KEEP(*/search_state_dc.cpp.obj(
            .data.*.lastInputX .data.*.lastInputY .data.*.inputHistoryIndex .data.*.searchExitRequested))
        . = 0x322ec;   KEEP(*/search_state_dc.cpp.obj(.data.*.searchViewLimits))
        . = 0x322fc;   KEEP(*/search_state_dc.cpp.obj(
            .rodata.*.searchSignModelsAK00 .rodata.*.searchSignModelsAR02 .rodata.*.searchSignModelsAR03
            .rodata.*.searchSignModelsWS00 .rodata.*.searchSignModelsWK00 .rodata.*.searchSignModelsWN00
            .rodata.*.searchSignModelsWB00 .rodata.*.searchSignModelsWT00 .rodata.*.searchSignModelsWR00
            .rodata.*.searchSignModelsWE00))
        KEEP(*/search_state_dc.cpp.obj(.rodata.srchTargetNames .rodata.*.searchAnchorOffsets))
        . = 0x32754;   KEEP(*/search_state_dc.cpp.obj(.rodata.*))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.searchCommands))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.searchDialogue .rodata.*.searchChoiceOptions))
        KEEP(*/search_prop_ik.cpp.obj(
            .data.*.searchPropIKIndex .data.*.propSinglePivot .data.*.propPairedPivot
            .data.*.propLookOffset .data.*.propIKBlendStep .rodata.*.searchPropIKLookup))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.propConfigurations .data.*.propPoseCommands))
        KEEP(*/search_state_dc.cpp.obj(.data.*.searchModelRadii))
        KEEP(*/search_prop_ik.cpp.obj(.rodata.*.propRotationAxes))
        . = 0x33e18;   KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowModelCacheCount))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowDistanceFadeWidth))
        KEEP(*/shadow_model_tokens_dc.c.obj(.data.*))
        . = 0x33e3c;   KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepCancelLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSaveLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepSettingsLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepRestLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepActionTextLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepActionTextBits))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.sleepActionScale))
        KEEP(*/sound_program.cpp.obj(.data.*.g_materialSoundBanks .data.*.g_sampleProgramStorage))
        KEEP(*/sound_program.cpp.obj(.data.*.g_samplePrograms .data.*.g_secondarySamplePrograms))
        KEEP(*/sound_table_dc.cpp.obj(.data.*.g_currentSoundMap))
        KEEP(*/sound_program.cpp.obj(.data.*.g_pendingSoundSceneIndex))
        . = 0x33fd0;   KEEP(*/sound_program.cpp.obj(
            .data.*.g_soundMusicCommandEnabled .data.*.g_soundDebugMode .data.*.g_soundDebugSelection
            .data.*.g_soundDebugSecondarySelection .rodata.*.kDefaultSoundBankFadeIn
            .rodata.*.kDefaultSoundBankFadeOut))
        KEEP(*/sound_program.cpp.obj(.rodata.*.kInitialAicaBankAllocations .rodata.*.kEmptyAicaBank))
        KEEP(*/footstep.cpp.obj(.rodata.*.footstepMaterialKeys))
        KEEP(*/footstep.cpp.obj(.rodata.*))
        KEEP(*/sound_program.cpp.obj(.rodata.*))
        KEEP(*/sound_program.cpp.obj(.data.*.soundEnvironmentKeyRows))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakLabels))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakLabelOffsetX .rodata.*.ctrlSpeakLabelOffsetY))
        . = 0x35454;   KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.sleepArrowDepth))
        . = 0x35464;   KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakLabelDepths))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.alternate))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakResizeFrame))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakPulseAngle))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*.ctrlSpeakModeNames))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.textFrameIcons))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.selectorMarkers .data.*.selectorRingIcons))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteBlendModes))
        . = 0x354d4;   KEEP(*/ui_credits.cpp.obj(.data.*.openingStaffRollTask))
        KEEP(*/ui_credits.cpp.obj(.rodata.*.OPENING_STAFF_ROLL_SIDES))
        KEEP(*/ui_credits.cpp.obj(.rodata.*.OPENING_STAFF_ROLL_ITEMS))
        KEEP(*/ui_credits.cpp.obj(.rodata.*.OPENING_STAFF_ROLL_INTERVALS))
        KEEP(*/ui_credits.cpp.obj(.data.*.openingStaffRollCount))
        KEEP(*/ui_credits.cpp.obj(.rodata.*))
        . = 0x35554;   KEEP(*/load_title_draw_dc.cpp.obj(.rodata.*))
        KEEP(*/load_title_data_dc.c.obj(.rodata.*))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadingDrawActive .data.*.g_loadingDrawMode .data.*.g_loadingDotFrame))
        . = 0x35eec;   KEEP(*/load_title.cpp.obj(.data.*.temporaryAreaJumpAuthor .rodata.*.floorTitles))
        KEEP(*/load_title_dc.cpp.obj(.rodata.*.kLoadingSpriteRectangles))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadingSpin .rodata.*.kLoadingSpritePositions))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.selectorInputDirections .rodata.*.selectorDirectionToSlot))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.shortcuts .rodata.*.iconInputSlotClosers))
        KEEP(*/ui_legacy_icons.cpp.obj(.rodata.*))
        KEEP(*/legacy_sprite.cpp.obj(.rodata.*.itemQuantityDigitIcons))
        . = 0x35fd4;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.selectorDateWeekday .data.*.selectorDateDigit .data.*.mainIconDelay))
        KEEP(*/telephone_cord.cpp.obj(
            .data.*.g_telephoneCordReceiverOffsetX .data.*.g_telephoneCordReceiverOffsetY
            .data.*.g_telephoneCordReceiverOffsetZ .data.*.g_telephoneCordBaseOffsetX
            .data.*.g_telephoneCordBaseOffsetY .data.*.g_telephoneCordBaseOffsetZ))
        KEEP(*/pal_display_dc.cpp.obj(.data.*))
        . = 0x361e4;   KEEP(*/title_sprite_data_dc.c.obj(.rodata.*))
        . = 0x3631c;   KEEP(*/texture_dc.cpp.obj(.rodata.*))
        . = 0x36340;   KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarModes .rodata.*.calendarFieldMarkers .rodata.*.calendarWeekdayNames))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*.calendarClockModes))
        KEEP(*/calendar_dc.cpp.obj(.rodata.*))
        KEEP(*/minigame_random.cpp.obj(.data.*))
        KEEP(*/title.cpp.obj(.data.*.logoFlags))
        KEEP(*/title.cpp.obj(.data.*.titleControlTask))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSequence .rodata.*.titleTextureDimensions))
        KEEP(*/title_sprite_dc.cpp.obj(.rodata.*))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSecondaryCallbacks))
        KEEP(*/legacy_sprite.cpp.obj(
            .data.*.legacyClearColourEditComponent .data.*.legacyClearColourEditEntry
            .data.*.legacyClearColourBytes .data.*.titleActiveSaveSelection .data.*.titleSaveBackupListener))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.titleSaveBackupData))
        . = 0x364dc;   KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSaveMapPosition))
        . = 0x364e8;   KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSaveGlyphs))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSaveMapFrames))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSavePanels))
        KEEP(*/title_control_dc.cpp.obj(
            .rodata.*.titleSaveSprites .rodata.*.titleSaveMapPanel .rodata.*.titleSaveDiscLabel
            .rodata.*.titleSaveDiscNumber .rodata.*.titleSaveDateLabel .rodata.*.titleSaveDateSuffix
            .rodata.*.titleSaveSlotHighlight .rodata.*.titleSaveSlotPanel .rodata.*.titleSaveEmptySlot
            .rodata.*.titleSaveSlotLabel .rodata.*.titleSaveSlotNumber .rodata.*.titleSaveClearedSlot))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSaveAreaAliases .rodata.*.titleSaveAreas))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.titleSaveTransitionRules))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleSaveSpriteSheets))
        KEEP(*/title_save_sprite_dc.c.obj(.rodata .rodata.*))
        . = 0x36a54;   KEEP(*/legacy_sprite.cpp.obj(.rodata.*.titleSaveSlotStates))
        KEEP(*/title_warning_dc.cpp.obj(
            .data.*.g_titleMenuSelection .data.*.g_previousTitleMenuSelection .data.*.titleWheelRotation))
        KEEP(*/title_control_dc.cpp.obj(
            .rodata.*.titleMenuHeadingRectangles .rodata.*.titleMenuOrbRectangles
            .rodata.*.titleMenuLabelRectangles))
        KEEP(*/title_control_dc.cpp.obj(
            .data.*.g_titleMovieDiscRequested .data.*.titleMenuDispatch .rodata.captions
            .rodata.*.titleOptionPanelRectangles .rodata.*.titleOptionLabelRectangles))
        . = 0x36c28;   KEEP(*/title_control_dc.cpp.obj(
            .rodata.*.titleOptionLabels .rodata.*.titleOptionLimits .rodata.*.titleOptionDialogueInfo
            .rodata.*.titleOptionItemInfo))
        . = 0x36c52;   KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleOptionValueLabels))
        . = 0x36c60;   KEEP(*/title_control_dc.cpp.obj(
            .rodata.optionRectangleSets .rodata.*.titleOptionArrowPositions
            .rodata.*.titleOptionChoiceStyles .rodata.*.titleOptionDialogueLabels))
        KEEP(*/title_control_dc.cpp.obj(
            .data.*.titleWarningTask .data.*.titleWarningLogos .rodata.*.titleWarningDecorationRectangles
            .rodata.*.titleWarningLogoY))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleWarningSelections))
        KEEP(*/title_control_dc.cpp.obj(.rodata.*.titleCommonTempRectangles))
        KEEP(*/tree.cpp.obj(
            .data.*.treeSpeedXBase .data.*.treeSpeedZBase .data.*.treeAmplitudeXBase
            .data.*.treeAmplitudeZBase .data.*.treeSwayXPercent))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.g_cameraMathWork))
        KEEP(*/fight_collision.cpp.obj(.data.durationScale))
        KEEP(*/fight_motion.cpp.obj(.data.*.g_fightKnockbackMaterialBlend))
        . = 0x36e08;   KEEP(*/fight_motion.cpp.obj(.data.*.fightKnockbackDefaultBlend))
        . = 0x36e0c;   KEEP(*/fight_collision.cpp.obj(.rodata.*.vfclContactMasks .rodata.*.vfclContactAnimations))
        . = 0x36e84;   KEEP(*/fight_stage.cpp.obj(.rodata.*.fightMoveCategoryMasks))
        KEEP(*/fight_collision.cpp.obj(.rodata.*.hitProfiles))
        KEEP(*/fight_collision.cpp.obj(.data.*.bodyShapes))
        . = 0x370f0;   KEEP(*/fight_collision.cpp.obj(.rodata.*.togyuBodyShapes))
        . = 0x371cc;   KEEP(*/fight_collision.cpp.obj(.data.*.pushShapes))
        . = 0x3721c;   KEEP(*/fight_collision.cpp.obj(.rodata.*.togyuPushShapes))
        . = 0x3726c;   KEEP(*/fight_collision.cpp.obj(.rodata.alternatives))
        KEEP(*/fight_collision.cpp.obj(.rodata.primarySlots .rodata.secondarySlots))
        KEEP(*/fight_reaction.cpp.obj(
            .rodata.*.reactionCallbacks .rodata.*.fightInputMap .rodata.*.fightSecondaryInputMap))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.vmCameraAngles))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.aiBehaviours))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.aiDefaultCommands))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.nearbyChoices .rodata.*.retreatChoices))
        . = 0x3786c;   KEEP(*/fight_reaction.cpp.obj(.rodata.defaultProgram))
        . = 0x37870;   KEEP(*/fight_reaction.cpp.obj(.rodata.*.guardChoices))
        . = ALIGN(4);  KEEP(*/fight_reaction.cpp.obj(.rodata.trainingProgram))
        . = 0x37878;   KEEP(*/fight_motion.cpp.obj(.rodata.*.guardImpactMultipliers))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.hitChoices))
        . = 0x378c0;   KEEP(*/fight_reaction.cpp.obj(.data.commands))
        . = 0x378c4;   KEEP(*/fight_stage.cpp.obj(
            .rodata.*.fightChestBasis .rodata.*.fightRightFootBasis .rodata.*.fightLeftFootBasis))
        KEEP(*/fight_stage.cpp.obj(.rodata.closeIndices .rodata.farIndices .rodata.weakIndices .rodata.indices))
        KEEP(*/fight_dialogue.cpp.obj(.data.*.instructionProgramResult .data.*.instructionPoseResult))
        . = 0x37928;   KEEP(*/fight_instructions_dc.c.obj(.data))
        KEEP(*/fight_style_names_dc.c.obj(.data.*))
        KEEP(*/fight_main.cpp.obj(.data.passes))
        KEEP(*/fight_motion.cpp.obj(.data.*.g_fightFloorExtent))
        KEEP(*/fight_main.cpp.obj(.data.*.g_fightReflectorFadeSteps))
        . = 0x37c90;   KEEP(*/fight_main.cpp.obj(.data.*.g_fightReflectorTarget))
        KEEP(*/fight_stage.cpp.obj(.rodata.*.fightSmokeColours))
        . = 0x37d50;   KEEP(*/fight_stage.cpp.obj(.rodata.*.fightSmokeProfiles .rodata.*.fightSmokePaletteIndices))
        . = 0x37e00;   KEEP(*/fight_main.cpp.obj(.data.*.g_fightCombatCounterSnapshot))
        KEEP(*/fight.cpp.obj(.data.*.g_hasColouredText))
        . = 0x37e08;   KEEP(*/fight_motion.cpp.obj(.data.*.fightTimerOverrides))
        . = 0x37e10;   KEEP(*/fight_motion.cpp.obj(.data.*.fightTimerColourMode))
        . = 0x37e14;   KEEP(*/fight_motion.cpp.obj(.rodata.*.fightTimerDivisors .rodata.*.fightTimerPlaces))
        KEEP(*/fight_main.cpp.obj(.rodata.*))
        KEEP(*/fight_main.cpp.obj(.data.*.fightGaugeCapFull .data.*.fightGaugeColourMode .data.*.fightGaugeSplitMode))
        . = 0x37e84;   KEEP(*/fight_main.cpp.obj(.data.*.fightGaugeOpponentColours))
        . = 0x37e8c;   KEEP(*/fight_stage.cpp.obj(.rodata.*.stageObjectDefaults))
        KEEP(*/battle_qte.cpp.obj(.data.*.command .rodata.*.battleQteIconMasks))
        . = 0x37fec;   KEEP(*/battle_qte.cpp.obj(.rodata.directions))
        KEEP(*/battle_qte.cpp.obj(.data.*.battleQteTask .rodata.*.battleQteCommandMasks))
        KEEP(*/battle_qte.cpp.obj(.rodata.*))
        KEEP(*/fight_motion.cpp.obj(.data.*.g_fightHpRegenerationRate .data.*.g_fightHpRegenerationGuardScale))
        KEEP(*/fight_motion.cpp.obj(.data.*.g_fightHpRegenerationMinimum))
        KEEP(*/fight_stage.cpp.obj(.rodata.cooldownGroundTargetHeights))
        KEEP(*/fight_stage.cpp.obj(.rodata.*))
        KEEP(*/fight_motion.cpp.obj(.data.windows .rodata.*.floorReactions .rodata.*.floorEdgeSwaps))
        KEEP(*/fight_motion.cpp.obj(.rodata.hitReactionAnimations))
        . = 0x3819c;   KEEP(*/fight_action.cpp.obj(.data.*.reactionHoldContactRate))
        KEEP(*/fight_action.cpp.obj(
            .rodata.*.guardHoldKnockbackScale .rodata.*.guardHoldSlideScale
            .rodata.*.landingHoldContactScale .rodata.*.landingHoldKnockbackScale
            .rodata.*.landingHoldSlideScale))
        KEEP(*/fight_motion.cpp.obj(
            .rodata.*.mirroredMoveIds .rodata.*.fightMarkerHandlers .rodata.*.fightFrameCallbacks))
        KEEP(*/fight_action.cpp.obj(.rodata.*.actionCallbacks))
        KEEP(*/fight_reaction.cpp.obj(.rodata.*.cameraSectors))
        KEEP(*/fight_action.cpp.obj(.rodata.turns))
        . = 0x3848c;   KEEP(*/fight_action.cpp.obj(.rodata.*))
        KEEP(*/fight_motion.cpp.obj(.rodata.*.fightEventVoiceBank*))
        KEEP(*/fight_motion.cpp.obj(.rodata.*))
        KEEP(*/fight_collision.cpp.obj(.data.vfEnvAudioParameterSounds))
        KEEP(*/fight_dialogue.cpp.obj(.data.*.dialogueCameras))
        KEEP(*/fight_dialogue_data_dc.c.obj(.data.*))
        KEEP(*/fight_dialogue.cpp.obj(.rodata.*.dialogueBanks))
        KEEP(*/battle_qte_sprites.cpp.obj(.data.*.battleQteSpriteDimensions .data.*.battleQteSpriteColours))
        KEEP(*/fight_reaction.cpp.obj(.rodata.starts))
        . = ALIGN(4);  KEEP(*/shadow_dc.cpp.obj(.data.*.g_mazeSettings .data.*.g_mazeRetainedSetting))
        . = 0x398f8;   KEEP(*/conversation.cpp.obj(.data.*.g_conversationTaskData .data.*.g_conversationSubtitleDestroyFrames))
        KEEP(*/conversation_callbacks_dc.cpp.obj(.rodata.*))
        KEEP(*/conversation_stream_dc.cpp.obj(.data.*.g_sceneMusicBanks .data.*.g_sceneMusicPartitionInfo))
        KEEP(*/warning.cpp.obj(.rodata.*))
        . = 0x39958;   KEEP(*/warning_messages_dc.c.obj(.data.*))
        . = 0x39a98;   KEEP(*/moves_scroll.cpp.obj(.rodata.categories))
        . = 0x39aa8;   KEEP(*/moves_scroll.cpp.obj(.data.*.moveProficiencyTables .data.*.moveTrainingGainTables))
        KEEP(*/extra_telop_data_dc.c.obj(.data.*))
        KEEP(*/extra_telop.cpp.obj(
            .data.*.g_extraTelopTask .data.*.g_extraTelopDisplayedText .data.*.extraTelopFiveGlyphPositions))
        . = 0x39ba0;   KEEP(*/moves_scroll.cpp.obj(.data.*.inheritedMoveCounts))
        . = 0x39ba4;   KEEP(*/moves_scroll.cpp.obj(.data.*.initialMoveProficiency1))
        . = 0x39bb8;   KEEP(*/moves_scroll.cpp.obj(.data.*.initialMoveProficiency2))
        . = 0x39bcc;   KEEP(*/moves_scroll.cpp.obj(.data.*.initialMoveProficiency3))
        . = 0x39bdc;   KEEP(*/moves_scroll_data_dc.c.obj(.data))
        . = 0x3a550;   KEEP(*/moves_scroll.cpp.obj(.rodata.*))
        . = 0x3a62c;   KEEP(*/moves_scroll.cpp.obj(.data.*.initialMoveProficiencies .data.*.moveDefinitionCounts .data.*.moveNames))
        KEEP(*/moves_scroll.cpp.obj(
            .data.*.wazamakiGroupCommands .data.*.moveDescriptions .data.*.moveRecords .data.*.moveStatistics))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiPreviewMotionYaw))
        . = 0x3a694;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiGroups))
        KEEP(*/weather_execution_dc.cpp.obj(
            .data.*.weatherDefaultTables .data.*.g_sceneWeatherData .data.*.g_sceneWeatherTables
            .rodata.*.planetRotationDays))
        KEEP(*/weather_air_dc.cpp.obj(.rodata.*))
        KEEP(*/weather_light_dc.cpp.obj(.rodata.*))
        KEEP(*/weather_group_dc.cpp.obj(
            .data.*.weatherRainPressureHigh .data.*.weatherRainPressureLow
            .rodata.*.weatherSnowPressureHigh .rodata.*.weatherSnowPressureLow
            .rodata.*.weatherRippleDefaults))
        KEEP(*/weather_fixc_dc.cpp.obj(.rodata.*))
        KEEP(*/weather_timeline_dc.cpp.obj(
            .rodata.*.weatherMonthDays1 .rodata.*.weatherMonthDays2 .rodata.*.weatherMonthDays3))
        KEEP(*/weather_timeline_dc.cpp.obj(.rodata.*.weatherMonths))
        KEEP(*/weather_timeline_dc.cpp.obj(.rodata.*.weatherYears))
        KEEP(*/weather_timeline_dc.cpp.obj(.rodata.*.auxiliaryTimeline .data.*.g_weatherShouldUpdateDay))
        KEEP(*/weather_wind_dc.cpp.obj(.rodata.*.windDirectionWeights))
        KEEP(*/window_dc.cpp.obj(.rodata.*.windowHalfwidthKana))
        . = 0x3ab94;   KEEP(*/window_dc.cpp.obj(.rodata.*))
        . = ALIGN(4);  KEEP(*/effect_fft.cpp.obj(.rodata))
        . = ALIGN(4);  KEEP(*/effect_fft.cpp.obj(.rodata.*))
        KEEP(*/particle_parameters.cpp.obj(.rodata.*))
        KEEP(*/particle_simulation.cpp.obj(.rodata.*.kDefaultCompactParticle))
        KEEP(*/particle_simulation.cpp.obj(.rodata.*.kDefaultParticle .rodata.*.kInterpolatedCompactParticle))
        KEEP(*/particle_simulation.cpp.obj(.rodata.*))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.rodata.*.kFftPhaseModes))
        KEEP(*/particle_fft.cpp.obj(.rodata.*.kFftInverse8Scale))
        KEEP(*/platform/dc/particle_effects.cpp.obj(.rodata.*))
        KEEP(*/particle_fft.cpp.obj(.rodata.*))
        KEEP(*/motion_work_dc.cpp.obj(
            .data.*.g_motionConstData .rodata.*.motionRigNames .rodata.*.motionRigDefaultRecords))
        . = 0x3b2e8;   KEEP(*/motion_work_dc.cpp.obj(.rodata.*.motionRigDimensionTable))
        KEEP(*/motion_rig.cpp.obj(.data.*.motionRigVersion .data.*.g_motionRigVersion))
        . = 0x3b488;   KEEP(*/motion_rig.cpp.obj(.data.*.motionOverrideIndex))
        . = 0x3b48c;   KEEP(*/motion_rig.cpp.obj(.data.*.g_motionOverrideBlendTime))
        KEEP(*/motion_rig.cpp.obj(
            .data.*.g_customMotionOverride .data.*.g_motionGaitSplitFraction
            .data.*.g_motionGaitLeadLimitFraction))
        KEEP(*/motion_work_dc.cpp.obj(.rodata.*.motionRigDefaults))
        KEEP(*/motion_work_dc.cpp.obj(.data.*.g_motionRigError))
        . = 0x3c6f8;   KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7AmbientIntensity))
        . = 0x3c700;   KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7SingleLightDirection .data.*.g_mt7ViewDirection))
        . = 0x3c720;   KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7ViewAxis))
        . = 0x3c730;   KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7DiffuseChannels .data.*.g_mt7SpecularChannels))
        KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7ReflectedWorldDirection))
        . = 0x3c760;   KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7ReflectedModelDirection .data.*.g_mt7ReflectedDirection))
        KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7VertexColourCallback))
        KEEP(*/texture_cache_dc.cpp.obj(
            .data.*.g_vertexPacketSizes .data.*.g_textureCacheIndexCount .data.*.g_textureCacheMaskWords
            .data.*.g_textureSourceCallback))
        KEEP(*/palette_dc.cpp.obj(.data.*.g_paletteDisabled))
        . = 0x3c7cc;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7PALHeightRatio))
        . = 0x3c7d0;  KEEP(*/mt7_prepare.cpp.obj(.data.*.g_userClipMode))
        . = 0x3c7d4;  KEEP(*/nj_globals.cpp.obj(.data.*.g_backgroundPlaneColours))
        . = 0x3c7e0;  KEEP(*/nj_globals.cpp.obj(.data.*.g_timerPrescalerMicroseconds))
        . = 0x3c7f4;
        KEEP(*/sdk.cpp.obj(.data.*.g_randomSeed))
        . = 0x3c7f8;   KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenPrintOrientation))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenPrintDepth))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenFontPixels))
        . = 0x3c808;   KEEP(*/sdk.cpp.obj(.data.*.g_retainedMatrixBase .data.*.g_retainedMatrixFlagBase))
        . = 0x3c810;   KEEP(*/sdk.cpp.obj(.data.*.g_enabledLightMask .data.*.g_lightProcessingEnabled .rodata.*.kDefaultLightRecord))
        KEEP(*/sdk.cpp.obj(.rodata.*.kLightViewDirection))
        KEEP(*/sdk.cpp.obj(.rodata.*.kSuspendedLightColour .rodata.*.kIdentityMatrix))
        KEEP(*/mt7_projection.cpp.obj(
            .data.*.g_mt7HorizontalClipCoefficient .data.*.g_mt7VerticalClipCoefficient
            .data.*.g_mt7ProjectionExtent))
        KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ProjectionOffsetX .data.*.g_mt7ProjectionOffsetY))
        KEEP(*/matrix_stack.cpp.obj(
            .data.*.g_projectionViewportWidth .data.*.g_projectionViewportHeight
            .data.*.g_projectionViewportOriginX))
        KEEP(*/matrix_stack.cpp.obj(.data.*.g_projectionViewportOriginY))
        KEEP(*/aica_driver_dc.c.obj(.data.g_libsndVersion))
        KEEP(*/gd_core.c.obj(.data.gdg_fs_work))
        KEEP(*/gd_core.c.obj(.data.gdSyncHandler))
        KEEP(*/gd_core.c.obj(.data.gdDmaHandler))
        KEEP(*/gd_api.c.obj(.data.gdg_fs_lif))
        KEEP(*/kdapi.c.obj(.data.kdgBuild))
        KEEP(*/mpapi.c.obj(.data.mpdrvDebugOutput))
        KEEP(*/mpdrv.c.obj(.data.mpdrvConnectorDirections))
        KEEP(*/sycfg.c.obj(.data.*))
        KEEP(*/sycache.c.obj(.data.*))
        KEEP(*/syg2.c.obj(.data.sygG2WrkPtr))
        KEEP(*/sybtcfg.c.obj(.data.*))
        KEEP(*/syhw.c.obj(.data.*))
        . = 0x3c990;   KEEP(*/vmsapi.c.obj(.data.buVersion))
        KEEP(*/vmsapi.c.obj(.data.buInitializeFlag))
        KEEP(*/vmsapi.c.obj(.data._vmsfs_dbg_out))
        KEEP(*/vmsapi.c.obj(.data.buCapsFats .data.buCapsDirs .data.buProgMaxTbl))   KEEP(*/backup.c.obj(.data))
        KEEP(*/flash.c.obj(.data.fm))
        KEEP(*/syextchk.c.obj(.data.*))
        . = 0x3cb80;   KEEP(*/syint.c.obj(.data.syIntStack))
        . = 0x3cb88;   KEEP(*/syint.c.obj(.data.*))
        KEEP(*/syg2.c.obj(.data.sygG2Build))
        KEEP(*/vmsread.c.obj(.data.*))
        KEEP(*/syg2.c.obj(.data.sygG2DmaProtect))
        . = 0x3cb98;  KEEP(*/kmsurfac.c.obj(.data.kmiSurfaceReserved .data.kmiCurrentFrameBuffer .data.kmiRenderDirectFlag .data.kmiDummyOpaque))
        KEEP(*/kmframe.c.obj(.data.kmiFrameBufferIndex))
        KEEP(*/kmvertex.c.obj(.data.kmiShadowModeDisabled .data.kmiGlobalNum .data.kmiGlobalWork .rodata.kmiGlobalFormatTable))
        . = 0x3cd70;  KEEP(*/kmvtxlst.c.obj(.data.kmiDummyParameter .data.kmiDummyVertex))
        . = 0x3cdd0;  KEEP(*/kmvtxbuf.c.obj(.data.kmiSysConfigFlag .data.kmiTABufferMode))
        . = ALIGN(4);
        KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_lastLoadedTexturePixels))
        KEEP(*/internal.c.obj(.data))
        KEEP(*/fballoc.c.obj(.data))
        KEEP(*/platform/dc/interupt.c.obj(.data.kmiSoftwareField))
        KEEP(*/bgplane_init.c.obj(.data.kmiBackGroundPlaneFuncs))
        . = ALIGN(4);
        . = 0x3d0f0;   KEEP(*/platform/dc/tactrl.c.obj(.data.kmiObjectListSize))
        KEEP(*/tactrl_region.c.obj(.data.kmiSharePunchThrough))
        KEEP(*/polygon_dc.cpp.obj(.data.*.polygonContextPresets))
        KEEP(*/s_lib_ver.c.obj(.data))
    }

    .bss 0x8c261980 : SUBALIGN(1)
    {
        KEEP(*/sdk.cpp.obj(.data.*.g_paletteShadow))
        KEEP(*/adx_fini.obj(BSG))
        KEEP(*/adx_fs.S.obj(.bss.*))
        KEEP(*/adx_sjd.obj.elf(BSG))
        KEEP(*/adx_stm.S.obj(.bss.*))
        KEEP(*/adx_tlk.S.obj(.bss.*))
        KEEP(*/adx_tlk2.S.obj(.bss.*))
        KEEP(*/adx_tsvr.S.obj(.bss.*))
        KEEP(*/gdci.obj(BSG))
        . = 0x5e80;    KEEP(*/lsc_err.obj(BSG))
        KEEP(*/lsc_ini.obj(BSG))
        KEEP(*/lsc_svr.obj(BSG))
        KEEP(*/mw_rna.S.obj(.bss.*))
        KEEP(*/mw_rnaer.obj(BSG))
        KEEP(*/mw_sdnm.S.obj(.bss.*))
        KEEP(*/sg_cvfs.obj(BSG))
        . = 0xa5e4;    KEEP(*/sj_mem.obj.elf(BSG))
        KEEP(*/sj_rbf.obj.elf(BSG))
        KEEP(*/sj_uni.obj.elf(BSG))
        KEEP(*/adx_amp.obj.elf(BSG))
        KEEP(*/adx_bsc.obj.elf(BSG))
        KEEP(*/adx_errs.obj(BSG))
        KEEP(*/adx_xpnd.obj.elf(BSG))
        KEEP(*/ahx_dec.S.obj(.bss.*))
        KEEP(*/character_transform_dc.cpp.obj(.data.*))
        KEEP(*/hlib.cpp.obj(
            .data.*.NextTask .data.*.taskStorage .data.*.moduleTaskQueue .data.*.taskQueuePause
            .data.*.postUpdateCount))
        KEEP(*/hlib.cpp.obj(.data.*.postUpdateTasks))
        KEEP(*/hlib.cpp.obj(.data.*.postUpdateData))
        . = 0x173e0;   KEEP(*/advice.cpp.obj(.data.*.adviceCurrentColour))
        KEEP(*/advice.cpp.obj(.data.*.adviceTargetColour))
        . = 0x17400;   KEEP(*/advice.cpp.obj(.data.*.adviceText))
        KEEP(*/advice.cpp.obj(.data.*.adviceMode .data.*.advicePhase))
        KEEP(*/advice.cpp.obj(.data.*.adviceRetireFrames .data.*.adviceCurrentMessage
            .data.*.adviceLine .data.*.adviceLineCursor .data.*.adviceTextureRow))
        . = 0x1870c;   KEEP(*/advice.cpp.obj(.data.*))
        KEEP(*/air_state_dc.cpp.obj(.data.*.g_airDrawState))
        KEEP(*/air_state_dc.cpp.obj(.data.*.g_airCloudLayers .data.*.g_airDomeLayers))
        KEEP(*/air_state_dc.cpp.obj(.data.*))
        KEEP(*/scene_text_heap.cpp.obj(.data.*))
        KEEP(*/area_jump_geometry_dc.cpp.obj(.data.*.g_areaJumpState))
        KEEP(*/area_jump_geometry_dc.cpp.obj(
            .data.*.g_activeAreaJumpEntry .data.*.g_currentAreaJumpSchedule
            .data.*.g_initialAreaJumpSchedule))
        KEEP(*/area_jump_geometry_dc.cpp.obj(.data.*))
        KEEP(*/save.cpp.obj(.data.*.g_backupResults))
        KEEP(*/save.cpp.obj(
            .data.*.g_retainedSaveSelection .data.*.g_loadedSaveGameFlags
            .data.*.g_loadedCompletedGameCount))
        KEEP(*/backup_metadata_dc.cpp.obj(.data.*.g_cachedBackupSlots))
        KEEP(*/save.cpp.obj(.data.*.g_hotplugTask))
        KEEP(*/button_mediation_dc.cpp.obj(
            .data.*.g_buttonMediationStorage .data.*.g_doublePressRequested .data.*.g_doublePressResult))
        KEEP(*/button_mediation_dc.cpp.obj(.data.*))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.fightCameraLinkedKind))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.cameraMotionMode))
        KEEP(*/camera_state_dc.cpp.obj(.data.*.g_combatCameraFlags))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.cameraMotionPatternSet .data.*.fightCameraEye .data.*.fightCameraDesiredEye))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightCameraTarget .data.*.fightCameraDesiredTarget .data.*.fightCameraOffset
            .data.*.fightCameraGoalOffset))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightCameraEyeDirection .data.*.fightCameraTargetDirection
            .data.*.fightCameraCurrentSpeed .data.*.fightCameraHeightOffset))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightCameraFocusFrames .data.*.fightCameraSpeedDown .data.*.fightCameraSpeedUp
            .data.*.fightCameraGoalLift .data.*.fightCameraRayHit .data.*.fightCameraSide
            .data.*.fightCameraLinkedSide .data.*.fightCameraLinkedFrames
            .data.*.fightCameraHasIntersectionTest .data.*.fightCameraLinkedCharacter
            .data.*.fightCameraLinkedActor .data.*.fightCameraDistanceSetting
            .data.*.fightCameraHeightSetting))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.cameraMotionDistance .data.*.cameraMotionDoubleDistance
            .data.*.cameraMotionDistanceSquared .data.*.cameraMotionDoubleDistanceSquared
            .data.*.cameraMotionSecondaryDistance .data.*.cameraMotionSecondaryDoubleDistance
            .data.*.fightCameraVelocity .data.*.fightCameraPattern))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*.fightMotionCameraTarget .data.*.fightMotionCameraUpdateState))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightMotionCameraSavedEye .data.*.fightMotionCameraSavedTarget
            .data.*.fightMotionCameraWaypoints))
        KEEP(*/camera_conversation_dc.cpp.obj(
            .data.*.fightMotionCameraSegmentTarget .data.*.fightMotionCameraWaypointCount
            .data.*.fightMotionCameraWaypointIndex .data.*.fightMotionCameraState
            .data.*.fightMotionCameraTime .data.*.fightMotionCameraPreviousPerspective
            .data.*.fightMotionCameraInitializeEye .data.*.g_conversationCamera .data.*.g_searchCameraState
            .data.*.g_searchCameraFov .data.*.g_searchCameraZoomFov .data.*.g_searchCameraZoomScale
            .data.*.g_searchCameraYaw .data.*.g_searchCameraPitch))
        KEEP(*/camera_sequence_dc.cpp.obj(.data.*))
        KEEP(*/camera_state_dc.cpp.obj(.data.*.g_cameraStorage))
        KEEP(*/camera_state_dc.cpp.obj(.data.*.g_cameraCachedPresets))
        . = 0x1cce0;   KEEP(*/character_dc.cpp.obj(.data.*.characterClipPointCount))
        KEEP(*/shadow_range.cpp.obj(.data.*))
        KEEP(*/character_dc.cpp.obj(.data.*.characterLightAuthorOverride))
        KEEP(*/character_dc.cpp.obj(.data.*.mapAllowsAuthorSpawn))
        KEEP(*/character_dc.cpp.obj(
            .data.*.characterLightMode .data.*.characterGlobalLighting .data.*.characterAmbientLighting
            .data.*.characterLightRoot))
        KEEP(*/date_time.cpp.obj(.data.*.g_timeHudPosition))
        KEEP(*/date_time.cpp.obj(.data.*.handWatch .data.*.g_timeWatchSprites .data.*.g_clockAndCompassSuppressed))
        . = 0x1ce00;    KEEP(*/date_time.cpp.obj(.data.*))
        KEEP(*/character_control.cpp.obj(.data.*))
        . = 0x1ce78;   KEEP(*/character_control.cpp.obj(.bss))
        . = 0x1d080;    KEEP(*/field_collision.cpp.obj(.data.*.g_currentFieldPart))
        . = 0x1d088;    KEEP(*/field_collision.cpp.obj(.data.*.g_fieldParts .data.*.g_fieldPartCount .data.*.g_fieldGridCells))
        KEEP(*/field_collision.cpp.obj(.data.*.g_currentFieldPlane))
        KEEP(*/field_collision.cpp.obj(
            .data.*.g_fieldDataFlags .data.*.g_fieldDataClearFlags .data.*.g_fieldDataMaskFlags
            .data.*.g_fieldDataExcludeFlags))
        KEEP(*/field_collision.cpp.obj(.data.*.g_fieldRayUsesGrid))
        KEEP(*/field_collision.cpp.obj(.data.*.g_fieldIntersection))
        . = 0x1d724;   KEEP(*/field_depth_dc.cpp.obj(.data.*.g_mapFieldDepthSlots .data.*.fieldDepthPointCount))
        KEEP(*/field_depth_dc.cpp.obj(.data.*.fieldDepthTransform .data.*.fieldDepthModelTransform))
        KEEP(*/navigation_map.cpp.obj(
            .data.*.navigationMapLoaded .data.*.navigationMapLayer .data.*.navigationMarkerLayer
            .data.*.navigationMapPacket .data.*.navigationMarkerPacket))
        KEEP(*/navigation_map.cpp.obj(.data.*))
        KEEP(*/legacy_hud_text.cpp.obj(.data.*))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorAuthorName))
        . = 0x1de18;
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_doorDataCursor))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorMapCallbacks))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_doorData))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_doorTableData .data.*.g_doorTableCursor))
        KEEP(*/door_state_dc.cpp.obj(.data.*.g_doorRuntimeState .data.*.g_doorDestination .data.*.g_doorCachedSceneId))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorCurrentStream))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorNumberModels))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorEntryFrames .data.*.g_doorEntryAction .data.*.g_doorEntryMotion))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorEntryState .data.*.g_doorEntryWait))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorAnswerPosition .data.*.g_doorAnswerRotation))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorAnswerMotion .data.*.g_doorAnswerDoorMotion .data.*.g_doorAnswerFrame))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorAnswerSide))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorAnswerDialogue .data.*.g_doorCrossingSubject .data.*.g_doorPreviousCrossingZ
            .data.*.g_doorCrossingZ))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorNearbyCharacterCount .data.*.g_doorAutomaticOpeningAllowed
            .data.*.g_doorAutomaticExitSide .data.*.g_doorAutomaticTransform))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorCrossingControlCaptured .data.*.g_doorSavedAreaJumpAllowed
            .data.*.g_doorSavedCameraContext .data.*.g_doorSavedNpcLoadState
            .data.*.g_doorAnswerDoorSounded))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorAnswerConversation .data.*.doorLightingReaderMask .data.*.doorAuthorCameraState
            .data.*.doorAuthorCameraPosition))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_dropEmitterSlots .data.*.dropParticlePosition))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.dropParticleLocalPosition .data.*.dropParticles0))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.dropParticles1 .data.*.dropParticles2))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.dropParticles3 .data.*.dropParticles4 .data.*.dropLightIndices .data.*.dropLightEnabled
            .data.*.dropLightKinds .data.*.dropLightPositions .data.*.dropLightDirections
            .data.*.dropLightRanges .data.*.dropLightConeCosines .data.*.g_smokeTextures))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_fireEffects .data.*.g_fireFftOwners .data.*.g_smokeExpansion0
            .data.*.g_smokeFadeFactor0))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_smokeInitialScale0 .data.*.g_stationarySmokeAlpha .data.*.g_smokeExpansion2
            .data.*.g_smokeFadeFactor2))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_smokeInitialScale2 .data.*.g_smokeExpansion3 .data.*.g_smokeFadeFactor3))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_smokeInitialScale3 .data.*.g_smokeRadialVelocity3))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_smokeRadialDecay3 .data.*.g_smokeAlphaStep3 .data.*.g_smokeOpacityScale3))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_smokeExpansion4 .data.*.g_smokeFadeFactor4))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_smokeInitialScale4 .data.*.g_smokeRadialVelocity4 .data.*.g_smokeRadialDecay4
            .data.*.g_smokeAlphaStep4 .data.*.g_smokeOpacityScale4))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_splashEffects .data.*.g_splashTemporaryPixels))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_reservedParticleEffects .data.*.g_fallingEffects .data.*.fallingParticleFloor
            .data.*.shipSprayNodes .data.*.shipSprayPixels .data.*.shipSprayFftSlot .data.*.shipSprayGrowth))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.fallingParticleOrigins))
        KEEP(*/hiki_model.cpp.obj(.data.*.g_effectDiffuseMask))
        KEEP(*/platform/dc/terrain_channel.cpp.obj(.data.*.g_terrainChannels))
        KEEP(*/hiki_model.cpp.obj(.data.*.g_hikiWaveVertices))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_shipSprayParameters .data.*.g_shipSprayColour))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_shipSprayPosition .data.*.g_shipSprayLocalPosition .data.*.g_shipSprayYaw))
        KEEP(*/hiki_model.cpp.obj(.data.*.g_hikiOpacity))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_shipSprayFadeRate))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_hikiTextureIndex .data.*.g_hikiAllocation0 .data.*.g_hikiScrollU .data.*.g_hikiScrollV))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_hikiRetainedView))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_hikiAllocation1 .data.*.hikiSegmentOrigin .data.*.hikiSegmentOffset
            .data.*.hikiSegmentYaw .data.*.hikiSegmentCount .data.*.hikiSegmentSpacing))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_hikiTask))
        . = 0x20cc0;   KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_dakuSpraySlots .data.*.g_dakuSprayPositions .data.*.g_dakuSprayColours
            .data.*.g_dakuSpraySizes))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_particleControllerTask .data.*.g_particleControllerRequests))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_particleEffectSlots))
        KEEP(*/s2/particle_effects.cpp.obj(
            .data.*.g_smokeEffectSlots .data.*.g_fireEffectSlots .data.*.g_particleEffectsSuspended
            .data.*.g_particleEmitterReferences))
        KEEP(*/elevator.cpp.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(
            .data.*.floatingSurfaceOrigin))
        KEEP(*/shadow_dc.cpp.obj(.data.*.floatingSurfaceNodeCount))
        . = 0x21310;   KEEP(*/shadow_dc.cpp.obj(.data.*.floatingSurfacePreviousAngles))
        . = 0x21388;   KEEP(*/fight_dialogue.cpp.obj(.data.*.g_fightInstructionConfiguration))
        KEEP(*/event_overlay.cpp.obj(.data.*.areaEventEntryTask .data.*.startupFadeTask))
        KEEP(*/event_overlay.cpp.obj(.bss))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionButtonSprite .data.*.g_easyOptionState))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionLabelTextures))
        . = 0x21400;   KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionPosition))
        . = 0x2141c;    KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionTextSprite))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionDescriptionTextures))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.easyOptionPadControls))
        KEEP(*/easy_option_state_dc.cpp.obj(
            .data.*.easyOptionDraft .data.*.easyOptionPulse .data.*.easyOptionPulseStep))
        KEEP(*/easy_option_state_dc.cpp.obj(.data.*.g_easyOptionPreviousNpcState))
        KEEP(*/face_controller_dc.cpp.obj(.data.*.eyeControlFlags .data.*.facialRandomSeed))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.discDirectoryPath))
        KEEP(*/disc.cpp.obj(.data.*))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.discFileLocation))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.discSectorBuffers))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_simmCompressedFileActive))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.discDirectoryStorage))
        . = 0x28db4;    KEEP(*/scene_path.cpp.obj(.data.*.directory .data.*.spriteDirectory))
        . = 0x28e00;   KEEP(*/disc_number_dc.cpp.obj(.data.*))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .data.*.flagPrintFrame .data.*.orbitCameraPosition .data.*.orbitCameraTarget
            .data.*.flagPlayerAlpha))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.flagLocation))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.g_flagWork))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.flagContextRecords))
        KEEP(*/flag_sequence_dc.cpp.obj(
            .data.*.flagCandidates .data.*.g_selectedFlagCandidate .data.*.flagCandidateCount))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*.systemManageSource .data.*.systemManageFrames))
        KEEP(*/s2/fog.cpp.obj(.bss))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scenarioPlayerTurnAround .data.*.g_scenarioActionParticipants
            .data.*.g_scenarioRetainedParticipants .data.*.g_scenarioLookLocation
            .data.*.g_scenarioSpeakerPosition .data.*.g_scenarioPlayerPosition
            .data.*.g_scenarioParticipantMotionIds .data.*.g_scenarioParticipantWorldYaws
            .data.*.g_scenarioParticipantEntityYaws .data.*.g_scenarioActionSystemRecord
            .data.*.g_scenarioRyoAcknowledged .data.*.g_scenarioRetainedTalkByte))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioLookActive .data.*.g_scenarioTurnPending .data.*.g_scenarioLookAcknowledged))
        . = 0x28fb0;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioLookReleasePending .data.*.g_scenarioLookReleaseRequested
            .data.*.g_scenarioLookLocationPending))
        . = 0x28fbc;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioParticipantTurnIssued .data.*.g_scenarioPlayerTurnPending
            .data.*.g_scenarioLetterShowPending .data.*.g_scenarioLetterHidePending
            .data.*.g_scenarioLetterVisible))
        . = 0x28fcc;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioStepModels .data.*.g_scenarioParticipantFacing
            .data.*.g_scenarioFaceForwardPending))
        . = 0x28ff4;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioTurnSource .data.*.g_scenarioTurnTarget .data.*.g_scenarioLookReleaseNames
            .data.*.g_scenarioLookReleaseCharacter .data.*.g_scenarioPlayerTurnTarget
            .data.*.g_scenarioTurnTargets .data.*.g_scenarioTurnSources .data.*.g_scenarioActionCharacter
            .data.*.g_scenarioPreviousPlayerTurnTarget .data.*.g_scenarioParticipantFlags
            .data.*.g_scenarioSpeakerPoseCaptured))
        . = 0x29088;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioLastTurnAction .data.*.g_scenarioSpeakerHeadHeight
            .data.*.g_scenarioSpeakerChestHeight .data.*.g_scenarioLookTargetReleased))
        . = 0x29098;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioFaceForwardMode .data.*.g_scenarioFacingCommandsIssued
            .data.*.g_scenarioPlayerFacingIssued .data.*.g_scenarioNpcFacingIssued
            .data.*.g_scenarioPlayerLookTargetPending))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioSuppressPlayerFacing .data.*.g_scenarioSuppressNpcFacing))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioCurrentDialogue))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_freeTalkFreeRegistrations))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_freeTalkRegistrations))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_freeTalkRegistrationPool .data.*.g_scenarioEventContext))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioEventStorage .data.*.g_scntExpressionResult))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioActionQueueId .data.*.g_scenarioAcknowledgementQueueId))
        KEEP(*/scenario_flags.cpp.obj(.data.*))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioFreeTalkPhase))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_systemTalkData))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_externalFreeTalkRecords .data.*.g_extraFreeTalkRecord
            .data.*.g_scenarioFlagNotificationPending))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioFlagNotificationFrames .data.*.g_scenarioFlagNotificationJingle
            .data.*.g_scenarioFlagNotificationShown))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioCharacterAdmissionNames .data.*.g_scenarioAdmissionPositions
            .data.*.g_scenarioDialogueCues))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_freeTalkVisibleCharacters .data.*.g_scenarioQueuedFaceLooks))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioParticipantFaceLooks))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_savedFreeTalkStates .data.*.g_residentFreeTalkCharacters
            .data.*.g_scenarioLineStartTicks))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioSuspendedLineTicks))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioLineTimeOffset))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scenarioLineHoldFrames .data.*.scenarioLinePauseTicks
            .data.*.g_freeTalkVisibleCharacterCount .data.*.g_scenarioSelectionCount))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioCameraRecords))
        KEEP(*/lighting_publication_dc.cpp.obj(.data.*.g_characterShadowSavedAmbient))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioPromptFrames .data.*.g_scenarioTalkAreaActive))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.g_scenarioRetainedState94c .data.*.g_scenarioRetainedState950
            .data.*.g_scenarioSubtitleHoldFrames))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioLookTargetActive .data.*.g_scenarioSelectedFollowFlag))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioRetainedLookTarget))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioMeshCount .data.*.scenarioTaggedMesh))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scenarioSearchPlayerPosition .data.*.scenarioSearchFocusPosition
            .data.*.scenarioSearchLockonPosition .data.*.scenarioSearchPlayerYaw
            .data.*.scenarioSearchHasLockonPosition))
        . = 0x2d8ac;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.scntBranchTargets .data.*.scenarioChoiceIds))
        . = 0x2da48;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioChoiceRanks))
        . = 0x2da50;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioChoiceGroups))
        . = 0x2da58;   KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.scenarioChoiceTargets .data.*.scenarioLinkedChoices .data.*.g_scenarioGameplayFlags
            .data.*.g_mapRegionNames .data.*.supportIptMaximum .data.*.supportIptCurrent))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.supportIptMinimum))
        KEEP(*/scenario_control_dc.cpp.obj(
            .data.*.gameSysActivityFlags .data.*.gameSysActivityCounters .data.*.inputSuppressionFrames))
        KEEP(*/handcuffs.cpp.obj(.data.*.g_handcuffWristAngle))
        KEEP(*/handcuffs.cpp.obj(.data.*.g_Handcuffs_Task .data.*.g_handcuffChainArc))
        KEEP(*/handcuffs.cpp.obj(.data.*.g_handcuffChainAnchor))
        KEEP(*/handcuffs.cpp.obj(.data.*))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*.g_handPoseEvaluationFrame))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*.g_handPoseChannelCursor))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*.g_handPoseMode .data.*.g_handPosePositiveXY))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*.g_handPoseOutputAngles))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*.g_handPoseWristAngles))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.g_temporaryHNDL .data.*.g_temporaryHNDR))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.handPoseMatrices .data.*.handCalculationWork .data.*.handGripMeshWords))
        . = 0x2de60;   KEEP(*/help.cpp.obj(.data.*.helpLegacyTextSprite))
        KEEP(*/help.cpp.obj(
            .data.*.helpLine .data.*.helpLineCursor .data.*.helpLegacyRow .data.*.helpFormatLines
            .data.*.helpFormatTabs .data.*.helpFormatColumn .data.*.helpFormatMode))
        . = 0x2dec4;   KEEP(*/help.cpp.obj(.data.*.helpFormatButtons .data.*.helpLegacyButtonSprite))
        KEEP(*/help.cpp.obj(.data.*.helpState .data.*.helpIconIndex))
        KEEP(*/help.cpp.obj(.data.*.helpPreviousIconIndex .data.*.helpStringIndex))
        KEEP(*/help.cpp.obj(.data.*.helpIconMode .data.*.helpShowCount .data.*.helpClosingFrames))
        . = 0x2df70;   KEEP(*/help.cpp.obj(.data.*.helpLocationWidth))
        . = 0x2df80;   KEEP(*/help.cpp.obj(.data.*))
        KEEP(*/model_image_component_dc.cpp.obj(.data.*.modelImageReadCount))
        KEEP(*/model_image_component_dc.cpp.obj(.data.*))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_keyItemStateFlags))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectAudio .data.*.g_itemSelectTask))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.itemSelectorContext))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectPosition))
        . = 0x3449c;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_itemSelectorState))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectSprite))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.itemWindowSelection))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.itemWindowEdges))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemSelectorHeadingSprite))
        KEEP(*/ui_state_dc.cpp.obj(
            .data.*.g_itemSelectorDelayedResult .data.*.itemEffectLabelTexture
            .data.*.g_itemSelectorOwnedMask))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.itemWindowTiles .data.*.itemWindowSeparators))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectIconPhase .data.*.itemEffectIconFrames))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectColumns))
        . = 0x346b8;   KEEP(*/ui_state_dc.cpp.obj(.data.*.itemEffectAmount))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.currentItemSelectState))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.g_itemSelectorCamera .data.*.g_itemSelectorTemporaryStatus))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.g_uniqueItemActionTask))
        KEEP(*/gauge.cpp.obj(.data.*.itemLookDraw))
        KEEP(*/legacy_collection.cpp.obj(.data.*.collectionPosition))
        . = 0x347c0;   KEEP(*/legacy_collection.cpp.obj(
            .data.*.collectionWindow .data.*.collectionWorkStorage .data.*.collectionSelectionColour
            .data.*.collectionSelectionBrightening))
        . = 0x34802;   KEEP(*/legacy_collection.cpp.obj(.data.*))
        KEEP(*/ui_state_dc.cpp.obj(
            .data.*.g_itemLookState .data.*.g_itemLookShortcutRequest .data.*.g_itemLookHelpTopic
            .data.*.g_itemLookHelpMode))
        . = 0x348a8;   KEEP(*/ui_state_dc.cpp.obj(.data.*.g_itemLookRotation))
        KEEP(*/gauge.cpp.obj(.data.*.gaugeTextures .data.*.gaugePercent .data.*.gaugeFlags .data.*.gaugeLayout))
        KEEP(*/navigation.cpp.obj(
            .data.*.naviWindowLabelTextures .data.*.naviWindowSecondaryTextures .data.*.naviWindowLabels
            .data.*.naviWindowSecondaryLabels))
        KEEP(*/navigation.cpp.obj(.data.*.naviWindowPreviewTexture))
        . = 0x34940;   KEEP(*/navigation.cpp.obj(.data.*.naviWindow))
        . = 0x3498c;   KEEP(*/navigation.cpp.obj(.data.*.naviWindowPreviewTextures))
        KEEP(*/navigation.cpp.obj(.data.*.naviWindowPosition))
        . = 0x349b0;   KEEP(*/navigation.cpp.obj(.data.*.naviWindowHeadingSprite .data.*.naviWindowSelectionSprite))
        KEEP(*/pawn_shop.cpp.obj(.data.*.pawnWindowTextures))
        KEEP(*/pawn_shop.cpp.obj(.data.*.pawnWindow))
        . = 0x34a44;   KEEP(*/full_map_menu.cpp.obj(
            .data.*.fullMapTextureCount .data.*.fullMapView .data.*.fullMapOrigin .data.*.fullMapZoom
            .data.*.fullMapTileScale .data.*.fullMapScrollX .data.*.fullMapScrollY))
        KEEP(*/full_map_menu.cpp.obj(.data.*.fullMapMarker .data.*.fullMapTextures))
        KEEP(*/lcdm.cpp.obj(.data.*.g_lcdMemory))
        KEEP(*/lcdm.cpp.obj(.data.*.g_lcdmTaskData))
        KEEP(*/lcdm.cpp.obj(.data.*))
        KEEP(*/lens_flare_dc.cpp.obj(.data.*.g_sunOcclusionOrigin .data.*.g_sunOcclusionEnd))
        KEEP(*/lighting.cpp.obj(.data.*.g_currentActiveLight))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_previousActiveLight))
        KEEP(*/lighting.cpp.obj(.data.*.g_globalLighting))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_previousGlobalLighting .data.*.g_lightRootPosition))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_lightPositionScratch))
        KEEP(*/lighting_definitions_dc.cpp.obj(.data.*.g_lightPriority))
        . = 0x34b28;   KEEP(*/lighting_definitions_dc.cpp.obj(.data.*))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomLoadingAllocation))
        KEEP(*/frame_dc.cpp.obj(
            .data.*.roomLoadingPlacement .data.*.roomLoadingIndex .data.*.roomExecutionTask
            .data.*.roomDrawTask))
        KEEP(*/frame_dc.cpp.obj(
            .data.*.g_magicRoomArchive .data.*.g_magicRoomFile .data.*.roomDatabase .data.*.roomState
            .data.*.roomLoadingFrames))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_magicRoomFloors .data.*.g_magicRoomYaw))
        KEEP(*/frame_dc.cpp.obj(
            .data.*.g_magicRoomOrigin .data.*.g_magicRoomCollisionDimensions .data.*.roomInitialized))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomDisplayPending))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_magicRoomAreaJumpBlocked))
        . = 0x34b78;   KEEP(*/frame_dc.cpp.obj(
            .data.*.roomDrawOrigin .data.*.roomDrawYaw .data.*.roomDrawRadius .data.*.roomDisabledLights))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomDisabledLightCount))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_previousVblankCounter))
        KEEP(*/frame_dc.cpp.obj(
            .data.*.g_softResetProcessingEnabled .data.*.g_backupProcessingEnabled .data.*.g_discTrayFrames))
        KEEP(*/graphics_dc.cpp.obj(
            .data.*.g_spriteTextureMemoryBytes .data.*.g_spriteOpaqueModifierBytes
            .data.*.g_spriteTransparentBytes .data.*.g_spritePunchThroughBytes))
        KEEP(*/frame_dc.cpp.obj(
            .data.*.g_pvrTaOlBase .data.*.g_pvrTaIspBase .data.*.g_pvrTaOlLimit .data.*.g_pvrTaIspLimit
            .data.*.g_pvrTaNextOpb .data.*.g_pvrTaItpCurrent))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_additionalVertexBufferUsage .data.*.g_additionalVertexBufferHighWater))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_framePostUpdateTicks))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_frameTimerStart))
        KEEP(*/event_character_control_dc.cpp.obj(.data.*))
        KEEP(*/character_definition_dc.cpp.obj(.data))
        KEEP(*/maze.cpp.obj(.data.*.mazeUnitAreas .data.*.g_mazeRoadModels))
        KEEP(*/maze.cpp.obj(.data.*.mazeSplineBuffer .data.*.mazeControlPoints))
        KEEP(*/maze.cpp.obj(.data.*.mazeRoadCounts .data.*.mazeMediumModelUsed .data.*.mazeRoadDrawCount))
        KEEP(*/maze.cpp.obj(.data.*.mazeUnitDrawCount .data.*.mazeUnitWallHitCount))
        KEEP(*/maze.cpp.obj(.data.*.mazePropDrawCount .data.*.mazeAuthoredMap))
        KEEP(*/maze.cpp.obj(.data.*.mazeLoadFilename))
        KEEP(*/maze.cpp.obj(.data.*.mazeFishControlCount .data.*.mazeFishControlPoints))
        KEEP(*/maze.cpp.obj(.data.*.mazeFishPathLength))
        KEEP(*/maze.cpp.obj(
            .data.*.mazeFishPathSamples .data.*.mazeFishYawOverride .data.*.mazeFishYaw
            .data.*.mazeFishScale .data.*.mazeModelFilename))
        KEEP(*/maze.cpp.obj(.data.*.mazeHangingUnitModels .data.*.mazeHourDate))
        . = 0x34de8;   KEEP(*/maze.cpp.obj(.data.*.mazeEffectTransform))
        KEEP(*/maze.cpp.obj(.data.*.mazeFlutterTransform .data.*.mazeClearWeather))
        KEEP(*/maze.cpp.obj(.data.*.mazeHeavyWeather .data.*.mazeCameraPosition))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeAuxiliaryModels))
        . = 0x34eb0;   KEEP(*/maze.cpp.obj(.data.*.g_mazeTreeModels))
        KEEP(*/maze.cpp.obj(
            .data.*.mazeFishBoxMin .data.*.mazeFishBoxMax .data.*.mazeFishCount .data.*.mazeFishSeed
            .data.*.mazeFishModel .data.*.mazeFishActive))
        . = 0x34f00;
        KEEP(*/memo.cpp.obj(.data.*.memoAudio))
        KEEP(*/memo.cpp.obj(.data.*.memoTask .data.*.memo .data.*.memoMovingNode .data.*.memoCamera))
        KEEP(*/memo.cpp.obj(.data.*.memoState))
        KEEP(*/memo.cpp.obj(.data.*.memoLineFlags))
        KEEP(*/maze.cpp.obj(.data.*.memoPageState))
        KEEP(*/memo.cpp.obj(.data.*.memoTextureStorage))
        KEEP(*/memo.cpp.obj(.data.*.memoTextureHandles))
        KEEP(*/memo.cpp.obj(.data.*.memoTextures .data.*.memoTranslation))
        KEEP(*/memo.cpp.obj(.data.*.memoNextPage .data.*.memoPreviousTrigger .data.*.memoPad))
        KEEP(*/maze.cpp.obj(.data.*.g_memoRecordCount))
        KEEP(*/memo.cpp.obj(.data.*.g_memoBranchCode .data.*.memoBranchTable .data.*.memoBranchStride))
        KEEP(*/character_draw_dc.cpp.obj(.data.*.g_characterMirroredTransformEnabled))
        KEEP(*/character_draw_dc.cpp.obj(.data.*))
        KEEP(*/object_light_dc.cpp.obj(
            .data.*.objectDrawLightEnabled .data.*.objectDrawLightKind .data.*.objectDrawLightColour
            .data.*.objectDrawLightDirection))
        KEEP(*/object_light_dc.cpp.obj(
            .data.*.objectDrawLightPosition .data.*.objectDrawLightRange
            .data.*.objectDrawLightSceneIntensity))
        KEEP(*/object_light_dc.cpp.obj(.data.*))
        KEEP(*/model_clone.cpp.obj(.data.*.g_characterModelMatrix))
        KEEP(*/model_clone.cpp.obj(
            .data.*.g_modelCloneMdcBytes .data.*.g_modelCloneMdpBytes .data.*.g_modelCloneNodeCount
            .data.*.unusedReloadWord0 .data.*.unusedReloadWord1 .data.*.unusedReloadWord2))
        KEEP(*/lighting_geometry_dc.cpp.obj(.data.*.geometryLightEntries .data.*.geometryLightEntryCount))
        KEEP(*/lighting_geometry_dc.cpp.obj(.data.*))
        KEEP(*/character_transparency_dc.cpp.obj(.data.*.g_characterTransparencyMeshCallback))
        KEEP(*/character_transparency_dc.cpp.obj(.data.*.g_characterTransparencyAlpha))
        KEEP(*/character_transparency_dc.cpp.obj(.data.*))
        KEEP(*/model_clone.cpp.obj(.data.*.characterModelFrameStream))
        KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.activeWbtrConstraint))
        KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.g_characterSkinBoneMatrices))
        . = 0x367b8;   KEEP(*/flag_wind_dc.cpp.obj(.data.*))
        KEEP(*/system_module_task_dc.cpp.obj(.data.*))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconSprite))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconPosition))
        . = 0x36928;
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconPhase))
        . = 0x3692c;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconDirections .data.*.moneyIconMaximum))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconSelectorPosition))
        KEEP(*/title_warning_dc.cpp.obj(.data.*.g_titleMenuUIState))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.moneyIconDisplay))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconCurrency))
        . = 0x369e4;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconTarget))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconLastIncrement .data.*.moneyIconStepAmount))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.moneyIconAmount))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconSelectionScale))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.quantityDigits))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconCurrencySprite))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.quantityBrackets))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconSigns .data.*.moneyIconTextSprites .data.*.moneyIconDrawMode))
        . = 0x36c16;   KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.moneyIconSavedHelpSelected .data.*.moneyIconSavedHelpVisible
            .data.*.moneyIconSavedHelpPresent .data.*.moneyIconFlags))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.moneyIconFrames))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.moneyIconSettleFrames .data.*.moneyIconFixedStep))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.moneyIconResult))
        KEEP(*/motion_work_dc.cpp.obj(.data.*.g_transitionCharacter .data.*.g_transitionWork))
        KEEP(*/motion_copy_dc.cpp.obj(.data.*))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.g_searchHandMotionOverride .data.*.g_searchHandConfigurations))
        KEEP(*/hand_dc.c.obj(.data.searchHandSide))
        . = 0x36f8c;   KEEP(*/hand_dc.c.obj(.data.searchHandChestPosition .data.searchHandChestRotation))
        KEEP(*/hand_dc.c.obj(.data.searchHandChestReference .data.searchHandChestPrevious))
        KEEP(*/hand_dc.c.obj(.data.g_searchHandPairTransform))
        KEEP(*/hand_dc.c.obj(.data.handDeterminantMinor5 .data.handDeterminantMinor4 .data.handDeterminantMinor3))
        . = 0x3712c;   KEEP(*/motion_work_dc.cpp.obj(.data.*.g_motionUseEnvironment))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_retiredMotionRanges))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_motionRegistry .data.*.g_motionPropBanks))
        . = 0x37520;   KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_motionSnapshots))
        KEEP(*/magic_room_generation.cpp.obj(
            .data.*.roomRngState .data.*.roomEntityCount .data.*.roomEntityCapacity
            .data.*.roomEntityBuffer))
        KEEP(*/magic_room_generation.cpp.obj(
            .data.*.g_magicRoomDatabase .data.*.g_magicRoomGroups .data.*.g_magicRoomModels
            .data.*.roomCandidates))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowShapeCache .data.*.g_shadowShapeCacheCount))
        KEEP(*/shadow_dc.cpp.obj(.bss))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowDrawParameters))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowChestShape .data.*.g_shadowArmShape))
        . = 0x4f1a8;   KEEP(*/shadow_dc.cpp.obj(.data.*.g_skipStrongestProjectedShadow))
        KEEP(*/navigation.cpp.obj(
            .data.*.g_naviTask .data.*.naviTextures .data.*.naviFloorTextures .data.*.naviPackets))
        KEEP(*/navigation.cpp.obj(.data.*.naviFlags .data.*.naviTrailStamp))
        . = 0x4f3f8;   KEEP(*/navigation.cpp.obj(
            .data.*.naviRetainedMap .data.*.naviOverlayPacket .data.*.naviTrailPacket .data.*.naviPhase
            .data.*.naviTriggerBlend))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_frameInterrupt))
        KEEP(*/shadow_dc.cpp.obj(
            .data.*.g_shadowVertices .data.*.g_shadowExtrudedVertices .data.*.g_shadowNearPlaneVertices
            .data.*.g_shadowEdgeNearPoints .data.*.g_shadowEdgeFarPoints .data.*.g_shadowEdgeFlags
            .data.*.g_shadowFaceLightVectors))
        KEEP(*/modifier_triangles_dc.cpp.obj(.data.*.g_shadowVolumeDirection .data.*.g_shadowVolumeHasVertices))
        KEEP(*/modifier_triangles_dc.cpp.obj(.data.*.g_shadowVolumeLightPosition .data.*.g_shadowVolumeWritePointer))
        KEEP(*/modifier_triangles_dc.cpp.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowStripHeader .data.*.g_shadowStripLastHeader))
        . = 0x4f510;   KEEP(*/ui_legacy_icons.cpp.obj(.bss))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.helpIconPulseValue .data.*.helpIconPulseStep))
        KEEP(*/help_icon_dc.cpp.obj(.data.*.helpIconPersistent .data.*.helpIconFrameOverlay))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.helpIconPublishedVisible .data.*.helpIconRemovalBlinkMask))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.helpIconHudDelay .data.*.helpIconRefreshDelay))
        KEEP(*/help_icon_dc.cpp.obj(.data.*.iconSelectFlags))
        KEEP(*/help_icon_dc.cpp.obj(.data.*.helpIconDeferredRemoval))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.nowQteTask))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.helpIconBlinkVisible))
        KEEP(*/help_icon_dc.cpp.obj(.data.*))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.helpIconDrawVisible .data.*.helpIconDrawSelected .data.*.helpIconHintIds
            .data.*.helpIconHintAngle))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.helpIconHintAngle0 .data.*.helpIconHintAngle1 .data.*.helpIconHintAngle2
            .data.*.helpIconHintAngle3))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.qteForcedHelp))
        KEEP(*/npc_package.cpp.obj(.data.*.npcLargestSceneBlock))
        KEEP(*/npc_package.cpp.obj(.data.*.npcHasCachedPak))
        KEEP(*/npc_data_dc.c.obj(.data.g_npcFileState))
        KEEP(*/npc_data_dc.c.obj(.data.npcEntryStorage .data.npcScheduleRecords .data.npcFrameCount))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcCurrentSeconds .data.*.npcStreamThrottleWithBias))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcStreamThrottle))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcLastHumanLoadResult))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcReloadPassStarted .data.*.npcGlobalBranchTriggers))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcScheduleSimulationActive .data.*.npcSimulationTime))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcSimulationStop))
        KEEP(*/npc_data_dc.c.obj(.data.npcSlotFlags))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcSavedDateTime))
        . = 0x4f758;   KEEP(*/npc_package_schedule.cpp.obj(
            .data.*.npcSimDeltaTime .data.*.npcPresentedTime .data.*.npcSpecialMotionEpoch
            .data.*.npcSpecialMotionFarCount))
        KEEP(*/npc_package.cpp.obj(.data.*.npcTimedMotionCount))
        KEEP(*/npc_package.cpp.obj(.data.*))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.pendingNpcScheduleSeeds))
        KEEP(*/npc_data_dc.c.obj(.data.npcScheduleSeedNames))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.hasPendingNpcScheduleSeeds))
        KEEP(*/npc_package_simulation.cpp.obj(.data.*))
        KEEP(*/npc_data_dc.c.obj(.data.npcRouteResetGroup))
        KEEP(*/npc_data_dc.c.obj(.data.npcRouteNodes))
        KEEP(*/npc_area_route.cpp.obj(.data.*))
        KEEP(*/npc_area_route.cpp.obj(.bss))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.commandCellCount))
        KEEP(*/map_clip_dc.cpp.obj(
            .data.*.dangerCellCount .data.*.mapObjectClipRecordIndex .data.*.dangerCount .data.*.wallCount))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.cameraWallCount .data.*.nearCount .data.*.screenCount))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.farCount .data.*.type4Count))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.mapObjectClipRecords .data.*.walls))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.cameraWalls .data.*.commandCells .data.*.dangerCells))
        KEEP(*/map_clip_dc.cpp.obj(.data.*.cellScale))
        KEEP(*/map_clip_dc.cpp.obj(
            .data.*.activeMapObjectClipRecord .data.*.clipMesh .data.*.clipSphere .data.*.clipRecord
            .data.*.wallSlot .data.*.cameraWallSlot .data.*.dangerTransform .data.*.clipCellPositionX
            .data.*.clipCellPositionZ .data.*.clipScale .data.*.clipCellX .data.*.clipCellZ
            .data.*.wallVertices .data.*.wallFirst .data.*.wallSecond))
        KEEP(*/map_draw_dc.cpp.obj(.data.*.mapDrawCameraCell))
        KEEP(*/map_draw_dc.cpp.obj(.data.*.mapDrawCameraPosition))
        KEEP(*/object_draw_dc.cpp.obj(.data.*.fieldInverseYaw .data.*.fieldFarDistance))
        KEEP(*/object_draw_dc.cpp.obj(.data.*.g_currentDrawTier .data.*.g_currentFieldPointCount))
        KEEP(*/object_draw_dc.cpp.obj(.data.*))
        KEEP(*/map_draw_dc.cpp.obj(.data.*.objectCommandPlacementTransform))
        . = 0x4f968;   KEEP(*/prop_draw_dc.cpp.obj(.data.*.g_propDrawBase))
        KEEP(*/map_load_dc.cpp.obj(.data.*.g_mapAreaOverride .data.*.g_mapModelSlots))
        KEEP(*/map_load_dc.cpp.obj(.data.*.g_mapLoadState .data.*.g_mapModelCache .data.*.g_propState))
        KEEP(*/map_clip_dc.cpp.obj(.data.*))
        KEEP(*/map_load_dc.cpp.obj(.data.*))
        KEEP(*/osage.cpp.obj(
            .data.*.hairSpringRate .data.*.hairPitchRate .data.*.hairYawRate .data.*.hairPitchTarget
            .data.*.hairYawTarget .data.*.hairPitchPhaseRate .data.*.hairYawPhaseRate))
        KEEP(*/osage.cpp.obj(.data.*.randomOscillationX .data.*.randomOscillationY .data.*.useSecondarySurfaces))
        KEEP(*/osage.cpp.obj(.data.*.secondarySurfaces))
        KEEP(*/osage.cpp.obj(.data.*.motionScale .data.*.inverseMotionScale .data.*.groundHeight))
        KEEP(*/osage.cpp.obj(.data.*))
        KEEP(*/event_overlay.cpp.obj(.data.*.g_eventOverlaySlots))
        KEEP(*/pad_control_dc.cpp.obj(.data.*.g_padControlTask))
        KEEP(*/pak_dc.cpp.obj(.data.*.pakFilename .data.*.pakEntryName .data.*.pakEntryIndex .data.*.pakEntryType))
        KEEP(*/pak_dc.cpp.obj(.data.*.pakLoadTaskData .data.*.pakSlots .data.*.pakPartitions))
        KEEP(*/pak_dc.cpp.obj(.data.*.pakLoadTask))
        KEEP(*/pause.cpp.obj(.data.*.g_execPauseTask))
        KEEP(*/pause.cpp.obj(.data.*.preservedCallbackCount))
        KEEP(*/pause.cpp.obj(.data.*.preservedCallbacks))
        . = 0x53140;   KEEP(*/pause.cpp.obj(.data.*))
        . = 0x5314c;   KEEP(*/pawn_shop.cpp.obj(.data.*))
        KEEP(*/conversation_stream_dc.cpp.obj(.data.*))
        KEEP(*/conversation.cpp.obj(.data.*.g_conversationVoiceMemory .data.*.g_secondaryConversationVoiceMemory))
        KEEP(*/player_state_dc.cpp.obj(.data.*.g_playerRuntime))
        KEEP(*/player.cpp.obj(.data.*.g_pendingPlayerPersistentState))
        . = 0x5339c;   KEEP(*/player_input.cpp.obj(.bss))
        . = 0x533b0;   KEEP(*/player_movement.cpp.obj(.data.*))
        . = 0x533b8;   KEEP(*/party_companion.cpp.obj(.data.*.s_procGenInfo))
        . = 0x533ec;   KEEP(*/story_state.cpp.obj(.data.*.g_stepDebugTiming .data.*.g_stepDebugRange .data.*.stepRangeDebugDisplay))
        . = 0x5340c;   KEEP(*/pre_pad_control_dc.cpp.obj(.data.*))
        KEEP(*/qron_transition_dc.cpp.obj(.data.*))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.quickIconPosition))
        . = 0x53470;   KEEP(*/ui_state_dc.cpp.obj(.data.*.g_quickIconSprite))
        KEEP(*/ui_state_dc.cpp.obj(
            .data.*.g_quickIconState .data.*.g_quickIconUnpressed .data.*.g_quickIconBlinkPhase
            .data.*.g_quickIconTerminalStatus .data.*.g_quickIconPositionFlags
            .data.*.g_quickIconLoadingReleaseFlag .data.*.g_quickIconButtonMask))
        . = 0x534c4;   KEEP(*/npc_package_routes.cpp.obj(.data.*.npcRouteForwardPath))
        KEEP(*/npc_package_routes.cpp.obj(
            .data.*.npcRouteBackwardPath .data.*.npcRouteForwardConnections
            .data.*.npcRouteBackwardConnections))
        KEEP(*/npc_data_dc.c.obj(.data.npcActiveRouteContext))
        KEEP(*/npc_data_dc.c.obj(.data.npcScriptRouteTable))
        KEEP(*/npc_package_routes.cpp.obj(.data.*.npcRouteCharacter .data.*.npcRouteOwner))
        KEEP(*/npc_data_dc.c.obj(.data.npcAreaRestrictions .data.npcAreaRestrictionCount))
        KEEP(*/npc_package_routes.cpp.obj(.data.*.npcRouteSearchTable))
        KEEP(*/npc_package_routes.cpp.obj(
            .data.*.npcRouteTarget .data.*.npcRouteSearchCost .data.*.npcRouteSearchPath
            .data.*.npcRouteSearchFlags .data.*.npcRouteSearchConnections))
        KEEP(*/npc_package_routes.cpp.obj(
            .data.*.npcRouteSearchCount .data.*.npcRouteSearchPointCount .data.*.npcRouteSearchVisited))
        KEEP(*/npc_package_routes.cpp.obj(
            .data.*.npcRouteSearchDepth .data.*.npcSceneRouteOwner .data.*.npcPreviewRouteContext))
        KEEP(*/npc_package_routes.cpp.obj(.data.*.npcPreviewRouteName .data.*.npcPreviewRouteArea))
        KEEP(*/npc_data_dc.c.obj(.data.npcUsesMainSchedule))
        . = 0x53ad4;   KEEP(*/npc_package_routes.cpp.obj(
            .data.*.npcRouteAvoidanceLow .data.*.npcRouteAvoidanceHigh .data.*.npcRouteAvoidanceLimit
            .data.*.npcRouteAvoidanceLateral .data.*.npcRouteAvoidanceOwnRadius))
        KEEP(*/reflector_board.cpp.obj(.data.*.reflectorBoardActive .data.*.reflectorDefaultValues))
        KEEP(*/reflector_board.cpp.obj(.data.*.reflectorDefaultLightAngle .data.*.reflectorDefaultLightType))
        KEEP(*/reflector_board.cpp.obj(.data.*))
        KEEP(*/area_jump_state_dc.cpp.obj(.data.*.g_savedAreaJumpLocation .data.*.g_savedAreaJumpLocationRequested))
        KEEP(*/area_jump_state_dc.cpp.obj(.data.*.g_savedAreaJumpLocationActive .data.*.unusedCtrlFlag))
        . = 0x53b3c;   KEEP(*/area_jump_state_dc.cpp.obj(.data.*))
        KEEP(*/system_modules_dc.cpp.obj(.data.*.g_arcadeSession))
        KEEP(*/save.cpp.obj(.data.*.saveTask))
        KEEP(*/save.cpp.obj(.data.*.currentSaveState))
        KEEP(*/save.cpp.obj(.data.*.saveTaskData .data.*.saveTextScale))
        KEEP(*/arcade_rankings_dc.cpp.obj(.data.*))
        KEEP(*/save.cpp.obj(.data.*.savedSceneActNumber .data.*.savedSceneMapName .data.*.savedSceneEntryPoint))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_totalFrameCount .data.*.frameCounterEnabled))
        . = 0x53f6c;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioActionQueueStorage))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorReflectorValues .data.*.authorTable))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorController))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.g_authorCannotSkip .data.*.g_authorEyesControllers .data.*.g_authorPartsControllers))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorHandAdmissionNames))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorHandAdmissionCount))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.g_authorReservedCounter .data.*.g_authorCaptureCharacterStates
            .data.*.g_authorSavedCharacterCount .data.*.g_authorSavedCharacters))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorControlledDoorCount .data.*.g_authorControlledDoors))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.g_authorReservedHandle .data.*.g_authorSmoke .data.*.g_authorParticles))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorMaskDelay))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorMaskTask))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorForceFilmBars))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorReservedInitializationFlag .data.*.authorPackageRecords))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.g_authorSkipAllowed .data.*.g_authorUnusedFlag .data.*.g_authorApplyYawOffset))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorSavedWeatherInstruction))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorSavedPlayerFlags))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorHighQualityHands .data.*.g_authorSavedMapModelMask))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorSavedMapFieldMask))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorCameraPlacement))
        KEEP(*/search_state_dc.cpp.obj(.data.*.savedPlayerState .data.*.selectedSearchPosition))
        KEEP(*/search_state_dc.cpp.obj(
            .data.*.staticTargets .data.*.lastSearchCone .data.*.currentFollowPosition
            .data.*.focusPosition .data.*.followPosition))
        KEEP(*/search_state_dc.cpp.obj(.data.*.anchorPosition .data.*.playerSearchPosition .data.*.anchorCharacter))
        KEEP(*/search_state_dc.cpp.obj(.data.*.searchTemporaryPosition .data.*.searchTemporaryYaw))
        KEEP(*/search_state_dc.cpp.obj(.data.*.g_searchLastSignboard .data.*.searchSegmentTestHeight))
        KEEP(*/search_state_dc.cpp.obj(.data.*.inputHistory))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.randomSearchBank))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.randomSearchDialogue .data.*.randomSearchFlag))
        . = 0x57a04;   KEEP(*/search_prop_ik.cpp.obj(.data.*.searchPropIKSelection))
        . = 0x57a18;   KEEP(*/search_prop_ik.cpp.obj(
            .data.*.searchPropIKTransformData .data.*.searchPropIKAuxiliaryData .data.*.g_searchPropIKSlots))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.propAngles .data.*.searchPropIKRotationVelocity))
        KEEP(*/search_prop_ik.cpp.obj(.data.*.propArmTransform))
        KEEP(*/search_prop_ik.cpp.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_sydRoot .data.*.g_shadowSprite))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_shadowModelCache))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.sleepActionArrowSprites .data.*.sleepActionTextSprites))
        KEEP(*/ui_state_dc.cpp.obj(
            .data.*.g_sleepAction .data.*.g_sleepActionPads .data.*.sleepActionFlags
            .data.*.sleepActionPublishedSelection))
        . = 0x58778;   KEEP(*/ui_state_dc.cpp.obj(.data.*.sleepActionRetargetFrames))
        KEEP(*/sound_program.cpp.obj(.data.*.materialSounds .data.*.sampleRecords))
        KEEP(*/sound_program.cpp.obj(.data.*.g_soundDefinitionProgramName .data.*.g_soundDefinitionSceneIndex))
        KEEP(*/sound_table_dc.cpp.obj(.data.*.g_materialSoundHandles))
        KEEP(*/sound_table_dc.cpp.obj(
            .data.*.g_soundPauseDepth .data.*.g_soundCallbackParity .data.*.g_activeSoundMapName
            .data.*.g_currentSoundSequenceName .data.*.g_currentSoundSceneIndex))
        KEEP(*/sound_table_dc.cpp.obj(
            .data.*.g_soundListenerUsesCamera .data.*.g_soundBankFades .data.*.g_savedSoundMapName
            .data.*.g_savedSoundSequenceName .data.*.g_savedSoundSceneIndex))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.textFramePair))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakLabelSprites .data.*.ctrlSpeakSelectorPosition))
        . = 0x5c5a0;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakIconState))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakOpenRequested))
        . = 0x5c5a4;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakMarkerGlyphIndex .data.*.ctrlSpeakDedicatedCancelEnabled))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakChoiceIds))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakResultChoiceId))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakTimeoutFrames))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakElapsedFrames))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.ctrlSpeakChoiceSpecial .data.*.ctrlSpeakLabelMode
            .data.*.ctrlSpeakSpecialLabelWidthScale))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.ctrlSpeakChoiceWidths .data.*.ctrlSpeakHalfWidthExpansion .data.*.ctrlSpeakLeftOriginX
            .data.*.ctrlSpeakRightOriginX))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakTargetChoiceWidths .data.*.ctrlSpeakChoiceWidthDeltas))
        . = 0x5c5e4;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakDefaultChoiceId))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.ctrlSpeakMode .data.*.ctrlSpeakSavedLoadingFlags))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.ctrlSpeakRadialScale .data.*.ctrlSpeakRetainedMotion .data.*.ctrlSpeakChoiceTextHandles))
        KEEP(*/ui_legacy_icons.cpp.obj(
            .data.*.ctrlSpeakSelectionAnimationFrame .data.*.ctrlSpeakTexturePoolHandles
            .data.*.ctrlSpeakTexturePoolFlags))
        KEEP(*/camera_sequence_dc.cpp.obj(.bss))
        KEEP(*/load_title.cpp.obj(.data.*.floorTitleCursor))
        KEEP(*/load_title_draw_dc.cpp.obj(.data.*.g_loadFloorNumber))
        KEEP(*/load_title.cpp.obj(.data.*.loadTitleScene))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadTitleTask))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadTitleDigitTextures .data.*.g_loadTitleTexture))
        KEEP(*/load_title.cpp.obj(.data.*.loadTitleDigitCount))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadScreenSpriteTexture .data.*.g_loadTitleFlags))
        KEEP(*/load_title_draw_dc.cpp.obj(.data.*.g_loadTitleStream))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadFloorTexture))
        KEEP(*/load_title_draw_dc.cpp.obj(.data.*.g_loadFloorWidth .data.*.g_loadTitleWidth))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadTitleFadeMode))
        KEEP(*/load_title_draw_dc.cpp.obj(.data.*))
        . = 0x5c704;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.mainIconTask))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.renderIconFlags))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.activeIconFlags .data.*.g_iconPads))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.mainIconPhase))
        . = 0x5c71c;   KEEP(*/legacy_sprite.cpp.obj(.data.*.g_commonIconTextures))
        KEEP(*/graphics_dc.cpp.obj(.data.*.g_commonIconTextureCount))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.nativeGuiActive))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.guiPtxBacking))
        KEEP(*/telephone_cord.cpp.obj(.data.*))
        KEEP(*/pal_display_dc.cpp.obj(.bss))
        . = 0x5c774;   KEEP(*/legacy_sprite.cpp.obj(.data.*.g_tempTextures .data.*.titleCommonTempWork))
        KEEP(*/texture_dc.cpp.obj(.data.*.namedTextureNameText))
        KEEP(*/texture_dc.cpp.obj(.data.*.effectPaletteSlots))
        KEEP(*/calendar_dc.cpp.obj(.data.*.g_gameClockUpdateFlag .data.*.g_timeUpdateAllowed))
        KEEP(*/calendar_dc.cpp.obj(.data.*.g_timeFrozen))
        . = 0x5c840;   KEEP(*/calendar_dc.cpp.obj(.data.*.g_timeHudUpdateSuppressed .data.*.g_timeFramesPerSecond))
        KEEP(*/calendar_dc.cpp.obj(.data.*.g_timePreviousItemState .data.*.g_timeUpdateBlocked))
        . = 0x5c84c;   KEEP(*/calendar_dc.cpp.obj(.data.*.g_calendarSecondAccumulator))
        KEEP(*/calendar_dc.cpp.obj(
            .data.*.g_secondsPerGameMinute .data.*.g_defaultSecondsPerGameMinute .data.*.g_timeTemporaryDay
            .data.*.g_timeTemporaryHour .data.*.g_timeTemporaryMinute))
        KEEP(*/calendar_dc.cpp.obj(.data.*.g_calendarRealTimeScale))
        KEEP(*/title_warning_dc.cpp.obj(.data.*.titleBackupData))
        KEEP(*/title.cpp.obj(.data.*.titleLoopSequence))
        KEEP(*/title.cpp.obj(.data.*.needsTitleSequenceDraw .data.*.setPressStartPending .data.*.titleSequenceTime))
        KEEP(*/title_control_dc.cpp.obj(.data.*.titleSpritePacket))
        KEEP(*/title_sprite_dc.cpp.obj(.data.*))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotPulse .data.*.legacySpriteSlotPulseStep))
        . = 0x5c920;   KEEP(*/title_control_dc.cpp.obj(.data.*.titleSaveRowSprite))
        . = 0x5c930;   KEEP(*/legacy_sprite.cpp.obj(
            .data.*.titleSaveState .data.*.titleSaveSelection .data.*.titleSaveWarningParameters))
        . = 0x5c984;   KEEP(*/title_control_dc.cpp.obj(.data.*.titleOptionChoiceCursor .data.*.titleOptionValues))
        . = 0x5c99c;   KEEP(*/title_control_dc.cpp.obj(.data.*.titleOptionsSelection))
        KEEP(*/title_control_dc.cpp.obj(.bss))
        KEEP(*/title_warning_dc.cpp.obj(.data.*.titleWarningLogo))
        KEEP(*/title_warning_dc.cpp.obj(.data.*.titleWarningUsesLogoParameters .data.*.titleWarningLogoParameters))
        . = 0x5c9b4;   KEEP(*/door_control_dc.cpp.obj(
            .bss .data.*.titleWarningTailFrames .data.*.titleWarningBaseColour
            .data.*.titleWarningCurrentColour .data.*.titleWarningDesiredColour))
        KEEP(*/tree.cpp.obj(.data.*.treePreviousWindSpeed))
        KEEP(*/fight_reaction.cpp.obj(.data.*))
        KEEP(*/fight_collision.cpp.obj(.data.*.g_vfIntersectionTagSource))
        KEEP(*/fight_dialogue.cpp.obj(.data.*.instructionCompletionDelay))
        KEEP(*/fight.cpp.obj(.data.*.g_vfFormationGroupIndex))
        . = 0x5c9da;   KEEP(*/fight_main.cpp.obj(.data.*))
        KEEP(*/fight.cpp.obj(.data.*.g_is_vfm_active))
        KEEP(*/fight_stage.cpp.obj(.data.*.g_activeFightData))
        KEEP(*/fight.cpp.obj(
            .data.*.g_vfRoundWins .data.*.g_vfRoundLosses .data.*.g_vfRoundWinLimit
            .data.*.g_vfRoundLossLimit))
        KEEP(*/fight.cpp.obj(.data.*.g_vfStreetFightLevel))
        . = 0x5cae8;   KEEP(*/battle_qte_sprites.cpp.obj(.data.*.g_fightLoadSprites .data.*.g_fightLoadDigits))
        KEEP(*/fight.cpp.obj(.data.*.g_vfStrikeLabelSprite .data.*.g_vfStrikesLeftLabelSprite))
        KEEP(*/sound_program.cpp.obj(.data.*.accumulatedFightBlur))
        KEEP(*/battle_qte_sprites.cpp.obj(.data.*.g_vfMotnNibbles))
        KEEP(*/motion_fallback_dc.cpp.obj(.data.*.g_fallbackMotionTable))
        KEEP(*/fight_stage.cpp.obj(.data.*.g_fightStageObjectDefinitions))
        KEEP(*/fight_object_motion.cpp.obj(.data.*))
        KEEP(*/fight_stage.cpp.obj(.data.*.g_fightStageObjectMaximumDistance))
        KEEP(*/fight.cpp.obj(.data.*.g_battleQteCommandSelection))
        KEEP(*/battle_qte.cpp.obj(.data.*.completedCommands))
        . = 0x5cbdc;   KEEP(*/battle_qte.cpp.obj(.data.*.bufferedInput .data.*.firstInputFrame))
        KEEP(*/fight_action.cpp.obj(.data.*))
        . = 0x5cbe8;   KEEP(*/battle_qte_sprites.cpp.obj(.data.*.battleEventSprite))
        KEEP(*/maze.cpp.obj(
            .data.*.g_mazeRoadDrawEnabled .data.*.g_mazeUnitDrawEnabled .data.*.g_mazeRoadPropsEnabled
            .data.*.g_mazeWireframeEnabled .data.*.g_mazeUnitWallsEnabled))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeCullingSteps .data.*.g_mazeRouteDrawEnabled))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_mazeTerrainDrawEnabled))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeModelOverride))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_mazeUnitDrawDistance))
        KEEP(*/shadow_dc.cpp.obj(.data.*.g_mazeRetainedValue))
        KEEP(*/conversation_index_dc.cpp.obj(.data.*))
        KEEP(*/conversation.cpp.obj(.data.*.g_conversationResources .data.*.g_currentDialogue))
        KEEP(*/warning.cpp.obj(.data.*.warnBaseColour))
        KEEP(*/warning.cpp.obj(
            .data.*.warnColour .data.*.warnTargetColour .data.*.warnId .data.*.warnValue .data.*.warnState
            .data.*.warnRetireFrames))
        KEEP(*/warning.cpp.obj(
            .data.*.warnMessage .data.*.warnLeft .data.*.warnLine .data.*.warnCursor .data.*.warnLineSlot))
        KEEP(*/warning.cpp.obj(.data.*.warnRow .data.*.warnOpenFrame .data.*.warnFrameLeft))
        KEEP(*/warning.cpp.obj(.data.*.warnFrameTop .data.*.warnFrameRight .data.*.warnFrameBottom))
        . = 0x5ccf8;   KEEP(*/warning.cpp.obj(.data.*))
        . = 0x5cd2c;   KEEP(*/moves_scroll.cpp.obj(.data.*.moveLearnedTask))
        KEEP(*/moves_scroll.cpp.obj(.data.*.moveAndTelopSprite))
        KEEP(*/moves_scroll.cpp.obj(.data.*.moveLearnedTextures))
        . = 0x5cd5c;   KEEP(*/moves_scroll.cpp.obj(.data.*.moveLearnedReserved .data.*.moveLearnedSavedHelp))
        . = 0x5cd60;   KEEP(*/moves_scroll.cpp.obj(.data.*.pendingLearnedMove))
        KEEP(*/moves_scroll.cpp.obj(.data.*.pendingLearnedCategory))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.g_fightMoveTrainingGains))
        KEEP(*/moves_scroll.cpp.obj(.data.*.moveLearnedSoundDelay))
        . = 0x5ce58;   KEEP(*/extra_telop.cpp.obj(.data.*))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiAudio))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiLegacyState .data.*.wazamakiSavedNpcLoadState))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamaki .data.*.wazamakiTask .data.*.wazamakiRepeatDelay))
        . = 0x5d03c;   KEEP(*/moves_scroll.cpp.obj(
            .data.*.wazamakiSavedControlEnabled .data.*.wazamakiTextures .data.*.wazamakiNameSurfaces
            .data.*.wazamakiNameLengths))
        . = 0x5d2e0;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiNameSprite))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiInputSprite .data.*.wazamakiSelectedRow))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiFirstVisible .data.*.wazamakiRowBar .data.*.wazamakiStatisticBar))
        KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiStatisticSurfaces))
        . = 0x5d380;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiStatisticLabel .data.*.wazamakiCriticalFrames))
        . = 0x5d3ac;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiCriticalSprite .data.*.wazamakiDividerBar .data.*.wazamakiPreview))
        KEEP(*/moves_scroll.cpp.obj(
            .data.*.wazamakiBackgroundSprite .data.*.wazamakiScrollSprites .data.*.wazamakiDescription))
        KEEP(*/weather_execution_dc.cpp.obj(.data.*.g_weatherClipCameraPosition))
        KEEP(*/weather_clip_dc.cpp.obj(.data.*.weatherClipSets))
        KEEP(*/weather_execution_dc.cpp.obj(.data.*.g_weatherOverrideState .data.*.g_weatherReservedOverrides))
        KEEP(*/weather_rain_dc.cpp.obj(.data.*.weatherRainSpawnLimit .data.*.weatherSecondaryRainParameter))
        KEEP(*/weather_rain_dc.cpp.obj(
            .data.*.weatherRippleSpawnLimit .data.*.weatherParticleResourceTask .data.*.weatherWarState))
        KEEP(*/weather_rain_dc.cpp.obj(.data.*.g_currentWeatherForceFlag .data.*.weatherGroupList))
        KEEP(*/weather_fixc_dc.cpp.obj(.data.*.weatherDrawBudgetEnabled .data.*.weatherDrawBudgetRemaining))
        KEEP(*/weather_timeline_dc.cpp.obj(.data.*.g_weatherDefinitionFile))
        KEEP(*/weather_timeline_dc.cpp.obj(.data.*.g_weatherChannelOverrides))
        KEEP(*/weather_rain_dc.cpp.obj(.data.*.weatherParticleGroundCameraPosition))
        KEEP(*/window_dc.cpp.obj(.data.*.fontRuntimeData))
        KEEP(*/window_dc.cpp.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(.data.*.waterQueryPosition .data.*.waterCandidates .data.*.waterSurfacePositions))
        . = 0x5e450;   KEEP(*/mt7_geometry.cpp.obj(.data.*.geometryLightCount .data.*.geometryLights))
        . = 0x60054;   KEEP(*/mt7_geometry.cpp.obj(.data.*.g_fftForwardTwiddles .data.*.g_fftBackwardTwiddles))
        . = 0x60258;   KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7ScreenComposeMatrix))
        . = 0x602a0;   KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7PacketScratch))
        . = 0x603e0;   KEEP(*/sdk.cpp.obj(.data.*.g_graphicsState))
        . = 0x60458;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_defaultTextureSurface))
        KEEP(*/palette_dc.cpp.obj(.data.*.g_paletteBlockMasks))
        . = 0x6049c;  KEEP(*/nj_globals.cpp.obj(.data.*.g_frontBuffer))
        . = 0x604c4;  KEEP(*/nj_globals.cpp.obj(.data.*.g_backBuffer))
        . = 0x6052c;   KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenFontGlyphSize))
        . = 0x60530;   KEEP(*/debug_screen_dc.cpp.obj(
            .data.*.g_debugScreenFontTextureIndex .data.*.g_debugScreenFontUvOrigin
            .data.*.g_debugScreenFontUvWidth))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenFontUvStep))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenPrintHeader .data.*.g_debugScreenFontSurface))
        . = 0x60580;   KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenFontUvs))
        . = 0x60788;   KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ProjectionTransform))
        KEEP(*/aica_driver_dc.c.obj(
            .data.g_aicaCommandBusy .data.g_aicaCommandWritePointer .data.g_aicaDriverWork
            .data.g_aicaBankDataBegin .data.g_aicaMemoryTable .data.g_aicaRamSize
            .data.g_aicaBankBytesLoaded .data.g_aicaStreamBufferBytes))
        KEEP(*/aica_stream_dc.c.obj(.data.g_aicaDmaTransferMode))
        KEEP(*/aica_stream_dc.c.obj(.data.g_aicaDmaState))
        KEEP(*/aica_driver_dc.c.obj(
            .data.g_aicaDriverVersion .data.bankUploadWork .data.g_aicaUploadWork .data.g_aicaBankRegions))
        KEEP(*/aica_stream_dc.c.obj(.data.g_aicaDmaWork))
        KEEP(*/aica_stream_dc.c.obj(
            .data.g_aicaDmaQueue .data.g_aicaDmaQueueWrite .data.g_aicaDmaQueueRead .data.g_aicaDmaHandle))
        KEEP(*/gd_core.c.obj(.data.gdReadSpeed))
        KEEP(*/gd_core.c.obj(.data.gdStandby))
        KEEP(*/gd_core.c.obj(.data.gdRetries))
        KEEP(*/gd_core.c.obj(.data.gdVersion))
        KEEP(*/gd_core.c.obj(.data.gdMountDirectory))
        KEEP(*/gd_core.c.obj(.data.gdDiscRoot))
        KEEP(*/gd_play.c.obj(.data.gdPlayKind))
        KEEP(*/gd_play.c.obj(.data.gdPlayFirst))
        KEEP(*/gd_play.c.obj(.data.gdPlayLast))
        KEEP(*/gd_play.c.obj(.data.gdPlayRepeat))
        KEEP(*/gd_play.c.obj(.data.gdPlayFlags))
        KEEP(*/gd_play.c.obj(.data.gdPauseFlags))
        KEEP(*/mpapi.c.obj(.data.mpdrvMessage))
        KEEP(*/pdconvert.c.obj(.data.pdgAnalogL))
        KEEP(*/pdconvert.c.obj(.data.pdgAnalogR))
        KEEP(*/peripheral.c.obj(.data.pdgLeftTrigger))
        KEEP(*/peripheral.c.obj(.data.pdgRightTrigger))
        KEEP(*/sh4tmr.c.obj(.bss))
        KEEP(*/sycache.c.obj(.bss))
        . = 0x60ba8;  KEEP(*/vmsapi.c.obj(.data.buPreviousDrives))
        KEEP(*/vmsapi.c.obj(.data.buCurrentDrives))
        KEEP(*/vmsapi.c.obj(.data.buPendingMount))
        KEEP(*/vmsapi.c.obj(.data.buPendingUnmount))
        KEEP(*/vmsfib.c.obj(.data.vmsfbServer))
        KEEP(*/vmsphys.c.obj(.data.vmsfsMessage))
        . = 0x60dbc;   KEEP(*/vmsphys.c.obj(.data.vmsfsMediaInfo))
        . = 0x6101c;   KEEP(*/vmsphys.c.obj(.data.vmsfsFiles))
        . = 0x6125c;   KEEP(*/vmsphys.c.obj(.data.vmsfsFileCount))
        KEEP(*/vmsphys.c.obj(.data.vmsfsFileError))
        KEEP(*/vmsphys.c.obj(.data.vmsfsDriveCount))
        KEEP(*/vmsphys.c.obj(.data.vmsfsFormatBuffer))
        . = 0x62268;   KEEP(*/vmsphys.c.obj(.data.vmsfsConnectBuffer))
        . = 0x62468;    KEEP(*/flash.c.obj(.bss))
        . = 0x624dc;   KEEP(*/rfserver.c.obj(.data.rfServers))
        . = 0x63fd4;
        KEEP(*/rfserver.c.obj(.data.rfCurrentServer))
        KEEP(*/rfserver.c.obj(.data.rfPreviousServer))
        KEEP(*/rfserver.c.obj(.data.rfServerCount))
        KEEP(*/syintdump.c.obj(.data))
        KEEP(*/syintscif.c.obj(.data.syIntAdrChk_sci))
        KEEP(*/syintscif.c.obj(.data.syIntAdrChk_scif))
        KEEP(*/syintscif.c.obj(.data.syIntAdrChk_port))
        KEEP(*/kmvertex.c.obj(.bss))
        . = 0x64064;  KEEP(*/kmvtxbuf.c.obj(.bss))
        . = 0x640d8;
        KEEP(*/fballoc.c.obj(.bss))
        . = 0x830d8;   KEEP(*/platform/dc/dma.c.obj(.bss))
        KEEP(*/platform/dc/interupt.c.obj(.data.kmiSkipVSyncWait))
        KEEP(*/platform/dc/interupt.c.obj(.data.kmiRenderActive))
        KEEP(*/platform/dc/interupt.c.obj(.data.kmiRenderStarted))
        KEEP(*/platform/dc/interupt.c.obj(.data.kmiCurrentField))
        KEEP(*/face_mouth_shapes_dc.cpp.obj(.data.*))
        KEEP(*/longjmp.obj.elf(.bss))
        KEEP(*/strtok.c.obj(.bss))
        . = 0x8331c;   KEEP(*/hlib.cpp.obj(.data.*.CurrentTask))
        . = 0x8332c;   KEEP(*/backup_metadata_dc.cpp.obj(.data.*.g_gameSaveMetadataBuffer .data.*.g_importedSaveMetadataBuffer))
        . = 0x8392c;   KEEP(*/save.cpp.obj(.data.*.systemSaveImage .data.*.gameSaveImage))
        . = 0x8652c;   KEEP(*/backup_metadata_dc.cpp.obj(.data.*))
        . = 0x86730;   KEEP(*/camera_conversation_dc.cpp.obj(.data.*.conversationPacketScratch))
        KEEP(*/camera_conversation_dc.cpp.obj(.data.*))
        . = 0x8691c;   KEEP(*/character_dc.cpp.obj(.data.*.g_charaCoreName))
        KEEP(*/directory_cache.cpp.obj(.data.*))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorCollisionSecondary .data.*.g_doorCameraStartTarget))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorCollisionPrimary .data.*.g_doorCameraDuration .data.*.g_doorCameraStartPosition))
        KEEP(*/door_control_dc.cpp.obj(
            .data.*.g_doorPreviousCameraState .data.*.g_doorCameraEndPosition .data.*.g_doorEntrySubject))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorCameraFrame .data.*.g_doorCameraEndTarget))
        KEEP(*/door_control_dc.cpp.obj(.data.*.g_doorIngress))
        KEEP(*/door_state_dc.cpp.obj(.data.*))
        KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_smokeEffects .data.*.sakuraColour .data.*.sakuraState))
        . = 0x86c68;   KEEP(*/s2/particle_effects.cpp.obj(.data.*.g_smokeFftData))
        . = 0x86c74;   KEEP(*/weather_clip_dc.cpp.obj(.data.*.scenarioWindowRecord))
        . = 0x86c7c;   KEEP(*/file_loader_dc.cpp.obj(.data.*.g_discTrayCheckDisabled .data.*.g_discDirectoryError))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_discFileResult))
        KEEP(*/flag_sequence_dc.cpp.obj(.data.*))
        KEEP(*/s2/fog.cpp.obj(.data.*.g_fogIntensityTable))
        . = 0x86f10;   KEEP(*/s2/fog.cpp.obj(.data.*))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioLookCameraState))
        . = 0x86f38;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.scenarioHardBusy))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioFollowPromptShown))
        KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_scenarioTalkPromptResumed))
        KEEP(*/map_characters_dc.cpp.obj(.data.*.g_worldDrawingEnabled))
        . = 0x86f4c;   KEEP(*/scenario_control_dc.cpp.obj(.data.*.g_currentShenmue1SaveAreaId))
        KEEP(*/system_modules_dc.cpp.obj(.data.*.g_gamePauseState))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_vertexBufferUsage))
        . = 0x86f6c;   KEEP(*/frame_dc.cpp.obj(.data.*.g_renderCallbackState))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_gameSystemsInitialized .data.*.g_frameMicrosecondsHistory))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_savedFrameRateVblankInterval .data.*.g_previousFrameTimer))
        KEEP(*/hand_staging_dc.cpp.obj(.data.*))
        KEEP(*/hand_state_dc.cpp.obj(.data.*.handProbeWork))
        KEEP(*/hand_state_dc.cpp.obj(.data.*))
        KEEP(*/lens_flare_dc.cpp.obj(.data.*))
        KEEP(*/lighting.cpp.obj(.data.*.g_lightRuntimeEntries))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*.g_selectedLightIndices))
        KEEP(*/lighting.cpp.obj(.data.*.g_lightDefinitions))
        KEEP(*/lighting_task_dc.cpp.obj(.data.*))
        KEEP(*/lighting.cpp.obj(.data.*.g_selectedLights))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomGeneratedCount))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomActiveFlag .data.*.roomPlacements))
        KEEP(*/frame_dc.cpp.obj(.data.*.roomEntityLights))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_magicRoomSeedBase .data.*.g_magicRoomSeed))
        KEEP(*/frame_dc.cpp.obj(.data.*.g_vertexBufferHighWater))
        KEEP(*/face_controller_dc.cpp.obj(.data.*.g_facialFocusTarget))
        KEEP(*/map_characters_dc.cpp.obj(.data.*))
        KEEP(*/face_controller_dc.cpp.obj(.data.*))
        . = 0x8af98;   KEEP(*/maze.cpp.obj(.data.*.g_currentMazeUnits))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeRoadBlocks .data.*.g_mazeUnitModels .data.*.g_mazeVisibleCandidates))
        KEEP(*/maze.cpp.obj(.data.*.g_currentMazeRoads))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeMarkers))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeMarkerCount .data.*.g_mazeMediumModels))
        KEEP(*/maze.cpp.obj(.data.*.MUZT_Data .data.*.mazeUnitModelUsed))
        KEEP(*/maze.cpp.obj(.data.*.g_mazeViewTransform))
        KEEP(*/maze.cpp.obj(.data.*.mazePackage))
        KEEP(*/maze.cpp.obj(.data.*.g_mazePartitionCount .data.*.mazeLinks))
        KEEP(*/maze.cpp.obj(.data.*.g_mazePartitions))
        KEEP(*/maze.cpp.obj(.data.*.mazeRouteBuffer))
        . = 0x8ba20;   KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.g_characterSkinBoneSources))
        . = 0x8ba40;   KEEP(*/model_vertex_links_dc.cpp.obj(
            .data.*.g_characterParentRelativeTransform .data.*.g_characterVertexBlendTransform))
        KEEP(*/model_vertex_links_dc.cpp.obj(.data.*.g_characterNodeRelativeTransform))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_motionData))
        KEEP(*/motion_work_dc.cpp.obj(.data.*.g_mtwkCurrentIsRyo))
        KEEP(*/motion_frame.cpp.obj(.data.*.g_motionLayerEvaluated))
        KEEP(*/motion_frame.cpp.obj(.data.*))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*.g_battleMotionData))
        . = 0x8bb2e;   KEEP(*/character_dc.cpp.obj(.data.*))
        . = 0x8bb38;   KEEP(*/magic_room_generation.cpp.obj(.data.*.roomTransformReflection))
        KEEP(*/magic_room_generation.cpp.obj(.data.*))
        KEEP(*/navigation.cpp.obj(.data.*.g_savedNaviMarkers .data.*.g_savedNaviTrail))
        KEEP(*/input_dc.cpp.obj(.data.*.g_peripheralSnapshotTiming))
        KEEP(*/input_dc.cpp.obj(.data.*.g_peripheralInputSnapshots))
        KEEP(*/npc_data_dc.c.obj(.data.npcWaitFrames .data.npcMotionClipFrames .data.npcRouteOrigin))
        KEEP(*/npc_data_dc.c.obj(.data.npcMotionClipFrameCounts))
        KEEP(*/npc_data_dc.c.obj(.data.npcHumanIndex .data.npcMotionClipBoneCounts))
        KEEP(*/npc_data_dc.c.obj(.data.npcHumanSlots .data.npcAuthoredEntryCount .data.npcScheduleFloor))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcPlayerPosition))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcPlayerCenter))
        KEEP(*/npc_data_dc.c.obj(.data.npcRouteTableReady))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcHalfHourWeatherForecast))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcPlayerDisplacement .data.*.npcPlayerSearchRequested))
        KEEP(*/npc_data_dc.c.obj(.data.npcEntryCapacity))
        KEEP(*/npc_data_dc.c.obj(.data.npcPoolMinimum))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcCurrentDateTime))
        . = 0x8c6e0;   KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcRouteBuildCount))
        KEEP(*/npc_data_dc.c.obj(.data.npcCrowdHead))
        KEEP(*/npc_data_dc.c.obj(.data.npcRouteEntryCount .data.npcActiveStreamCost))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcCloudyState))
        KEEP(*/npc_data_dc.c.obj(.data.npcViewVisibilityCallback))
        KEEP(*/npc_data_dc.c.obj(.data.npcCrowdBookmark))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcPlayerRadius))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcCrowdPhase))
        KEEP(*/npc_package_streaming.cpp.obj(.data.*.npcNearbyDoor))
        . = 0x8c708;   KEEP(*/npc_package_streaming.cpp.obj(.data.*))
        KEEP(*/npc_package_schedule.cpp.obj(.data.*.npcEndOfDayWeatherForecast))
        KEEP(*/npc_data_dc.c.obj(.data.npcPoolTarget .data.npcTransitionRuntimeSlots))
        KEEP(*/npc_package_transition.cpp.obj(.data.*))
        KEEP(*/map_draw_dc.cpp.obj(.data.*))
        KEEP(*/prop_draw_dc.cpp.obj(.data.*))
        KEEP(*/title.cpp.obj(.data.*.omakeSelection))
        KEEP(*/input_dc.cpp.obj(.data.*))
        KEEP(*/pak_dc.cpp.obj(
            .data.*.pakReadSize .data.*.pakReadName .data.*.pakReadData .data.*.pakReadHeaderCount
            .data.*.pakReadAllocationSize .data.*.pakReadBytes))
        KEEP(*/ui_state_dc.cpp.obj(.data.*.g_helpIconState))
        KEEP(*/player_state_dc.cpp.obj(.data.*.g_playerRuntimeResetWord0 .data.*.g_playerRuntimeResetWord2))
        KEEP(*/player_state_dc.cpp.obj(.data.*))
        . = 0x8c8f4;   KEEP(*/party_companion.cpp.obj(.data.*.s_partyCompanionTransition))
        . = 0x8c914;   KEEP(*/story_state.cpp.obj(.data.*.facialModelCache))
        KEEP(*/npc_package_routes.cpp.obj(.data.*.npcRouteAvoidanceCandidates))
        KEEP(*/npc_package_routes.cpp.obj(.data.*.npcRouteAvoidanceFirst .data.*.npcRouteAvoidanceLast))
        KEEP(*/debug.cpp.obj(.bss))
        . = 0x8cc00;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_capsuleStock))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_inventoryItemStates .data.*.g_photoStock))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_keyItemStock))
        KEEP(*/save_load_dc.cpp.obj(.data.*.g_moveSkillBank2))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_playerResetCounter))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_transferredYen .data.*.g_playerSaveSelections))
        . = 0x8d0f0;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_moveStock))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_combatStatistics))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_playerRetainedResetWords))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_minigameScores))
        KEEP(*/save_load_dc.cpp.obj(.data.*.g_moveSkillBank3))
        . = 0x8e228;   KEEP(*/player_config_dc.cpp.obj(.data.*.g_completedGameCount))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_pawnStock))
        KEEP(*/ui_legacy_icons.cpp.obj(.data.*.g_mapStock))
        KEEP(*/save_load_dc.cpp.obj(.data.*))
        KEEP(*/player_config_dc.cpp.obj(
            .data.*.g_playerRetainedResetStorage .data.*.g_playerSelectionCounter
            .data.*.g_mgOtoshidamaFlag))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorCameraKeyCursor))
        KEEP(*/author_controller_dc.cpp.obj(.data.*.g_authorHandIndices))
        KEEP(*/author_controller_dc.cpp.obj(
            .data.*.g_authorHandCommands .data.*.g_authorCameraKeysRemaining
            .data.*.g_authorDynamicCommandHeads))
        KEEP(*/author_controller_dc.cpp.obj(.data.*))
        KEEP(*/screen_film.cpp.obj(.data.*))
        KEEP(*/search_state_dc.cpp.obj(.data.*.selectedSearchName .data.*.searchLightConfigPending))
        KEEP(*/search_state_dc.cpp.obj(.data.*.g_searchCharacterFallback))
        KEEP(*/file_loader_dc.cpp.obj(.data.*.g_simmError))
        . = 0x8e860;   KEEP(*/sound_table_dc.cpp.obj(.data.*))
        . = 0x8e8a0;   KEEP(*/sound_program.cpp.obj(
            .data.*.g_soundBankNames .data.*.g_soundBankAllocations .data.*.g_soundBankLoadStates))
        KEEP(*/ui_credits.cpp.obj(.data.*))
        KEEP(*/load_title.cpp.obj(.data.*))
        KEEP(*/load_title_dc.cpp.obj(.data.*.g_loadTitleAlpha))
        . = 0x8e960;   KEEP(*/ui_legacy_icons.cpp.obj(.data.*.collectionSpriteOwners))
        KEEP(*/legacy_sprite_slot.cpp.obj(.data.*))
        KEEP(*/texture_dc.cpp.obj(.data.*.g_namedTextureCells))
        KEEP(*/pak_dc.cpp.obj(.data.*.g_mstsValue1))
        . = 0x8e9f0;   KEEP(*/texture_dc.cpp.obj(.data.*.textureCacheStorage))
        . = 0x9f56c;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiRubySurfaces))
        . = 0x9f8c8;   KEEP(*/lighting.cpp.obj(.data.*.g_savedLightColours))
        . = 0xa1b44;   KEEP(*/lighting_publication_dc.cpp.obj(.rodata.*))
        . = 0xa1ba0;   KEEP(*/lighting_publication_dc.cpp.obj(.data.*))
        . = 0xa3580;   KEEP(*/texture_dc.cpp.obj(.data.*.g_namedTextureBank1))
        KEEP(*/texture_motion.cpp.obj(.data.*))
        KEEP(*/texture_dc.cpp.obj(.data.*.g_namedTextureBank))
        KEEP(*/pak_dc.cpp.obj(.data.*.g_mstsValue0))
        . = 0xa3590;   KEEP(*/texture_dc.cpp.obj(.data.*.g_namedTextureBank0))
        KEEP(*/texture_dc.cpp.obj(.data.*))
        KEEP(*/pak_dc.cpp.obj(.data.*))
        . = 0xa359c;   KEEP(*/calendar_dc.cpp.obj(.data.*.g_realSecondsToGameMinute))
        KEEP(*/calendar_dc.cpp.obj(.data.*))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotHeightOffset .data.*.legacySpriteSlotColour))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotRotation))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotWidthOffset))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotScaleY))
        KEEP(*/legacy_sprite.cpp.obj(.data.*.legacySpriteSlotScaleX .data.*.legacySpriteSlotSecondaryColour))
        KEEP(*/tree.cpp.obj(.data.*))
        KEEP(*/fight_collision.cpp.obj(.data.*))
        KEEP(*/fight.cpp.obj(.data.*.blurModelPreviousFlag))
        KEEP(*/fight.cpp.obj(.data.*.g_FGEN_count))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_fightActive))
        . = 0xa3640;   KEEP(*/fight.cpp.obj(.data.*.g_fightLoadWidth))
        KEEP(*/sound_program.cpp.obj(.data.*.blurModelFlag))
        . = 0xa3644;   KEEP(*/fight.cpp.obj(.data.*.g_fightLoadHeight))
        KEEP(*/player_config_dc.cpp.obj(.data.*.g_fightUiActive))
        . = 0xa3648;   KEEP(*/fight.cpp.obj(.data.*.g_pFightStage))
        . = 0xa3650;   KEEP(*/motion_fallback_dc.cpp.obj(.data.*))
        KEEP(*/motion_registry_dc.cpp.obj(.data.*))
        KEEP(*/fight_stage.cpp.obj(.data.*))
        KEEP(*/fight_motion.cpp.obj(.data.*))
        . = 0xa36e4;   KEEP(*/fight_dialogue.cpp.obj(.data.*))
        KEEP(*/battle_qte_sprites.cpp.obj(.data.*))
        KEEP(*/fight.cpp.obj(.data.*))
        . = 0xa3720;   KEEP(*/shadow_dc.cpp.obj(.data.*.g_mazeAuxiliaryWord))
        KEEP(*/conversation.cpp.obj(.data.*))
        KEEP(*/moves_scroll.cpp.obj(.data.*.g_moveUiClockAndNavigationHold))
        . = 0xa3840;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiLegGroups))
        . = 0xa38c0;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiThrowGroups))
        . = 0xa3930;   KEEP(*/moves_scroll.cpp.obj(.data.*.wazamakiHandGroups))
        KEEP(*/weather_execution_dc.cpp.obj(.data.*.g_weatherTables))
        KEEP(*/weather_execution_dc.cpp.obj(.data.*.g_weatherExecution))
        KEEP(*/weather_light_dc.cpp.obj(.data.*))
        . = 0xa3afc;   KEEP(*/weather_execution_dc.cpp.obj(.data.*.weatherRippleLifetimeStep))
        KEEP(*/weather_rain_dc.cpp.obj(.data.*))
        KEEP(*/weather_execution_dc.cpp.obj(.data.*.weatherRippleLifetimeScale))
        KEEP(*/weather_fixc_dc.cpp.obj(.data.*))
        KEEP(*/weather_texture.cpp.obj(.data.*))
        KEEP(*/weather_noise_dc.cpp.obj(.data.*.totalWindProfileWeight .data.*.windImpulseLutIndex))
        KEEP(*/weather_noise_dc.cpp.obj(.data.*))
        KEEP(*/effect_fft.cpp.obj(.data.*))
        KEEP(*/particle_simulation.cpp.obj(.data.*))
        KEEP(*/particle_parameters.cpp.obj(.data.*.g_particleChannels))
        KEEP(*/particle_parameters.cpp.obj(.data.*))
        KEEP(*/shadow_dc.cpp.obj(
            .data.*.g_waveLightAmbient .data.*.g_waveLightDirection .data.*.waterSurfaceCell
            .data.*.waterSurfaceQuery))
        KEEP(*/shadow_dc.cpp.obj(.data.*.waveState))
        . = 0xa69b4;   KEEP(*/model_texture_coordinates_dc.cpp.obj(.data.*))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionAnimFlags))
        . = 0xa69c0;   KEEP(*/motion_work_dc.cpp.obj(.data.*))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionRigBoneId))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionCurrentAnimTime .data.*.g_motionInitFlags))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionMaximumAnimTime .data.*.g_motionInterpolationType))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionPreviousAnimTime .data.*.g_motionWideKeyCounts))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionKeyCounts))
        . = 0xa69e8;   KEEP(*/motion_rig.cpp.obj(.data.*.g_motionOverrideBakeTransform))
        KEEP(*/motion_rig.cpp.obj(.data.*.g_motionOverrideRootTransform))
        KEEP(*/motion_rig.cpp.obj(.data.*))
        . = 0xa6a6c;   KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7PaletteData))
        KEEP(*/graphics_dc.cpp.obj(.data.*.g_modifierVolumeMode .data.*.g_modifierVolumeListControl))
        KEEP(*/mt7_materials.cpp.obj(.data.*.g_mt7SpecularLookup))
        KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7AlternateLighting))
        KEEP(*/texture_cache_dc.cpp.obj(.bss))
        . = 0xaad80;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_pvrTextureHeader))
        . = 0xaad9c;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_sequentialTextureStatus))
        . = 0xaadb4;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_textureCacheSlotMasks))
        KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_textureIndexMap))
        . = 0xaadbc;  KEEP(*/nj_globals.cpp.obj(.data.*.g_vgaMode))
        . = 0xaadc0;  KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_defaultTextureSurfaceInitialized))
        . = 0xaadc4;
        KEEP(*/sdk.cpp.obj(.data.*.g_systemMetrics))
        . = 0xaae94;   KEEP(*/sdk.cpp.obj(.data.*.g_waitVsyncCount))
        . = 0xaae98;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ExtendedPAL))
        . = 0xaae9c;
        KEEP(*/sdk.cpp.obj(.data.*.g_timerMicrosecondsPerTick))
        KEEP(*/sdk.cpp.obj(.data.*.g_vertexBufferBaselines))
        . = 0xaaeb4;  KEEP(*/nj_globals.cpp.obj(.data.*.g_renderBufferCount))
        . = 0xaaeb8;  KEEP(*/nj_globals.cpp.obj(.data.*.g_timerStart))
        . = 0xaaebc;  KEEP(*/nj_globals.cpp.obj(.data.*.g_frameBufferSurfaces))
        . = 0xaaec4;
        KEEP(*/sdk.cpp.obj(.data.*.g_polygonContextState))
        . = 0xaaed8;  KEEP(*/nj_globals.cpp.obj(.data.*.g_newPvrRevision))
        . = 0xaaf3c;   KEEP(*/mt7_materials.cpp.obj(.data.*))
        . = 0xaaf44;   KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7FramebufferFormat))
        . = 0xaaf48;  KEEP(*/sdk.cpp.obj(.data.*.g_punchThroughBufferBytes))
        . = 0xaaf4c;
        KEEP(*/graphics_dc.cpp.obj(.data.*.g_printCharacterHeight))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenText))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenLineOrigin))
        KEEP(*/sdk.cpp.obj(.data.*.g_printFlags))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenPrintY))
        KEEP(*/graphics_dc.cpp.obj(.data.*.g_printCharacterWidth))
        KEEP(*/debug_screen_dc.cpp.obj(.data.*.g_debugScreenPrintX))
        . = 0xab198;   KEEP(*/mt7_draw.cpp.obj(.data.*.g_mt7LightingParameters))
        . = 0xab1c4;   KEEP(*/sdk.cpp.obj(.data.*.g_defaultContext))
        . = 0xab7c4;   KEEP(*/sdk.cpp.obj(.data.*.g_graphicsWorkspaceBackStack))
        . = 0xab898;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_textureCacheSurfaceCount))
        . = 0xab8f8;   KEEP(*/sdk.cpp.obj(.data.*.g_graphicsWorkspaceFrontStack))
        KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_textureCacheSurfaces))
        . = 0xab9c4;   KEEP(*/sdk.cpp.obj(.data.*.g_retainedMatrixFlags))
        . = 0xaba8c;   KEEP(*/sdk.cpp.obj(.data.*.g_contextFlags))
        . = 0xabab8;   KEEP(*/sdk.cpp.obj(.data.*.g_backgroundContext))
        . = 0xabd80;   KEEP(*/sdk.cpp.obj(.data.*.g_retainedMatrices))
        . = 0xaef80;   KEEP(*/sdk.cpp.obj(.data.*.g_renderSubmissionActive))
        KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_boundTextureCacheSurface))
        . = 0xaef88;   KEEP(*/sdk.cpp.obj(.data.*.g_textureFlags))
        . = 0xaef8c;   KEEP(*/texture_cache_dc.cpp.obj(.data.*.g_textureCreationCount))
        . = 0xaef90;   KEEP(*/sdk.cpp.obj(.data.*.g_backgroundParameters))
        . = 0xaefa0;   KEEP(*/mt7_prepare.cpp.obj(.data.*))
        . = 0xaefa4;   KEEP(*/sdk.cpp.obj(.data.*.g_backgroundColour))
        . = 0xaefb4;   KEEP(*/sdk.cpp.obj(.data.*.g_displayFlags))
        . = 0xaefb8;  KEEP(*/nj_globals.cpp.obj(.data.*.g_display))
        . = 0xaefc4;
        KEEP(*/model_render_dc.cpp.obj(.data.*.g_mt7DrawControls))
        KEEP(*/sdk.cpp.obj(
            .data.*.g_lightRecords .data.*.g_ambientLight .data.*.g_suspendedLightEnabled
            .data.*.g_suspendedLightColours))
        KEEP(*/matrix_stack.cpp.obj(.data.*.g_CurrentMatrixStackIdx))
        . = ALIGN(4);  KEEP(*/matrix_stack.cpp.obj(.data.*.g_temporaryMatrixStack2))
        . = 0xafce0;   KEEP(*/matrix_stack.cpp.obj(.data.*.g_matrixStack))
        KEEP(*/matrix_stack.cpp.obj(.data.*.g_temporaryMatrixStack1))
        . = 0xafdd0;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ViewportWidth))
        . = 0xafdd8;
        KEEP(*/mt7_draw.cpp.obj(.data.*))
        . = 0xafe18;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ViewportX))
        . = 0xafe20;
        KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7UnmirroredScreenTransform))
        KEEP(*/matrix_stack.cpp.obj(.data.*.g_worldToViewMatrix))
        . = 0xafea0;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ViewportHeight))
        . = 0xafea4;  KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ViewportY))
        . = 0xafea8;
        KEEP(*/matrix_stack.cpp.obj(.data.*.g_worldToScreenMatrix))
        KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7HorizontalClipScale))
        KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ViewportTransform))
        . = 0xaff30;   KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7ProjectionFrustumPlanes))
        KEEP(*/mt7_projection.cpp.obj(.data.*.g_mt7VerticalClipScale))
        KEEP(*/aica_stream_dc.c.obj(.data.*))
        KEEP(*/aica_driver_dc.c.obj(.data.*))
        KEEP(*/kdapi.c.obj(.data.kdgFlashCount))
        KEEP(*/kdapi.c.obj(.data.kdCallbacks))
        . = 0xb02a0;   KEEP(*/kdapi.c.obj(.data.kdgDmaCount))
        KEEP(*/kdapi.c.obj(.data.kdChains))
        KEEP(*/kdapi.c.obj(.data.kdgGunLastTrigger))
        KEEP(*/kdapi.c.obj(.data.kdDevices))
        . = 0xb04f8;   KEEP(*/kdapi.c.obj(.data.kdgDmaType))
        KEEP(*/kdapi.c.obj(.data.kdgSendTimeout))
        KEEP(*/kdapi.c.obj(.data.kdgGunTrigger))
        KEEP(*/kdapi.c.obj(.data.kdSystemInfo))
        KEEP(*/kdapi.c.obj(.data.kdgSendIndex))
        KEEP(*/kdapi.c.obj(.data.kdgGunLatchedPort))
        KEEP(*/kdapi.c.obj(.data.kdgGunReqPort))
        KEEP(*/kdapi.c.obj(.data.kdgHandler))
        KEEP(*/kdapi.c.obj(.data.kdgGunPosition))
        KEEP(*/kdapi.c.obj(.data.kdgGunReadPort))
        KEEP(*/kdapi.c.obj(.data.kdgErrFunc))
        KEEP(*/kdapi.c.obj(.data.kdgFlashFlag))
        . = 0xb05e4;  KEEP(*/kdapi.c.obj(.data.kdgBorder))
        KEEP(*/kdapi.c.obj(.data.kdgTimeoutCount))
        KEEP(*/kdapi.c.obj(.data.kdgGunCallback))
        KEEP(*/kdapi.c.obj(.data.kdgInitialized))
        KEEP(*/kdapi.c.obj(.data.kdgGunFrame))
        KEEP(*/peripheral.c.obj(.data.pdgVmsWork))
        . = 0xb0c34;   KEEP(*/mpgbl.c.obj(.data.mpdrvState))
        KEEP(*/mpgbl.c.obj(.data.mpdrvWork))
        . = 0xb1d34;   KEEP(*/pdmain.c.obj(.data.pdgKaedeInitFlag))
        KEEP(*/pdmain.c.obj(.data.pdgPerError))
        KEEP(*/pdmain.c.obj(.data.pdPeripherals))
        . = 0xb2278;   KEEP(*/pdmain.c.obj(.data.pdgThOff))
        KEEP(*/pdmain.c.obj(.data.pdgThOn))
        . = ALIGN(4);  KEEP(*/pdmain.c.obj(.data.pdgEnableSupport))
        KEEP(*/pdmain.c.obj(.data.pdgLogic))
        KEEP(*/pdmain.c.obj(.data.pdgGunMode))
        KEEP(*/pdtmr.c.obj(.data.pdgTmr))
        KEEP(*/syrtc.c.obj(.data))
        KEEP(*/sychain.c.obj(.data.*))
        KEEP(*/syg2.c.obj(.data.*))
        . = 0xb3734;  KEEP(*/vmsapi.c.obj(.data.buDriveMask))
        KEEP(*/vmsapi.c.obj(.data.buWork))
        KEEP(*/vmscmd.c.obj(.data.buVmsCmd))
        . = 0xb3b3c;   KEEP(*/vmscmd.c.obj(.data.buStack7))
        . = 0xb3f3c;   KEEP(*/vmscmd.c.obj(.data.buStack5))
        . = 0xb433c;   KEEP(*/vmscmd.c.obj(.data.buStack3))
        . = 0xb473c;   KEEP(*/vmscmd.c.obj(.data.buStack1))
        . = 0xb4b3c;   KEEP(*/vmscmd.c.obj(.data.buLastError))
        KEEP(*/vmscmd.c.obj(.data.buStack0))
        . = 0xb4f5c;   KEEP(*/vmscmd.c.obj(.data.buStack4))
        . = 0xb535c;   KEEP(*/vmscmd.c.obj(.data.buStack6))
        . = 0xb575c;   KEEP(*/vmscmd.c.obj(.data.buStack2))
        . = 0xb5b5c;   KEEP(*/vmsfile.c.obj(.bss))
        . = 0xb9b5c;   KEEP(*/vmsphys.c.obj(.data.vmsfsDriverWork))
        KEEP(*/vmsphys.c.obj(.data.vmsfsVolumes))
        . = 0xba610;   KEEP(*/vmsphys.c.obj(.data.vmsfsDriver))
        KEEP(*/vmsphys.c.obj(.data.vmsfsMediaState))
        KEEP(*/sysq.c.obj(.data.sygSqMmuTAFIFO_POLYEntry .data.sygSqMmuTAFIFO_YUVEntry))
        KEEP(*/sysq.c.obj(.data.*))
        . = 0xba698;
        KEEP(*/vms_rw.c.obj(.data.vmsfsRetryCount))
        . = 0xba69c;  KEEP(*/kmdata.c.obj(.data.kmiTextureRenderParam .data.kmiCurrentVertexBuff .data.kmiDstVertexBuffer))
        . = 0xba6bc;  KEEP(*/kmdata.c.obj(.data.kmiCurrentListType .data.kmiSystemConfig))
        . = 0xba728;  KEEP(*/kmdata.c.obj(.data.kmiVertexBuff .data.kmiCurrentListState .data.kmiBorderColor))
        . = 0xba740;  KEEP(*/kmdata.c.obj(.data.kmiDeviceExtension))
        . = ALIGN(4);
        KEEP(*/screen.cpp.obj(.data.*.g_screenTextureError))
        KEEP(*/polygon_dc.cpp.obj(.data.*))
        KEEP(*/screen.cpp.obj(.data.*))
        KEEP(*/_errno.obj.elf(.bss))
    }
}

_nl_model_scale = __Q37shenmue2dc3sdk.g_graphicsState + 0x28;
_mpdrv_set_arctrl = FUN_8c1f7b20;
_mpdrv_set_ft4ctrl = FUN_8c1f7be0;
_mpdrv_set_setcond = FUN_8c1f7ca0;
_mpdrv_set_transagain = FUN_8c1f7a60;
_mpdrv_frame_send = FUN_8c1f4680;
_njSetWaitVSyncFunction = _kmSetEORCallback;
_njSetBorderColor = _kmSetBorderColor;
__Q37shenmue2dc3sdk.g_mt7DisplayWidth = __Q37shenmue2dc3sdk.g_display + 4;
__Q37shenmue2dc3sdk.g_mt7DisplayHeight = __Q37shenmue2dc3sdk.g_display + 6;
__Q37shenmue2dc3sdk.g_mt7Supersampling = __Q37shenmue2dc3sdk.g_display + 10;
_njSetBackColor = _SetBackgroundColours__Q37shenmue2dc3sdkUlUlUl;
__nj_SystemConfigStruct_ = 0x8c30c85c;
__nj_screen_ = 0x8c30cde8;
__nj_current_matrix_ptr_ = 0x8c30cdfc;
__nj_base_matrix_ptr_ = 0x8c30ce00;
__nj_2d_clip_ = 0x8c30ce04;
__nj_near_clip_ = 0x8c30ce14;
__nj_far_clip_ = 0x8c30ce18;
__nj_scr_aspect_x_ = 0x8c30ce1c;
__nj_scr_aspect_y_ = 0x8c30ce20;
__nj_display_mode_ = 0x8c30ce24;
__nj_frame_mode_ = 0x8c30ce28;
__nj_waitvsync_count = 0x8c30ce2c;
__nj_control_3d_flag_ = 0x8c30ce30;
__nj_start_vertex_op = 0x8c30ce34;
__nj_start_vertex_om = 0x8c30ce38;
__nj_start_vertex_tp = 0x8c30ce3c;
__nj_start_vertex_tm = 0x8c30ce40;
__nj_start_vertex_pt = 0x8c30ce44;
__nj_frame_size_w = 0x8c30ce48;
__nj_frame_size_h = 0x8c30ce4c;
__nj_vertex_buf_ = 0x8c30ce50;
__nj_vertex_num_ = 0x8c30ce54;
__nj_calc_vertex_ = 0x8c30ce58;
__nj_calc_polygon_ = 0x8c30ce5c;
__nj_draw_polygon_ = 0x8c30ce60;
__nj_constant_attr_and_ = 0x8c30ce64;
__nj_constant_attr_or_ = 0x8c30ce68;
__nj_constant_material_ = 0x8c30ce6c;
__nj_cnk_blend_mode_ = 0x8c30ce7c;
__nj_vsync_count_ = 0x8c30ce80;
__nj_depth_near_ = 0x8c30ce84;
__nj_depth_far_ = 0x8c30ce88;
__nj_depth_range_ = 0x8c30ce8c;
__nj_vertex_offset_ = 0x8c30ce90;
__nj_depth_enable_ = 0x8c30ce94;
__nj_fatal_err_callback_ = 0x8c30ce98;
__nj_motion_camera_ = 0x8c30ce9c;
__nj_max_stack_size_ = 0x8c30cedc;
__nj_stack_size_ = 0x8c30cee0;
__nj_tex_count = 0x8c30cee4;
__nj_current_texture_path = 0x8c30cee8;
__nj_tex_max_free_size = 0x8c30cfe8;
__nj_texerr_ = 0x8c30cfec;
__nj_texture_buffer_st = 0x8c30d00c;
__nj_texture_buffer_max_size = 0x8c30d010;
__nj_eor_flag_ = 0x8c30d014;
__nj_eov_flag_ = 0x8c30d018;
__nj_render_flag_ = 0x8c30d01c;
__nj_palext_height_ratio_ = 0x8c30d020;
__nj_framebuffer_surface0_ = 0x8c30d024;
__nj_framebuffer_surface1_ = 0x8c30d04c;
__nj_frame_addr_0_ = 0x8c30d074;
__nj_frame_addr_1_ = 0x8c30d078;
__nj_context_ = 0x8c30d07c;
__nj_vertex_buffer_ = 0x8c30d258;
__nj_current_ctx_ = 0x8c30d4fc;
__nj_ctx_color_mode_ = 0x8c30d500;
__nj_color_mode_ = 0x8c30d518;
__nj_background_ctx_ = 0x8c30d53c;
__nj_ppSurfaceArray = 0x8c30d65c;
__nj_wait_vsync_in_ = 0x8c30d664;
__nj_wait_vsync_out_ = 0x8c30d668;
__nj_motion_data_func_ = 0x8c30d66c;
__nj_shape_data_func_ = 0x8c30d670;
__nj_motion_translate_ = 0x8c30d674;
__nj_motion_rotate_ = 0x8c30d678;
__nj_motion_scale_ = 0x8c30d67c;
__nj_motion_rotate_zxy_ = 0x8c30d680;
__nj_motion_shape_ = 0x8c30d684;
__nj_motion_data_info_ = 0x8c30d688;
__nj_shape_data_info_ = 0x8c30d6a4;
__nj_mot_data_cnt_ = 0x8c30d6c0;
__nj_mot_data_type_ = 0x8c30d6c2;
__nj_mot_shape_data_cnt_ = 0x8c30d6c4;
__nj_mot_shape_data_type_ = 0x8c30d6c6;
__nj_cmotion_data_info_ = 0x8c30d6c8;
__nj_lmotion_data_info_ = 0x8c30d6e4;
__nj_motion_light = 0x8c30d700;
__nj_motlink_data_func_ = 0x8c30d858;
__nj_shapelink_data_func_ = 0x8c30d860;
__nj_int_f_func_ = 0x8c30d868;
__nj_int_a_func_ = 0x8c30d86c;
__nj_motion_translate_data_ = 0x8c30d870;
__nj_motion_rotate_data_ = 0x8c30d878;
__nj_motion_scale_data_ = 0x8c30d880;
__nj_motion_shape_data_ = 0x8c30d888;
__nj_motlink_data_info_ = 0x8c30d890;
__nj_shapelink_data_info_ = 0x8c30d8c8;
__nj_motlink_data_cnt_ = 0x8c30d900;
__nj_motlink_data_type_ = 0x8c30d904;
__nj_motlink_shape_data_cnt_ = 0x8c30d908;
__nj_motlink_shape_data_type_ = 0x8c30d90c;
__nj_mot_current_data_ = 0x8c30d910;
__nj_mot_current_frame_ = 0x8c30d914;
__nj_pos_int_flag_ = 0x8c30d918;
__nj_ang_int_flag_ = 0x8c30d91a;
__nj_scl_int_flag_ = 0x8c30d91c;
__nj_pnt_int_flag_ = 0x8c30d91e;
__nj_nml_int_flag_ = 0x8c30d920;
__nj_motion_link_pos_ = 0x8c30d924;
__nj_motion_link_scl_ = 0x8c30d954;
__nj_motion_link_ang_ = 0x8c30d984;
__nj_motion_link_qua_ = 0x8c30d9b4;
__nj_shape_link_point_ = 0x8c30d9d4;
__nj_shape_link_normal_ = 0x8c30d9e4;
__nj_motion_int_f_func_ = 0x8c30d9f4;
__nj_motion_int_a_func_ = 0x8c30d9f8;
__nj_draw_model_sub_ = 0x8c30d9fc;
__nj_mot_spline_cnt_ = 0x8c30da00;
__nj_mot_shape_spline_cnt_ = 0x8c30da02;
__nj_shape_buf_ = 0x8c30da04;
__nj_cmotion_int_f_func_ = 0x8c30da08;
__nj_cmotion_int_l_func_ = 0x8c30da0c;
__nj_cmotion_int_a_func_ = 0x8c30da10;
__nj_lmotion_int_f_func_ = 0x8c30da14;
__nj_mot_pos_buf_ptr_ = 0x8c30da18;
__nj_mot_scl_buf_ptr_ = 0x8c30da1c;
__nj_mot_ang_buf_ptr_ = 0x8c30da20;
__nj_cmot_pos_buf_ptr_ = 0x8c30da24;
__nj_cmot_vect_buf_ptr_ = 0x8c30da28;
__nj_cmot_roll_buf_ptr_ = 0x8c30da2c;
__nj_cmot_ang_buf_ptr_ = 0x8c30da30;
__nj_lmot_pos_buf_ptr_ = 0x8c30da34;
__nj_lmot_vect_buf_ptr_ = 0x8c30da38;
__nj_lmot_rgb_buf_ptr_ = 0x8c30da3c;
__nj_lmot_inten_buf_ptr_ = 0x8c30da40;
__nj_lmot_rang_buf_ptr_ = 0x8c30da44;
__nj_lmot_ang_buf_ptr_ = 0x8c30da48;
__nj_tex_err_surface = 0x8c30da4c;
__nj_palette_bpp_ = 0x8c30da78;
__nj_palette_mode_ = 0x8c30da7c;
__nj_current_texture_back_ = 0x8c30da80;
__nj_current_texture_bank_back_ = 0x8c30da84;
__nj_matrix_flag_ = 0x8c30da88;
__nj_motion_callback_ = 0x8c30da8c;
__nj_d3p_sq_ptr_ = 0x8c30da90;
__nj_d3t_sq_ptr_ = 0x8c30da94;
__nj_vertex_easy = 0x8c30da98;
__nj_vertex_simple = 0x8c30dad8;
__nj_cnk_easy_vtype_ = 0x8c30db18;
__nj_cnk_easy_bump_tex_vector_ = 0x8c30db1c;
__nj_cnk_simple_bump_tex_vector_ = 0x8c30db34;
__dc_bss_clear_end = 0x8c31c628;
FUN_8c1f25a0 = _kdRecvFrame;
FUN_8c2084c0 = _vmsio_request;
_mpdrv_set_allstatreq = FUN_8c1f76a0;
_mpdrv_set_bread = FUN_8c1f7820;
_mpdrv_set_bwrite = FUN_8c1f78e0;
_mpdrv_set_dkill = FUN_8c1f7520;
_mpdrv_set_dreq = FUN_8c1f7460;
_mpdrv_set_dreset = FUN_8c1f75e0;
_mpdrv_set_getcond = FUN_8c1f73a0;
_mpdrv_set_getminfo = FUN_8c1f7760;
_DAT_8c1f7ee0 = _mpSemaphoreAddress;
FUN_8c1f5cc0 = _mpdrv_dpf;
_rfSaveContext = _setjmp;
_rfRestoreContext = _longjmp;
_gdDecCrcTable = _DAT_8c238624;
_mpdrv_set_ft11ctrl = FUN_8c2094c0;
_mpdrv_set_function_command = FUN_8c208380;
_mpdrv_set_getcond_data = FUN_8c208200;
_mpdrv_set_vendor_command = FUN_8c208440;
_mpdrv_set_getlerr = FUN_8c1f79a0;
_rfExecServer = FUN_8c205540;
_kmiIntStatisticData = _DAT_8c31c5c8;
_kmiRegisterPhIntHandler = FUN_8c217b80;
_mpdrv_frame_lock = FUN_8c1f5a60;
PROVIDE(FUN_8c208280 = _mpdrv_get_condition);
PROVIDE(FUN_8c208340 = _mpdrv_control_camera);
FUN_8c208400 = _mpdrv_set_function_command_ns;
FUN_8c20c3e0 = _kmDiscardVertexBuffer;
_DAT_8c31c5c8 = _kmiDeviceExtension + 0x508;
